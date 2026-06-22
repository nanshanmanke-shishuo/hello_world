/**************************************************************************************************/
/**
 * @file      : Rtc_Drv.c
 * @brief     : RTC module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Rtc_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup RTC
 *  @{
 */

/** @defgroup Rtc_Private_MacroDefinition
 *  @{
 */

/**
 * @brief Defines register write access unlock value
 */
#define RTC_DRV_REG_WRITE_ACCESS_UNLOCK (0x0U)

/**
 * @brief Defines register write access lock value
 */
#define RTC_DRV_REG_WRITE_ACCESS_LOCK (0x1U)

/**
 * @brief Defines register write access unlock key
 */
#define RTC_UNLOCK_KEY (0x98670000U)

#define RTC_INT_NUM (5U)

#define RTC_MAX_COMP_VALUE ((uint32)0x7FU)

/**
 * @brief Defines register write access mask RW bits
 */
#define RTC_CSR_REGISTER_MASK (0x0000D47FU)

/**
 * @brief Defines register max bits of bit-fields, except reserved bits
 */
#define RTC_CSR_REGISTER_MAX_FIELD_BITS ((uint32)0x1U)

/**
 * @brief Defines register max offset, except reserved bits
 */
#define RTC_CSR_REGISTER_MAX_OFFSET ((uint32)16)

/**
 * @brief Defines register max command, except reserved bits
 * @note  The command is a bit-field of 16 bits, so the max value is 2^16-1 = 65535
 */
#define RTC_CSR_REGISTER_MAX_COMMAND                                                               \
    (((uint32)0x1U << (uint32)(RTC_CSR_REGISTER_MAX_FIELD_BITS)) - (uint32)0x1U)

/**
 * @brief Defines RTC_CSR register bit-fields offset and length
 */
#define RTC_OFFSET_CLKOUT_SEL         ((uint32)2)
#define RTC_OFFSET_CLKOUT_PIN_EN      ((uint32)3)
#define RTC_OFFSET_SUP_EN             ((uint32)4)
#define RTC_OFFSET_SW_RST             ((uint32)5)
#define RTC_OFFSET_COUNT_EN           ((uint32)6)
#define RTC_OFFSET_SECONDS_INT_FLAG   ((uint32)11)
#define RTC_OFFSET_PERIODIC_CNT_EN    ((uint32)12)
#define RTC_OFFSET_PERIODIC_MATCH_FLG ((uint32)13)

#define RTC_LEN_CLKOUT_SEL         (0x1U)
#define RTC_LEN_CLKOUT_PIN_EN      (0x1U)
#define RTC_LEN_SUP_EN             (0x1U)
#define RTC_LEN_SW_RST             (0x1U)
#define RTC_LEN_COUNT_EN           (0x1U)
#define RTC_LEN_SECONDS_INT_FLAG   (0x1U)
#define RTC_LEN_PERIODIC_CNT_EN    (0x1U)
#define RTC_LEN_PERIODIC_MATCH_FLG (0x1U)

/** @} end of group Rtc_Private_MacroDefinition */

/** @defgroup Rtc_Private_TypeDefinition
 *  @{
 */

/** @} end of group Rtc_Private_TypeDefinition */

/** @defgroup Rtc_Global_VariableDefinition
 *  @{
 */

/** @} end of group Rtc_Global_VariableDefinition */

/** @defgroup Rtc_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief RTC IRQHandler callback function pointer array
 */
static Isr_CbFuncType *Rtc_IsrCb[RTC_INT_ALL] = {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};

static Reg_Rtc_WType *const  Rtc_RegWPtr = (Reg_Rtc_WType *)RTC_BASE_ADDR;
static Reg_Rtc_BfType *const Rtc_RegBfPtr = (Reg_Rtc_BfType *)RTC_BASE_ADDR;

static const uint32 Rtc_IntStatusTable[RTC_INT_NUM] = {
    0x00000080U, /*!< RTC overflow interrupt */
    0x00000100U, /*!< RTC alarm interrupt  */
    0x00000800U, /*!< RTC second interrupt */
    0x00002000U, /*!< RTC period interrupt */
    0x00002980U  /*!< RTC_INT_ALL */
};

static uint32 Rtc_IntMaskStatus = 0x0U;

/** @} end of group Rtc_Private_VariableDefinition */

/** @defgroup Rtc_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE void    Rtc_WaitOperationDone(void);
LOCAL_INLINE boolean Rtc_UnlockRegAccess(void);
LOCAL_INLINE void    Rtc_LockRegAccess(const boolean SavedUnlockResult);
LOCAL_INLINE void Rtc_WriteCsrReg(const uint32 Offset, const uint32 Command, const uint32 Length);
static void       Rtc_IntHandler(void);
void              Rtc_Alarm_DriverIrqHandler(void);
void              Rtc_Second_DriverIrqHandler(void);

/** @} end of group Rtc_Private_FunctionDeclaration */

/** @defgroup Rtc_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief     This function do nothing but wait for operation done.
 *
 * @param[in] None
 *
 * @return    None
 *
 */
LOCAL_INLINE void Rtc_WaitOperationDone(void)
{
    volatile uint32 LocalCount = 0U;
    /* Wait for operation done */
    while (LocalCount < (uint32)RTC_TIMEOUT_WAIT_CNT)
    {
        LocalCount++;
    }
}

/**
 * @brief     This function unlocks RTC registers if write access is not allowed.
 *
 * @param[in] None
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Rtc_UnlockRegAccess(void)
{
    boolean Ret = FALSE;

    /* check if write access of RTC register is locked or not */
    if ((uint32)RTC_DRV_REG_WRITE_ACCESS_UNLOCK != (uint32)(Rtc_RegBfPtr->RTC_LOCKR.LOCK))
    {
        /* unlock write access */
        Rtc_RegWPtr->RTC_LOCKR = RTC_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of RTC registers.
 *
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Rtc_LockRegAccess(const boolean SavedUnlockResult)
{
    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        Rtc_RegBfPtr->RTC_LOCKR.LOCK = (uint32)RTC_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief     This function writes RTC_CSR register bit-fields
 *
 * @param[in] Offset: bit-field offset
 * @param[in] Command: contents to write
 * @param[in] Length: bit-field length
 *
 * @return    None
 *
 */
LOCAL_INLINE void Rtc_WriteCsrReg(const uint32 Offset, const uint32 Command, const uint32 Length)
{
    uint32 TempX;

    COMMON_ASSERT((Offset <= (uint32)RTC_CSR_REGISTER_MAX_OFFSET));
    COMMON_ASSERT((Length <= (uint32)RTC_CSR_REGISTER_MAX_FIELD_BITS));
    COMMON_ASSERT((Command <= (uint32)RTC_CSR_REGISTER_MAX_COMMAND));

    TempX = Rtc_RegWPtr->RTC_CSR;
    TempX = ((TempX & RTC_CSR_REGISTER_MASK) &
             (~((((uint32)0x1U << Length) - (uint32)0x1U) << Offset))) |
            (Command << Offset);
    Rtc_RegWPtr->RTC_CSR = TempX;
}

/**
 * @brief      RTC interrupt handle
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
static void Rtc_IntHandler(void)
{
    uint32  IntStatus;
    boolean GlobalUnlockResult;
    uint32  AlarmMatchValue;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    /* get interrupt status */
    IntStatus = Rtc_RegWPtr->RTC_CSR;

    /* make sure interrupt is enable */
    IntStatus = IntStatus & Rtc_IntMaskStatus;

    if ((IntStatus & Rtc_IntStatusTable[RTC_INT_ALARM]) != 0U)
    {
        /* clear interrupt status */
        AlarmMatchValue = Rtc_RegWPtr->RTC_MATCH_CNTR;
        Rtc_RegWPtr->RTC_MATCH_CNTR = AlarmMatchValue;

        if (Rtc_IsrCb[RTC_INT_ALARM] != NULL_PTR)
        {
            Rtc_IsrCb[RTC_INT_ALARM]();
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

    if ((IntStatus & Rtc_IntStatusTable[RTC_INT_OVERFLOW]) != 0U)
    {
        if (Rtc_IsrCb[RTC_INT_OVERFLOW] != NULL_PTR)
        {
            Rtc_IsrCb[RTC_INT_OVERFLOW]();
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

    if ((IntStatus & Rtc_IntStatusTable[RTC_INT_SECOND]) != 0U)
    {
        Rtc_WriteCsrReg(RTC_OFFSET_SECONDS_INT_FLAG, 0x1U, RTC_LEN_SECONDS_INT_FLAG);

        if (Rtc_IsrCb[RTC_INT_SECOND] != NULL_PTR)
        {
            Rtc_IsrCb[RTC_INT_SECOND]();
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

    if ((IntStatus & Rtc_IntStatusTable[RTC_INT_PERIODIC]) != 0U)
    {
        Rtc_WriteCsrReg(RTC_OFFSET_PERIODIC_MATCH_FLG, 0x1U, RTC_LEN_PERIODIC_MATCH_FLG);

        if (Rtc_IsrCb[RTC_INT_PERIODIC] != NULL_PTR)
        {
            Rtc_IsrCb[RTC_INT_PERIODIC]();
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

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief  RTC Alarm_IRQHandler function
 *
 * @param  none
 *
 * @return none
 *
 */
void Rtc_Alarm_DriverIrqHandler(void)
{
    Rtc_IntHandler();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  RTC Second_IRQHandler function
 *
 * @param  none
 *
 * @return none
 *
 */
void Rtc_Second_DriverIrqHandler(void)
{
    Rtc_IntHandler();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Rtc_Private_FunctionDefinition */

/** @defgroup Rtc_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      RTC enable function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Rtc_Enable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_WriteCsrReg(RTC_OFFSET_COUNT_EN, 0x1U, RTC_LEN_COUNT_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief      RTC disable function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Rtc_Disable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();
    Rtc_WriteCsrReg(RTC_OFFSET_COUNT_EN, 0x0U, RTC_LEN_COUNT_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief      Software reset all rtc registers except sw_rst bit
 *
 * @param[in]  none
 *
 * @return     none
 *
 * @note       Reset all RTC registers except RTC_CSR.SW_RST bit and RTC_LOCKR register.
 *
 */
void Rtc_SWRest(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();
    Rtc_WriteCsrReg(RTC_OFFSET_SW_RST, 0x1U, RTC_LEN_SW_RST);
    Rtc_WriteCsrReg(RTC_OFFSET_SW_RST, 0x0U, RTC_LEN_SW_RST);
    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief      config whether write access to RTC in non-supervisor
 *
 * @param[in]  Cmd: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return     none
 *
 */
void Rtc_SupModeConfig(const Common_ControlStateType Cmd)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();
    Rtc_WriteCsrReg(RTC_OFFSET_SUP_EN, (uint32)Cmd, RTC_LEN_SUP_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief       config second interrupt mux function
 *              need to configure this before enable second interrupt
 *
 * @param[in]   MuxSel: select frequency to generate second frequency
 *
 * @return      none
 *
 * @note        The API should be called before Rtc_SetIntMask(RTC_INT_SECOND, COMMON_UNMASK), any
 *              other configuration after unmask second interrupt will cause unexpected behavior.
 *
 * @note        See also Rtc_SecondIntMuxSelType
 *
 */
void Rtc_FreqMuxConfig(const Rtc_SecondIntMuxSelType MuxSel)
{
    boolean GlobalUnlockResult;

    COMMON_ASSERT((0U == (uint32)Rtc_RegBfPtr->RTC_IER.SECONDS_IE));

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegBfPtr->RTC_IER.SECOND_INT_MUX_SEL = (uint32)MuxSel;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Enable  RTC output clock function, then need to config clock source
 *
 * @param[in]   OutputConfigPtr: config clock output
 *
 * @return      none
 *
 * @note        The API should be called before Rtc_SetIntMask(RTC_INT_SECOND, COMMON_UNMASK), any
 *              other configuration after unmask second interrupt will cause unexpected behavior.
 *
 */
void Rtc_OutputConfig(const Rtc_OutputConfigType *const OutputConfigPtr)
{
    boolean GlobalUnlockResult;

    COMMON_ASSERT((OutputConfigPtr != NULL_PTR));
    COMMON_ASSERT((0U == (uint32)Rtc_RegBfPtr->RTC_IER.SECONDS_IE));

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_WriteCsrReg(RTC_OFFSET_CLKOUT_SEL, (uint32)OutputConfigPtr->ClkOutput, RTC_LEN_CLKOUT_SEL);

    Rtc_RegBfPtr->RTC_IER.SECOND_INT_MUX_SEL = (uint32)OutputConfigPtr->FreqSel;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Enable RTC output clock function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_OutputEnable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_WriteCsrReg(RTC_OFFSET_CLKOUT_PIN_EN, 0x1U, RTC_LEN_CLKOUT_PIN_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief       Disable RTC output clock function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_OutputDisable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_WriteCsrReg(RTC_OFFSET_CLKOUT_PIN_EN, 0x0U, RTC_LEN_CLKOUT_PIN_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief       Enable RTC periodic counter function, which is count with clock source frequency
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_PeriodicCounterEnable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_WriteCsrReg(RTC_OFFSET_PERIODIC_CNT_EN, 0x1U, RTC_LEN_PERIODIC_CNT_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief       Disable RTC periodic counter function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_PeriodicCounterDisable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_WriteCsrReg(RTC_OFFSET_PERIODIC_CNT_EN, 0x0U, RTC_LEN_PERIODIC_CNT_EN);

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief        Set alarm match counter, which also can clear alarm interrupt
 *               it can be written when rtc is enable
 *
 * @param[in]    AlarmMatchValue:set the match value
 *
 * @return       none
 *
 * @note         The alarm match value should consider one more cycle than the alarm counter value.
 * @note         The every first alarm counter value may loss half counting period, please refer
 *               to the RM and Errata documents for more details.
 *
 */
void Rtc_SetAlarmMatchCounter(const uint32 AlarmMatchValue)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegBfPtr->RTC_MATCH_CNTR.MATCH_CNT = AlarmMatchValue;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Get alarm match counter register
 *
 * @param[in]   none
 *
 * @return      alarm match counter value
 *
 */
uint32 Rtc_GetAlarmMatchCounter(void)
{
    return (Rtc_RegBfPtr->RTC_MATCH_CNTR.MATCH_CNT);
}

/**
 * @brief       Get periodic counter register
 *
 * @param[in]   none
 *
 * @return      periodic counter value
 *
 */
uint32 Rtc_GetPeriodicCounter(void)
{
    return (Rtc_RegWPtr->RTC_PERIODIC_TMR_CNT);
}

/**
 * @brief       Set periodic timer match value
 *
 * @param[in]   PeriodMatchValue:set the counter match value
 *
 * @return      none
 *
 * @note        The range of the match value is 0x4-0xFFFFFFFF. Please refer to the RM for more
 *               details.
 */
void Rtc_SetPeriodicMatchValue(const uint32 PeriodMatchValue)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegWPtr->RTC_PERIODIC_TMR_MATCH_CNT = PeriodMatchValue;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Get periodic match counter register
 *
 * @param[in]   none
 *
 * @return      periodic match counter value
 *
 */
uint32 Rtc_GetPeriodicMatchCounter(void)
{
    return (Rtc_RegWPtr->RTC_PERIODIC_TMR_MATCH_CNT);
}

/**
 * @brief        Mask/Unmask the RTC interrupt function
 *
 * @param[in]    IntType: select interrupt
 * @param[in]    IntMask: Enable/Disable  interrupt
 *
 * @return       none
 *
 */
void Rtc_SetIntMask(const Rtc_IntType IntType, const Common_IntMaskType IntMask)
{
    boolean      GlobalUnlockResult;
    const uint32 RtcInterruptMaskTable[RTC_INT_NUM] = {
        0x00000008U, /*!< RTC overflow interrupt */
        0x00000010U, /*!< RTC alarm interrupt  */
        0x00000020U, /*!< RTC second interrupt */
        0x00000040U, /*!< RTC period interrupt */
        0x00000078U  /*!< RTC_INT_ALL */
    };

    COMMON_ASSERT(((uint32)IntType <= (uint32)RTC_INT_ALL));

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    if (COMMON_UNMASK == IntMask)
    {
        Rtc_IntMaskStatus |= Rtc_IntStatusTable[IntType];
        Rtc_RegWPtr->RTC_IER |= RtcInterruptMaskTable[IntType];
    }
    else
    {
        Rtc_RegWPtr->RTC_IER &= (~(RtcInterruptMaskTable[IntType]));
        Rtc_IntMaskStatus &= (~Rtc_IntStatusTable[IntType]);
    }

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief        Clear RTC interrupt status
 *
 * @param[in]    IntType: interrupt type
 *
 * @return       none
 *
 * @note         1. This API cannot clear RTC overflow flag. To clear RTC overflow flag, user should
 *                  software reset the RTC, or POR reset the system.
 * @note         2. Alarm match interrupt flag will be clear by writing back match value, user
 *                  should re-set the match value after clear the interrupt flag.
 *
 */
void Rtc_ClearIntStatus(const Rtc_IntType IntType)
{
    boolean GlobalUnlockResult;
    uint32  AlarmMatchValue;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    switch (IntType)
    {
        case RTC_INT_ALARM:
            AlarmMatchValue = Rtc_RegWPtr->RTC_MATCH_CNTR;
            Rtc_RegWPtr->RTC_MATCH_CNTR = AlarmMatchValue;
            break;

        case RTC_INT_SECOND:
            Rtc_WriteCsrReg(RTC_OFFSET_SECONDS_INT_FLAG, 0x1U, RTC_LEN_SECONDS_INT_FLAG);
            break;

        case RTC_INT_PERIODIC:
            Rtc_WriteCsrReg(RTC_OFFSET_PERIODIC_MATCH_FLG, 0x1U, RTC_LEN_PERIODIC_MATCH_FLG);
            break;

        case RTC_INT_ALL:
            AlarmMatchValue = Rtc_RegWPtr->RTC_MATCH_CNTR;
            Rtc_RegWPtr->RTC_MATCH_CNTR = AlarmMatchValue;
            Rtc_WriteCsrReg(RTC_OFFSET_SECONDS_INT_FLAG, 0x1U, RTC_LEN_SECONDS_INT_FLAG);
            Rtc_WriteCsrReg(RTC_OFFSET_PERIODIC_MATCH_FLG, 0x1U, RTC_LEN_PERIODIC_MATCH_FLG);
            break;

        default:
            /* Do nothing */
            break;
    }

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief        Get RTC interrupt status
 *
 * @param[in]    IntType:
 *                      - RTC_INT_OVERFLOW
 *                      - RTC_INT_ALARM
 *                      - RTC_INT_SECOND
 *                      - RTC_INT_PERIODIC
 *
 * @return       Common_IntStatusType:
 *                      - COMMON_RESET
 *                      - COMMON_SET
 *
 */
Common_IntStatusType Rtc_GetIntStatus(const Rtc_IntType IntType)
{
    Common_IntStatusType BitStatus = COMMON_RESET;

    if (IntType < RTC_INT_ALL)
    {
        BitStatus = (((Rtc_RegWPtr->RTC_CSR & Rtc_IntStatusTable[IntType]) != 0U) ? COMMON_SET
                                                                                  : COMMON_RESET);
    }
    else
    {
        /* Do nothing */
    }
    return BitStatus;
}

/**
 * @brief       Read the current alarm counter function
 *
 * @param[in]   none
 *
 * @return      current alarm counter
 *
 */
uint32 Rtc_GetAlarmCounter(void)
{
    return (Rtc_RegBfPtr->RTC_ALARM_CNTR.ALARM_CNT);
}

/**
 * @brief       Get the current compensation delay value  function
 *
 * @param[in]   none
 *
 * @return      current compensation delay value
 *
 */
uint8 Rtc_GetCurrentCompDelayCVal(void)
{
    return (uint8)(Rtc_RegBfPtr->RTC_COMPENSATIONR.CDLY);
}

/**
 * @brief       Get current compensation counter value  function
 *
 * @param[in]   none
 *
 * @return      current compensation value
 *
 */
uint8 Rtc_GetCurrentCompVal(void)
{
    return (uint8)(Rtc_RegBfPtr->RTC_COMPENSATIONR.CCOMP_CNT);
}

/**
 * @brief       Set compensation delay value function
 *
 * @param[in]   DelayVal: delay value
 *
 * @return      none
 *
 */
void Rtc_SetCompDelayVal(const uint8 DelayVal)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegBfPtr->RTC_COMPENSATIONR.DLY = DelayVal;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Set frequency compensation direction function
 *
 * @param[in]   FreqComp : select frequency compensation direction
 *
 * @return      none
 *
 */
void Rtc_SetCompDirection(const Rtc_CompDirectionType FreqComp)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegBfPtr->RTC_COMPENSATIONR.COMP_DIRECTION = (uint32)FreqComp;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Set compensation counter value function
 *
 * @param[in]   Val: counter value
 *
 * @return      none
 *
 */
void Rtc_SetCompVal(const uint8 Val)
{
    boolean GlobalUnlockResult;

    COMMON_ASSERT(((uint32)Val <= RTC_MAX_COMP_VALUE));

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegBfPtr->RTC_COMPENSATIONR.COMP_CNT = Val;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Get the current one second counter function
 *
 * @param[in]   none
 *
 * @return      current one second counter
 *
 * @note        See also RTC_SecondIntMuxSelType
 *
 */
uint16 Rtc_GetSecondCounter(void)
{
    return (uint16)(Rtc_RegBfPtr->RTC_ONE_SECOND_CNTR.ONE_SECOND_CNT);
}

/**
 * @brief       Config the compensation  function
 *
 * @param[in]   CompConfigPtr: compensation CompConfigPtr
 *
 * @return      none
 *
 */
void Rtc_CompConfig(const Rtc_CompConfigType *const CompConfigPtr)
{
    boolean GlobalUnlockResult;

    COMMON_ASSERT((CompConfigPtr != NULL_PTR));

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegBfPtr->RTC_COMPENSATIONR.DLY = CompConfigPtr->DelayVal;
    Rtc_RegBfPtr->RTC_COMPENSATIONR.COMP_DIRECTION = (uint32)(CompConfigPtr->Direction);
    Rtc_RegBfPtr->RTC_COMPENSATIONR.COMP_CNT = CompConfigPtr->CompVal;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);

    Rtc_WaitOperationDone();
}

/**
 * @brief       Disable the compensation  function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_CompDisable(void)
{
    boolean GlobalUnlockResult;

    /* Unlock RTC registers */
    GlobalUnlockResult = Rtc_UnlockRegAccess();

    Rtc_RegWPtr->RTC_COMPENSATIONR = 0x00000000U;

    /* Lock write-lock*/
    Rtc_LockRegAccess(GlobalUnlockResult);
}

/**
 * @brief      Install callback function
 *
 * @param[in]  IntId: select the interrupt
 * @param[in]  CbFun: pointer to callback function
 *
 * @return none
 *
 * @note       IntId: RTC_INT_ALL is invalid for this function
 *
 */
void Rtc_InstallCallBackFunc(const Rtc_IntType IntId, Isr_CbFuncType *const CbFun)
{
    if (RTC_INT_ALL <= IntId)
    {
        /* Do nothing */
    }
    else
    {
        Rtc_IsrCb[IntId] = CbFun;
    }
}

/**
 * @brief      RTC init function
 *
 * @param[in]  none
 *
 * @return     none
 *
 * @note       The init function is used to prevent other resets (except POR and LVD) from failing
 *             to reset the RTC lock state. For safety reasons, the init function should be placed
 *             at the front of all RTC configurations.
 *
 */
void Rtc_Init(void)
{
    /* Lock RTC registers*/
    Rtc_LockRegAccess(TRUE);
}
/** @} end of group Rtc_Public_FunctionDefinition */

/** @} end of group RTC */

/** @} end of group Z20K148MS_Peripheral_Driver */
