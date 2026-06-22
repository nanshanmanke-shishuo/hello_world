/**************************************************************************************************/
/**
 * @file      : uds_can.c
 * @brief     : UDS over CAN 实现，包含 ISO-TP 传输层 + 0x31 RoutineControl RSA 验签
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @note      : 公钥 n 和指数 e 为硬编码数组，请替换为实际值。
 *              签名数据为固定值（方案 A），请根据实际安全需求调整。
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "uds_can.h"
#include "Can_Drv.h"
#include "Int_Drv.h"
#include "Gpio_Drv.h"
#include "crypto.h"
#include "Serial.h"

/** @addtogroup UdsCan
 *  @{
 */

/** @defgroup UdsCan_Private_MacroDefinition
 *  @{
 */

/* ISO-TP PCI 类型 */
#define UDS_PCI_SF  0x00U   /*!< 单帧 */
#define UDS_PCI_FF  0x10U   /*!< 首帧 */
#define UDS_PCI_CF  0x20U   /*!< 连续帧 */
#define UDS_PCI_FC  0x30U   /*!< 流控帧 */

/* ISO-TP PCI 掩码 */
#define UDS_PCI_TYPE_MASK   0xF0U
#define UDS_PCI_SF_LEN_MASK 0x0FU
#define UDS_PCI_FF_LEN_MASK 0x0FU
#define UDS_PCI_CF_SN_MASK  0x0FU

/* 流控帧状态 */
#define UDS_FC_CTS   0x00U   /*!< Continue To Send */
#define UDS_FC_WAIT  0x01U   /*!< Wait */
#define UDS_FC_OVFLW 0x02U   /*!< Overflow */

/** @} end of group UdsCan_Private_MacroDefinition */

/** @defgroup UdsCan_Private_VariableDefinition
 *  @{
 */

/* 接收缓冲区：最大支持 260 字节（4 字节 UDS 头 + 256 字节签名） */
static uint8  s_rxBuffer[260U];
static uint16 s_rxLen;
static uint16 s_rxIndex;

/* 发送缓冲区 */
static uint8  s_txBuffer[UDS_ISOTP_CAN_DL];

/* ISO-TP 状态机 */
static Uds_IsotpStateType s_isotpState = UDS_ISOTP_IDLE;
static uint8  s_expectedSn;     /*!< 期望的连续帧序列号 */
static uint8  s_fcBlockSize;    /*!< 流控块大小计数器 */

/* UDS 模块状态 */
static Uds_StateType       s_udsState = UDS_STATE_IDLE;
static Uds_VerifyResultType s_verifyResult = UDS_VERIFY_NOT_DONE;

/* RSA 验签数据：固定哈希值（方案 A）
 * 实际应用中应替换为真正需要验签的数据的 SHA-256 哈希
 */
static const uint8 s_expectedHash[32U] =
{
    0x63U, 0x0DU, 0xCDU, 0x29U, 0x66U, 0xC4U, 0x33U, 0x66U,
    0x91U, 0x12U, 0x54U, 0x48U, 0xBBU, 0xB2U, 0x5BU, 0x4FU,
    0xF4U, 0x12U, 0xA4U, 0x9CU, 0x73U, 0x2DU, 0xB2U, 0xC8U,
    0xABU, 0xC1U, 0xB8U, 0x58U, 0x1BU, 0xD7U, 0x10U, 0xDDU
};

/* RSA 公钥模数 n（2048 bit = 256 字节）
 * 请替换为实际公钥模数，大端格式
 */
const uint8 g_rsaN[256U] =
{
    /* 请替换为实际 RSA-2048 公钥模数 */
    0xA4U, 0xE9U, 0x76U, 0xEFU, 0xD3U, 0x45U, 0x1AU, 0x8BU,
        0xF3U, 0xA2U, 0xAFU, 0x1CU, 0xFEU, 0xBDU, 0x72U, 0x85U,
        0xDFU, 0x9DU, 0x68U, 0x4FU, 0x04U, 0x62U, 0xC9U, 0xEFU,
        0xE6U, 0x5CU, 0xD6U, 0x39U, 0x9FU, 0xA3U, 0xB7U, 0xA3U,
        0x8BU, 0x1BU, 0xC5U, 0x3DU, 0xB9U, 0x58U, 0x15U, 0x1BU,
        0x67U, 0x61U, 0x54U, 0xBCU, 0x94U, 0x70U, 0x56U, 0x7AU,
        0x0DU, 0x8EU, 0x11U, 0x13U, 0xC9U, 0x0BU, 0xA4U, 0xD7U,
        0x4EU, 0x56U, 0x03U, 0x67U, 0x52U, 0x04U, 0x76U, 0x8FU,
        0xF7U, 0xECU, 0x9DU, 0x94U, 0xC5U, 0xC1U, 0xF2U, 0xD8U,
        0xA1U, 0x5FU, 0x64U, 0x54U, 0xACU, 0xDCU, 0x1FU, 0xF1U,
        0xD4U, 0x2DU, 0x91U, 0x96U, 0x5FU, 0xEDU, 0x8CU, 0x23U,
        0xCAU, 0xB7U, 0x9AU, 0xF3U, 0x7AU, 0x6CU, 0x86U, 0xAAU,
        0x5AU, 0xD1U, 0x66U, 0xBAU, 0x59U, 0x32U, 0x5BU, 0x8FU,
        0x16U, 0xFAU, 0x8CU, 0xA6U, 0x5EU, 0x11U, 0x0DU, 0x00U,
        0x4EU, 0xD2U, 0x7CU, 0x16U, 0x9AU, 0x77U, 0x24U, 0xA1U,
        0x0CU, 0x3DU, 0xBBU, 0x37U, 0x57U, 0xB6U, 0x09U, 0x94U,
        0x17U, 0xF5U, 0x30U, 0x82U, 0xCDU, 0x98U, 0x92U, 0x8AU,
        0x54U, 0x31U, 0x12U, 0x11U, 0xE0U, 0x5BU, 0x53U, 0xBEU,
        0x9EU, 0xD4U, 0x44U, 0x56U, 0x2DU, 0x9BU, 0x97U, 0xA2U,
        0xD4U, 0xCDU, 0x70U, 0x90U, 0x37U, 0x2AU, 0xCFU, 0x50U,
        0xA4U, 0x96U, 0x51U, 0x21U, 0x6CU, 0x44U, 0x9DU, 0x75U,
        0x46U, 0x5EU, 0xC1U, 0x2FU, 0x7CU, 0x57U, 0xDFU, 0xEAU,
        0xF0U, 0x5CU, 0x74U, 0xD8U, 0x34U, 0xADU, 0x7DU, 0xF0U,
        0xD7U, 0x1BU, 0xEDU, 0xD6U, 0xF3U, 0x07U, 0x32U, 0x06U,
        0x00U, 0x30U, 0x4BU, 0xA4U, 0x15U, 0xC5U, 0xD5U, 0x57U,
        0x8FU, 0x49U, 0x4DU, 0x2CU, 0x7CU, 0x33U, 0xC4U, 0xC9U,
        0x85U, 0xF1U, 0xADU, 0xA7U, 0x3CU, 0x49U, 0xF1U, 0x88U,
        0x1AU, 0xF4U, 0x98U, 0x86U, 0xBFU, 0xD8U, 0x83U, 0xABU,
        0x21U, 0x0BU, 0xAAU, 0xEDU, 0xE5U, 0x5FU, 0x77U, 0x93U,
        0x49U, 0xBEU, 0x85U, 0x4DU, 0x3CU, 0x5FU, 0xB4U, 0x9BU,
        0x78U, 0xC4U, 0x3EU, 0x67U, 0x3DU, 0xBBU, 0xF8U, 0xBDU,
        0x88U, 0x1AU, 0x2DU, 0x49U, 0x2BU, 0xB8U, 0x38U, 0xFDU
};

/* RSA 公钥指数 e */
const uint8 g_rsaE[4U] = { 0x00U, 0x01U, 0x00U, 0x01U };

/** @} end of group UdsCan_Private_VariableDefinition */

/** @defgroup UdsCan_Private_FunctionDeclaration
 *  @{
 */

static void     UdsCan_IsotpReset(void);
static void     UdsCan_IsotpRxIndication(const uint8 *data, uint8 len);
static void     UdsCan_IsotpTxFc(void);
static void     UdsCan_IsotpTxResponse(const uint8 *data, uint8 len);
static void     UdsCan_ProcessUdsRequest(void);
static void     UdsCan_SendNegativeResponse(uint8 service, uint8 nrc);
static void     UdsCan_SendPositiveResponse(const uint8 *data, uint8 len);
static void     UdsCan_MbRxCallback(uint32 MbIdx);
static void     UdsCan_MbTxCallback(uint32 MbIdx);

/** @} end of group UdsCan_Private_FunctionDeclaration */

/** @defgroup UdsCan_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief  重置 ISO-TP 状态机
 */
static void UdsCan_IsotpReset(void)
{
    s_isotpState = UDS_ISOTP_IDLE;
    s_rxLen      = 0U;
    s_rxIndex    = 0U;
    s_expectedSn = 0U;
    s_fcBlockSize = 0U;
}

/**
 * @brief  ISO-TP 接收一帧数据
 * @param[in] data: CAN payload
 * @param[in] len:  payload 长度
 */
static void UdsCan_IsotpRxIndication(const uint8 *data, uint8 len)
{
    uint8 pciType;
    uint8 i;

    if ((NULL_PTR == data) || (len < 1U))
    {
        return;
    }

    pciType = data[0U] & UDS_PCI_TYPE_MASK;

    switch (pciType)
    {
        /* ========== 单帧 (SF) ========== */
        case UDS_PCI_SF:
        {
            uint8 sfLen = data[0U] & UDS_PCI_SF_LEN_MASK;
            if ((sfLen == 0U) || (sfLen > (len - 1U)))
            {
                UdsCan_IsotpReset();
                return;
            }

            /* 单帧直接接收完成 */
            s_rxLen = 0U;
            for (i = 0U; i < sfLen; i++)
            {
                s_rxBuffer[i] = data[i + 1U];
            }
            s_rxLen = sfLen;
            s_isotpState = UDS_ISOTP_RX_DONE;
            break;
        }

        /* ========== 首帧 (FF) ========== */
        case UDS_PCI_FF:
        {
            uint16 ffLen;

            if (len < 2U)
            {
                UdsCan_IsotpReset();
                return;
            }

            ffLen = (((uint16)(data[0U] & UDS_PCI_FF_LEN_MASK)) << 8U) | data[1U];
            if ((ffLen == 0U) || (ffLen > sizeof(s_rxBuffer)))
            {
                /* 长度过长，发送溢出流控 */
                s_txBuffer[0U] = UDS_PCI_FC | UDS_FC_OVFLW;
                s_txBuffer[1U] = 0x00U;
                s_txBuffer[2U] = 0x00U;
                UdsCan_IsotpTxFc();
                UdsCan_IsotpReset();
                return;
            }

            /* 拷贝首帧数据（6 字节） */
            s_rxLen = 0U;
            for (i = 2U; (i < len) && (s_rxLen < ffLen); i++)
            {
                s_rxBuffer[s_rxLen++] = data[i];
            }

            s_rxIndex     = s_rxLen;
            s_expectedSn  = 1U;
            s_fcBlockSize = UDS_ISOTP_FC_BS;
            s_isotpState  = UDS_ISOTP_TX_FC;

            /* 发送流控帧 (CTS) */
            s_txBuffer[0U] = UDS_PCI_FC | UDS_FC_CTS;
            s_txBuffer[1U] = UDS_ISOTP_FC_BS;
            s_txBuffer[2U] = UDS_ISOTP_FC_STMIN;
            UdsCan_IsotpTxFc();
            s_isotpState = UDS_ISOTP_RX_CF;
            break;
        }

        /* ========== 连续帧 (CF) ========== */
        case UDS_PCI_CF:
        {
            uint8 sn = data[0U] & UDS_PCI_CF_SN_MASK;

            if (s_isotpState != UDS_ISOTP_RX_CF)
            {
                /* 不在期望连续帧的状态，忽略 */
                return;
            }

            /* 序列号检查 */
            if (sn != s_expectedSn)
            {
                /* 序列号错误，重置 */
                UdsCan_IsotpReset();
                return;
            }

            /* 拷贝数据 */
            for (i = 1U; (i < len) && (s_rxIndex < s_rxLen); i++)
            {
                s_rxBuffer[s_rxIndex++] = data[i];
            }

            s_expectedSn = (s_expectedSn + 1U) & 0x0FU;

            /* 检查是否接收完成 */
            if (s_rxIndex >= s_rxLen)
            {
                s_isotpState = UDS_ISOTP_RX_DONE;
            }
            else
            {
                /* 块大小控制：每收到 BS 个 CF 发一次 FC */
                s_fcBlockSize--;
                if (s_fcBlockSize == 0U)
                {
                    s_fcBlockSize = UDS_ISOTP_FC_BS;
                    s_txBuffer[0U] = UDS_PCI_FC | UDS_FC_CTS;
                    s_txBuffer[1U] = UDS_ISOTP_FC_BS;
                    s_txBuffer[2U] = UDS_ISOTP_FC_STMIN;
                    UdsCan_IsotpTxFc();
                }
            }
            break;
        }

        default:
            /* 忽略其他帧类型 */
            break;
    }
}

/**
 * @brief  发送流控帧
 */
static void UdsCan_IsotpTxFc(void)
{
    Can_MessageInfoType txInfo;
    Common_ResultStatusType ret;

    txInfo.IdType     = CAN_MSG_ID_STD;
    txInfo.DataLen    = 3U;
    txInfo.RemoteFlag = COMMON_RESET;
    txInfo.FdEn       = COMMON_DISABLE;
    txInfo.FdPadding  = 0U;
    txInfo.BrsEn      = COMMON_DISABLE;

    ret = Can_Send(UDS_CAN_INSTANCE, UDS_CAN_TX_MB_IDX,
                   &txInfo, UDS_CAN_TX_RESPONSE_ID, s_txBuffer);
    (void)ret;
}

/**
 * @brief  发送 UDS 响应（单帧封装）
 * @param[in] data: 响应数据
 * @param[in] len:  响应长度
 */
static void UdsCan_IsotpTxResponse(const uint8 *data, uint8 len)
{
    Can_MessageInfoType txInfo;
    uint8 canPayload[UDS_ISOTP_CAN_DL];
    Common_ResultStatusType ret;

    if ((NULL_PTR == data) || (len == 0U) || (len > 7U))
    {
        return;
    }

    /* 封装为 ISO-TP 单帧 */
    canPayload[0U] = (uint8)(UDS_PCI_SF | len);
    for (uint8 i = 0U; i < len; i++)
    {
        canPayload[i + 1U] = data[i];
    }
    /* 填充剩余字节 */
    for (uint8 i = len + 1U; i < UDS_ISOTP_CAN_DL; i++)
    {
        canPayload[i] = 0x55U; /* 填充模式 */
    }

    txInfo.IdType     = CAN_MSG_ID_STD;
    txInfo.DataLen    = UDS_ISOTP_CAN_DL;
    txInfo.RemoteFlag = COMMON_RESET;
    txInfo.FdEn       = COMMON_DISABLE;
    txInfo.FdPadding  = 0U;
    txInfo.BrsEn      = COMMON_DISABLE;

    ret = Can_Send(UDS_CAN_INSTANCE, UDS_CAN_TX_MB_IDX,
                   &txInfo, UDS_CAN_TX_RESPONSE_ID, canPayload);
    (void)ret;
}

/**
 * @brief  发送 UDS 负响应
 * @param[in] service: 被拒绝的服务 ID
 * @param[in] nrc:     负响应码
 */
static void UdsCan_SendNegativeResponse(uint8 service, uint8 nrc)
{
    uint8 resp[3U];
    resp[0U] = UDS_SVC_NEGATIVE_RESP;
    resp[1U] = service;
    resp[2U] = nrc;
    UdsCan_IsotpTxResponse(resp, 3U);
}

/**
 * @brief  发送 UDS 正响应
 * @param[in] data: 响应数据（不含 service + 0x40）
 * @param[in] len:  响应长度
 */
static void UdsCan_SendPositiveResponse(const uint8 *data, uint8 len)
{
    /* 单帧最大 7 字节，加上响应服务字节 */
    uint8 resp[7U];
    uint8 respLen = 0U;

    if ((NULL_PTR == data) || (len == 0U) || (len > 6U))
    {
        return;
    }

    resp[respLen++] = UDS_SVC_ROUTINE_CONTROL + 0x40U;
    for (uint8 i = 0U; i < len; i++)
    {
        resp[respLen++] = data[i];
    }

    UdsCan_IsotpTxResponse(resp, respLen);
}

/**
 * @brief  处理 UDS 请求
 *         当前只支持 0x31 01 A0 02 + 256 字节签名
 */
static void UdsCan_ProcessUdsRequest(void)
{
    Common_ResultStatusType ret;

    if (s_rxLen < 4U)
    {
        UdsCan_SendNegativeResponse(UDS_SVC_ROUTINE_CONTROL, UDS_NRC_INCORRECT_MESSAGE_LENGTH);
        return;
    }

    /* 检查服务号 */
    if (s_rxBuffer[0U] != UDS_SVC_ROUTINE_CONTROL)
    {
        UdsCan_SendNegativeResponse(s_rxBuffer[0U], UDS_NRC_SERVICE_NOT_SUPPORTED);
        return;
    }

    /* 检查子功能 */
    if (s_rxBuffer[1U] != UDS_ROUTINE_START)
    {
        UdsCan_SendNegativeResponse(UDS_SVC_ROUTINE_CONTROL, UDS_NRC_SUB_FUNCTION_NOT_SUPPORTED);
        return;
    }

    /* 检查 Routine ID */
    uint16 routineId = (((uint16)s_rxBuffer[2U]) << 8U) | s_rxBuffer[3U];
    if (routineId != UDS_RID_SIGNATURE_VERIFY)
    {
        UdsCan_SendNegativeResponse(UDS_SVC_ROUTINE_CONTROL, UDS_NRC_REQUEST_OUT_OF_RANGE);
        return;
    }

    /* 检查签名长度 */
    uint16 sigLen = s_rxLen - 4U;
    if (sigLen != UDS_RSA_SIG_SIZE)
    {
        UdsCan_SendNegativeResponse(UDS_SVC_ROUTINE_CONTROL, UDS_NRC_INCORRECT_MESSAGE_LENGTH);
        return;
    }

    s_udsState = UDS_STATE_BUSY;

    /* 执行 RSA 验签 */
    ret = Crypto_RsaVerify(g_rsaN, sizeof(g_rsaN),
                           g_rsaE, sizeof(g_rsaE),
                           s_expectedHash, sizeof(s_expectedHash),
                           &s_rxBuffer[4U], UDS_RSA_SIG_SIZE);

    if (COMMON_SUCC == ret)
    {
        s_verifyResult = UDS_VERIFY_PASS;
        /* 正响应: 71 01 A0 02 */
        uint8 resp[3U] = { UDS_ROUTINE_START, 0xA0U, 0x02U };
        UdsCan_SendPositiveResponse(resp, 3U);
    }
    else
    {
        s_verifyResult = UDS_VERIFY_FAIL;
        UdsCan_SendNegativeResponse(UDS_SVC_ROUTINE_CONTROL, UDS_NRC_ROUTINE_NOT_COMPLETE);
    }

    s_udsState = UDS_STATE_DONE;
    UdsCan_IsotpReset();
}

/**
 * @brief  CAN RX MB 中断回调
 * @param[in] MbIdx: 消息缓冲区索引
 */
static void UdsCan_MbRxCallback(uint32 MbIdx)
{
    Can_MsgBufType msgBuf;
    Common_ResultStatusType ret;

    ret = Can_GetMsgBuff(UDS_CAN_INSTANCE, MbIdx, &msgBuf);
    if (COMMON_SUCC != ret)
    {
        return;
    }

    /* 只处理标准数据帧：
     * Cs bit21(IDE)=0 标准帧，bit20(RTR)=0 数据帧 */
    if (((msgBuf.Cs & (1UL << 21U)) == 0U) && ((msgBuf.Cs & (1UL << 20U)) == 0U))
    {
        UdsCan_IsotpRxIndication(msgBuf.Data, msgBuf.DataLen);
    }

    /* 重新激活 RX MB：使用 Can_ConfigRxMb 而非 Can_ReceiveMb
     * Can_ReceiveMb 要求 MB 处于 INACTIVE 状态，读完后是 FULL 会返回 BUSY */
    if (MbIdx == UDS_CAN_RX_MB_PHYSICAL)
    {
        (void)Can_ConfigRxMb(UDS_CAN_INSTANCE, UDS_CAN_RX_MB_PHYSICAL,
                             CAN_MSG_ID_STD, UDS_CAN_RX_PHYSICAL_ID);
    }
    else if (MbIdx == UDS_CAN_RX_MB_FUNCTIONAL)
    {
        (void)Can_ConfigRxMb(UDS_CAN_INSTANCE, UDS_CAN_RX_MB_FUNCTIONAL,
                             CAN_MSG_ID_STD, UDS_CAN_RX_FUNCTIONAL_ID);
    }
}

/**
 * @brief  CAN TX MB 中断回调
 * @param[in] MbIdx: 消息缓冲区索引
 */
static void UdsCan_MbTxCallback(uint32 MbIdx)
{
    /* 必须手动清除 TX MB 中断标志，否则会反复触发 */
    (void)Can_ClearMbIntStatus(UDS_CAN_INSTANCE, MbIdx);
}

/** @} end of group UdsCan_Private_FunctionDefinition */

/** @defgroup UdsCan_Public_FunctionDefinition
 *  @{
 */

Common_ResultStatusType UdsCan_Init(void)
{
    Common_ResultStatusType ret;
    Can_ConfigType canConfig;
    Can_BitTimingType bitTiming;
    Can_MessageInfoType txInfo;

    /* 1. 配置 CAN 位时序（500Kbps）
     * 总线时钟 = 40MHz（Core 80MHz / BUS divider 2）
     * 16 Tq/bit: SYNC(1) + PROP(5) + PH1(6) + PH2(4) = 16
     * PreDivider = 40MHz / (500K * 16) = 5
     */
    bitTiming.PropSeg    = 5U;
    bitTiming.PhaseSeg1  = 6U;
    bitTiming.PhaseSeg2  = 4U;
    bitTiming.PreDivider = 5U;
    bitTiming.RJumpwidth = 3U;

    /* 2. 配置 CAN0 GPIO 引脚复用（根据实际硬件修改）
     * 常见引脚组合：
     *   - PTC2(CAN0_RX) / PTC3(CAN0_TX)
     *   - PTA10(CAN0_RX) / PTA11(CAN0_TX)
     *   - PTB0(CAN0_RX) / PTB1(CAN0_TX)
     * 注意：如有 CAN 收发器 STB 使能引脚，需额外配置为 GPIO 输出并拉低
     */
    Sysctrl_EnableModule(SYSCTRL_GPIO);
    Port_ConfigPinmux(PORT_C, GPIO_2, PTC2_CAN0_RX);
    Port_ConfigPinmux(PORT_C, GPIO_3, PTC3_CAN0_TX);

    /* 3. CAN 模块配置 */
    canConfig.MbMaxNum          = 16U;   /* 只用前 16 个 MB */
    canConfig.RxFifoEn          = COMMON_DISABLE;
    canConfig.RxFifoIdFilterNum = CAN_RX_FIFO_ID_FILTERS_8;
    canConfig.TransferType      = CAN_RXFIFO_INTERRUPTS;
    canConfig.Mode              = CAN_MODE_NORMAL;
    canConfig.BitTiming         = bitTiming;
    canConfig.FdEn              = COMMON_DISABLE;
    canConfig.Payload0          = CAN_PAYLOAD_SIZE_8;
    canConfig.Payload1          = CAN_PAYLOAD_SIZE_8;
    canConfig.Payload2          = CAN_PAYLOAD_SIZE_8;
    canConfig.Payload3          = CAN_PAYLOAD_SIZE_8;
    canConfig.BitTimingFdData   = bitTiming; /* FD 未启用，填相同值 */

    /* 3. 初始化 CAN */
    ret = Can_Init(UDS_CAN_INSTANCE, &canConfig);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 4. 配置 TX MB */
    txInfo.IdType     = CAN_MSG_ID_STD;
    txInfo.DataLen    = UDS_ISOTP_CAN_DL;
    txInfo.RemoteFlag = COMMON_RESET;
    txInfo.FdEn       = COMMON_DISABLE;
    txInfo.FdPadding  = 0U;
    txInfo.BrsEn      = COMMON_DISABLE;

    ret = Can_ConfigTxMb(UDS_CAN_INSTANCE, UDS_CAN_TX_MB_IDX,
                         &txInfo, UDS_CAN_TX_RESPONSE_ID, 0U);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 5. 配置 RX MB（物理寻址 0x700） */
    ret = Can_ConfigRxMb(UDS_CAN_INSTANCE, UDS_CAN_RX_MB_PHYSICAL,
                         CAN_MSG_ID_STD, UDS_CAN_RX_PHYSICAL_ID);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 6. 配置 RX MB（功能寻址 0x7DF） */
    ret = Can_ConfigRxMb(UDS_CAN_INSTANCE, UDS_CAN_RX_MB_FUNCTIONAL,
                         CAN_MSG_ID_STD, UDS_CAN_RX_FUNCTIONAL_ID);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 7. 激活 RX MB */
    ret = Can_ReceiveMb(UDS_CAN_INSTANCE, UDS_CAN_RX_MB_PHYSICAL,
                        CAN_MSG_ID_STD, UDS_CAN_RX_PHYSICAL_ID);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    ret = Can_ReceiveMb(UDS_CAN_INSTANCE, UDS_CAN_RX_MB_FUNCTIONAL,
                        CAN_MSG_ID_STD, UDS_CAN_RX_FUNCTIONAL_ID);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 8. 安装 MB 中断回调 */
    Can_MbCbFuncType *rxCb = (Can_MbCbFuncType *)UdsCan_MbRxCallback;
    Can_MbCbFuncType *txCb = (Can_MbCbFuncType *)UdsCan_MbTxCallback;

    (void)Can_InstallMbCallBackFunc(UDS_CAN_INSTANCE, CAN_MB_INT_1, rxCb);
    (void)Can_InstallMbCallBackFunc(UDS_CAN_INSTANCE, CAN_MB_INT_2TO3, rxCb);
    (void)Can_InstallMbCallBackFunc(UDS_CAN_INSTANCE, CAN_MB_INT_0, txCb);

    /* 9. 使能 MB 中断 */
    Can_SetMbsIntMask(UDS_CAN_INSTANCE,
                      (1UL << UDS_CAN_TX_MB_IDX)   |
                      (1UL << UDS_CAN_RX_MB_PHYSICAL) |
                      (1UL << UDS_CAN_RX_MB_FUNCTIONAL),
                      0U, 0U, 0U);

    /* 10. 全局中断使能 */
    (void)Can_SetIntMask(UDS_CAN_INSTANCE, CAN_INT_MB, COMMON_UNMASK,
                         (1UL << UDS_CAN_TX_MB_IDX)   |
                         (1UL << UDS_CAN_RX_MB_PHYSICAL) |
                         (1UL << UDS_CAN_RX_MB_FUNCTIONAL),
                         0U, 0U, 0U);

    /* 11. 使能 NVIC CAN0 MB 中断（关键：否则 ISR 永远不会被触发） */
    (void)Int_EnableIrq(CAN0_MB0_IRQn);      /* TX MB0 */
    (void)Int_EnableIrq(CAN0_MB1_IRQn);      /* RX MB1 */
    (void)Int_EnableIrq(CAN0_MB2TO3_IRQn);   /* RX MB2 */

    /* 12. 启动 CAN */
    ret = Can_Enable(UDS_CAN_INSTANCE);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 12. 初始化状态 */
    UdsCan_IsotpReset();
    s_udsState     = UDS_STATE_IDLE;
    s_verifyResult = UDS_VERIFY_NOT_DONE;

    return COMMON_SUCC;
}

void UdsCan_Poll(void)
{
    if (s_isotpState == UDS_ISOTP_RX_DONE)
    {
        s_isotpState = UDS_ISOTP_IDLE;
        UdsCan_ProcessUdsRequest();
    }
}

Uds_VerifyResultType UdsCan_GetVerifyResult(void)
{
    return s_verifyResult;
}

Uds_StateType UdsCan_GetState(void)
{
    return s_udsState;
}

/** @} end of group UdsCan_Public_FunctionDefinition */

/** @} end of group UdsCan */
