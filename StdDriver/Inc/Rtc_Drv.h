/**************************************************************************************************/
/**
 * @file      : Rtc_Drv.h
 * @brief     : RTC module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef RTC_DRV_H
#define RTC_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup RTC
 *  @{
 */

/** @defgroup Rtc_Public_MacroDefinition
 *  @{
 */

/** @} end of group Rtc_Public_MacroDefinition */

/** @defgroup Rtc_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief output clock type definition
 */
typedef enum
{
    RTC_SECONDS = 0U, /*!< rtc internal seconds counter  */
    RTC_32K_CLK = 1U  /*!< RTC OSC32K/LPO32K and clock in, for Z20K148MB series, OSC32K is not
                           available  */
} Rtc_ClkOutType;

/**
 *  @brief RTC interrupt type definition
 */
typedef enum
{
    RTC_INT_OVERFLOW = 0U, /*!< RTC overflow interrupt*/
    RTC_INT_ALARM = 1U,    /*!< RTC alarm interrupt */
    RTC_INT_SECOND = 2U,   /*!< RTC second interrupt */
    RTC_INT_PERIODIC = 3U, /*!< RTC periodic interrupt */
    RTC_INT_ALL = 4U
} Rtc_IntType;

/**
 *  @brief RTC second interrupt mux type definition
 *
 *  @note  Each first second interrupt may loss half of counting period, please refer to the RM and
 *         Errata documents for more details.
 *
 *  @note  When clock source is LPO32K, the second interrupt mux is inaccurate.
 *         Refer to the RM document for more details.
 */
typedef enum
{
    RTC_SECOND_1 = 0U,  /*!<  RTC select 1Hz to generate second interrupt */
    RTC_SECOND_64 = 1U, /*!<  RTC select 64Hz to generate second interrupt */
    RTC_SECOND_32 = 2U, /*!<  RTC select 32Hz to generate second interrupt */
    RTC_SECOND_16 = 3U, /*!<  RTC select 16Hz to generate second interrupt */
    RTC_SECOND_8 = 4U,  /*!<  RTC select 8Hz to generate second interrupt */
    RTC_SECOND_4 = 5U,  /*!<  RTC select 4Hz to generate second interrupt */
    RTC_SECOND_2 = 6U,  /*!<  RTC select 2Hz to generate second interrupt */
    RTC_SECOND_128 = 7U /*!<  RTC select 128Hz to generate second interrupt */
} Rtc_SecondIntMuxSelType;

/**
 *  @brief RTC frequency compensation direction type definition
 */
typedef enum
{
    RTC_COMP_UP = 0U,  /*!<  compensation direction up,  seconds frequency faster */
    RTC_COMP_DOWN = 1U /*!<  compensation direction down,  seconds frequency  slower */
} Rtc_CompDirectionType;

/**
 *  @brief RTC compensation config struct definition
 *
 *  @note  Before configure the compensation, if the RTC_INT_SECOND is enabled, the second interrupt
 *         should be disabled. Refer to the RM document for more details.
 */
typedef struct
{
    uint8 DelayVal;                /*!< compensation delay value can be [0:255].
                                         How often the RTC adjusts its number of RTC counter
                                         clock cycles in each second. */
    uint8                 CompVal; /*!< compensation counter value, can be effect till CDLY be 0 */
    Rtc_CompDirectionType Direction; /*!< frequency compensation direction */
} Rtc_CompConfigType;

/**
 *  @brief RTC output config struct definition
 *
 *  @note  Before configure the output clock, second interrupt should be disabled.
 */
typedef struct
{
    Rtc_SecondIntMuxSelType FreqSel;   /*!< select frequency to generate second interrupt */
    Rtc_ClkOutType          ClkOutput; /*!< select clock output source */
} Rtc_OutputConfigType;

/** @} end of group Rtc_Public_TypeDefinition */

/** @defgroup Rtc_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Rtc_Global_VariableDeclaration */

/** @defgroup Rtc_Public_FunctionDeclaration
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
void Rtc_Enable(void);

/**
 * @brief      RTC disable function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Rtc_Disable(void);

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
void Rtc_SWRest(void);

/**
 * @brief      config whether write access to RTC in non-supervisor
 *
 * @param[in]  Cmd: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return     none
 *
 */
void Rtc_SupModeConfig(const Common_ControlStateType Cmd);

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
void Rtc_FreqMuxConfig(const Rtc_SecondIntMuxSelType MuxSel);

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
void Rtc_OutputConfig(const Rtc_OutputConfigType *const OutputConfigPtr);

/**
 * @brief       Enable RTC output clock function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_OutputEnable(void);

/**
 * @brief       Disable RTC output clock function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_OutputDisable(void);

/**
 * @brief       Enable RTC periodic counter function, which is count with clock source frequency
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_PeriodicCounterEnable(void);

/**
 * @brief       Disable RTC periodic counter function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_PeriodicCounterDisable(void);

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
void Rtc_SetAlarmMatchCounter(const uint32 AlarmMatchValue);

/**
 * @brief       Get alarm match counter register
 *
 * @param[in]   none
 *
 * @return      alarm match counter value
 *
 */
uint32 Rtc_GetAlarmMatchCounter(void);

/**
 * @brief       Get periodic counter register
 *
 * @param[in]   none
 *
 * @return      periodic counter value
 *
 */
uint32 Rtc_GetPeriodicCounter(void);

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
void Rtc_SetPeriodicMatchValue(const uint32 PeriodMatchValue);

/**
 * @brief       Get periodic match counter register
 *
 * @param[in]   none
 *
 * @return      periodic match counter value
 *
 */
uint32 Rtc_GetPeriodicMatchCounter(void);

/**
 * @brief        Mask/Unmask the RTC interrupt function
 *
 * @param[in]    IntType: select interrupt
 * @param[in]    IntMask: Enable/Disable  interrupt
 *
 * @return       none
 *
 */
void Rtc_SetIntMask(const Rtc_IntType IntType, const Common_IntMaskType IntMask);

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
void Rtc_ClearIntStatus(const Rtc_IntType IntType);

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
Common_IntStatusType Rtc_GetIntStatus(const Rtc_IntType IntType);

/**
 * @brief       Read the current alarm counter function
 *
 * @param[in]   none
 *
 * @return      current alarm counter
 *
 */
uint32 Rtc_GetAlarmCounter(void);

/**
 * @brief       Get the current compensation delay value  function
 *
 * @param[in]   none
 *
 * @return      current compensation delay value
 *
 */
uint8 Rtc_GetCurrentCompDelayCVal(void);

/**
 * @brief       Get current compensation counter value  function
 *
 * @param[in]   none
 *
 * @return      current compensation value
 *
 */
uint8 Rtc_GetCurrentCompVal(void);

/**
 * @brief       Set compensation delay value function
 *
 * @param[in]   DelayVal: delay value
 *
 * @return      none
 *
 */
void Rtc_SetCompDelayVal(const uint8 DelayVal);

/**
 * @brief       Set frequency compensation direction function
 *
 * @param[in]   FreqComp : select frequency compensation direction
 *
 * @return      none
 *
 */
void Rtc_SetCompDirection(const Rtc_CompDirectionType FreqComp);

/**
 * @brief       Set compensation counter value function
 *
 * @param[in]   Val: counter value
 *
 * @return      none
 *
 */
void Rtc_SetCompVal(const uint8 Val);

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
uint16 Rtc_GetSecondCounter(void);

/**
 * @brief       Config the compensation  function
 *
 * @param[in]   CompConfigPtr: compensation CompConfigPtr
 *
 * @return      none
 *
 */
void Rtc_CompConfig(const Rtc_CompConfigType *const CompConfigPtr);

/**
 * @brief       Disable the compensation  function
 *
 * @param[in]   none
 *
 * @return      none
 *
 */
void Rtc_CompDisable(void);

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
void Rtc_InstallCallBackFunc(const Rtc_IntType IntId, Isr_CbFuncType *const CbFun);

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
void Rtc_Init(void);

/** @} end of group Rtc_Public_FunctionDeclaration */

/** @} end of group RTC */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* RTC_DRV_H */
