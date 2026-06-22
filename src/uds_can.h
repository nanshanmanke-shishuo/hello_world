/**************************************************************************************************/
/**
 * @file      : uds_can.h
 * @brief     : UDS over CAN 模块，支持 ISO-TP 传输层 + 0x31 RoutineControl RSA 签名验签
 *              - 物理地址: 0x700, 功能地址: 0x7DF
 *              - 响应地址: 0x701
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef UDS_CAN_H
#define UDS_CAN_H

#include "Common_Drv.h"

/** @addtogroup UdsCan
 *  @{
 */

/** @defgroup UdsCan_Public_MacroDefinition
 *  @{
 */

/* CAN ID 定义 */
#define UDS_CAN_RX_PHYSICAL_ID   0x700U   /*!< 物理寻址接收 ID */
#define UDS_CAN_RX_FUNCTIONAL_ID 0x7DFU   /*!< 功能寻址接收 ID */
#define UDS_CAN_TX_RESPONSE_ID   0x701U   /*!< 响应发送 ID */

/* CAN 硬件配置 */
#define UDS_CAN_INSTANCE         CAN_ID_0 /*!< 使用 CAN0 */
#define UDS_CAN_TX_MB_IDX        0U       /*!< TX 使用 MB0 */
#define UDS_CAN_RX_MB_PHYSICAL   1U       /*!< 物理寻址 RX 使用 MB1 */
#define UDS_CAN_RX_MB_FUNCTIONAL 2U       /*!< 功能寻址 RX 使用 MB2 */

/* ISO-TP 常量 */
#define UDS_ISOTP_MAX_DATALEN    4095U    /*!< ISO-TP 最大数据长度 */
#define UDS_ISOTP_CAN_DL         8U       /*!< 经典 CAN 每帧数据长度 */
#define UDS_ISOTP_FC_BS          8U       /*!< 流控块大小 */
#define UDS_ISOTP_FC_STMIN       0U       /*!< 流控最小间隔 (ms) */

/* UDS 服务 */
#define UDS_SVC_ROUTINE_CONTROL  0x31U
#define UDS_SVC_NEGATIVE_RESP    0x7FU

/* UDS 子功能 */
#define UDS_ROUTINE_START        0x01U

/* UDS Routine Identifier */
#define UDS_RID_SIGNATURE_VERIFY 0xA002U  /*!< 签名验签 Routine ID */

/* RSA 签名长度 */
#define UDS_RSA_SIG_SIZE         256U

/* 响应码 */
#define UDS_NRC_GENERAL_REJECT            0x10U
#define UDS_NRC_SERVICE_NOT_SUPPORTED     0x11U
#define UDS_NRC_SUB_FUNCTION_NOT_SUPPORTED 0x12U
#define UDS_NRC_INCORRECT_MESSAGE_LENGTH  0x13U
#define UDS_NRC_CONDITIONS_NOT_CORRECT    0x22U
#define UDS_NRC_REQUEST_SEQUENCE_ERROR    0x24U
#define UDS_NRC_SECURITY_ACCESS_DENIED    0x33U
#define UDS_NRC_REQUEST_OUT_OF_RANGE      0x31U
#define UDS_NRC_ROUTINE_NOT_COMPLETE      0x72U

/** @} end of group UdsCan_Public_MacroDefinition */

/** @defgroup UdsCan_Public_TypeDefinition
 *  @{
 */

/**
 * @brief ISO-TP 状态机状态
 */
typedef enum
{
    UDS_ISOTP_IDLE = 0U,      /*!< 空闲 */
    UDS_ISOTP_RX_FF,          /*!< 等待首帧 */
    UDS_ISOTP_RX_CF,          /*!< 等待连续帧 */
    UDS_ISOTP_TX_FC,          /*!< 发送流控帧 */
    UDS_ISOTP_RX_DONE,        /*!< 接收完成 */
    UDS_ISOTP_TX_RESP,        /*!< 发送响应 */
    UDS_ISOTP_ERROR           /*!< 错误状态 */
} Uds_IsotpStateType;

/**
 * @brief UDS 模块状态
 */
typedef enum
{
    UDS_STATE_IDLE = 0U,      /*!< 空闲 */
    UDS_STATE_BUSY,           /*!< 处理中 */
    UDS_STATE_DONE            /*!< 处理完成 */
} Uds_StateType;

/**
 * @brief 验签结果
 */
typedef enum
{
    UDS_VERIFY_NOT_DONE = 0U, /*!< 未执行 */
    UDS_VERIFY_PASS,          /*!< 验签通过 */
    UDS_VERIFY_FAIL           /*!< 验签失败 */
} Uds_VerifyResultType;

/** @} end of group UdsCan_Public_TypeDefinition */

/** @defgroup UdsCan_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief  初始化 UDS over CAN 模块
 *         - 初始化 CAN 硬件（500Kbps，标准帧）
 *         - 配置 RX MB 过滤器（0x700 / 0x7DF）
 *         - 配置 TX MB
 *         - 安装中断回调
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 初始化成功
 * @retval COMMON_ERR:  初始化失败
 */
Common_ResultStatusType UdsCan_Init(void);

/**
 * @brief  UDS 主循环轮询函数
 *         需在主循环中周期性调用，处理 ISO-TP 状态机和 UDS 服务
 */
void UdsCan_Poll(void);

/**
 * @brief  获取最近一次验签结果
 *
 * @return Uds_VerifyResultType
 */
Uds_VerifyResultType UdsCan_GetVerifyResult(void);

/**
 * @brief  获取 UDS 模块当前状态
 *
 * @return Uds_StateType
 */
Uds_StateType UdsCan_GetState(void);

/** @} end of group UdsCan_Public_FunctionDeclaration */

/** @defgroup UdsCan_Public_External_Variables
 *  @{
 */

/* RSA 公钥模数 n（2048 bit = 256 字节），大端格式 */
extern const uint8 g_rsaN[256U];

/* RSA 公钥指数 e（默认 0x00010001） */
extern const uint8 g_rsaE[4U];

/** @} end of group UdsCan_Public_External_Variables */

/** @} end of group UdsCan */

#endif /* UDS_CAN_H */
