/**************************************************************************************************/
/**
 * @file      : Uart_Drv.c
 * @brief     : Uart module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Uart_Drv.h"
#include "Clk_Drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup UART
 *  @{
 */

/** @defgroup Uart_Private_MacroDefinition
 *  @{
 */
#define UART_LIN_SEND_BREAK_MIN (10U)

#define UART_CAN_SEND_BREAK_MAX (28U)

#define UART_LIN_ERR_SYNC_FIELD ((uint32)1U)
#define UART_LIN_ERR_PID        ((uint32)1U << 1U)
#define UART_LIN_ERR_CHECKSUM   ((uint32)1U << 2U)
#define UART_LIN_ERR_TO         ((uint32)1U << 3U)
#define UART_LIN_ERR_BIT        ((uint32)1U << 4U)
#define UART_LIN_ERR_WUP_TO     ((uint32)1U << 5U)

#define UART_CAN_ERR_CRC ((uint32)1U)
#define UART_CAN_ERR_TO  ((uint32)1U << 1U)
#define UART_CAN_ERR_BIT ((uint32)1U << 2U)

#define UART_LSI_OE        ((uint32)1U << 1U)
#define UART_LSI_PE        ((uint32)1U << 2U)
#define UART_LSI_FE        ((uint32)1U << 3U)
#define UART_LSI_BI        ((uint32)1U << 4U)
#define UART_LSI_RFE       ((uint32)1U << 7U)
#define UART_LSI_ADDR_RCVD ((uint32)1U << 8U)

#define UART_LIN_ERR_FLAG                                                                          \
    (UART_LIN_ERR_SYNC_FIELD | UART_LIN_ERR_PID | UART_LIN_ERR_CHECKSUM | UART_LIN_ERR_TO |        \
     UART_LIN_ERR_BIT | UART_LIN_ERR_WUP_TO)

#define UART_CAN_ERR_FLAG (UART_CAN_ERR_CRC | UART_CAN_ERR_TO | UART_CAN_ERR_BIT)

#define UART_LSI_INT_FLAG                                                                          \
    (UART_LSI_OE | UART_LSI_PE | UART_LSI_FE | UART_LSI_BI | UART_LSI_RFE | UART_LSI_ADDR_RCVD)

#define UART_INT_ASYNC_CLEAR ((uint32)1U << 9U)

#define UART_ENABLE_FIFO          ((uint32)1U)
#define UART_RX_FIFO_RESET        ((uint32)1U << 1U)
#define UART_TX_FIFO_RESET        ((uint32)1U << 2U)
#define UART_FIFO_ENABLE_STATUS   (3U)
#define UART_FIFO_LEVEL_SET_MASK  (0x1FU)
#define UART_TX_FIFO_RESET_OFFSET (2U)
#define UART_TX_FIFO_LEVEL_OFFSET (4U)
#define UART_RX_FIFO_LEVEL_OFFSET (9U)

#define UART_OVER_SAMPLE_RATE (16U)
#define UART_WIDTH_FD         (16U)

/* six bits id for frame header */
#define UART_LIN_ID_MASK (0x3FU)

/* LIN operation mode */
#define UART_LIN_OPERATION_HEADER   (0U)
#define UART_LIN_OPERATION_RESPONSE (1U)
#define UART_LIN_OPERATION_WAKEUP   (2U)

/* the direction of wakeup signal */
#define UART_LIN_DETECT_WAKEUP_SIGNAL       (0U)
#define UART_LIN_TRANSMITTING_WAKEUP_SIGNAL (1U)

#define UART_LIN_ERROR_ALL_MASK (0x3FU)
#define UART_CAN_ERROR_ALL_MASK (0xFU)

#define UART_CHECK_PTIME (0x82U)

#define UART_DLR_REGISTER_MASK (0xFFFFU)

#define UART_NUM_OF_IID_VALUE (16U)

#define UART_SEND_BREAK_MIN (0xAU)

#define UART_CAN_TIMEOUT_CNT_MASK (0x1FU)

#define UART_CAN_CRC_POLY_MASK (0xFFU)
#define UART_CAN_CRC_SEED_MASK (0xFFU)

/* UART_CALLBACK_FUN_ARRAY_SIZE has a value 1 than UART_INT_NUM
    for UART_INT_LIN_ALL is before than UART_CAN interrupt */
#define UART_CALLBACK_FUN_ARRAY_SIZE (UART_INT_NUM + 1U)
#define UART_INT_MASK_ARRAY_SIZE     (17U)
#define UART_LINE_STATUS_ARRAY_SIZE  (12U)

#define UART_LIN_ALL_INT_NUM (4U)
#define UART_CAN_ALL_INT_NUM (2U)

#define UART_CAN_DATA_LEN_MAX (31U)

#define UART_RBR_9TH_BIT_MASK   (0x100U)
#define UART_RBR_LOW_8_BIT_MASK (0xFFU)
#define UART_RBR_LOW_9_BIT_MASK (0x1FFU)

#define UART_ID_FILTER_REG_NUM          (4U)
#define UART_PID_NUM_IN_ONE_FILTER_REG  (4U)
#define UART_PID_OFFSET_TO_OTHER_PID    (8U)
#define UART_ID_BITS_MASK               (0x3FU)
#define UART_ID_FILTER_CONFIG_NUM       (16U)
#define UART_ID_FILTER_REG_0            (0U)
#define UART_ID_FILTER_REG_1            (1U)
#define UART_ID_FILTER_REG_2            (2U)
#define UART_ID_FILTER_REG_3            (3U)
#define UART_ID_FILTER_VAGUE_CTL_OFFSET (16U)

#define UART_LIN_DATA_LEN_MAX (8U)

#define UART_LIN_DIAG_FRAME_PID_0X3C       0x3CU
#define UART_LIN_DIAG_FRAME_PID_0X7D       0x7DU
#define UART_LIN_RESERVED_FRAME_PID_0xFE   0xFEU
#define UART_LIN_RESERVED_FRAME_PID_0xBF   0xBFU
#define UART_LIN_CHECKSUM_CALCULATION_0xFF 0xFFU

#define UART_CAN_CRC_SEED_OFFSET   (8U)
#define UART_CAN_CRC_REFIN_OFFSET  (16U)
#define UART_CAN_CRC_REFOUT_OFFSET (17U)
/** @} end of group Uart_Private_MacroDefinition */

/** @defgroup Uart_Private_TypeDefinition
 *  @{
 */

/** @} end of group Uart_Private_TypeDefinition */

/** @defgroup Uart_Global_VariableDefinition
 *  @{
 */

/** @} end of group Uart_Global_VariableDefinition */

/** @defgroup Uart_Private_VariableDefinition
 *  @{
 */
static const uint32 Uart_LinInterruptStatusTable[UART_LIN_ALL_INT_NUM] = {
    0x00000001U, /*!< UART_INT_LIN_ERR */
    0x00000002U, /*!< UART_INT_LIN_WUP_OP_SUCC */
    0x00000004U, /*!< UART_INT_LIN_HEADER_OP_SUCC */
    0x00000008U, /*!< UART_INT_LIN_RSP_OP_SUCC */
};

static const uint32 Uart_CanInterruptStatusTable[UART_CAN_ALL_INT_NUM] = {
    0x00000001U, /*!< UART_INT_CAN_OP_ERR */
    0x00000002U, /*!< UART_INT_LIN_OP_SUCC */
};

static const uint32 Uart_LineStatusTable[UART_LINE_STATUS_ARRAY_SIZE] = {
    0x00000001U, /*!< UART_LINESTA_DR */
    0x00000002U, /*!< UART_LINESTA_OE */
    0x00000004U, /*!< UART_LINESTA_PE */
    0x00000008U, /*!< UART_LINESTA_FE */
    0x00000010U, /*!< UART_LINESTA_BI */
    0x00000020U, /*!< UART_LINESTA_THRE */
    0x00000040U, /*!< UART_LINESTA_TEMT */
    0x00000080U, /*!< UART_LINESTA_RFE */
    0x0000009EU, /*!< UART_LINESTA_TRANS_ERR */
    0x00000100U, /*!< UART_LINESTA_ADDR_RCVD */
    0x00000200U, /*!< UART_LINESTA_ASYNC */
    0x0000039FU, /*!< All line status, excluding UART_LINESTA_THRE and UART_LINESTA_TEMT*/
};

/**
 *  @brief UART ISR callback function pointer array
 */
static Isr_CbFuncType *Uart_IsrCbFunc[UART_INSTANCE_NUM][UART_CALLBACK_FUN_ARRAY_SIZE] = {
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#if (6U == UART_INSTANCE_NUM)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#endif
};

/**
 *  @brief UART base address array
 */
static Reg_Uart_BfType *const Uart_RegBfPtr[UART_INSTANCE_NUM] = {
    (Reg_Uart_BfType *)UART0_BASE_ADDR, (Reg_Uart_BfType *)UART1_BASE_ADDR,
#if (6U == UART_INSTANCE_NUM)
    (Reg_Uart_BfType *)UART2_BASE_ADDR, (Reg_Uart_BfType *)UART3_BASE_ADDR,
    (Reg_Uart_BfType *)UART4_BASE_ADDR, (Reg_Uart_BfType *)UART5_BASE_ADDR,
#endif
};

static Reg_Uart_WType *const Uart_RegWPtr[UART_INSTANCE_NUM] = {
    (Reg_Uart_WType *)UART0_BASE_ADDR, (Reg_Uart_WType *)UART1_BASE_ADDR,
#if (6U == UART_INSTANCE_NUM)
    (Reg_Uart_WType *)UART2_BASE_ADDR, (Reg_Uart_WType *)UART3_BASE_ADDR,
    (Reg_Uart_WType *)UART4_BASE_ADDR, (Reg_Uart_WType *)UART5_BASE_ADDR,
#endif
};

/* UART serial frequency */
#if (6U == UART_INSTANCE_NUM)
static uint32 Uart_SerialFreq[UART_INSTANCE_NUM] = {0U, 0U, 0U, 0U, 0U, 0U};
#else
static uint32 Uart_SerialFreq[UART_INSTANCE_NUM] = {0U, 0U};
#endif
/** @} end of group Uart_Private_VariableDefinition */

/** @defgroup Uart_Private_FunctionDeclaration
 *  @{
 */
static void Uart_IntHandler(const Uart_IdType Uart_Id);
void        Uart0_DriverIrqHandler(void);
void        Uart1_DriverIrqHandler(void);
#if (6U == UART_INSTANCE_NUM)
void        Uart2_DriverIrqHandler(void);
void        Uart3_DriverIrqHandler(void);
void        Uart4_DriverIrqHandler(void);
void        Uart5_DriverIrqHandler(void);
#endif

static uint8 Uart_LinCalcPid(const uint8 Id);
static uint8 Uart_LinCalcChecksum(const Uart_LinResponseType *const Rsp, const uint8 Pid);
static Uart_LinSendRspResultType
Uart_LinReadbackCheck(const Uart_IdType Uart_Id, const uint8 SentByte, const uint32 TimeoutCnt);
static void Uart_ModemHandle(const Uart_IdType Uart_Id);
static void Uart_ThrEmptyHandle(const Uart_IdType Uart_Id);
static void Uart_RbfiHandle(const Uart_IdType Uart_Id);
static void Uart_LsiHandle(const Uart_IdType Uart_Id);
static void Uart_BydetHandle(const Uart_IdType Uart_Id);
static void Uart_LinHeaderDoneHandle(const Uart_IdType Uart_Id);
static void Uart_LinWakeUpDoneHandle(const Uart_IdType Uart_Id);
static void Uart_LinResponseDoneHandle(const Uart_IdType Uart_Id);
static void Uart_LinErrorHandle(const Uart_IdType Uart_Id);
static void Uart_RcvrtoHandle(const Uart_IdType Uart_Id);
static void Uart_AsyncHandle(const Uart_IdType Uart_Id);
static void Uart_CanOpSuccHandle(const Uart_IdType Uart_Id);
static void Uart_CanOpErrHandle(const Uart_IdType Uart_Id);
static void Uart_DefaultHandle(const Uart_IdType Uart_Id);
/** @} end of group Uart_Private_FunctionDeclaration */

/** @defgroup Uart_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      Using the ID to calculate the PID.
 *
 * @param[in]  Id: 6-bit ID of the frame header.
 * @return     uint8: The calculate 8-bit Pid
 *
 */
static uint8 Uart_LinCalcPid(const uint8 Id)
{
    /*  P0(bit6) = bit0 ^ bit1 ^ bit2 ^ 4
        P1(bit7) = ~(bit1 ^ bit3 ^ bit4 ^ bit5) */
    const uint32 PidBit6 = ((uint32)Id & 0x01U) ^ (((uint32)Id >> 1U) & 0x01U) ^
                           (((uint32)Id >> 2U) & 0x01U) ^ (((uint32)Id >> 4U) & 0x01U);

    const uint32 PidBit7 = ~((((uint32)Id >> 1U) & 0x01U) ^ (((uint32)Id >> 3U) & 0x01U) ^
                             (((uint32)Id >> 4U) & 0x01U) ^ (((uint32)Id >> 5U) & 0x01U));

    const uint8 TempPid = (uint8)((PidBit6 << 6U) | ((PidBit7 & 0x01U) << 7U) | (uint32)Id);

    return TempPid;
}

/**
 * @brief      Calculate checksum.
 *
 * @param[in]  Rsp:  Pointer to lin response structure.
 * @param[in]  Pid:  PID of the frame header.
 * @return     uint8: The calculate checksum
 *
 */
static uint8 Uart_LinCalcChecksum(const Uart_LinResponseType *const Rsp, const uint8 Pid)
{
    uint16 TempChecksum;
    uint8  Index, RetVal;
    /* For PID is 0x3C (ID 0x3C) or 0x7D (ID 0x3D) or 0xFE (ID 0x3E) or 0xBF (ID 0x3F)
       apply classic checksum and apply enhanced checksum for other PID */
    if ((UART_LIN_DIAG_FRAME_PID_0X3C == Pid) || (UART_LIN_DIAG_FRAME_PID_0X7D == Pid) ||
        (UART_LIN_RESERVED_FRAME_PID_0xFE == Pid) || (UART_LIN_RESERVED_FRAME_PID_0xBF == Pid) ||
        (UART_LIN_CHECKSUM_CLASSIC == Rsp->CheckType))
    {
        TempChecksum = 0U;
    }
    else
    {
        TempChecksum = Pid;
    }

    for (Index = 0U; Index < Rsp->Len; Index++)
    {
        TempChecksum += Rsp->Data[Index];
        if (TempChecksum > UART_LIN_CHECKSUM_CALCULATION_0xFF)
        {
            TempChecksum -= UART_LIN_CHECKSUM_CALCULATION_0xFF;
        }
        else
        {
            /* Do nothing */
        }
    }

    RetVal = (uint8)(~TempChecksum);

    return RetVal;
}

/**
 * @brief      Check the readback byte.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  SentByte:  The sent byte.
 * @param[in]  TimeoutCnt:  The timeout counter for read back.
 * @return     Uart_LinSendRspResultType
 *                   UART_LIN_SEND_RESPONSE_SUCC: Read back ok
 *                   UART_LIN_SEND_RESPONSE_TO: Read back timeout
 *                   UART_LIN_SEND_RESPONSE_BIT_ERR: Bit error occurs in readback byte
 *
 */
static Uart_LinSendRspResultType
Uart_LinReadbackCheck(const Uart_IdType Uart_Id, const uint8 SentByte, const uint32 TimeoutCnt)
{
    Uart_LinSendRspResultType    RetVal = UART_LIN_SEND_RESPONSE_SUCC;
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    volatile uint32              TempCnt = 0U;
    uint8                        FrameErrStatus, CurrentByte;

    while (TempCnt < TimeoutCnt)
    {
        if (1U == (uint32)UartRegBfPtr->UART_LSR.DR)
        {
            /* The read back byte contains frame error or is different from the send byte */
            FrameErrStatus = (uint8)(UartRegBfPtr->UART_LSR.FE);
            CurrentByte = (uint8)(UartRegBfPtr->UART_RBR.RBR_LSB);
            if ((1U == FrameErrStatus) || (SentByte != CurrentByte))
            {
                RetVal = UART_LIN_SEND_RESPONSE_BIT_ERR;
            }
            else
            {
                /* Read back ok*/
            }

            break;
        }
        else
        {
            TempCnt++;
        }
    }

    if (TimeoutCnt == TempCnt)
    {
        /* Read back timeout */
        RetVal = UART_LIN_SEND_RESPONSE_TO;
    }
    else
    {
        /* No timeout */
    }

    return RetVal;
}

/**
 * @brief      Handle modem status interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_ModemHandle(const Uart_IdType Uart_Id)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    /* Read UART_MSR to clear modem status interrupt */
    (void)UartRegWPtr->UART_MSR;
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_MODEM] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_MODEM]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle transmit holding register empty interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_ThrEmptyHandle(const Uart_IdType Uart_Id)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (UART_CHECK_PTIME == (UartRegWPtr->UART_IER & (uint32)UART_CHECK_PTIME))
    {
        if (Uart_IsrCbFunc[Uart_Id][UART_INT_PTIME] != NULL_PTR)
        {
            /* call the callback function */
            Uart_IsrCbFunc[Uart_Id][UART_INT_PTIME]();
        }
        else
        {
            /* Do nothing */
        }
    }
    /* TEBI interrupt is enable */
    else
    {
        if (Uart_IsrCbFunc[Uart_Id][UART_INT_TBEI] != NULL_PTR)
        {
            /* call the callback function */
            Uart_IsrCbFunc[Uart_Id][UART_INT_TBEI]();
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      Handle receive data available interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_RbfiHandle(const Uart_IdType Uart_Id)
{
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_RBFI] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_RBFI]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle line status interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_LsiHandle(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (Uart_IsrCbFunc[Uart_Id][UART_INT_LSI] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_LSI]();
    }
    else
    {
        /* Do nothing */
    }

    UartRegWPtr->UART_LSR = UART_LSI_INT_FLAG;
}

/**
 * @brief      Handle busy detect interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_BydetHandle(const Uart_IdType Uart_Id)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    /* Clear it by reading the UART status register */
    (void)UartRegWPtr->UART_USR;

    if (Uart_IsrCbFunc[Uart_Id][UART_INT_BYDET] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_BYDET]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle lin header done interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_LinHeaderDoneHandle(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LIN_LISR = Uart_LinInterruptStatusTable[UART_LIN_INTSTA_HEADER_OP_SUCC];
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_HEADER_OP_SUCC] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_HEADER_OP_SUCC]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle lin wakeup interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_LinWakeUpDoneHandle(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LIN_LISR = Uart_LinInterruptStatusTable[UART_LIN_INTSTA_WUP_OP_SUCC];
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_WUP_OP_SUCC] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_WUP_OP_SUCC]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle lin response done interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_LinResponseDoneHandle(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LIN_LISR = Uart_LinInterruptStatusTable[UART_LIN_INTSTA_RSP_OP_SUCC];
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_RSP_OP_SUCC] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_RSP_OP_SUCC]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle lin error interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 * @note       User need to clear error flag in callback function.
 */
static void Uart_LinErrorHandle(const Uart_IdType Uart_Id)
{
    /* User need to clear error flag in callback function, otherwise,
      operation start will not trigger */
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_ERR] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_LIN_ERR]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle character time out interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_RcvrtoHandle(const Uart_IdType Uart_Id)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (Uart_IsrCbFunc[Uart_Id][UART_INT_RCVRTO] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_RCVRTO]();
    }
    else
    {
        /* Do nothing */
    }
    /* Clear it by reading the UART receive register */
    (void)UartRegWPtr->UART_RBR;
}

/**
 * @brief      Handle async interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_AsyncHandle(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LSR = (uint32)UART_INT_ASYNC_CLEAR;
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_ASYNC] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_ASYNC]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle uart can operation success interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_CanOpSuccHandle(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_CAN_LISR = Uart_CanInterruptStatusTable[UART_CAN_INTSTA_OP_SUCC];
    if (Uart_IsrCbFunc[Uart_Id][UART_INT_CAN_OP_SUCC] != NULL_PTR)
    {
        /* call the callback function */
        Uart_IsrCbFunc[Uart_Id][UART_INT_CAN_OP_SUCC]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle uart can operation error interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 * @note       User need to clear error flag in callback function.
 *
 */
static void Uart_CanOpErrHandle(const Uart_IdType Uart_Id)
{
    /* User need to clear error flag in callback function */

    if (Uart_IsrCbFunc[Uart_Id][UART_INT_CAN_OP_ERR] != NULL_PTR)
    {
        /* call the callback function*/
        Uart_IsrCbFunc[Uart_Id][UART_INT_CAN_OP_ERR]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Handle interrupt id which is unused or has no callback function.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_DefaultHandle(const Uart_IdType Uart_Id)
{
    (void)Uart_Id;
    /* Nothing to do */
}

/**
 * @brief      Handle UART interrupt.
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
static void Uart_IntHandler(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    static HandlerFuncPtr *const Uart_HandlerFuncPtr[UART_NUM_OF_IID_VALUE] = {
        &Uart_ModemHandle,           /*!< Modem status */
        &Uart_DefaultHandle,         /*!< Default */
        &Uart_ThrEmptyHandle,        /*!< THR empty */
        &Uart_DefaultHandle,         /*!< Default */
        &Uart_RbfiHandle,            /*!< Received data available */
        &Uart_DefaultHandle,         /*!< Default */
        &Uart_LsiHandle,             /*!< Receiver line status */
        &Uart_BydetHandle,           /*!< Busy detect */
        &Uart_LinHeaderDoneHandle,   /*!< LIN:header operation success */
        &Uart_LinWakeUpDoneHandle,   /*!< LIN:wakeup operation success */
        &Uart_LinResponseDoneHandle, /*!< LIN:response operation success */
        &Uart_LinErrorHandle,        /*!< LIN:error */
        &Uart_RcvrtoHandle,          /*!< Character time out */
        &Uart_AsyncHandle,           /*!< Async interrupt */
        &Uart_CanOpSuccHandle,       /*!< CAN:operation success */
        &Uart_CanOpErrHandle,        /*!< CAN:operation error */
    };
    /* Get the IID */
    const uint32 IntId = UartRegBfPtr->UART_IIR.IID;

    Uart_HandlerFuncPtr[IntId](Uart_Id);
}
/** @} end of group Uart_Private_FunctionDefinition */

/** @defgroup Uart_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      install call back function
 *
 * @param[in]  Uart_Id: Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  IntType: select the interrupt
 * @param[in]  CbFun: pointer to callback function
 *
 * @return     none
 *
 * @note       UART_INT_ALL, UART_INT_LIN_ALL and UART_INT_CAN_ALL shall not
 *             be selected.
 *
 */
void Uart_InstallCallBackFunc(const Uart_IdType Uart_Id, const Uart_IntType IntType,
                              Isr_CbFuncType *const CbFun)
{
    /* Parameter check */
    COMMON_ASSERT((IntType < UART_INT_CAN_ALL) && (IntType != UART_INT_LIN_ALL));
    COMMON_ASSERT(CbFun != NULL_PTR);

    if (((uint32)IntType >= (uint32)UART_INT_CAN_ALL) ||
        (((uint32)IntType) == (uint32)UART_INT_LIN_ALL))
    {
        /* Do nothing */
    }
    else
    {
        Uart_IsrCbFunc[Uart_Id][IntType] = CbFun;
    }
}

/**
 * @brief      Initializes the UART
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Config:  Pointer to a UART configuration structure
 *
 * @return     none
 *
 *
 */
void Uart_Init(const Uart_IdType Uart_Id, const Uart_ConfigType *const Config)
{
    uint32 IntegerDiv, FractionalDiv, OverSmpRate, ClkFreq;
#if (6U == UART_INSTANCE_NUM)
    const Clk_ModuleType Clk[UART_INSTANCE_NUM] = {CLK_UART0, CLK_UART1, CLK_UART2,
                                                   CLK_UART3, CLK_UART4, CLK_UART5};
#else
    const Clk_ModuleType Clk[UART_INSTANCE_NUM] = {CLK_UART0, CLK_UART1};
#endif
    const Clk_ModuleType UartClkId = Clk[Uart_Id];

    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    /* Parameter check */
    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT(0U != Config->BaudRate);

    ClkFreq = Clk_GetClkFreq(UartClkId, Config->OscFreq);

    /* get over sample rate */
    OverSmpRate = UartRegBfPtr->UART_SMP_CR.NUM_SMP;

    /************Configure the Baud Rate*********************************/

    /* Enable DLAB to set baud rate */
    UartRegBfPtr->UART_LCR.DLAB = 0x01U;

    /* get integer baudrate divisor*/
    IntegerDiv = ClkFreq / (OverSmpRate * Config->BaudRate);

    /* Config the DLR registers */
    UartRegBfPtr->UART_DLR.DLR = IntegerDiv & UART_DLR_REGISTER_MASK;

    /* calculate fractional divisor
       divisor = ClkFreq/(OverSmpRate*baudrate) = BRDI +BRDF
       FD = 16 * BRDF
       BRDF = ClkFreq%(OverSmpRate*baudrate)/(OverSmpRate*baudrate).
       FD = 16*(ClkFreq%(OverSmpRate*baudrate))/(OverSmpRate*baudrate).*/
    FractionalDiv = UART_WIDTH_FD * (ClkFreq % (OverSmpRate * Config->BaudRate));
    FractionalDiv /= OverSmpRate * Config->BaudRate;
    UartRegBfPtr->UART_FD.FD = FractionalDiv;

    /* Disable DLAB */
    UartRegBfPtr->UART_LCR.DLAB = 0x0U;

    if (Config->Parity == UART_PARITY_NONE)
    {
        UartRegBfPtr->UART_LCR.PEN = 0x0U;
    }
    else if (Config->Parity == UART_PARITY_ODD)
    {
        UartRegBfPtr->UART_LCR.PEN = 0x1U;
        UartRegBfPtr->UART_LCR.EPS = 0U;
    }
    else if (Config->Parity == UART_PARITY_EVEN)
    {
        UartRegBfPtr->UART_LCR.PEN = 1U;
        UartRegBfPtr->UART_LCR.EPS = 1U;
    }
    else if (Config->Parity == UART_PARITY_STP_0)
    {
        UartRegBfPtr->UART_LCR.PEN = 1U;
        UartRegBfPtr->UART_LCR.EPS = 1U;
        UartRegBfPtr->UART_LCR.STP = 1U;
    }
    else
    {
        /* Parity type: UART_PARITY_STP_1 */
        UartRegBfPtr->UART_LCR.PEN = 1U;
        UartRegBfPtr->UART_LCR.EPS = 0U;
        UartRegBfPtr->UART_LCR.STP = 1U;
    }

    /* Set UART Data Length and stop bit */
    if (Config->DataBits == UART_DATABITS_9)
    {
        UartRegBfPtr->UART_LCR_EXT.DLS_E = 0x1U;
    }
    else
    {
        UartRegBfPtr->UART_LCR.DLS = (uint32)Config->DataBits;
    }
    /* Set UART stop bit */
    UartRegBfPtr->UART_LCR.STOP = (uint32)Config->StopBits;
    /***********Configure auto flow  *******************/
    UartRegBfPtr->UART_AFCR.AFCE = (uint32)Config->AutoFlowControl;

    if (Config->AutoFlowControl == COMMON_ENABLE)
    {
        UartRegBfPtr->UART_AFCR.RTS = 1U;
    }
    else
    {
        UartRegBfPtr->UART_AFCR.RTS = 0U;
    }

    /* Close bit error detect */
    UartRegBfPtr->UART_LIN_CTL.BIT_ERR_DET_EN = 0U;
}

/**
 * @brief      Get over sample rate function
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[out] OverSmpRate: The over sample rate.
 * @return     Uart_OverSmpRateType:
 *                    COMMON_SUCC: over sample rate is valid.
 *                    COMMON_ERR: over sample rate is invalid.
 */
Common_ResultStatusType Uart_GetOverSmpRate(const Uart_IdType           Uart_Id,
                                            Uart_OverSmpRateType *const OverSmpRate)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    Common_ResultStatusType RetVal = COMMON_SUCC;
    const uint8             Temp = (uint8)UartRegBfPtr->UART_SMP_CR.NUM_SMP;

    COMMON_ASSERT(OverSmpRate != NULL_PTR);

    switch (Temp)
    {
        case (uint8)UART_OVER_SAMPLE_RATE_4:
            *OverSmpRate = (Uart_OverSmpRateType)UART_OVER_SAMPLE_RATE_4;
            break;
        case (uint8)UART_OVER_SAMPLE_RATE_8:
            *OverSmpRate = (Uart_OverSmpRateType)UART_OVER_SAMPLE_RATE_8;
            break;
        case (uint8)UART_OVER_SAMPLE_RATE_16:
            *OverSmpRate = (Uart_OverSmpRateType)UART_OVER_SAMPLE_RATE_16;
            break;
        default:
            RetVal = COMMON_ERR;
            break;
    }

    return RetVal;
}

/**
 * @brief      UART/UART_LIN/UART_CAN enable/disable function
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cmd: Enable/Disable UART/UART_LIN/UART_CAN function.
 * @return none
 *
 */
void Uart_Enable(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LCR.UART_LIN_EN = (uint32)Cmd;
}

/**
 * @brief     Wait for UART busy bit clear
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cycle: wait time need user calculation
 *
 * @return Common_ResultStatusType
 *                       - COMMON_SUCC: busy bit is cleared
 *                       - COMMON_ERR: UART is still busy
 *
 */
Common_ResultStatusType Uart_WaitBusyClear(const Uart_IdType Uart_Id, const uint32 Cycle)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    Common_ResultStatusType Ret = COMMON_ERR;
    volatile uint32         LocalCnt = 0;

    while (LocalCnt < Cycle)
    {
        if ((uint32)COMMON_RESET == (uint32)UartRegBfPtr->UART_USR.BUSY)
        {
            Ret = COMMON_SUCC;
            break;
        }
        else
        {
            /* Do nothing */
        }

        LocalCnt++;
    }

    return Ret;
}

/**
 * @brief      Set UART rts enable
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  newState: Enable/Disable function state
 *
 * @return     none
 *
 */
void Uart_EnableRts(const Uart_IdType Uart_Id, const Common_ControlStateType NewState)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_AFCR.RTS = (uint32)NewState;
}

/**
 * @brief      Enable UART loopback mode
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  newState: Enable/Disable function state
 *
 * @return     none
 *
 */
void Uart_EnableLoopBackMode(const Uart_IdType Uart_Id, const Common_ControlStateType NewState)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_AFCR.LB = (uint32)NewState;
}

/**
 * @brief      Send break function, user can choose the length of break
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:     the length of break
 *
 * @return
 *             - COMMON_SUCC : break is sent
 *             - COMMON_ERR : break length is invalid
 *
 */
Common_ResultStatusType Uart_SendBreak(const Uart_IdType Uart_Id, const uint8 Len)
{
    Reg_Uart_BfType *const  UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Common_ResultStatusType Ret = COMMON_ERR;

    if (Len < UART_SEND_BREAK_MIN)
    {
        /*NOTHING*/
    }
    else
    {
        UartRegBfPtr->UART_LIN_HEADER_CFG.LBKM = (uint32)Len;
        UartRegBfPtr->UART_LCR.LBKEN = 0x1U;
        /* send break characters */
        UartRegBfPtr->UART_LCR.BC = 0x1U;
        Ret = COMMON_SUCC;
    }

    return Ret;
}

/**
 * @brief      Send break function. When this function called, UART will send break continuously
 *             until Uart_StopSendBreak called.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     None
 *
 */
void Uart_SendBreakWithoutLen(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    /* send break characters */
    UartRegBfPtr->UART_LCR.BC = 0x1U;
}

/**
 * @brief      Get the status of CTS(clear to send).
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     Common_FlagStatusType:
 *             -COMMON_SET: CTS is set.
 *             -COMMON_RESET: CTS is reset.
 *
 */
Common_FlagStatusType Uart_GetCtsStatus(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    return ((1U == (uint32)UartRegBfPtr->UART_MSR.CTS) ? COMMON_SET : COMMON_RESET);
}

/**
 * @brief      Stop send break. This function shall be called after Uart_SendBreakWithoutLen to stop
 *             send break.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     None
 *
 */
void Uart_StopSendBreak(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    /* stop send break characters */
    UartRegBfPtr->UART_LCR.BC = 0x0U;
}

/**
 * @brief      Get the detected break length.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The detected break length.
 *
 */
uint8 Uart_GetDetBreakLength(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    return (uint8)(UartRegBfPtr->UART_USR.BREAK_LENGTH);
}

/**
 * @brief      Receive one byte data from the UART RX FIFO
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The received data
 *
 */
uint8 Uart_ReceiveByte(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    /* Receive data */
    return (uint8)(UartRegBfPtr->UART_RBR.RBR_LSB);
}

/**
 * @brief      Read received bytes from the RX FIFO
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  length:  the number of bytes to be read. When call this function,
 *                      the user needs to make sure that the "length" is not
 *                      greater than the number of bytes that is available in
 *                      RX FIFO
 * @param[out]  data:  points to the memory where the data to be stored.
 *
 * @return     none
 *
 * @note      Users need to guarantee that all data is valid(UART_LSR.DR is SET) when read
 *            from RX FIFO.
 *
 */
void Uart_ReceiveBytes(const Uart_IdType Uart_Id, const uint32 Length, uint8 Data[])
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    uint32                       Cnt;

    /* Parameter check */
    COMMON_ASSERT(Data != NULL_PTR);

    for (Cnt = 0U; Cnt < Length; Cnt++)
    {
        Data[Cnt] = (uint8)UartRegBfPtr->UART_RBR.RBR_LSB;
    }
}

/**
 * @brief      Set DMA transfer enable/disable when character timeout in fifo
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Cmd: ENABLE/DISABLE
 *
 * @return     none
 */
void Uart_EnableDmaTrigger(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LCR.IDLE_DMA_EN = (uint32)Cmd;
}

/**
 * @brief      Empty the RX FIFO. This function reads received data until RX
 *             FIFO is empty
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     None
 *
 * @note       Users need to ensure that only a limited amount of data enter into RX FIFO when this
 *             function is called, otherwise the function will run out of time
 */
void Uart_EmptyRxFifo(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    volatile uint8 DummyData;

    while ((uint32)UartRegBfPtr->UART_LSR.DR != 0U)
    {
        DummyData = (uint8)UartRegBfPtr->UART_RBR.RBR_LSB;
    }
    (void)DummyData;
}

/**
 * @brief      Set receive 9 bits data mode 0
 *
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
void Uart_9BitsM0Rx(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    if ((uint32)COMMON_SET == (uint32)UartRegBfPtr->UART_LCR_EXT.DLS_E)
    { /* Receive mode 0 */
        UartRegBfPtr->UART_LCR_EXT.ADDR_MATCH = 0x0U;
    }
    else
    {
        /* none */
    }
}

/**
 * @brief      Program the address of  receive 9 bits data, mode 1
 *
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Addr: Set address
 *
 * @return     none
 *
 */
void Uart_9BitsM1SetAddr(const Uart_IdType Uart_Id, const uint8 Addr)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    /* set address in rar */
    UartRegBfPtr->UART_RAR.RAR = Addr;
}

/**
 * @brief      Select 9 bits hardware receive mode 1
 *
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
void Uart_9BitsHWRecvEnable(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LCR_EXT.ADDR_MATCH = 0x1U;
}

/**
 * @brief      Receive address from the UART peripheral.
 *
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     the received address
 *
 * @note       It is necessary to set the expected address data in UART_RAR[RAR].
 *             When UART_LCR_EXT[ADDR_MATCH] is 1, The hardware layer will automatically recognize
 *             the address, after receiving the matched address which is same with RAR, the matched
 *             address data character and following data character will be pushed to UART_RBR.
 */
uint16 Uart_9BitsM1RxAddr(const Uart_IdType Uart_Id)
{
    uint16 Ret;

    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    const Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const uint32 RcvData = (uint32)UartRegWPtr->UART_RBR;
    const uint8  RxAddr = (uint8)UartRegBfPtr->UART_RAR.RAR;

    if (UART_RBR_9TH_BIT_MASK == (RcvData & UART_RBR_9TH_BIT_MASK))
    {
        if (RxAddr == (RcvData & UART_RBR_LOW_8_BIT_MASK))
        {
            Ret = (uint16)RcvData;
        }
        else
        {
            Ret = (uint16)COMMON_ERR;
        }
    }
    else
    {
        Ret = (uint16)COMMON_ERR;
    }

    return Ret;
}

/**
 * @brief      Receive one byte data from the UART peripheral, mode 1
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The received data
 *
 */
uint16 Uart_9BitsM1RxData(const Uart_IdType Uart_Id)
{
    uint16 Ret;

    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);
    const uint32                RegData = UartRegWPtr->UART_RBR;

    if (0U == (RegData & UART_RBR_9TH_BIT_MASK))
    {
        Ret = (uint16)(RegData & UART_RBR_LOW_8_BIT_MASK);
    }
    else
    {
        Ret = UART_RBR_LOW_9_BIT_MASK;
    }

    return Ret;
}

/**
 * @brief      Send one byte data to the UART peripheral
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Data:  The data to be sent
 *
 * @return     none
 *
 */
void Uart_SendByte(const Uart_IdType Uart_Id, const uint8 Data)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);
    /* Send data */
    UartRegWPtr->UART_THR = (uint32)Data;
}

/**
 * @brief      Program the transmit target address, 9bits, mode 0
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Addr:  program the address
 *
 * @return     none
 *
 */
void Uart_9BitsM0SetAddr(const Uart_IdType Uart_Id, const uint8 Addr)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    /* transmit mode 0 */
    if (0x1U == (uint32)UartRegBfPtr->UART_LCR_EXT.DLS_E)
    {
        UartRegBfPtr->UART_LCR_EXT.TRANSMIT_MODE = 0x0U;
        UartRegBfPtr->UART_TAR.TAR = (uint32)Addr;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Set send address bit, mode 0
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
void Uart_9BitsM0SendAddr(const Uart_IdType Uart_Id)
{
    /* transmit mode 0 */
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LCR_EXT.SEND_ADDR = 0x1U;
}

/**
 * @brief      Send 9 bits data to the UART peripheral, mode 1
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  data:  The data to be send
 *
 * @return     none
 *
 */
void Uart_9BitsM1TxData(const Uart_IdType Uart_Id, const uint16 Data)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);
    /* transmit mode 1 */
    if ((uint32)COMMON_SET == (uint32)UartRegBfPtr->UART_LCR_EXT.DLS_E)
    {
        UartRegBfPtr->UART_LCR_EXT.TRANSMIT_MODE = 0x1U;
        /* Send data */
        UartRegWPtr->UART_THR = ((uint32)Data) & UART_RBR_LOW_9_BIT_MASK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Config UART FIFO function
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  FifoConfig:  Pointer to a Uart_FIFOConfigType Structure
 *
 * @return     Common_ResultStatusType
 *             -COMMON_SUCC: Config FIFO successfully.
 *             -COMMON_ERR: Parameter is invalid.
 *
 */
Common_ResultStatusType Uart_ConfigFifo(const Uart_IdType                Uart_Id,
                                        const Uart_FifoConfigType *const FifoConfig)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  RegValue;
    Reg_Uart_WType *const   UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    COMMON_ASSERT(FifoConfig != NULL_PTR);

    if (FifoConfig->FifoRt < ((uint8)1))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        RegValue = (((((uint32)FifoConfig->FifoRt - 1U) & UART_FIFO_LEVEL_SET_MASK)
                     << UART_RX_FIFO_LEVEL_OFFSET) |
                    (((uint32)(FifoConfig->FifoTet) & UART_FIFO_LEVEL_SET_MASK)
                     << UART_TX_FIFO_LEVEL_OFFSET) |
                    (((uint32)(FifoConfig->TxFifoReset) & 0x01U) << UART_TX_FIFO_RESET_OFFSET) |
                    (((uint32)(FifoConfig->RxFifoReset) & 0x01U) << 1U) |
                    ((uint32)(FifoConfig->FifoEnable) & 0x01U));
        UartRegWPtr->UART_FCR = RegValue;
    }

    return Ret;
}

/**
 * @brief      Get UART FIFO status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     status:COMMON_DISABLE/COMMON_ENABLE
 *
 */
Common_ControlStateType Uart_GetFifoStatus(const Uart_IdType Uart_Id)
{
    Common_ControlStateType Ret;

    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    if (UART_FIFO_ENABLE_STATUS == (uint32)UartRegBfPtr->UART_IIR.FIFOSE)
    {
        Ret = COMMON_ENABLE;
    }
    else
    {
        Ret = COMMON_DISABLE;
    }

    return Ret;
}

/**
 * @brief      Reset uart receive fifo
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
void Uart_ResetRxFifo(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_FCR.RFIFOR = 1U;
}

/**
 * @brief      Reset uart transmit fifo
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 *
 */
void Uart_ResetTxFifo(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_FCR.XFIFOR = 1U;
}

/**
 * @brief      Get transmit FIFO level
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The number of valid data entries in the transmit FIFO memory.
 *
 */
uint8 Uart_GetTxFifoLevel(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    return (uint8)(UartRegBfPtr->UART_TFL.TFL);
}

/**
 * @brief      Get receive FIFO level
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The number of valid data entries in the receive FIFO memory.
 *
 */
uint8 Uart_GetRxFifoLevel(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    return (uint8)(UartRegBfPtr->UART_RFL.RFL);
}

/**
 * @brief      Config idle detect
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Config: Config idle detect
 *
 * @return     none
 *
 */
void Uart_ConfigIdleDetect(const Uart_IdType Uart_Id, const Uart_IdleDetectConfigType *const Config)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    COMMON_ASSERT(Config != NULL_PTR);

    UartRegBfPtr->UART_LCR.IDLE_DET_LENGTH = (uint32)Config->Len;
    UartRegBfPtr->UART_LCR.IDLE_DMA_EN = (uint32)Config->TriggerDmaEn;
    UartRegBfPtr->UART_LCR.IDLE_DET_EN = (uint32)Config->Cmd;
}

/**
 * @brief      Config UART sample point, default is 8
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  DelVal: Config UART sample point
 *
 * @note       Default sample ratio is 16, sample delay set to 8 means sample
 *             at the center of data. No special requirements. You are advised to
 *             Retain the default value
 *
 * @return     none
 *
 */
void Uart_SetSampleDelay(const Uart_IdType Uart_Id, const uint8 DelVal)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LCR.RX_SMP_DLY = DelVal;
}

/**
 * @brief      Config Lin readback sample point, default is 8
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  DelVal: Config Lin sample point
 *
 * @note       Default sample ratio is 16, sample delay set to 8 means sample
 *             at the center of data. No special requirements. You are advised to
 *             Retain the default value
 *
 * @return     none
 *
 */
void Uart_LinSetSampleDelay(const Uart_IdType Uart_Id, const uint8 DelVal)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LIN_CTL.COL_SMP_DLY = DelVal;
}

/**
 * @brief      Config UART in LIN mode
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Config:  points to the configuration of LIN mode
 * @return     none
 *
 */
void Uart_LinConfig(const Uart_IdType Uart_Id, const Uart_LinConfigType *const Config)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    uint32 IntegerDiv, FractionalDiv, ClkFreq;
#if (6U == UART_INSTANCE_NUM)
    const Clk_ModuleType Clk[UART_INSTANCE_NUM] = {CLK_UART0, CLK_UART1, CLK_UART2,
                                                   CLK_UART3, CLK_UART4, CLK_UART5};
#else
    const Clk_ModuleType Clk[UART_INSTANCE_NUM] = {CLK_UART0, CLK_UART1};
#endif
    const Clk_ModuleType UartClkId = Clk[Uart_Id];

    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT(Config->BaudRate != 0U);

    ClkFreq = Clk_GetClkFreq(UartClkId, Config->OscFreq);

    /* serial frequency */
    Uart_SerialFreq[Uart_Id] = ClkFreq;

    /* Enable DLAB to set baud rate */
    UartRegBfPtr->UART_LCR.DLAB = 0x01U;

    /* get baudrate divisor*/
    IntegerDiv = ClkFreq / (UART_OVER_SAMPLE_RATE * Config->BaudRate);

    /* Config the DLL and DLH registers */
    UartRegBfPtr->UART_DLR.DLR = IntegerDiv & UART_DLR_REGISTER_MASK;

    /* calculate fractional divisor
       divisor = ClkFreq/(16*baudrate) = BRDI +BRDF
       FD = 16 * BRDF
       BRDF = ClkFreq%(16*baudrate)/(16*baudrate).
       FD = ClkFreq%(16*baudrate)*16/(16*baudrate)
          = ClkFreq%(16*baudrate)/baudrate  */
    FractionalDiv = ClkFreq % (UART_OVER_SAMPLE_RATE * Config->BaudRate);
    FractionalDiv /= Config->BaudRate;
    UartRegBfPtr->UART_FD.FD = FractionalDiv;

    /* Disable DLAB */
    UartRegBfPtr->UART_LCR.DLAB = 0x0U;
    /* no Parity */
    UartRegBfPtr->UART_LCR.PEN = 0x0U;

    /* 8 bits */
    UartRegBfPtr->UART_LCR.DLS = (uint32)UART_DATABITS_8;

    /* 1 stop bit */
    UartRegBfPtr->UART_LCR.STOP = 0U;

    UartRegBfPtr->UART_AFCR.RTS = 0U;

    /* LIN mode */
    UartRegBfPtr->UART_LIN_CTL.LIN_MODE = (uint32)UART_MODE_LIN;

    if (UART_LIN_SLAVE == Config->Mode)
    {
        UartRegBfPtr->UART_LIN_CTL.MASTER_MODE = 0U;
        if (COMMON_ENABLE == Config->AutoSyncEn)
        {
            /* auto sync enable */
            UartRegBfPtr->UART_LIN_CTL.AUTO_SYNC_EN = 1U;

            if (COMMON_ENABLE == Config->AutoSyncChkEn)
            {
                /* Calculate the low limit of baudrate integer and fraction divisors from
                HighLimitBaudRate  */
                IntegerDiv = ClkFreq / (UART_OVER_SAMPLE_RATE * Config->HighLimitBaudRate);

                FractionalDiv = ClkFreq % (UART_OVER_SAMPLE_RATE * Config->HighLimitBaudRate);
                FractionalDiv /= Config->HighLimitBaudRate;

                UartRegBfPtr->UART_DLR_LMT_L.DLR_LMT_L = IntegerDiv;
                UartRegBfPtr->UART_DLR_LMT_L.FD_LMT_L = FractionalDiv;

                /* Calculate the high limit of baudrate integer and fraction divisors from
                LowLimitBaudRate */
                IntegerDiv = ClkFreq / (UART_OVER_SAMPLE_RATE * Config->LowLimitBaudRate);

                FractionalDiv = ClkFreq % (UART_OVER_SAMPLE_RATE * Config->LowLimitBaudRate);
                FractionalDiv /= Config->LowLimitBaudRate;

                UartRegBfPtr->UART_DLR_LMT_H.DLR_LMT_H = IntegerDiv;
                UartRegBfPtr->UART_DLR_LMT_H.FD_LMT_H = FractionalDiv;

                /* Enable baudrate autosync check */
                UartRegBfPtr->UART_LIN_CTL.AUTO_SYNC_CHK_EN = 1U;
            }
            else
            {
                UartRegBfPtr->UART_LIN_CTL.AUTO_SYNC_CHK_EN = 0U;
            }
        }
        else
        {
            /* auto sync disable */
            UartRegBfPtr->UART_LIN_CTL.AUTO_SYNC_EN = 0U;
        }
    }
    else
    {
        UartRegBfPtr->UART_LIN_CTL.MASTER_MODE = 1U;
    }

    /* bit error */
    UartRegBfPtr->UART_LIN_CTL.BIT_ERR_DET_EN = (uint32)Config->BitErrorEn;

    /* ID filter enable */
    UartRegBfPtr->UART_LIN_PID_FILTER_CTRL.LIN_FILTER_EN = (uint32)Config->IdFilterEn;

    /* enable and clear FIFO in LIN mode */
    UartRegWPtr->UART_FCR |=
        ((uint32)UART_ENABLE_FIFO | (uint32)UART_RX_FIFO_RESET | (uint32)UART_TX_FIFO_RESET);
}

/**
 * @brief      Set header timeout length.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:      header timeout length
 *
 * @return     none
 *
 * @note       if the baudrate deviation between master and slave is 14%, the HeaderTimeoutCfg is
 *             (47.6-10.5 -10)*1.14+20.5=51.28, where 47.6 is T(header_Nominal), 10.5 is the break
 *             detect T(Bits) and 10 is the PID T(Bits). So the HeaderTimeoutCfg shall be 52.
 */
void Uart_LinSetHeaderTimeoutLen(const Uart_IdType Uart_Id, const uint8 Len)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    /* header timeout length */
    UartRegBfPtr->UART_LIN_CTL.HD_TO_CFG = (uint32)Len;
}

/**
 * @brief      Set UART over sample rate.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:      Uart_OverSmpRateType: UART_OVER_SAMPLE_RATE_4
 *                                             UART_OVER_SAMPLE_RATE_8
 *                                             UART_OVER_SAMPLE_RATE_16
 *
 * @return     none
 *
 * @note       1. The UART baud rate calculate is changed from func_clk/(16*divisor) to
 *             func_clk/(NUM_SMP * divisor). UART_LCR[RX_SMP_DLY]should also be changed with the
 *             NUM_SMP, the recommended value shall be (NUM_SMP / 2).
 *             2. The over sample rate can only be changed in UART mode, and it must remain at 16 in
 *                LIN and UART_CAN mode.
 *
 */
void Uart_SetOverSampleRate(const Uart_IdType Uart_Id, const Uart_OverSmpRateType OverSmpRate)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    /* Config over sample rate */
    UartRegBfPtr->UART_SMP_CR.NUM_SMP = (uint32)OverSmpRate;
}

/**
 * @brief      Set break detect length.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:     Break detect length
 *                      -UART_LIN_DETECT_BREAK_DATA_LEN_PLUS_1P5
 *                      -UART_LIN_DETECT_BREAK_10P5
 *
 * @return     none
 *
 */
void Uart_SetBreakDetectLength(const Uart_IdType Uart_Id, const Uart_LinBreakDetLenType Len)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LCR.LBK_SW = (uint32)Len;
}

/**
 * @brief      Enable/Disable LIN software calculate PID Parity.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cmd:
 *                -COMMON_ENABLE:software calculate pid
 *                -COMMON_DISABLE:hardware calculate pid,default is hardware calculate.
 *
 * @return     none
 *
 */
void Uart_LinEnableSwCalcPid(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    /*PID calculation method*/
    UartRegBfPtr->UART_LIN_CTL.PID_OVRD_EN = (uint32)Cmd;
}

/**
 * @brief      Enable/Disable LIN readback detect bit error function.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cmd:  COMMON_ENABLE/COMMON_DISABLE
 *
 * @return     none
 *
 */
void Uart_LinEnableBitErrorDetect(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    /*PID calculation method*/
    UartRegBfPtr->UART_LIN_CTL.BIT_ERR_DET_EN = (uint32)Cmd;
}

/**
 * @brief      Set UART in LIN mode as a LIN master and start to send the header
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Header:  points to the header to be send
 * @return     status
 *             - COMMON_SUCC : header is sent
 *             - COMMON_ERR : header is not sent due to UART is busy
 */
Common_ResultStatusType Uart_LinSendHeader(const Uart_IdType               Uart_Id,
                                           const Uart_LinHeaderType *const Header)
{
    Common_ResultStatusType Ret;
    Reg_Uart_BfType *const  UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    uint32       BreakLength;
    const uint32 OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    COMMON_ASSERT(Header != NULL_PTR);

    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        if (Header->DeleLen < 1U)
        {
            UartRegBfPtr->UART_LIN_HEADER_CFG.LIN_DEL_LENGTH = 0U;
        }
        else
        {
            UartRegBfPtr->UART_LIN_HEADER_CFG.LIN_DEL_LENGTH = Header->DeleLen - 1U;
        }

        UartRegBfPtr->UART_LIN_HEADER_CFG.PID = Header->Pid;

        BreakLength = Header->BreakLen;
        UartRegBfPtr->UART_LIN_HEADER_CFG.LBKM =
            (BreakLength >= UART_LIN_SEND_BREAK_MIN) ? BreakLength : UART_LIN_SEND_BREAK_MIN;
        UartRegBfPtr->UART_LIN_CTL.MASTER_MODE = 1U;
        /* start to send */
        UartRegBfPtr->UART_LIN_CTL.OP_MODE = UART_LIN_OPERATION_HEADER;
        UartRegBfPtr->UART_LIN_CTL.OP_START = 1U;
        Ret = COMMON_SUCC;
    }

    return Ret;
}

/**
 * @brief       This function stops receiving/sending header/response of LIN.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 */
void Uart_LinStopTransmission(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LIN_CTL.OP_START = 0U;
}

/**
 * @brief       If LIN is sending/receiving header/response/wakeup signal
 *                this function returns COMMON_SET, otherwise, return COMMON_RESET.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     COMMON_SET/COMMON_RESET
 */
Common_FlagStatusType Uart_LinGetTransmissionStatus(const Uart_IdType Uart_Id)
{
    Common_FlagStatusType        Ret = COMMON_RESET;
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    const uint32 OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_SET;
    }
    else
    {
        /* nothing */
    }

    return Ret;
}

/**
 * @brief      Set UART in LIN mode as a LIN slave and start to receive a header.
 *             FIFO is disabled before it starts to receive a header
 *
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @return
 *            - COMMON_SUCC : it starts to receive header
 *            - COMMON_ERR : it dose not start to receive header due to UART is busy
 */
Common_ResultStatusType Uart_LinStartReceiveHeader(const Uart_IdType Uart_Id)
{
    Common_ResultStatusType Ret;

    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const uint32 OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        /* reset rx fifo then disable fifo */
        UartRegBfPtr->UART_FCR.RFIFOR = 1U;
        UartRegBfPtr->UART_FCR.FIFOE = 0U;

        UartRegBfPtr->UART_LIN_CTL.MASTER_MODE = 0U;
        /* clear  BI and FE*/
        UartRegWPtr->UART_LSR = (UART_LSI_FE | UART_LSI_BI);
        /* start to receive */
        UartRegBfPtr->UART_LIN_CTL.OP_MODE = UART_LIN_OPERATION_HEADER;
        UartRegBfPtr->UART_LIN_CTL.OP_START = 1U;

        Ret = COMMON_SUCC;
    }

    return Ret;
}

/**
 * @brief      read the 6-bit ID(exclude Parity bits) of header
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     ID
 */
uint8 Uart_LinGetId(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    return (uint8)((uint8)(UartRegBfPtr->UART_LIN_HEADER_CFG.PID) & (uint8)UART_LIN_ID_MASK);
}

/**
 * @brief      read the 8-bit PID of header
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     ID
 */
uint32 Uart_LinGetPid(const Uart_IdType Uart_Id)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    return (uint32)(UartRegBfPtr->UART_LIN_HEADER_CFG.PID);
}

/**
 * @brief      start to send a response
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Rsp:  Points to response structure to be sent.
 *
 * @return     Uart_LinSendRspResultType
 *                   UART_LIN_SEND_RESPONSE_SUCC: Send response ok
 *                   UART_LIN_SEND_RESPONSE_ERR: Failed to send response
 *                   UART_LIN_SEND_RESPONSE_TO: Send response timeout, the response was not sent
 *                                              within the specified readback times
 *                   UART_LIN_SEND_RESPONSE_BIT_ERR: Bit error occurred while sending the response
 *
 * @note       Response done interrupt will not be triggered when using this function to
 *             send response, this function sends response in UART mode.
 */
Uart_LinSendRspResultType Uart_LinSendResponse(const Uart_IdType                 Uart_Id,
                                               const Uart_LinResponseType *const Rsp)
{
    Uart_LinSendRspResultType RetVal;

    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    uint32 SendByteCnt;
    uint8  Checksum, TempPid;

    const uint32 OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    COMMON_ASSERT(Rsp != NULL_PTR);

    /* Check if UART is busy */
    if ((Rsp->Len > UART_LIN_DATA_LEN_MAX) || (Rsp->Len == 0U) || (OpStart != 0U))
    {
        RetVal = UART_LIN_SEND_RESPONSE_ERR;
    }
    else
    {
        /* enable fifo */
        UartRegWPtr->UART_FCR |= UART_ENABLE_FIFO;
        /* Reset rx FIFO*/
        UartRegWPtr->UART_FCR |= UART_RX_FIFO_RESET;

        /* Switch to UART mode */
        UartRegBfPtr->UART_LIN_CTL.LIN_MODE = 0U;

        /* Clear frame error */
        UartRegWPtr->UART_LSR = Uart_LineStatusTable[UART_LINESTA_FE];

        TempPid = (uint8)((uint32)UartRegBfPtr->UART_LIN_HEADER_CFG.PID & UART_ID_BITS_MASK);
        TempPid = Uart_LinCalcPid(TempPid);

        /* Calculate checksum */
        Checksum = Uart_LinCalcChecksum(Rsp, TempPid);

        /* Send response bytes and read back */
        for (SendByteCnt = 0U; SendByteCnt < Rsp->Len; SendByteCnt++)
        {
            UartRegWPtr->UART_THR = Rsp->Data[SendByteCnt];

            RetVal = Uart_LinReadbackCheck(Uart_Id, Rsp->Data[SendByteCnt], Rsp->TimeoutCnt);

            if (UART_LIN_SEND_RESPONSE_SUCC != RetVal)
            {
                break;
            }
            else
            {
                /* Send response byte OK */
            }
        }

        /* Send checksum and read back */
        if (UART_LIN_SEND_RESPONSE_SUCC == RetVal)
        {
            UartRegWPtr->UART_THR = Checksum;

            RetVal = Uart_LinReadbackCheck(Uart_Id, Checksum, Rsp->TimeoutCnt);
        }
        else
        {
            /* Stop send checksum */
        }

        /* Switch to LIN mode */
        UartRegBfPtr->UART_LIN_CTL.LIN_MODE = 1U;
    }

    return RetVal;
}

/**
 * @brief      start to receive a response
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Check:  checksum type.
 * @param[in]  Len:  response length.
 * @return
 *            - COMMON_SUCC : it starts to receive response
 *            - COMMON_ERR : it dose not start to receive response due to UART is busy
 */
Common_ResultStatusType Uart_LinStartReceiveResponse(const Uart_IdType          Uart_Id,
                                                     const Uart_LinCheckSumType Check,
                                                     const uint32               Len)
{
    Common_ResultStatusType Ret;
    Reg_Uart_BfType *const  UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const   UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const uint32 OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        /* enable fifo and reset rx fifo */
        UartRegWPtr->UART_FCR |= ((uint32)UART_ENABLE_FIFO | (uint32)UART_RX_FIFO_RESET);

        UartRegBfPtr->UART_LIN_RSP_CFG.RSP_LENGTH = Len;
        UartRegBfPtr->UART_LIN_RSP_CFG.CHECKSUM_TYPE = (uint32)Check;

        UartRegBfPtr->UART_LIN_RSP_CFG.RSP_DIR = 0U;
        UartRegBfPtr->UART_LIN_CTL.OP_MODE = UART_LIN_OPERATION_RESPONSE;
        UartRegBfPtr->UART_LIN_CTL.OP_START = 1U;
        Ret = COMMON_SUCC;
    }
    return Ret;
}

/**
 * @brief      read a response. if a reponse is received, this function can be
 *             called to get the data of response. This function is called
 *             after UART_LinStartReceiveResponse() and RSP_OP_SUCC
 *             status is set.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:  response length to be read.
 * @param[in]  data:  points to the memory where the response data to be stored.
 *                    the memory size must not be smaller than Len
 * @return     none
 */
void Uart_LinReadResponse(const Uart_IdType Uart_Id, const uint32 Len, uint8 Data[])
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    uint32                       Cnt;

    COMMON_ASSERT(Data != NULL_PTR);

    for (Cnt = 0U; Cnt < Len; Cnt++)
    {
        Data[Cnt] = (uint8)UartRegBfPtr->UART_RBR.RBR_LSB;
    }
}

/**
 * @brief       Add LIN response timeout function
 *              The normal response timeout= (response length(byte) + checksum(1 byte)) * 1.4
 *      If the api is called, timeout = (response length(byte) + checksum(1 byte)) * 1.4 + Len(bits)
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len: several bits time added to delay LIN response timeout
 *
 * @return     none
 */
void Uart_LinAddResponseTimeout(const Uart_IdType Uart_Id, const uint32 Len)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LIN_RSP_CFG.ADD_TO_CNT = Len;
}

/**
 * @brief      Get current value of Line Status register
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  lineStatus:
 *                       - UART_LINESTA_DR
 *                       - UART_LINESTA_OE
 *                       - UART_LINESTA_PE
 *                       - UART_LINESTA_FE
 *                       - UART_LINESTA_BI
 *                       - UART_LINESTA_THRE
 *                       - UART_LINESTA_TEMT
 *                       - UART_LINESTA_RFE
 *                       - UART_LINESTA_TRANS_ERR
 *                       - UART_LINESTA_ADDR_RCVD
 *                       - UART_LINESTA_ASYNC
 *                       - UART_LINESTA_ALL
 *
 * @return     The state value of UART Line Status register
 *
 */
Common_FlagStatusType Uart_GetLineStatus(const Uart_IdType         Uart_Id,
                                         const Uart_LineStatusType LineStatus)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const Common_FlagStatusType BitStatus =
        (((UartRegWPtr->UART_LSR & Uart_LineStatusTable[LineStatus]) != 0U) ? COMMON_SET
                                                                            : COMMON_RESET);

    return BitStatus;
}

/**
 * @brief      Clear line status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  lineStatus:
 *                       - UART_LINESTA_OE
 *                       - UART_LINESTA_PE
 *                       - UART_LINESTA_FE
 *                       - UART_LINESTA_BI
 *                       - UART_LINESTA_RFE
 *                       - UART_LINESTA_TRANS_ERR
 *                       - UART_LINESTA_ADDR_RCVD
 *                       - UART_LINESTA_ASYNC
 *                       - UART_LINESTA_ALL
 *
 * @note       none
 *
 * @return     none
 *
 */
void Uart_ClearLineStatusFlag(const Uart_IdType Uart_Id, const Uart_LineStatusType LineStatus)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LSR = Uart_LineStatusTable[LineStatus];
}

/**
 * @brief      Get UART (UART_USR) status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Type: select one type
 *
 * @return     UART status
 *
 */
Common_FlagStatusType Uart_GetStatus(const Uart_IdType Uart_Id, const Uart_StatusType Type)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const Common_IntStatusType BitStatus =
        ((UartRegWPtr->UART_USR & ((uint32)1U << (uint32)Type)) != 0U) ? COMMON_SET : COMMON_RESET;

    return BitStatus;
}

/**
 * @brief      Get current LIN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @note       This api is used to get lin interrupt status when the interrupt is masked
 * @return     The state value of LIN interrupt status register
 *
 */
Common_IntStatusType Uart_LinGetIntStatus(const Uart_IdType        Uart_Id,
                                          const Uart_LinIntStaType StaType)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const Common_IntStatusType BitStatus =
        (((UartRegWPtr->UART_LIN_LISR & ((uint32)1U << (uint32)StaType)) != 0U) ? COMMON_SET
                                                                                : COMMON_RESET);

    return BitStatus;
}

/**
 * @brief      Clear LIN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @note       UART_LIN_INTSTA_ERR need call UART_LinClearErrorStatus() to clear
 * @return     none
 *
 */
void Uart_LinClearIntStatus(const Uart_IdType Uart_Id, const Uart_LinIntStaType StaType)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LIN_LISR = Uart_LinInterruptStatusTable[StaType];
}

/**
 * @brief       Mask/Unmask the UART interrupt
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  IntType:  Specifies the interrupt type
 * @param[in]  IntMask:  Enable/Disable Specified interrupt type
 * @return     none
 * @note       UART_INT_LSI is not suggested to be unmasked in lin slave mode. When
 *             lin slave receives header, the break\sync field\PID will be put
 *             into uart receive buffer register, it will cause OE, BI and FE flags set.
 *             If UART_INT_LSI is unmasked, line status interrupt will be triggered.
 */
void Uart_IntMask(const Uart_IdType Uart_Id, const Uart_IntType IntType,
                  const Common_IntMaskType IntMask)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    static const uint32 Uart_InterruptMaskTable[UART_INT_MASK_ARRAY_SIZE] = {
        0x00000001U, /*!< UART_INTMASK_RBFI */
        0x00000002U, /*!< UART_INTMASK_TBEI */
        0x00000004U, /*!< UART_INTMASK_LSI */
        0x00000008U, /*!< UART_INTMASK_MODEM */
        0x00000010U, /*!< UART_INTMASK_RCVRTO */
        0x00000082U, /*!< UART_INTMASK_PTIME*/
        0x00001000U, /*!< UART_INTMASK_ASYNC */
        0x00002000U, /*!< UART_INTMASK_BYDET */
        0x00000001U, /*!< UART_INTMASK_LIN_ERR */
        0x00000002U, /*!< UART_INTMASK_LIN_WUP_OP_SUCC */
        0x00000004U, /*!< UART_INTMASK_LIN_HEADER_OP_SUCC */
        0x00000008U, /*!< UART_INTMASK_LIN_RSP_OP_SUCC */
        0x0000000FU, /*!< UART_INTMASK_LIN_ALL */
        0x00000001U, /*!< UART_INTMASK_CAN_OP_ERR */
        0x00000002U, /*!< UART_INTMASK_CAN_OP_SUCC */
        0x00000003U, /*!< UART_INTMASK_CAN_ALL */
        0x0000309FU, /*!< UART_INTMASK_ALL: include UART and LIN */
    };

    if (IntMask == COMMON_UNMASK)
    {
        if (IntType < UART_INT_LIN_ERR)
        {
            UartRegWPtr->UART_IER |= (Uart_InterruptMaskTable[IntType]);
        }
        else if ((IntType <= UART_INT_LIN_ALL))
        {
            UartRegWPtr->UART_LIN_INT_EN |= (Uart_InterruptMaskTable[IntType]);
        }
        else if ((IntType <= UART_INT_CAN_ALL))
        {
            UartRegWPtr->UART_CAN_INT_EN |= (Uart_InterruptMaskTable[IntType]);
        }
        else
        {
            /* IntType: UART_INT_ALL */
            UartRegWPtr->UART_IER |= (Uart_InterruptMaskTable[IntType]);
            UartRegWPtr->UART_LIN_INT_EN |= (Uart_InterruptMaskTable[UART_INT_LIN_ALL]);
            UartRegWPtr->UART_CAN_INT_EN |= (Uart_InterruptMaskTable[UART_INT_CAN_ALL]);
        }
    }
    else
    {
        if (IntType < UART_INT_LIN_ERR)
        {
            UartRegWPtr->UART_IER &= (~(Uart_InterruptMaskTable[IntType]));
        }
        else if (IntType <= UART_INT_LIN_ALL)
        {
            UartRegWPtr->UART_LIN_INT_EN &= (~(Uart_InterruptMaskTable[IntType]));
        }
        else if (IntType <= UART_INT_CAN_ALL)
        {
            UartRegWPtr->UART_CAN_INT_EN &= (~(Uart_InterruptMaskTable[IntType]));
        }
        else
        {
            /* IntType: UART_INT_ALL */
            UartRegWPtr->UART_IER &= (~(Uart_InterruptMaskTable[IntType]));
            UartRegWPtr->UART_LIN_INT_EN &= (~(Uart_InterruptMaskTable[UART_INT_LIN_ALL]));
            UartRegWPtr->UART_CAN_INT_EN &= (~(Uart_InterruptMaskTable[UART_INT_CAN_ALL]));
        }
    }
}

/**
 * @brief      Get Lin error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     The state value of LIN error Status register
 *
 */
Common_IntStatusType Uart_LinGetErrorStatus(const Uart_IdType       Uart_Id,
                                            const Uart_LinErrorType ErrType)
{
    Common_IntStatusType        BitStatus;
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (UART_LIN_ERROR_ALL == ErrType)
    {
        BitStatus =
            (((UartRegWPtr->UART_LIN_ERR & (uint32)UART_LIN_ERROR_ALL_MASK) != 0U) ? COMMON_SET
                                                                                   : COMMON_RESET);
    }
    else
    {
        BitStatus =
            (((UartRegWPtr->UART_LIN_ERR & ((uint32)1U << (uint32)ErrType)) != 0U) ? COMMON_SET
                                                                                   : COMMON_RESET);
    }

    return BitStatus;
}

/**
 * @brief      Clear Lin error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     none
 *
 */
void Uart_LinClearErrorStatus(const Uart_IdType Uart_Id, const Uart_LinErrorType ErrType)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (ErrType < UART_LIN_ERROR_ALL)
    {
        UartRegWPtr->UART_LIN_ERR = (uint32)1U << (uint32)ErrType;
    }
    else
    {
        UartRegWPtr->UART_LIN_ERR = UART_LIN_ERR_FLAG;
    }
}

/**
 * @brief      Control PID error detect
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  CtlType: Enable/Disable PID error detect.
 *
 * @return     none
 *
 */
void Uart_EnablePidErrDet(const Uart_IdType Uart_Id, const Common_ControlStateType CtlType)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LIN_WUP_CFG1.PID_FE_DET_EN = (uint32)CtlType;
}

/**
 * @brief      LIN detect wakeup signal Config
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  WupCfg:  Wakeup configuration
 *
 * @return     COMMON_ERR
 *             COMMON_SUCC
 *
 */
Common_ResultStatusType Uart_LinDetectWakeupSignal(const Uart_IdType                     Uart_Id,
                                                   const Uart_LinDetWakeupCfgType *const WupCfg)
{
    Reg_Uart_BfType *const  UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    uint32                  WupDiv;
    Common_ResultStatusType Ret = COMMON_SUCC;
    const uint32            OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    COMMON_ASSERT(WupCfg != NULL_PTR);
    COMMON_ASSERT(((uint32)WupCfg->WakeupFreq) != 0U);

    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        /*Config wakeup counter clock divisor*/
        WupDiv = Uart_SerialFreq[Uart_Id] / (UART_OVER_SAMPLE_RATE * (uint32)WupCfg->WakeupFreq);
        UartRegBfPtr->UART_LIN_WUP_CFG1.WDR = WupDiv;
        /* Config timeout action */
        UartRegBfPtr->UART_LIN_WUP_CFG2.WUP_TO_ACT = (uint32)WupCfg->ActCmd;
        /* wakeup detection high threhold */
        UartRegBfPtr->UART_LIN_WUP_CFG2.WUP_DET_THE_HIGH = (uint32)WupCfg->WakeupDetThrHigh;
        /* wakeup detection low threhold */
        UartRegBfPtr->UART_LIN_WUP_CFG2.WUP_DET_THE_LOW = (uint32)WupCfg->WakeupDetThrLow;
        /* wakeup detection */
        UartRegBfPtr->UART_LIN_WUP_CFG1.WUP_OP_SEL = UART_LIN_DETECT_WAKEUP_SIGNAL;

        UartRegBfPtr->UART_LIN_CTL.OP_MODE = UART_LIN_OPERATION_WAKEUP;
        UartRegBfPtr->UART_LIN_CTL.OP_START = 1U;
    }

    return Ret;
}

/**
 * @brief      LIN send wakeup signal function
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  WuFreq:  the frequency of wakeup counter.
 *                      Wakeup counter clock frequency = (serial clock freq)/(16 * WDR)
 * @param[in]  Num: the length of wakeup signal will be calculated as follows
 *                  length = num / wuFreq
 *
 * @return     COMMON_ERR
 *             COMMON_SUCC
 *
 */
Common_ResultStatusType Uart_LinSendWakeupSignal(const Uart_IdType Uart_Id, const uint16 WuFreq,
                                                 const uint8 Num)
{
    Reg_Uart_BfType *const  UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    uint32                  WupDiv;
    Common_ResultStatusType Ret = COMMON_SUCC;
    const uint32            OpStart = UartRegBfPtr->UART_LIN_CTL.OP_START;

    COMMON_ASSERT(((uint32)WuFreq) != 0U);
    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        /*Config wakeup counter clock divisor*/
        WupDiv = Uart_SerialFreq[Uart_Id] / (UART_OVER_SAMPLE_RATE * (uint32)WuFreq);
        UartRegBfPtr->UART_LIN_WUP_CFG1.WDR = WupDiv;
        /*Config Len of wakeup signal*/
        UartRegBfPtr->UART_LIN_WUP_CFG1.WUP_SEND_LEN = (uint32)Num;
        /* transmit wakeup */
        UartRegBfPtr->UART_LIN_WUP_CFG1.WUP_OP_SEL = UART_LIN_TRANSMITTING_WAKEUP_SIGNAL;

        UartRegBfPtr->UART_LIN_CTL.OP_MODE = UART_LIN_OPERATION_WAKEUP;
        UartRegBfPtr->UART_LIN_CTL.OP_START = 1U;
    }

    return Ret;
}

/**
 * @brief      Enable a ID filter and Config the ID filter value
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID
 * @param[in]  IdIndex:  the Index of ID filter. It indicates which ID filter
 *                       will be enabled. Its range is 0-15
 * @param[in]  IdFilterValue:  the value of ID filter.
 * @return
 *            - COMMON_SUCC
 *            - COMMON_ERR : parameter error
 *
 */
Common_ResultStatusType Uart_LinEnableIdFilter(const Uart_IdType Uart_Id, const uint8 IdIndex,
                                               const uint8 IdFilterValue)
{
    Common_ResultStatusType Ret;
    volatile uint32        *IdFilterP[UART_ID_FILTER_REG_NUM];
    volatile uint32         RegTmp;
    uint32                  Tmp;
    const uint32            IdInd = (uint32)IdIndex;
    Reg_Uart_WType *const   UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    IdFilterP[UART_ID_FILTER_REG_0] = &(UartRegWPtr->UART_LIN_PID_FILTER_0);
    IdFilterP[UART_ID_FILTER_REG_1] = &(UartRegWPtr->UART_LIN_PID_FILTER_1);
    IdFilterP[UART_ID_FILTER_REG_2] = &(UartRegWPtr->UART_LIN_PID_FILTER_2);
    IdFilterP[UART_ID_FILTER_REG_3] = &(UartRegWPtr->UART_LIN_PID_FILTER_3);

    if (IdInd >= UART_ID_FILTER_CONFIG_NUM)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Tmp = (IdInd % UART_PID_NUM_IN_ONE_FILTER_REG) * UART_PID_OFFSET_TO_OTHER_PID;
        RegTmp = *IdFilterP[IdInd / UART_PID_NUM_IN_ONE_FILTER_REG] &
                 ~((uint32)UART_ID_BITS_MASK << Tmp);
        *IdFilterP[IdInd / UART_PID_NUM_IN_ONE_FILTER_REG] =
            RegTmp | ((uint32)IdFilterValue << Tmp);
        UartRegWPtr->UART_LIN_PID_FILTER_CTRL |= (1UL << IdInd);

        Ret = COMMON_SUCC;
    }

    return Ret;
}

/**
 * @brief      Disable a ID filter
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID
 * @param[in]  IdIndex:  the Index of ID filter. It indicates which ID filter
 *                       will be disabled. Its range is 0-15
 * @return
 *            - COMMON_SUCC
 *            - COMMON_ERR : parameter error
 *
 */
Common_ResultStatusType Uart_LinDisableIdFilter(const Uart_IdType Uart_Id, const uint8 IdIndex)
{
    Common_ResultStatusType Ret;
    Reg_Uart_WType *const   UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (IdIndex >= UART_ID_FILTER_CONFIG_NUM)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        UartRegWPtr->UART_LIN_PID_FILTER_CTRL &= ~(1UL << IdIndex);
        Ret = COMMON_SUCC;
    }
    return Ret;
}

/**
 * @brief      Enable and Config the ID vague filter
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID
 * @param[in]  IdFilterValue:  the value of ID filter. Its range is 0 - 0x3F.
 * @param[in]  IdFilterMask:  the mask of the vague ID filter. If a bit of
 *                            idFilterMask is 0, this bit in the vague ID filter
 *                            is ignored. Only bit0-5 is valid.
 * @return     none
 *
 */
void Uart_LinEnableVagueIdFilter(const Uart_IdType Uart_Id, const uint8 IdFilterValue,
                                 const uint8 IdFilterMask)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegBfPtr->UART_LIN_PID_FILTER_VAGUE.FID_VAGUE = IdFilterValue;
    UartRegBfPtr->UART_LIN_PID_FILTER_CTRL.FID_VAGUE_MASK = IdFilterMask;
    UartRegWPtr->UART_LIN_PID_FILTER_CTRL |= (uint32)1U << UART_ID_FILTER_VAGUE_CTL_OFFSET;
}

/**
 * @brief      Disable the vague ID filter
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID
 * @return     none
 *
 */
void Uart_LinDisableVagueIdFilter(const Uart_IdType Uart_Id)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    UartRegWPtr->UART_LIN_PID_FILTER_CTRL &= ~((uint32)1U << UART_ID_FILTER_VAGUE_CTL_OFFSET);
}

/**
 * @brief      Enable/Disable ID filters
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID
 * @param[in]  IdIndex:  the IDs to be enabled/disabled. The bit0-15 correspond to
 *                   ID filter 0-15. Bit 16 corresponds to the vague ID filter.
 *                   If a bit is 1,the corresponding ID filter is enabled;
 *                   otherwise it is disabled.
 * @return    none
 *
 */
void Uart_LinControlIdFilters(const Uart_IdType Uart_Id, const uint32 IdIndex)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_LIN_PID_FILTER_CTRL.FID_MASK = IdIndex;
}

/**
 * @brief      Config the ID filter values for ID filter 0-15. It will Config
 *             the ID filter values for ID filter 0 - (idNum-1) in order. The
 *             value to be configured is stored in the memory that idValues points
 *             to.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  IdNum:  the number of IDs to be configured. The range is 1-16.
 * @param[in]  IdValues:  a pointer to the ID filter value that will be used to
 *                        Config the ID filters. The size of the memory must
 *                        not be smaller than idNum
 * @return
 *            - COMMON_SUCC
 *            - COMMON_ERR : parameter error
 *
 */
Common_ResultStatusType Uart_LinConfigIdFilters(const Uart_IdType Uart_Id, const uint8 IdNum,
                                                const uint8 IdValues[])
{
    Common_ResultStatusType Ret;

    volatile uint32       RegTmp;
    uint32                Tmp;
    uint32                Index;
    volatile uint32      *IdFilterP[UART_ID_FILTER_REG_NUM];
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    COMMON_ASSERT(IdValues != NULL_PTR);

    IdFilterP[UART_ID_FILTER_REG_0] = &(UartRegWPtr->UART_LIN_PID_FILTER_0);
    IdFilterP[UART_ID_FILTER_REG_1] = &(UartRegWPtr->UART_LIN_PID_FILTER_1);
    IdFilterP[UART_ID_FILTER_REG_2] = &(UartRegWPtr->UART_LIN_PID_FILTER_2);
    IdFilterP[UART_ID_FILTER_REG_3] = &(UartRegWPtr->UART_LIN_PID_FILTER_3);

    if (IdNum > UART_ID_FILTER_CONFIG_NUM)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        for (Index = 0U; Index < IdNum; Index++)
        {
            Tmp = (Index % UART_PID_NUM_IN_ONE_FILTER_REG) * UART_PID_OFFSET_TO_OTHER_PID;
            RegTmp = *IdFilterP[Index / UART_PID_NUM_IN_ONE_FILTER_REG] &
                     ~((uint32)UART_ID_BITS_MASK << Tmp);
            *IdFilterP[Index / UART_PID_NUM_IN_ONE_FILTER_REG] =
                RegTmp | (((uint32)IdValues[Index]) << Tmp);
        }
        Ret = COMMON_SUCC;
    }
    return Ret;
}

/**
 * @brief      Config Can readback sample point, default is 8
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  DelVal: Config CAN sample point
 *
 * @note       Default sample ratio is 16, sample delay set to 8 means sample
 *             at the center of data. No special requirements. You are advised to
 *             Retain the default value
 *
 * @return     none
 *
 */
void Uart_CanSetSampleDelay(const Uart_IdType Uart_Id, const uint8 DelVal)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_CAN_CTL.CLIS_SMP_DLY = DelVal;
}

/**
 * @brief      Config UART in CAN mode
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Config:  points to the configuration of CAN mode
 *
 * @return     none
 *
 */
void Uart_CanConfig(const Uart_IdType Uart_Id, const Uart_CanConfigType *const Config)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    uint32 IntegerDiv, FractionalDiv, ClkFreq;
#if (6U == UART_INSTANCE_NUM)
    const Clk_ModuleType Clk[UART_INSTANCE_NUM] = {CLK_UART0, CLK_UART1, CLK_UART2,
                                                   CLK_UART3, CLK_UART4, CLK_UART5};
#else
    const Clk_ModuleType Clk[UART_INSTANCE_NUM] = {CLK_UART0, CLK_UART1};
#endif
    const Clk_ModuleType UartClkId = Clk[Uart_Id];

    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT(Config->BaudRate != 0U);

    /* Enable DLAB to set baud rate */
    UartRegBfPtr->UART_LCR.DLAB = 0x01U;

    ClkFreq = Clk_GetClkFreq(UartClkId, Config->OscFreq);
    /* serial frequency */
    Uart_SerialFreq[Uart_Id] = ClkFreq;

    /* get baudrate divisor*/
    IntegerDiv = ClkFreq / (UART_OVER_SAMPLE_RATE * Config->BaudRate);

    /* Config the DLL and DLH registers */
    UartRegBfPtr->UART_DLR.DLR = IntegerDiv & UART_DLR_REGISTER_MASK;

    /* calculate fractional divisor
       divisor = ClkFreq/(16*baudrate) = BRDI +BRDF
       FD = 16* BRDF
       BRDF = ClkFreq%(16*baudrate)/(16*baudrate).
       FD = ClkFreq%(16*baudrate)*16/(16*baudrate).
          = ClkFreq%(16*baudrate)/baudrate  */
    FractionalDiv = ClkFreq % (UART_OVER_SAMPLE_RATE * Config->BaudRate);
    FractionalDiv /= Config->BaudRate;
    UartRegBfPtr->UART_FD.FD = FractionalDiv;

    /* Disable DLAB */
    UartRegBfPtr->UART_LCR.DLAB = 0x0U;

    /* Parity config */
    if (UART_PARITY_NONE == Config->Parity)
    {
        UartRegBfPtr->UART_LCR.PEN = 0x0U;
    }
    else if (UART_PARITY_ODD == Config->Parity)
    {
        UartRegBfPtr->UART_LCR.PEN = 0x1U;
        UartRegBfPtr->UART_LCR.EPS = 0U;
    }
    else if (UART_PARITY_EVEN == Config->Parity)
    {
        UartRegBfPtr->UART_LCR.PEN = 0x1U;
        UartRegBfPtr->UART_LCR.EPS = 1U;
    }
    else if (UART_PARITY_STP_0 == Config->Parity)
    {
        UartRegBfPtr->UART_LCR.PEN = 0x1U;
        UartRegBfPtr->UART_LCR.EPS = 1U;
        UartRegBfPtr->UART_LCR.STP = 0x1U;
    }
    else
    {
        UartRegBfPtr->UART_LCR.PEN = 0x1U;
        UartRegBfPtr->UART_LCR.EPS = 0U;
        UartRegBfPtr->UART_LCR.STP = 0x1U;
    }

    /* 8 bits */
    UartRegBfPtr->UART_LCR.DLS = (uint32)Config->DataBits;

    /* 1 stop bit */
    UartRegBfPtr->UART_LCR.STOP = (uint32)Config->StopBits;

    UartRegBfPtr->UART_AFCR.RTS = 0U;

    /* CAN mode */
    UartRegBfPtr->UART_CAN_CTL.UART_CAN_MODE = 1U;
    /* bit error */
    UartRegBfPtr->UART_CAN_CTL.UART_CAN_BIT_ERR_DET_EN = (uint32)Config->BitErrorEn;

    /* the timeout counter */
    UartRegBfPtr->UART_CAN_CTL.UART_CAN_TO_CNT = (uint32)Config->TimeOutCounter;

    /* enable and clear FIFO in CAN mode */
    UartRegWPtr->UART_FCR |=
        ((uint32)UART_ENABLE_FIFO | (uint32)UART_RX_FIFO_RESET | (uint32)UART_TX_FIFO_RESET);
}

/**
 * @brief      Enable/Disable CAN readback detect bit error function.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cmd:  COMMON_ENABLE/COMMON_DISABLE
 *
 * @return     none
 *
 */
void Uart_CanEnableBitErrorDetect(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    /*PID calculation method*/
    UartRegBfPtr->UART_CAN_CTL.UART_CAN_BIT_ERR_DET_EN = (uint32)Cmd;
}

/**
 * @brief       This function stops receiving/sending header/response of CAN.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     none
 */
void Uart_CanStopTransmission(const Uart_IdType Uart_Id)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_CAN_CTL.UART_CAN_OP_START = 0U;
}

/**
 * @brief      UART CAN start to send header
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  TxFrame: Points to a frame to be sent.
 * @return
 *               -COMMON_SUCC: header is sent
 *               -COMMON_ERR: response is not sent
 */
Common_ResultStatusType Uart_CanSendFrame(const Uart_IdType                Uart_Id,
                                          const Uart_CanTxFrameType *const TxFrame)
{
    Common_ResultStatusType Ret;
    Reg_Uart_BfType *const  UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const   UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    uint32       BreakLength, Cnt;
    const uint32 OpStart = UartRegBfPtr->UART_CAN_CTL.UART_CAN_OP_START;

    COMMON_ASSERT(TxFrame != NULL_PTR);

    /* Check if UART is busy and data length */
    if ((TxFrame->Len > UART_CAN_DATA_LEN_MAX) || (OpStart != 0U))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        /* enable fifo */
        UartRegWPtr->UART_FCR |= UART_ENABLE_FIFO;
        /* Enable/Disable bit of break */
        UartRegBfPtr->UART_CAN_TX_CFG.BKEN = (uint32)TxFrame->BitBreakEn;
        /* length of break */
        BreakLength = TxFrame->BreakLen;
        UartRegBfPtr->UART_CAN_TX_CFG.LBKM =
            (BreakLength < UART_CAN_SEND_BREAK_MAX) ? BreakLength : UART_CAN_SEND_BREAK_MAX;
        /* enable/disable the sync field for UART CAN */
        UartRegBfPtr->UART_CAN_TX_CFG.SYNC_EN = (uint32)TxFrame->SyncEn;
        /* enable/disable the CRC*/
        UartRegBfPtr->UART_CAN_TX_CFG.CRC_EN = (uint32)TxFrame->CrcEn;
        UartRegBfPtr->UART_CAN_TX_CFG.CRC_START = TxFrame->CrcStart;
        UartRegBfPtr->UART_CAN_TX_CFG.CRC_END = TxFrame->CrcEnd;

        UartRegBfPtr->UART_CAN_TX_CFG.HEADER_DATA_LENGTH = TxFrame->Len;

        for (Cnt = 0; Cnt < TxFrame->Len; Cnt++)
        {
            UartRegWPtr->UART_THR = TxFrame->Data[Cnt];
        }

        UartRegBfPtr->UART_CAN_CTL.UART_CAN_OP_START = 1U;
        Ret = COMMON_SUCC;
    }

    return Ret;
}

/**
 * @brief      Config UART_CAN receive data operation.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  RxFrame: Points to a frame to be sent.
 * @return     None
 */
void Uart_CanConfigRx(const Uart_IdType Uart_Id, const Uart_CanRxConfigType *const RxFrame)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const  UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    COMMON_ASSERT(RxFrame != NULL_PTR);

    /* enable fifo and reset rx fifo*/
    UartRegWPtr->UART_FCR |= (UART_ENABLE_FIFO | UART_RX_FIFO_RESET);

    UartRegBfPtr->UART_CAN_RX_CFG.DATA_LENGTH = RxFrame->Len;
    UartRegBfPtr->UART_CAN_RX_CFG.CRC_EN = (uint32)RxFrame->CrcEn;
    UartRegBfPtr->UART_CAN_RX_CFG.CRC_START = RxFrame->CrcStart;
    UartRegBfPtr->UART_CAN_RX_CFG.CRC_END = RxFrame->CrcEnd;
}

/**
 * @brief      UART CAN read data.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID
 * @param[in]  Len:  response length to be read.
 * @param[in]  Data:  points to the memory where the response data to be stored.
 *                    the memory size must not be smaller than Len
 * @return     none
 */
void Uart_CanRead(const Uart_IdType Uart_Id, const uint32 Len, uint8 Data[])
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    uint32                       Cnt;

    COMMON_ASSERT(Data != NULL_PTR);

    for (Cnt = 0; Cnt < Len; Cnt++)
    {
        Data[Cnt] = (uint8)UartRegBfPtr->UART_RBR.RBR_LSB;
    }
}

/**
 * @brief        Config the CAN CRC calculation.
 * @param[in]    Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]    Config:  Points to the CRC Config structure.
 *
 * @return       none
 */
void Uart_CanCrcConfig(const Uart_IdType Uart_Id, const Uart_CanCrcConfigType *const Config)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);
    uint32                Temp;

    COMMON_ASSERT(Config != NULL_PTR);

    Temp = ((Config->CrcPoly & UART_CAN_CRC_POLY_MASK) |
            ((Config->CrcSeed & UART_CAN_CRC_SEED_MASK) << UART_CAN_CRC_SEED_OFFSET) |
            (Config->RefIn << UART_CAN_CRC_REFIN_OFFSET) |
            (Config->RefOut << UART_CAN_CRC_REFOUT_OFFSET));

    UartRegWPtr->UART_CAN_CRC_CFG = Temp;
}

/**
 * @brief       If CAN is sending/receiving header/response/wakeup signal
 *                this function returns COMMON_SET, otherwise, return COMMON_RESET.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     COMMON_SET/COMMON_RESET
 */
Common_FlagStatusType Uart_CanGetTransmissionStatus(const Uart_IdType Uart_Id)
{
    Common_FlagStatusType        Ret = COMMON_RESET;
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    const uint32 OpStart = UartRegBfPtr->UART_CAN_CTL.UART_CAN_OP_START;

    /* Check if UART is busy */
    if (OpStart != 0U)
    {
        Ret = COMMON_SET;
    }
    else
    {
        /* nothing */
    }

    return Ret;
}

/**
 * @brief      Set the timer counter.
 *
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:  the counter length.
 *
 * @return     none
 */
void Uart_CanTimeoutCounter(const Uart_IdType Uart_Id, const uint32 Len)
{
    Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);

    UartRegBfPtr->UART_CAN_CTL.UART_CAN_TO_CNT = ((uint32)Len) & UART_CAN_TIMEOUT_CNT_MASK;
}

/**
 * @brief      Get current UART_CAN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @return     The status of specific interrupt.
 *
 */
Common_IntStatusType Uart_CanGetIntStatus(const Uart_IdType        Uart_Id,
                                          const Uart_CanIntStaType StaType)
{
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    const Common_IntStatusType BitStatus =
        (((UartRegWPtr->UART_CAN_LISR & ((uint32)1U << (uint32)StaType)) != 0U) ? COMMON_SET
                                                                                : COMMON_RESET);

    return BitStatus;
}

/**
 * @brief      Clear CAN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @note       UART_CAN_ERR need call UART_CanClearErrorStatus() to clear.
 * @return     none
 *
 */
void Uart_CanClearIntStatus(const Uart_IdType Uart_Id, const Uart_CanIntStaType StaType)
{
    Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (StaType == UART_CAN_INTSTA_OP_SUCC)
    {
        UartRegWPtr->UART_CAN_LISR = Uart_CanInterruptStatusTable[StaType];
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Get Can error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     The state value of CAN error Status register
 *
 */
Common_IntStatusType Uart_CanGetErrorStatus(const Uart_IdType       Uart_Id,
                                            const Uart_CanErrorType ErrType)
{
    Common_IntStatusType        BitStatus;
    const Reg_Uart_WType *const UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);
    if (UART_CAN_ERROR_ALL == ErrType)
    {
        BitStatus =
            (((UartRegWPtr->UART_CAN_ERR & (uint32)UART_CAN_ERROR_ALL_MASK) != 0U) ? COMMON_SET
                                                                                   : COMMON_RESET);
    }
    else
    {
        BitStatus =
            (((UartRegWPtr->UART_CAN_ERR & ((uint32)1U << (uint32)ErrType)) != 0U) ? COMMON_SET
                                                                                   : COMMON_RESET);
    }

    return BitStatus;
}

/**
 * @brief      Clear Can error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     none
 *
 */
void Uart_CanClearErrorStatus(const Uart_IdType Uart_Id, const Uart_CanErrorType ErrType)
{
    const Reg_Uart_BfType *const UartRegBfPtr = (Reg_Uart_BfType *)(Uart_RegBfPtr[Uart_Id]);
    Reg_Uart_WType *const        UartRegWPtr = (Reg_Uart_WType *)(Uart_RegWPtr[Uart_Id]);

    if (ErrType == UART_CAN_ERROR_DATA_TO)
    {
        /* Read RX FIFO to clear DATA_TO error*/
        (void)UartRegBfPtr->UART_RBR.RBR_LSB;
    }
    else if (ErrType < UART_CAN_ERROR_ALL)
    {
        UartRegWPtr->UART_CAN_ERR = (uint32)1U << (uint32)ErrType;
    }
    else
    {
        UartRegWPtr->UART_CAN_ERR = UART_CAN_ERR_FLAG;

        /* Read RX FIFO to clear DATA_TO error*/
        (void)UartRegBfPtr->UART_RBR.RBR_LSB;
    }
}

/**
 * @brief  UART0 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Uart0_DriverIrqHandler(void)
{
    Uart_IntHandler(UART0_ID);
}

/**
 * @brief  UART1 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Uart1_DriverIrqHandler(void)
{
    Uart_IntHandler(UART1_ID);
}

#if (6U == UART_INSTANCE_NUM)
/**
 * @brief  UART2 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Uart2_DriverIrqHandler(void)
{
    Uart_IntHandler(UART2_ID);
}

/**
 * @brief  UART3 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Uart3_DriverIrqHandler(void)
{
    Uart_IntHandler(UART3_ID);
}

/**
 * @brief  UART4 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Uart4_DriverIrqHandler(void)
{
    Uart_IntHandler(UART4_ID);
}

/**
 * @brief  UART5 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Uart5_DriverIrqHandler(void)
{
    Uart_IntHandler(UART5_ID);
}
#endif

/** @} end of group Uart_Public_FunctionDefinition */

/** @} end of group UART */

/** @} end of group Z20K148MS_Peripheral_Driver */
