/**************************************************************************************************/
/**
 * @file      : Cmu_Drv.h
 * @brief     : CMU module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef CMU_DRV_H
#define CMU_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CMU
 *  @{
 */

/** @defgroup Cmu_Public_MacroDefinition
 *  @{
 */

/** @} end of group Cmu_Public_MacroDefinition */

/** @defgroup Cmu_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief CMU ID type definition
 */
typedef enum
{
    CMU_ID_0 = 0U, /*!< CMU0: use FRO64M clock to monitor Bus clock */
    CMU_ID_1 = 1U, /*!< CMU1: use OSC clock to monitor FRO64M clock */
    CMU_ID_2 = 2U, /*!< CMU2: use OSC clock to monitor LPO32K clock */
    CMU_ID_3 = 3U  /*!< CMU3: use PLL PFD clock to monitor PLL POSTDIV clock */
} Cmu_IdType;

/**
 *  @brief CMU state type definition
 */
typedef enum
{
    CMU_STATE_UPDATABLE = 0U, /*!< CMU configuration can be updated */
    CMU_STATE_LOCKED    = 1U, /*!< CMU configuration is locked */
    CMU_STATE_RUNNING   = 2U  /*!< CMU monitor is running */
} Cmu_StateType;

/**
 *  @brief CMU measure complete status type definition
 */
typedef enum
{
    CMU_MEASURE_COMPLETED   = 0U, /*!< CMU measure completed */
    CMU_MEASURE_UNCOMPLETED = 1U  /*!< CMU measure uncompleted */
} Cmu_MeasureCompleteType;

/**
 *  @brief CMU interrupt type definition
 */
typedef enum
{
    CMU_INT_LOW  = 0U, /*!< CMU interrupt: frequency below low Threshold */
    CMU_INT_HIGH = 1U, /*!< CMU interrupt: frequency above high Threshold */
    CMU_INT_ALL  = 2U  /*!< CMU all interrupts */
} Cmu_IntType;

/**
 *  @brief CMU monitor mode config struct
 */
typedef struct
{
    Common_ControlStateType BelowLowIntEn;    /*!< Specifies if frequency Below Low Threshold
                                                   Interrupt is enabled/disabled. */
    Common_ControlStateType AboveHighIntEn;   /*!< Specifies if frequency above high Threshold
                                                   Interrupt is enabled/disabled. */
    Common_ControlStateType BelowLowResetEn;  /*!< Specifies if frequency Below Low Threshold
                                                   Reset is enabled/disabled. */
    Common_ControlStateType AboveHighResetEn; /*!< Specifies if frequency above high Threshold
                                                   Reset is enabled/disabled. */
    uint32 MonitorWindow;                     /*!< Specifies the monitor window */
    uint32 IntLowThreshold;                   /*!< Specifies the low threshold for interrupt */
    uint32 IntHighThreshold;                  /*!< Specifies the high threshold for interrupt */
    uint32 ResetLowThreshold;                 /*!< Specifies the low threshold for reset */
    uint32 ResetHighThreshold;                /*!< Specifies the high threshold for reset */
} Cmu_MonitorModeConfigType;

/** @} end of group Cmu_Public_TypeDefinition*/

/** @defgroup Cmu_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Cmu_Global_VariableDeclaration */

/** @defgroup Cmu_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Initializes the monitor mode of CMU peripheral.
 *
 * @param[in]  CmuId: select the CMU ID
 * @param[in]  MonitorConfig: points to the monitorMode configuration struct.
 *
 * @return     none
 *
 */
void Cmu_InitMonitorMode(const Cmu_IdType CmuId,
                         const Cmu_MonitorModeConfigType * const MonitorConfig);

/**
 * @brief      Initializes the measure mode of CMU peripheral.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  MonitorWin: the monitor window value.
 *
 * @return     none
 *
 */
void Cmu_InitMeasureMode(const Cmu_IdType CmuId, const uint32 MonitorWin);

/**
 * @brief      Enable the CMU.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     none
 *
 */
void Cmu_Enable(const Cmu_IdType CmuId);

/**
 * @brief      Disable the CMU.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     none
 *
 */
void Cmu_Disable(const Cmu_IdType CmuId);

/**
 * @brief      Start the measure mode.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     none
 *
 */
void Cmu_StartMeasure(const Cmu_IdType CmuId);

/**
 * @brief      Get the measure complete status.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     Cmu_MeasureCompleteType: measure status
 * @retval     CMU_MEASURE_COMPLETED: measure completed
 * @retval     CMU_MEASURE_UNCOMPLETED: measure uncompleted
 *
 */
Cmu_MeasureCompleteType Cmu_GetMeasureCompleteStatus(const Cmu_IdType CmuId);

/**
 * @brief      Read measure result when CMU is working in measure mode. User
 *             needs to make sure the measure is completed before calling this
 *             function, otherwise, the return value is incorrect.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     uint32: measure result
 *
 */
uint32 Cmu_ReadMeasureResult(const Cmu_IdType CmuId);

/**
 * @brief      Get the CMU state.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     Cmu_StateType: The CMU state
 * @retval     CMU_STATE_UPDATABLE: CMU configuration can be updated
 * @retval     CMU_STATE_LOCKED:    CMU configuration is locked
 * @retval     CMU_STATE_RUNNING:   CMU is running
 *
 */
Cmu_StateType Cmu_GetState(const Cmu_IdType CmuId);
/**
 * @brief      Mask/Unmask interrupt.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL means select both interrupts.
 * @param[in]  IntMask: MASK/UNMASK.
 *
 * @return     none
 *
 */
void Cmu_SetIntMask(const Cmu_IdType CmuId, const Cmu_IntType IntType,
                    const Common_IntMaskType IntMask);

/**
 * @brief      Clear the interrupt flag.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL means clear both interrupt flags.
 *
 * @return     none
 *
 */
void Cmu_ClearIntFlag(const Cmu_IdType CmuId, const Cmu_IntType IntType);

/**
 * @brief      Get interrupt status.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL means checking whether either interrupt flag is SET.
 *
 * @return     Common_IntStatusType: Interrupt flag status
 * @retval     SET: The interrupt flag is set
 * @retval     RESET: The interrupt flag is clear
 *
 */
Common_IntStatusType Cmu_GetIntStatus(const Cmu_IdType CmuId, const Cmu_IntType IntType);

/**
 * @brief      Install cmu interrupt callback function.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL is invalid.
 * @param[in]  CallbackFunc: indicate callback function.
 *
 * @return     none
 *
 */
void Cmu_InstallCallBackFunc(const Cmu_IdType CmuId, const Cmu_IntType IntType,
                             Isr_CbFuncType * const CallbackFunc);

/** @} end of group Cmu_Public_FunctionDeclaration */

/** @} end of group CMU */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* CMU_DRV_H */
