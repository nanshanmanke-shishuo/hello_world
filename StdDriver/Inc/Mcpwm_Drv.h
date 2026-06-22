/**************************************************************************************************/
/**
 * @file      : Mcpwm_Drv.h
 * @brief     : Mcpwm driver module header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef MCPWM_DRV_H
#define MCPWM_DRV_H

#include "common_drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup  MCPWM
 *  @{
 */
/** @defgroup Mcpwm_Public_MacroDefinition
 *  @{
 */

/** @} end of Mcpwm_Public_MacroDefinition */

/** @defgroup Mcpwm_Public_TypeDefinition
 * @{
 */

/**
 *  @brief MCPWM ID type definition
 */
typedef enum
{
#if (MCPWM_INSTANCE_NUM == 3U)
    MCPWM0_ID = 0U, /*!< MCPWM0  */
    MCPWM1_ID = 1U, /*!< MCPWM1  */
    MCPWM2_ID = 2U  /*!< MCPWM2  */
#else
    MCPWM0_ID = 0U, /*!< MCPWM0  */
    MCPWM1_ID = 1U  /*!< MCPWM1  */
#endif
} Mcpwm_IdType;

/**
 *  @brief MCPWM Counter ID type definition
 */
typedef enum
{
    MCPWM_COUNTER_0 = 0U, /*!< MCPWM Counter 0*/
    MCPWM_COUNTER_1 = 1U, /*!< MCPWM Counter 1*/
    MCPWM_COUNTER_2 = 2U, /*!< MCPWM Counter 2*/
    MCPWM_COUNTER_3 = 3U  /*!< MCPWM Counter 3*/
} Mcpwm_CounterIdType;

/**
 *  @brief MCPWM Channel ID type definition
 */
typedef enum
{
    MCPWM_CHANNEL_0 = 0U, /*!< MCPWM Channel 0*/
    MCPWM_CHANNEL_1 = 1U, /*!< MCPWM Channel 1*/
    MCPWM_CHANNEL_2 = 2U, /*!< MCPWM Channel 2*/
    MCPWM_CHANNEL_3 = 3U, /*!< MCPWM Channel 3*/
    MCPWM_CHANNEL_4 = 4U, /*!< MCPWM Channel 4*/
    MCPWM_CHANNEL_5 = 5U, /*!< MCPWM Channel 5*/
    MCPWM_CHANNEL_6 = 6U, /*!< MCPWM Channel 6*/
    MCPWM_CHANNEL_7 = 7U  /*!< MCPWM Channel 7*/
} Mcpwm_ChannelIdType;

/**
 *  @brief MCPWM Pair Channel ID type definition
 */
typedef enum
{
    MCPWM_PAIR_CHANNEL_0 = 0U, /*!< MCPWM pair 0 control channel0 and channel 1*/
    MCPWM_PAIR_CHANNEL_1 = 1U, /*!< MCPWM pair 1 control channel2 and channel 3*/
    MCPWM_PAIR_CHANNEL_2 = 2U, /*!< MCPWM pair 2 control channel4 and channel 5*/
    MCPWM_PAIR_CHANNEL_3 = 3U  /*!< MCPWM pair 3 control channel6 and channel 7*/
} Mcpwm_PairIdType;

/**
 *  @brief MCPWM Clock Source type definition
 */
typedef enum
{
    MCPWM_CLK_DISABLED = 0U,        /*!< MCPWM Counter Clock is disabled*/
    MCPWM_CLK_SOURCE_CORE = 1U,     /*!< Core Clock as MCPWM Counter Clock*/
    MCPWM_CLK_SOURCE_FUNCTION = 2U, /*!< Function Clock as MCPWM Counter Clock*/
    MCPWM_CLK_SOURCE_EXTERNAL = 3U  /*!< External Clock as MCPWM Counter Clock*/
} Mcpwm_ClkSourceType;

/**
 *  @brief MCPWM Clock Divide type definition
 */
typedef enum
{
    MCPWM_CLK_DIVIDE_1 = 0U,  /*!< MCPWM Clock Divide by 1*/
    MCPWM_CLK_DIVIDE_2 = 1U,  /*!< MCPWM Clock Divide by 2*/
    MCPWM_CLK_DIVIDE_4 = 2U,  /*!< MCPWM Clock Divide by 4*/
    MCPWM_CLK_DIVIDE_8 = 3U,  /*!< MCPWM Clock Divide by 8*/
    MCPWM_CLK_DIVIDE_16 = 4U, /*!< MCPWM Clock Divide by 16*/
    MCPWM_CLK_DIVIDE_32 = 5U, /*!< MCPWM Clock Divide by 32*/
    MCPWM_CLK_DIVIDE_64 = 6U, /*!< MCPWM Clock Divide by 64*/
    MCPWM_CLK_DIVIDE_128 = 7U /*!< MCPWM Clock Divide by 128*/
} Mcpwm_ClkDivideType;

/**
 *  @brief MCPWM Counter Counting Mode type definition
 */
typedef enum
{
    MCPWM_COUNTING_UP = 0U,     /*!< MCPWM Up Counting Mode*/
    MCPWM_COUNTING_UP_DOWN = 1U /*!< MCPWM Up-Down Counting Mode*/
} Mcpwm_CountingModeType;

/**
 *  @brief MCPWM pin Status type definition
 */
typedef enum
{
    MCPWM_LOW = 0U, /*!< Pin Status is low  */
    MCPWM_HIGH = 1U /*!< Pin Status is high  */
} Mcpwm_PinStatusType;

/**
 *  @brief MCPWM Pulse Polarity type definition
 */
typedef enum
{
    MCPWM_LOW_PULSE_POL = 0U, /*!< MCPWM channel output is low pulse Polarity*/
    MCPWM_HIGH_PULSE_POL = 1U /*!< MCPWM channel output is high pulse Polarity*/
} Mcpwm_PulsePolarityType;

/**
 *  @brief MCPWM Polarity type definition
 */
typedef enum
{
    MCPWM_POL_ACTIVE_HIGH = 0U, /*!< MCPWM channel output Polarity:
                                  Logic 0 is inactive state;
                                  Logic 1 is active state;*/
    MCPWM_POL_ACTIVE_LOW = 1U   /*!< MCPWM channel output Polarity:
                               Logic 0 is active state;
                               Logic 1 is inactive state;*/
} Mcpwm_PolarityType;

/**
 *  @brief MCPWM pulse edge control for pairs of channel type definition
 */
typedef enum
{
    MCPWM_MAIN_CV = 0U, /*!< in complementary mode, CV(n) is used to generate channel(n) PWM output;
                              channel(n+1) output is complementary with channel(n) */
    MCPWM_SECOND_CV = 1U, /*!< in complementary mode, CV(n+1) is used to generate channel(n) PWM
                            output channel(n+1) output is complementary with channel(n) */
    MCPWM_BOTH_CV = 2U    /*!< in complementary mode, one of CV(n) and CV(n+1) is used to set
                            channel(n) PWM output and another is used to clear channel(n) PWM output;
                            channel(n+1) output is complementary with channel(n)*/
} Mcpwm_PusleEdgeCtrlType;

/**
 *  @brief MCPWM Asymmetric PWM output enable for pairs of channel type definition
 */
typedef enum
{
    MCPWM_SYMMETRIC =
        0U, /*!< channle(n) and channel(n+1) are symmetric PWM output in complementary CPWM mode*/
    MCPWM_ASYMMETRIC = 1U /*!< channle(n) and channel(n+1) are Asymmetric PWM output in
                         complementary CPWM mode*/
} Mcpwm_AsymType;

/**
 *  @brief MCPWM fault input ID type define
 */
typedef enum
{
    MCPWM_FAULT_CHANNEL_0 = 0U, /*!< MCPWM fault input 0*/
    MCPWM_FAULT_CHANNEL_1 = 1U, /*!< MCPWM fault input 1*/
    MCPWM_FAULT_CHANNEL_2 = 2U, /*!< MCPWM fault input 2*/
    MCPWM_FAULT_CHANNEL_3 = 3U  /*!< MCPWM fault input 3*/
} Mcpwm_FaultChannelIdType;

/**
 *  @brief MCPWM Fault Safe Output Status type definition
 */
typedef enum
{
    MCPWM_INACTIVE_STATE = 0U, /*!< fault event is on-going, MCPWM output will be inactive state,
                                    depend on selected channel safe Status value for faultA/B*/
    MCPWM_TRI_STATE = 1U       /*!< fault event is on-going, MCPWM output iwill be tri-stated*/
} Mcpwm_FaultSafeStateType;

/**
 *  @brief MCPWM Fault Clear Mode type definition
 */
typedef enum
{
    MCPWM_Fault_MANUAL_CLEAR = 0U, /*!< manual fault clear mode*/
    MCPWM_Fault_AUTO_CLEAR = 1U    /*!< automatical fault clear mode*/
} Mcpwm_FaultClearModeType;

/**
 *  @brief MCPWM CNTINT OUTSWCR register update Mode type definition
 */
typedef enum
{
    MCPWM_UPDATE_CORE_CLK = 0U, /*!< update on all rising edge of the core clock*/
    MCPWM_UPDATE_PWM_SYN = 1U   /*!< update only by PWM synchronization*/
} Mcpwm_RegUpdateModeType;

/**
 *  @brief MCPWM Interrupt type definition
 */
typedef enum
{
    MCPWM_INT_CH0 = 0U,    /*!< channel 0 INT*/
    MCPWM_INT_CH1 = 1U,    /*!< channel 1 INT*/
    MCPWM_INT_CH2 = 2U,    /*!< channel 2 INT*/
    MCPWM_INT_CH3 = 3U,    /*!< channel 3 INT*/
    MCPWM_INT_CH4 = 4U,    /*!< channel 4 INT*/
    MCPWM_INT_CH5 = 5U,    /*!< channel 5 INT*/
    MCPWM_INT_CH6 = 6U,    /*!< channel 6 INT*/
    MCPWM_INT_CH7 = 7U,    /*!< channel 7 INT*/
    MCPWM_INT_RLD0 = 8U,   /*!< reload0 INT*/
    MCPWM_INT_RLD1 = 9U,   /*!< reload1 INT*/
    MCPWM_INT_RLD2 = 10U,  /*!< reload2 INT*/
    MCPWM_INT_RLD3 = 11U,  /*!< reload3 INT*/
    MCPWM_INT_TO0 = 12U,   /*!< counter0 overflow INT*/
    MCPWM_INT_TO1 = 13U,   /*!< counter1 overflow INT*/
    MCPWM_INT_TO2 = 14U,   /*!< counter2 overflow INT*/
    MCPWM_INT_TO3 = 15U,   /*!< counter3 overflow INT*/
    MCPWM_INT_FAULT = 16U, /*!< fault INT*/
    MCPWM_INT_ALL = 17U
} Mcpwm_IntType;

/**
 *  @brief MCPWM Channel value mode type definition
 */
typedef enum
{
    MCPWM_CV_MODE_0 = 0U, /*!< Mode 0: Channel match value is CV(n),
                          100% duty cycle PWM if CV(n) > MOD(n), 0% duty cycle PWM if CV(n) = 0.*/
    MCPWM_CV_MODE_1 = 1U  /*!< Mode 1: Channel match value is MOD(n) - CV(n),
                   0% duty cycle PWM if CV(n) > MCPWM_MODn, 100% duty cycle PWM if CV(n) = 0.*/
} Mcpwm_ChannelValueModeType;
/**
 *  @brief MCPWM  channel match trigger type definition
 */
typedef enum
{
    MCPWM_TRIGGER_DISABLE = 0U,  /*Disable channel generation of match trigger*/
    MCPWM_TRIGGER_UP = 1U,       /*Enable channel  generation of
                                         match trigger only on up counting mode*/
    MCPWM_TRIGGER_DOWN = 2U,     /*Enable channel  generation of
                                          match trigger only on down counting mode*/
    MCPWM_TRIGGER_UPANDDOWN = 3U /*Enable channel  generation of
                                              match trigger  on up and down counting mode*/
} Mcpwm_MatchTriggerType;
/**
 *  @brief MCPWM  channel output value type definition
 */
typedef enum
{
    MCPWM_INACTIVE_VALUE = 0U, /*Channel output is inactive value
                                        determine the output level together with polarity*/
    MCPWM_ACTIVE_VALUE = 1U    /*Channel output is active value
                                        determine the output level together with polarity*/
} Mcpwm_OutputValueType;

/**
 *  @brief MCPWM software control output config struct definition
 */
typedef struct
{
    Common_ControlStateType OutputSWCtrlEnable; /*!< SW control output Cmd: enable/disable*/
    Mcpwm_OutputValueType   OutputSWCtrlVal;    /*!< SW control output value
                                          determine the output level together with polarity*/
} Mcpwm_OutputSWCtrlConfigType;

/**
 *  @brief MCPWM Load Mode type definition
 */
typedef enum
{
    MCPWM_MANUAL_LOAD = 0U, /*!< manual load mode*/
    MCPWM_AUTO_LOAD = 1U    /*!< automatical load mode*/
} Mcpwm_LoadModeType;
/**
 *  @brief MCPWM fault control channel config struct definition
 */
typedef struct
{
    Mcpwm_FaultChannelIdType InputChannel; /*!< input channel id */
    Common_ControlStateType
        FaultInputChannelEnable; /*!< fault input enable for each fault channel */
    Common_ControlStateType
        FaultInputFilterEnable;            /*!< fault input filter enable for each fault channel */
    Mcpwm_PolarityType FaultInputPolarity; /*!< fault input Polarity for each fault channel */
} Mcpwm_FaultChannelConfigType;

/**
 *  @brief MCPWM fault control config struct definition
 */
typedef struct
{
    uint8                         NumFaultInputChannels; /*!< fault input channel number */
    uint8                         FaultFilterValue;      /*!< fault filter value */
    Mcpwm_FaultSafeStateType      Status;                /*!< fault safe output Status type */
    Mcpwm_FaultClearModeType      FaultClearMode;        /*!< fault clear mode type */
    Mcpwm_FaultChannelConfigType *FaultChannelConfig;
    /*!< fault config for all fault channel*/
} Mcpwm_PwmFaultCtrlConfigType;

/**
 *  @brief MCPWM independent PWM output channel config struct definition
 */
typedef struct
{
    Mcpwm_ChannelIdType     ChannelId;           /*!< channel id */
    Common_ControlStateType ChannelOutputEnable; /*!< channel output enable/disable*/
    Mcpwm_PolarityType      Polarity;  /*!< channel output Polarity: MCPWM_POL_HIGH; MCPWM_POL_LOW*/
    Mcpwm_PulsePolarityType PulsePol;  /*!< channel Pulse Polarity*/
    Mcpwm_ChannelValueModeType CVMode; /*<  channel value mode*/
    uint16                     CompareValue;         /*!< compare value*/
    Common_LevelType           ChannelOffVal;        /*!< channel output value when counter is off*/
    Mcpwm_MatchTriggerType     ChannelMatchTrigMode; /*!< channel match trigger enable/disable*/
    Common_ControlStateType    FaultCtrlEnable;      /*!< channel fault control enable/disable*/
    Common_ControlStateType    CVUpdateEnable;       /*!< enable/disable synchronization of CV(n)*/
    Common_LevelType           SafeStatusForFaultA;  /*!< channel safe Status value for fault A*/
    Common_LevelType           SafeStatusForFaultB;  /*!< channel safe Status value for fault B*/
} Mcpwm_PwmChannelConfigType;

/**
 *  @brief MCPWM PWM output global config struct definition
 */
typedef struct
{

    uint16                 CounterModVal;          /*!< mod(max) counter value */
    Mcpwm_CountingModeType CntMode;                /*!< counting mode: MCPWM_COUNTING_UP;
                                                                     MCPWM_COUNTING_UP_DOWN*/
    Mcpwm_PwmChannelConfigType *MainpwmChConfig;   /*!< independent pwm config for main channel */
    Mcpwm_PwmChannelConfigType *SecondpwmChConfig; /*!< independent pwm config for second channel */
} Mcpwm_PwmConfigType;

/**
 *  @brief MCPWM complementary PWM output channel config struct definition
 */
typedef struct
{
    Mcpwm_PairIdType        PairId;      /*!< pair id */
    uint16                  DeadTimeVal; /*!< deadtime value*/
    Mcpwm_PusleEdgeCtrlType Pec;         /*!< pulse edge control for pairs */
    Mcpwm_AsymType          Asym;        /*!< Asymmetric PWM output enable for pairs */
    Common_ControlStateType
        MainChannelOutputEnable; /*!< main channel output enable/disable for pair*/
    Common_ControlStateType
        SecondChannelOutputEnable;       /*!< second channel output enable/disable for pair*/
    Mcpwm_PolarityType         Polarity; /*!< Polarity: MCPWM_POL_HIGH; MCPWM_POL_LOW*/
    Mcpwm_PulsePolarityType    PulsePol; /*!< channel Pulse Polarity*/
    Mcpwm_ChannelValueModeType MainChannelCVMode;   /*!< main channel value mode*/
    Mcpwm_ChannelValueModeType SecondChannelCVMode; /*!< second channel value mode*/
    uint16                     MainCompareValue;    /*!< main channel compare value*/
    uint16                     SecondCompareValue;  /*!< second channel compare value*/
    Common_LevelType MainChannelOffVal;   /*!< main channel output value when counter is off*/
    Common_LevelType SecondChannelOffVal; /*!< second channel output value when counter is off*/
    Mcpwm_MatchTriggerType
        MainChannelMatchTrigMode; /*!< main channel match trigger enable/disable*/
    Mcpwm_MatchTriggerType
        SecondChannelMatchTrigMode;          /*!< second channel match trigger enable/disable*/
    Common_ControlStateType DeadTimeEnable;  /*!< deadtime function enable/disable for each pair*/
    Common_ControlStateType FaultCtrlEnable; /*!< fault ctrl function enable/disable for each pair*/
    Common_ControlStateType
        CVUpdateEnable; /*!<  enable/disable the synchronization of CV(n) and CV(n+1) for pair*/
    Common_LevelType MainSafeStatusForFaultA; /*!< main channel(n) safe Status value for fault A*/
    Common_LevelType
        SecondSafeStatusForFaultA; /*!< second channel(n+1) safe Status value for fault A*/
    Common_LevelType MainSafeStatusForFaultB; /*!< main channel(n) safe Status value for fault B*/
    Common_LevelType
        SecondSafeStatusForFaultB; /*!< second channel(n+1) safe Status value for fault B*/
} Mcpwm_CompPwmChannelConfigType;

/**
 *  @brief MCPWM complementary PWM output global config struct definition
 */
typedef struct
{
    uint16                 CounterModVal;         /*!< mod(max) Counter val*/
    Mcpwm_CountingModeType CntMode;               /*!< counting mode: MCPWM_COUNTING_UP;
                                                               MCPWM_COUNTING_UP_DOWN*/
    Mcpwm_CompPwmChannelConfigType *CPwmChConfig; /*!< complementary pwm config for each channle*/
} Mcpwm_CompPwmConfigType;

/**
 *  @brief MCPWM reload config struct definition
 */
typedef struct
{
    Common_ControlStateType
        HalfCycleEnable; /*!< for CPWM output, half cycle reload enable/disable*/
    Common_ControlStateType
          FullCycleEnable; /*!< for CPWM output, full cycle reload enable/disable*/
    uint8 LoadFrequency;   /*!< load frequency*/
} Mcpwm_ReloadConfigType;

/** @} end of group Mcpwm_Public_TypeDefinition */

/** @defgroup Mcpwm_Global_VariableDeclaration
 * @{
 */

/** @} end of group Mcpwm_Global_VariableDeclaration */

/** @defgroup Mcpwm_Public_FunctionDeclaration
 * @{
 */
/**
  * @brief       MCPWM Start counter with clock configuration
  *
  * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
  * @param[in]  ClkSource:    Select MCPWM clock source:
  *                                  - MCPWM_CLK_SOURCE_CORE
                                     - MCPWM_CLK_SOURCE_FUNCTION
  *                                  - MCPWM_CLK_SOURCE_EXTERNAL
  * @param[in]  Divider:      Select MCPWM clock divider.
  *
  * @return none
  *
  */
void Mcpwm_ClockSourceConfig(const Mcpwm_IdType McpwmId, const Mcpwm_ClkSourceType ClkSource,
                             const Mcpwm_ClkDivideType Divider);

/**
 * @brief       MCPWM Start counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return none
 *
 */
void Mcpwm_StartCounter(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId);

/**
 * @brief       MCPWM Stop counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return none
 *
 */
void Mcpwm_StopCounter(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId);

/**
 * @brief       MCPWM Start Global counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 *
 * @return none
 *
 */
void Mcpwm_StartGlobalCounter(const Mcpwm_IdType McpwmId);

/**
 * @brief       MCPWM Stop Global counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 *
 * @return none
 *
 */
void Mcpwm_StopGlobalCounter(const Mcpwm_IdType McpwmId);

/**
 * @brief       MCPWM Set Counter Counting Mode Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 * @param[in]  CountingMode:   Counter Counting Mode.
 *
 * @return none
 *
 */
void Mcpwm_SetCountingMode(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                           const Mcpwm_CountingModeType CountingMode);

/**
 * @brief       MCPWM Get Counter Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return Counter Value
 *
 */
uint16 Mcpwm_GetCounterVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId);

/**
 * @brief       MCPWM Set Counter Mod(Max) Value Function
 *
 * @param[in]  mcpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID, ... .
 * @param[in]  counterId:  Selected Counter ID.
 * @param[in]  modVal:     Counter MOD value.
 *
 * @return none
 *
 */
void Mcpwm_SetCounterModVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                            const uint16 ModVal);

/**
 * @brief       MCPWM Get Counter MOD Value Function
 *
 * @param[in]  mcpwmId:        Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID, ... .
 * @param[in]  counterId:      Selected Counter ID.
 *
 * @return Counter MOD Value
 *
 */
uint16 Mcpwm_GetCounterModVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId);

/**
 * @brief       MCPWM Load Counter Init Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID, ...
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return none
 *
 */
void Mcpwm_LoadCounterInitialVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId);

/**
 * @brief       MCPWM Set deadtime Value Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  DeadtimeVal:   Deadtime value, max value is 0xFFF.
 * @param[in]  PairId:        Select pair id for MCPWM.
 *
 * @return none
 *
 */
void Mcpwm_SetDeadtimeVal(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                          const uint16 DeadtimeVal);

/**
 * @brief       MCPWM Get deadtime Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  PairId:          Select pair id for MCPWM.
 *
 * @return Deadtime Value
 *
 */
uint16 Mcpwm_GetDeadtimeVal(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId);

/**
 * @brief       MCPWM Set MOD Dither  Function
 *
 * @param[in]  McpwmId:     Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:          Select pair id for MCPWM.
 * @param[in]  ModDither:   Mod dither value, max value is 0x1F.
 *
 * @return none
 *
 */
void Mcpwm_SetModDither(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                        const uint8 ModDither);

/**
 * @brief       MCPWM enable channel output Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Mcpwm_ChannelOutputEnable(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId);

/**
 * @brief       MCPWM disable channel output Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Mcpwm_ChannelOutputDisable(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId);

/**
 * @brief       MCPWM DMA function enable/disable for selected channel
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  Cmd:        Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_DMACmd(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                  const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM get channel output Status function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return mcpwm output Status
 *
 */
Mcpwm_PinStatusType Mcpwm_GetChannelOutputStatus(const Mcpwm_IdType        McpwmId,
                                                 const Mcpwm_ChannelIdType ChannelId);

/**
 * @brief       MCPWM set channel pulse Polarity for selected channel
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  Cpp:        MCPWM pulse Polarity.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelPulsePol(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Mcpwm_PulsePolarityType Cpp);

/**
 * @brief       MCPWM Set  Compare Value Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  CVal:       Compare Value.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelCVal(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                          const uint16 CVal);

/**
 * @brief       MCPWM Get Compare Value Function
 *
 * @param[in]   McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]   ChannelId:    Select channel ID.
 *
 * @return Compare Value
 *
 */
uint16 Mcpwm_GetChannelCVal(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId);

/**
 * @brief       MCPWM Set  CVal Dither Value Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  CvDither:   Compare Value Dither, max value is 0x1F.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelCVDither(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const uint8 CvDither);

/**
 * @brief       MCPWM Set  channel output value when counter is off
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  Level:      Low_level/high_level for channel output.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelOffValue(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Common_LevelType Level);

/**
 * @brief       MCPWM set channel output Polarity for selected channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId: Select Channel Id.
 * @param[in]  Pol:       Output Polarity.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelPolarity(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Mcpwm_PolarityType Pol);

/**
 * @brief       MCPWM Set channel match trigger Cmd enable/disable Function
 *
 * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  TriggerMode:  Channel Match Trigger Mode .
 *
 * @return none
 *
 */
void Mcpwm_ChannelMatchTriggerModeConfig(const Mcpwm_IdType           McpwmId,
                                         const Mcpwm_ChannelIdType    ChannelId,
                                         const Mcpwm_MatchTriggerType TriggerMode);

/**
 * @brief       MCPWM Set init trigger Cmd enable/disable Function
 *
 * @param[in]  McpwmId:     Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:         Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_InitTriggerCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set end trigger Cmd enable/disable Function
 *
 * @param[in]  McpwmId: Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:     Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_EndTriggerCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set  channel output software control value
 *
 * @param[in]  McpwmId:         Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:       Select channel ID.
 * @param[in]  OutputValue:     inactive/active for channel output.
 *                                          determine the output level together with polarity
 *
 * Note: Donot Call this function more than one time before PWM synchronization
 * event occur When SYNCOSWC = MCPWM_UPDATE_PWM_SYN.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelOCV(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                         const Mcpwm_OutputValueType OutputValue);

/**
 * @brief       MCPWM Set channel output software control enable/disable Function
 *
 * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * Note: Donot Call this function more than one time before PWM synchronization
 * event occur When SYNCOSWC = MCPWM_UPDATE_PWM_SYN.
 *
 * @return none
 *
 */
void Mcpwm_ChannelOCCmd(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                        const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Config  output software control for All channels
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Config:     Config values.
 *
 * @return none
 *
 */
void Mcpwm_ConfigAllOutputSoftwareControl(const Mcpwm_IdType McpwmId, const uint16 Config);

/**
 * @brief       MCPWM Set combine enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairCombineCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                          const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set pulse edge control for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Pec:       MCPWM pulse edge control.
 *
 * @return none
 *
 */
void Mcpwm_SetPairPulseEdgeCtrl(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                                const Mcpwm_PusleEdgeCtrlType Pec);

/**
 * @brief       MCPWM Set Asymmetric PWM output enable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Asym:      MCPWM Asymmetric PWM output enable.
 *
 * @return none
 *
 */
void Mcpwm_PairAsymmetricCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                             const Mcpwm_AsymType Asym);

/**
 * @brief       MCPWM Set Synchronization enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairSynchronizationCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                                  const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set deadtime insertion enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairDeadtimeCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                           const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set fault control enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairFaultCtrlCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                            const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set fault input filter value
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  filterVal: Fault input filter value(max value is 0xF, 0 is disabled).
 *
 * @return none
 *
 */
void Mcpwm_SetFaultFilterVal(const Mcpwm_IdType McpwmId, const uint8 FilterVal);

/**
 * @brief       MCPWM set fault input filter enable/disable for selected input channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_FaultFilterCmd(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId,
                          const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set fault output state
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  state:     Inactive state / tri-state, if inactive state,
 *                        the safe state is decided by FLTASS and FLTBSS.
 *
 * @return none
 *
 */
void Mcpwm_SetFaultOutputState(const Mcpwm_IdType McpwmId, const Mcpwm_FaultSafeStateType State);

/**
 * @brief       MCPWM Set fault clear mode
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Mode: fault clear Mode.
 *
 * @return none
 *
 */
void Mcpwm_SetFaultClearMode(const Mcpwm_IdType McpwmId, const Mcpwm_FaultClearModeType Mode);

/**
 * @brief       MCPWM set fault input channel Polarity for selected input channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Pol:       fault input channel Polarity.
 *
 * @return none
 *
 */
void Mcpwm_SetFaultInputPolarity(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId,
                                 const Mcpwm_PolarityType Pol);

/**
 * @brief       MCPWM set fault input enable/disable for selected input channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_FaultInputCmd(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId,
                         const Common_ControlStateType Cmd);

/**
  * @brief       MCPWM set selected channel safe Status value for fault Group A(fault
                 input 0 and fault input 1).
  *
  * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
  * @param[in]  ChannelId: Select channel Id.
  * @param[in]  Level:     Safe Status level: low level/high level.
  *
  * @return none
  *
  */
void Mcpwm_SetChannelSafeStatusValForFaultA(const Mcpwm_IdType        McpwmId,
                                            const Mcpwm_ChannelIdType ChannelId,
                                            const Common_LevelType    Level);

/**
  * @brief       MCPWM set selected channel safe Status value for fault Group B(fault
                 input 2 and fault input 3).
  *
  * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
  * @param[in]  ChannelId: Select channel Id.
  * @param[in]  Level:     Safe Status level: low level/high level.
  *
  * @return none
  *
  */
void Mcpwm_SetChannelSafeStatusValForFaultB(const Mcpwm_IdType        McpwmId,
                                            const Mcpwm_ChannelIdType ChannelId,
                                            const Common_LevelType    Level);

/**
 * @brief       MCPWM output software control config Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  Config:     Software Control Config.
 *
 * @Note: This  function cannot be used when SYNCOSWC = MCPWM_UPDATE_PWM_SYN:
 * OUTSWCR register is updated with its buffer value only by PWM synchronization
 *
 * @return none
 *
 */
void Mcpwm_OutputSWCtrlConfig(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Mcpwm_OutputSWCtrlConfigType *const Config);

/**
 * @brief       MCPWM get match trigger flag Function:when any channel match trigger
 *              is generated, this flag is set by hardware.
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 *
 * @return flag Status
 *
 */
Common_FlagStatusType Mcpwm_GetMatchTriggerFlag(const Mcpwm_IdType McpwmId);

/**
 * @brief       MCPWM independent PWM channel config Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Independent PWM Output Channel Config.
 *
 * @return none
 *
 */
void Mcpwm_IndependentPwmChannelConfig(const Mcpwm_IdType                      McpwmId,
                                       const Mcpwm_PwmChannelConfigType *const ChannelConfig);

/**
 * @brief       MCPWM initialise independent PWM output config Function
 *
 * @param[in]  McpwmId:    Selected the MCPWM ID: MCPWM0_ID.
 * @param[in]  CounterId:  Selected Counter ID.
 * @param[in]  Config:     Independent PWM Output Config.
 *
 * @return none
 *
 */
void Mcpwm_OutputIndependentPwmConfig(const Mcpwm_IdType               McpwmId,
                                      const Mcpwm_CounterIdType        CounterId,
                                      const Mcpwm_PwmConfigType *const Config);

/**
 * @brief       MCPWM Complementary PWM channel config Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Complementary PWM Output Channel Config.
 *
 * @return none
 * @note channel(n) match value should in range of 1~MOD channel(n+1) match value should in
 *  range 0~MOD-1 in complementary asymmetric center-aligned PWM mode
 *
 */
void Mcpwm_ComplementaryPwmChannelConfig(const Mcpwm_IdType                          McpwmId,
                                         const Mcpwm_CompPwmChannelConfigType *const ChannelConfig);

/**
 * @brief       MCPWM initialise complementary PWM output config Function
 *
 * @param[in]  McpwmId:    Selected the MCPWM ID: MCPWM0_ID.
 * @param[in]  CounterId:  Selected Counter ID.
 * @param[in]  Config:     Complementary PWM Output Config.
 *
 * @return none
 * @note channel(n) match value should in range of 1~MOD channel(n+1) match value should in
 *  range 0~MOD-1 in complementary asymmetric center-aligned PWM mode
 *
 */
void Mcpwm_OutputComplementaryPwmConfig(const Mcpwm_IdType                   McpwmId,
                                        const Mcpwm_CounterIdType            CounterId,
                                        const Mcpwm_CompPwmConfigType *const Config);

/**
 * @brief   MCPWM initialise fault control config Function, which used in pwm mode
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Config:     Fault Control Config.
 *
 * @return none
 *
 */
void Mcpwm_FaultControlConfig(const Mcpwm_IdType                        McpwmId,
                              const Mcpwm_PwmFaultCtrlConfigType *const Config);

/**
 * @brief       MCPWM enable/disable that Software Trigger activate CNT regsister sync
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_SWTrigCNTSyncCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM enable/disable that Software Trigger activate wirte buffer regsister sync
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_SWTrigWRBUFSyncCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM PWM synchronization software trigger Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 *
 * @return none
 *
 */
void Mcpwm_SyncSoftwareTrigger(const Mcpwm_IdType McpwmId);

/**
 * @brief       MCPWM Output Software Control Register update mode select Function
 *
 * @param[in]  McpwmId:     Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  UpdateMode:  Update mode.
 *
 * @return none
 *
 */
void Mcpwm_OSWCUpdateModeSelect(const Mcpwm_IdType            McpwmId,
                                const Mcpwm_RegUpdateModeType UpdateMode);

/**
 * @brief       MCPWM CPWM half cycle reload enable/disable Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:  Select counter id for CPWM.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_CPWMHalfCycleReloadCmd(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                                  const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM CPWM full cycle reload enable/disable Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:  Select counter id for CPWM.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_CPWMFullCycleReloadCmd(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                                  const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM Set reload frequency Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:  Select counter id for CPWM.
 * @param[in]  Freq:       Reload frequency, max is 0x1F.
 *
 * @return none
 *
 */
void Mcpwm_SetReloadFreq(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                         const uint8 Freq);

/**
 * @brief       MCPWM Config Reload Param for selected pair of channels Function
 *
 * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:    Select counter id .
 * @param[in]  ReloadConfig: Pointer to reload param config struct.
 *
 * @return none
 *
 */
void Mcpwm_ReloadParamConfig(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                             const Mcpwm_ReloadConfigType *const ReloadConfig);

/**
 * @brief       MCPWM Reload Sync Config Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  CounterId:  Select counter id.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_ReloadEnable(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                        const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM INT mask/unmask Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:    Select interrupt type.
 * @param[in]  IntMask:    Mask/unmask .
 *
 * @return none
 *
 */
void Mcpwm_IntMask(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType,
                   const Common_IntMaskType IntMask);

/**
 * @brief       MCPWM INT Status clear Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:    Select interrupt type.
 *
 * @return none
 *
 */
void Mcpwm_IntClear(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType);

/**
 * @brief       MCPWM Get INT Status Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:    Select interrupt type.
 *
 * @return intStatus
 * @note   MCPWM_INT_ALL is invalid as input
 */
Common_IntStatusType Mcpwm_GetIntStatus(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType);

/**
 * @brief       MCPWM Get Fault detection flag Status of fault channel  Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select fault input channel:TIM_FAULT_CHANNEL_0,.. .
 *
 * @return intStatus
 *
 */
Common_IntStatusType Mcpwm_GetFaultStatus(const Mcpwm_IdType             McpwmId,
                                          const Mcpwm_FaultChannelIdType InputId);

/**
 * @brief       MCPWM fault Status clear Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:    Select fault input channel:MCPWM_FAULT_CHANNEL_0,.. .
 *
 * @return none
 *
 */
void Mcpwm_FaultStatusClear(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId);

/**
 * @brief       MCPWM any channel match trigger flag clear Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 *
 * @return none
 *
 */
void Mcpwm_MatchTriggerFlagClear(const Mcpwm_IdType McpwmId);

/**
 * @brief       MCPWM install interrupt callback function
 *
 * @param[in]  McpwmId:  Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  CbFun:    Callback function .
 *
 * @return none
 * @note   MCPWM_INT_ALL is invalid as input
 */
void Mcpwm_InstallCallBackFunc(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType,
                               Isr_CbFuncType *const CbFun);

/**
 * @brief       MCPWM config global timebase input function
 *
 * @param[in]  McpwmId:  Select the MCPWM ID: MCPWM0_ID
 *
 * @return none
 * @note
 */
void Mcpwm_ConfigGlobalTimeBaseInput(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd);
/**
 * @brief       MCPWM config global timebase output function
 *
 * @param[in]  McpwmId:  Select the MCPWM ID: MCPWM0_ID
 *
 * @return none
 * @note
 */
void Mcpwm_ConfigGlobalTimeBaseOutput(const Mcpwm_IdType            McpwmId,
                                      const Common_ControlStateType Cmd);

/**
 * @brief       MCPWM set Channel value mode  for selected channel
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  CVMode:     Select Channel value mode .
 *
 * @return none
 *
 */
void Mcpwm_SetChannelCVMode(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                            const Mcpwm_ChannelValueModeType CVMode);

/**
 * @brief       MCPWM Reload Mode Config Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ReloadMode: Select Reload Mode.
 *
 * @return none
 *
 */
void Mcpwm_ReloadModeConfig(const Mcpwm_IdType McpwmId, const Mcpwm_LoadModeType ReloadMode);
/** @} end of group Mcpwm_Public_FunctionDeclaration */

/** @} end of group MCPWM */

/** @} end of group Z20K48Ms_Peripheral_Driver */

#endif /* MCPWM_DRV_H */
