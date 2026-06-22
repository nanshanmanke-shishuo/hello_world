/**************************************************************************************************/
/**
 * @file      : Srmc_Drv.c
 * @brief     : SRMC module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Srmc_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SRMC
 *  @{
 */

/** @defgroup Srmc_Private_MacroDefinition
 *  @{
 */

#define SRMC_MASK_GIE_BIT (0x80UL) /* Global Interrupt Enable Bit Position in SRIE */
#define SRMC_MASK_SRC_POLARITY_START                                                               \
    (0x10000UL) /* The source polarity start bit mask in SRMC_DSMWUPC1/2 */
#define SRMC_MASK_SRC_EN_START     (0x1UL) /* The source enable start bit mask in SRMC_DSMWUPC1/2 */
#define SRMC_MASK_SRC_STATUS_START (0x1UL) /* The source enable start bit mask in SRMC_DSMWUPS */
#define SRMC_MASK_CLOCK_CYCLE      (0x1FUL) /* The mask for configuration of clock cycles */
#define SRMC_MASK_STOP_FILTER      (0x1UL)  /* The mask for stop mode pin filter configuration */
#define SRMC_MASK_ENTER_STOP       (2U)     /* Configure stop mode in SRMC_PMCTRL[DSMC] */
#define SRMC_MASK_ENTER_STANDBY    (3U)     /* Configure standby mode in SRMC_PMCTRL[DSMC] */
#define SRMC_MASK_LEFT_SHIFT       (0x1FU)  /* The mask to limit the left shift value */
#define SRMC_MASK_ONLY_SHIFT       (0xFU)   /* The right shift value for SRMC_DSMWUPC2 */
#define SRMC_SHIFT_RIGHT_STOP_FILTER                                                               \
    (1U) /* The right shift for stop mode pin filter configuration */

/** @} end of group Srmc_Private_MacroDefinition*/

/** @defgroup Srmc_Private_TypeDefinition
 *  @{
 */

/** @} end of group Srmc_Private_TypeDefinition */

/** @defgroup Srmc_Global_VariableDefinition
 *  @{
 */

/** @} end of group Srmc_Global_VariableDefinition */

/** @defgroup Srmc_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief SRMC Register address array
 */
static Reg_Srmc_BfType *const Srmc_RegBfPtr = (Reg_Srmc_BfType *)SRMC_BASE_ADDR; /* SRMC Register */
static Reg_Srmc_WType *const Srmc_RegWPtr = (Reg_Srmc_WType *)SRMC_BASE_ADDR; /*SRMC Word Register*/
static Z20_SCBType *const    Core_ScbRegPtr = (Z20_SCBType *)Z20_SCB_BASE;    /* Core SCB Register*/

/**
 *  @brief Srmc ISR callback function pointer
 */
static Isr_CbFuncType *Srmc_IsrCbFunc = NULL_PTR;

/** @} end of group Srmc_Private_VariableDefinition */

/** @defgroup Srmc_Private_FunctionDeclaration
 *  @{
 */

/** @} end of group Srmc_Private_FunctionDeclaration */

/** @defgroup Srmc_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief  SRMC interrupt handler.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Srmc_DriverIrqHandler(void)
{
    if (Srmc_IsrCbFunc != NULL_PTR)
    {
        Srmc_IsrCbFunc();
    }
    else
    {
        /* Do nothing */
    }
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Private_FunctionDefinition */

/** @defgroup Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Configure core lockup reset enable/disable.
 *
 * @param[in]  Cmd: select command from COMMON_DISABLE, COMMON_ENABLE.
 *
 * @return     none
 *
 */
void Srmc_CtrlCoreLockupReset(const Common_ControlStateType Cmd)
{
    Srmc_RegBfPtr->SRMC_CTRL.LOCKUP_RST_EN = (uint32)Cmd;
}

/**
 * @brief      SRMC wakeup source polarity config.
 *
 * @param[in]  Source: wakeup source select.
 * @param[in]  Polarity: active polarity.
 *
 * @return     none
 *
 */
void Srmc_ConfigWakeupSource(const Srmc_WakeupSourceType Source,
                             const Srmc_WakePolarityType Polarity)
{
    const uint32 LeftShift = ((uint32)Source & SRMC_MASK_ONLY_SHIFT);

    if (Source <= SRMC_WUPSRC_PTA11)
    {
        if (SRMC_WUPPL_LOW == Polarity)
        {
            Srmc_RegWPtr->SRMC_DSMWUPC1 &= ~(SRMC_MASK_SRC_POLARITY_START << LeftShift);
        }
        else
        {
            Srmc_RegWPtr->SRMC_DSMWUPC1 |= (SRMC_MASK_SRC_POLARITY_START << LeftShift);
        }
    }
    else if (Source < SRMC_WUPSRC_PMU)
    {
        if (SRMC_WUPPL_LOW == Polarity)
        {
            Srmc_RegWPtr->SRMC_DSMWUPC2 &= ~(SRMC_MASK_SRC_POLARITY_START << LeftShift);
        }
        else
        {
            Srmc_RegWPtr->SRMC_DSMWUPC2 |= (SRMC_MASK_SRC_POLARITY_START << LeftShift);
        }
    }
    else
    {
        /* Nothing to do */
    }
}

/**
 * @brief      SRMC wakeup source function enable/disable.
 *
 * @param[in]  Source: wakeup source select.
 * @param[in]  Cmd: enable/disable.
 *
 * @return     none
 *
 */
void Srmc_CtrlWakeupSource(const Srmc_WakeupSourceType Source, const Common_ControlStateType Cmd)
{
    const uint32 LeftShift = ((uint32)Source & SRMC_MASK_ONLY_SHIFT);

    if (Source <= SRMC_WUPSRC_PTA11)
    {
        if (COMMON_DISABLE == Cmd)
        {
            Srmc_RegWPtr->SRMC_DSMWUPC1 &= ~(SRMC_MASK_SRC_EN_START << LeftShift);
        }
        else
        {
            Srmc_RegWPtr->SRMC_DSMWUPC1 |= (SRMC_MASK_SRC_EN_START << LeftShift);
        }
    }
    else
    {
        if (COMMON_DISABLE == Cmd)
        {
            Srmc_RegWPtr->SRMC_DSMWUPC2 &= ~(SRMC_MASK_SRC_EN_START << LeftShift);
        }
        else
        {
            Srmc_RegWPtr->SRMC_DSMWUPC2 |= (SRMC_MASK_SRC_EN_START << LeftShift);
        }
    }
}

/**
 * @brief      SRMC get wakeup source status, indicating corresponding wakeup
 *             source waked up system.
 *
 * @param[in]  Source: wakeup source select.
 *
 * @return     Common_FlagStatusType: source status
 * @retval     COMMON_SET: selected source caused a reset
 * @retval     COMMON_RESET: selected source haven't caused a reset
 *
 */
Common_FlagStatusType Srmc_GetWakeupSourceStatus(const Srmc_WakeupSourceType Source)
{
    const uint32          LeftShift = ((uint32)Source & SRMC_MASK_LEFT_SHIFT);
    Common_FlagStatusType RegStatus;

    if (0UL == (Srmc_RegWPtr->SRMC_DSMWUPS & (SRMC_MASK_SRC_STATUS_START << LeftShift)))
    {
        RegStatus = COMMON_RESET;
    }
    else
    {
        RegStatus = COMMON_SET;
    }

    return RegStatus;
}

/**
 * @brief      SRMC clear wakeup source status, indicating corresponding wakeup
 *             source waked up system.
 *
 * @param[in]  Source: wakeup source select.
 *
 * @return     none
 *
 */
void Srmc_ClearWakeupSourceStatus(const Srmc_WakeupSourceType Source)
{
    const uint32 LeftShift = ((uint32)Source & SRMC_MASK_LEFT_SHIFT);

    Srmc_RegWPtr->SRMC_DSMWUPS = (SRMC_MASK_SRC_STATUS_START << LeftShift);
}

/**
 * @brief      Configure reset pin filter bus clock width,
 *             actual reset pin bus clock filter width cycle = clkCycles + 1
 *
 * @param[in]  ClkCycles: cycle number, range from 0 to 31.
 *
 * @return     none
 *
 */
void Srmc_ConfigBusClockResetPinFilter(const uint16 ClkCycles)
{
    Srmc_RegBfPtr->SRMC_CTRL.RSTFLTSEL = (uint32)ClkCycles & SRMC_MASK_CLOCK_CYCLE;
}

/**
 * @brief      Configure how reset pin filter is enabled in stop mode.
 *
 * @param[in]  FilterType: only two type used in stop mode.
 *                       - SRMC_RESET_PIN_DISABLE_FILTER
 *                       - SRMC_RESET_PIN_LPO_CLOCK_FILTER
 * @note       FilterType = SRMC_RESET_PIN_BUS_CLOCK_FILTER is invalid.
 *
 * @return     none
 *
 */
void Srmc_ConfigStopModeResetPinFilter(const Srmc_ResetPinFilterType FilterType)
{
    /* Configure the filter type.
     * Right shift of FilterType is for correct configuration value. */
    Srmc_RegBfPtr->SRMC_CTRL.RSTFLTSS =
        ((uint32)FilterType >> SRMC_SHIFT_RIGHT_STOP_FILTER) & SRMC_MASK_STOP_FILTER;
}

/**
 * @brief      Configure how reset pin filter is enabled in run and wait mode.
 *
 * @param[in]  FilterType: three type used in run and wait mode, as below.
 *                       - SRMC_RESET_PIN_DISABLE_FILTER
 *                       - SRMC_RESET_PIN_BUS_CLOCK_FILTER
 *                       - SRMC_RESET_PIN_LPO_CLOCK_FILTER
 *
 * @return     none
 *
 */
void Srmc_ConfigRunAndWaitModeResetPinFilter(const Srmc_ResetPinFilterType FilterType)
{
    /* Configure the filter type */
    Srmc_RegBfPtr->SRMC_CTRL.RSTFLTSRW = (uint32)FilterType;
}

/**
 * @brief      Get the status that if the pointed reset type is the system
 *             reset cause.
 *
 * @param[in]  ResetCauseType: reset cause type.
 * @note       ResetCauseType = SRMC_RESET_TYPE_ALL means checking whether one of the reset type
 *             caused a reset.
 *
 * @return     Common_FlagStatusType: reset status
 * @retval     COMMON_SET: selected reset type caused a reset
 * @retval     COMMON_RESET: selected reset type haven't caused a reset
 *
 */
Common_FlagStatusType Srmc_GetSystemResetStatus(const Srmc_ResetCauseType ResetCauseType)
{
    Common_FlagStatusType Status;

    if (0UL != ((uint32)Srmc_RegWPtr->SRMC_SSRS & (uint32)ResetCauseType))
    {
        Status = COMMON_SET;
    }
    else
    {
        Status = COMMON_RESET;
    }

    return Status;
}

/**
 * @brief      Clear the status that if the pointed reset type.
 *
 * @param[in]  ResetCauseType: reset cause type.
 * @note       ResetCauseType = SRMC_RESET_TYPE_ALL means clear all the interrupt flags.
 *
 * @return     none
 *
 */
void Srmc_ClearSystemResetStatus(const Srmc_ResetCauseType ResetCauseType)
{
    Srmc_RegWPtr->SRMC_SSRS = (uint32)ResetCauseType;
}

/**
 * @brief      Get the system reset type which caused the latest reset.
 *
 * @param[in]  none
 *
 * @return     uint32: reset cause type: one bit, one cause.
 *             Details could be checked in Srmc_ResetCauseType type.
 *
 */
uint32 Srmc_GetSystemResetCause(void)
{
    uint32 ResetCause;

    ResetCause = Srmc_RegWPtr->SRMC_SRS & (uint32)SRMC_RESET_TYPE_ALL;

    return ResetCause;
}

/**
 * @brief      Unmask/Mask pointed interrupt.
 *
 * @param[in]  IntType: SRMC interrupt source.
 * @note       IntType = SRMC_INT_TYPE_ALL means select all interrupts.
 * @param[in]  IntMask: COMMON_UNMASK or COMMON_MASK.
 *
 * @return     none
 *
 */
void Srmc_SetIntMask(const Srmc_IntType IntType, const Common_IntMaskType IntMask)
{
    if (COMMON_UNMASK == IntMask)
    {
        Srmc_RegWPtr->SRMC_SRIE |= ((uint32)IntType) | SRMC_MASK_GIE_BIT;
    }
    else
    {
        Srmc_RegWPtr->SRMC_SRIE &= (~((uint32)IntType));
        if (0U == (Srmc_RegWPtr->SRMC_SRIE & (uint32)SRMC_INT_TYPE_ALL))
        {
            Srmc_RegWPtr->SRMC_SRIE &= ~SRMC_MASK_GIE_BIT;
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      Configure max reset delay time.
 *
 * @param[in]  DaleyType: delay cycle type.
 *
 * @return     none
 *
 */
void Srmc_ConfigMaxResetDelayTime(const Srmc_DelayType DaleyType)
{
    Srmc_RegBfPtr->SRMC_SRIE.DELAY = (uint32)DaleyType;
}

/**
 * @brief      Configure standby mode entry allowed or not.
 *
 * @param[in]  Cmd: control Cmd.
 *
 * @return     none
 *
 */
void Srmc_CtrlStandbyMode(const Common_ControlStateType Cmd)
{
    Srmc_RegBfPtr->SRMC_PMPROT.APD = (uint32)Cmd;
}

/**
 * @brief      Set system enter wait mode.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Srmc_EnterWaitMode(void)
{
    /* Configure wait mode */
    Core_ScbRegPtr->SCR &= (~SCB_SCR_SLEEPDEEP_MASK);

    Common_Wfi();
}

/**
 * @brief      Set system enter stop mode(deep sleep mode).
 *
 * @param[in]  AckTimeout: low power mode acknowledge time out.
 * @note       setting ackTimeout to 0 means the low power sequence will wait forever.
 *
 * @return     none
 *
 */
void Srmc_EnterStopMode(const uint16 AckTimeout)
{
    Srmc_RegBfPtr->SRMC_PMCTRL.DSMACKTMO = AckTimeout;

    /* Configure stop mode */
    Srmc_RegBfPtr->SRMC_PMCTRL.DSMC = SRMC_MASK_ENTER_STOP;
    Core_ScbRegPtr->SCR |= SCB_SCR_SLEEPDEEP_MASK;

    Common_Wfi();
}

/**
 * @brief      Set system enter standby mode.
 *
 * @param[in]  AckTimeout: low power mode acknowledge time out.
 * @note       setting ackTimeout to 0 means the low power sequence will wait forever.
 *
 * @return     none
 *
 */
void Srmc_EnterStandbyMode(const uint16 AckTimeout)
{
    Srmc_RegBfPtr->SRMC_PMCTRL.DSMACKTMO = AckTimeout;

    /* Configure standby mode */
    Srmc_RegBfPtr->SRMC_PMCTRL.DSMC = SRMC_MASK_ENTER_STANDBY;

    Core_ScbRegPtr->SCR |= SCB_SCR_SLEEPDEEP_MASK;

    Common_Wfi();
}

/**
 * @brief      Get current power mode.
 *
 * @param[in]  none
 *
 * @return     Srmc_PowerModeType: current power mode
 *
 */
Srmc_PowerModeType Srmc_GetCurrentPowerMode(void)
{
    const uint32 RetPowerMode = (uint8)Srmc_RegBfPtr->SRMC_PMSTAT.PMSTAT;
    return (Srmc_PowerModeType)RetPowerMode;
}

/**
 * @brief      Get previous low power mode entry status.
 *
 * @param[in]  none
 *
 * @return     Srmc_LowPowerModeStatusType: low power entry status
 * @retval     SRMC_LOW_POWER_SUCCESS: successfully entered low power mode
 * @retval     SRMC_LOW_POWER_ABORT: aborted while entering low power mode
 *
 */
Srmc_LowPowerModeStatusType Srmc_GetLowPowerAbortedStatus(void)
{
    const uint32 StopAborted = Srmc_RegBfPtr->SRMC_PMSTAT.DSMABORT;
    return (Srmc_LowPowerModeStatusType)StopAborted;
}

/**
 * @brief      Install callback function.
 *
 * @param[in]  CallbackFunc: callback function pointer.
 *
 * @return     none
 *
 */
void Srmc_InstallCallBackFunc(Isr_CbFuncType *const CallbackFunc)
{
    Srmc_IsrCbFunc = CallbackFunc;
}

/** @} end of group Srmc_Public_FunctionDefinition */

/** @} end of group SRMC */

/** @} end of group Z20K148MS_Peripheral_Driver */
