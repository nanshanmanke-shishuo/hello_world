/**************************************************************************************************/
/**
 * @file      : Tim_Drv.h
 * @brief     : Tim module driver header file
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef TIM_DRV_H
#define TIM_DRV_H

#include "common_drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup  TIM
 *  @{
 */

/** @defgroup TIM_Public_Types
 *  @{
 */

/**
 *  @brief TIM ID type definition
 */
typedef enum
{
#if (TIM_INSTANCE_NUM == 4U)
    TIM0_ID = 0U, /*!< TIM0  */
    TIM1_ID = 1U, /*!< TIM1  */
    TIM2_ID = 2U, /*!< TIM2  */
    TIM3_ID = 3U  /*!< TIM3  */
#else
    TIM0_ID = 0U, /*!< TIM0  */
    TIM1_ID = 1U, /*!< TIM1  */
    TIM2_ID = 2U  /*!< TIM2  */
#endif
} Tim_IdType;

/**
 *  @brief TIM Channel ID type definition
 */
typedef enum
{
    TIM_CHANNEL_0 = 0U, /*!< TIM Channel 0*/
    TIM_CHANNEL_1 = 1U, /*!< TIM Channel 1*/
    TIM_CHANNEL_2 = 2U, /*!< TIM Channel 2*/
    TIM_CHANNEL_3 = 3U, /*!< TIM Channel 3*/
    TIM_CHANNEL_4 = 4U, /*!< TIM Channel 4*/
    TIM_CHANNEL_5 = 5U, /*!< TIM Channel 5*/
    TIM_CHANNEL_6 = 6U, /*!< TIM Channel 6*/
    TIM_CHANNEL_7 = 7U  /*!< TIM Channel 7*/
} Tim_ChannelIdType;

/**
 * @brief Channel input/output mode Type definition
 */
typedef enum
{
    TIM_INPUT = 0U, /*!< TIM channel mode is input.*/
    TIM_OUTPUT = 1U /*!< TIM channel mode is output.*/
} Tim_ChannelModeType;

/**
 * @brief Channel debug mode Type definition
 */
typedef enum
{
    TIM_DEBUG_MODE_00 = 0U, /*!< TIM channel counter  stoped and CHF can be set,
                                            channels output are function mode.*/
    TIM_DEBUG_MODE_01 = 1U, /*!< TIM channel counter  stoped and CHF is not set,
                                           channel output are forced to output safe states.*/
    TIM_DEBUG_MODE_02 = 2U, /*!< TIM channel counter  stoped and CHF is not set,
                                           channel output are frozen.*/
    TIM_DEBUG_MODE_03 = 3U  /*!< TIM channel counter running and CHF can be set,
                                            channel output are function mode.*/
} Tim_ChannelDebugModeType;

/**
 * @brief Channel load  Type definition
 */
typedef enum
{
    TIM_LOAD_MANUAL = 0U, /*!< TIM channel manual load mode.*/
    TIM_LOAD_AUTO = 1U    /*!< TIM channel auto load mode.*/
} Tim_ChannelLoadModeType;

/**
 *  @brief TIM pin status type definition
 */
typedef enum
{
    TIM_LOW = 0U, /*!< Pin status is low  */
    TIM_HIGH = 1U /*!< Pin status is high  */
} Tim_PinStatusType;

/**
 * @brief Channel Quadrature Decode Mode Type definition
 */
typedef enum
{
    TIM_PHASE_ENCODE = 0U,    /*!< TIM select phase encoding mode.*/
    TIM_DIRECTION_ENCODE = 1U /*!< TIM select direction encoding mode.*/
} Tim_QuadratureDModeType;

/**
 *  @brief TIM Pair Channel ID type definition
 */
typedef enum
{
    TIM_PAIR_CHANNEL_0 = 0U, /*!< TIM pair 0 control channel0 and channel 1*/
    TIM_PAIR_CHANNEL_1 = 1U, /*!< TIM pair 1 control channel2 and channel 3*/
    TIM_PAIR_CHANNEL_2 = 2U, /*!< TIM pair 2 control channel4 and channel 5*/
    TIM_PAIR_CHANNEL_3 = 3U  /*!< TIM pair 3 control channel6 and channel 7*/
} Tim_PairIdType;

/**
 *  @brief TIM Clock Source type definition
 */
typedef enum
{
    TIM_CLK_SOURCE_CORE = 1U,     /*!< Core Clock as TIM Counter Clock*/
    TIM_CLK_SOURCE_FUNCTION = 2U, /*!< Function Clock as TIM Counter Clock*/
    TIM_CLK_SOURCE_EXTERNAL = 3U  /*!< External Clock as TIM Counter Clock*/
} Tim_ClkSourceType;

/**
 *  @brief TIM Clock Divide type definition
 */
typedef enum
{
    TIM_CLK_DIVIDE_1 = 0U,  /*!< TIM Clock Divide by 1*/
    TIM_CLK_DIVIDE_2 = 1U,  /*!< TIM Clock Divide by 2*/
    TIM_CLK_DIVIDE_4 = 2U,  /*!< TIM Clock Divide by 4*/
    TIM_CLK_DIVIDE_8 = 3U,  /*!< TIM Clock Divide by 8*/
    TIM_CLK_DIVIDE_16 = 4U, /*!< TIM Clock Divide by 16*/
    TIM_CLK_DIVIDE_32 = 5U, /*!< TIM Clock Divide by 32*/
    TIM_CLK_DIVIDE_64 = 6U, /*!< TIM Clock Divide by 64*/
    TIM_CLK_DIVIDE_128 = 7U /*!< TIM Clock Divide by 128*/
} Tim_ClkDivideType;

/**
 *  @brief TIM Counter Counting Mode type definition
 */
typedef enum
{
    TIM_COUNTING_UP = 0U,     /*!< TIM Up Counting Mode*/
    TIM_COUNTING_UP_DOWN = 1U /*!< TIM Up-Down Counting Mode*/
} Tim_CountingModeType;

/**
 *  @brief TIM Edge-Alignment Mode type definition
 */
typedef enum
{
    TIM_INPUT_DISABLED = 0U,     /*!< TIM input capture disabled*/
    TIM_INPUT_EDGE_RISING = 1U,  /*!< TIM input capture only on rising edge*/
    TIM_INPUT_EDGE_FAILING = 2U, /*!< TIM input capture only on failing edge*/
    TIM_INPUT_EDGE_BOTH = 3U     /*!< TIM input capture both on rising and failing edge*/
} Tim_EdgeAlignmentModeType;

/**
 *  @brief TIM Output Mode type definition
 */
typedef enum
{
    TIM_OUTPUT_NO_CHANGE = 0U,      /*!< TIM output ont change on match*/
    TIM_OUTPUT_TOGGLE = 1U,         /*!< TIM output toggle on match*/
    TIM_OUTPUT_INACTIVE_STATE = 2U, /*!< TIM output inactive state on match*/
    TIM_OUTPUT_ACTIVE_STATE = 3U    /*!< TIM output active state on match*/
} Tim_OutputModeType;

/**
 *  @brief TIM PWM mode type definition
 */
typedef enum
{
    TIM_PWM_DISABLED = 0U,       /*!< TIM pwm: disabled*/
    TIM_PWM_LOW_TRUE_PULSE = 1U, /*!< TIM pwm: force output to active state on match*/
    TIM_PWM_HIGH_TRUE_PULSE = 2U /*!< TIM pwm: force output to inactive state on match*/
} Tim_PwmModeType;

/**
 *  @brief TIM Polarity type definition
 */
typedef enum
{
    TIM_POL_ACTIVE_HIGH = 0U, /*!< TIM channel output polarity is active high:
                              Logic 1 is active state;
                              Logic 0 is inactive state;          */
    TIM_POL_ACTIVE_LOW = 1U   /*!< TIM channel output polarity is active low:
                              Logic 1 is inactive state;
                              Logic 0 is active state;            */
} Tim_PolarityType;

/**
 *  @brief TIM Phase Polarity type definition
 */
typedef enum
{
    TIM_NORMAL_POLARITY = 0U, /*!< normal polarity, the phase input will not be inverted before
                              identifying the rising and falling edges of this signal.*/

    TIM_INVERTED_POLARITY = 1U /*!< inverted polarity, the phase input will be inverted before
                               identifying the rising and falling edges of this signal.*/

} Tim_PhasePolarityType;

/**
 *  @brief TIM Dual Edge Capture Mode type definition
 */
typedef enum
{
    TIM_ONE_PULSE_CAPTURE = 0U,       /*!< one pulse capture in dual edge capture mode*/
    TIM_CONTINUOUS_PULSE_CAPTURE = 1U /*!< continuous pulse capture in dual edge capture mode*/
} Tim_DualEdgeCaptureModeTye;

/**
 *  @brief TIM channel input filter type definition, only available for channel 0/1/2/3
 */
typedef enum
{
    TIM_INPUT_FILTER_DISABLED = 0U, /*!< the channel input filter: disabled*/
    TIM_INPUT_FILTER_1 = 1U,        /*!< the channel input filter: 1*/
    TIM_INPUT_FILTER_2 = 2U,        /*!< the channel input filter: 2*/
    TIM_INPUT_FILTER_3 = 3U,        /*!< the channel input filter: 3*/
    TIM_INPUT_FILTER_4 = 4U,        /*!< the channel input filter: 4*/
    TIM_INPUT_FILTER_5 = 5U,        /*!< the channel input filter: 5*/
    TIM_INPUT_FILTER_6 = 6U,        /*!< the channel input filter: 6*/
    TIM_INPUT_FILTER_7 = 7U,        /*!< the channel input filter: 7*/
    TIM_INPUT_FILTER_8 = 8U,        /*!< the channel input filter: 8*/
    TIM_INPUT_FILTER_9 = 9U,        /*!< the channel input filter: 9*/
    TIM_INPUT_FILTER_10 = 10U,      /*!< the channel input filter: 10*/
    TIM_INPUT_FILTER_11 = 11U,      /*!< the channel input filter: 11*/
    TIM_INPUT_FILTER_12 = 12U,      /*!< the channel input filter: 12*/
    TIM_INPUT_FILTER_13 = 13U,      /*!< the channel input filter: 13*/
    TIM_INPUT_FILTER_14 = 14U,      /*!< the channel input filter: 14*/
    TIM_INPUT_FILTER_15 = 15U       /*!< the channel input filter: 15*/
} Tim_FilterType;

/**
 *  @brief TIM deadtime prescaler type define
 */
typedef enum
{
    TIM_PRESCALER_1 = 1U, /*!< divided the system clock by 1*/
    TIM_PRESCALER_4 = 2U, /*!< divided the system clock by 4*/
    TIM_PRESCALER_16 = 3U /*!< divided the system clock by 16*/
} Tim_DeadtimePrescalerType;

/**
 *  @brief TIM fault input ID type define
 */
typedef enum
{
    TIM_FAULT_CHANNEL_0 = 0U, /*!< fault input 0*/
    TIM_FAULT_CHANNEL_1 = 1U, /*!< fault input 1*/
    TIM_FAULT_CHANNEL_2 = 2U, /*!< fault input 2*/
    TIM_FAULT_CHANNEL_3 = 3U, /*!< fault input 3*/
    TIM_FAULT_CHANNEL_ALL = 4U
} Tim_FaultChannelIdType;

/**
 *  @brief TIM Fault Safe Output Status type definition
 */
typedef enum
{
    TIM_FAULT_INACTIVE_STATE = 0U, /*!< When the fault event is on-going
                                     , TIM output will be inactive state*/
    TIM_FAULT_TRI_STATE = 1U        /*!When the fault event is on-going
                                 ,TIM output will be tri-stated*/
} Tim_FaultSafeStateType;

/**
 *  @brief TIM Fault Clear Mode type definition
 */
typedef enum
{
    TIM_FAULT_MANUAL_CLEAR = 0U, /*!< manual fault clear mode*/
    TIM_FAULT_AUTO_CLEAR = 1U    /*!< automatical fault clear mode*/
} Tim_FaultClearModeType;

/**
 *  @brief TIM CNTINT OUTSWCR register update Mode type definition
 */
typedef enum
{
    TIM_UPDATE_SYSTEM_CLK = 0U, /*!< update on all rising edge of the system clock*/
    TIM_UPDATE_PWM_SYN = 1U     /*!< update only by PWM synchronization*/
} Tim_RegUpdateModeType;

/**
 *  @brief TIM Reload Mode type definition
 */
typedef enum
{
    TIM_RELOAD_FULL_CYCLE = 0U,   /*!< full cycle reload opportunity, when TIM
                                       counter reaches the value of MOD       */
    TIM_RELOAD_HALF_CYCLE = 1U,   /*!< half cycle reload opportunity, when HCSEL
                                  enabled and TIM reaches the value of HCV*/
    TIM_RELOAD_CHANNEL_MATCH = 2U /*!< channel match reload opportunity, when CHnSel
                                   is enabled and TIM counter reaches the value of CCV(n)*/
} Tim_ReloadModeType;

/**
 *  @brief TIM Interrupt type definition
 */
typedef enum
{
    TIM_INT_CH0 = 0U,    /*!< channel 0 INT*/
    TIM_INT_CH1 = 1U,    /*!< channel 1 INT*/
    TIM_INT_CH2 = 2U,    /*!< channel 2 INT*/
    TIM_INT_CH3 = 3U,    /*!< channel 3 INT*/
    TIM_INT_CH4 = 4U,    /*!< channel 4 INT*/
    TIM_INT_CH5 = 5U,    /*!< channel 5 INT*/
    TIM_INT_CH6 = 6U,    /*!< channel 6 INT*/
    TIM_INT_CH7 = 7U,    /*!< channel 7 INT*/
    TIM_INT_RLD = 8U,    /*!< reload INT*/
    TIM_INT_TO = 9U,     /*!< timer overflow INT*/
    TIM_INT_FAULT = 10U, /*!< fault INT*/
    TIM_INT_ALL = 11U
} Tim_IntType;

/**
 *  @brief TIM active status type definition
 */
typedef enum
{
    TIM_INACTIVE_STATE = 0U, /*!< channel status is inactive*/
    TIM_ACTIVE_STATE = 1U    /*!< channel status is active*/
} Tim_OutputStatusType;

/**
 *  @brief TIM TOFDIR flag set mode  definition
 */
typedef enum
{
    TIM_QDTOF_CNTINITSET = 0U, /*the TOF flag is set on the bottom of counting
                               when counter value change from CNTINIT to MOD value.*/
    TIM_QDTOF_MODSET = 1U      /* the TOF flag is set on the top of counting when counter value
                                                           change from MOD to CNTINIT value*/
} Tim_QuadTOFSetModeType;

/**
 *  @brief TIM counter direction mode  definition
 */
typedef enum
{
    TIM_QUADCOUNTING_DOWN = 0U, /* the counter counting direction is counting down.*/
    TIM_QUADCOUNTING_UP = 1U    /* the counter counting direction is counting up*/
} Tim_QuadCounterModeType;

/**
 *  @brief TIM input capture channel config struct definition
 */
typedef struct
{
    Tim_ChannelIdType         ChannelId;  /*!< channel id */
    Tim_EdgeAlignmentModeType EdgeConfig; /*!< edge-alignment mode */
    Tim_FilterType            Filter;     /*!< This member is not effective. To enable the
                                             filter function, please call Tim_SetInputFilter() after
                                             Tim_StartCounter() */
    Common_ControlStateType ResetEnable;  /*!< enable function that counter reset
                                      when capture counter to CCV */
} Tim_InputChannelConfigType;

/**
 *  @brief TIM input capture global config struct definition
 */
typedef struct
{
    uint8                       NumChannels;   /*!< channel number*/
    uint16                      MaxCounterVal; /*!< max counter value*/
    Tim_InputChannelConfigType *InputChConfig; /*!< input config for every channel*/
} Tim_InputCaptureConfigType;

/**
 *  @brief TIM dual edge capture channel config struct definition
 */
typedef struct
{
    Tim_PairIdType            PairId;           /*!< pair id */
    Tim_EdgeAlignmentModeType MainEdgeConfig;   /*!< main channel edge alignment mode*/
    Tim_EdgeAlignmentModeType SecondEdgeConfig; /*!< second channel edge alignment mode*/
    Tim_FilterType            Filter;           /*!< This member is not effective. To enable the
                                                    filter function, please call Tim_SetInputFilter() after
                                                    Tim_StartCounter() */
    Tim_DualEdgeCaptureModeTye CaptureMode;     /*!< capture mode: one pulse; continuous*/
} Tim_DualEdgeChannelConfigType;

/**
 *  @brief TIM dual edge capture global config struct definition
 */
typedef struct
{
    uint8                          NumPairs;      /*!< pair number */
    uint16                         MaxCounterVal; /*!< max counter value */
    Tim_DualEdgeChannelConfigType *Config;        /*!< dual edge config for each channel */
} Tim_DualEdgeCaptureConfigType;

/**
 *  @brief TIM output compare channel config struct definition
 */
typedef struct
{
    Tim_ChannelIdType  ChannelId;      /*!< channel id */
    Tim_OutputModeType OutputMode;     /*!< output mode:
                                                      - no change
                                                      - toggle
                                                      - inactive
                                                      - active
                                      */
    Tim_PolarityType Polarity;         /*!< polarity:
                                                   - TIM_POL_ACTIVE_HIGH
                                                   - TIM_POL_ACTIVE_LOW
                                      */
    uint16               CompareValue; /*!< compare value*/
    Tim_OutputStatusType InitStatus;   /*!< init output status*/
} Tim_OutputCompareChannelConfigType;

/**
 *  @brief TIM output compare global config struct definition
 */
typedef struct
{
    uint8                   NumChannels;       /*!< channel number */
    uint16                  MaxCounterVal;     /*!< max counter value */
    Common_ControlStateType InitTriggerEnable; /*!< init trigger Cmd: enable/disable*/
    Common_ControlStateType
        FaultCtrlChannelEnable; /*!< fault ctrl function enable/disable for each pair*/
    Tim_OutputCompareChannelConfigType *OutputConfig; /*!< output config for each channel*/
} Tim_OutputCompareConfigType;

/**
 *  @brief TIM software control output config struct definition
 */
typedef struct
{
    Tim_PolarityType        Polarity; /*!< polarity: TIM_POL_ACTIVE_HIGH; TIM_POL_ACTIVE_LOW */
    Common_ControlStateType OutputSWCtrlEnable;  /*!< SW control output Cmd: enable/disable */
    Common_ControlStateType ComplementaryEnable; /*!< Complementary mode Cmd: enable/disable */
    Common_LevelType        OutputSWCtrlVal;     /*!< SW control output value*/
} Tim_OutputSWCtrlConfigType;

/**
 *  @brief TIM fault control channel config struct definition
 */
typedef struct
{
    Tim_FaultChannelIdType InputChannel; /*!< input channel id */
    Common_ControlStateType
        FaultInputChannelEnable; /*!< fault input enable for each fault channel */
    Common_ControlStateType
        FaultInputFilterEnable;          /*!< fault input filter enable for each fault channel */
    Tim_PolarityType FaultInputPolarity; /*!< fault input polarity for each fault channel */
} Tim_FaultChannelConfigType;

/**
 *  @brief TIM fault control config struct definition
 */
typedef struct
{
    uint8                       NumFaultInputChannels; /*!< fault input channel number */
    Common_ControlStateType     FaultCtrlEnable;       /*!< fault control func enable */
    Tim_FilterType              FaultFilterValue;      /*!< fault filter value */
    Tim_FaultSafeStateType      Status;                /*!< fault safe output status type */
    Tim_FaultClearModeType      FaultClearMode;        /*!< fault clear mode type */
    Tim_FaultChannelConfigType *FaultChannelConfig;
    /*!< fault config for all fault channel*/
} Tim_PwmFaultCtrlConfigType;

/**
 *  @brief TIM PWM output channel config struct definition
 */
typedef struct
{
    Tim_ChannelIdType ChannelId;     /*!< channel id */
    Tim_PwmModeType   PwmModeConfig; /*!< pwm mode: disable; low-true-pulse; high-true-pulse*/
    Tim_PolarityType  Polarity;      /*!< polarity: TIM_POL_ACTIVE_HIGH; TIM_POL_ACTIVE_LOW*/
    uint16            CompareValue;  /*!< compare value*/
    Common_ControlStateType
        FaultCtrlChannelEnable; /*!< fault ctrl function enable/disable for each channel*/
    Common_ControlStateType
        CcvUpdateEnable; /*!< ccv sync function enable/disable for each channel*/
} Tim_PwmChannelConfigType;

/**
 *  @brief TIM PWM output global config struct definition
 */
typedef struct
{
    uint8                     NumChannels;   /*!< channel number */
    uint16                    MinCounterVal; /*!< min counter value */
    uint16                    MaxCounterVal; /*!< max counter value */
    Tim_PwmChannelConfigType *PwmChConfig;   /*!< pwm config for each channel */
} Tim_PwmConfigType;

/**
 *  @brief TIM complementary PWM output channel config struct definition
 */
typedef struct
{
    Tim_PairIdType          PairId;        /*!< pair id */
    Tim_PwmModeType         PwmModeConfig; /*!< pwm mode: disable; low-true-pulse; high-true-pulse*/
    Tim_PolarityType        Polarity;      /*!< polarity: TIM_POL_ACTIVE_HIGH; TIM_POL_ACTIVE_LOW*/
    uint16                  MainCompareValue;   /*!< main channel compare value*/
    uint16                  SecondCompareValue; /*!< second channel compare value*/
    Common_ControlStateType DeadtimeEnable; /*!< deadtime function enable/disable for each pair*/
    Common_ControlStateType
        FaultCtrlChannelEnable;              /*!< fault ctrl function enable/disable for each pair*/
    Common_ControlStateType CcvUpdateEnable; /*!< ccv sync function enable/disable for each pair*/
} Tim_CompPwmChannelConfigType;

/**
 *  @brief TIM complementary PWM output global config struct definition
 */
typedef struct
{
    uint8                         NumPairs;          /*!< pair id */
    uint16                        MinCounterVal;     /*!< min Counter val*/
    uint16                        MaxCounterVal;     /*!< max Counter val*/
    Tim_DeadtimePrescalerType     DeadTimePrescaler; /*!< deadtime prescaler*/
    uint8                         DeadTimeVal;       /*!< deadtime value*/
    Tim_CompPwmChannelConfigType *CPwmChConfig; /*!< complementary pwm config for each channel*/
} Tim_CompPwmConfigType;

/**
 *  @brief TIM channel config for channel match reload mode
 */
typedef struct
{
    Tim_ChannelIdType       ChannelId;          /*!< channel id */
    Common_ControlStateType ChannelMatchEnable; /*!< channel match function Enable*/
} Tim_ChannelMatchConfigType;

/**
 *  @brief TIM reload config struct definition
 */
typedef struct
{
    Tim_ReloadModeType ReloadMode;                  /*!< reload mode:
                                                    - full cycle;
                                                    - half cycle;
                                                    - channel match */
    uint8                       LoadFrequency;      /*!< load frequency  */
    uint8                       NumChannels;        /*!< channel number */
    uint16                      HalfReloadValue;    /*!< channel number */
    Tim_ChannelMatchConfigType *ChannelMatchConfig; /*!< half cycle reload value*/
} Tim_ReloadConfigType;

/**
 *  @brief TIM register sync config struct define
 */
typedef struct
{
    Tim_RegUpdateModeType   CntinitSync;         /*!< Configure CNTINIT sync*/
    Tim_RegUpdateModeType   OutswcSync;          /*!< Configure OUTSWC sync*/
    Common_ControlStateType SyncSWTriggerEnable; /*!< Enable/Disable software trigger sync*/
    Common_ControlStateType SyncReloadEnable;    /*!< Enable/Disable reload sync*/
    Tim_ReloadConfigType   *ReloadConfig;        /*!< Configure reload params*/
} Tim_PwmSyncConfigType;

/**
 *  @brief TIM quadrature ctrl config struct definition
 */
typedef struct
{
    Tim_QuadratureDModeType Mode;                    /*!< Quadrature Decode Mode Select*/
    Tim_PhasePolarityType   PolarityA;               /*!< Phase A input polarity*/
    Tim_PhasePolarityType   PolarityB;               /*!< Phase B input polarity*/
    Common_ControlStateType PhaseAInputFilterEnable; /*!< Phase A input filter enable*/
    Tim_FilterType          FilterA;                 /*!< Phase A input Filter value*/
    Common_ControlStateType PhaseBInputFilterEnable; /*!< Phase B input Filter enable*/
    Tim_FilterType          FilterB;                 /*!< Phase B input Filter value*/
} Tim_QuadratureCtrlConfigType;

/** @} end of group TIM_Public_Types definitions */

/** @defgroup TIM_Public_Constants
 *  @{
 */

/** @} end of group TIM_Public_Constants */

/** @defgroup TIM_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief       Init TIMER Counter with initial value and max value
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InitialVal:   Counter init value.
 * @param[in]  MaxVal:       Counter max value, also named mod value.
 *
 * @return none
 *
 */
void Tim_InitCounter(const Tim_IdType TimId, const uint16 InitialVal, const uint16 MaxVal);

/**
 * @brief       TIM Start counter with clock configuration
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ClkSource:    Select TIM clock source:
 *                                  - TIM_CLK_SOURCE_CORE
 *                                  - TIM_CLK_SOURCE_FUNCTION
 *                                  - TIM_CLK_SOURCE_EXTERNAL
 * @param[in]  Divider:      Select TIM clock Divider.
 *
 * @return none
 *
 */
void Tim_StartCounter(const Tim_IdType TimId, const Tim_ClkSourceType ClkSource,
                      const Tim_ClkDivideType Divider);

/**
 * @brief       TIM Stop counter
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_StopCounter(const Tim_IdType TimId);

/**
 * @brief       TIM Global Time Base Output enable
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_GlobalTimebaseOutputCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Global Time Base Input enable
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_GlobalTimebaseInputCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Global load mechanism OK
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_GlobalLoadOutputCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Global load mechanism enable
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 * @param[in]  LoadMode:     Load mode.
 *
 * @return none
 *
 */

void Tim_GlobalLoadCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd,
                       const Tim_ChannelLoadModeType LoadMode);

/**
 * @brief       TIM enable channel signal posedge trigger Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalPosedgeTrigEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM disable channel signal posedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalPosedgeTrigDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM enable channel signal negedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalNegedgeTrigEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM disable channel signal negedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalNegedgeTrigDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM enable channel signal center trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalCenterTrigEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM disable channel signal center trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalCenterTrigDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       Tim Set Counter Init Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InitialVal:   Counter init value.
 *
 * @return none
 *
 */
void Tim_SetCounterInitialVal(const Tim_IdType TimId, const uint16 InitialVal);

/**
 * @brief       TIM Load Counter Init Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_LoadCounterInitialVal(const Tim_IdType TimId);

/**
 * @brief       TIM Get Counter Value Function
 *
 * @param[in]  TimId:  Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return counter value
 *
 */
uint16 Tim_GetCounterVal(const Tim_IdType TimId);

/**
 * @brief       Tim Get Counter Init Value Function
 *
 * @param[in]  TimId:        Select the Tim ID: Tim0_ID, Tim1_ID, ... .
 *
 * @return Counter Init Value
 *
 */
uint16 Tim_GetCounterInitialVal(const Tim_IdType TimId);

/**
 * @brief       TIM Set Counter Mod Value Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ModVal:   Counter MOD value.
 *
 * @return none
 *
 */
void Tim_SetCounterModVal(const Tim_IdType TimId, const uint16 ModVal);

/**
 * @brief       TIM Set Counter Mod Dither Value Function
 *
 * @param[in]  TimId:         Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ModDitherVal:  Counter MOD Dither value.
 *
 * @return none
 * @note The range of ModDitherVal is 0~0x1F
 */
void Tim_SetCounterModDitherVal(const Tim_IdType TimId, const uint16 ModDitherVal);

/**
 * @brief       TIM Get Counter MOD Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Counter MOD Value
 *
 */
uint16 Tim_GetCounterModVal(const Tim_IdType TimId);

/**
 * @brief       TIM Set  Capture and Compare Value Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:Select channel ID.
 * @param[in]  CCVal:    Capture and Compare Value.
 *
 * @return none
 *
 */
void Tim_SetCCVal(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId, const uint16 CCVal);

/**
 * @brief       TIM Set Compare Dither Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel ID.
 * @param[in]  CcDitherVal:  Compare Dither Value.
 *
 * @return none
 * @note The range of CcDitherVal is 0~0x1F
 *
 */
void Tim_SetCVDitherVal(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                        const uint16 CcDitherVal);

/**
 * @brief       TIM Get Capture and Compare Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel ID.
 *
 * @return Capture and Compare Value
 *
 */
uint16 Tim_GetCCVal(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM Set  Half Cycle Value Function
 *
 * @param[in]  TimId:   Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  HcVal:   Half Cycle value.
 *
 * @return none
 *
 */
void Tim_SetHCVal(const Tim_IdType TimId, const uint16 HcVal);

/**
 * @brief       TIM Get Half Cycle Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Half Cycle Value
 *
 */
uint16 Tim_GetHCVal(const Tim_IdType TimId);

/**
 * @brief       TIM Set  Output Software Control Register Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  SwCtrlCmd: Output Software Control Cmd.
 *
 * @return none
 *
 */
void Tim_SetOutputSwControl(const Tim_IdType TimId, const uint8 SwCtrlCmd);

/**
 * @brief       TIM Set  Output Software Control Value Register Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  SwCtrlVal: Output Software Control value.
 *
 * @return none
 *
 */
void Tim_SetOutputSwCtrlVal(const Tim_IdType TimId, const uint8 SwCtrlVal);

/**
 * @brief       TIM Get Output Software Control Register Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return     Output Software Control Cmd.
 *
 */
uint8 Tim_GetOutputSwControl(const Tim_IdType TimId);

/**
 * @brief       TIM Get Output Software Control Register Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return     Output Software Control Value.
 *
 */
uint8 Tim_GetOutputSwCtrlVal(const Tim_IdType TimId);

/**
 * @brief       TIM 16-bit Counter Counting Mode Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  CntMode:  Counting Mode Param.
 *
 * @return none
 *
 */
void Tim_CountingModeConfig(const Tim_IdType TimId, const Tim_CountingModeType CntMode);

/**
 * @brief       TIM Initialize the channels output Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_InitChannelsOutput(const Tim_IdType TimId);

/**
 * @brief       TIM Set input filter Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Filter:       Filter value.
 *
 * @return none
 *
 */
void Tim_SetInputFilter(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                        const Tim_FilterType Filter);

/**
 * @brief       TIM initialise input capture mode config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Input Capture Config.
 *
 * @return none
 *
 */
void Tim_InputCaptureInit(const Tim_IdType TimId, const Tim_InputCaptureConfigType *const Config);

/**
 * @brief       TIM initialise dual edge capture mode config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Dual Edge Capture Config.
 *
 * @return none
 *
 */
void Tim_DualEdgeCaptureInit(const Tim_IdType                           TimId,
                             const Tim_DualEdgeCaptureConfigType *const Config);

/**
 * @brief       TIM initialise output compare mode config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Output Compare Config.
 *
 * @return none
 *
 */
void Tim_OutputCompareInit(const Tim_IdType TimId, const Tim_OutputCompareConfigType *const Config);

/**
 * @brief       TIM output software control config Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select Channel Id.
 * @param[in]  Config:    Software Control Config.
 *
 * @return none
 *
 */
void Tim_OutputSWCtrlConfig(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                            const Tim_OutputSWCtrlConfigType *const Config);

/**
 * @brief       TIM enable channel output Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelOutputEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM disable channel output Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelOutputDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId);

/**
 * @brief       TIM Set match trigger Cmd enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_ChannelMatchTriggerCmd(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                                const Common_ControlStateType Cmd);

/**
 * @brief       TIM Set init trigger Cmd enable/disable Function
 *
 * @param[in]  TimId:   Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:     Enable/disable.
 *
 * @return none
 *
 */
void Tim_InitTriggerCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM get match trigger flag Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return flag status
 *
 */
Common_FlagStatusType Tim_GetMatchTriggerFlag(const Tim_IdType TimId);

/**
 * @brief       TIM get channel0 pwm trigger flag Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return flag status
 *
 */
Common_FlagStatusType Tim_GetChannel0PWMTriggerFlag(const Tim_IdType TimId);

/**
 * @brief       TIM get channel1 pwm trigger flag Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return flag status
 *
 */
Common_FlagStatusType Tim_GetChannel1PWMTriggerFlag(const Tim_IdType TimId);

/**
 * @brief       TIM initialise center-aligned PWM output config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Center-aligned PWM Output Config.
 *
 * @return none
 *
 */
void Tim_OutputCenterAlignedPwmConfig(const Tim_IdType               TimId,
                                      const Tim_PwmConfigType *const Config);

/**
 * @brief       TIM initialise edge-aligned PWM output config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Edge-aligned PWM Output Config.
 *
 * @return none
 *
 */
void Tim_OutputEdgeAlignedPwmConfig(const Tim_IdType TimId, const Tim_PwmConfigType *const Config);

/**
 * @brief       TIM initialise complementary PWM output config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Complementary PWM Output Config.
 *
 * @return none
 *
 */
void Tim_OutputComplementaryPwmConfig(const Tim_IdType                   TimId,
                                      const Tim_CompPwmConfigType *const Config);

/**
 * @brief       TIM set fault input filter enable/disable for selected input channel
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Tim_FaultFilterCmd(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId,
                        const Common_ControlStateType Cmd);

/**
 * @brief       TIM set fault input channel polarity for selected input channel
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Pol:       Fault input channel polarity.
 *
 * @return none
 *
 */
void Tim_SetFaultInputPolarity(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId,
                               const Tim_PolarityType Pol);

/**
 * @brief       TIM set fault input enable/disable for selected input channel
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Tim_FaultInputCmd(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId,
                       const Common_ControlStateType Cmd);

/**
 * @brief   TIM initialise fault control config Function, which used in pwm mode
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Fault Control Config.
 *
 * @return none
 *
 */
void Tim_FaultControlConfig(const Tim_IdType TimId, const Tim_PwmFaultCtrlConfigType *const Config);

/**
 * @brief       TIM initialise fault control config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/Disable.
 *
 * @return none
 *
 */
void Tim_FaultControlCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Software Trigger Sync Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/Disable.
 *
 * @return none
 *
 */
void Tim_SWTriggerSyncCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Reload Sync Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/Disable.
 *
 * @return none
 *
 */
void Tim_ReloadSyncCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM PWM synchronization software trigger Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_SyncSoftwareTrigger(const Tim_IdType TimId);

/**
 * @brief       TIM CNTINT update mode select Function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  UpdateMode:  Update mode.
 *
 * @return none
 *
 */
void Tim_CNTINITUpdateModeSelect(const Tim_IdType TimId, const Tim_RegUpdateModeType UpdateMode);

/**
 * @brief       TIM Output Software Control Register update mode select Function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  UpdateMode:  Update mode.
 *
 * @return none
 *
 */
void Tim_OSWCUpdateModeSelect(const Tim_IdType TimId, const Tim_RegUpdateModeType UpdateMode);

/**
 * @brief       Enable/Disable TIM CCV register update function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_CCVUpdateCmd(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                      const Common_ControlStateType Cmd);

/**
 * @brief       TIM Reload Param Config Function
 *
 * @param[in]  TimId:         Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  reloadConfig:  Reload param.
 *
 * @return none
 *
 */
void Tim_ReloadParamConfig(const Tim_IdType TimId, const Tim_ReloadConfigType *const ReloadConfig);

/**
 * @brief       TIM Set channel match reload Cmd enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_ChannleMatchReloadCmd(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                               const Common_ControlStateType Cmd);

/**
 * @brief       TIM PWM Sync Configure Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  SyncConfig:   Pointer to sync configure struct.
 *
 * @return none
 *
 */
void Tim_SyncConfig(const Tim_IdType TimId, const Tim_PwmSyncConfigType *const SyncConfig);

/**
 * @brief       TIM Quadrature Ctrl Configure Function
 *
 * @param[in]  TimId:            Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  QuadratureConfig: Pointer to quadrature configure struct.
 *
 * @return none
 *
 */
void Tim_QuadratureCtrlConfig(const Tim_IdType                          TimId,
                              const Tim_QuadratureCtrlConfigType *const QuadratureConfig);

/**
 * @brief       TIM INT DMA enable/disable Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select channel ID.
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Tim_DMACtrl(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                 const Common_ControlStateType Cmd);

/**
 * @brief       TIM Quadrature Decode Mode Select Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Mode:     PHASE, DIRECTION.
 *
 * @return none
 *
 */
void Tim_SetQuadratureDecodeMode(const Tim_IdType TimId, const Tim_QuadratureDModeType Mode);

/**
 * @brief       TIM Set Phase A input polarity Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Polarity:  TIM_NORMAL_POLARITY, TIM_INVERTED_POLARITY.
 *
 * @return none
 *
 */
void Tim_SetPhaseAPolarity(const Tim_IdType TimId, const Tim_PhasePolarityType Polarity);

/**
 * @brief       TIM Set Phase B input polarity Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Polarity:   TIM_NORMAL_POLARITY, TIM_INVERTED_POLARITY.
 *
 * @return none
 *
 */
void Tim_SetPhaseBPolarity(const Tim_IdType TimId, const Tim_PhasePolarityType Polarity);

/**
 * @brief       TIM quadrature enable/disable Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/disable.
 *
 * @return none
 *
 */
void Tim_QuadRatureCtrl(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Phase A input filter enable/disable Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/disable.
 *
 * @return none
 *
 */
void Tim_PhaseAInputFilterCtrl(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM Phase B input filter enable/disable Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/disable.
 *
 * @return none
 *
 */
void Tim_PhaseBInputFilterCtrl(const Tim_IdType TimId, const Common_ControlStateType Cmd);

/**
 * @brief       TIM get channel input/output status function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:   Select channel ID.
 * @param[in]  ChannelMode: Channel input/output mode .
 * @return tim pin input/output status
 *
 */
Tim_PinStatusType Tim_GetChannelPinStatus(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                                          const Tim_ChannelModeType ChannelMode);

/**
 * @brief       TIM INT mask/unmask Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  IntMask:  Mask/unmask .
 *
 * @return none
 *
 */
void Tim_IntMask(const Tim_IdType TimId, const Tim_IntType IntType,
                 const Common_IntMaskType IntMask);

/**
 * @brief       TIM INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return none
 *
 */
void Tim_IntClear(const Tim_IdType TimId, const Tim_IntType IntType);

/**
 * @brief       TIM Get INT status Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return intstatus
 * @note   TIM_INT_ALL is  invalid as input .
 */
Common_IntStatusType Tim_GetIntStatus(const Tim_IdType TimId, const Tim_IntType IntType);

/**
 * @brief       TIM Get Counter Overflow Status In Quadrature Decode Mode Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Counter Overflow Status
 *
 */
Tim_QuadTOFSetModeType Tim_GetCounterOverflowStatus(const Tim_IdType TimId);

/**
 * @brief       TIM Get Counter Direction In Quadrature Decode Mode Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Direction In Quadrature Decode Mode
 *
 */
Tim_QuadCounterModeType Tim_GetCounterDirectionStatus(const Tim_IdType TimId);

/**
 * @brief       TIM Get Fault detection flag status of fault channel  Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InputId:  Select fault input channel Id.
 *
 * @return intstatus
 *
 */
Common_IntStatusType Tim_GetFaultStatus(const Tim_IdType             TimId,
                                        const Tim_FaultChannelIdType InputId);

/**
 * @brief       TIM fault status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InputId:  Select fault input channel Id.
 *
 * @return none
 *
 */
void Tim_FaultStatusClear(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId);

/**
 * @brief       TIM match trigger clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_MatchTriggerClear(const Tim_IdType TimId);

/**
 * @brief       TIM channel0 pwm trigger clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_Channel0PWMTriggerClear(const Tim_IdType TimId);

/**
 * @brief       TIM channel1 pwm trigger clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_Channel1PWMTriggerClear(const Tim_IdType TimId);

/**
 * @brief       TIM Install Call Back Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  CbFun:    Callback function .
 *
 * @return none
 * @note   TIM_INT_ALL is  invalid as input .
 */
void Tim_InstallCallBackFunc(const Tim_IdType TimId, const Tim_IntType IntType,
                             Isr_CbFuncType *const CbFun);

/**
 * @brief       Set TIM half Reload type
 *
 * @param[in]  TimId:            Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:              Enable/disable.
 * @param[in]  HalfReloadValue:  Half Cycle Reload Value.
 *
 * @return none
 *
 */
void Tim_SetHalfReload(const Tim_IdType TimId, const Common_ControlStateType Cmd,
                       const uint16 HalfReloadValue);
/**
 * @brief     TIM Global debug mode config
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  DbgMode:      Debug mode.
 *
 * @return none
 *
 */
void Tim_DeBugModeControl(const Tim_IdType TimId, const Tim_ChannelDebugModeType DbgMode);

/** @} end of group TIM_Public_FunctionDeclaration */

/** @}end of group TIM  */

/** @}end of group Z20K148MS_Peripheral_Driver */

#endif /* TIM_DRV_H */
