/**************************************************************************************************/
/**
 * @file      : Pmu_Drv.h
 * @brief     : Pmu module driver header file.
 *              - Platform: Z20M148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef PMU_DRV_H
#define PMU_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PMU
 *  @{
 */

/** @defgroup Pmu_Public_MacroDefinition
 *  @{
 */

/** @} end of Pmu_Public_MacroDefinition */

/** @defgroup Pmu_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief PMU voltage of LVD and LVW type definition
 */
typedef enum
{
    PMU_VDD_LVD_LP = 0U, /*!< PMU VDD 5V LVD(detecting) detect enable/disable under low power mode*/
    PMU_VDD_LVD_ACT = 1U,  /*!< PMU VDD 5V LVD(detecting) detect enable/disable under active mode*/
    PMU_VDD_LVD_RE = 3U,   /*!< PMU VDD 5V LVD(detecting) reset enable/disable*/
    PMU_VDD_LVW = 4U,      /*!< PMU VDD 5V LVW(warning) detect control*/
    PMU_ADC_BUF1V_EN = 9U, /*!< PMU ADC Reference 1V with buffer control */
    PMU_TS = 10U,          /*!< PMU thermal sensor enable/disable control */
    PMU_VDD_LVW_RE = 11U,  /*!< PMU VDD 5V LVW(warning) reset enable/disable */
    PMU_STANDBY_WKUP_TO_EN = 18U, /*!< PMU standby wakeup timeout enable/disable */
    PMU_STANDBY_WDOG_TO_EN = 19U  /*!< PMU standby watchdog timeout enable/disable */
} Pmu_CtrlType;

/**
 *  @brief PMU abnormal event type definition
 */
typedef enum
{
    PMU_BODF_VDD = 8U,         /*!< PMU VDD 5V BOD(Brown-Out Detect) event */
    PMU_STANDBY_TO_FLAG = 17U, /*!< PMU standby timeout event */
    PMU_TMR_ALARM_FLAG = 20U   /*!< PMU TMR alarm event */
} Pmu_AbnormalEventType;

/**
 *  @brief PMU LDO type definition
 */
typedef enum
{
    PMU_LDO_CORE = 0U, /*!< PMU LDO-core  type*/
    PMU_LDO_ANA = 1U,  /*!< PMU LDO-ana type*/
    PMU_LDO_AOA = 2U   /*!< PMU LDO-aoa type*/
} Pmu_LdoType;

/**
 *  @brief PMU int type definition
 */
typedef enum
{
    PMU_VDD_LVW_INT = 0U, /*!< PMU VDD 5V LVW INT*/
    PMU_VDD_LVD_INT = 1U, /*!< PMU VDD 5V LVD INT*/
    PMU_INT_ALL = 2U
} Pmu_IntType;

/** @} end of group Pmu_Public_TypeDefinition  */

/** @defgroup Pmu_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Pmu_Global_VariableDeclaration */

/** @defgroup Pmu_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      Initializing the PMU module means locking the global lock corresponding to the PMU
 *             module.
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The init function is used to prevent other resets (except POR and LVD) from failing
 *             to reset the PMU lock state. For safety reasons, the init function should be placed
 *             at the front of all PMU configurations.
 *
 */
void Pmu_Init(void);

/**
 * @brief      Get LPO Clock Ready Status.
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: LPO clock is not ready.
 * @retval     COMMON_SET: LPO clock is ready.
 *
 */
Common_FlagStatusType Pmu_GetLpoClockReadyStatus(void);

/**
 * @brief      Clear Isolation status
 *
 * @param[in]  none
 *
 * @return     none
 *
 * @note       If there are some pin retention requirements,
 *             the IO must be reconfigured before clearing this bit.
 *
 */
void Pmu_ClearIsoStatus(void);

/**
 * @brief      Enable/Disable PMU Relevant Voltage's Function
 *
 * @param[in]  CtrlType: Select the PMU Control type defined in Pmu_CtrlType
 * @param[in]  Cmd:      Enable or Disable
 *
 * @return     none
 *
 * @note       If enabling VDD5V LVD detect under low power mode, PMU_CSR.VDD_LVD_ACT_EN must be set
 *             to 1.
 *
 */
void Pmu_Ctrl(const Pmu_CtrlType CtrlType, const Common_ControlStateType Cmd);

/**
 * @brief      Get abnormal event status
 *
 * @param[in]  Pmu_AbnormalEventType: Select abnormal event type defined in Pmu_AbnormalEventType
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: flag bit is reset.
 * @retval     COMMON_SET: flag bit is set.
 *
 */
Common_FlagStatusType Pmu_GetAbnormalEventStatus(const Pmu_AbnormalEventType AbnormalEvent);

/**
 * @brief      Clear abnormal event flag
 *
 * @param[in]  Pmu_AbnormalEventType: Select abnormal event type defined in Pmu_AbnormalEventType
 *
 * @return     None
 *
 */
void Pmu_ClearAbnormalEventFlag(const Pmu_AbnormalEventType AbnormalEvent);

/**
 * @brief      Pmu get interrupt status
 *
 * @param[in]  IntType: Select the interrupt type
 *                      PMU_INT_ALL as a parameter input in the API have no effect.
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: flag bit is reset.
 * @retval     COMMON_SET: flag bit is set.
 *
 */
Common_FlagStatusType Pmu_GetIntStatus(const Pmu_IntType IntType);

/**
 * @brief      Clear the Relevant Interrupt Status
 *
 * @param[in]  IntType: Select the interrupt type
 *
 * @return     none
 *
 * @note       Select PMU_INT_ALL to clear all interrupt status.
 *
 */
void Pmu_ClearInt(const Pmu_IntType IntType);

/**
 * @brief      Enable/Disable PMU LDO low drive strength Function under stop mode
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLowDriveStrengthEnCtrlInStopMode(const Pmu_LdoType             LdoType,
                                             const Common_ControlStateType Cmd);

/**
 * @brief      Get PMU LDO related LVD status
 *
 * @param[in]  LdoType: Select the LDO type
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: flag bit is reset.
 * @retval     COMMON_SET: flag bit is set.
 *
 */
Common_FlagStatusType Pmu_GetLdoLvdStatus(const Pmu_LdoType LdoType);

/**
 * @brief      Clear PMU LDO related LVD status
 *
 * @param[in]  LdoType: Select the LDO type
 *
 * @return     none
 *
 */
void Pmu_ClearLdoLvd(const Pmu_LdoType LdoType);

/**
 * @brief      Enable/Disable PMU Reset when LDO LVD detected Function
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLvdResetEnCtrl(const Pmu_LdoType LdoType, const Common_ControlStateType Cmd);

/**
 * @brief      Enable/Disable PMU LDO LVD under active mode
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLvdEnCtrlInActive(const Pmu_LdoType LdoType, const Common_ControlStateType Cmd);

/**
 * @brief      Enable/Disable PMU LDO LVD under Low Power mode
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLvdEnCtrlInLowPower(const Pmu_LdoType LdoType, const Common_ControlStateType Cmd);

/**
 * @brief      Configure standby timeout value
 *
 * @param[in]  TimeoutValue: Standby timeout value
 *
 * @return     none
 *
 * @note       1.The reference of STANDBY timeout counter is LPO64K.
 *             2.If TimeoutValue is 0, the function will not perform any operations.
 *
 */
void Pmu_ConfigStandbyTimeoutValue(const uint32 TimeoutValue);

/**
 * @brief      Mask/Unmask the Relevant Interrupt Function
 *
 * @param[in]  IntType: Select the interrupt type
 * @param[in]  IntMask: UNMASK or MASK
 *
 * @return     none
 *
 * @note       Select PMU_INT_ALL to unmask or mask all interrupt status.
 *
 */
void Pmu_IntMask(const Pmu_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Install call back function
 *
 * @param[in]  IntType: select the interrupt type
 * @param[in]  CallbackFun:   pointer to callback function
 *
 * @return     none
 *
 * @note       PMU_INT_ALL as a parameter input in the API have no effect.
 *
 */
void Pmu_InstallCallBackFunc(const Pmu_IntType IntType, Isr_CbFuncType *const CallbackFun);

/** @} end of group Pmu_Public_FunctionDeclaration */

/** @} end of group PMU */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* PMU_DRV_H */
