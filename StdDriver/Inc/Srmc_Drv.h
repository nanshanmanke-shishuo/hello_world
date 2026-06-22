/**************************************************************************************************/
/**
 * @file      : Srmc_Drv.h
 * @brief     : SRMC module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SRMC_DRV_H
#define SRMC_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SRMC
 *  @{
 */

/** @defgroup Srmc_Public_MacroDefinition
 *  @{
 */
#if (defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS))
    #define SRMC_DRV_WAKEUP_PIN_NUM (21U)
#else
    #define SRMC_DRV_WAKEUP_PIN_NUM (17U)
#endif
/** @} end of group Srmc_Public_MacroDefinition */

/** @defgroup Srmc_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief SRMC reset cause type definition
 */
typedef enum
{
    SRMC_RESET_TYPE_WAKEUP = 0x00000001U,    /*!< SRMC RESET by Standby wakeup detected */
    SRMC_RESET_TYPE_LVD = 0x00000002U,       /*!< SRMC RESET by Low Voltage detected */
    SRMC_RESET_TYPE_LOC = 0x00000004U,       /*!< SRMC RESET by Loss of External Clock */
    SRMC_RESET_TYPE_LOL = 0x00000008U,       /*!< SRMC RESET by Loss of Lock  */
    SRMC_RESET_TYPE_OOT = 0x00000010U,       /*!< SRMC RESET by system clock divider timeout */
    SRMC_RESET_TYPE_WDOG = 0x00000020U,      /*!< SRMC RESET by Watchdog Timer Timing Out */
    SRMC_RESET_TYPE_PIN = 0x00000040U,       /*!< SRMC RESET by an Active_low Level on
                                                  the External RESET Pin */
    SRMC_RESET_TYPE_POR = 0x00000080U,       /*!< SRMC RESET by Power-on Detection Logic */
    SRMC_RESET_TYPE_LOCKUP = 0x00000200U,    /*!< SRMC RESET by ARM Core indication of
                                                  a LOCKUP event */
    SRMC_RESET_TYPE_SW = 0x00000400U,        /*!< SRMC RESET by Software Setting of
                                                  SYSRESETREQ bit */
    SRMC_RESET_TYPE_ADM_AP = 0x00000800U,    /*!< SRMC RESET by Host Debugger System Setting
                                                  in the MDM-AP Control Register */
    SRMC_RESET_TYPE_SERU_COLD = 0x00001000U, /*!< SRMC RESET by SERU Cold Reset Request */
    SRMC_RESET_TYPE_SERU_SYS = 0x00002000U,  /*!< SRMC RESET by SERU System Reset Request */
    SRMC_RESET_TYPE_SACKERR = 0x00008000U,   /*!< SRMC RESET by Fail to ACK attempt
                                                  to Enter Stop Mode */
    SRMC_RESET_TYPE_SLVW = 0x00010000U,      /*!< SRMC RESET by Low Voltage Warning */
    SRMC_RESET_TYPE_ALL = 0x0001BEFFU
} Srmc_ResetCauseType;

/**
 *  @brief SRMC reset Pin Filter definition
 */
typedef enum
{
    SRMC_RESET_PIN_DISABLE_FILTER = 0U,   /*!< SRMC RESET Pin filter disabled  */
    SRMC_RESET_PIN_BUS_CLOCK_FILTER = 1U, /*!< SRMC RESET Pin bus clock filter */
    SRMC_RESET_PIN_LPO_CLOCK_FILTER = 2U  /*!< SRMC RESET Pin lpo clock filter */
} Srmc_ResetPinFilterType;

/**
 *  @brief SRMC Interrupt type definition
 */
typedef enum
{
    SRMC_INT_TYPE_LOC = 0x00000004U,       /*!< SRMC interrupt: loss of clock */
    SRMC_INT_TYPE_LOL = 0x00000008U,       /*!< SRMC interrupt: PLL loss of lock */
    SRMC_INT_TYPE_OOT = 0x00000010U,       /*!< SRMC interrupt: system clock divider timeout */
    SRMC_INT_TYPE_WDOG = 0x00000020U,      /*!< SRMC interrupt: wdog */
    SRMC_INT_TYPE_PIN = 0x00000040U,       /*!< SRMC interrupt: pin */
    SRMC_INT_TYPE_LOCKUP = 0x00000200U,    /*!< SRMC interrupt: lockup */
    SRMC_INT_TYPE_SW = 0x00000400U,        /*!< SRMC interrupt: software triggered */
    SRMC_INT_TYPE_SERU_COLD = 0x00001000U, /*!< SRMC interrupt: SERU Cold Reset Request */
    SRMC_INT_TYPE_SERU_SYS = 0x00002000U,  /*!< SRMC interrupt: SERU System Reset Request */
    SRMC_INT_TYPE_SACKERR = 0x00008000U,   /*!< SRMC interrupt: stop mode acknowledge error */
    SRMC_INT_TYPE_ALL = 0x0000B67CU        /*!< SRMC all interrupts mask */
} Srmc_IntType;

/**
 *  @brief SRMC delay type definition
 */
typedef enum
{
    SRMC_DELAY_8_LPO_CYCLES = 0U,   /*!< SRMC delay 8 lpo cycles */
    SRMC_DELAY_32_LPO_CYCLES = 1U,  /*!< SRMC delay 32 lpo cycles */
    SRMC_DELAY_128_LPO_CYCLES = 2U, /*!< SRMC delay 128 lpo cycles */
    SRMC_DELAY_512_LPO_CYCLES = 3U  /*!< SRMC delay 512 lpo cycles */
} Srmc_DelayType;

/**
 *  @brief SRMC powermode type definition
 */
typedef enum
{
    SRMC_POWERMODE_RUN = 1U,    /*!< SRMC run mode */
    SRMC_POWERMODE_WAIT = 2U,   /*!< SRMC wait mode */
    SRMC_POWERMODE_STOP = 4U,   /*!< SRMC stop mode */
    SRMC_POWERMODE_STANDBY = 8U /*!< SRMC standby mode */
} Srmc_PowerModeType;

/**
 *  @brief SRMC low power mode aborted status type definition
 */
typedef enum
{
    SRMC_LOW_POWER_SUCCESS = 0U, /*!< SRMC enter low power mode: success */
    SRMC_LOW_POWER_ABORT = 1U    /*!< SRMC enter low power mode: aborted */
} Srmc_LowPowerModeStatusType;

/**
 *  @brief SRMC wakeup source type definition
 */
typedef enum
{
    SRMC_WUPSRC_PTD0 = 0x0U,   /*!< SRMC wakeup source: PTD0 pin */
    SRMC_WUPSRC_PTD1 = 0x1U,   /*!< SRMC wakeup source: PTD1 pin */
    SRMC_WUPSRC_PTA4 = 0x2U,   /*!< SRMC wakeup source: PTA4 pin */
    SRMC_WUPSRC_PTC4 = 0x4U,   /*!< SRMC wakeup source: PTC4 pin */
    SRMC_WUPSRC_PTC5 = 0x5U,   /*!< SRMC wakeup source: PTC5 pin */
    SRMC_WUPSRC_PTE0 = 0x6U,   /*!< SRMC wakeup source: PTE0 pin */
    SRMC_WUPSRC_PTE1 = 0x7U,   /*!< SRMC wakeup source: PTE1 pin */
    SRMC_WUPSRC_PTE11 = 0x8U,  /*!< SRMC wakeup source: PTE11 pin */
    SRMC_WUPSRC_PTE13 = 0x9U,  /*!< SRMC wakeup source: PTE13 pin */
    SRMC_WUPSRC_PTE15 = 0xAU,  /*!< SRMC wakeup source: PTE15 pin */
    SRMC_WUPSRC_PTE16 = 0xBU,  /*!< SRMC wakeup source: PTE16 pin */
    SRMC_WUPSRC_PTA8 = 0xCU,   /*!< SRMC wakeup source: PTA8 pin */
    SRMC_WUPSRC_PTA9 = 0xDU,   /*!< SRMC wakeup source: PTA9 pin */
    SRMC_WUPSRC_PTA10 = 0xEU,  /*!< SRMC wakeup source: PTA10 pin */
    SRMC_WUPSRC_PTA11 = 0xFU,  /*!< SRMC wakeup source: PTA11 pin */
    SRMC_WUPSRC_PTA12 = 0x10U, /*!< SRMC wakeup source: PTA12 pin */
    SRMC_WUPSRC_PTA13 = 0x11U, /*!< SRMC wakeup source: PTA13 pin */
#if (17U < SRMC_DRV_WAKEUP_PIN_NUM)
    SRMC_WUPSRC_PTA25 = 0x12U, /*!< SRMC wakeup source: PTA25 pin */
    SRMC_WUPSRC_PTE23 = 0x13U, /*!< SRMC wakeup source: PTE23 pin */
    SRMC_WUPSRC_PTE24 = 0x14U, /*!< SRMC wakeup source: PTE24 pin */
    SRMC_WUPSRC_PTE25 = 0x15U, /*!< SRMC wakeup source: PTE25 pin */
#endif
    SRMC_WUPSRC_PMU = 0x16U,   /*!< SRMC wakeup source: PMU */
    SRMC_WUPSRC_RTC = 0x17U    /*!< SRMC wakeup source: RTC */
} Srmc_WakeupSourceType;

/**
 *  @brief SRMC wakeup source polarity type definition
 */
typedef enum
{
    SRMC_WUPPL_LOW = 0x0U, /*!< SRMC wakeup source polarity: active low */
    SRMC_WUPPL_HIGH = 0x1U /*!< SRMC wakeup source polarity: active high */
} Srmc_WakePolarityType;

/** @} end of group Srmc_Public_TypeDefinition*/

/** @defgroup Srmc_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Srmc_Global_VariableDeclaration */

/** @defgroup Srmc_Public_FunctionDeclaration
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
void Srmc_CtrlCoreLockupReset(const Common_ControlStateType Cmd);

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
                             const Srmc_WakePolarityType Polarity);

/**
 * @brief      SRMC wakeup source function enable/disable.
 *
 * @param[in]  Source: wakeup source select.
 * @param[in]  Cmd: enable/disable.
 *
 * @return     none
 *
 */
void Srmc_CtrlWakeupSource(const Srmc_WakeupSourceType Source, const Common_ControlStateType Cmd);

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
Common_FlagStatusType Srmc_GetWakeupSourceStatus(const Srmc_WakeupSourceType Source);

/**
 * @brief      SRMC clear wakeup source status, indicating corresponding wakeup
 *             source waked up system.
 *
 * @param[in]  Source: wakeup source select.
 *
 * @return     none
 *
 */
void Srmc_ClearWakeupSourceStatus(const Srmc_WakeupSourceType Source);

/**
 * @brief      Configure reset pin filter bus clock width,
 *             actual reset pin bus clock filter width cycle = clkCycles + 1
 *
 * @param[in]  ClkCycles: cycle number, range from 0 to 31.
 *
 * @return     none
 *
 */
void Srmc_ConfigBusClockResetPinFilter(const uint16 ClkCycles);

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
void Srmc_ConfigStopModeResetPinFilter(const Srmc_ResetPinFilterType FilterType);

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
void Srmc_ConfigRunAndWaitModeResetPinFilter(const Srmc_ResetPinFilterType FilterType);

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
Common_FlagStatusType Srmc_GetSystemResetStatus(const Srmc_ResetCauseType ResetCauseType);

/**
 * @brief      Clear the status that if the pointed reset type.
 *
 * @param[in]  ResetCauseType: reset cause type.
 * @note       ResetCauseType = SRMC_RESET_TYPE_ALL means clear all the interrupt flags.
 *
 * @return     none
 *
 */
void Srmc_ClearSystemResetStatus(const Srmc_ResetCauseType ResetCauseType);

/**
 * @brief      Get the system reset type which caused the latest reset.
 *
 * @param[in]  none
 *
 * @return     uint32: reset cause type: one bit, one cause.
 *             Details could be checked in Srmc_ResetCauseType type.
 *
 */
uint32 Srmc_GetSystemResetCause(void);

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
void Srmc_SetIntMask(const Srmc_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Configure max reset delay time.
 *
 * @param[in]  DaleyType: delay cycle type.
 *
 * @return     none
 *
 */
void Srmc_ConfigMaxResetDelayTime(const Srmc_DelayType DaleyType);

/**
 * @brief      Configure standby mode entry allowed or not.
 *
 * @param[in]  Cmd: control Cmd.
 *
 * @return     none
 *
 */
void Srmc_CtrlStandbyMode(const Common_ControlStateType Cmd);

/**
 * @brief      Set system enter wait mode.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Srmc_EnterWaitMode(void);

/**
 * @brief      Set system enter stop mode(deep sleep mode).
 *
 * @param[in]  AckTimeout: low power mode acknowledge time out.
 * @note       setting ackTimeout to 0 means the low power sequence will wait forever.
 *
 * @return     none
 *
 */
void Srmc_EnterStopMode(const uint16 AckTimeout);

/**
 * @brief      Set system enter standby mode.
 *
 * @param[in]  AckTimeout: low power mode acknowledge time out.
 * @note       setting ackTimeout to 0 means the low power sequence will wait forever.
 *
 * @return     none
 *
 */
void Srmc_EnterStandbyMode(const uint16 AckTimeout);

/**
 * @brief      Get current power mode.
 *
 * @param[in]  none
 *
 * @return     Srmc_PowerModeType: current power mode
 *
 */
Srmc_PowerModeType Srmc_GetCurrentPowerMode(void);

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
Srmc_LowPowerModeStatusType Srmc_GetLowPowerAbortedStatus(void);

/**
 * @brief      Install callback function.
 *
 * @param[in]  CallbackFunc: callback function pointer.
 *
 * @return     none
 *
 */
void Srmc_InstallCallBackFunc(Isr_CbFuncType *const CallbackFunc);

/** @} end of group Srmc_Public_FunctionDeclaration */

/** @} end of group SRMC */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* SRMC_DRV_H */
