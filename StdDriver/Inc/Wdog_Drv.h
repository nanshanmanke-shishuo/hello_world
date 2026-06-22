/**************************************************************************************************/
/**
 * @file      : Wdog_Drv.h
 * @brief     : WDOG module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef WDOG_DRV_H
#define WDOG_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup WDOG
 *  @{
 */

/** @defgroup Wdog_Public_MacroDefinition
 *  @{
 */

/** @} end of group Wdog_Public_MacroDefinition */

/** @defgroup Wdog_Public_TypeDefinition
 *  @{
 */

/**
 * @brief WDOG clock source type definition
 */
typedef enum
{
    WDOG_LPO_CLOCK = 0U, /*!< LPO clock */
    WDOG_BUS_CLOCK = 1U, /*!< Bus clock */
    WDOG_FRO_CLOCK = 2U, /*!< FRO clock */
    WDOG_OSC_CLOCK = 3U  /*!< OSC clock */
} Wdog_ClkSourceType;

/**
 * @brief WDOG test mode type definition
 */
typedef enum
{
    WDOG_TST_MODE0  = 0U, /*!< Test mode 0 */
    WDOG_TST_MODE1  = 1U, /*!< User mode 1 */
    WDOG_TST_MODE2  = 2U, /*!< Test mode 2 */
    WDOG_TST_MODE3  = 3U, /*!< Test mode 2 */
    WDOG_TST_NORMAL = 4U  /*!< normal mode */
} Wdog_TestModeType;

/**
 * @brief WDOG configuration structure.
 */
typedef struct
{
    Common_ControlStateType WinEnable; /*!< window mode control
                                   - COMMON_ENABLE: enable window mode
                                   - COMMON_DISABLE: disable window mode
                                   */
    Common_ControlStateType Wait;      /*!< wait mode control
                                   - COMMON_ENABLE: counter continue
                                   - COMMON_DISABLE: counter halt
                                   */
    Common_ControlStateType Stop;      /*!< stop mode control
                                   - COMMON_ENABLE: counter continue
                                   - COMMON_DISABLE: counter halt
                                   */
    Common_ControlStateType Debug;     /*!< debug mode control
                                   - COMMON_ENABLE: counter continue
                                   - COMMON_DISABLE: counter halt
                                   */
    uint32 WindowValue;                /*!< The window value: 32 bits */
    uint32 TimeoutValue;               /*!< The timeout value: 32 bits */
    Wdog_ClkSourceType ClkSource;      /*!< The clock source of the WDOG */
    Wdog_TestModeType TestMode;        /*!< test mode */
    Common_ControlStateType Ticen;     /*!< time interval check
                                           - COMMON_ENABLE: enable time interval check
                                           - COMMON_DISABLE: disable time interval check
                                           */
} Wdog_ConfigType;

/**
 *  @brief WDOG interrupt type definition
 */
typedef enum
{
    WDOG_INT_BEFORERESET = 0U, /*!< wdog interrupt before reset */
    WDOG_INT_ALL         = 1U
} Wdog_IntType;

/** @} end of group Wdog_Public_TypeDefinition */

/** @defgroup Wdog_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Wdog_Global_VariableDeclaration */

/** @defgroup Wdog_Public_FunctionDeclaration
 *  @brief WDOG functions declaration
 *  @{
 */

/**
 * @brief      WDOG initializes function.
 *
 * @param[in]  InitConfigPtr: Pointer to a WDOG configuration structure.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout or the last configuration has not taken effect.
 *
 */
Common_ResultStatusType Wdog_Init(const Wdog_ConfigType * const InitConfigPtr);

/**
 * @brief      Enable WDOG count function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_Enable(void);

/**
 * @brief      Disable WDOG count function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_Disable(void);

/**
 * @brief      Refresh WDOG count function.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Wdog_Refresh(void);

/**
 * @brief      Enable WDOG time interval check function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Operation successfully executed.
 * @retval     COMMON_ERR: Operation execution timeout.
 *
 */
Common_ResultStatusType Wdog_EnableTimeIntervalCheck(void);

/**
 * @brief      Get WDOG config allow flag status function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: WDOG config allow update or not.
 * @retval     COMMON_SET: Update allowed.
 * @retval     COMMON_RESET: Update not allowed.
 *
 */
Common_FlagStatusType Wdog_GetConfigAllowStatus(void);

/**
 * @brief      Set WDOG config allow flag function.
 *
 * @param[in]  Allow: config update control
 *                    - COMMON_ENABLE: enable config update
 *                    - COMMON_DISABLE: disable config update
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlConfigAllow(Common_ControlStateType const Allow);

/**
 * @brief      Enable/disable WDOG window mode function.
 *
 * @param[in]  WinEnable: window mode control
 *                        - COMMON_ENABLE: enable window mode
 *                        - COMMON_DISABLE: disable window mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlWindowMode(Common_ControlStateType const WinEnable);

/**
 * @brief      Set WDOG window value function.
 *
 * @param[in]  WindowValue: window value, 32 bits.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetWindowValue(uint32 const WindowValue);

/**
 * @brief      Get WDOG window register value function.
 *
 * @param      None
 *
 * @return     uint32: Window register value.
 *
 */
uint32 Wdog_GetWindowValue(void);

/**
 * @brief      Set WDOG clock source function.
 *
 * @param[in]  ClkSource: clock source.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetClockSource(Wdog_ClkSourceType const ClkSource);

/**
 * @brief      Set WDOG timeout value function.
 *
 * @param[in]  TimeoutValue: timeout value, 32 bits.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetTimeoutValue(uint32 const TimeoutValue);

/**
 * @brief      Get WDOG timeout register value function.
 *
 * @param      None
 *
 * @return     uint32: Timeout register value.
 *
 */
uint32 Wdog_GetTimeoutValue(void);

/**
 * @brief      Configure WDOG behavior in stop mode function.
 *
 * @param[in]  Cmd: stop mode control
 *                  - COMMON_ENABLE: counter continue in stop mode
 *                  - COMMON_DISABLE: counter halt in stop mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlStopMode(Common_ControlStateType const Cmd);

/**
 * @brief      Configure WDOG behavior in wait mode Function.
 *
 * @param[in]  Cmd: wait mode control
 *                  - COMMON_ENABLE: counter continue in wait mode
 *                  - COMMON_DISABLE: counter halt in wait mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlWaitMode(Common_ControlStateType const Cmd);

/**
 * @brief      Configure WDOG behavior in debug mode Function.
 *
 * @param[in]  Cmd: debug mode control
 *                  - COMMON_ENABLE: counter continue in debug mode
 *                  - COMMON_DISABLE: counter halt in debug mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlDebugMode(Common_ControlStateType const Cmd);

/**
 * @brief      Set WDOG test mode function.
 *
 * @param[in]  TestMode: test mode select
 *                       - WDOG_TST_MODE0: test mode 0, only byte1 and byte0 is used
 *                       - WDOG_TST_MODE1: test mode 1, only byte2 and byte1 is used
 *                       - WDOG_TST_MODE2: test mode 2, only byte3 and byte2 is used
 *                       - WDOG_TST_MODE3: test mode 3, only byte3 is used
 *                       - WDOG_TST_NORMAL: normal mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetTestMode(Wdog_TestModeType const TestMode);

/**
 * @brief      Get WDOG test/normal mode function.
 *
 * @param      None
 *
 * @return     Wdog_TestModeType: WDOG test/normal mode.
 * @retval     WDOG_TST_MODE0: test mode 0, only byte1 and byte0 is used.
 * @retval     WDOG_TST_MODE1: test mode 1, only byte2 and byte1 is used.
 * @retval     WDOG_TST_MODE2: test mode 2, only byte3 and byte2 is used.
 * @retval     WDOG_TST_MODE3: test mode 3, only byte3 is used.
 * @retval     WDOG_TST_NORMAL: normal mode.
 *
 */
Wdog_TestModeType Wdog_GetTestMode(void);

/**
 * @brief      Get WDOG free-running counter function.
 *
 * @param      None
 *
 * @return     uint32: Free-running counter value.
 *
 */
uint32 Wdog_GetCounter(void);

/**
 * @brief      Get flag indicates configuration update is completed function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: New configurations update is on-going or taken effect.
 * @retval     COMMON_SET: status set.
 * @retval     COMMON_RESET: status not set.
 *
 */
Common_FlagStatusType Wdog_GetConfigCompletedStatus(void);

/**
 * @brief      Get flag indicates all registers are locked or unlocked function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: Lock Status.
 * @retval     COMMON_SET: Locked.
 * @retval     COMMON_RESET: Unlocked.
 *
 */
Common_FlagStatusType Wdog_GetLockStatus(void);

/**
 * @brief      Get WDOG int flag function.
 *
 * @param[in]  IntType: int type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: all int type
 *
 * @return     Common_IntStatusType: Interrupt occurred or not.
 * @retval     COMMON_SET: Interrupt occurred.
 * @retval     COMMON_RESET: No interrupt occurred.
 *
 */
Common_IntStatusType Wdog_GetIntStatus(Wdog_IntType const IntType);

/**
 * @brief      Clear WDOG int flag function.
 *
 * @param[in]  IntType: int type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: all int type
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ClearIntStatus(Wdog_IntType const IntType);

/**
 * @brief      Set WDOG int mask function.
 *
 * @param[in]  IntType: int type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: all int type
 * @param[in]  IntMask: int mask
 *                      - COMMON_UNMASK: int unmask
 *                      - COMMON_MASK: int mask
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetIntMask(Wdog_IntType const IntType,
                                        Common_IntMaskType const IntMask);

/**
 * @brief      Install callback function.
 *
 * @param[in]  IntType: select interrupt type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: invalid input
 * @param[in]  CbFun: indicate callback function.
 *
 * @return     None
 *
 */
void Wdog_InstallCallBackFunc(Wdog_IntType const IntType, Isr_CbFuncType * const CbFun);

/** @} end of group Wdog_Public_FunctionDeclaration */

/** @} end of group WDOG */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* WDOG_DRV_H */
