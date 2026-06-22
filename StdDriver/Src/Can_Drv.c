/**************************************************************************************************/
/**
 * @file      : Can_Drv.c
 * @brief     : CAN module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : For CAN 0-1, 128 message buffers are available.
 *              For CAN 2-7, 64 message buffers are available.
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Can_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CAN
 *  @{
 */

/** @defgroup Can_Private_MacroDefinition
 *  @{
 */

#define CAN_NOT_USED (0xFU) /*!< Not used*/

#define CAN_FDCTRL_TDCOFF_SHIFT (8U)
#define CAN_FDCTRL_TDCOFF_MASK  ((uint32)0x1FU << CAN_FDCTRL_TDCOFF_SHIFT)
#define CAN_FDCTRL_TDCFAIL_MASK ((uint32)1U << 14U)
#define CAN_FDCTRL_TDCEN_MASK   ((uint32)1U << 15U)
#define CAN_FDCTRL_FDRATE_MASK  ((uint32)1U << 31U)
#define CAN_FDCTRL_MBDSR0_SHIFT (16U)
#define CAN_FDCTRL_MBDSR0_MASK  ((uint32)3U << CAN_FDCTRL_MBDSR0_SHIFT)
#define CAN_FDCTRL_MBDSR1_SHIFT (19U)
#define CAN_FDCTRL_MBDSR1_MASK  ((uint32)3U << CAN_FDCTRL_MBDSR1_SHIFT)
#define CAN_FDCTRL_MBDSR2_SHIFT (22U)
#define CAN_FDCTRL_MBDSR2_MASK  ((uint32)3U << CAN_FDCTRL_MBDSR2_SHIFT)
#define CAN_FDCTRL_MBDSR3_SHIFT (25U)
#define CAN_FDCTRL_MBDSR3_MASK  ((uint32)3U << CAN_FDCTRL_MBDSR3_SHIFT)

#define CAN_IFLAG1_MB0TO15_MASK  (0x0000FFFFU)
#define CAN_IFLAG1_MB16TO31_MASK (0xFFFF0000U)
#define CAN_IFLAG2_MB32TO47_MASK (0x0000FFFFU)
#define CAN_IFLAG2_MB48TO63_MASK (0xFFFF0000U)

#define CAN_ID_STD_SHIFT ((uint32)18U)
#define CAN_ID_STD_MASK  (0x1FFC0000U)
#define CAN_ID_EXT_MASK  (0x1FFFFFFFU)

/* CAN FD data length DLC encoding */
#define CAN_DLC_VALUE_8_BYTES  (8U)
#define CAN_DLC_VALUE_12_BYTES (9U)
#define CAN_DLC_VALUE_16_BYTES ((uint32)10U)
#define CAN_DLC_VALUE_20_BYTES ((uint32)11U)
#define CAN_DLC_VALUE_24_BYTES ((uint32)12U)
#define CAN_DLC_VALUE_32_BYTES ((uint32)13U)
#define CAN_DLC_VALUE_48_BYTES ((uint32)14U)
#define CAN_DLC_VALUE_64_BYTES ((uint32)15U)

/* CAN FD data length in bytes */
#define CAN_DATA_LEN_8_BYTES  (8U)
#define CAN_DATA_LEN_12_BYTES ((uint32)12U)
#define CAN_DATA_LEN_16_BYTES ((uint32)16U)
#define CAN_DATA_LEN_20_BYTES ((uint32)20U)
#define CAN_DATA_LEN_24_BYTES ((uint32)24U)
#define CAN_DATA_LEN_32_BYTES ((uint32)32U)
#define CAN_DATA_LEN_48_BYTES ((uint32)48U)

#define CAN_INT_MSK_BUS_OFF           ((uint32)1U << 15U)
#define CAN_INT_MSK_ERR               ((uint32)1U << 14U)
#define CAN_INT_MSK_TXW               ((uint32)1U << 11U)
#define CAN_INT_MSK_RXW               ((uint32)1U << 10U)
#define CAN_INT_MSK_BUS_OFF_DONE      ((uint32)1U << 30U)
#define CAN_INT_MSK_ERR_FAST          ((uint32)1U << 31U)
#define CAN_INT_MSK_SELF_WAKEUP       ((uint32)1U << 26U)
#define CAN_INT_MSK_RXFIFO_FRAME      ((uint32)1U << 5U)
#define CAN_INT_MSK_RXFIFO_WARNING    ((uint32)1U << 6U)
#define CAN_INT_MSK_RXFIFO_OVERFLOW   ((uint32)1U << 7U)
#define CAN_INT_MSK_HOST_MEM_ERR      ((uint32)1U << 19U)
#define CAN_INT_MSK_CAN_MEM_ERR       ((uint32)1U << 18U)
#define CAN_INT_MSK_COR_MEM_ERR       ((uint32)1U << 16U)
#define CAN_INT_MSK_PN_WAKEUP_MATCH   ((uint32)1U << 16U)
#define CAN_INT_MSK_PN_WAKEUP_TIMEOUT ((uint32)1U << 17U)
#define CAN_INT_MSK_MULTI_1                                                                        \
    (CAN_INT_MSK_BUS_OFF | CAN_INT_MSK_ERR | CAN_INT_MSK_TXW | CAN_INT_MSK_RXW)
#define CAN_INT_MSK_MULTI_2 (CAN_INT_MSK_BUS_OFF_DONE | CAN_INT_MSK_ERR_FAST)
#define CAN_INT_MSK_MULTI_ECC                                                                      \
    (CAN_INT_MSK_HOST_MEM_ERR | CAN_INT_MSK_CAN_MEM_ERR | CAN_INT_MSK_COR_MEM_ERR)
#define CAN_INT_MSK_MULTI_PN (CAN_INT_MSK_PN_WAKEUP_MATCH | CAN_INT_MSK_PN_WAKEUP_TIMEOUT)

#define CAN_INT_MSK_FLAG_BUS_OFF           ((uint32)1U << 2U)
#define CAN_INT_MSK_FLAG_ERR               ((uint32)1U << 1U)
#define CAN_INT_MSK_FLAG_TXW               ((uint32)1U << 17U)
#define CAN_INT_MSK_FLAG_RXW               ((uint32)1U << 16U)
#define CAN_INT_MSK_FLAG_BUS_OFF_DONE      ((uint32)1U << 19U)
#define CAN_INT_MSK_FLAG_ERR_FAST          ((uint32)1U << 20U)
#define CAN_INT_MSK_FLAG_SELF_WAKEUP       ((uint32)1U)
#define CAN_INT_MSK_FLAG_RXFIFO_FRAME      ((uint32)1U << 5U)
#define CAN_INT_MSK_FLAG_RXFIFO_WARNING    ((uint32)1U << 6U)
#define CAN_INT_MSK_FLAG_RXFIFO_OVERFLOW   ((uint32)1U << 7U)
#define CAN_INT_MSK_FLAG_HOST_MEM_ERR      ((uint32)1U << 19U)
#define CAN_INT_MSK_FLAG_CAN_MEM_ERR       ((uint32)1U << 18U)
#define CAN_INT_MSK_FLAG_COR_MEM_ERR       ((uint32)1U << 16U)
#define CAN_INT_MSK_FLAG_PN_WAKEUP_MATCH   ((uint32)1U << 16U)
#define CAN_INT_MSK_FLAG_PN_WAKEUP_TIMEOUT ((uint32)1U << 17U)
#define CAN_INT_MSK_FLAG_ALL_1                                                                     \
    (CAN_INT_MSK_FLAG_BUS_OFF | CAN_INT_MSK_FLAG_ERR | CAN_INT_MSK_FLAG_TXW |                      \
     CAN_INT_MSK_FLAG_RXW | CAN_INT_MSK_FLAG_BUS_OFF_DONE | CAN_INT_MSK_FLAG_ERR_FAST |            \
     CAN_INT_MSK_FLAG_SELF_WAKEUP)
#define CAN_INT_MSK_FLAG_ALL_ECC                                                                   \
    (CAN_INT_MSK_FLAG_HOST_MEM_ERR | CAN_INT_MSK_FLAG_CAN_MEM_ERR | CAN_INT_MSK_FLAG_COR_MEM_ERR)
#define CAN_INT_MSK_FLAG_ALL_PN                                                                    \
    (CAN_INT_MSK_FLAG_PN_WAKEUP_MATCH | CAN_INT_MSK_FLAG_PN_WAKEUP_TIMEOUT)

#define CAN_CAL_RX_MB_STD_MASK(Mask)           (((Mask) << CAN_ID_STD_SHIFT) & CAN_ID_STD_MASK)
#define CAN_CAL_RX_MB_EXT_MASK(Mask)           ((Mask) & CAN_ID_EXT_MASK)
#define CAN_RX_FIFO_OCUP_LAST_MB_NUM(RegVal)   (5U + ((((RegVal) + 1U) * 8U) >> 2U))
#define CAN_RXFIFO_INDIVIDUAL_MASK_NUM(RegVal) (7U + ((RegVal) << 1U))
#define CAN_RXFIFO_INDIVIDUAL_MASK_MAX_NUM     ((uint32)31U)
#define CAN_RXFIFO_FILTER_NUM(RegVal)          (((RegVal) + 1U) << 3U)

#define CAN_CODE_BUSY_MASK (0x01U)

#define CAN_RXFIFO_FRAME_AVAILABLE (5U)
#define CAN_RXFIFO_WARNING         (6U)
#define CAN_RXFIFO_OVERFLOW        (7U)

#define CAN_STATUS_ALL_MASK (0xDC00FF00U)

#define CAN_RAM_RX_FIFO_ADDR           (0xA80U)
#define CAN_RAM_RX_FIFO_LEN_IN_WORD    (6U)
#define CAN_RAM_MSK_ADDR               (0xAA0U)
#define CAN_RAM_MSK_LEN_IN_WORD        (4U)
#define CAN_RAM_RX_SMB_ADDR            (0xAB0U)
#define CAN_RAM_RX_SMB_LEN_IN_WORD     ((uint32)12U)
#define CAN_RAM_FD_SCRATCH_ADDR        (0xF28U)
#define CAN_RAM_FD_SCRATCH_LEN_IN_WORD ((uint32)54U)

#define CAN_ID_FILTER_MODE_A_RTR_MASK       ((uint32)1U << 31U)
#define CAN_ID_FILTER_MODE_A_IDE_MASK       ((uint32)1U << 30U)
#define CAN_ID_FILTER_MODE_A_EXT_ID_SHIFT   (1U)
#define CAN_ID_FILTER_MODE_A_STD_ID_SHIFT   (19U)
#define CAN_ID_FILTER_MODE_B_RTR_0_MASK     ((uint32)1U << 31U)
#define CAN_ID_FILTER_MODE_B_IDE_0_MASK     ((uint32)1U << 30U)
#define CAN_ID_FILTER_MODE_B_RTR_1_MASK     ((uint32)1U << 15U)
#define CAN_ID_FILTER_MODE_B_IDE_1_MASK     ((uint32)1U << 14U)
#define CAN_ID_FILTER_MODE_B_EXT_0_ID_SHIFT (1U)
#define CAN_ID_FILTER_MODE_B_STD_0_ID_SHIFT ((uint32)19U)
#define CAN_ID_FILTER_MODE_B_EXT_1_ID_SHIFT ((uint32)15U) /* right shift */
#define CAN_ID_FILTER_MODE_B_STD_1_ID_SHIFT (3U)
#define CAN_ID_FILTER_MODE_B_EXT_ID_MASK    (0x1FFF8000U)
#define CAN_ID_FILTER_MODE_B_STD_ID_MASK    (0x000007FFU)
#define CAN_ID_FILTER_MODE_B_INDEX_STEP     (2U)
#define CAN_ID_FILTER_MODE_C_EXT_0_ID_SHIFT (3U)
#define CAN_ID_FILTER_MODE_C_STD_0_ID_SHIFT ((uint32)21U)
#define CAN_ID_FILTER_MODE_C_EXT_1_ID_SHIFT (5U) /* right shift */
#define CAN_ID_FILTER_MODE_C_STD_1_ID_SHIFT ((uint32)13U)
#define CAN_ID_FILTER_MODE_C_EXT_2_ID_SHIFT ((uint32)13U) /* right shift */
#define CAN_ID_FILTER_MODE_C_STD_2_ID_SHIFT (5U)
#define CAN_ID_FILTER_MODE_C_EXT_3_ID_SHIFT ((uint32)21U) /* right shift */
#define CAN_ID_FILTER_MODE_C_STD_3_ID_SHIFT (3U)          /* right shift */
#define CAN_ID_FILTER_MODE_C_EXT_ID_MASK    (0x1FE00000U)
#define CAN_ID_FILTER_MODE_C_STD_ID_MASK    (0x000007F8U)
#define CAN_ID_FILTER_MODE_C_INDEX_STEP     (4U)

#define CAN_MB_SIZE_16              ((uint32)16U)
#define CAN_MB_SIZE_32              ((uint32)32U)
#define CAN_MB_SIZE_48              ((uint32)48U)
#define CAN_MB_SIZE_64              ((uint32)64U)
#define CAN_MB_PAYLOAD_SIZE(X)      ((uint32)1U << ((X) + 3U))
#define CAN_MB_PAYLOAD_SIZE_32      ((uint32)32U)
#define CAN_MB_PAYLOAD_SIZE_16      ((uint32)16U)
#define CAN_MB_PAYLOAD_SIZE_8       (8U)
#define CAN_MB_NONFD_PLAYLOAD_SIZE  (8U)
#define CAN_MB_CONFIG_FIELD_SIZE    (8U)
#define CAN_RAM_BLOCK_SIZE          ((uint32)512U)
#define CAN_INVALID_INACTIVE_MB_NUM (0xFFU)

#define CAN_INDEX_0     (0U)
#define CAN_INDEX_1     (1U)
#define CAN_INDEX_2     (2U)
#define CAN_INDEX_3     (3U)
#define CAN_INDEX_4     (4U)
#define CAN_INDEX_5     (5U)
#define CAN_INDEX_6     (6U)
#define CAN_INDEX_7     (7U)
#define CAN_INDEX_8     (8U)
#define CAN_INDEX_9     (9U)
#define CAN_INDEX_10    ((uint32)10U)
#define CAN_INDEX_11    ((uint32)11U)
#define CAN_INDEX_12    ((uint32)12U)
#define CAN_INDEX_13    ((uint32)13U)
#define CAN_INDEX_14    ((uint32)14U)
#define CAN_INDEX_15    ((uint32)15U)
#define CAN_2_BIT_MASK  (0x00000003U)
#define CAN_30_BIT_MASK (0x3FFFFFFFU)
#define CAN_32_BIT_MASK (0xFFFFFFFFU)
#ifdef DEV_ERROR_DETECT
    #define CAN_WAKEUP_MB_SIZE         (4U)
    #define CAN_ERF_ID_FILTER_EXT_NUM  ((uint32)64U)
    #define CAN_ENHANCED_RX_FIFO_DEPTH ((uint32)32U)
#endif

#define CAN_NUM_2       (2U)
#define CAN_DLC_NUM     ((uint32)16U)
#define CAN_DLC_SHIFT   ((uint32)16U)
#define CAN_RTR_MASK    (0x00100000U)
#define CAN_4_BIT_MASK  (0x0000000FU)
#define CAN_8_BIT_MASK  (0x000000FFU)
#define CAN_11_BIT_MASK (0x000007FFU)
#define CAN_29_BIT_MASK (0x1FFFFFFFU)

#define CAN27_MB_NUM           ((uint32)64U)
#define CAN27_RAM_SIZE_IN_BYTE ((uint32)1024U)
#define CAN27_RAM_SIZE_IN_WORD (CAN27_RAM_SIZE_IN_BYTE / 4U)
#define CAN01_MB_NUM           ((uint32)128U)
#define CAN01_RAM_SIZE_IN_BYTE ((uint32)2048U)
#define CAN01_RAM_SIZE_IN_WORD (CAN01_RAM_SIZE_IN_BYTE / 4U)
#if (CAN_INSTANCE_NUM > 2U)
#define CAN_GET_MB_NUM(Id)     (((Id) < CAN_ID_2) ? CAN01_MB_NUM : CAN27_MB_NUM)
#else
#define CAN_GET_MB_NUM(Id)     (CAN01_MB_NUM)
#endif
#define CAN_SIZE_16            ((uint32)16U)
#define CAN_MB_SIZE_96         ((uint32)96U)
#define CAN_MB_SIZE_128        ((uint32)128U)
#define CAN_MB_INT_NUM         ((uint32)10U) /*!< MB interrupt number */
#define CAN_MB0TO15_INT_NUM    (5U)

#define CAN_INT_MSK_FLAG_ALL_ERR (CAN_INT_MSK_FLAG_ERR | CAN_INT_MSK_FLAG_ERR_FAST)
#define CAN_INT_MSK_FLAG_ALL_BUSOFF_WARN                                                           \
    (CAN_INT_MSK_FLAG_BUS_OFF | CAN_INT_MSK_FLAG_BUS_OFF_DONE | CAN_INT_MSK_FLAG_TXW |             \
     CAN_INT_MSK_FLAG_RXW)

#define CAN_RAM_ENHANCED_RX_FIFO_ADDR        (0x2000U)
#define CAN_RAM_ENHANCED_RX_FIFO_LEN_IN_WORD ((uint32)19U)
#define CAN_ENHANCED_RXFIFO_STATUS_MASK      (0xF8000000U)

#define CAN_INT_MSK_ERXFIFO_UNDERFLOW      ((uint32)1U << 31U)
#define CAN_INT_MSK_ERXFIFO_OVERFLOW       ((uint32)1U << 30U)
#define CAN_INT_MSK_ERXFIFO_WATERMARK      ((uint32)1U << 29U)
#define CAN_INT_MSK_ERXFIFO_DATA_AVAILABLE ((uint32)1U << 28U)
#define CAN_INT_MSK_ALL_ERXFIFO                                                                    \
    (CAN_INT_MSK_ERXFIFO_UNDERFLOW | CAN_INT_MSK_ERXFIFO_OVERFLOW |                                \
     CAN_INT_MSK_ERXFIFO_WATERMARK | CAN_INT_MSK_ERXFIFO_DATA_AVAILABLE)
#define CAN_INT_MSK_FLAG_ERXFIFO_UNDERFLOW      (CAN_INT_MSK_ERXFIFO_UNDERFLOW)
#define CAN_INT_MSK_FLAG_ERXFIFO_OVERFLOW       (CAN_INT_MSK_ERXFIFO_OVERFLOW)
#define CAN_INT_MSK_FLAG_ERXFIFO_WATERMARK      (CAN_INT_MSK_ERXFIFO_WATERMARK)
#define CAN_INT_MSK_FLAG_ERXFIFO_DATA_AVAILABLE (CAN_INT_MSK_ERXFIFO_DATA_AVAILABLE)
#define CAN_INT_MSK_FLAG_ALL_ERXFIFO            (CAN_INT_MSK_ALL_ERXFIFO)

#define CAN_ERF_ID_FILTER_STD_ID_MASK     (CAN_11_BIT_MASK)
#define CAN_ERF_ID_FILTER_EXT_ID_MASK     (CAN_29_BIT_MASK)
#define CAN_ERF_ID_FILTER_STD_2_ID_SHIFT  ((uint32)16U)
#define CAN_ERF_ID_FILTER_STD_RTR_1_SHIFT ((uint32)11U)
#define CAN_ERF_ID_FILTER_STD_RTR_2_SHIFT ((uint32)27U)
#define CAN_ERF_ID_FILTER_EXT_RTR_SHIFT   ((uint32)29U)
#define CAN_ERF_ID_FILTER_TYPE_MASK       (CAN_2_BIT_MASK)
#define CAN_ERF_ID_FILTER_TYPE_SHIFT      ((uint32)30U)
#define CAN_ERF_ID_FILTER_NUM             ((uint32)128U)

#define CAN_MB_CS_IDE_MASK (0x00200000U)

#define CAN_MB_DATA_BYTE0_MASK  (0xFF000000U)
#define CAN_MB_DATA_BYTE1_MASK  (0x00FF0000U)
#define CAN_MB_DATA_BYTE2_MASK  (0x0000FF00U)
#define CAN_MB_DATA_BYTE3_MASK  (0x000000FFU)
#define CAN_MB_DATA_BYTE0_SHIFT ((uint32)24U)
#define CAN_MB_DATA_BYTE1_SHIFT ((uint32)16U)
#define CAN_MB_DATA_BYTE2_SHIFT (8U)

#if (1U == CAN_WAIT_MB_NOT_BUSY)
    #define CAN_CS_CODE_BUSY_MASK (0x01000000U)
#endif

#define CAN_ENHANCED_RXFIFO_INSTANCE_NUM (2U)

/** @} end of group Can_Private_MacroDefinition */

/** @defgroup Can_Private_TypeDefinition
 *  @{
 */

/**
 *  @brief CAN FD MB region type definition
 */
typedef enum
{
    CAN_FD_MB_REGION_0 = 0U, /*!< FD MB region 0*/
    CAN_FD_MB_REGION_1,      /*!< FD MB region 1*/
    CAN_FD_MB_REGION_2,      /*!< FD MB region 2*/
    CAN_FD_MB_REGION_3       /*!< FD MB region 3*/
} Can_FdMbRegionType;

typedef volatile struct
{
    union {
        struct
        {
            uint32 TIME_STAMP : HF_BITS_16; /* [15:0]                  */
            uint32 DLC        : HF_BITS_4;  /* [19:16]                 */
            uint32 RTR        : HF_BITS_1;  /* [20]                    */
            uint32 IDE        : HF_BITS_1;  /* [21]                    */
            uint32 SRR        : HF_BITS_1;  /* [22]                    */
            uint32 RSVD_23    : HF_BITS_1;  /* [23]                    */
            uint32 CODE       : HF_BITS_4;  /* [27:24]                 */
            uint32 RSVD_28    : HF_BITS_1;  /* [28]                    */
            uint32 ESI        : HF_BITS_1;  /* [29]                    */
            uint32 BRS        : HF_BITS_1;  /* [30]                    */
            uint32 EDL        : HF_BITS_1;  /* [31]                    */
        } BF;
        uint32 WORDVAL;
    } Config;

    /* 0x84*/
    union {
        struct
        {
            uint32 ID_EXTEND   : HF_BITS_18; /* [17:0]                  */
            uint32 ID_STANDARD : HF_BITS_11; /* [28:18]                 */
            uint32 PRIO        : HF_BITS_3;  /* [31:29]                 */
        } BF;
        uint32 WORDVAL;
    } Id;

    uint32 Data[CAN_SIZE_16];
} Can_MbType;

/**
 *  @brief CAN callback functions struct
 */
typedef struct
{
    Can_MbCbFuncType *MbCbf[CAN_MB_INT_NUM];       /*!< call back function for MB interrupts
        [CONSTRAINT]: The user must manually clear the MB interrupt flag in the callback function,
                      either by calling Can_GetMsgBuff (when reception is completed)
                      or Can_ClearMbIntStatus (when transmission is completed).
                      Otherwise, the MB interrupt will be repeatedly triggered. */
    Isr_CbFuncType *Cbf[(uint32)CAN_INT_ALL - 1U]; /*!< other call back functions */
} Can_CbFuncType;

/**
 * @brief CAN transmit message parameters type definition
 */
typedef struct
{
    const Can_MessageInfoType *MessInfo;
    uint32                     MsgId;
    const uint8               *MsgData;
} Can_TxMsgParamType;

/** @} end of group Can_Private_TypeDefinition */

/** @defgroup Can_Global_VariableDefinition
 *  @{
 */

/** @} end of group Can_Global_VariableDefinition */

/** @defgroup Can_Private_VariableDefinition
 *  @{
 */

static Reg_Can_BfType *const Can_RegBfPtr[CAN_INSTANCE_NUM] = {
    (Reg_Can_BfType *)CAN0_BASE_ADDR, /*!< CAN0 base address */
    (Reg_Can_BfType *)CAN1_BASE_ADDR, /*!< CAN1 base address */
#if (CAN_INSTANCE_NUM >= 6U)
    (Reg_Can_BfType *)CAN2_BASE_ADDR, /*!< CAN2 base address */
    (Reg_Can_BfType *)CAN3_BASE_ADDR, /*!< CAN3 base address */
    (Reg_Can_BfType *)CAN4_BASE_ADDR, /*!< CAN4 base address */
    (Reg_Can_BfType *)CAN5_BASE_ADDR, /*!< CAN5 base address */
#endif
#if (8U == CAN_INSTANCE_NUM)
    (Reg_Can_BfType *)CAN6_BASE_ADDR, /*!< CAN6 base address */
    (Reg_Can_BfType *)CAN7_BASE_ADDR  /*!< CAN7 base address */
#endif
};

static Reg_Can_WType *const Can_RegWPtr[CAN_INSTANCE_NUM] = {
    (Reg_Can_WType *)CAN0_BASE_ADDR, /*!< CAN0 base address */
    (Reg_Can_WType *)CAN1_BASE_ADDR, /*!< CAN1 base address */
#if (CAN_INSTANCE_NUM >= 6U)
    (Reg_Can_WType *)CAN2_BASE_ADDR, /*!< CAN2 base address */
    (Reg_Can_WType *)CAN3_BASE_ADDR, /*!< CAN3 base address */
    (Reg_Can_WType *)CAN4_BASE_ADDR, /*!< CAN4 base address */
    (Reg_Can_WType *)CAN5_BASE_ADDR, /*!< CAN5 base address */
#endif
#if (8U == CAN_INSTANCE_NUM)
    (Reg_Can_WType *)CAN6_BASE_ADDR, /*!< CAN6 base address */
    (Reg_Can_WType *)CAN7_BASE_ADDR  /*!< CAN7 base address */
#endif
};

static const uint32 Can_InterruptFlagMaskTable[(uint32)CAN_INT_ALL - 1U] = {
    CAN_INT_MSK_FLAG_BUS_OFF,               /* CAN_INT_BUS_OFF */
    CAN_INT_MSK_FLAG_ERR,                   /* CAN_INT_ERR */
    CAN_INT_MSK_FLAG_TXW,                   /* CAN_INT_TXW */
    CAN_INT_MSK_FLAG_RXW,                   /* CAN_INT_RXW */
    CAN_INT_MSK_FLAG_BUS_OFF_DONE,          /* CAN_INT_BUS_OFF_DONE */
    CAN_INT_MSK_FLAG_ERR_FAST,              /* CAN_INT_ERR_FAST */
    CAN_INT_MSK_FLAG_SELF_WAKEUP,           /* CAN_INT_SELF_WAKEUP */
    CAN_INT_MSK_FLAG_RXFIFO_FRAME,          /* CAN_INT_RXFIFO_FRAME */
    CAN_INT_MSK_FLAG_RXFIFO_WARNING,        /* CAN_INT_RXFIFO_WARNING */
    CAN_INT_MSK_FLAG_RXFIFO_OVERFLOW,       /* CAN_INT_RXFIFO_OVERFLOW */
    CAN_INT_MSK_FLAG_HOST_MEM_ERR,          /* CAN_INT_HOST_MEM_ERR */
    CAN_INT_MSK_FLAG_CAN_MEM_ERR,           /* CAN_INT_CAN_MEM_ERR */
    CAN_INT_MSK_FLAG_COR_MEM_ERR,           /* CAN_INT_COR_MEM_ERR */
    CAN_INT_MSK_FLAG_PN_WAKEUP_MATCH,       /* CAN_INT_PN_WAKEUP_MATCH */
    CAN_INT_MSK_FLAG_PN_WAKEUP_TIMEOUT,     /* CAN_INT_PN_WAKEUP_TIMEOUT */
    CAN_INT_MSK_FLAG_ERXFIFO_UNDERFLOW,     /* CAN_INT_ERXFIFO_UNDERFLOW */
    CAN_INT_MSK_FLAG_ERXFIFO_OVERFLOW,      /* CAN_INT_ERXFIFO_OVERFLOW */
    CAN_INT_MSK_FLAG_ERXFIFO_WATERMARK,     /* CAN_INT_ERXFIFO_WATERMARK */
    CAN_INT_MSK_FLAG_ERXFIFO_DATA_AVAILABLE /* CAN_INT_ERXFIFO_DATA_AVAILABLE */
};

static const uint32 Can_InterruptMaskTable[(uint32)CAN_INT_ALL - 1U] = {
    CAN_INT_MSK_BUS_OFF,               /* CAN_INT_BUS_OFF */
    CAN_INT_MSK_ERR,                   /* CAN_INT_ERR */
    CAN_INT_MSK_TXW,                   /* CAN_INT_TXW */
    CAN_INT_MSK_RXW,                   /* CAN_INT_RXW */
    CAN_INT_MSK_BUS_OFF_DONE,          /* CAN_INT_BUS_OFF_DONE */
    CAN_INT_MSK_ERR_FAST,              /* CAN_INT_ERR_FAST */
    CAN_INT_MSK_SELF_WAKEUP,           /* CAN_INT_SELF_WAKEUP */
    CAN_INT_MSK_RXFIFO_FRAME,          /* CAN_INT_RXFIFO_FRAME */
    CAN_INT_MSK_RXFIFO_WARNING,        /* CAN_INT_RXFIFO_WARNING */
    CAN_INT_MSK_RXFIFO_OVERFLOW,       /* CAN_INT_RXFIFO_OVERFLOW */
    CAN_INT_MSK_HOST_MEM_ERR,          /* CAN_INT_HOST_MEM_ERR */
    CAN_INT_MSK_CAN_MEM_ERR,           /* CAN_INT_CAN_MEM_ERR */
    CAN_INT_MSK_COR_MEM_ERR,           /* CAN_INT_COR_MEM_ERR */
    CAN_INT_MSK_PN_WAKEUP_MATCH,       /* CAN_INT_PN_WAKEUP_MATCH */
    CAN_INT_MSK_PN_WAKEUP_TIMEOUT,     /* CAN_INT_PN_WAKEUP_TIMEOUT */
    CAN_INT_MSK_ERXFIFO_UNDERFLOW,     /* CAN_INT_ERXFIFO_UNDERFLOW */
    CAN_INT_MSK_ERXFIFO_OVERFLOW,      /* CAN_INT_ERXFIFO_OVERFLOW */
    CAN_INT_MSK_ERXFIFO_WATERMARK,     /* CAN_INT_ERXFIFO_WATERMARK */
    CAN_INT_MSK_ERXFIFO_DATA_AVAILABLE /* CAN_INT_ERXFIFO_DATA_AVAILABLE */
};

/**
 * @brief CAN interrupt register address table
 */
static volatile uint32 *Can_RegAddrTable[(uint32)CAN_INT_ALL - 1U] = {
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};

static Can_CbFuncType Can_IsrCbFunc[CAN_INSTANCE_NUM] = {
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
#if (CAN_INSTANCE_NUM >= 6U)
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
#endif
#if (8U == CAN_INSTANCE_NUM)
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}},
    {{NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
      NULL_PTR}}
#endif
};

/**
 * @brief Register CAN_ESR1 buffer for each CAN instance.
 */
static uint32 Can_Esr1Buf[CAN_INSTANCE_NUM] = {
#if (8U == CAN_INSTANCE_NUM)
    0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U
#elif (6U == CAN_INSTANCE_NUM)
    0U, 0U, 0U, 0U,
    0U, 0U
#else
    0U, 0U
#endif
};

/**
 * @brief Interrupt status mask table for register CAN_ESR1.
 */
static uint32 Can_IntMaskStatus1[CAN_INSTANCE_NUM] = {
#if (8U == CAN_INSTANCE_NUM)
    0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U
#elif (6U == CAN_INSTANCE_NUM)
    0U, 0U, 0U, 0U,
    0U, 0U
#else
    0U, 0U
#endif
};

static uint32 Can_EnhancedFilterIdMap[CAN_ENHANCED_RXFIFO_INSTANCE_NUM][CAN_ERF_ID_FILTER_NUM] = {0};

/** @} end of group Can_Private_VariableDefinition */

/** @defgroup Can_Private_FunctionDeclaration
 *  @{
 */
static Common_ResultStatusType Can_EnterConfigMode(const Can_IdType Id);
static Common_ResultStatusType Can_ConfigInitHandle(const Can_IdType            Id,
                                                    const Can_ConfigType *const Config);
static Common_ResultStatusType Can_ConfigRxFifoInit(const Can_IdType                Id,
                                                    const Common_ControlStateType   RxFifoEn,
                                                    const Common_ControlStateType   FdEn,
                                                    const Can_RxFifoIdFilterNumType FilterNum,
                                                    const Can_RxFifoTransferType    TransferType);

static void Can_ComputeFifoModeATable(const Can_IdType Id, const uint32 Number,
                                      const Can_IdFilterType *const IdFilterTable);
static void Can_ComputeFifoModeBTable(const Can_IdType Id, const uint32 Number,
                                      const Can_IdFilterType *const IdFilterTable);
static void Can_ComputeFifoModeCTable(const Can_IdType Id, const uint32 Number,
                                      const Can_IdFilterType *const IdFilterTable);
LOCAL_INLINE Common_ResultStatusType Can_InactiveRxMbCode(const Can_IdType Id, const uint8 MbIdx,
                                                          Can_MbType *const MbAddr);
LOCAL_INLINE Common_ResultStatusType Can_InactiveTxMbCode(const Can_IdType Id, const uint8 MbIdx,
                                                          Can_MbType *const MbAddr);
LOCAL_INLINE Common_ResultStatusType Can_InactiveMbCode(const Can_IdType Id, const uint8 MbIdx,
                                                        Can_MbType *const MbAddr);
LOCAL_INLINE Common_ResultStatusType Can_SetCommonIntMask(const Can_IdType         Id,
                                                          const Can_IntType        IntType,
                                                          const Common_IntMaskType IntMask);
LOCAL_INLINE void Can_SetAllIntMask(const Can_IdType Id, const Common_IntMaskType IntMask);
static Common_FlagStatusType   Can_GetMbIntStatus(const Can_IdType Id, const uint8 MbIdx);
static uint32                  Can_ComputePayloadSize(const uint32 DlcValue);
static void                    Can_ComputeDlcAndDataSize(const uint32 DataLen, uint32 *const Dlc,
                                                         uint32 *const DataSize);
static Common_ResultStatusType Can_CheckMbId(const Can_IdType Id, const uint8 MbIdx);
LOCAL_INLINE uint32            Can_GetNoOfRxFIFOIndividualMask(const Can_IdType Id);
static Common_ResultStatusType Can_EnterFreezeMode(const Can_IdType Id);
static Common_ResultStatusType Can_ExitFreezeMode(const Can_IdType Id);
LOCAL_INLINE void              Can_DisableEnterFreezeOnMemError(const Can_IdType Id);
static uint8  Can_GetPayloadSize(const Can_IdType Id, const Can_FdMbRegionType Region);
static uint32 Can_GetMaxMbNumLimit(const Can_IdType Id);
static Common_ResultStatusType       Can_GetMbAddr(const Can_IdType Id, const uint8 MbIdx,
                                                   Can_FdMbRegionType *const Region,
                                                   Can_MbType **const        Addr);
static Common_ResultStatusType       Can_SetTxMb(const Can_IdType Id, const uint8 MbIdx,
                                                 const Can_TxMsgParamType *const TxMsgParam,
                                                 const uint32 Code, const uint8 LocalPrio);
static Common_ResultStatusType       Can_SetRxMb(const Can_IdType Id, const uint8 MbIdx,
                                                 const Can_MsgIdType IdType, const uint32 MsgId,
                                                 const uint32 Code);
static void                          Can_ClearRam(const Can_IdType Id);
LOCAL_INLINE uint32                  Can_GetSwapBytesInWordIndex(const uint32 Index);
LOCAL_INLINE Common_ResultStatusType Can_CopyMbBuff(const Can_IdType Id, const uint8 MbIdx,
                                                    const Can_MbType *const InMbAddr,
                                                    Can_MbType *const       OutMbAddr,
                                                    const uint32            PayloadSize);
LOCAL_INLINE void Can_ParseMbBuff(const Can_MbType *const MbAddr, Can_MsgBufType *const MsgBuff,
                                  const uint32 PayloadSize);

static void Can_SetEnhancedRxFifoFilter(const Can_IdType                      Id,
                                        const Can_EnhancedIdFilterType *const IdFilterTable);
static void Can_ErfHandler(const Can_IdType Id);
static void Can_BusOffHandler(const Can_IdType Id);
static void Can_ErrHandler(const Can_IdType Id);
static void Can_PnWakeHandler(const Can_IdType Id);
static void Can_SelfWakeupHandler(const Can_IdType Id);
static void Can_EccHandler(const Can_IdType Id);
static void Can_Mb0To15Handler(const Can_IdType Id, const Can_MbIntType MbIntType);
static void Can_Mb16To31Handler(const Can_IdType Id, const Can_MbIntType MbIntType);
static void Can_Mb32To47Handler(const Can_IdType Id, const Can_MbIntType MbIntType);
static void Can_Mb48To63Handler(const Can_IdType Id, const Can_MbIntType MbIntType);
static void Can_Mb64To95Handler(const Can_IdType Id, const Can_MbIntType MbIntType);
static void Can_Mb96To127Handler(const Can_IdType Id, const Can_MbIntType MbIntType);

void Can0_Erf_DriverIrqHandler(void);
void Can0_BusOff_DriverIrqHandler(void);
void Can0_Err_DriverIrqHandler(void);
void Can0_PnWake_DriverIrqHandler(void);
void Can0_Mb0_DriverIrqHandler(void);
void Can0_Mb1_DriverIrqHandler(void);
void Can0_Mb2To3_DriverIrqHandler(void);
void Can0_Mb4To7_DriverIrqHandler(void);
void Can0_Mb8To15_DriverIrqHandler(void);
void Can0_Mb16To31_DriverIrqHandler(void);
void Can0_Mb32To47_DriverIrqHandler(void);
void Can0_Mb48To63_DriverIrqHandler(void);
void Can0_Mb64To95_DriverIrqHandler(void);
void Can0_Mb96To127_DriverIrqHandler(void);
void Can1_Erf_DriverIrqHandler(void);
void Can1_BusOff_DriverIrqHandler(void);
void Can1_Err_DriverIrqHandler(void);
void Can1_PnWake_DriverIrqHandler(void);
void Can1_Mb0_DriverIrqHandler(void);
void Can1_Mb1_DriverIrqHandler(void);
void Can1_Mb2To3_DriverIrqHandler(void);
void Can1_Mb4To7_DriverIrqHandler(void);
void Can1_Mb8To15_DriverIrqHandler(void);
void Can1_Mb16To31_DriverIrqHandler(void);
void Can1_Mb32To47_DriverIrqHandler(void);
void Can1_Mb48To63_DriverIrqHandler(void);
void Can1_Mb64To95_DriverIrqHandler(void);
void Can1_Mb96To127_DriverIrqHandler(void);
#if (CAN_INSTANCE_NUM >= 6U)
void Can2_BusOff_DriverIrqHandler(void);
void Can2_Err_DriverIrqHandler(void);
void Can2_PnWake_DriverIrqHandler(void);
void Can2_Mb0_DriverIrqHandler(void);
void Can2_Mb1_DriverIrqHandler(void);
void Can2_Mb2To3_DriverIrqHandler(void);
void Can2_Mb4To7_DriverIrqHandler(void);
void Can2_Mb8To15_DriverIrqHandler(void);
void Can2_Mb16To31_DriverIrqHandler(void);
void Can2_Mb32To47_DriverIrqHandler(void);
void Can2_Mb48To63_DriverIrqHandler(void);
void Can3_BusOff_DriverIrqHandler(void);
void Can3_Err_DriverIrqHandler(void);
void Can3_PnWake_DriverIrqHandler(void);
void Can3_Mb0_DriverIrqHandler(void);
void Can3_Mb1_DriverIrqHandler(void);
void Can3_Mb2To3_DriverIrqHandler(void);
void Can3_Mb4To7_DriverIrqHandler(void);
void Can3_Mb8To15_DriverIrqHandler(void);
void Can3_Mb16To31_DriverIrqHandler(void);
void Can3_Mb32To47_DriverIrqHandler(void);
void Can3_Mb48To63_DriverIrqHandler(void);
void Can4_BusOff_DriverIrqHandler(void);
void Can4_Err_DriverIrqHandler(void);
void Can4_PnWake_DriverIrqHandler(void);
void Can4_Mb0_DriverIrqHandler(void);
void Can4_Mb1_DriverIrqHandler(void);
void Can4_Mb2To3_DriverIrqHandler(void);
void Can4_Mb4To7_DriverIrqHandler(void);
void Can4_Mb8To15_DriverIrqHandler(void);
void Can4_Mb16To31_DriverIrqHandler(void);
void Can4_Mb32To47_DriverIrqHandler(void);
void Can4_Mb48To63_DriverIrqHandler(void);
void Can5_BusOff_DriverIrqHandler(void);
void Can5_Err_DriverIrqHandler(void);
void Can5_PnWake_DriverIrqHandler(void);
void Can5_Mb0_DriverIrqHandler(void);
void Can5_Mb1_DriverIrqHandler(void);
void Can5_Mb2To3_DriverIrqHandler(void);
void Can5_Mb4To7_DriverIrqHandler(void);
void Can5_Mb8To15_DriverIrqHandler(void);
void Can5_Mb16To31_DriverIrqHandler(void);
void Can5_Mb32To47_DriverIrqHandler(void);
void Can5_Mb48To63_DriverIrqHandler(void);
#endif
#if (8U == CAN_INSTANCE_NUM)
void Can6_BusOff_DriverIrqHandler(void);
void Can6_Err_DriverIrqHandler(void);
void Can6_PnWake_DriverIrqHandler(void);
void Can6_Mb0_DriverIrqHandler(void);
void Can6_Mb1_DriverIrqHandler(void);
void Can6_Mb2To3_DriverIrqHandler(void);
void Can6_Mb4To7_DriverIrqHandler(void);
void Can6_Mb8To15_DriverIrqHandler(void);
void Can6_Mb16To31_DriverIrqHandler(void);
void Can6_Mb32To47_DriverIrqHandler(void);
void Can6_Mb48To63_DriverIrqHandler(void);
void Can7_BusOff_DriverIrqHandler(void);
void Can7_Err_DriverIrqHandler(void);
void Can7_PnWake_DriverIrqHandler(void);
void Can7_Mb0_DriverIrqHandler(void);
void Can7_Mb1_DriverIrqHandler(void);
void Can7_Mb2To3_DriverIrqHandler(void);
void Can7_Mb4To7_DriverIrqHandler(void);
void Can7_Mb8To15_DriverIrqHandler(void);
void Can7_Mb16To31_DriverIrqHandler(void);
void Can7_Mb32To47_DriverIrqHandler(void);
void Can7_Mb48To63_DriverIrqHandler(void);
#endif

/** @} end of group Can_Private_FunctionDeclaration */

/** @defgroup Can_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      Enter config mode of CAN module. This function will do soft reset for CAN module.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to enter config mode
 * @retval     COMMON_SUCC: successfully enter config mode
 *
 */
static Common_ResultStatusType Can_EnterConfigMode(const Can_IdType Id)
{
    volatile uint32         Count = 0U;
    Common_ResultStatusType RetVal;
    Reg_Can_BfType *const   CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    RetVal = Can_EnterFreezeMode(Id);
    if (COMMON_SUCC != RetVal)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        /* soft reset */
        CanBfPtr->CAN_MCR.SOFTRST = 1U;
        while (Count < CAN_TIMEOUT_WAIT_CNT_2)
        {
            Count++;
            if (0U == (uint32)CanBfPtr->CAN_MCR.SOFTRST)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
        if (Count >= CAN_TIMEOUT_WAIT_CNT_2)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            /* Do nothing */
        }
    }
    return RetVal;
}

/**
 * @brief      Initializes the CAN peripheral.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Config: points to the configuration struct
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to init CAN configurations.
 * @retval     COMMON_SUCC: successfully init CAN configurations.
 *
 */
static Common_ResultStatusType Can_ConfigInitHandle(const Can_IdType            Id,
                                                    const Can_ConfigType *const Config)
{
    uint32                  RegVal;
    Common_ResultStatusType RetVal;
    Reg_Can_BfType *const   CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

#if (1U == CAN_ABORT_EN)
    CanBfPtr->CAN_MCR.AEN = 1U;
#else
    CanBfPtr->CAN_MCR.AEN = 0U;
#endif

    /* clear ram */
    Can_ClearRam(Id);

    /* Disable all MB interrupts */
    CanWPtr->CAN_IMASK1 = 0U;
    CanWPtr->CAN_IMASK2 = 0U;
    /* Clear all MB interrupt flags */
    CanWPtr->CAN_IFLAG1 = CAN_32_BIT_MASK;
    CanWPtr->CAN_IFLAG2 = CAN_32_BIT_MASK;

    /* Clear all error interrupt flags */
    CanWPtr->CAN_ESR1 = CAN_INT_MSK_FLAG_ALL_1;
    CanWPtr->CAN_ERRSR = CAN_INT_MSK_FLAG_ALL_ECC;
    CanWPtr->CAN_WU_MTC = CAN_INT_MSK_FLAG_ALL_PN;

    /* set FD */
    CanBfPtr->CAN_MCR.FDEN = (uint32)(Config->FdEn);

    CanBfPtr->CAN_MCR.IRMQ = 1U;

    /* Enable the use of extended bit time definitions */
    CanBfPtr->CAN_CBT.BTF = (uint32)(Config->FdEn);

    /* Disable Transmission Delay Compensation by default */
    CanWPtr->CAN_FDCTRL &= (uint32)(~(CAN_FDCTRL_TDCFAIL_MASK | CAN_FDCTRL_TDCEN_MASK));

    /* enables the CAN FD protocol according to ISO specification (ISO 11898-1)*/
    CanBfPtr->CAN_CTRL2.ISOCANFDEN = (uint32)(Config->FdEn);

    if (COMMON_ENABLE == Config->FdEn)
    {
        /* set payload */
        RegVal = CanWPtr->CAN_FDCTRL;
        RegVal &= (~(CAN_FDCTRL_TDCFAIL_MASK | CAN_FDCTRL_MBDSR0_MASK | CAN_FDCTRL_MBDSR1_MASK));
        RegVal |=
            (((uint32)(Config->Payload0) << CAN_FDCTRL_MBDSR0_SHIFT) & CAN_FDCTRL_MBDSR0_MASK);
        RegVal |=
            (((uint32)(Config->Payload1) << CAN_FDCTRL_MBDSR1_SHIFT) & CAN_FDCTRL_MBDSR1_MASK);

        if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
        {
            RegVal &=
                (~(CAN_FDCTRL_TDCFAIL_MASK | CAN_FDCTRL_MBDSR2_MASK | CAN_FDCTRL_MBDSR3_MASK));
            RegVal |=
                (((uint32)(Config->Payload2) << CAN_FDCTRL_MBDSR2_SHIFT) & CAN_FDCTRL_MBDSR2_MASK);
            RegVal |=
                (((uint32)(Config->Payload3) << CAN_FDCTRL_MBDSR3_SHIFT) & CAN_FDCTRL_MBDSR3_MASK);
        }
        else
        {
            /* Do nothing */
        }
        CanWPtr->CAN_FDCTRL = RegVal;

        /* set FD timing */
        RetVal = Can_SetFdArbBitTiming(Id, &(Config->BitTiming));
        if (COMMON_SUCC == RetVal)
        {
            RetVal = Can_SetFdDataBitTiming(Id, &(Config->BitTimingFdData));
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* set CAN timing */
        RetVal = Can_SetStdBitTiming(Id, &(Config->BitTiming));
    }
    return RetVal;
}

/**
 * @brief      Rx fifo init configuration
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  RxFifoEn: Enable/disable Rx FIFO
 * @param[in]  FdEn: Enable/disable CAN FD
 * @param[in]  FilterNum: specific Rx FIFO ID filter number
 * @param[in]  TransferType: RxFIFO transfer type
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_ERR: something error, fail to init Rx FIFO configuration.
 * @retval     COMMON_SUCC: successfully init Rx FIFO configuration.
 *
 */
static Common_ResultStatusType Can_ConfigRxFifoInit(const Can_IdType                Id,
                                                    const Common_ControlStateType   RxFifoEn,
                                                    const Common_ControlStateType   FdEn,
                                                    const Can_RxFifoIdFilterNumType FilterNum,
                                                    const Can_RxFifoTransferType    TransferType)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;
    Reg_Can_BfType *const   CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    if (COMMON_ENABLE == RxFifoEn)
    {
        if (COMMON_DISABLE == FdEn)
        {
            /* Enable RX FIFO */
            CanBfPtr->CAN_MCR.RFEN = 1U;

            /* Set the number of the RX FIFO filters needed */
            CanBfPtr->CAN_CTRL2.RFFN = (uint32)FilterNum;

            CanBfPtr->CAN_MCR.DMAE = (uint32)TransferType;

            /* RX FIFO global mask, take in consideration all filter fields*/
            CanWPtr->CAN_RXFGMASK = CAN_32_BIT_MASK;
        }
        else
        {
            RetVal = COMMON_ERR;
        }
    }
    else
    {
        /* Disable RX FIFO */
        CanBfPtr->CAN_MCR.RFEN = 0U;

        if (CAN_RXFIFO_DMA == TransferType)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            /* Do nothing */
        }
    }
    return RetVal;
}

/**
 * @brief      Calculate the filter Table value of filter mode A
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Number: Filter number
 * @param[in]  IdFilterTable: points to the ID filter table
 *
 * @return     None
 *
 * @note
 *       The number of elements in the ID filter table is defined by the
 *       following formula:
 *       - for Format A: the number of Rx FIFO ID filters
 *
 *       Each Element in the ID filter table specifies an ID to be used as
 *       acceptance criteria for the FIFO as follows:
 *       - for Format A: In the standard frame Format, bits 10 to 0 of the ID
 *         are used for frame identification. In the extended frame Format, bits
 *         28 to 0 are used.
 *
 */
static void Can_ComputeFifoModeATable(const Can_IdType Id, const uint32 Number,
                                      const Can_IdFilterType *const IdFilterTable)
{
    Reg_Can_WType *const   CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32                 Index;
    uint32                 Val;
    volatile uint32 *const FilterTable = &(CanWPtr->CAN_MB[CAN_INDEX_6].CS);

    for (Index = 0U; Index < Number; Index++)
    {
        Val = 0U;
        if (COMMON_SET == IdFilterTable[Index].IsRemoteFrame)
        {
            Val = CAN_ID_FILTER_MODE_A_RTR_MASK;
        }
        else
        {
            /* Do nothing */
        }
        if (COMMON_SET == IdFilterTable[Index].IsExtendedFrame)
        {
            Val |= CAN_ID_FILTER_MODE_A_IDE_MASK;
            FilterTable[Index] =
                Val |
                ((IdFilterTable[Index].Id << CAN_ID_FILTER_MODE_A_EXT_ID_SHIFT) & CAN_30_BIT_MASK);
        }
        else
        {
            FilterTable[Index] =
                Val |
                ((IdFilterTable[Index].Id << CAN_ID_FILTER_MODE_A_STD_ID_SHIFT) & CAN_30_BIT_MASK);
        }
    }
}

/**
 * @brief      Calculate the filter Table value of filter mode B
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Number: Filter number
 * @param[in]  IdFilterTable: points to the ID filter table
 *
 * @return     None
 *
 * @note
 *       The number of elements in the ID filter table is defined by the
 *       following formula:
 *       - for Format B: twice the number of Rx FIFO ID filters
 *       The user must provide the exact number of elements in order to avoid
 *       any misconfiguration.
 *
 *       Each Element in the ID filter table specifies an ID to be used as
 *       acceptance criteria for the FIFO as follows:
 *       - for Format B: In the standard frame Format, bits 10 to 0 of the ID
 *         are used for frame identification. In the extended frame Format, only
 *         the 14 most significant bits (28 to 15) of the ID are compared to the
 *         14 most significant bits (28 to 15) of the received ID.
 *
 */
static void Can_ComputeFifoModeBTable(const Can_IdType Id, const uint32 Number,
                                      const Can_IdFilterType *const IdFilterTable)
{
    Reg_Can_WType *const   CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32                 FilterIndex;
    uint32                 IdFilterIndex = 0U;
    uint32                 Value1;
    uint32                 Value2;
    volatile uint32 *const FilterTable = &(CanWPtr->CAN_MB[CAN_INDEX_6].CS);

    for (FilterIndex = 0U; FilterIndex < Number; FilterIndex++)
    {
        Value1 = 0U;
        Value2 = 0U;

        if (COMMON_SET == IdFilterTable[IdFilterIndex].IsRemoteFrame)
        {
            Value1 = CAN_ID_FILTER_MODE_B_RTR_0_MASK;
        }
        else
        {
            /* Do nothing */
        }
        if (COMMON_SET == IdFilterTable[IdFilterIndex + CAN_INDEX_1].IsRemoteFrame)
        {
            Value2 = CAN_ID_FILTER_MODE_B_RTR_1_MASK;
        }
        else
        {
            /* Do nothing */
        }
        if (COMMON_SET == IdFilterTable[IdFilterIndex].IsExtendedFrame)
        {
            Value1 |= CAN_ID_FILTER_MODE_B_IDE_0_MASK;

            FilterTable[FilterIndex] =
                Value1 | ((IdFilterTable[IdFilterIndex].Id & CAN_ID_FILTER_MODE_B_EXT_ID_MASK)
                          << CAN_ID_FILTER_MODE_B_EXT_0_ID_SHIFT);
        }
        else
        {
            FilterTable[FilterIndex] =
                Value1 | ((IdFilterTable[IdFilterIndex].Id & CAN_ID_FILTER_MODE_B_STD_ID_MASK)
                          << CAN_ID_FILTER_MODE_B_STD_0_ID_SHIFT);
        }
        if (COMMON_SET == IdFilterTable[IdFilterIndex + CAN_INDEX_1].IsExtendedFrame)
        {
            Value2 |= CAN_ID_FILTER_MODE_B_IDE_1_MASK;
            FilterTable[FilterIndex] |= Value2 | ((IdFilterTable[IdFilterIndex + CAN_INDEX_1].Id &
                                                   CAN_ID_FILTER_MODE_B_EXT_ID_MASK) >>
                                                  CAN_ID_FILTER_MODE_B_EXT_1_ID_SHIFT);
        }
        else
        {
            FilterTable[FilterIndex] |=
                Value2 +
                ((IdFilterTable[IdFilterIndex + CAN_INDEX_1].Id & CAN_ID_FILTER_MODE_B_STD_ID_MASK)
                 << CAN_ID_FILTER_MODE_B_STD_1_ID_SHIFT);
        }
        IdFilterIndex = IdFilterIndex + CAN_ID_FILTER_MODE_B_INDEX_STEP;
    }
}

/**
 * @brief      Calculate the filter Table value of filter mode C
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Number: Filter number
 * @param[in]  IdFilterTable: points to the ID filter table
 *
 * @return     None
 *
 * @note
 *       - for Format C: four times the number of Rx FIFO ID filters
 *       The user must provide the exact number of elements in order to avoid
 *       any misconfiguration.
 *
 *       Each Element in the ID filter table specifies an ID to be used as
 *       acceptance criteria for the FIFO as follows:
 *       - for Format C: In both standard and extended frame formats, only the 8
 *         most significant bits(10 to 3 for standard, 28 to 21 for extended) of
 *         the ID are compared to the 8 most significant bits (10 to 3 for
 *         standard, 28 to 21 for extended) of the received ID.
 *
 */
static void Can_ComputeFifoModeCTable(const Can_IdType Id, const uint32 Number,
                                      const Can_IdFilterType *const IdFilterTable)
{
    Reg_Can_WType *const   CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32                 FilterIndex;
    uint32                 IdFilterIndex = 0U;
    volatile uint32 *const FilterTable = &(CanWPtr->CAN_MB[CAN_INDEX_6].CS);
    for (FilterIndex = 0U; FilterIndex < Number; FilterIndex++)
    {
        if (COMMON_SET == IdFilterTable[IdFilterIndex].IsExtendedFrame)
        {
            FilterTable[FilterIndex] |=
                ((IdFilterTable[IdFilterIndex].Id & CAN_ID_FILTER_MODE_C_EXT_ID_MASK)
                 << CAN_ID_FILTER_MODE_C_EXT_0_ID_SHIFT);
        }
        else
        {
            FilterTable[FilterIndex] |=
                ((IdFilterTable[IdFilterIndex].Id & CAN_ID_FILTER_MODE_C_STD_ID_MASK)
                 << CAN_ID_FILTER_MODE_C_STD_0_ID_SHIFT);
        }
        if (COMMON_SET == IdFilterTable[IdFilterIndex + CAN_INDEX_1].IsExtendedFrame)
        {
            FilterTable[FilterIndex] |= ((IdFilterTable[IdFilterIndex + CAN_INDEX_1].Id &
                                          CAN_ID_FILTER_MODE_C_EXT_ID_MASK) >>
                                         CAN_ID_FILTER_MODE_C_EXT_1_ID_SHIFT);
        }
        else
        {
            FilterTable[FilterIndex] |=
                ((IdFilterTable[IdFilterIndex + CAN_INDEX_1].Id & CAN_ID_FILTER_MODE_C_STD_ID_MASK)
                 << CAN_ID_FILTER_MODE_C_STD_1_ID_SHIFT);
        }
        if (COMMON_SET == IdFilterTable[IdFilterIndex + CAN_INDEX_2].IsExtendedFrame)
        {
            FilterTable[FilterIndex] |= ((IdFilterTable[IdFilterIndex + CAN_INDEX_2].Id &
                                          CAN_ID_FILTER_MODE_C_EXT_ID_MASK) >>
                                         CAN_ID_FILTER_MODE_C_EXT_2_ID_SHIFT);
        }
        else
        {
            FilterTable[FilterIndex] |=
                ((IdFilterTable[IdFilterIndex + CAN_INDEX_2].Id & CAN_ID_FILTER_MODE_C_STD_ID_MASK)
                 << CAN_ID_FILTER_MODE_C_STD_2_ID_SHIFT);
        }
        if (COMMON_SET == IdFilterTable[IdFilterIndex + CAN_INDEX_3].IsExtendedFrame)
        {
            FilterTable[FilterIndex] |= ((IdFilterTable[IdFilterIndex + CAN_INDEX_3].Id &
                                          CAN_ID_FILTER_MODE_C_EXT_ID_MASK) >>
                                         CAN_ID_FILTER_MODE_C_EXT_3_ID_SHIFT);
        }
        else
        {
            FilterTable[FilterIndex] |= ((IdFilterTable[IdFilterIndex + CAN_INDEX_3].Id &
                                          CAN_ID_FILTER_MODE_C_STD_ID_MASK) >>
                                         CAN_ID_FILTER_MODE_C_STD_3_ID_SHIFT);
        }
        IdFilterIndex = IdFilterIndex + CAN_ID_FILTER_MODE_C_INDEX_STEP;
    }
}

/**
 * @brief      Inactive Rx MB code
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  MbAddr: MB address
 *
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to set rx code inactive
 * @retval     COMMON_SUCC: successfully set rx code inactive
 *
 */
LOCAL_INLINE Common_ResultStatusType Can_InactiveRxMbCode(const Can_IdType Id, const uint8 MbIdx,
                                                          Can_MbType *const MbAddr)
{
    Common_ResultStatusType RetVal;
    volatile uint32         Count = 0U;
    /* wait until it is not busy */
    while (Count < CAN_TIMEOUT_WAIT_CNT_3)
    {
        Count++;
        if (0U == ((uint32)(MbAddr->Config.BF.CODE) & CAN_CODE_BUSY_MASK))
        {
            break;
        }
        else
        {
            /* Do nothing */
        }
    }
    if (Count >= CAN_TIMEOUT_WAIT_CNT_3)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        MbAddr->Config.BF.CODE = (uint32)CAN_MB_RX_INACTIVE;

        RetVal = Can_ClearMbIntStatus(Id, (uint32)MbIdx);
    }
    return RetVal;
}

/**
 * @brief      Inactive Tx MB code
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  MbAddr: MB address
 *
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to set tx code inactive
 * @retval     COMMON_SUCC: successfully set tx code inactive
 *
 */
LOCAL_INLINE Common_ResultStatusType Can_InactiveTxMbCode(const Can_IdType Id, const uint8 MbIdx,
                                                          Can_MbType *const MbAddr)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;
    Common_IntStatusType    MbIntStatus;
    volatile uint32         Count = 0U;

#if (1U == CAN_ABORT_EN)
    MbAddr->Config.BF.CODE = (uint32)CAN_MB_TX_ABORT;

    /* wait until abort is completed */
    while (Count < CAN_TIMEOUT_WAIT_CNT_3)
    {
        Count++;
        MbIntStatus = Can_GetMbIntStatus(Id, MbIdx);
        if (COMMON_SET == MbIntStatus)
        {
            break;
        }
        else
        {
            /* Do nothing */
        }
    }
    if (Count >= CAN_TIMEOUT_WAIT_CNT_3)
    {
        RetVal = COMMON_ERR;
    }
    else /* COMMON_SUCC == RetVal */
    {
        if ((uint32)CAN_MB_TX_ABORT == (uint32)MbAddr->Config.BF.CODE)
        {
            MbAddr->Config.BF.CODE = (uint32)CAN_MB_TX_INACTIVE;
        }
        else
        {
            /* Do nothing */
        }
    }

#else
    MbAddr->Config.BF.CODE = (uint32)CAN_MB_TX_INACTIVE;
#endif
    if (COMMON_SUCC == RetVal)
    {
        RetVal = Can_ClearMbIntStatus(Id, (uint32)MbIdx);
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Inactive MB code
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  MbAddr: MB address
 *
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to set MB code inactive
 * @retval     COMMON_SUCC: successfully set MB code inactive
 *
 */
LOCAL_INLINE Common_ResultStatusType Can_InactiveMbCode(const Can_IdType Id, const uint8 MbIdx,
                                                        Can_MbType *const MbAddr)
{
    uint32                  Code;
    Common_ResultStatusType RetVal;
    /* ignore the busy status */
    Code = (uint32)(MbAddr->Config.BF.CODE) & (uint32)(~(uint32)CAN_CODE_BUSY_MASK);

    /* MB is already inactive */
    if (((uint32)CAN_MB_RX_INACTIVE == Code) || ((uint32)CAN_MB_TX_INACTIVE == Code) ||
        ((uint32)CAN_MB_TX_ABORT == Code))
    {
        RetVal = COMMON_SUCC;
    }
    else if (((uint32)CAN_MB_RX_FULL == Code) || ((uint32)CAN_MB_RX_EMPTY == Code) ||
             ((uint32)CAN_MB_RX_OVERRUN == Code) || ((uint32)CAN_MB_RX_RANSWER == Code))
    {
        RetVal = Can_InactiveRxMbCode(Id, MbIdx, MbAddr);
    }
    else if (((uint32)CAN_MB_TX_DATA_REMOTE == Code) || ((uint32)CAN_MB_TX_TANSWER == Code))
    {
        RetVal = Can_InactiveTxMbCode(Id, MbIdx, MbAddr);
    }
    else
    {
        /* Should not get here in normal */
        RetVal = COMMON_ERR;
    }
    return RetVal;
}

/**
 * @brief     Mask/unmask interrupts wrapper for general purpose.
 *
 * @param[in] Id: select the CAN ID
 * @param[in] IntType: interrupt to be masked/unmasked.
 * @param[in] IntMask: COMMON_MASK/COMMON_UNMASK
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_ERR: some error
 * @retval    COMMON_SUCC: success
 */
LOCAL_INLINE Common_ResultStatusType Can_SetCommonIntMask(const Can_IdType         Id,
                                                          const Can_IntType        IntType,
                                                          const Common_IntMaskType IntMask)
{
    uint32                  TxWarnIntMask;
    uint32                  RxWarnIntMask;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    Reg_Can_BfType *const   CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    volatile uint32        *RegAddr;
    const uint32            SavedEcrWre = CanBfPtr->CAN_CTRL2.ECRWRE;
    const uint32            SavedEcrWrDis = CanBfPtr->CAN_MECR.ECRWRDIS;

    Can_RegAddrTable[CAN_INT_BUS_OFF] = &CanWPtr->CAN_CTRL1;
    Can_RegAddrTable[CAN_INT_ERR] = &CanWPtr->CAN_CTRL1;
    Can_RegAddrTable[CAN_INT_TXW] = &CanWPtr->CAN_CTRL1;
    Can_RegAddrTable[CAN_INT_RXW] = &CanWPtr->CAN_CTRL1;
    Can_RegAddrTable[CAN_INT_BUS_OFF_DONE] = &CanWPtr->CAN_CTRL2;
    Can_RegAddrTable[CAN_INT_ERR_FAST] = &CanWPtr->CAN_CTRL2;
    Can_RegAddrTable[CAN_INT_SELF_WAKEUP] = &CanWPtr->CAN_MCR;
    Can_RegAddrTable[CAN_INT_RXFIFO_FRAME] = &CanWPtr->CAN_IMASK1;
    Can_RegAddrTable[CAN_INT_RXFIFO_WARNING] = &CanWPtr->CAN_IMASK1;
    Can_RegAddrTable[CAN_INT_RXFIFO_OVERFLOW] = &CanWPtr->CAN_IMASK1;
    Can_RegAddrTable[CAN_INT_HOST_MEM_ERR] = &CanWPtr->CAN_MECR;
    Can_RegAddrTable[CAN_INT_CAN_MEM_ERR] = &CanWPtr->CAN_MECR;
    Can_RegAddrTable[CAN_INT_COR_MEM_ERR] = &CanWPtr->CAN_MECR;
    Can_RegAddrTable[CAN_INT_PN_WAKEUP_MATCH] = &CanWPtr->CAN_CTRL1_PN;
    Can_RegAddrTable[CAN_INT_PN_WAKEUP_TIMEOUT] = &CanWPtr->CAN_CTRL1_PN;
    Can_RegAddrTable[CAN_INT_ERXFIFO_UNDERFLOW] = &CanWPtr->CAN_ERFIER;
    Can_RegAddrTable[CAN_INT_ERXFIFO_OVERFLOW] = &CanWPtr->CAN_ERFIER;
    Can_RegAddrTable[CAN_INT_ERXFIFO_WATERMARK] = &CanWPtr->CAN_ERFIER;
    Can_RegAddrTable[CAN_INT_ERXFIFO_DATA_AVAILABLE] = &CanWPtr->CAN_ERFIER;

    RegAddr = Can_RegAddrTable[IntType];

    if ((CAN_INT_TXW == IntType) || (CAN_INT_RXW == IntType))
    {
        CanBfPtr->CAN_MCR.WRNEN = 1U;
    }
    else
    {
        /* Do nothing */
    }
    if (((CAN_INT_HOST_MEM_ERR == IntType) || (CAN_INT_CAN_MEM_ERR == IntType) ||
         (CAN_INT_COR_MEM_ERR == IntType)) &&
        ((0U == SavedEcrWre) || (1U == SavedEcrWrDis)))
    {
        CanBfPtr->CAN_CTRL2.ECRWRE = 1U;
        CanBfPtr->CAN_MECR.ECRWRDIS = 0U;
    }
    else
    {
        /* Do nothing */
    }
#if (CAN_INSTANCE_NUM > 2U)
    if (((CAN_INT_ERXFIFO_UNDERFLOW == IntType) || (CAN_INT_ERXFIFO_OVERFLOW == IntType) ||
         (CAN_INT_ERXFIFO_WATERMARK == IntType) || (CAN_INT_ERXFIFO_DATA_AVAILABLE == IntType)) &&
        ((uint32)Id >= (uint32)CAN_ID_2))
    {
        /* Enhanced Rx FIFO is only available for CAN0 and CAN1 */
        RetVal = COMMON_ERR;
    }
    else
    {
#endif
        if (COMMON_UNMASK == IntMask)
        {
            /* only interrupt status in CAN_ESR1 shall be updated to Can_IntMaskStatus1 */
            if ((uint32)IntType <= (uint32)CAN_INT_SELF_WAKEUP)
            {
                Can_IntMaskStatus1[Id] |= Can_InterruptFlagMaskTable[IntType];
            }
            else
            {
                /* Do nothing */
            }
            (*RegAddr) |= Can_InterruptMaskTable[IntType];
        }
        else
        {
            (*RegAddr) &= ~Can_InterruptMaskTable[IntType];
            /* only interrupt status in CAN_ESR1 shall be updated to Can_IntMaskStatus1 */
            if ((uint32)IntType <= (uint32)CAN_INT_SELF_WAKEUP)
            {
                Can_IntMaskStatus1[Id] &= ~Can_InterruptFlagMaskTable[IntType];
            }
            else
            {
                /* Do nothing */
            }
        }
#if (CAN_INSTANCE_NUM > 2U)
    }
#endif
    
    if ((CAN_INT_TXW == IntType) || (CAN_INT_RXW == IntType))
    {
        TxWarnIntMask = (uint32)CanBfPtr->CAN_CTRL1.TWRNMSK;
        RxWarnIntMask = (uint32)CanBfPtr->CAN_CTRL1.RWRNMSK;
        if ((0U == TxWarnIntMask) && (0U == RxWarnIntMask))
        {
            CanBfPtr->CAN_MCR.WRNEN = 0U;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    if (((CAN_INT_HOST_MEM_ERR == IntType) || (CAN_INT_CAN_MEM_ERR == IntType) ||
         (CAN_INT_COR_MEM_ERR == IntType)) &&
        ((0U == SavedEcrWre) || (1U == SavedEcrWrDis)))
    {
        CanBfPtr->CAN_MECR.ECRWRDIS = SavedEcrWrDis;
        CanBfPtr->CAN_CTRL2.ECRWRE = SavedEcrWre;
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief     Set all interrupts mask
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntMask: COMMON_MASK/COMMON_UNMASK
 */
LOCAL_INLINE void Can_SetAllIntMask(const Can_IdType Id, const Common_IntMaskType IntMask)
{
    Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32          SavedEcrWre = CanBfPtr->CAN_CTRL2.ECRWRE;
    const uint32          SavedEcrWrDis = CanBfPtr->CAN_MECR.ECRWRDIS;

    if ((0U == SavedEcrWre) || (1U == SavedEcrWrDis))
    {
        /* Enable write of MECR register */
        CanBfPtr->CAN_CTRL2.ECRWRE = 1U;
        CanBfPtr->CAN_MECR.ECRWRDIS = 0U;
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_UNMASK == IntMask)
    {
        Can_IntMaskStatus1[Id] = CAN_INT_MSK_FLAG_ALL_1;
        CanWPtr->CAN_IMASK1 |= CAN_32_BIT_MASK;
        CanWPtr->CAN_IMASK2 |= CAN_32_BIT_MASK;
        if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
        {
            CanWPtr->CAN_IMASK3 |= CAN_32_BIT_MASK;
            CanWPtr->CAN_IMASK4 |= CAN_32_BIT_MASK;
        }
        else
        {
            /* Do nothing */
        }
        CanBfPtr->CAN_MCR.WRNEN = 1U;
        CanWPtr->CAN_CTRL1 |= CAN_INT_MSK_MULTI_1;
        CanWPtr->CAN_CTRL2 |= CAN_INT_MSK_MULTI_2;
        CanBfPtr->CAN_CTRL2.ECRWRE = 1U;
        CanBfPtr->CAN_MECR.ECRWRDIS = 0U;
        CanWPtr->CAN_MECR |= CAN_INT_MSK_MULTI_ECC;
        CanBfPtr->CAN_MCR.WAKMSK = 1U;
        CanWPtr->CAN_CTRL1_PN |= CAN_INT_MSK_MULTI_PN;
        if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
        {
            CanWPtr->CAN_ERFIER |= CAN_INT_MSK_ALL_ERXFIFO;
        }
        else
        {
            /* Do nothing, Enhanced Rx FIFO is only available for CAN0 and CAN1 */
        }
    }
    else
    {
        CanWPtr->CAN_IMASK1 &= 0x00U;
        CanWPtr->CAN_IMASK2 &= 0x00U;
        if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
        {
            CanWPtr->CAN_IMASK3 &= 0x00U;
            CanWPtr->CAN_IMASK4 &= 0x00U;
        }
        else
        {
            /* Do nothing */
        }
        CanBfPtr->CAN_MCR.WRNEN = 1U;
        CanWPtr->CAN_CTRL1 &= (uint32)(~CAN_INT_MSK_MULTI_1);
        CanBfPtr->CAN_MCR.WRNEN = 0U;
        CanWPtr->CAN_CTRL2 &= (uint32)(~CAN_INT_MSK_MULTI_2);
        CanBfPtr->CAN_CTRL2.ECRWRE = 1U;
        CanBfPtr->CAN_MECR.ECRWRDIS = 0U;
        CanWPtr->CAN_MECR &= ~CAN_INT_MSK_MULTI_ECC;
        CanBfPtr->CAN_MCR.WAKMSK = 0U;
        CanWPtr->CAN_CTRL1_PN &= ~CAN_INT_MSK_MULTI_PN;
        Can_IntMaskStatus1[Id] = 0U;
        if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
        {
            CanWPtr->CAN_ERFIER &= ~CAN_INT_MSK_ALL_ERXFIFO;
        }
        else
        {
            /* Do nothing, Enhanced Rx FIFO is only available for CAN0 and CAN1 */
        }
    }

    if ((0U == SavedEcrWre) || (1U == SavedEcrWrDis))
    {
        /* Restore the ECRWRE and ECRWRDIS */
        CanBfPtr->CAN_MECR.ECRWRDIS = SavedEcrWrDis;
        CanBfPtr->CAN_CTRL2.ECRWRE = SavedEcrWre;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief       get MB interrupt status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: the MB index
 *
 * @return     Common_FlagStatusType: flag status
 * @retval     COMMON_SET: MB interrupt status is set.
 * @retval     COMMON_RESET: MB interrupt status is reset.
 *
 */
static Common_FlagStatusType Can_GetMbIntStatus(const Can_IdType Id, const uint8 MbIdx)
{
    const Reg_Can_WType       *CanWPtr;
    Common_FlagStatusType      Ret;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
#if (CAN_INSTANCE_NUM > 2U)
    COMMON_ASSERT((((uint32)Id < (uint32)CAN_ID_2) && ((uint32)MbIdx < CAN01_MB_NUM)) ||
                  (((uint32)Id >= (uint32)CAN_ID_2) && ((uint32)MbIdx < CAN27_MB_NUM)));
#else
    COMMON_ASSERT((uint32)MbIdx < CAN01_MB_NUM);
#endif
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    if ((uint32)MbIdx < CAN_MB_SIZE_32)
    {
        Ret = ((CanWPtr->CAN_IFLAG1 & ((uint32)1U << (uint32)MbIdx)) != 0U) ? COMMON_SET : COMMON_RESET;
    }
    else if ((uint32)MbIdx < CAN_MB_SIZE_64)
    {
        Ret = ((CanWPtr->CAN_IFLAG2 & ((uint32)1U << ((uint32)MbIdx - CAN_MB_SIZE_32))) != 0U)
                  ? COMMON_SET
                  : COMMON_RESET;
    }
    else if ((uint32)MbIdx < CAN_MB_SIZE_96)
    {
        Ret = ((CanWPtr->CAN_IFLAG3 & ((uint32)1U << ((uint32)MbIdx - CAN_MB_SIZE_64))) != 0U)
                  ? COMMON_SET
                  : COMMON_RESET;
    }
    else if ((uint32)MbIdx < CAN_MB_SIZE_128)
    {
        Ret = ((CanWPtr->CAN_IFLAG4 & ((uint32)1U << ((uint32)MbIdx - CAN_MB_SIZE_96))) != 0U)
                  ? COMMON_SET
                  : COMMON_RESET;
    }
    else
    {
        Ret = COMMON_RESET;
    }

    return Ret;
}

/**
 * @brief      Computes the maximum payload size (in bytes), given a DLC field value
 *
 * @param[in]  DlcValue: the DLC field value
 *
 * @return     uint32: payload size
 *
 */
static uint32 Can_ComputePayloadSize(const uint32 DlcValue)
{
    uint32 Ret = 0U;

    if ((uint32)DlcValue <= (uint32)CAN_DLC_VALUE_8_BYTES)
    {
        Ret = DlcValue;
    }
    else
    {
        switch (DlcValue)
        {
            case CAN_DLC_VALUE_12_BYTES:
                Ret = CAN_DATA_LEN_12_BYTES;
                break;
            case CAN_DLC_VALUE_16_BYTES:
                Ret = CAN_DATA_LEN_16_BYTES;
                break;
            case CAN_DLC_VALUE_20_BYTES:
                Ret = CAN_DATA_LEN_20_BYTES;
                break;
            case CAN_DLC_VALUE_24_BYTES:
                Ret = CAN_DATA_LEN_24_BYTES;
                break;
            case CAN_DLC_VALUE_32_BYTES:
                Ret = CAN_DATA_LEN_32_BYTES;
                break;
            case CAN_DLC_VALUE_48_BYTES:
                Ret = CAN_DATA_LEN_48_BYTES;
                break;
            case CAN_DLC_VALUE_64_BYTES:
                Ret = CAN_DATA_LEN_64_BYTES;
                break;
            default:
                /* The argument is not a valid DLC size */
                break;
        }
    }

    return Ret;
}

/**
 * @brief        Computes the DLC field value, and the actual data size given a data
 *               length (in bytes).
 *
 * @param[in]    DataLen:datalength
 * @param[inout] Dlc: length of data in bytes
 * @param[inout] DataSize:payload size
 *
 * @return       None.
 *
 */
static void Can_ComputeDlcAndDataSize(const uint32 DataLen, uint32 *const Dlc,
                                      uint32 *const DataSize)
{
    uint32 DlcVal;
    uint32 DataSizeVal;

    if ((NULL_PTR == Dlc) || (NULL_PTR == DataSize))
    {
        /* Do nothing */
    }
    else
    {
        if (DataLen <= CAN_DATA_LEN_8_BYTES)
        {
            DlcVal = DataLen;
            DataSizeVal = DataLen;
        }
        else if (DataLen <= CAN_DATA_LEN_12_BYTES)
        {
            DlcVal = CAN_DLC_VALUE_12_BYTES;
            DataSizeVal = CAN_DATA_LEN_12_BYTES;
        }
        else if (DataLen <= CAN_DATA_LEN_16_BYTES)
        {
            DlcVal = CAN_DLC_VALUE_16_BYTES;
            DataSizeVal = CAN_DATA_LEN_16_BYTES;
        }
        else if (DataLen <= CAN_DATA_LEN_20_BYTES)
        {
            DlcVal = CAN_DLC_VALUE_20_BYTES;
            DataSizeVal = CAN_DATA_LEN_20_BYTES;
        }
        else if (DataLen <= CAN_DATA_LEN_24_BYTES)
        {
            DlcVal = CAN_DLC_VALUE_24_BYTES;
            DataSizeVal = CAN_DATA_LEN_24_BYTES;
        }
        else if (DataLen <= CAN_DATA_LEN_32_BYTES)
        {
            DlcVal = CAN_DLC_VALUE_32_BYTES;
            DataSizeVal = CAN_DATA_LEN_32_BYTES;
        }
        else if (DataLen <= CAN_DATA_LEN_48_BYTES)
        {
            DlcVal = CAN_DLC_VALUE_48_BYTES;
            DataSizeVal = CAN_DATA_LEN_48_BYTES;
        }
        else
        {
            DlcVal = CAN_DLC_VALUE_64_BYTES;
            DataSizeVal = CAN_DATA_LEN_64_BYTES;
        }

        *Dlc = DlcVal;
        *DataSize = DataSizeVal;
    }
}

/**
 * @brief      Check if the given MB index is valid
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index to be checked
 *
 * @return     Common_ResultStatusType: check result
 * @retval     COMMON_ERR: the given MB index is invalid
 * @retval     COMMON_SUCC: the given MB index is valid
 *
 */
static Common_ResultStatusType Can_CheckMbId(const Can_IdType Id, const uint8 MbIdx)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Common_ResultStatusType     Ret = COMMON_SUCC;
    if (((uint32)MbIdx > (uint32)CanBfPtr->CAN_MCR.MAXMB) || ((uint32)MbIdx >= CAN_GET_MB_NUM(Id)))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        if ((uint32)CanBfPtr->CAN_MCR.RFEN != 0U)
        {
            if ((uint32)MbIdx <= CAN_RX_FIFO_OCUP_LAST_MB_NUM((uint32)CanBfPtr->CAN_CTRL2.RFFN))
            {
                Ret = COMMON_ERR;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

/**
 * @brief      Get the number of Rx FIFO ID Filter Table Elements
 *             Affected by Rx Individual Masks.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     uint32: the max no of elements affected by Rx Individual Mask register
 *             RXMIR in RxFIFO Mode
 *
 */
LOCAL_INLINE uint32 Can_GetNoOfRxFIFOIndividualMask(const Can_IdType Id)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    /* Get the number of RX FIFO Filters*/
    uint32 Ret = CanBfPtr->CAN_CTRL2.RFFN;

    /* Max filters configured by individual mask are (7 + RFFN * 2) depends on the number of Rx
     * FIFO Filters */
    Ret = CAN_RXFIFO_INDIVIDUAL_MASK_NUM(Ret);
    Ret = (Ret > CAN_RXFIFO_INDIVIDUAL_MASK_MAX_NUM) ? CAN_RXFIFO_INDIVIDUAL_MASK_MAX_NUM : Ret;

    return Ret;
}

/**
 * @brief      Enter freeze mode.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: operation result
 * @retval     COMMON_ERR: timeout, fail to enter freeze mode
 * @retval     COMMON_SUCC: successfully enter freeze mode
 *
 */
static Common_ResultStatusType Can_EnterFreezeMode(const Can_IdType Id)
{
    Reg_Can_BfType *const   CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    volatile uint32         Count = 0U;
    Common_ResultStatusType RetVal = COMMON_ERR;
    CanBfPtr->CAN_MCR.FRZ = 1U;
    CanBfPtr->CAN_MCR.HALT = 1U;
    if (0U != (uint32)CanBfPtr->CAN_MCR.MDIS)
    {
        CanBfPtr->CAN_MCR.MDIS = 0U;
    }
    else
    {
        /* Do nothing */
    }

    /* Wait for entering the freeze mode */
    while (Count < CAN_TIMEOUT_WAIT_CNT_1)
    {
        Count++;
        if (1U == (uint32)CanBfPtr->CAN_MCR.NOTRDY)
        {
            break;
        }
        else
        {
            /* Do nothing */
        }
    }
    if (Count >= CAN_TIMEOUT_WAIT_CNT_1)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        Count = 0U;
        while (Count < CAN_TIMEOUT_WAIT_CNT_1)
        {
            Count++;
            if (1U == (uint32)CanBfPtr->CAN_MCR.FRZACK)
            {
                RetVal = COMMON_SUCC;
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    return RetVal;
}

/**
 * @brief      Exit freeze mode.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: operation result
 * @retval     COMMON_ERR: timeout, fail to exit freeze mode
 * @retval     COMMON_SUCC: successfully exit freeze mode
 *
 */
static Common_ResultStatusType Can_ExitFreezeMode(const Can_IdType Id)
{
    Reg_Can_BfType *const   CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    volatile uint32         Count = 0U;
    Common_ResultStatusType RetVal = COMMON_ERR;
    CanBfPtr->CAN_MCR.HALT = 0U;
    CanBfPtr->CAN_MCR.FRZ = 0U;

    /* Wait for exit the freeze mode */
    while (Count < CAN_TIMEOUT_WAIT_CNT_2)
    {
        Count++;
        if (0U == (uint32)CanBfPtr->CAN_MCR.FRZACK)
        {
            RetVal = COMMON_SUCC;
            break;
        }
        else
        {
            /* Do nothing */
        }
    }

    return RetVal;
}

/**
 * @brief      Configure the CAN device not enter Freeze Mode
 *             when Non-Correctable Errors occurs during CAN access
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None.
 *
 */
LOCAL_INLINE void Can_DisableEnterFreezeOnMemError(const Can_IdType Id)
{
    Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    const uint32          SavedEcrWre = CanBfPtr->CAN_CTRL2.ECRWRE;
    const uint32          SavedEcrWrDis = CanBfPtr->CAN_MECR.ECRWRDIS;

    if ((0U == SavedEcrWre) || (1U == SavedEcrWrDis))
    {
        /* Enable write of MECR register */
        CanBfPtr->CAN_CTRL2.ECRWRE = 1U;
        CanBfPtr->CAN_MECR.ECRWRDIS = 0U;
    }
    else
    {
        /* Do nothing */
    }
    /* Disable Error Detection and Correction mechanism,
    that will set CAN in Freeze Mode in case of trigger */
    CanBfPtr->CAN_MECR.NCEFAFRZ = 0U;

    if ((0U == SavedEcrWre) || (1U == SavedEcrWrDis))
    {
        /* Restore the ECRWRE and ECRWRDIS */
        CanBfPtr->CAN_MECR.ECRWRDIS = SavedEcrWrDis;
        CanBfPtr->CAN_CTRL2.ECRWRE = SavedEcrWre;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      The payload size of the MBs
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Region: CAN FD MB region
 *
 * @return     uint8: the payload size of the MBs (in bytes).
 *
 */
static uint8 Can_GetPayloadSize(const Can_IdType Id, const Can_FdMbRegionType Region)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    uint32                      PayloadSize;

    /* The standard payload size is 8 bytes */
    if ((uint32)CanBfPtr->CAN_MCR.FDEN != 0U)
    {
        if (CAN_FD_MB_REGION_0 == Region)
        {
            /* the payload size of region 0 */
            PayloadSize = CAN_MB_PAYLOAD_SIZE((uint32)CanBfPtr->CAN_FDCTRL.MBDSR0);
        }
        else if (CAN_FD_MB_REGION_1 == Region)
        {
            /* the payload size of region1 */
            PayloadSize = CAN_MB_PAYLOAD_SIZE((uint32)CanBfPtr->CAN_FDCTRL.MBDSR1);
        }
        else if (CAN_FD_MB_REGION_2 == Region)
        {
            /* the payload size of region2 */
            PayloadSize = CAN_MB_PAYLOAD_SIZE((uint32)CanBfPtr->CAN_FDCTRL.MBDSR2);
        }
        else
        {
            /* the payload size of region3 */
            PayloadSize = CAN_MB_PAYLOAD_SIZE((uint32)CanBfPtr->CAN_FDCTRL.MBDSR3);
        }
    }
    else
    {
        PayloadSize = CAN_MB_NONFD_PLAYLOAD_SIZE;
    }

    return (uint8)PayloadSize;
}

/**
 * @brief      Get the limit of max MB number, the actual MB number can not exceed it
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     uint32: the limit of max MB number
 *
 */
static uint32 Can_GetMaxMbNumLimit(const Can_IdType Id)
{
    uint32 PayloadSize;
    uint32 MbSize;
    uint32 TotalMbNum;

    PayloadSize = Can_GetPayloadSize(Id, CAN_FD_MB_REGION_0);
    MbSize = PayloadSize + CAN_MB_CONFIG_FIELD_SIZE;
    TotalMbNum = CAN_RAM_BLOCK_SIZE / MbSize;
    PayloadSize = Can_GetPayloadSize(Id, CAN_FD_MB_REGION_1);
    MbSize = PayloadSize + CAN_MB_CONFIG_FIELD_SIZE;
    TotalMbNum += (CAN_RAM_BLOCK_SIZE / MbSize);

    if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
    {
        PayloadSize = Can_GetPayloadSize(Id, CAN_FD_MB_REGION_2);
        MbSize = PayloadSize + CAN_MB_CONFIG_FIELD_SIZE;
        TotalMbNum += (CAN_RAM_BLOCK_SIZE / MbSize);

        PayloadSize = Can_GetPayloadSize(Id, CAN_FD_MB_REGION_3);
        MbSize = PayloadSize + CAN_MB_CONFIG_FIELD_SIZE;
        TotalMbNum += (CAN_RAM_BLOCK_SIZE / MbSize);
    }
    else
    {
        /* Do nothing */
    }

    return (uint32)TotalMbNum;
}

/**
 * @brief      get the start address of a MB
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  Region: point to the address where the region number will
 *                     be stored
 * @param[in]  Addr: point to the address where the start address of the MB will
 *                   be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_ERR: something error, fail to get MB address
 * @retval     COMMON_SUCC: successfully get MB address
 *
 */
static Common_ResultStatusType Can_GetMbAddr(const Can_IdType Id, const uint8 MbIdx,
                                             Can_FdMbRegionType *const Region,
                                             Can_MbType **const        Addr)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    uint32                      PayloadSize;
    uint32                      MbSize;
    uint32                      RegionMaxMbNum;
    uint32                      MbOffset;
#if (CAN_INSTANCE_NUM > 2U)
    const Can_FdMbRegionType    MaxRegionIndex =
        ((uint32)Id >= (uint32)CAN_ID_2) ? CAN_FD_MB_REGION_1 : CAN_FD_MB_REGION_3;
#else
    const Can_FdMbRegionType    MaxRegionIndex = CAN_FD_MB_REGION_3;
#endif
    uint32                  Index;
    uint32                  MbNumCount = 0U;
    Common_ResultStatusType Res = COMMON_SUCC;

    for (Index = 0U; Index <= (uint32)MaxRegionIndex; Index++)
    {
        PayloadSize = Can_GetPayloadSize(Id, (Can_FdMbRegionType)Index);
        MbSize = (uint32)PayloadSize + CAN_MB_CONFIG_FIELD_SIZE;
        RegionMaxMbNum = CAN_RAM_BLOCK_SIZE / MbSize;

        if ((uint32)MbIdx < (MbNumCount + RegionMaxMbNum))
        {
            if (Region != NULL_PTR)
            {
                *Region = (Can_FdMbRegionType)Index;
            }
            else
            {
                /* Do nothing */
            }

            MbOffset = (Index * CAN_RAM_BLOCK_SIZE) + (((uint32)MbIdx - MbNumCount) * MbSize);
            *Addr = (Can_MbType *)((uint32) & (CanBfPtr->CAN_MB[0]) + MbOffset);
            break;
        }
        else
        {
            MbNumCount += RegionMaxMbNum;
        }
    }
    if (Index > (uint32)MaxRegionIndex)
    {
        *Addr = NULL_PTR;
        Res = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    return Res;
}

/**
 * @brief Set TX message buffer.It copys user's buffer into the message buffer
 * data area and configure the message buffer as required for transmission.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  TxMsgParam: pointer to the message parameters
 * @param[in]  Code: code command
 * @param[in]  LocalPrio: priority
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to set tx MB
 * @retval     COMMON_SUCC: set tx MB successfully
 */
static Common_ResultStatusType Can_SetTxMb(const Can_IdType Id, const uint8 MbIdx,
                                           const Can_TxMsgParamType *const TxMsgParam,
                                           const uint32 Code, const uint8 LocalPrio)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const        CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Common_ResultStatusType     RetVal;
    uint32                      Count;
    uint32                      TmpNum;
    uint32                      TmpIndex;
    uint32                      Dlc;
    uint32                      DataSize;
    Can_FdMbRegionType          Region;
    Can_MbType                 *MbAddr;
    volatile uint8             *MbData;
    uint32                      RegVal;
    uint32                      PayloadSize;

    RetVal = Can_GetMbAddr(Id, MbIdx, &Region, &MbAddr);
    if (COMMON_SUCC == RetVal)
    {
        RetVal = Can_CheckMbId(Id, MbIdx);
        if (COMMON_SUCC == RetVal)
        {
            if (((uint32)CanBfPtr->CAN_MCR.FDEN != 0U) &&
                (COMMON_ENABLE == TxMsgParam->MessInfo->BrsEn))
            {
                RegVal = CanWPtr->CAN_FDCTRL;
                RegVal &= (~CAN_FDCTRL_TDCFAIL_MASK);
                RegVal |= CAN_FDCTRL_FDRATE_MASK;
                CanWPtr->CAN_FDCTRL = RegVal;
            }
            else
            {
                /* Do nothing */
            }

            PayloadSize = Can_GetPayloadSize(Id, Region);
            if ((uint32)TxMsgParam->MessInfo->DataLen > PayloadSize)
            {
                RetVal = COMMON_ERR;
            }
            else
            {
                Can_ComputeDlcAndDataSize((uint32)TxMsgParam->MessInfo->DataLen, &Dlc, &DataSize);

                /* Copy user's buffer into the message buffer data area */
                if (TxMsgParam->MsgData != NULL_PTR)
                {
                    TmpNum = (uint32)((uint32)TxMsgParam->MessInfo->DataLen >> CAN_NUM_2);
                    for (Count = 0U; Count < TmpNum; Count++)
                    {
                        TmpIndex = Count << CAN_NUM_2;
                        MbAddr->Data[Count] =
                            ((uint32)TxMsgParam->MsgData[TmpIndex] << CAN_MB_DATA_BYTE0_SHIFT) |
                            ((uint32)TxMsgParam->MsgData[TmpIndex + (uint32)CAN_INDEX_1]
                             << CAN_MB_DATA_BYTE1_SHIFT) |
                            ((uint32)TxMsgParam->MsgData[TmpIndex + (uint32)CAN_INDEX_2]
                             << CAN_MB_DATA_BYTE2_SHIFT) |
                            (uint32)TxMsgParam->MsgData[TmpIndex + (uint32)CAN_INDEX_3];
                    }

                    MbData = (volatile uint8 *)(&MbAddr->Data[0]);
                    for (Count = TmpNum << CAN_NUM_2; Count < (uint32)TxMsgParam->MessInfo->DataLen;
                         Count++)
                    {
                        TmpIndex = Can_GetSwapBytesInWordIndex(Count);
                        MbData[TmpIndex] = TxMsgParam->MsgData[Count];
                    }
                    /* Add padding, if needed */
                    for (Count = TxMsgParam->MessInfo->DataLen; Count < (uint32)DataSize; Count++)
                    {
                        TmpIndex = Can_GetSwapBytesInWordIndex(Count);
                        MbData[TmpIndex] = TxMsgParam->MessInfo->FdPadding;
                    }
                }
                else
                {
                    /* Do nothing */
                }

                MbAddr->Config.WORDVAL = 0U;
                MbAddr->Id.WORDVAL = 0U;
                /* set DLC */
                MbAddr->Config.BF.DLC = Dlc;

                /* Set the ID according the format structure */
                if (CAN_MSG_ID_EXT == TxMsgParam->MessInfo->IdType)
                {
                    /* ID [28-0] */
                    MbAddr->Id.WORDVAL = TxMsgParam->MsgId & CAN_ID_EXT_MASK;
                    MbAddr->Id.BF.PRIO = (uint32)LocalPrio;
                    /* Set IDE */
                    MbAddr->Config.BF.IDE = 1U;
                    /* Set SRR bit */
                    MbAddr->Config.BF.SRR = 1U;
                }
                else
                {
                    /* ID[28-18] */
                    MbAddr->Id.BF.ID_STANDARD = TxMsgParam->MsgId;
                    MbAddr->Id.BF.PRIO = (uint32)LocalPrio;

                    /* clear IDE  */
                    MbAddr->Config.BF.IDE = 0U;
                    /* Clear SRR bit */
                    MbAddr->Config.BF.SRR = 0U;
                }

                /* Set RTR bit */
                MbAddr->Config.BF.RTR = (uint32)TxMsgParam->MessInfo->RemoteFlag;

                /* Set MB CODE */
                /* Reset the code */
                MbAddr->Config.BF.CODE = 0U;

                MbAddr->Config.BF.EDL = (uint32)TxMsgParam->MessInfo->FdEn;

                MbAddr->Config.BF.BRS = (uint32)(TxMsgParam->MessInfo->BrsEn);

                /* Set the code */
                MbAddr->Config.BF.CODE = Code;
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief Set Rx message buffer. It copys user's buffer into the message buffer
 * data area and configure the message buffer as required for transmission.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  IdType: CAN Message ID type
 * @param[in]  MsgId: config message id
 * @param[in]  Code: code command
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to set rx MB
 * @retval     COMMON_SUCC: set rx MB successfully
 *
 *
 */
static Common_ResultStatusType Can_SetRxMb(const Can_IdType Id, const uint8 MbIdx,
                                           const Can_MsgIdType IdType, const uint32 MsgId,
                                           const uint32 Code)
{
    Can_FdMbRegionType      Region;
    Can_MbType             *MbAddr;
    Common_ResultStatusType RetVal;

    RetVal = Can_GetMbAddr(Id, MbIdx, &Region, &MbAddr);
    if (COMMON_SUCC == RetVal)
    {
        RetVal = Can_CheckMbId(Id, MbIdx);
        if (COMMON_SUCC == RetVal)
        {
            MbAddr->Config.WORDVAL = 0U;
            MbAddr->Id.WORDVAL = 0U;

            /* Set the ID according to the format structure */
            if (CAN_MSG_ID_EXT == IdType)
            {
                /* ID [28-0] */
                MbAddr->Id.WORDVAL = MsgId & CAN_ID_EXT_MASK;
                /* Set IDE */
                MbAddr->Config.BF.IDE = 1U;
                /* Clear SRR bit */
                MbAddr->Config.BF.SRR = 0U;
            }
            else
            {
                /* ID[28-18] */
                MbAddr->Id.BF.ID_STANDARD = MsgId;

                /* clear IDE  */
                MbAddr->Config.BF.IDE = 0U;
                /* Clear SRR bit */
                MbAddr->Config.BF.SRR = 0U;
            }

            if (Code != CAN_NOT_USED)
            {
                MbAddr->Config.BF.CODE = Code;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Clears CAN memory positions that require initialization.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
static void Can_ClearRam(const Can_IdType Id)
{
    Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32                DataByte;
    uint32                RamSize;
    uint32                RxImrSize;
    volatile uint32      *RAM = &(CanWPtr->CAN_MB[0].CS);

#if (CAN_INSTANCE_NUM > 2U)
    if ((uint32)Id >= (uint32)CAN_ID_2)
    {
        RamSize = CAN27_RAM_SIZE_IN_WORD;
        RxImrSize = CAN27_MB_NUM;
    }
    else
    {
#endif
        RamSize = CAN01_RAM_SIZE_IN_WORD;
        RxImrSize = CAN01_MB_NUM;
#if (CAN_INSTANCE_NUM > 2U)
    }
#endif

    CanBfPtr->CAN_CTRL2.WRMFRZ = 1U;
    /* Clear MB region */
    for (DataByte = 0U; DataByte < RamSize; DataByte++)
    {
        RAM[DataByte] = 0U;
    }

    RAM = &(CanWPtr->CAN_RXIMR[0]);

    /* Clear RXIMR region */
    for (DataByte = 0U; DataByte < RxImrSize; DataByte++)
    {
        RAM[DataByte] = CAN_32_BIT_MASK;
    }

    /* init mask */
    CanWPtr->CAN_RXMGMSK = CAN_32_BIT_MASK;
    CanWPtr->CAN_RX14MASK = CAN_32_BIT_MASK;
    CanWPtr->CAN_RX15MASK = CAN_32_BIT_MASK;

    /* RX FIFO global mask */
    CanWPtr->CAN_RXFGMASK = CAN_32_BIT_MASK;

    /* RX FIFO */
    RAM = (volatile uint32 *)((uint32)Can_RegBfPtr[Id] + CAN_RAM_RX_FIFO_ADDR);

    for (DataByte = 0U; DataByte < CAN_RAM_RX_FIFO_LEN_IN_WORD; DataByte++)
    {
        RAM[DataByte] = 0U;
    }

    /* RXMGMASK, RXFGMASK, RX14MSK, RX15MASK */
    RAM = (volatile uint32 *)((uint32)Can_RegBfPtr[Id] + CAN_RAM_MSK_ADDR);

    for (DataByte = 0U; DataByte < CAN_RAM_MSK_LEN_IN_WORD; DataByte++)
    {
        RAM[DataByte] = CAN_32_BIT_MASK;
    }

    /* Rx_SMB0, Rx_SMB1 */
    RAM = (volatile uint32 *)((uint32)Can_RegBfPtr[Id] + CAN_RAM_RX_SMB_ADDR);

    for (DataByte = 0U; DataByte < CAN_RAM_RX_SMB_LEN_IN_WORD; DataByte++)
    {
        RAM[DataByte] = 0U;
    }

    /* CAN-FD scratch memory */
    RAM = (volatile uint32 *)((uint32)Can_RegBfPtr[Id] + CAN_RAM_FD_SCRATCH_ADDR);

    for (DataByte = 0U; DataByte < CAN_RAM_FD_SCRATCH_LEN_IN_WORD; DataByte++)
    {
        RAM[DataByte] = 0U;
    }

    /* Enhanced RX FIFO */
    if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
    {
        RAM = (volatile uint32 *)((uint32)Can_RegBfPtr[Id] + CAN_RAM_ENHANCED_RX_FIFO_ADDR);

        for (DataByte = 0U; DataByte < CAN_RAM_ENHANCED_RX_FIFO_LEN_IN_WORD; DataByte++)
        {
            RAM[DataByte] = 0U;
        }
    }
    else
    {
        /* Do nothing */
    }

    CanBfPtr->CAN_CTRL2.WRMFRZ = 0U;
}

/**
 * @brief      Get byte index to swap bytes in word
 * @param[in]  Index: Original index before swap
 *
 * @return     uint32: New index after swap
 */
LOCAL_INLINE uint32 Can_GetSwapBytesInWordIndex(const uint32 Index)
{
    return (Index & (uint32)(~(uint32)CAN_2_BIT_MASK)) +
           ((uint32)CAN_2_BIT_MASK - (Index & (uint32)CAN_2_BIT_MASK));
}

/**
 * @brief      Copy MB data from input buffer to output buffer
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 * @param[in]  InMbAddr: Pointer to the input MB buffer
 * @param[out] OutMbAddr: Pointer to the output MB buffer
 * @param[in]  PayloadSize: the payload size of MB data in bytes
 *
 * @return     status. If CAN_WAIT_MB_NOT_BUSY is enabled, it returns COMMON_ERR when the MB is busy
 *                     If CAN_WAIT_MB_NOT_BUSY is disabled, it always returns COMMON_SUCC.
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: MB is busy and do nothing
 *
 * @note       According to RM, users shall ensure that the window time from lock to unlock is less
 *             than or equal to 70% of the shortest frame width (time domain) on bus.
 *             Under 40MHz core clock, the current maximum window time from lock to unlock is
 *             approximately 8us(without code optimization).
 */
LOCAL_INLINE Common_ResultStatusType Can_CopyMbBuff(const Can_IdType Id, const uint8 MbIdx,
                                                    const Can_MbType *const InMbAddr,
                                                    Can_MbType *const       OutMbAddr,
                                                    const uint32            PayloadSize)
{
    const Reg_Can_WType *const   CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    volatile const uint32 *const CsPtr = (volatile const uint32 *)(&(InMbAddr->Config.WORDVAL));
    volatile const uint32 *const IdPtr = (volatile const uint32 *)(&(InMbAddr->Id.WORDVAL));
    volatile const uint32 *const DataPtr = (volatile const uint32 *)(&(InMbAddr->Data[0]));
    uint32                       Primask;
    Common_ResultStatusType      RetVal = COMMON_SUCC;
#if (1U == CAN_WAIT_MB_NOT_BUSY)
    volatile uint32 Count;
    uint32          CsWordVal;
#endif

    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }

#if (1U == CAN_WAIT_MB_NOT_BUSY)
    CsWordVal = *CsPtr;
    Count = 0U;
    /* wait until MB is not busy */
    while (CAN_CS_CODE_BUSY_MASK == (CsWordVal & CAN_CS_CODE_BUSY_MASK))
    {
        Count++;
        if (Count > CAN_TIMEOUT_WAIT_MB_NOT_BUSY)
        {
            RetVal = COMMON_ERR;
            break;
        }
        else
        {
            /* Do nothing */
        }
        CsWordVal = *CsPtr;
    }

    if (COMMON_SUCC == RetVal)
    {
#endif
        /* Lock the mailbox by reading it */
        OutMbAddr->Config.WORDVAL = *CsPtr;
        OutMbAddr->Id.WORDVAL = *IdPtr;

        OutMbAddr->Data[CAN_INDEX_0] = DataPtr[CAN_INDEX_0];
        OutMbAddr->Data[CAN_INDEX_1] = DataPtr[CAN_INDEX_1];
        if (PayloadSize > CAN_MB_PAYLOAD_SIZE_8)
        {
            OutMbAddr->Data[CAN_INDEX_2] = DataPtr[CAN_INDEX_2];
            OutMbAddr->Data[CAN_INDEX_3] = DataPtr[CAN_INDEX_3];
        }
        else
        {
            /* Do nothing */
        }
        if (PayloadSize > CAN_MB_PAYLOAD_SIZE_16)
        {
            OutMbAddr->Data[CAN_INDEX_4] = DataPtr[CAN_INDEX_4];
            OutMbAddr->Data[CAN_INDEX_5] = DataPtr[CAN_INDEX_5];
            OutMbAddr->Data[CAN_INDEX_6] = DataPtr[CAN_INDEX_6];
            OutMbAddr->Data[CAN_INDEX_7] = DataPtr[CAN_INDEX_7];
        }
        else
        {
            /* Do nothing */
        }
        if (PayloadSize > CAN_MB_PAYLOAD_SIZE_32)
        {
            OutMbAddr->Data[CAN_INDEX_8] = DataPtr[CAN_INDEX_8];
            OutMbAddr->Data[CAN_INDEX_9] = DataPtr[CAN_INDEX_9];
            OutMbAddr->Data[CAN_INDEX_10] = DataPtr[CAN_INDEX_10];
            OutMbAddr->Data[CAN_INDEX_11] = DataPtr[CAN_INDEX_11];
            OutMbAddr->Data[CAN_INDEX_12] = DataPtr[CAN_INDEX_12];
            OutMbAddr->Data[CAN_INDEX_13] = DataPtr[CAN_INDEX_13];
            OutMbAddr->Data[CAN_INDEX_14] = DataPtr[CAN_INDEX_14];
            OutMbAddr->Data[CAN_INDEX_15] = DataPtr[CAN_INDEX_15];
        }
        else
        {
            /* Do nothing */
        }

        (void)Can_ClearMbIntStatus(Id, (uint32)MbIdx);
#if (1U == CAN_WAIT_MB_NOT_BUSY)
    }
    else
    {
        /* Do nothing */
    }
#endif

    /* Unlock the mailbox by reading the free running timer */
    (void)CanWPtr->CAN_TIMER;

    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Parse MB buffer data to message buffer data
 *
 * @param[in]  MbAddr: Pointer to the input MB buffer
 * @param[out] MsgBuff: Pointer to the output message buffer
 * @param[in]  PayloadSize: the payload size of MB data in bytes
 *
 * @return     None
 */
LOCAL_INLINE void Can_ParseMbBuff(const Can_MbType *const MbAddr, Can_MsgBufType *const MsgBuff,
                                  const uint32 PayloadSize)
{
    uint32                Index;
    uint32                TmpNum;
    uint32                TmpIndex;
    uint32                WordData;
    uint32                RealPayloadSize;
    volatile const uint8 *MbData;

    /* Real payload size is 0 for remote request frame */
    if ((uint32)MbAddr->Config.BF.RTR != 0U)
    {
        RealPayloadSize = 0U;
    }
    else
    {
        RealPayloadSize = PayloadSize;
    }

    MsgBuff->DataLen = (uint8)RealPayloadSize;
    MsgBuff->Cs = MbAddr->Config.WORDVAL;
    if ((uint32)MbAddr->Config.BF.IDE != 0U)
    {
        MsgBuff->MsgId = MbAddr->Id.WORDVAL & CAN_ID_EXT_MASK;
    }
    else
    {
        MsgBuff->MsgId = MbAddr->Id.BF.ID_STANDARD;
    }

    TmpNum = RealPayloadSize >> CAN_NUM_2;
    for (Index = 0U; Index < TmpNum; Index++)
    {
        WordData = MbAddr->Data[Index];
        TmpIndex = Index << CAN_NUM_2;
        MsgBuff->Data[TmpIndex] =
            (uint8)((WordData & CAN_MB_DATA_BYTE0_MASK) >> CAN_MB_DATA_BYTE0_SHIFT);
        MsgBuff->Data[TmpIndex + CAN_INDEX_1] =
            (uint8)((WordData & CAN_MB_DATA_BYTE1_MASK) >> CAN_MB_DATA_BYTE1_SHIFT);
        MsgBuff->Data[TmpIndex + CAN_INDEX_2] =
            (uint8)((WordData & CAN_MB_DATA_BYTE2_MASK) >> CAN_MB_DATA_BYTE2_SHIFT);
        MsgBuff->Data[TmpIndex + CAN_INDEX_3] = (uint8)(WordData & CAN_MB_DATA_BYTE3_MASK);
    }

    MbData = (volatile const uint8 *)(&MbAddr->Data[0]);
    for (Index = TmpNum << CAN_NUM_2; Index < RealPayloadSize; Index++)
    {
        TmpIndex = Can_GetSwapBytesInWordIndex(Index);
        /* Max allowed value for index is 63 */
        MsgBuff->Data[Index] = MbData[TmpIndex];
    }
}

/**
 * @brief     Configure Enhanced RX FIFO ID filters.
 * @param[in] Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 * @param[in] IdFilterTable: points to the ID filter table
 *
 * @return    None.
 */
static void Can_SetEnhancedRxFifoFilter(const Can_IdType                      Id,
                                        const Can_EnhancedIdFilterType *const IdFilterTable)
{
    uint32                 Index; /* Index of IdFilterTable, which includes standard/extended frame filters */
    uint32                 StdFilterIdx;        /* standard frame filter offset in words */
    uint32                 ExtFilterIdx;        /* extended frame filter offset in words */
    uint32                 NumOfEnhancedFilter; /* value of CAN_ERFCR.NFE */
    uint32                 NumOfExtIDFilter;    /* value of CAN_ERFCR.NEXIF */
    uint32                 NumOfStdIDFilter;    /* NumOfStdIDFilter = 2 x (NFE - NEXIF + 1) */
    uint32                 Val;                 /* Register value for standard frame filter */
    uint32                 Value1;              /* Register value for extended frame filter 1 */
    uint32                 Value2;              /* Register value for extended frame filter 2 */
    Reg_Can_BfType   const *CanBfPtr;
    Reg_Can_WType          *CanWPtr;

    COMMON_ASSERT((uint32)Id < CAN_ENHANCED_RXFIFO_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    NumOfEnhancedFilter = CanBfPtr->CAN_ERFCR.NFE;
    NumOfExtIDFilter = CanBfPtr->CAN_ERFCR.NEXIF;
    NumOfStdIDFilter = CAN_NUM_2 * ((NumOfEnhancedFilter - NumOfExtIDFilter) + 1U);

    StdFilterIdx = 0U;
    ExtFilterIdx = 0U;
    for (Index = 0U; Index < (NumOfExtIDFilter + NumOfStdIDFilter); Index++)
    {
        if (COMMON_RESET == IdFilterTable[Index].IsExtendedFrame)
        {
            Can_EnhancedFilterIdMap[Id][NumOfExtIDFilter + StdFilterIdx] = Index;
            Val = (IdFilterTable[Index].Id1 & CAN_ERF_ID_FILTER_STD_ID_MASK);
            Val |= (((uint32)IdFilterTable[Index].Rtr1 & 1U) << CAN_ERF_ID_FILTER_STD_RTR_1_SHIFT);
            Val |= (IdFilterTable[Index].Id2 & CAN_ERF_ID_FILTER_STD_ID_MASK)
                   << CAN_ERF_ID_FILTER_STD_2_ID_SHIFT;
            Val |= (((uint32)IdFilterTable[Index].Rtr2 & 1U) << CAN_ERF_ID_FILTER_STD_RTR_2_SHIFT);
            Val |= ((uint32)IdFilterTable[Index].FilterType & CAN_ERF_ID_FILTER_TYPE_MASK)
                   << CAN_ERF_ID_FILTER_TYPE_SHIFT;

            CanWPtr->CAN_ERFFELn[(NumOfExtIDFilter * CAN_NUM_2) + StdFilterIdx] = Val;
            StdFilterIdx++;
        }
        else
        {
            Can_EnhancedFilterIdMap[Id][ExtFilterIdx >> 1U] = Index;
            Value1 = (IdFilterTable[Index].Id1 & CAN_ERF_ID_FILTER_EXT_ID_MASK);
            Value2 = (IdFilterTable[Index].Id2 & CAN_ERF_ID_FILTER_EXT_ID_MASK);
            Value1 |= ((uint32)IdFilterTable[Index].Rtr1 & 1U) << CAN_ERF_ID_FILTER_EXT_RTR_SHIFT;
            Value2 |= ((uint32)IdFilterTable[Index].Rtr2 & 1U) << CAN_ERF_ID_FILTER_EXT_RTR_SHIFT;
            Value2 |= ((uint32)IdFilterTable[Index].FilterType & CAN_ERF_ID_FILTER_TYPE_MASK)
                      << CAN_ERF_ID_FILTER_TYPE_SHIFT;

            CanWPtr->CAN_ERFFELn[ExtFilterIdx] = Value2;
            CanWPtr->CAN_ERFFELn[ExtFilterIdx + CAN_INDEX_1] = Value1;

            ExtFilterIdx = ExtFilterIdx + CAN_INDEX_2;
        }
    }
}

/**
 * @brief      CAN handler for enhanced Rx FIFO underflow/overflow/watermark/data available
 *             interrupts
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return    None
 *
 */
static void Can_ErfHandler(const Can_IdType Id)
{
    Reg_Can_WType *const CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32               Status;
    uint32               IntType;

    Status = CanWPtr->CAN_ERFSR;
    /* only check enabled interrupts */
    Status = Status & (CanWPtr->CAN_ERFIER & CAN_INT_MSK_ALL_ERXFIFO);

    for (IntType = (uint32)CAN_INT_ERXFIFO_DATA_AVAILABLE;
         IntType >= (uint32)CAN_INT_ERXFIFO_UNDERFLOW; IntType--)
    {
        if ((Status & Can_InterruptFlagMaskTable[IntType]) != 0U)
        {
            if (Can_IsrCbFunc[Id].Cbf[IntType] != NULL_PTR)
            {
                Can_IsrCbFunc[Id].Cbf[IntType]();
            }
            else
            {
                /* Do nothing */
            }

            /* clear interrupt status */
            CanWPtr->CAN_ERFSR = Can_InterruptFlagMaskTable[IntType];
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN handler for bus off/ bus off done interrupts
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return    None
 *
 */
static void Can_BusOffHandler(const Can_IdType Id)
{
    Reg_Can_WType *const CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32               Status;

    Status = CanWPtr->CAN_ESR1;
    /* only check enabled interrupts */
    Status = Status & (Can_IntMaskStatus1[Id] & CAN_INT_MSK_FLAG_ALL_BUSOFF_WARN);
    /* clear int status */
    CanWPtr->CAN_ESR1 = Status;

    /* bus off interrupt */
    if ((Status & CAN_INT_MSK_FLAG_BUS_OFF) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_BUS_OFF] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_BUS_OFF]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    /* bus off done interrupt */
    if ((Status & CAN_INT_MSK_FLAG_BUS_OFF_DONE) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_BUS_OFF_DONE] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_BUS_OFF_DONE]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    /* tx warning interrupt */
    if ((Status & CAN_INT_MSK_FLAG_TXW) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_TXW] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_TXW]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    /* rx warning interrupt */
    if ((Status & CAN_INT_MSK_FLAG_RXW) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_RXW] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_RXW]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      CAN Handler for error/ error fast interrupt
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
static void Can_ErrHandler(const Can_IdType Id)
{
    Reg_Can_WType *const CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32               Status;

    Can_Esr1Buf[Id] = CanWPtr->CAN_ESR1;
    /* only check enabled interrupts */
    Status = Can_Esr1Buf[Id] & (Can_IntMaskStatus1[Id] & CAN_INT_MSK_FLAG_ALL_ERR);
    /* clear int status */
    CanWPtr->CAN_ESR1 = Status;

    /* error interrupt */
    if ((Status & CAN_INT_MSK_FLAG_ERR) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_ERR] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_ERR]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    /* error fast interrupt */
    if ((Status & CAN_INT_MSK_FLAG_ERR_FAST) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_ERR_FAST] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_ERR_FAST]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    Can_Esr1Buf[Id] = 0U;
}

/**
 * @brief      CAN Handler for pretended networking wakeup interrupt including
 *             CAN_INT_PN_WAKE_MATCH and CAN_INT_PN_WAKE_TIMEOUT
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
static void Can_PnWakeHandler(const Can_IdType Id)
{
    Reg_Can_WType *const CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32               Status;

    Status = CanWPtr->CAN_WU_MTC;
    /* only check enabled interrupts */
    Status = Status & (CanWPtr->CAN_CTRL1_PN & CAN_INT_MSK_FLAG_ALL_PN);
    /* clear int status */
    CanWPtr->CAN_WU_MTC = Status;

    /* wakeup match interrupt */
    if ((Status & CAN_INT_MSK_FLAG_PN_WAKEUP_MATCH) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_PN_WAKEUP_MATCH] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_PN_WAKEUP_MATCH]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    /* wakeup timeout interrupt */
    if ((Status & CAN_INT_MSK_FLAG_PN_WAKEUP_TIMEOUT) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_PN_WAKEUP_TIMEOUT] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_PN_WAKEUP_TIMEOUT]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      CAN Handler for self wakeup interrupt
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
static void Can_SelfWakeupHandler(const Can_IdType Id)
{
    Reg_Can_WType *const CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32               Status;

    Status = CanWPtr->CAN_ESR1;
    /* only check enabled interrupts */
    Status = Status & (Can_IntMaskStatus1[Id] & CAN_INT_MSK_FLAG_SELF_WAKEUP);
    /* clear int status */
    CanWPtr->CAN_ESR1 = Status;

    /* self wakeup interrupt */
    if (Status != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_SELF_WAKEUP] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_SELF_WAKEUP]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      CAN Handler for ECC error interrupt(including CAN_INT_HOST_MEM_ERR,
 *             CAN_INT_CAN_MEM_ERR and CAN_INT_COR_MEM_ERR
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
static void Can_EccHandler(const Can_IdType Id)
{
    Reg_Can_WType *const CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    uint32               Status;

    Status = CanWPtr->CAN_ERRSR;
    /* only check enabled interrupts */
    Status = Status & (CanWPtr->CAN_MECR & CAN_INT_MSK_FLAG_ALL_ECC);
    /* clear int status */
    CanWPtr->CAN_ERRSR = Status;

    /* Host Access With Non-Correctable Error Interrupt */
    if ((Status & CAN_INT_MSK_FLAG_HOST_MEM_ERR) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_HOST_MEM_ERR] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_HOST_MEM_ERR]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    /* CAN Access With Non-Correctable Error Interrupt */
    if ((Status & CAN_INT_MSK_FLAG_CAN_MEM_ERR) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_CAN_MEM_ERR] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_CAN_MEM_ERR]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    /* Correctable Error Interrupt */
    if ((Status & CAN_INT_MSK_FLAG_COR_MEM_ERR) != 0U)
    {
        if (Can_IsrCbFunc[Id].Cbf[CAN_INT_COR_MEM_ERR] != NULL_PTR)
        {
            Can_IsrCbFunc[Id].Cbf[CAN_INT_COR_MEM_ERR]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      CAN Handler for MB0 - MB15 interrupts
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: message buffer interrupt type
 *
 * @return     None
 *
 */
static void Can_Mb0To15Handler(const Can_IdType Id, const Can_MbIntType MbIntType)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Reg_Can_WType *const        CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32                StartMbIdMap[CAN_MB0TO15_INT_NUM] = {0U, 1U, 2U, 4U, 8U};
    const uint32                EndMbIdMap[CAN_MB0TO15_INT_NUM] = {0U, 1U, 3U, 7U, 15U};
    uint32                      Status;
    uint32                      MbId;

    Status = CanWPtr->CAN_IFLAG1;
    Status &= CanWPtr->CAN_IMASK1;
    Status &= CAN_IFLAG1_MB0TO15_MASK;

    for (MbId = StartMbIdMap[MbIntType]; MbId <= EndMbIdMap[MbIntType]; MbId++)
    {
        if ((Status & ((uint32)1U << MbId)) != 0U)
        {
            if ((CAN_RXFIFO_FRAME_AVAILABLE == MbId) && ((uint32)CanBfPtr->CAN_MCR.RFEN != 0U))
            {
                /* RX FIFO frame available interrupt */
                if (Can_IsrCbFunc[Id].Cbf[CAN_INT_RXFIFO_FRAME] != NULL_PTR)
                {
                    Can_IsrCbFunc[Id].Cbf[CAN_INT_RXFIFO_FRAME]();
                }
                else
                {
                    /* Do nothing */
                }
                /* clear RX FIFO frame available interrupt */
                CanWPtr->CAN_IFLAG1 = CAN_INT_MSK_FLAG_RXFIFO_FRAME;
            }
            else if ((CAN_RXFIFO_WARNING == MbId) && ((uint32)CanBfPtr->CAN_MCR.RFEN != 0U))
            {
                /* RX FIFO warning interrupt */
                if (Can_IsrCbFunc[Id].Cbf[CAN_INT_RXFIFO_WARNING] != NULL_PTR)
                {
                    Can_IsrCbFunc[Id].Cbf[CAN_INT_RXFIFO_WARNING]();
                }
                else
                {
                    /* Do nothing */
                }
                /* clear RX FIFO warning interrupt */
                CanWPtr->CAN_IFLAG1 = CAN_INT_MSK_FLAG_RXFIFO_WARNING;
            }
            else if ((CAN_RXFIFO_OVERFLOW == MbId) && ((uint32)CanBfPtr->CAN_MCR.RFEN != 0U))
            {
                /* RX FIFO overflow interrupt */
                if (Can_IsrCbFunc[Id].Cbf[CAN_INT_RXFIFO_OVERFLOW] != NULL_PTR)
                {
                    Can_IsrCbFunc[Id].Cbf[CAN_INT_RXFIFO_OVERFLOW]();
                }
                else
                {
                    /* Do nothing */
                }
                /* clear RX FIFO overflow interrupt */
                CanWPtr->CAN_IFLAG1 = CAN_INT_MSK_FLAG_RXFIFO_OVERFLOW;
            }
            else
            {
                if (Can_IsrCbFunc[Id].MbCbf[MbIntType] != NULL_PTR)
                {
                    Can_IsrCbFunc[Id].MbCbf[MbIntType](MbId);
                }
                else
                {
                    /* Do nothing */
                }
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN Handler for MB16 - MB31 interrupts
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: message buffer interrupt type
 *
 * @return    None
 *
 */
static void Can_Mb16To31Handler(const Can_IdType Id, const Can_MbIntType MbIntType)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    const Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32                TotalMbNum = (uint32)CanBfPtr->CAN_MCR.MAXMB + 1U;
    const uint32                MaxMb = (TotalMbNum > CAN_MB_SIZE_32) ? CAN_MB_SIZE_32 : TotalMbNum;
    uint32                      Status;
    uint32                      MbId;

    Status = CanWPtr->CAN_IFLAG1;
    Status &= CanWPtr->CAN_IMASK1;
    Status &= CAN_IFLAG1_MB16TO31_MASK;

    for (MbId = CAN_MB_SIZE_16; MbId < MaxMb; MbId++)
    {
        if ((Status & ((uint32)1U << MbId)) != 0U)
        {
            if (Can_IsrCbFunc[Id].MbCbf[MbIntType] != NULL_PTR)
            {
                Can_IsrCbFunc[Id].MbCbf[MbIntType](MbId);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN Handler for MB32 - MB47 interrupts
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: message buffer interrupt type
 *
 * @return    None
 *
 */
static void Can_Mb32To47Handler(const Can_IdType Id, const Can_MbIntType MbIntType)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    const Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32                TotalMbNum = (uint32)CanBfPtr->CAN_MCR.MAXMB + 1U;
    const uint32                MaxMb = (TotalMbNum > CAN_MB_SIZE_48) ? CAN_MB_SIZE_48 : TotalMbNum;
    uint32                      Status;
    uint32                      MbId;

    Status = CanWPtr->CAN_IFLAG2;
    Status &= CanWPtr->CAN_IMASK2;
    Status &= CAN_IFLAG2_MB32TO47_MASK;

    for (MbId = CAN_MB_SIZE_32; MbId < MaxMb; MbId++)
    {
        if ((Status & ((uint32)1U << (MbId - CAN_MB_SIZE_32))) != 0U)
        {
            if (Can_IsrCbFunc[Id].MbCbf[MbIntType] != NULL_PTR)
            {
                Can_IsrCbFunc[Id].MbCbf[MbIntType](MbId);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN Handler for MB48 - MB63 interrupts
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: message buffer interrupt type
 *
 * @return    None
 *
 */
static void Can_Mb48To63Handler(const Can_IdType Id, const Can_MbIntType MbIntType)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    const Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32                TotalMbNum = (uint32)CanBfPtr->CAN_MCR.MAXMB + 1U;
    const uint32                MaxMb = (TotalMbNum > CAN_MB_SIZE_64) ? CAN_MB_SIZE_64 : TotalMbNum;
    uint32                      Status;
    uint32                      MbId;

    Status = CanWPtr->CAN_IFLAG2;
    Status &= CanWPtr->CAN_IMASK2;
    Status &= CAN_IFLAG2_MB48TO63_MASK;

    for (MbId = CAN_MB_SIZE_48; MbId < MaxMb; MbId++)
    {
        if ((Status & ((uint32)1U << (MbId - CAN_MB_SIZE_32))) != 0U)
        {
            if (Can_IsrCbFunc[Id].MbCbf[MbIntType] != NULL_PTR)
            {
                Can_IsrCbFunc[Id].MbCbf[MbIntType](MbId);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN Handler for MB64 - MB95 interrupts for CAN 0-1
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: message buffer interrupt type
 *
 * @return    None
 *
 */
static void Can_Mb64To95Handler(const Can_IdType Id, const Can_MbIntType MbIntType)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    const Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32                TotalMbNum = (uint32)CanBfPtr->CAN_MCR.MAXMB + 1U;
    const uint32                MaxMb = (TotalMbNum > CAN_MB_SIZE_96) ? CAN_MB_SIZE_96 : TotalMbNum;
    uint32                      Status;
    uint32                      MbId;

    Status = CanWPtr->CAN_IFLAG3;
    Status &= CanWPtr->CAN_IMASK3;

    for (MbId = CAN_MB_SIZE_64; MbId < MaxMb; MbId++)
    {
        if ((Status & ((uint32)1U << (MbId - CAN_MB_SIZE_64))) != 0U)
        {
            if (Can_IsrCbFunc[Id].MbCbf[MbIntType] != NULL_PTR)
            {
                Can_IsrCbFunc[Id].MbCbf[MbIntType](MbId);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN Handler for MB96 - MB127 interrupts of CAN0-1
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: message buffer interrupt type
 *
 * @return    None
 *
 */
static void Can_Mb96To127Handler(const Can_IdType Id, const Can_MbIntType MbIntType)
{
    const Reg_Can_BfType *const CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    const Reg_Can_WType *const  CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    const uint32                TotalMbNum = (uint32)CanBfPtr->CAN_MCR.MAXMB + 1U;
    const uint32                MaxMb = TotalMbNum;
    uint32                      Status;
    uint32                      MbId;

    Status = CanWPtr->CAN_IFLAG4;
    Status &= CanWPtr->CAN_IMASK4;

    for (MbId = CAN_MB_SIZE_96; MbId < MaxMb; MbId++)
    {
        if ((Status & ((uint32)1U << (MbId - CAN_MB_SIZE_96))) != 0U)
        {
            if (Can_IsrCbFunc[Id].MbCbf[MbIntType] != NULL_PTR)
            {
                Can_IsrCbFunc[Id].MbCbf[MbIntType](MbId);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      CAN0 IRQ Handler for Erf interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can0_Erf_DriverIrqHandler(void)
{
    Can_ErfHandler(CAN_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can0_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can0_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_0);
    Can_EccHandler(CAN_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can0_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_0);
    Can_SelfWakeupHandler(CAN_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_0, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_0, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_0, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_0, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_0, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_0, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_0, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_0, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb64To95 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb64To95_DriverIrqHandler(void)
{
    Can_Mb64To95Handler(CAN_ID_0, CAN_MB_INT_64TO95);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN0 IRQ Handler for Mb96To127 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can0_Mb96To127_DriverIrqHandler(void)
{
    Can_Mb96To127Handler(CAN_ID_0, CAN_MB_INT_96TO127);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Erf interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can1_Erf_DriverIrqHandler(void)
{
    Can_ErfHandler(CAN_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can1_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can1_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_1);
    Can_EccHandler(CAN_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can1_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_1);
    Can_SelfWakeupHandler(CAN_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_1, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_1, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_1, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_1, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_1, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_1, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_1, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_1, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb64To95 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb64To95_DriverIrqHandler(void)
{
    Can_Mb64To95Handler(CAN_ID_1, CAN_MB_INT_64TO95);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN1 IRQ Handler for Mb96To127 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can1_Mb96To127_DriverIrqHandler(void)
{
    Can_Mb96To127Handler(CAN_ID_1, CAN_MB_INT_96TO127);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

#if (CAN_INSTANCE_NUM >= 6U)
/**
 * @brief      CAN2 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can2_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can2_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_2);
    Can_EccHandler(CAN_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can2_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_2);
    Can_SelfWakeupHandler(CAN_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_2, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_2, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_2, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_2, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_2, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_2, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_2, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN2 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can2_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_2, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can3_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can3_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_3);
    Can_EccHandler(CAN_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can3_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_3);
    Can_SelfWakeupHandler(CAN_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_3, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_3, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_3, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_3, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_3, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_3, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_3, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN3 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can3_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_3, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can4_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can4_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_4);
    Can_EccHandler(CAN_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can4_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_4);
    Can_SelfWakeupHandler(CAN_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_4, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_4, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_4, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_4, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_4, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_4, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_4, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN4 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can4_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_4, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can5_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can5_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_5);
    Can_EccHandler(CAN_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can5_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_5);
    Can_SelfWakeupHandler(CAN_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_5, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_5, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_5, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_5, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_5, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_5, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_5, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN5 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can5_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_5, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif

#if (8U == CAN_INSTANCE_NUM)
/**
 * @brief      CAN6 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can6_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_6);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can6_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_6);
    Can_EccHandler(CAN_ID_6);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can6_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_6);
    Can_SelfWakeupHandler(CAN_ID_6);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_6, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_6, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_6, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_6, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_6, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_6, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_6, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN6 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can6_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_6, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for BusOff interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can7_BusOff_DriverIrqHandler(void)
{
    Can_BusOffHandler(CAN_ID_7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Err interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can7_Err_DriverIrqHandler(void)
{
    Can_ErrHandler(CAN_ID_7);
    Can_EccHandler(CAN_ID_7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for PnWake interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Can7_PnWake_DriverIrqHandler(void)
{
    Can_PnWakeHandler(CAN_ID_7);
    Can_SelfWakeupHandler(CAN_ID_7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb0 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb0_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_7, CAN_MB_INT_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb1 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb1_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_7, CAN_MB_INT_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb2To3 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb2To3_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_7, CAN_MB_INT_2TO3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb4To7 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb4To7_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_7, CAN_MB_INT_4TO7);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb8To15 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb8To15_DriverIrqHandler(void)
{
    Can_Mb0To15Handler(CAN_ID_7, CAN_MB_INT_8TO15);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb16To31 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb16To31_DriverIrqHandler(void)
{
    Can_Mb16To31Handler(CAN_ID_7, CAN_MB_INT_16TO31);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb32To47 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb32To47_DriverIrqHandler(void)
{
    Can_Mb32To47Handler(CAN_ID_7, CAN_MB_INT_32TO47);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CAN7 IRQ Handler for Mb48To63 interrupts
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The user must manually clear the MB interrupt flag in the callback function
 *
 */
void Can7_Mb48To63_DriverIrqHandler(void)
{
    Can_Mb48To63Handler(CAN_ID_7, CAN_MB_INT_48TO63);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif

/** @} end of group Can_Private_FunctionDefinition */

/** @defgroup Can_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Get ESR1 buffer in interrupt call back functions. The ESR1
 *             will be stored into ESR1 buffer in Can_ErrHandler.
 *             If the call back functions which are installed through
 *             Can_InstallCallBackFunc()  needs to get the ESR1 , please use this
 *             function instead of Can_GetIntStatus or Can_GetStatus.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     uint32: ESR1 Buff Value
 *
 */
uint32 Can_GetESR1BufForCbf(const Can_IdType Id)
{
    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    return Can_Esr1Buf[Id];
}

/**
 * @brief      Get CAN status from ESR1 Buffer
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Status: the status type to be get
 *             - CAN_STATUS_ALL: return COMMON_SET when any status flag is set in ESR1 Buffer
 *             - Other types: return COMMON_SET when specific status flag is set in ESR1 Buffer
 *
 * @return     Common_FlagStatusType: flag status
 * @retval     COMMON_SET: specific status flag is set
 * @retval     COMMON_RESET: specific status flag is reset
 *
 */
Common_FlagStatusType Can_GetStatusFromESR1Buf(const Can_IdType Id, const Can_StatusType Status)
{
    Common_FlagStatusType Res;
    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    if (CAN_STATUS_ALL == Status)
    {
        Res = ((Can_Esr1Buf[Id] & CAN_STATUS_ALL_MASK) != 0U) ? COMMON_SET : COMMON_RESET;
    }
    else
    {
        Res =
            ((Can_Esr1Buf[Id] & ((uint32)1U << (uint32)Status)) != 0U) ? COMMON_SET : COMMON_RESET;
    }

    return Res;
}

/**
 * @brief      Initializes the CAN peripheral. This function will do soft reset
 *             for CAN module, and initialize CAN with provided parameters. This
 *             function needs to be called first before other config functions.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Config: points to the configuration struct
 *
 * @note       For CAN 2-7, 64 message buffers are available.
 *             For CAN 0-1, 128 message buffers are available.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Init(const Can_IdType Id, const Can_ConfigType *const Config)
{
    uint32                  MaxMbNumLimit;
    Common_ResultStatusType RetVal;
    Reg_Can_BfType         *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    if (NULL_PTR == Config)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        RetVal = Can_EnterConfigMode(Id);
        if (COMMON_SUCC != RetVal)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            RetVal = Can_ConfigInitHandle(Id, Config);
            if (COMMON_SUCC != RetVal)
            {
                RetVal = COMMON_ERR;
            }
            else
            {
                MaxMbNumLimit = Can_GetMaxMbNumLimit(Id);
                if ((Config->MbMaxNum > MaxMbNumLimit) || (Config->MbMaxNum > CAN_GET_MB_NUM(Id)) ||
                    (0U == Config->MbMaxNum))
                {
                    RetVal = COMMON_ERR;
                }
                else
                {
                    CanBfPtr->CAN_MCR.MAXMB = Config->MbMaxNum - 1U;
                    /* Disable the self reception feature if CAN is not in loopback mode. */
                    if (Config->Mode != CAN_MODE_LOOPBACK)
                    {
                        CanBfPtr->CAN_MCR.SRXDIS = 1U;
                    }
                    else
                    {
                        /* Do nothing */
                    }
                    /* config RX FIFO */
                    RetVal = Can_ConfigRxFifoInit(Id, Config->RxFifoEn, Config->FdEn,
                                                  Config->RxFifoIdFilterNum, Config->TransferType);
                    if (COMMON_SUCC != RetVal)
                    {
                        RetVal = COMMON_ERR;
                    }
                    else
                    {
                        /* CAN is able to enter into wait mode when received entering wait-mode
                         * request */
                        CanBfPtr->CAN_MCR.DOZE = 1U;

                        RetVal = Can_SetOperationMode(Id, Config->Mode);
                        if (COMMON_SUCC != RetVal)
                        {
                            RetVal = COMMON_ERR;
                        }
                        else if (Config->Mode != CAN_MODE_FREEZE)
                        {
                            RetVal = Can_ExitFreezeMode(Id);
                            if (COMMON_SUCC != RetVal)
                            {
                                RetVal = COMMON_ERR;
                            }
                            else
                            {
                                Can_DisableEnterFreezeOnMemError(Id);
                            }
                        }
                        else
                        {
                            Can_DisableEnterFreezeOnMemError(Id);
                        }
                    }
                }
            }
        }
    }
    return RetVal;
}

/**
 * @brief      Deinit the CAN peripheral. This function disables all CAN
               interrupts, and disable the CAN
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Deinit(const Can_IdType Id)
{
    Common_ResultStatusType RetVal;
    const Reg_Can_BfType   *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    RetVal = Can_SetIntMask(Id, CAN_INT_ALL, COMMON_MASK, 0U, 0U, 0U, 0U);
    if (COMMON_SUCC != RetVal)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == (uint32)CanBfPtr->CAN_MCR.MDIS)
    {
        RetVal = Can_EnterFreezeMode(Id);
        if (COMMON_SUCC != RetVal)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            RetVal = Can_Disable(Id);
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Set operation mode.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Mode: select the CAN operation mode
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetOperationMode(const Can_IdType Id, const Can_ModeType Mode)
{
    Reg_Can_BfType         *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        switch (Mode)
        {
            case CAN_MODE_NORMAL:
                CanBfPtr->CAN_CTRL1.LOM = 0U;
                CanBfPtr->CAN_CTRL1.LPB = 0U;
                CanBfPtr->CAN_MCR.SUPV = 0U;
                break;
            case CAN_MODE_LISTEN_ONLY:
                CanBfPtr->CAN_CTRL1.LOM = 1U;
                CanBfPtr->CAN_CTRL1.LPB = 0U;
                break;
            case CAN_MODE_LOOPBACK:
                CanBfPtr->CAN_CTRL1.LOM = 0U;
                CanBfPtr->CAN_CTRL1.LPB = 1U;
                CanBfPtr->CAN_MCR.SRXDIS = 0U;
                CanWPtr->CAN_FDCTRL &= (uint32)(~(CAN_FDCTRL_TDCFAIL_MASK | CAN_FDCTRL_TDCEN_MASK));
                break;
            case CAN_MODE_FREEZE:
                break;

            case CAN_MODE_DISABLE:
                CanBfPtr->CAN_MCR.MDIS = 1U;
                break;
            default:
                /* Do nothing */
                break;
        }

        if (CAN_MODE_FREEZE != Mode)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Disable/Enable self reception.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Ctrl: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetSelfRec(const Can_IdType Id, const Common_ControlStateType Ctrl)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;
    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanBfPtr->CAN_MCR.SRXDIS = (COMMON_ENABLE == Ctrl) ? 0U : 1U;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Select TX Priority mode.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Mode: select the CAN TX priority mode
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 */
Common_ResultStatusType Can_SelectTxPriorityMode(const Can_IdType Id, const Can_TxPriModeType Mode)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;
    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (CAN_TX_PRI_LOW_NUM_MB_FIRST == Mode)
        {
            CanBfPtr->CAN_CTRL1.LBUF = 1U;
        }
        else if (CAN_TX_PRI_HIGH_PRI_FIRST == Mode)
        {
            CanBfPtr->CAN_CTRL1.LBUF = 0U;
            CanBfPtr->CAN_MCR.LPRIOEN = 0U;
        }
        else if (CAN_TX_PRI_LOCAL_PRI_EN == Mode)
        {
            CanBfPtr->CAN_CTRL1.LBUF = 0U;
            CanBfPtr->CAN_MCR.LPRIOEN = 1U;
        }
        else
        {
            /* Do nothing */
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}
/**
 * @brief      Enable CAN.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Enable(const Can_IdType Id)
{
    Reg_Can_BfType         *CanBfPtr;
    volatile uint32         Count = 0U;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    if ((uint32)CanBfPtr->CAN_MCR.LPMACK != 0U)
    {
        CanBfPtr->CAN_MCR.MDIS = 0U;
        while (Count < CAN_TIMEOUT_WAIT_CNT_2)
        {
            Count++;
            if (0U == (uint32)CanBfPtr->CAN_MCR.LPMACK)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
        if (Count >= CAN_TIMEOUT_WAIT_CNT_2)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Disable CAN.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Disable(const Can_IdType Id)
{
    Reg_Can_BfType         *CanBfPtr;
    volatile uint32         Count = 0U;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    if (0U == (uint32)CanBfPtr->CAN_MCR.MDIS)
    {
        /* Clock disable (module) */
        CanBfPtr->CAN_MCR.MDIS = 1U;
        while (Count < CAN_TIMEOUT_WAIT_CNT_2)
        {
            Count++;
            if (1U == (uint32)CanBfPtr->CAN_MCR.LPMACK)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
        if (Count >= CAN_TIMEOUT_WAIT_CNT_2)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Sets the CAN bit timing for standard frames or the arbitration
 *             phase of FD frames.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  TimeSeg: A pointer to the CAN bit timing settings
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetStdBitTiming(const Can_IdType               Id,
                                            const Can_BitTimingType *const TimeSeg)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (NULL_PTR == TimeSeg)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* Set time segments*/
        if ((0U == TimeSeg->PropSeg) || (0U == TimeSeg->PhaseSeg1) || (0U == TimeSeg->PhaseSeg2) ||
            (0U == TimeSeg->PreDivider) || (0U == TimeSeg->RJumpwidth))
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            CanBfPtr->CAN_CTRL1.PROPSEG = TimeSeg->PropSeg - 1U;
            CanBfPtr->CAN_CTRL1.PSEG2 = TimeSeg->PhaseSeg2 - 1U;
            CanBfPtr->CAN_CTRL1.PSEG1 = TimeSeg->PhaseSeg1 - 1U;
            CanBfPtr->CAN_CTRL1.PRESDIV = TimeSeg->PreDivider - 1U;
            CanBfPtr->CAN_CTRL1.RJW = TimeSeg->RJumpwidth - 1U;

            if (0U == Freeze)
            {
                RetVal = Can_ExitFreezeMode(Id);
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets the CAN bit timing for the arbitration phase of FD frames of
               CAN.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  TimeSeg: A pointer to the CAN bit timing settings
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetFdArbBitTiming(const Can_IdType               Id,
                                              const Can_BitTimingType *const TimeSeg)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (NULL_PTR == TimeSeg)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* Set time segments*/
        if ((0U == TimeSeg->PropSeg) || (0U == TimeSeg->PhaseSeg1) || (0U == TimeSeg->PhaseSeg2) ||
            (0U == TimeSeg->PreDivider) || (0U == TimeSeg->RJumpwidth))
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            CanBfPtr->CAN_CBT.EPROPSEG = TimeSeg->PropSeg - 1U;
            CanBfPtr->CAN_CBT.EPSEG2 = TimeSeg->PhaseSeg2 - 1U;
            CanBfPtr->CAN_CBT.EPSEG1 = TimeSeg->PhaseSeg1 - 1U;
            CanBfPtr->CAN_CBT.EPRESDIV = TimeSeg->PreDivider - 1U;
            CanBfPtr->CAN_CBT.ERJW = TimeSeg->RJumpwidth - 1U;

            if (0U == Freeze)
            {
                RetVal = Can_ExitFreezeMode(Id);
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets the CAN bit timing for the data phase of FD frames.
 *             Those time segment values are passed in by the user and are based
 *             on the required baudrate.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  TimeSeg: A pointer to the CAN bit timing settings
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetFdDataBitTiming(const Can_IdType               Id,
                                               const Can_BitTimingType *const TimeSeg)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (NULL_PTR == TimeSeg)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* Set time segments*/
        if ((0U == TimeSeg->PropSeg) || (0U == TimeSeg->PhaseSeg1) || (0U == TimeSeg->PhaseSeg2) ||
            (0U == TimeSeg->PreDivider) || (0U == TimeSeg->RJumpwidth))
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            CanBfPtr->CAN_FDCBT.FPROPSEG = TimeSeg->PropSeg;
            CanBfPtr->CAN_FDCBT.FPSEG2 = TimeSeg->PhaseSeg2 - 1U;
            CanBfPtr->CAN_FDCBT.FPSEG1 = TimeSeg->PhaseSeg1 - 1U;
            CanBfPtr->CAN_FDCBT.FPRESDIV = TimeSeg->PreDivider - 1U;
            CanBfPtr->CAN_FDCBT.FRJW = TimeSeg->RJumpwidth - 1U;

            if (0U == Freeze)
            {
                RetVal = Can_ExitFreezeMode(Id);
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets the Rx masking type.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Type: select RX mask type
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMaskType(const Can_IdType Id, const Can_RxMaskType Type)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanBfPtr->CAN_MCR.IRMQ = (uint32)Type;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets the CAN Rx MB global mask (standard or extended)
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMbGlobalMask(const Can_IdType Id, const Can_MsgIdType IdType,
                                              const uint32 Mask)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (CAN_MSG_ID_STD == IdType)
        {
            CanWPtr->CAN_RXMGMSK = CAN_CAL_RX_MB_STD_MASK(Mask);
        }
        else
        {
            CanWPtr->CAN_RXMGMSK = CAN_CAL_RX_MB_EXT_MASK(Mask);
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Set Rx Message Buffer 14 mask (standard or extended)
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMb14Mask(const Can_IdType Id, const Can_MsgIdType IdType,
                                          const uint32 Mask)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (CAN_MSG_ID_STD == IdType)
        {
            CanWPtr->CAN_RX14MASK = CAN_CAL_RX_MB_STD_MASK(Mask);
        }
        else
        {
            CanWPtr->CAN_RX14MASK = CAN_CAL_RX_MB_EXT_MASK(Mask);
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Set Rx Message Buffer 15 mask (standard or extended)
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMb15Mask(const Can_IdType Id, const Can_MsgIdType IdType,
                                          const uint32 Mask)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (CAN_MSG_ID_STD == IdType)
        {
            CanWPtr->CAN_RX15MASK = CAN_CAL_RX_MB_STD_MASK(Mask);
        }
        else
        {
            CanWPtr->CAN_RX15MASK = CAN_CAL_RX_MB_EXT_MASK(Mask);
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets Rx MB individual mask
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 *
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMbIndividualMask(const Can_IdType Id, const Can_MsgIdType IdType,
                                                  const uint32 MbIdx, const uint32 Mask)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    Common_ResultStatusType RetVal;
    uint32                  Freeze;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    RetVal = Can_CheckMbId(Id, (uint8)MbIdx);
    if (COMMON_SUCC != RetVal)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (CAN_MSG_ID_STD == IdType)
        {
            CanWPtr->CAN_RXIMR[MbIdx] = CAN_CAL_RX_MB_STD_MASK(Mask);
        }
        else
        {
            CanWPtr->CAN_RXIMR[MbIdx] = CAN_CAL_RX_MB_EXT_MASK(Mask);
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets Rx FIFO global mask. It masks the Rx FIFO ID Filter Table
 *             elements that do not have a corresponding individual mask.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Mask: Mask Value. Its format depends on the RX FIFO id filter
               format. It should be set as follows:

    Format A ID mask:
    bit31 | bit30 |      bit29 ... 1             | bit0
    RTR   | IDE(0)| IDmask(std:29-19, ext:29-1)  | reserved

    Format B ID mask:
    bit31 | bit30 |       bit29 ... 16        | bit 15 | bit 14 | bit13 ... 0
    RTR   | IDE   | ID0(std:29-19, ext:29-16) | RTR    | IDE    | ID1
                                                          (std:13-3, ext:13-0)

    Format C ID mask:
    bit31...bit 24 | bit23...bit16 |  bit15 ...bit8 | bit7 ... bit0
    IDmask0        | IDmask1       |    IDmask2     |    IDmask3

 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxFifoGlobalMask(const Can_IdType Id, const uint32 Mask)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    uint32                  Freeze;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if ((uint32)CanBfPtr->CAN_MCR.RFEN != 0U)
        {
            CanWPtr->CAN_RXFGMASK = Mask;
        }
        else
        {
            /* Do nothing */
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sets Rx FIFO individual mask for the specific ID filter table
 *             element
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  ElementIdx: ID filter table element index. It indicates which
 *                         filter table element the mask is corresponding to.
 *                         It should not exceeds the MB number that is occupied
 *                         by Rx FIFO.
 * @param[in]  Mask: Mask Value. Its format depends on the RX FIFO id filter
               format. It should be set as follows:

    Format A ID mask:
    bit31 | bit30 |      bit29 ... 1             | bit0
    RTR   | IDE(0)| IDmask(std:29-19, ext:29-1)  | reserved

   Format B ID mask:
   bit31 | bit30 |       bit29 ... 16           | bit 15 | bit 14 | bit13 ... 0
   RTR   | IDE   | IDmask0(std:29-19, ext:29-16)| RTR    | IDE    | IDmask1
                                                            (std:13-3, ext:13-0)
   In the extended frame format B, IDmask0/IDmask1 corresponds to the 14 most
   significant bits of the received ID

   Format C ID mask:
   bit31...bit 24 | bit23...bit16 |  bit15 ...bit8 | bit7 ... bit0
   IDmask0        | IDmask1       |    IDmask2     |    IDmask3
   For format C IDmask corresponds to the 8 most significant bits of
   the received ID

 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxFifoIndividualMask(const Can_IdType Id, const uint32 ElementIdx,
                                                    const uint32 Mask)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    uint32                  Freeze;
    uint32                  RxFifoIndividualMaskNum;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if ((uint32)CanBfPtr->CAN_MCR.RFEN != 0U)
        {
            RxFifoIndividualMaskNum = Can_GetNoOfRxFIFOIndividualMask(Id);
            if (ElementIdx <= RxFifoIndividualMaskNum)
            {
                CanWPtr->CAN_RXIMR[ElementIdx] = Mask;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Configure transmit message buffer.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  LocalPrio: the local priority field, if the TX priority mode is
 *                        CAN_TX_PRI_LOCAL_PRI_EN, this parameter indicates the
 *                        local priority.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigTxMb(const Can_IdType Id, const uint8 MbIdx,
                                       const Can_MessageInfoType *const TxInfo, const uint32 MsgId,
                                       const uint8 LocalPrio)
{
    Common_ResultStatusType RetVal;
    Can_TxMsgParamType      TxMsgParam;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    TxMsgParam.MessInfo = TxInfo;
    TxMsgParam.MsgId = MsgId;
    TxMsgParam.MsgData = NULL_PTR;

    if (NULL_PTR == TxInfo)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        RetVal = Can_SetTxMb(Id, MbIdx, &TxMsgParam, (uint32)CAN_MB_TX_INACTIVE, LocalPrio);
    }

    return RetVal;
}

/**
 * @brief      Configures a transmit message buffer for remote frame response
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  MsgData:  data of the message
 * @param[in]  LocalPrio: the local priority field, if the TX priority mode is
 *                        CAN_TX_PRI_LOCAL_PRI_EN, this parameter indicates the
 *                        local priority
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigRemoteResponseMb(const Can_IdType Id, const uint8 MbIdx,
                                                   const Can_MessageInfoType *const TxInfo,
                                                   const uint32 MsgId, const uint8 *const MsgData,
                                                   const uint8 LocalPrio)
{
    Common_ResultStatusType RetVal;
    Can_TxMsgParamType      TxMsgParam;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    TxMsgParam.MessInfo = TxInfo;
    TxMsgParam.MsgId = MsgId;
    TxMsgParam.MsgData = MsgData;

    if (NULL_PTR == TxInfo)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        /* clear MB interrupt status */
        RetVal = Can_ClearMbIntStatus(Id, (uint32)MbIdx);
        if (COMMON_SUCC != RetVal)
        {
            RetVal = COMMON_ERR;
        }
        else
        {
            RetVal = Can_SetTxMb(Id, MbIdx, &TxMsgParam, (uint32)CAN_MB_RX_RANSWER, LocalPrio);
        }
    }
    return RetVal;
}

/**
 * @brief      Configure a Rx message buffer.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  IdType: Type of message ID (standard or extended)
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigRxMb(const Can_IdType Id, const uint8 MbIdx,
                                       const Can_MsgIdType IdType, const uint32 MsgId)
{
    Common_ResultStatusType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    /* Clear the message buffer flag if previous remained triggered*/
    RetVal = Can_ClearMbIntStatus(Id, (uint32)MbIdx);
    if (COMMON_SUCC == RetVal)
    {
        /* Initialize rx mb*/
        RetVal = Can_SetRxMb(Id, MbIdx, IdType, MsgId, CAN_NOT_USED);

        if (COMMON_SUCC == RetVal)
        {
            /* Initialize receive MB*/
            RetVal = Can_SetRxMb(Id, MbIdx, IdType, MsgId, (uint32)CAN_MB_RX_INACTIVE);
        }
        else
        {
            /* Do nothing */
        }

        if (COMMON_SUCC == RetVal)
        {
            /* Clear the message buffer flag if previous remained triggered*/
            RetVal = Can_ClearMbIntStatus(Id, (uint32)MbIdx);
        }
        else
        {
            /* Do nothing */
        }

        if (COMMON_SUCC == RetVal)
        {
            /* Set up MB for receiving data*/
            RetVal = Can_SetRxMb(Id, MbIdx, IdType, MsgId, (uint32)CAN_MB_RX_EMPTY);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Sends a CAN frame. This function sends a CAN frame using
 *             a configured message buffer. Before calling this function,
 *             user needs to make sure that the MB to be configured is inactive,
 *             otherwise, it will return COMMON_BUSY.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index.The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  MsgData:  data of the message
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_BUSY: the MB to be configured is not in inactive status
 *
 */
Common_ResultStatusType Can_Send(const Can_IdType Id, const uint8 MbIdx,
                                 const Can_MessageInfoType *const TxInfo, const uint32 MsgId,
                                 const uint8 *const MsgData)
{
    Can_FdMbRegionType      Region;
    Can_MbType             *MbAddr;
    uint32                  Code;
    Common_ResultStatusType RetVal;
    Can_TxMsgParamType      TxMsgParam;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    TxMsgParam.MessInfo = TxInfo;
    TxMsgParam.MsgId = MsgId;
    TxMsgParam.MsgData = MsgData;

    if (NULL_PTR == TxInfo)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        RetVal = Can_GetMbAddr(Id, MbIdx, &Region, &MbAddr);
        if (COMMON_SUCC == RetVal)
        {
            /* check if it is a valid MB */
            RetVal = Can_CheckMbId(Id, MbIdx);
            if (COMMON_SUCC == RetVal)
            {
                Code = MbAddr->Config.BF.CODE;
                if ((Code != (uint32)CAN_MB_RX_INACTIVE) && (Code != (uint32)CAN_MB_TX_INACTIVE) &&
                    (Code != (uint32)CAN_MB_TX_ABORT))
                {
                    RetVal = COMMON_BUSY;
                }
                else
                {
                    (void)Can_ClearMbIntStatus(Id, (uint32)MbIdx);
                    RetVal = Can_SetTxMb(Id, MbIdx, &TxMsgParam, (uint32)CAN_MB_TX_DATA_REMOTE, 0U);
                }
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    return RetVal;
}

/**
 * @brief      Sends a CAN frame when the TX priority mode is CAN_TX_PRI_LOCAL_PRI_EN
 *             This function sends a CAN frame using a configured message buffer.
 *             It also configures the local priority. Before calling this
 *             function, user needs to make sure that the MB to be configured
 *             is inactive, otherwise, it will return COMMON_BUSY.
 *
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  MsgData: data of the message
 * @param[in]  LocalPrio: the local priority field for the MB
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_BUSY: the MB to be configured is not in inactive status
 *
 */
Common_ResultStatusType Can_SendwithLocalPrio(const Can_IdType Id, const uint8 MbIdx,
                                              const Can_MessageInfoType *const TxInfo,
                                              const uint32 MsgId, const uint8 *const MsgData,
                                              const uint8 LocalPrio)
{
    Can_FdMbRegionType      Region;
    Can_MbType             *MbAddr;
    uint32                  Code;
    Common_ResultStatusType RetVal;
    Can_TxMsgParamType      TxMsgParam;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    TxMsgParam.MessInfo = TxInfo;
    TxMsgParam.MsgId = MsgId;
    TxMsgParam.MsgData = MsgData;

    if (NULL_PTR == TxInfo)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        RetVal = Can_GetMbAddr(Id, MbIdx, &Region, &MbAddr);
        if (COMMON_SUCC == RetVal)
        {
            /* check if it is a valid MB */
            RetVal = Can_CheckMbId(Id, MbIdx);
            if (COMMON_SUCC == RetVal)
            {
                Code = MbAddr->Config.BF.CODE;
                if ((Code != (uint32)CAN_MB_RX_INACTIVE) && (Code != (uint32)CAN_MB_TX_INACTIVE) &&
                    (Code != (uint32)CAN_MB_TX_ABORT))
                {
                    RetVal = COMMON_BUSY;
                }
                else
                {
                    (void)Can_ClearMbIntStatus(Id, (uint32)MbIdx);
                    RetVal = Can_SetTxMb(Id, MbIdx, &TxMsgParam, (uint32)CAN_MB_TX_DATA_REMOTE,
                                         LocalPrio);
                }
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    return RetVal;
}

/**
 * @brief      receive a CAN frame into a configured MB.
 *             Before calling this function, user needs to make sure that the MB
 *             to be configured is inactive, otherwise, it will return COMMON_BUSY.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  IdType: type of message ID (standard or extended)
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_BUSY: the MB to be configured is not in inactive status
 *
 */
Common_ResultStatusType Can_ReceiveMb(const Can_IdType Id, const uint8 MbIdx,
                                      const Can_MsgIdType IdType, const uint32 MsgId)
{
    Can_FdMbRegionType      Region;
    Can_MbType             *MbAddr;
    uint32                  Code;
    Common_ResultStatusType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    RetVal = Can_GetMbAddr(Id, MbIdx, &Region, &MbAddr);
    if (COMMON_SUCC == RetVal)
    {
        /* check if it is a valid MB */
        RetVal = Can_CheckMbId(Id, MbIdx);
        if (COMMON_SUCC == RetVal)
        {
            Code = MbAddr->Config.BF.CODE;
            if ((Code != (uint32)CAN_MB_RX_INACTIVE) && (Code != (uint32)CAN_MB_TX_INACTIVE) &&
                (Code != (uint32)CAN_MB_TX_ABORT))
            {
                RetVal = COMMON_BUSY;
            }
            else
            {
                RetVal = Can_ConfigRxMb(Id, MbIdx, IdType, MsgId);
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Configure RX FIFO ID filter table elements
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Format: the ID filter format
 * @param[in]  IdFilterTable: points to the ID filter table
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 * @note
 *       The number of elements in the ID filter table is defined by the
 *       following formula:
 *       - for format A: the number of Rx FIFO ID filters
 *       - for format B: twice the number of Rx FIFO ID filters
 *       - for format C: four times the number of Rx FIFO ID filters
 *       The user must provide the exact number of elements in order to avoid
 *       any misconfiguration.
 *
 *       Each element in the ID filter table specifies an ID to be used as
 *       acceptance criteria for the FIFO as follows:
 *       - for format A: In the standard frame format, bits 10 to 0 of the ID
 *         are used for frame identification. In the extended frame format, bits
 *         28 to 0 are used.
 *       - for format B: In the standard frame format, bits 10 to 0 of the ID
 *         are used for frame identification. In the extended frame format, only
 *         the 14 most significant bits (28 to 15) of the ID are compared to the
 *         14 most significant bits (28 to 15) of the received ID.
 *       - for format C: In both standard and extended frame formats, only the 8
 *         most significant bits(10 to 3 for standard, 28 to 21 for extended) of
 *         the ID are compared to the 8 most significant bits (10 to 3 for
 *         standard, 28 to 21 for extended) of the received ID.
 *
 */
Common_ResultStatusType Can_ConfigRxFifo(const Can_IdType Id, const Can_RxFifoIdFormatType Format,
                                         const Can_IdFilterType *const IdFilterTable)
{
    Reg_Can_BfType         *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    uint32                  Freeze;
    uint32                  FilterNum;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (NULL_PTR == IdFilterTable)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        FilterNum = CAN_RXFIFO_FILTER_NUM((uint32)CanBfPtr->CAN_CTRL2.RFFN);
        if (0U == Freeze)
        {
            RetVal = Can_EnterFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
        if (COMMON_SUCC == RetVal)
        {
            /* clear RX FIFO */
            CanWPtr->CAN_IFLAG1 = 1U;
            switch (Format)
            {
                case (CAN_RX_FIFO_ID_FORMAT_A):
                    /* One full ID (standard and extended) per ID Filter Table element.*/
                    CanBfPtr->CAN_MCR.IDAM = (uint32)Format;
                    Can_ComputeFifoModeATable(Id, FilterNum, IdFilterTable);
                    break;

                case (CAN_RX_FIFO_ID_FORMAT_B):
                    /* Two full standard IDs or two partial 14-bit */
                    /*(standard and extended) IDs*/
                    /* per ID Filter Table element.*/
                    CanBfPtr->CAN_MCR.IDAM = (uint32)Format;
                    Can_ComputeFifoModeBTable(Id, FilterNum, IdFilterTable);
                    break;

                case (CAN_RX_FIFO_ID_FORMAT_C):
                    /* Four partial 8-bit Standard IDs per ID Filter Table element.*/
                    CanBfPtr->CAN_MCR.IDAM = (uint32)Format;
                    Can_ComputeFifoModeCTable(Id, FilterNum, IdFilterTable);
                    break;

                case (CAN_RX_FIFO_ID_FORMAT_D):
                    /* All frames rejected.*/
                    CanBfPtr->CAN_MCR.IDAM = (uint32)Format;
                    break;
                default:
                    /* Should not get here */
                    break;
            }

            if (0U == Freeze)
            {
                RetVal = Can_ExitFreezeMode(Id);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return RetVal;
}

/**
 * @brief      Get a message buffer field values.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[out] MsgBuff: point to the address where the message buffer will be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 * @note       This API also clears the MB interrupt flag. The user must call this API in the
 *             callback function of the MB interrupt when reception is complete.
 *             Otherwise, the MB interrupt will be repeatedly triggered.
 */
Common_ResultStatusType Can_GetMsgBuff(const Can_IdType Id, const uint32 MbIdx,
                                       Can_MsgBufType *const MsgBuff)
{
    uint32                  PayloadSize;
    uint32                  ConfiguredPayloadSize;
    Can_FdMbRegionType      Region;
    Can_MbType             *MbAddr;
    Can_MbType              TmpMb;
    Common_ResultStatusType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    if (NULL_PTR == MsgBuff)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        RetVal = Can_GetMbAddr(Id, (uint8)MbIdx, &Region, &MbAddr);
        if (COMMON_SUCC == RetVal)
        {
            RetVal = Can_CheckMbId(Id, (uint8)MbIdx);
        }
        else
        {
            /* Do nothing */
        }

        if (COMMON_SUCC == RetVal)
        {
            ConfiguredPayloadSize = Can_GetPayloadSize(Id, Region);
            RetVal = Can_CopyMbBuff(Id, (uint8)MbIdx, MbAddr, &TmpMb, ConfiguredPayloadSize);
            if (COMMON_SUCC == RetVal)
            {
                MbAddr = &TmpMb;

                PayloadSize = Can_ComputePayloadSize((uint32)(MbAddr->Config.BF.DLC));
                if (PayloadSize > ConfiguredPayloadSize)
                {
                    PayloadSize = ConfiguredPayloadSize;
                }
                else
                {
                    /* Do nothing */
                }

                Can_ParseMbBuff(MbAddr, MsgBuff, PayloadSize);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return RetVal;
}

/**
 * @brief      Read a frame in RX FIFO.
 *
 * @param[in]  Id: select the CAN ID
 * @param[out] MsgBuff: point to the address where the message buffer will be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MsgBuff is null pointer
 *
 */
Common_ResultStatusType Can_ReadRxFifo(const Can_IdType Id, Can_MsgBufType *const MsgBuff)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;
    uint32                  PayloadSize;
    uint32                  ConfiguredPayloadSize;
    const Reg_Can_WType    *CanWPtr;
    const Can_MbType       *MbAddr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    MbAddr = (Can_MbType *)(uint32) & (CanWPtr->CAN_MB[0].CS);

    if (NULL_PTR == MsgBuff)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        PayloadSize = Can_ComputePayloadSize((uint32)MbAddr->Config.BF.DLC);
        ConfiguredPayloadSize = Can_GetPayloadSize(Id, CAN_FD_MB_REGION_0);
        if (PayloadSize > ConfiguredPayloadSize)
        {
            PayloadSize = ConfiguredPayloadSize;
        }
        else
        {
            /* Do nothing */
        }

        Can_ParseMbBuff(MbAddr, MsgBuff, PayloadSize);
    }
    return RetVal;
}

/**
 * @brief     make the MB to inactive status and disable the interrupt of this
 *            MB. The MBs occupied by RX FIFO can not be handle by this function.
 *            If MB is RX MB, it will become CAN_MB_RX_INACTIVE after
 *            this function; if MB is TX MB, it will become CAN_MB_TX_INACTIVE
 *            or CAN_MB_TX_ABORT after this function.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_InactiveMb(const Can_IdType Id, const uint8 MbIdx)
{
    Can_FdMbRegionType      Region;
    Can_MbType             *MbAddr;
    Common_ResultStatusType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    RetVal = Can_GetMbAddr(Id, MbIdx, &Region, &MbAddr);
    if (COMMON_SUCC == RetVal)
    {
        /* check if it is a valid MB */
        RetVal = Can_CheckMbId(Id, MbIdx);
        if (COMMON_SUCC == RetVal)
        {
            /* disable interrupt */
            (void)Can_SetMbIntMask(Id, (uint32)MbIdx, COMMON_MASK);
            /* clear interrupt status */
            (void)Can_ClearMbIntStatus(Id, (uint32)MbIdx);
            RetVal = Can_InactiveMbCode(Id, MbIdx, MbAddr);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief     It selects How CAN recovers from bus off state. If
 *            CAN_BUS_OFF_RECOV_AUTO is selected, automatic recovering from Bus
 *            Off state occurs according to the CAN Specification. If
 *            CAN_BUS_OFF_RECOV_MANUAL is selected, user can call
 *            Can_RecoverFromBusOffManually() to recover from bus off state.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Recov: It selects how to recover from bus off.
 *
 * @return     None
 *
 * @note this function shall be called before entering bus off state. If CAN
 *       recovers from bus off manually through Can_RecoverFromBusOffManually(),
 *       and user need to select CAN_BUS_OFF_RECOV_MANUAL for the next time,
 *       this function shall be called again.
 *
 */
void Can_SetBusOffRecoveryScheme(const Can_IdType Id, const Can_BusOffRecoveryType Recov)
{
    Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    CanBfPtr->CAN_CTRL1.BOFFREC = (uint32)Recov;
}

/**
 * @brief      If CAN_BUS_OFF_RECOV_MANUAL is selected, user can call
 *             Can_RecoverFromBusOffManually() to recover from bus off state.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 *
 */
void Can_RecoverFromBusOffManually(const Can_IdType Id)
{
    Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    CanBfPtr->CAN_CTRL1.BOFFREC = 0U;
}

/**
 * @brief      Enables the Transceiver Delay Compensation feature in CAN FD mode
 *             and sets the Transceiver Delay Compensation Offset (offset value
 *             to be added to the measured transceiver's loop delay in order to
 *             define the position of the delayed comparison point when bit rate
 *             switching is active).
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Offset: Transceiver Delay Compensation Offset. valid range is [0, 31].
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnableFdTdc(const Can_IdType Id, const uint8 Offset)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    uint32                  RegVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    /* TDC must be disabled when Loop Back mode is enabled */
    if (1U == (uint32)CanBfPtr->CAN_CTRL1.LPB)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        RegVal = CanWPtr->CAN_FDCTRL;
        RegVal &= (uint32)(~(CAN_FDCTRL_TDCFAIL_MASK | CAN_FDCTRL_TDCOFF_MASK));
        RegVal |= CAN_FDCTRL_TDCEN_MASK;
        RegVal |= (((uint32)Offset << CAN_FDCTRL_TDCOFF_SHIFT) & CAN_FDCTRL_TDCOFF_MASK);
        CanWPtr->CAN_FDCTRL = RegVal;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Disables the Transceiver Delay Compensation feature in CAN FD mode
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisableFdTdc(const Can_IdType Id)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanWPtr->CAN_FDCTRL &= (uint32)(~(CAN_FDCTRL_TDCFAIL_MASK | CAN_FDCTRL_TDCEN_MASK));

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief   Gets the value of the Transceiver Delay Compensation.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return  uint8: The value of the transceiver loop delay measured from the transmitted
 *          EDL to R0 transition edge to the respective received one added to the TDCOFF value.
 */
uint8 Can_GetTdcValue(const Can_IdType Id)
{
    const Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    return (uint8)(CanBfPtr->CAN_FDCTRL.TDCVAL);
}

/**
 * @brief     Gets the value of the TDC Fail flag.
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    Common_FlagStatusType: the value of the TDC Fail flag.
 * @retval    COMMON_SET: indicates that the TDC mechanism is out of range, unable to
 *                        compensate the transceiver's loop delay and successfully compare the
 *                        delayed received bits to the transmitted ones.
 * @retval    COMMON_RESET: measured loop delay is in range.
 */
Common_FlagStatusType Can_GetTdcFail(const Can_IdType Id)
{
    const Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    return ((uint32)CanBfPtr->CAN_FDCTRL.TDCFAIL != 0U) ? COMMON_SET : COMMON_RESET;
}

/**
 * @brief     Clears the TDC Fail flag.
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    None
 *
 */
void Can_ClearTdcFail(const Can_IdType Id)
{
    Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    CanBfPtr->CAN_FDCTRL.TDCFAIL = 1U;
}

/**
 * @brief  if a message is received by RX FIFO, this function can get the number
 *         of the ID filter which the received message hit. It is only valid,
 *         when CAN_IFLAG1[BUF5I] is asserted.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     uint32: Hit id
 */
uint32 Can_GetRxFifoIdHit(const Can_IdType Id)
{
    const Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    return (uint32)CanBfPtr->CAN_RXFIR.IDHIT;
}

/**
 * @brief  Set the code of a message buffer
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: Index of the message buffer.
 *                    The MB should not be occupied by RX FIFO if RX FIFO is
 *                    enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  Code: the code to be set
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_ERR: MbIdx is invalid, can not find the MB
 * @retval     COMMON_SUCC: success
 */
Common_ResultStatusType Can_SetMbCode(const Can_IdType Id, const uint32 MbIdx,
                                      const Can_MbCodeType Code)
{
    Can_MbType             *MbAddr;
    Common_ResultStatusType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    RetVal = Can_GetMbAddr(Id, (uint8)MbIdx, NULL_PTR, &MbAddr);
    if (COMMON_SUCC == RetVal)
    {
        RetVal = Can_CheckMbId(Id, (uint8)MbIdx);
        if (COMMON_SUCC == RetVal)
        {
            MbAddr->Config.BF.CODE = (uint32)Code;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

#if (1U == CAN_ABORT_EN)
/**
 * @brief  Writes the abort code into the CODE field of the requested Tx message
 *         buffer to abort transmission. User needs to check if MB transmission
 *         is aborted or not after this function. It is suggested to use
 *         Can_InactiveMb() to abort MB transmission instead of this function.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: Index of the message buffer.
 *                    The MB should not be occupied by RX FIFO if RX FIFO is
 *                    enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_SUCC: success
 *
 * @note  This function is available only when CAN_ABORT_EN = 1U
 *
 */
Common_ResultStatusType Can_AbortTxMb(const Can_IdType Id, const uint32 MbIdx)
{
    return Can_SetMbCode(Id, MbIdx, CAN_MB_TX_ABORT);
}
#endif

/**
 * @brief  Enable/Disable global network time mechanism. If enabled, it resets
 *         the free running timer each time a message is received in message
 *         buffer 0. This feature provides means to synchronize multiple
 *         CAN stations with a special "SYNC" message, that is, global
 *         network time. If Rx FIFO is enabled, the first available mailbox,
 *         according to CAN_CTRL2[RFFN] setting, is used for timer
 *         synchronization instead of MB0.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  State: timer sync feature enable or not
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: some error
 */
Common_ResultStatusType Can_ControlGlobalNetworkTime(const Can_IdType              Id,
                                                     const Common_ControlStateType State)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanBfPtr->CAN_CTRL1.TSYC = (uint32)State;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief     Get the lowest number inactive MB
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    uint8: the lowest number inactive MB.
 * @retval    0 - 127: the lowest number inactive MB
 * @retval    0xFF: it means that there is no inactive MB or it can not be read at this moment.
 *
 */
uint8 Can_GetInactiveMb(const Can_IdType Id)
{
    const Reg_Can_BfType *CanBfPtr;

    uint8 RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    RetVal = CAN_INVALID_INACTIVE_MB_NUM;

    if ((uint32)CanBfPtr->CAN_ESR2.VPS != 0U)
    {
        if ((uint32)CanBfPtr->CAN_ESR2.IMB != 0U)
        {
            RetVal = (uint8)(CanBfPtr->CAN_ESR2.LPTM);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Get the code of a message buffer.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: Index of the message buffer.
 *                    The MB should not be occupied by RX FIFO if RX FIFO is
 *                    enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[out] Code: the code will be stored in the memory that pointed by this pointer
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_GetMbCode(const Can_IdType Id, const uint32 MbIdx, uint32 *const Code)
{
    Can_MbType             *MbAddr;
    Common_ResultStatusType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    if (NULL_PTR == Code)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        RetVal = Can_GetMbAddr(Id, (uint8)MbIdx, NULL_PTR, &MbAddr);
        if (COMMON_SUCC == RetVal)
        {
            RetVal = Can_CheckMbId(Id, (uint8)MbIdx);
            if (COMMON_SUCC == RetVal)
            {
                *Code = MbAddr->Config.BF.CODE;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return RetVal;
}

/**
 * @brief  enable timeout to be a wakeup source for Pretended Networking.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Timeout: timeout value.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnablePnTimeoutWakeup(const Can_IdType Id, const uint16 Timeout)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* set timeout value */
        CanBfPtr->CAN_CTRL2_PN.MATCHTO = Timeout;
        /* enable timeout as a wakeup source */
        RetVal = Can_SetIntMask(Id, CAN_INT_PN_WAKEUP_TIMEOUT, COMMON_UNMASK, 0U, 0U, 0U, 0U);
        if (COMMON_SUCC == RetVal)
        {
            if (0U == Freeze)
            {
                RetVal = Can_ExitFreezeMode(Id);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief  Disable timeout to be a wakeup source for Pretended Networking.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisablePnTimeoutWakeup(const Can_IdType Id)
{
    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    return Can_SetIntMask(Id, CAN_INT_PN_WAKEUP_TIMEOUT, COMMON_MASK, 0U, 0U, 0U, 0U);
}

/**
 * @brief  enable and config the wakeup source of receiving matched messages
 *         for Pretended Networking.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Config: match wakeup config.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnablePnMatchWakeup(const Can_IdType                   Id,
                                                const Can_PnMatchConfigType *const Config)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (NULL_PTR == Config)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanBfPtr->CAN_CTRL1_PN.NMATCH = Config->NumMatches;
        CanBfPtr->CAN_CTRL1_PN.FCS = (uint32)(Config->MatchScheme);
        CanBfPtr->CAN_CTRL1_PN.IDFS = (uint32)(Config->IdFilterType);
        CanBfPtr->CAN_CTRL1_PN.PLFS = (uint32)(Config->PayloadFilterType);

        /* config ID filter1 */
        CanBfPtr->CAN_FLT_ID1.FLT_IDE = (uint32)(Config->IdFilter1.IdType);
        CanBfPtr->CAN_FLT_ID1.FLT_RTR = (uint32)(Config->IdFilter1.RemoteFlag);
        if (CAN_MSG_ID_EXT == Config->IdFilter1.IdType)
        {
            CanBfPtr->CAN_FLT_ID1.FLT_ID1 = Config->IdFilter1.Id;
        }
        else
        {
            CanBfPtr->CAN_FLT_ID1.FLT_ID1 = Config->IdFilter1.Id << CAN_ID_STD_SHIFT;
        }
        /* set the mask for IDE and RTR */
        CanBfPtr->CAN_FLT_ID2_IDMASK.IDE_MSK = (uint32)(Config->IdFilter2.IdType);
        CanBfPtr->CAN_FLT_ID2_IDMASK.RTR_MSK = (uint32)(Config->IdFilter2.RemoteFlag);

        /* Configure the ID filter2, if needed */
        /*(as mask for exact matching or higher limit for range matching) */
        if ((CAN_PN_MATCH_EXACT == Config->IdFilterType) ||
            (CAN_PN_MATCH_RANGE == Config->IdFilterType))
        {
            /* config ID filter2 */
            if (CAN_MSG_ID_EXT == Config->IdFilter2.IdType)
            {
                CanBfPtr->CAN_FLT_ID2_IDMASK.FLT_ID2_IDMASK = Config->IdFilter2.Id;
            }
            else

            {
                CanBfPtr->CAN_FLT_ID2_IDMASK.FLT_ID2_IDMASK = Config->IdFilter2.Id
                                                              << CAN_ID_STD_SHIFT;
            }
        }
        else
        {
            /* Do nothing */
        }

        /* config payload match */
        if ((CAN_FILTER_ID_PAYLOAD == Config->MatchScheme) ||
            (CAN_FILTER_ID_PAYLOAD_NTIMES == Config->MatchScheme))
        {
            CanBfPtr->CAN_FLT_DLC.FLT_DLC_LO = Config->PayloadFilter.DlcLow;
            CanBfPtr->CAN_FLT_DLC.FLT_DLC_HI = Config->PayloadFilter.DlcHigh;
            CanBfPtr->CAN_PL1_LO.DATA_BYTE_0 = Config->PayloadFilter.Payload1[CAN_INDEX_0];
            CanBfPtr->CAN_PL1_LO.DATA_BYTE_1 = Config->PayloadFilter.Payload1[CAN_INDEX_1];
            CanBfPtr->CAN_PL1_LO.DATA_BYTE_2 = Config->PayloadFilter.Payload1[CAN_INDEX_2];
            CanBfPtr->CAN_PL1_LO.DATA_BYTE_3 = Config->PayloadFilter.Payload1[CAN_INDEX_3];
            CanBfPtr->CAN_PL1_HI.DATA_BYTE_4 = Config->PayloadFilter.Payload1[CAN_INDEX_4];
            CanBfPtr->CAN_PL1_HI.DATA_BYTE_5 = Config->PayloadFilter.Payload1[CAN_INDEX_5];
            CanBfPtr->CAN_PL1_HI.DATA_BYTE_6 = Config->PayloadFilter.Payload1[CAN_INDEX_6];
            CanBfPtr->CAN_PL1_HI.DATA_BYTE_7 = Config->PayloadFilter.Payload1[CAN_INDEX_7];

            /* Configure the second payload, if needed */
            /*(as mask for exact matching or higher limit for range matching) */
            if ((CAN_PN_MATCH_EXACT == Config->PayloadFilterType) ||
                (CAN_PN_MATCH_RANGE == Config->PayloadFilterType))
            {
                CanBfPtr->CAN_PL2_PLMASK_LO.DATA_BYTE_0 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_0];
                CanBfPtr->CAN_PL2_PLMASK_LO.DATA_BYTE_1 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_1];
                CanBfPtr->CAN_PL2_PLMASK_LO.DATA_BYTE_2 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_2];
                CanBfPtr->CAN_PL2_PLMASK_LO.DATA_BYTE_3 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_3];
                CanBfPtr->CAN_PL2_PLMASK_HI.DATA_BYTE_4 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_4];
                CanBfPtr->CAN_PL2_PLMASK_HI.DATA_BYTE_5 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_5];
                CanBfPtr->CAN_PL2_PLMASK_HI.DATA_BYTE_6 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_6];
                CanBfPtr->CAN_PL2_PLMASK_HI.DATA_BYTE_7 =
                    Config->PayloadFilter.Payload2[CAN_INDEX_7];
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }

        /* enable wakeup match */
        RetVal = Can_SetIntMask(Id, CAN_INT_PN_WAKEUP_MATCH, COMMON_UNMASK, 0U, 0U, 0U, 0U);
        if ((COMMON_SUCC == RetVal) && (0U == Freeze))
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief     Disable the wakeup source of receiving matched messages for Pretended Networking.
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    Common_ResultStatusType: result status
 * @retval    COMMON_SUCC: success
 * @retval    COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisablePnMatchWakeup(const Can_IdType Id)
{
    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    return Can_SetIntMask(Id, CAN_INT_PN_WAKEUP_MATCH, COMMON_MASK, 0U, 0U, 0U, 0U);
}

/**
 * @brief      Configures Pretended Networking settings.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  PnConfig: Points to the Pretended Networking configuration structure.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnablePn(const Can_IdType Id, const Can_PnConfigType *const PnConfig)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (NULL_PTR == PnConfig)
    {
        RetVal = COMMON_ERR;
    }
    else if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* disable self wakeup */
        CanBfPtr->CAN_MCR.SLFWAK = 0U;

        if (COMMON_ENABLE == PnConfig->WakeUpTimeout)
        {
            RetVal = Can_EnablePnTimeoutWakeup(Id, PnConfig->Timeout);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (COMMON_ENABLE == PnConfig->WakeUpMatch)
        {
            RetVal = Can_EnablePnMatchWakeup(Id, &(PnConfig->MatchConfig));
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanBfPtr->CAN_MCR.PNET_EN = 1U;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Disable Pretended Networking settings.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisablePn(const Can_IdType Id)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        CanBfPtr->CAN_MCR.PNET_EN = 0U;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Get a wakeup message buffer field values.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  WmbIdx: wakeup MB index. Its range is 0-3.
 * @param[out] MsgBuff: point to the address where the message buffer will be stored.
 *                      The size is 8 at least.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MsgBuff is null pointer
 *
 */
Common_ResultStatusType Can_GetWakeupMsgBuff(const Can_IdType Id, const uint32 WmbIdx,
                                             Can_MsgBufType *const MsgBuff)
{
    const Reg_Can_BfType   *CanBfPtr;
    const Reg_Can_WType    *CanWPtr;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    COMMON_ASSERT(WmbIdx < CAN_WAKEUP_MB_SIZE);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    if (NULL_PTR == MsgBuff)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        MsgBuff->DataLen = (uint8)(CanBfPtr->CAN_WMB[WmbIdx].CS.DLC);
        MsgBuff->Cs = CanWPtr->CAN_WMB[WmbIdx].CS;
        if ((uint32)CanBfPtr->CAN_WMB[WmbIdx].CS.IDE != 0U)
        {
            MsgBuff->MsgId = CanBfPtr->CAN_WMB[WmbIdx].ID.ID;
        }
        else
        {
            MsgBuff->MsgId = CanWPtr->CAN_WMB[WmbIdx].ID >> CAN_ID_STD_SHIFT;
        }

        MsgBuff->Data[CAN_INDEX_0] = (CanBfPtr->CAN_WMB[WmbIdx].D03.DATA_BYTE_0);
        MsgBuff->Data[CAN_INDEX_1] = (CanBfPtr->CAN_WMB[WmbIdx].D03.DATA_BYTE_1);
        MsgBuff->Data[CAN_INDEX_2] = (CanBfPtr->CAN_WMB[WmbIdx].D03.DATA_BYTE_2);
        MsgBuff->Data[CAN_INDEX_3] = (CanBfPtr->CAN_WMB[WmbIdx].D03.DATA_BYTE_3);
        MsgBuff->Data[CAN_INDEX_4] = (CanBfPtr->CAN_WMB[WmbIdx].D47.DATA_BYTE_4);
        MsgBuff->Data[CAN_INDEX_5] = (CanBfPtr->CAN_WMB[WmbIdx].D47.DATA_BYTE_5);
        MsgBuff->Data[CAN_INDEX_6] = (CanBfPtr->CAN_WMB[WmbIdx].D47.DATA_BYTE_6);
        MsgBuff->Data[CAN_INDEX_7] = (CanBfPtr->CAN_WMB[WmbIdx].D47.DATA_BYTE_7);
    }

    return RetVal;
}

/**
 * @brief  Enable self wakeup function.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntEn: it indicates if the self wakeup interrupt is enabled.
 *                    If it is required to wake up the chip from stop mode
 *                    through self wakeup. IntEn has to be set to COMMON_ENABLE.
 * @param[in]  FilterEn: it indicates if the low-pass filter is enabled to
 *                        protect the Rx CAN input from spurious wake up
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnableSelfWakeup(const Can_IdType              Id,
                                             const Common_ControlStateType IntEn,
                                             const Common_ControlStateType FilterEn)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* enable self wakeup */
        CanBfPtr->CAN_MCR.SLFWAK = 1U;
        CanBfPtr->CAN_MCR.WAKSRC = (uint32)FilterEn;

        if (COMMON_ENABLE == IntEn)
        {
            /* enable self wakeup interrupt */
            RetVal = Can_SetIntMask(Id, CAN_INT_SELF_WAKEUP, COMMON_UNMASK, 0U, 0U, 0U, 0U);
        }
        else
        {
            /* disable self wakeup interrupt */
            RetVal = Can_SetIntMask(Id, CAN_INT_SELF_WAKEUP, COMMON_MASK, 0U, 0U, 0U, 0U);
        }
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Disable self wakeup function.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisableSelfWakeup(const Can_IdType Id)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* disable self wakeup */
        CanBfPtr->CAN_MCR.SLFWAK = 0U;

        /* disable self wakeup interrupt */
        RetVal = Can_SetIntMask(Id, CAN_INT_SELF_WAKEUP, COMMON_MASK, 0U, 0U, 0U, 0U);
        if (COMMON_SUCC == RetVal)
        {
            if (0U == Freeze)
            {
                RetVal = Can_ExitFreezeMode(Id);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Enable enter into wait mode when received entering into wait mode request.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
void Can_EnableDozeMode(const Can_IdType Id)
{
    Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    CanBfPtr->CAN_MCR.DOZE = 1U;
}

/**
 * @brief      Disable enter into wait mode when received entering into wait mode request.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
void Can_DisableDozeMode(const Can_IdType Id)
{
    Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    CanBfPtr->CAN_MCR.DOZE = 0U;
}

/**
 * @brief      Config the action when received a remote request frame
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  AutoResponse: config if remote response frame is transmitted
 *                          automatically after receiving a remote request frame.
 *                         - COMMON_ENABLE: The received remote request frame is not
 *                            stored and remote response frame, which is
 *                            configured through function
 *                            Can_ConfigRemoteResponseMb() is transmitted
 *                            automatically
 *                         - COMMON_DISABLE: remote request frame is stored in the
 *                           same fashion of a data frame in a RX message buffer,
 *                           configured through function Can_ReceiveMb(),
 *                           no automatic remote response is transmitted.
 *                         if RXFIFO is enabled and used to receive remote
 *                         request, remote request frame is stored and no
 *                         automatic remote response is transmitted.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigRemoteFrame(const Can_IdType              Id,
                                              const Common_ControlStateType AutoResponse)
{
    Reg_Can_BfType         *CanBfPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        if (COMMON_ENABLE == AutoResponse)
        {
            CanBfPtr->CAN_CTRL2.RRS = 0U;
        }
        else
        {
            CanBfPtr->CAN_CTRL2.RRS = 1U;
        }

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Read a frame in Enhanced RX FIFO.
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 * @param[out] MsgBuff: point to the address where the message buffer will be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the parameter is invalid
 *
 */
Common_ResultStatusType Can_ReadEnhancedRxFifo(const Can_IdType Id, Can_MsgBufType *const MsgBuff)
{
    const Reg_Can_WType *CanWPtr;
    uint32               PayloadSize;
    const Can_MbType    *MbAddr;

    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_ENHANCED_RXFIFO_INSTANCE_NUM);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    MbAddr = (Can_MbType *)((uint32)CanWPtr + CAN_RAM_ENHANCED_RX_FIFO_ADDR);

    if (NULL_PTR == MsgBuff)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        /* Compute payload size */
        PayloadSize = Can_ComputePayloadSize((uint32)MbAddr->Config.BF.DLC);

        Can_ParseMbBuff(MbAddr, MsgBuff, PayloadSize);
    }
    return RetVal;
}

/**
 * @brief      This function returns which Enhanced RX FIFO Filter Element(ERFFEL) was hit by the
 *             received message that is in the output of the Enhanced RX FIFO.
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 *
 * @return     uint32: Hit id
 */
uint32 Can_GetEnhancedRxFifoIdHit(const Can_IdType Id)
{
    const Reg_Can_WType  *CanWPtr;
    const Reg_Can_BfType *CanBfPtr;
    uint32                FilterIdx;
    uint32                DlcValue;
    uint32                IdHitOffset;
    uint32                IdHitAux;
    uint32                IdHit;
    uint32                NumOfExtIDFilter;

    const uint32 IdHitOffsetMap[CAN_DLC_NUM] = {2U, 3U, 3U, 3U, 3U, 4U,  4U,  4U,
                                                4U, 5U, 6U, 7U, 8U, 10U, 14U, 18U};

    const volatile uint32 *MbAddr;

    COMMON_ASSERT((uint32)Id < CAN_ENHANCED_RXFIFO_INSTANCE_NUM);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    MbAddr = (volatile uint32 *)((uint32)CanWPtr + CAN_RAM_ENHANCED_RX_FIFO_ADDR);
    
    NumOfExtIDFilter = (uint32)(CanBfPtr->CAN_ERFCR.NEXIF);

    if (0U == (MbAddr[0U] & CAN_RTR_MASK))
    {
        DlcValue = (uint32)((MbAddr[0U] >> CAN_DLC_SHIFT) & CAN_4_BIT_MASK);
    }
    else
    {
        DlcValue = 0U;
    }
    IdHitOffset = IdHitOffsetMap[DlcValue];
    /* Extract the IDHIT */
    IdHitAux = (uint32)((MbAddr[IdHitOffset]) & CAN_8_BIT_MASK);
    FilterIdx =
    ((MbAddr[0U] & CAN_MB_CS_IDE_MASK) != 0U) ? IdHitAux : (NumOfExtIDFilter + IdHitAux);
    IdHit = Can_EnhancedFilterIdMap[Id][FilterIdx];

    return IdHit;
}

/**
 * @brief      Enable Enhanced RX FIFO and configure Enhanced RX FIFO ID filter table elements
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 * @param[in]  Config: pointer to the Enhanced RX FIFO configuration structure
 * @param[in]  IdFilterTable: pointer to the ID filter table
 *
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 * @note    The Enhanced RX FIFO DMA feature only supports watermark set to 1(CAN_ERFCR[ERFWM]=0),
 *          that is equivalent to the maximum number of CAN frames that DMA can transfer at a time.
 */
Common_ResultStatusType
Can_ConfigEnhancedRxFifo(const Can_IdType Id, const Can_EnhancedRxFifoConfigType *const Config,
                         const Can_EnhancedIdFilterType *const IdFilterTable)
{
    Reg_Can_BfType *CanBfPtr;
    Reg_Can_WType  *CanWPtr;
    uint32          Freeze;

    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT(IdFilterTable != NULL_PTR);
    COMMON_ASSERT(0U == (Config->StdFilterNum & (uint32)1U));
    COMMON_ASSERT(((Config->StdFilterNum >> 1U) + Config->ExtFilterNum) >= 1U);
    COMMON_ASSERT(((Config->StdFilterNum >> 1U) + Config->ExtFilterNum) <=
                  CAN_ERF_ID_FILTER_EXT_NUM);
    COMMON_ASSERT((Config->Watermark >= 1U) && (Config->Watermark <= CAN_ENHANCED_RX_FIFO_DEPTH));
    COMMON_ASSERT((COMMON_DISABLE == Config->DmaEn) || ((1U == Config->Watermark)));
    COMMON_ASSERT((COMMON_DISABLE == Config->DmaEn) ||
                  ((Config->DmaWordNum >= 1U) &&
                   (Config->DmaWordNum <= CAN_RAM_ENHANCED_RX_FIFO_LEN_IN_WORD)));
    COMMON_ASSERT((CAN_ID_0 == Id) || (CAN_ID_1 == Id));

    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }

    /* Enhanced RX FIFO and Legacy RX FIFO cannot be enabled at the same time. */
    if (1U == (uint32)CanBfPtr->CAN_MCR.RFEN)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        /* Enable Enhanced RX FIFO */
        CanBfPtr->CAN_ERFCR.ERFEN = 1U;
        /* Clear Enhanced RX FIFO and RX FIFO status flag */
        CanWPtr->CAN_ERFSR = CAN_ENHANCED_RXFIFO_STATUS_MASK;
        /* Set the number of Enhanced RX FIFO filters */
        CanBfPtr->CAN_ERFCR.NFE = ((Config->StdFilterNum >> 1U) + Config->ExtFilterNum) - 1U;
        /* Set the number of Extended ID filters */
        CanBfPtr->CAN_ERFCR.NEXIF = Config->ExtFilterNum;
        /* Set the Enhanced RX FIFO watermark */
        CanBfPtr->CAN_ERFCR.ERFWM = (Config->Watermark > 0U) ? (Config->Watermark - 1U) : 0U;
        /* Enable or disable the Enhanced RX FIFO DMA transfer */
        CanBfPtr->CAN_MCR.DMAE = (uint32)Config->DmaEn;
        if (COMMON_ENABLE == Config->DmaEn)
        {
            /* Configure the number of words to be transferred by DMA for each data element */
            CanBfPtr->CAN_ERFCR.DMALW = (Config->DmaWordNum > 0U) ? (Config->DmaWordNum - 1U) : 0U;
        }
        else
        {
            /* Do nothing */
        }

        Can_SetEnhancedRxFifoFilter(Id, IdFilterTable);

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Disable Enhanced RX FIFO
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the parameter is invalid
 *
 */
Common_ResultStatusType Can_DisableEnhancedRxFifo(const Can_IdType Id)
{
    Reg_Can_BfType *CanBfPtr;
    uint32          Freeze;

    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_ENHANCED_RXFIFO_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_SUCC == RetVal)
    {
        /* Disable Enhanced RX FIFO */
        CanBfPtr->CAN_ERFCR.ERFEN = 0U;

        if (0U == Freeze)
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief     Get the number of CAN messages stored in the Enhanced Rx FIFO. This is only valid with
 *            CAN_ID_0, CAN_ID_1.
 * @param[in] Id: select the CAN ID
 *
 * @return    uint8: the number of CAN messages stored in the Enhanced Rx FIFO.
 */
uint8 Can_GetEnhancedRxFifoLevel(const Can_IdType Id)
{
    const Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((CAN_ID_0 == Id) || (CAN_ID_1 == Id));
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    return (uint8)CanBfPtr->CAN_ERFSR.ERFEL;
}

/**
 * @brief      Install callback function for interrupts except message buffer
 *             interrupts.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the input parameter is invalid
 *
 */
Common_ResultStatusType Can_InstallCallBackFunc(const Can_IdType Id, const Can_IntType IntType,
                                                Isr_CbFuncType *const CbFun)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

    if ((uint32)IntType >= ((uint32)CAN_INT_ALL - 1U))
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        Can_IsrCbFunc[Id].Cbf[IntType] = CbFun;
    }

    return RetVal;
}

/**
 * @brief      Install callback function for message buffer interrupts
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: select the MB interrupt type
 * @param[in]  MbCbf: indicate callback function
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the input parameter is invalid
 *
 * @note       [CONSTRAINT]: The user must manually clear the MB interrupt flag in the callback
 *                           function, either by calling Can_GetMsgBuff(when reception is completed)
 *                           or Can_ClearMbIntStatus(when transmission is completed).
 *                           Otherwise, the MB interrupt will be repeatedly triggered.
 *
 */
Common_ResultStatusType Can_InstallMbCallBackFunc(const Can_IdType        Id,
                                                  const Can_MbIntType     MbIntType,
                                                  Can_MbCbFuncType *const MbCbf)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);

#if (CAN_INSTANCE_NUM > 2U)
    if (((uint32)Id >= (uint32)CAN_ID_2) && ((uint32)MbIntType > (uint32)CAN_MB_INT_48TO63))
    {
        RetVal = COMMON_ERR;
    }
    else
    {
#endif
        Can_IsrCbFunc[Id].MbCbf[MbIntType] = MbCbf;
#if (CAN_INSTANCE_NUM > 2U)
    }
#endif

    return RetVal;
}

/**
 * @brief      Interrupt mask/unmask
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: interrupt to be masked/unmasked
 * @param[in]  IntMask: COMMON_MASK/COMMON_UNMASK
 * @param[in]  Mb0t31: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB0-MB31) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB0, bit1 - MB1, ... ,bit31 - MB31). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb32t63: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB32-MB63) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB32, bit1 - MB33, ... ,bit31 - MB63). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb64t95: It is only valid for CAN0 and CAN1.
 *                      if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB64-MB95) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB64, bit1 - MB65, ... ,bit31 - MB95). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb96t127: It is only valid for CAN0 and CAN1.
 *                      if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB96-MB127) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB96, bit1 - MB97, ... ,bit31 - MB127). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 *
 * @note       For CAN2 - CAN7, only 64 MB is available. parameters Mb64t95 and
 *             Mb96t127 will be ignored.
 *             The following enhanced Rx FIFO interrupts are not available for CAN2 - CAN7 and
 *             will be ignored.
 *              CAN_INT_ERXFIFO_UNDERFLOW
 *              CAN_INT_ERXFIFO_OVERFLOW
 *              CAN_INT_ERXFIFO_WATERMARK
 *              CAN_INT_ERXFIFO_DATA_AVAILABLE
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetIntMask(const Can_IdType Id, const Can_IntType IntType,
                                       const Common_IntMaskType IntMask, const uint32 Mb0t31,
                                       const uint32 Mb32t63, const uint32 Mb64t95,
                                       const uint32 Mb96t127)
{
    const Reg_Can_BfType   *CanBfPtr;
    Reg_Can_WType          *CanWPtr;
    uint32                  Freeze;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Freeze = CanBfPtr->CAN_MCR.FRZACK;

    if (0U == Freeze)
    {
        RetVal = Can_EnterFreezeMode(Id);
    }
    else
    {
        /* Do nothing */
    }
    if (COMMON_SUCC == RetVal)
    {
        switch (IntType)
        {
            case CAN_INT_MB:
                if (COMMON_UNMASK == IntMask)
                {
                    CanWPtr->CAN_IMASK1 |= Mb0t31;
                    CanWPtr->CAN_IMASK2 |= Mb32t63;
                    if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
                    {
                        CanWPtr->CAN_IMASK3 |= Mb64t95;
                        CanWPtr->CAN_IMASK4 |= Mb96t127;
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }
                else
                {
                    CanWPtr->CAN_IMASK1 &= ~Mb0t31;
                    CanWPtr->CAN_IMASK2 &= ~Mb32t63;
                    if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
                    {
                        CanWPtr->CAN_IMASK3 &= ~Mb64t95;
                        CanWPtr->CAN_IMASK4 &= ~Mb96t127;
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }
                break;

            case CAN_INT_BUS_OFF:
            case CAN_INT_ERR:
            case CAN_INT_TXW:
            case CAN_INT_RXW:
            case CAN_INT_BUS_OFF_DONE:
            case CAN_INT_ERR_FAST:
            case CAN_INT_SELF_WAKEUP:
            case CAN_INT_RXFIFO_FRAME:
            case CAN_INT_RXFIFO_WARNING:
            case CAN_INT_RXFIFO_OVERFLOW:
            case CAN_INT_HOST_MEM_ERR:
            case CAN_INT_CAN_MEM_ERR:
            case CAN_INT_COR_MEM_ERR:
            case CAN_INT_PN_WAKEUP_MATCH:
            case CAN_INT_PN_WAKEUP_TIMEOUT:
            case CAN_INT_ERXFIFO_UNDERFLOW:
            case CAN_INT_ERXFIFO_OVERFLOW:
            case CAN_INT_ERXFIFO_WATERMARK:
            case CAN_INT_ERXFIFO_DATA_AVAILABLE:
                RetVal = Can_SetCommonIntMask(Id, IntType, IntMask);
                break;

            case CAN_INT_ALL:
                Can_SetAllIntMask(Id, IntMask);
                break;

            default:
                /* Do nothing */
                break;
        }

        if ((COMMON_SUCC == RetVal) && (0U == Freeze))
        {
            RetVal = Can_ExitFreezeMode(Id);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      MB Interrupt mask/unmask
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: the MB index
 * @param[in]  IntMask: COMMON_MASK/COMMON_UNMASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the input parameter is invalid
 *
 */
Common_ResultStatusType Can_SetMbIntMask(const Can_IdType Id, const uint32 MbIdx,
                                         const Common_IntMaskType IntMask)
{
    Reg_Can_WType          *CanWPtr;
    Common_ResultStatusType RetVal = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
#if (CAN_INSTANCE_NUM > 2U)
    COMMON_ASSERT((((uint32)Id < (uint32)CAN_ID_2) && (MbIdx < CAN01_MB_NUM)) ||
                  (((uint32)Id >= (uint32)CAN_ID_2) && (MbIdx < CAN27_MB_NUM)));
#else
    COMMON_ASSERT(MbIdx < CAN01_MB_NUM);
#endif
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    if (MbIdx < CAN_MB_SIZE_32)
    {
        if (COMMON_UNMASK == IntMask)
        {
            CanWPtr->CAN_IMASK1 |= (1UL << MbIdx);
        }
        else
        {
            CanWPtr->CAN_IMASK1 &= ~(1UL << MbIdx);
        }
    }
    else if (MbIdx < CAN_MB_SIZE_64)
    {
        if (COMMON_UNMASK == IntMask)
        {
            CanWPtr->CAN_IMASK2 |= (1UL << (MbIdx - CAN_MB_SIZE_32));
        }
        else
        {
            CanWPtr->CAN_IMASK2 &= ~(1UL << (MbIdx - CAN_MB_SIZE_32));
        }
    }
    else if (MbIdx < CAN_MB_SIZE_96)
    {
        if (COMMON_UNMASK == IntMask)
        {
            CanWPtr->CAN_IMASK3 |= (1UL << (MbIdx - CAN_MB_SIZE_64));
        }
        else
        {
            CanWPtr->CAN_IMASK3 &= ~(1UL << (MbIdx - CAN_MB_SIZE_64));
        }
    }
    else if (MbIdx < CAN_MB_SIZE_128)
    {
        if (COMMON_UNMASK == IntMask)
        {
            CanWPtr->CAN_IMASK4 |= (1UL << (MbIdx - CAN_MB_SIZE_96));
        }
        else
        {
            CanWPtr->CAN_IMASK4 &= ~(1UL << (MbIdx - CAN_MB_SIZE_96));
        }
    }
    else
    {
        RetVal = COMMON_ERR;
    }

    return RetVal;
}

/**
 * @brief      Configure all MB Interrupts masked/unmasked status
 *
 * @param[in]  Id: select the CAN ID.
 * @param[in]  Mb0t31: the configuration for MB0-31. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 * @param[in]  Mb32t63: the configuration for MB32-63. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 * @param[in]  Mb64t95: It is only valid for CAN0-1
 *                     the configuration for MB64-95. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 * @param[in]  Mb96t127: It is only valid for CAN0-1
 *                     the configuration for MB96-127. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 *
 * @note      Mb64t95 and Mb96t127 are only available for CAN0 and CAN1. For
 *            CAN2-7, their value will be ignored.
 *
 * @return     None
 *
 */
void Can_SetMbsIntMask(const Can_IdType Id, const uint32 Mb0t31, const uint32 Mb32t63,
                       const uint32 Mb64t95, const uint32 Mb96t127)
{
    Reg_Can_WType *CanWPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    CanWPtr->CAN_IMASK1 = Mb0t31;
    CanWPtr->CAN_IMASK2 = Mb32t63;

    if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
    {
        CanWPtr->CAN_IMASK3 = Mb64t95;
        CanWPtr->CAN_IMASK4 = Mb96t127;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Clear interrupt
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: select interrupt type
 * @param[in]  Mb0t31: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB0-MB31) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB0, bit1 - MB1, ... ,bit31 - MB31). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb32t63: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB32-MB63) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB32, bit1 - MB33, ... ,bit31 - MB63). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb64t95: It is only valid for CAN0 and CAN1.
 *                     if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB64-MB95) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB64, bit1 - MB65, ... ,bit31 - MB95). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb96t127: It is only valid for CAN0 and CAN1.
 *                      if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB96-MB127) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB96, bit1 - MB97, ... ,bit31 - MB127). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 *
 * @note      For CAN2 - CAN7, only 64 MB is available. parameters Mb64t95 and
 *            Mb96t127 will be ignored.
 *            The following enhanced Rx FIFO interrupts are invalid for CAN2 - CAN7.
 *              CAN_INT_ERXFIFO_UNDERFLOW
 *              CAN_INT_ERXFIFO_OVERFLOW
 *              CAN_INT_ERXFIFO_WATERMARK
 *              CAN_INT_ERXFIFO_DATA_AVAILABLE
 *
 * @return     None
 *
 */
void Can_ClearInt(const Can_IdType Id, const Can_IntType IntType, const uint32 Mb0t31,
                  const uint32 Mb32t63, const uint32 Mb64t95, const uint32 Mb96t127)
{
    Reg_Can_WType *CanWPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
#if (CAN_INSTANCE_NUM > 2U)
    COMMON_ASSERT(((uint32)Id < (uint32)CAN_ID_2) ||
                  (((uint32)IntType < (uint32)CAN_INT_ERXFIFO_UNDERFLOW) ||
                   ((uint32)IntType > (uint32)CAN_INT_ERXFIFO_DATA_AVAILABLE)));
#endif
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    switch (IntType)
    {
        case CAN_INT_MB:
            CanWPtr->CAN_IFLAG1 = Mb0t31;
            CanWPtr->CAN_IFLAG2 = Mb32t63;
            if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
            {
                CanWPtr->CAN_IFLAG3 = Mb64t95;
                CanWPtr->CAN_IFLAG4 = Mb96t127;
            }
            else
            {
                /* Do nothing */
            }
            break;

        case CAN_INT_BUS_OFF:
        case CAN_INT_ERR:
        case CAN_INT_TXW:
        case CAN_INT_RXW:
        case CAN_INT_BUS_OFF_DONE:
        case CAN_INT_ERR_FAST:
        case CAN_INT_SELF_WAKEUP:
            CanWPtr->CAN_ESR1 = Can_InterruptFlagMaskTable[IntType];
            break;

        case CAN_INT_RXFIFO_FRAME:
        case CAN_INT_RXFIFO_WARNING:
        case CAN_INT_RXFIFO_OVERFLOW:
            CanWPtr->CAN_IFLAG1 = Can_InterruptFlagMaskTable[IntType];
            break;

        case CAN_INT_ERXFIFO_UNDERFLOW:
        case CAN_INT_ERXFIFO_OVERFLOW:
        case CAN_INT_ERXFIFO_WATERMARK:
        case CAN_INT_ERXFIFO_DATA_AVAILABLE:
            CanWPtr->CAN_ERFSR = Can_InterruptFlagMaskTable[IntType];
            break;

        case CAN_INT_HOST_MEM_ERR:
        case CAN_INT_CAN_MEM_ERR:
        case CAN_INT_COR_MEM_ERR:
            CanWPtr->CAN_ERRSR = Can_InterruptFlagMaskTable[IntType];
            break;

        case CAN_INT_PN_WAKEUP_MATCH:
        case CAN_INT_PN_WAKEUP_TIMEOUT:
            CanWPtr->CAN_WU_MTC = Can_InterruptFlagMaskTable[IntType];
            break;

        case CAN_INT_ALL:
            CanWPtr->CAN_ESR1 = CAN_INT_MSK_FLAG_ALL_1;
            CanWPtr->CAN_ERRSR = CAN_INT_MSK_FLAG_ALL_ECC;
            CanWPtr->CAN_WU_MTC = CAN_INT_MSK_FLAG_ALL_PN;
            CanWPtr->CAN_IFLAG1 = CAN_32_BIT_MASK;
            CanWPtr->CAN_IFLAG2 = CAN_32_BIT_MASK;
            if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
            {
                CanWPtr->CAN_IFLAG3 = CAN_32_BIT_MASK;
                CanWPtr->CAN_IFLAG4 = CAN_32_BIT_MASK;
                CanWPtr->CAN_ERFSR = CAN_INT_MSK_FLAG_ALL_ERXFIFO;
            }
            else
            {
                /* Do nothing */
            }
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief      Clear MB interrupt status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index to be cleared. For CAN2-7, its range is 0-63;
 *                    For CAN0-1, its range is 0-127
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to clear MB interrupt status
 * @retval     COMMON_SUCC: successfully clear MB interrupt status
 *
 */
Common_ResultStatusType Can_ClearMbIntStatus(const Can_IdType Id, const uint32 MbIdx)
{
    Reg_Can_WType          *CanWPtr;
    const uint32            Flag = ((uint32)1U << (MbIdx % CAN_MB_SIZE_32));
    Common_ResultStatusType Ret = COMMON_SUCC;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
#if (CAN_INSTANCE_NUM > 2U)
    COMMON_ASSERT((((uint32)Id < (uint32)CAN_ID_2) && (MbIdx < CAN01_MB_NUM)) ||
                  (((uint32)Id >= (uint32)CAN_ID_2) && (MbIdx < CAN27_MB_NUM)));
#else
    COMMON_ASSERT(MbIdx < CAN01_MB_NUM);
#endif
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    /* Clear the corresponding message buffer interrupt flag*/
    if (MbIdx < CAN_MB_SIZE_32)
    {
        CanWPtr->CAN_IFLAG1 = Flag;
    }
    else if (MbIdx < CAN_MB_SIZE_64)
    {
        CanWPtr->CAN_IFLAG2 = Flag;
    }
    else if (MbIdx < CAN_MB_SIZE_96)
    {
        CanWPtr->CAN_IFLAG3 = Flag;
    }
    else if (MbIdx < CAN_MB_SIZE_128)
    {
        CanWPtr->CAN_IFLAG4 = Flag;
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

/**
 * @brief      Get interrupt status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: select interrupt type
 * @param[in]  MbId: if IntType is CAN_INT_MB, this parameter selects the MB
 *                   status to be get. For CAN 2-7, it selects from MB0-MB63;
 *                   For CAN0-1, it selects from MB0-MB127.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SET: interrupt status is set.
 * @retval     COMMON_RESET: interrupt status is reset.
 *
 * @note       The following enhanced Rx FIFO interrupts are invalid for CAN2 - CAN7.
 *              CAN_INT_ERXFIFO_UNDERFLOW
 *              CAN_INT_ERXFIFO_OVERFLOW
 *              CAN_INT_ERXFIFO_WATERMARK
 *              CAN_INT_ERXFIFO_DATA_AVAILABLE
 */
Common_IntStatusType Can_GetIntStatus(const Can_IdType Id, const Can_IntType IntType,
                                      const uint32 MbId)
{
    const Reg_Can_WType *CanWPtr;
    Common_IntStatusType Status;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
#if (CAN_INSTANCE_NUM > 2U)
    COMMON_ASSERT(((uint32)Id < (uint32)CAN_ID_2) ||
                  (((uint32)IntType < (uint32)CAN_INT_ERXFIFO_UNDERFLOW) ||
                   ((uint32)IntType > (uint32)CAN_INT_ERXFIFO_DATA_AVAILABLE)));
#endif
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);
    Status = COMMON_RESET;

    switch (IntType)
    {
        case CAN_INT_MB:
            Status = Can_GetMbIntStatus(Id, (uint8)MbId);
            break;

        case CAN_INT_BUS_OFF:
        case CAN_INT_ERR:
        case CAN_INT_TXW:
        case CAN_INT_RXW:
        case CAN_INT_BUS_OFF_DONE:
        case CAN_INT_ERR_FAST:
        case CAN_INT_SELF_WAKEUP:
            Status = ((CanWPtr->CAN_ESR1 & Can_InterruptFlagMaskTable[IntType]) != 0U)
                         ? COMMON_SET
                         : COMMON_RESET;
            break;

        case CAN_INT_RXFIFO_FRAME:
        case CAN_INT_RXFIFO_WARNING:
        case CAN_INT_RXFIFO_OVERFLOW:
            Status = ((CanWPtr->CAN_IFLAG1 & Can_InterruptFlagMaskTable[IntType]) != 0U)
                         ? COMMON_SET
                         : COMMON_RESET;
            break;

        case CAN_INT_ERXFIFO_UNDERFLOW:
        case CAN_INT_ERXFIFO_OVERFLOW:
        case CAN_INT_ERXFIFO_WATERMARK:
        case CAN_INT_ERXFIFO_DATA_AVAILABLE:
            Status = ((CanWPtr->CAN_ERFSR & Can_InterruptFlagMaskTable[IntType]) != 0U)
                         ? COMMON_SET
                         : COMMON_RESET;
            break;

        case CAN_INT_HOST_MEM_ERR:
        case CAN_INT_CAN_MEM_ERR:
        case CAN_INT_COR_MEM_ERR:
            Status = ((CanWPtr->CAN_ERRSR & Can_InterruptFlagMaskTable[IntType]) != 0U)
                         ? COMMON_SET
                         : COMMON_RESET;
            break;

        case CAN_INT_PN_WAKEUP_MATCH:
        case CAN_INT_PN_WAKEUP_TIMEOUT:
            Status = ((CanWPtr->CAN_WU_MTC & Can_InterruptFlagMaskTable[IntType]) != 0U)
                         ? COMMON_SET
                         : COMMON_RESET;
            break;

        case CAN_INT_ALL:
            if ((CAN_ID_0 == Id) || (CAN_ID_1 == Id))
            {
                Status = (((CanWPtr->CAN_ESR1 & CAN_INT_MSK_FLAG_ALL_1) != 0U) ||
                          ((CanWPtr->CAN_ERRSR & CAN_INT_MSK_FLAG_ALL_ECC) != 0U) ||
                          ((CanWPtr->CAN_IFLAG1) != 0U) || ((CanWPtr->CAN_IFLAG2) != 0U) ||
                          ((CanWPtr->CAN_WU_MTC & CAN_INT_MSK_FLAG_ALL_PN) != 0U) ||
                          ((CanWPtr->CAN_IFLAG3) != 0U) || ((CanWPtr->CAN_IFLAG4) != 0U) ||
                          ((CanWPtr->CAN_ERFSR & CAN_INT_MSK_FLAG_ALL_ERXFIFO) != 0U))
                             ? COMMON_SET
                             : COMMON_RESET;
            }
            else
            {
                Status = (((CanWPtr->CAN_ESR1 & CAN_INT_MSK_FLAG_ALL_1) != 0U) ||
                          ((CanWPtr->CAN_ERRSR & CAN_INT_MSK_FLAG_ALL_ECC) != 0U) ||
                          ((CanWPtr->CAN_IFLAG1) != 0U) || ((CanWPtr->CAN_IFLAG2) != 0U) ||
                          ((CanWPtr->CAN_WU_MTC & CAN_INT_MSK_FLAG_ALL_PN) != 0U))
                             ? COMMON_SET
                             : COMMON_RESET;
            }
            break;

        default:
            /* Do nothing */
            break;
    }
    return Status;
}

/**
 * @brief      Get CAN state
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Can_StateType: CAN state
 * @retval     CAN_STATE_NOT_SYNC: it is not synchronized to CAN bus
 * @retval     CAN_STATE_IDLE: CAN bus is in idle state
 * @retval     CAN_STATE_TX: CAN is transmitting
 * @retval     CAN_STATE_RX: CAN is receiving
 * @retval     CAN_STATE_INVALID: this is not a valid state
 *
 */
Can_StateType Can_GetState(const Can_IdType Id)
{
    Can_StateType         RetVal;
    const Reg_Can_BfType *CanBfPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);
    RetVal = CAN_STATE_INVALID;

    if (0U == (uint32)CanBfPtr->CAN_ESR1.SYNCH)
    {
        RetVal = CAN_STATE_NOT_SYNC;
    }
    else
    {
        if ((uint32)CanBfPtr->CAN_ESR1.IDLE != 0U)
        {
            RetVal = CAN_STATE_IDLE;
        }
        else
        {
            if ((uint32)CanBfPtr->CAN_ESR1.TX != 0U)
            {
                RetVal = CAN_STATE_TX;
            }
            else
            {
                /* Do nothing */
            }
            if ((uint32)CanBfPtr->CAN_ESR1.RX != 0U)
            {
                RetVal = CAN_STATE_RX;
            }
            else
            {
                /* Do nothing */
            }
        }
    }

    return RetVal;
}

/**
 * @brief      Get CAN status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Status: the status type to be get
 *             - CAN_STATUS_ALL: return COMMON_SET when any status is set
 *             - Other types: return COMMON_SET when specific status is set
 *
 * @return     Common_FlagStatusType: flag status
 * @retval     COMMON_SET: CAN status is set.
 * @retval     COMMON_RESET: CAN status is reset.
 *
 */
Common_FlagStatusType Can_GetStatus(const Can_IdType Id, const Can_StatusType Status)
{
    const Reg_Can_WType  *CanWPtr;
    Common_FlagStatusType Res;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    if (CAN_STATUS_ALL == Status)
    {
        Res = ((CanWPtr->CAN_ESR1 & CAN_STATUS_ALL_MASK) != 0U) ? COMMON_SET : COMMON_RESET;
    }
    else
    {
        Res = ((CanWPtr->CAN_ESR1 & ((uint32)1U << (uint32)Status)) != 0U) ? COMMON_SET
                                                                           : COMMON_RESET;
    }

    return Res;
}

/**
 * @brief      Clear CAN error overrun status
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
void Can_ClearErrOvrStatus(const Can_IdType Id)
{
    Reg_Can_WType *CanWPtr;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanWPtr = (Reg_Can_WType *)(Can_RegWPtr[Id]);

    CanWPtr->CAN_ESR1 = (uint32)1U << (uint32)CAN_STATUS_ERROVR;
}

/**
 * @brief      Get CAN Fault Confinement State
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Can_FaultConfStateType: CAN Fault Confinement State
 * @retval     CAN_FAULT_CONF_STATE_ERROR_ACTIVE: error active
 * @retval     CAN_FAULT_CONF_STATE_ERROR_PASSIVE: error passive
 * @retval     CAN_FAULT_CONF_STATE_BUS_OFF: bus off
 *
 */
Can_FaultConfStateType Can_GetFaultConfinementState(const Can_IdType Id)
{
    const Reg_Can_BfType  *CanBfPtr;
    Can_FaultConfStateType RetVal;

    COMMON_ASSERT((uint32)Id < CAN_INSTANCE_NUM);
    CanBfPtr = (Reg_Can_BfType *)(Can_RegBfPtr[Id]);

    if ((uint32)CAN_FAULT_CONF_STATE_ERROR_ACTIVE == (uint32)CanBfPtr->CAN_ESR1.FLTCONF)
    {
        RetVal = CAN_FAULT_CONF_STATE_ERROR_ACTIVE;
    }
    else if ((uint32)CAN_FAULT_CONF_STATE_ERROR_PASSIVE == (uint32)CanBfPtr->CAN_ESR1.FLTCONF)
    {
        RetVal = CAN_FAULT_CONF_STATE_ERROR_PASSIVE;
    }
    else
    {
        RetVal = CAN_FAULT_CONF_STATE_BUS_OFF;
    }
    return RetVal;
}

/** @} end of group Can_Public_FunctionDefinition */

/** @} end of group CAN */

/** @} end of group Z20K148MS_Peripheral_Driver */
