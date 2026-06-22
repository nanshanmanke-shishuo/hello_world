/*************************************************************************************************/
/**
 * @file      : Adc_Drv.h
 * @brief     : ADC module driver header code
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef ADC_DRV_H
#define ADC_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ADC
 *  @{
 */

/** @defgroup Adc_Public_MacroDefinition
 *  @{
 */

/**
 * @brief ADC data register mask
 */
#define ADC_RESULT_NUM_DATA_BITS      (13U)
#define ADC_RESULT_NUM_CHANNEL_BITS   (6U)
#define ADC_RESULT_NUM_GROUP_BITS     (3U)
#define ADC_RESULT_NUM_TIMESTAMP_BITS (10U)

/** @} end of group Adc_Public_MacroDefinition */

/** @defgroup Adc_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief ADC ID type definition
 *
 *  @note For Z20K148MS series (including Z20K146MS), all ADC0, ADC1 and ADC2 are available
 *
 *  @note For Z20K148MB series (including Z20K146MB), only ADC0 is available
 *
 */
typedef enum
{
    ADC0_ID = 0U, /*!< ADC0 */

#if (ADC_INSTANCE_NUM > 1U)
    ADC1_ID = 1U, /*!< ADC1 */
    ADC2_ID = 2U  /*!< ADC2 */
#endif
} Adc_IdType;

/**
 *  @brief ADC FIFO ID type definition
 */
typedef enum
{
    ADC_FIFO0_ID = 0U, /*!< ADC FIFO 0 */
    ADC_FIFO1_ID = 1U  /*!< ADC FIFO 1 */
} Adc_FifoIdType;

/**
 *  @brief ADC resolution type definition
 */
typedef enum
{
    ADC_RESOLUTION_12BIT = 0U, /*!< ADC 12-bit resolution */
    ADC_RESOLUTION_10BIT = 1U, /*!< ADC 10-bit resolution */
    ADC_RESOLUTION_8BIT = 2U,  /*!< ADC 8-bit resolution */
    ADC_RESOLUTION_6BIT = 3U   /*!< ADC 6-bit resolution */
} Adc_ResolutionType;

/**
 *  @brief ADC group ID definition
 */
typedef enum
{
    ADC_GROUP0 = 0U,    /*!< ADC group ID is 0*/
    ADC_GROUP1 = 1U,    /*!< ADC group ID is 1*/
    ADC_GROUP2 = 2U,    /*!< ADC group ID is 2*/
    ADC_GROUP3 = 3U,    /*!< ADC group ID is 3*/
    ADC_GROUP4 = 4U,    /*!< ADC group ID is 4*/
    ADC_GROUP5 = 5U,    /*!< ADC group ID is 5*/
    ADC_GROUP_INJT = 6U /*!< ADC injection group*/
} Adc_GroupIdType;

/**
 *  @brief ADC interrupt type definition
 */
typedef enum
{
    ADC_FWM0_INT = 0U,        /*!< ADC fifo0 watermark interrupt */
    ADC_FWM1_INT = 1U,        /*!< ADC fifo1 watermark interrupt */
    ADC_FOF0_INT = 2U,        /*!< ADC fifo0 overflow interrupt */
    ADC_FOF1_INT = 3U,        /*!< ADC fifo1 overflow interrupt */
    ADC_AWDG_INT = 4U,        /*!< ADC compare interrupt */
    ADC_NORM_ABORT_INT = 5U,  /*!< ADC normal group abort interrupt */
    ADC_INJT_ABORT_INT = 6U,  /*!< ADC injection group abort interrupt */
    ADC_SELFT_S_COM_INT = 7U, /*!< ADC self-test algorithm s complete */
    ADC_TC_ERR_INT = 8U,      /*!< ADC trigger conflict error interrupt*/
    ADC_SCOM0_INT = 9U,       /*!< ADC group0 sequence complete */
    ADC_SCOM1_INT = 10U,      /*!< ADC group1 sequence complete */
    ADC_SCOM2_INT = 11U,      /*!< ADC group2 sequence complete */
    ADC_SCOM3_INT = 12U,      /*!< ADC group3 sequence complete */
    ADC_SCOM4_INT = 13U,      /*!< ADC group4 sequence complete */
    ADC_SCOM5_INT = 14U,      /*!< ADC group5 sequence complete */
    ADC_SCOM_INJT_INT = 15U,  /*!< ADC injection group sequence complete */
    ADC_CCOM0_INT = 16U,      /*!< ADC group0 conversion complete */
    ADC_CCOM1_INT = 17U,      /*!< ADC group1 conversion complete */
    ADC_CCOM2_INT = 18U,      /*!< ADC group2 conversion complete */
    ADC_CCOM3_INT = 19U,      /*!< ADC group3 conversion complete */
    ADC_CCOM4_INT = 20U,      /*!< ADC group4 conversion complete */
    ADC_CCOM5_INT = 21U,      /*!< ADC group5 conversion complete */
    ADC_CCOM_INJT_INT = 22U,  /*!< ADC injection group conversion complete */
    ADC_INT_ALL = 23U         /*!< All ADC interrupt flags */
} Adc_IntType;

/**
 *  @brief ADC status type definition
 */
typedef enum
{
    ADC_STATUS_FWM0_INT = 0U,       /*!< ADC fifo0 watermark status */
    ADC_STATUS_FWM1_INT = 1U,       /*!< ADC fifo1 watermark status */
    ADC_STATUS_FOF0_INT = 2U,       /*!< ADC fifo0 overflow status */
    ADC_STATUS_FOF1_INT = 3U,       /*!< ADC fifo1 overflow status */
    ADC_STATUS_DMA0_REQ = 4U,       /*!< ADC dma request 0 status */
    ADC_STATUS_DMA1_REQ = 5U,       /*!< ADC dma request 1 status */
    ADC_STATUS_AWDG_INT = 6U,       /*!< ADC compare interrupt status */
    ADC_STATUS_NORMAL_ABORT = 7U,   /*!< ADC normal group abort flag */
    ADC_STATUS_INJT_ABORT = 8U,     /*!< ADC injection group abort flag */
    ADC_STATUS_SELFTEST_S_COM = 9U, /*!< ADC self-test complete flag */
    ADC_STATUS_TC_ERR_INT = 10U,    /*!< ADC trigger conflict error */
    ADC_STATUS_SCOM0_INT = 11U,     /*!< ADC group0 sequence complete */
    ADC_STATUS_SCOM1_INT = 12U,     /*!< ADC group1 sequence complete */
    ADC_STATUS_SCOM2_INT = 13U,     /*!< ADC group2 sequence complete */
    ADC_STATUS_SCOM3_INT = 14U,     /*!< ADC group3 sequence complete */
    ADC_STATUS_SCOM4_INT = 15U,     /*!< ADC group4 sequence complete */
    ADC_STATUS_SCOM5_INT = 16U,     /*!< ADC group5 sequence complete */
    ADC_STATUS_SCOM_INJT_INT = 17U, /*!< ADC injection group sequence complete */
    ADC_STATUS_CCOM0_INT = 18U,     /*!< ADC group0 conversion complete */
    ADC_STATUS_CCOM1_INT = 19U,     /*!< ADC group1 conversion complete */
    ADC_STATUS_CCOM2_INT = 20U,     /*!< ADC group2 conversion complete */
    ADC_STATUS_CCOM3_INT = 21U,     /*!< ADC group3 conversion complete */
    ADC_STATUS_CCOM4_INT = 22U,     /*!< ADC group4 conversion complete */
    ADC_STATUS_CCOM5_INT = 23U,     /*!< ADC group5 conversion complete */
    ADC_STATUS_CCOM_INJT_INT = 24U, /*!< ADC injection group conversion complete */
    ADC_STATUS_INJT_BUSY = 25U,     /*!< ADC injection group is on-going, include sampling,
                                       trigger delay */
    ADC_STATUS_NORMAL_BUSY = 26U,   /*!< ADC normal group is on-going */
    ADC_STATUS_CLK_AUTO_ON = 27U,   /*!< ADC auto-off function clock flag, 0: Off; 1: On */
    ADC_STATUS_ANALOG_PWON = 28U    /*!< ADC analog part power on status */
} Adc_StatusType;

/**
 *  @brief ADC voltage reference source type definition
 *
 *  @note  External reference is recommended
 */
typedef enum
{
    ADC_VREF_INTERNAL = 0U, /*!< Internal Vref_H to VDDA, Vref_L to 0V reference */
    ADC_VREF_EXTERNAL = 1U  /*!< External Vref_H, Vref_L reference */
} Adc_VrefSourceType;

/**
 *  @brief ADC conversion average number type definition
 */
typedef enum
{
    ADC_AVGS_DISABLED = 0U, /*!< ADC average function is disabled,the number of ADC
                                 conversions is 1 */
    ADC_AVGS_4 = 1U,        /*!< the number of ADC conversions which are averaged is 4 */
    ADC_AVGS_8 = 2U,        /*!< the number of ADC conversions which are averaged is 8 */
    ADC_AVGS_16 = 3U,       /*!< the number of ADC conversions which are averaged is 16 */
    ADC_AVGS_32 = 4U        /*!< the number of ADC conversions which are averaged is 32 */
} Adc_AverageType;

/**
 *  @brief ADC analog part working speed type definition
 *
 *  @note  When ADC function clock is equals to 40MHz, ADC_ANALOG_HIGH_SPD must be set.
 */
typedef enum
{
    ADC_ANALOG_LOW_SPD = 0U, /*!< Analog part working in low speed mode */
    ADC_ANALOG_HIGH_SPD = 1U /*!< Analog part working in high speed mode */
} Adc_AnalogSpeedType;

/**
 *  @brief ADC analog watchdog mode type definition
 */
typedef enum
{
    ADC_AWDG_MODE_GREATER_CVH = 0U,         /*!< ADC AWDG sample value greater than CVH */
    ADC_AWDG_MODE_LESS_CVL = 1U,            /*!< ADC AWDG sample value less than CVL */
    ADC_AWDG_MODE_WITHIN_CVL_CVH = 2U,      /*!< ADC AWDG sample value within range [CVL,CVH] */
    ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH = 3U /*!< ADC AWDG sample value out of range, which within
                                            [0,CVL) U (CVH,FULL] */
} Adc_AWdgType;

/**
 *  @brief ADC Positive channel selection definition
 *
 *  @note  1. There are different channel numbers for each instance, more details refer to RM
 *          chapter ADC and section Signal Description.
 *
 *  @note  2. There are 3 types of channel selection according to different sampling rate,
 *          more details refer to DS document:
 *           - high speed (2Msps)
 *           - standard speed (1Msps)
 *           - low speed (500Ksps)
 *
 *  @note  3. Channel speed type details for Z20K148MS series:
 * | ADC      | 0           | 0      | 0   | 1    | 1      | 1     | 2          | 2      | 2   |
 * |----------|-------------|--------|-----|------|--------|-------|------------|--------|-----|
 * | Speed    | HIGH        | STD    | LOW | HIGH | STD    | LOW   | HIGH       | STD    | LOW |
 * | Channels | 16,17,24,25 | Others | 0,1 | NA   | Others | 14,15 | 7,12,13,14 | Others | NA  |
 * Footnote: NA means do not have that type of channel. STD means standard speed channel,
 *           HIGH means high speed channel, LOW means low speed channel.
 *
 *  @note  4. Channel speed type details for Z20K148MB series:
 * | ADC      | 0           | 0      | 0   |
 * |----------|-------------|--------|-----|
 * | Speed    | HIGH        | STD    | LOW |
 * | Channels | 16,17,24    | Others | 0,1 |
 * Footnote: NA means do not have that type of channel. STD means standard speed channel,
 *           HIGH means high speed channel, LOW means low speed channel.
 *
 *  @note 5.The channels of the Z20K148MB series are a subset of those of the Z20K148MS series.
 *          Here, we use the "N/A for Z20K148MB" label to indicate that this channel is not
 *          supported by the Z20K148MB series.
 */
typedef enum
{
    ADC_CH0 = 0U,   /*!< Single mode, channel[0] and vssa */
    ADC_CH1 = 1U,   /*!< Single mode, channel[1] and vssa */
    ADC_CH2 = 2U,   /*!< Single mode, channel[2] and vssa */
    ADC_CH3 = 3U,   /*!< Single mode, channel[3] and vssa */
    ADC_CH4 = 4U,   /*!< Single mode, channel[4] and vssa */
    ADC_CH5 = 5U,   /*!< Single mode, channel[5] and vssa */
    ADC_CH6 = 6U,   /*!< Single mode, channel[6] and vssa */
    ADC_CH7 = 7U,   /*!< Single mode, channel[7] and vssa */
    ADC_CH8 = 8U,   /*!< Single mode, channel[8] and vssa */
    ADC_CH9 = 9U,   /*!< Single mode, channel[9] and vssa */
    ADC_CH10 = 10U, /*!< Single mode, channel[10] and vssa */
    ADC_CH11 = 11U, /*!< Single mode, channel[11] and vssa */
    ADC_CH12 = 12U, /*!< Single mode, channel[12] and vssa */
    ADC_CH13 = 13U, /*!< Single mode, channel[13] and vssa */
    ADC_CH14 = 14U, /*!< Single mode, channel[14] and vssa */
    ADC_CH15 = 15U, /*!< Single mode, channel[15] and vssa */
    ADC_CH16 = 16U, /*!< Single mode, channel[16] and vssa */
    ADC_CH17 = 17U, /*!< Single mode, channel[17] and vssa */
    ADC_CH18 = 18U, /*!< Single mode, channel[18] and vssa */
    ADC_CH19 = 19U, /*!< Single mode, channel[19] and vssa */
    ADC_CH20 = 20U, /*!< Single mode, channel[20] and vssa */
    ADC_CH21 = 21U, /*!< Single mode, channel[21] and vssa */
    ADC_CH22 = 22U, /*!< Single mode, channel[22] and vssa, N/A for Z20K148MB */
    ADC_CH23 = 23U, /*!< Single mode, channel[23] and vssa */
    ADC_CH24 = 24U, /*!< Single mode, channel[24] and vssa */
    ADC_CH25 = 25U, /*!< Single mode, channel[25] and vssa, N/A for Z20K148MB */
    ADC_CH26 = 26U, /*!< Single mode, channel[26] and vssa */
    ADC_CH27 = 27U, /*!< Single mode, channel[27] and vssa, N/A for Z20K148MB */
    ADC_CH28 = 28U, /*!< Single mode, channel[28] and vssa */
    ADC_CH29 = 29U, /*!< Single mode, channel[29] and vssa */
    ADC_CH30 = 30U, /*!< Single mode, channel[30] and vssa, N/A for Z20K148MB */
    ADC_CH31 = 31U, /*!< Single mode, channel[31] and vssa */
    ADC_CH34 = 34U, /*!< VrefH/VDDA */
    ADC_CH35 = 35U, /*!< VrefL/VSSA */
    ADC_CH36 = 36U, /*!< Band gap */
    ADC_CH37 = 37U, /*!< Sense common bus, N/A for Z20K148MB */
    ADC_CH38 = 38U, /*!< CMP DAC output, N/A for Z20K148MB */
    ADC_CH39 = 39U, /*!< LDO core for ADC0, LDO_AOD for ADC1 */
    ADC_CH40 = 40U, /*!< LDO clock flash for ADC0, LDO_AOA for ADC1 */
    ADC_CH41 = 41U, /*!< Temperature sensor  */
    ADC_CH42 = 42U  /*!< TS_VSSA */
} Adc_ChannelType;

/**
 *  @brief ADC sample time selection definition
 */
typedef enum
{
    ADC_SMP0 = 0U, /*!< Sample time S0 select */
    ADC_SMP1 = 1U, /*!< Sample time S1 select */
    ADC_SMP2 = 2U, /*!< Sample time S2 select */
    ADC_SMP3 = 3U, /*!< Sample time S3 select */
    ADC_SMP4 = 4U, /*!< Sample time S4 select */
    ADC_SMP5 = 5U, /*!< Sample time S5 select */
    ADC_SMP6 = 6U, /*!< Sample time S6 select */
    ADC_SMP7 = 7U  /*!< Sample time S7 select */
} Adc_SampleTimeType;

/**
 *  @brief ADC analog watchdog configure type definition
 */
typedef enum
{
    ADC_AWDG_CFG0 = 0U, /*!< Analog watchdog config 0 select */
    ADC_AWDG_CFG1 = 1U, /*!< Analog watchdog config 1 select */
    ADC_AWDG_CFG2 = 2U, /*!< Analog watchdog config 2 select */
    ADC_AWDG_CFG3 = 3U, /*!< Analog watchdog config 3 select */
    ADC_AWDG_CFG4 = 4U, /*!< Analog watchdog config 4 select */
    ADC_AWDG_CFG5 = 5U, /*!< Analog watchdog config 5 select */
    ADC_AWDG_CFG6 = 6U, /*!< Analog watchdog config 6 select */
    ADC_AWDG_CFG7 = 7U  /*!< Analog watchdog config 7 select */
} Adc_AWdgCfgType;

/**
 *  @brief ADC analog watchdog group trigger edge type definition
 */
typedef enum
{
    ADC_TRG_RISING_EDGE = 0U, /*!< Analog watchdog trigger rising edge */
    ADC_TRG_FALLING_EDGE = 1U /*!< Analog watchdog trigger falling edge */
} Adc_GroupTrigEdgeType;

/**
 *  @brief ADC pre-sampling reference voltage source type definition
 */
typedef enum
{
    ADC_PRE_SMP_VREFL = 0U, /*!< Dis-charge the insider capacitor in pre-sampling */
    ADC_PRE_SMP_VREFH = 1U  /*!< Pre-charge the insider capacitor in pre-sampling */
} Adc_PreSampVRefType;

/**
 *  @brief ADC pre-sampling conversion type definition
 */
typedef enum
{
    ADC_NORMAL_CONV = 0U, /*!< Convert normal channel */
    ADC_PRE_SMP_CONV = 1U /*!< Convert pre-sampling channel */
} Adc_PreSampConvType;

/**
 *  @brief ADC configure type definition
 * 
 *  @note  For IntervalTime, non-zero value is highly recommended. Please refer to the ES document
 *         ADC.1 item for more details.
 */
typedef struct
{
    Adc_ResolutionType Resolution;               /*!< Configure ADC resolution
                                                - ADC_RESOLUTION_12BIT (0): ADC 12-bit resolution
                                                - ADC_RESOLUTION_10BIT (1): ADC 10-bit resolution
                                                - ADC_RESOLUTION_8BIT (2): ADC 8-bit resolution
                                                - ADC_RESOLUTION_6BIT (3): ADC 6-bit resolution
                                                  */
    Adc_VrefSourceType VrefSource;               /*!< Configure ADC voltage reference source
                                                - ADC_VREF_EXTERNAL (1): External Vref_H, Vref_L
                                                    reference
                                                - ADC_VREF_INTERNAL (0): Internal Vref_H to VDDA,
                                                    Vref_L to 0V reference, external reference is
                                                    recommended.
                                                  */
    Common_ControlStateType AnalogAutoOffEnable; /*!< Enable that ADC analog part auto off
                                                 when sequence conversion complete*/
    Common_ControlStateType WaitFifoEnable; /*!< Enable that ADC conversion will pause when fifo is
                                            full, and continue to conversion when FIFO is not full*/
    Common_ControlStateType
        AnalogPwrOnInStopEnable; /*!< Enable that ADC analog part power on in stop mode*/

    Adc_AverageType AvgsSelect;      /*!< Configure ADC averages
                                         - ADC_AVGS_DISABLED (0): average function is
                                             disabled, the number of ADC conversions which are
                                             averaged  is 1
                                         - ADC_AVGS_4 (1): the number of ADC conversions which
                                          are averaged  is 4
                                         - ADC_AVGS_8 (2): the number of ADC conversions which
                                          are averaged  is 8
                                         - ADC_AVGS_16(3): the number of ADC conversions which
                                          are averaged  is 16
                                         - ADC_AVGS_32(4): the number of ADC conversions which
                                          are averaged  is 32
                                      */
    uint32 IntervalTime;             /*!< Configure time interval between two samples in
                                          continuous or average>=1 */
    uint32 SampleStableTime;         /*!< Configure sample stable time from input to ready
                                          for conversion */
    Adc_AnalogSpeedType AnalogSpeed; /*!< Configure analog part working mode, When ADC function
                                         clock is equals to 40MHz, ADC_ANALOG_HIGH_SPD must be set.
                                         - ADC_ANALOG_LOW_SPD (0): Analog part
                                             working in low speed mode
                                         - ADC_ANALOG_HIGH_SPD (1): Analog part
                                             working in high speed mode
                                      */
    Common_ControlStateType ClockAutoOffEnable; /*!< Enable that ADC clock auto off when sequence
                                                    conversion complete */
} Adc_ConfigType;

/**
 *  @brief ADC compare configure type definition
 */
typedef struct
{
    Adc_AWdgType AWdogMode;       /*!< Configure ADC Compare mode
                                      - ADC_COMPARE_MODE_GREATER_CVH (0): ADC compare mode
                                       greater cvh
                                      - ADC_COMPARE_MODE_LESS_CVL (1): ADC compare mode
                                       less then cvl
                                      - ADC_COMPARE_MODE_WITHIN_CVL_CVH (2): ADC compare
                                       mode within cvl and cvh
                                      - ADC_COMPARE_MODE_OUT_OF_RANGE_CVL_CVH (3): ADC
                                       compare mode out of cvl and cvh
                                   */
    Adc_ChannelType AWdogChannel; /*!< Configure ADC Compare channel
                                      - ADC_CH0 (0): ADC channel 0,
                                      ...
                                      - ADC_CH42 (42): ADC channel 42,
                                   */
    uint16 Cvl;                   /*!< Configure ADC Compare Value Low, which is used in
                                       below modes:
                                      - ADC_COMPARE_MODE_LESS_CVL (1)
                                      - ADC_COMPARE_MODE_WITHIN_CVL_CVH (2)
                                      - ADC_COMPARE_MODE_OUT_OF_RANGE_CVL_CVH (3)
                                   */
    uint16 Cvh;                   /*!< Configure ADC Compare Value High, which is used in
                                       below modes:
                                      - ADC_COMPARE_MODE_GREATER_CVH (0)
                                      - ADC_COMPARE_MODE_WITHIN_CVL_CVH (2)
                                      - ADC_COMPARE_MODE_OUT_OF_RANGE_CVL_CVH (3)
                                   */
} Adc_AWdgConfigType;

/**
 *  @brief ADC Group Cmd configure struct definition
 */
typedef struct
{
    Adc_ChannelType         CmdChannel;     /*!< Configure ADC Group CMD: channel ID */
    Common_ControlStateType CmdInterruptEn; /*!< Enable CMD CCOMP Interrupt */
} Adc_CmdConfigType;

/**
 *  @brief ADC conversion result struct definition
 */
typedef union {
    struct
    {
        uint32 Data      : ADC_RESULT_NUM_DATA_BITS;      /*!<[12:0] Sample result */
        uint32 Channel   : ADC_RESULT_NUM_CHANNEL_BITS;   /*!<[18:13] Channel number */
        uint32 GroupId   : ADC_RESULT_NUM_GROUP_BITS;     /*!<[21:19] group id */
        uint32 TimeStamp : ADC_RESULT_NUM_TIMESTAMP_BITS; /*!<[31:22] time stamp */
    } Bf;
    uint32 Result; /*!< Adc conversion result register*/
} Adc_ResultType;

/**
 *  @brief ADC Group configure struct definition
 *  
 *  @note  For GrpLoopCycleNum, values of 0 or greater than 1 are not recommended when the user's 
 *         usage scenario involves the injection group frequently interrupting the normal group.
 *         Please refer to the ES document ADC.2 item for more details. 
 *
 */
typedef struct
{
    uint32 GrpDepth;                              /*!< Configure ADC Group Depth */
    uint32 GrpLoopCycleNum;                       /*!< Configure ADC Group Loop Cycle Number,
                                                       0-continuously mode */
    Common_ControlStateType GrpFinishInterruptEn; /*!< Enable ADC Group Finish Interrupt(SCOMP) */
    Adc_GroupTrigEdgeType   TrigEdge;             /*!< Configure ADC Group Trigger Edge */
    uint16                  GrpTrigDelay;         /*!< Configure ADC Group Trigger Delay Time*/
    Common_ControlStateType GrpTmuTrigEn;         /*!< Enable ADC Group TMU Trigger*/
    Common_ControlStateType GrpTdgTrigEn;         /*!< Enable ADC Group TDG Trigger*/
    Adc_FifoIdType          GrpFifoId;            /*!< Configure ADC Group FIFO ID */
} Adc_GroupConfigType;

/** @} end of group Adc_Public_TypeDefinition */

/** @defgroup Adc_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Adc_Global_VariableDeclaration */

/** @defgroup Adc_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      ADC Initialize Function
 *
 * @param[in]  AdcId:         Select the ADC ID:
 *                               - ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ConfigPtr:  Pointer to a ADC configuration structure.
 *
 * @return     none
 *
 * @note       The ADC configuration not fully applicable to self-test mode, eg., hardware
 *              averaging, interval time and resolution, refer to the RM for more details.
 *
 */
void Adc_Init(const Adc_IdType AdcId, const Adc_ConfigType *const ConfigPtr);

/**
 * @brief      Adc Enable Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 */
void Adc_Enable(const Adc_IdType AdcId);

/**
 * @brief      Adc Disable Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 */
void Adc_Disable(const Adc_IdType AdcId);

/**
 * @brief      Adc Calibration Control Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Cmd:        Command: COMMON_ENABLE, COMMON_DISABLE
 *
 * @return     none
 *
 */
void Adc_CalibrationControl(const Adc_IdType AdcId, const Common_ControlStateType Cmd);

/**
 * @brief      Adc Temperature Sensor Calibration Control Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Cmd:        Command: COMMON_ENABLE, COMMON_DISABLE
 *
 * @return     none
 *
 */
void Adc_TSCalibrationControl(const Adc_IdType AdcId, const Common_ControlStateType Cmd);

/**
 * @brief       Adc Group Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 * @param[in]  GroupConfigPtr:     Pointer to a ADC Group configuration structure.
 *
 * @return none
 *
 */
void Adc_GroupConfig(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                     const Adc_GroupConfigType *const GroupConfigPtr);

/**
 * @brief       Adc Configure Group Enable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return none
 *
 */
void Adc_GroupEnable(const Adc_IdType AdcId, const Adc_GroupIdType GroupId);

/**
 * @brief       Adc Configure Group Disable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return none
 *
 */
void Adc_GroupDisable(const Adc_IdType AdcId, const Adc_GroupIdType GroupId);

/**
 * @brief       Adc Group multiple cmds configure
 *
 * @param[in]  AdcId        : Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId      : Select the group ID.
 * @param[in]  TotalCmdNum  : Total number of Cmds which need to configure, the number of group 5 is
 *                            32, others are 16.
 * @param[in]  CmdConfigPtr : cmd config array.
 *
 * @return none
 *
 */
void Adc_SetGroupMultiCmds(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                           const uint32 TotalCmdNum, const Adc_CmdConfigType *const CmdConfigPtr);

/**
 * @brief       ADC group specific cmd configure
 *
 * @param[in]  AdcId        : Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId      : Select the group ID.
 * @param[in]  CmdId        : CMD id, the number of group 5 is 32, others are 16.
 * @param[in]  CmdConfigPtr : pointer to cmd config.
 *
 * @return none
 *
 */
void Adc_SetGroupCmd(const Adc_IdType AdcId, const Adc_GroupIdType GroupId, const uint32 CmdId,
                     const Adc_CmdConfigType *const CmdConfigPtr);

/**
 * @brief       ADC get group specific CMD status
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 * @param[in]  CmdId:      Command ID
 *
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetGroupCmdStatus(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                                            const uint32 CmdId);

/**
 * @brief       ADC Get Group All Cmds Status
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return     All CMD's status of group
 *
 */
uint32 Adc_GetGroupAllCmdsStatus(const Adc_IdType AdcId, const Adc_GroupIdType GroupId);

/**
 * @brief       ADC Analog Watchdog Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  CfgId:      Select the analog watchdog configure ID: ADC_AWDG_CFG0, ...
 * @param[in]  AWdgConfig: Pointer to a ADC awdog configuration structure.
 *                          Compare Mode:
 *                                        - ADC_AWDG_MODE_LESS_CVL
 *                                        - ADC_AWDG_MODE_GREATER_CVH
 *                                        - ADC_AWDG_MODE_WITHIN_CVL_CVH
 *                                        - ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH
 *                          Compare Channel Selection:
 *                                        - ADC_CH0, ..., ADC_CH42
 *                          Compare Value Low, which is used in below modes:
 *                                        - ADC_AWDG_MODE_LESS_CVL
 *                                        - ADC_AWDG_MODE_WITHIN_CVL_CVH
 *                                        - ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH
 *                          Compare Value High, which is used in below modes:
 *                                        - ADC_AWDG_MODE_GREATER_CVH
 *                                        - ADC_AWDG_MODE_WITHIN_CVL_CVH
 *                                        - ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH
 *
 * @return none
 *
 */
void Adc_AWdgConfig(const Adc_IdType AdcId, const Adc_AWdgCfgType CfgId,
                    const Adc_AWdgConfigType *const AWdgConfig);

/**
 * @brief       Adc AWdog Enable Specific Group
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  AWdgGroupId:  Select the analog group ID, ADC_AWDG_CFG0, ...
 *
 * @return none
 *
 */
void Adc_AWdgGroupEnable(const Adc_IdType AdcId, const Adc_AWdgCfgType AWdgGroupId);

/**
 * @brief       ADC Analog Watchdog Disable Specific Group
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  AWdgGroupId:  Select the analog group ID, ADC_AWDG_CFG0, ...
 *
 * @return none
 *
 */
void Adc_AWdgGroupDisable(const Adc_IdType AdcId, const Adc_AWdgCfgType AWdgGroupId);

/**
 * @brief       ADC Analog Watchdog Enable Multiple Groups
 *
 * @param[in]  AdcId:          Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  MultiGroups:   Multiple groups' mask.
 *                                  - 0x01<->group 0 selected
 *                                  - 0x02<->group 1 selected
 *                                  - 0x03<->group 0 & 1 selected
 *                                  - 0xFF<->group 0 - 7 selected
 *
 * @return none
 *
 */
void Adc_AWdgMultiGroupsEnable(const Adc_IdType AdcId, const uint8 MultiGroups);

/**
 * @brief       ADC Analog Watchdog Disable Multiple Groups
 *
 * @param[in]  AdcId:          Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  MultiGroups:   Multiple groups' mask.
 *                                  - 0x01<->group 0 selected
 *                                  - 0x02<->group 1 selected
 *                                  - 0x03<->group 0 & 1 selected
 *                                  - 0xFF<->group 0 - 7 selected
 *
 * @return none
 *
 */
void Adc_AWdgMultiGroupsDisable(const Adc_IdType AdcId, const uint8 MultiGroups);

/**
 * @brief      Adc Doze Control Function
 *
 * @param[in]  AdcId:    Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Cmd:      Doze EnablementDOZE
 *                         - COMMON_ENABLE
 *                         - COMMON_DISABLE
 *
 * @return     none
 *
 */
void Adc_DozeControl(const Adc_IdType AdcId, const Common_ControlStateType Cmd);

/**
 * @brief      Adc Normal Group Abortion Function
 *
 * @param[in]  AdcId:    Select the ADC ID:
 *                         - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       According to the RM, if a user tries to abort a conversion sequence, the operation
 *             may not affect the channel's ongoing process.
 *
 */
void Adc_NormalAbort(const Adc_IdType AdcId);

/**
 * @brief      Adc Injection Group Abortion Function
 *
 * @param[in]  AdcId:    Select the ADC ID:
 *                         - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       According to the RM, if a user tries to abort a conversion sequence, the operation
 *             may not affect the channel's ongoing process.
 *
 */
void Adc_InjectAbort(const Adc_IdType AdcId);

/**
 * @brief      Adc All Group (Injection & Normal) Abortion Function
 *
 * @param[in]  AdcId:    Select the ADC ID:
 *                         - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       According to the RM, if a user tries to abort a conversion sequence, the operation
 *             may not affect the channel's ongoing process.
 *
 */
void Adc_AllAbort(const Adc_IdType AdcId);

/**
 * @brief      Adc Software Reset Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       The registers related to calibrations (including temperature sensor calibrations)
 *              can not reset by this function.
 *
 */
void Adc_SoftwareReset(const Adc_IdType AdcId);

/**
 * @brief       ADC Get Analog Watchdog Configure Group Status
 *
 * @param[in]  AdcId:  Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  CfgId:  Select the AWdg configure group ID, ADC_AWDG_CFG0, ...
 *
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetAWdgCfgGroupStatus(const Adc_IdType      AdcId,
                                                const Adc_AWdgCfgType CfgId);

/**
 * @brief      ADC Get Analog Watchdog All Configure Group Status
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     All configure group status of AWdog
 *
 */
uint32 Adc_GetAWdgAllCfgGroupStatus(const Adc_IdType AdcId);

/**
 * @brief       ADC FIFO Depth Redefine Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 * @param[in]  FifoDepth:      FIFO depth Configuration.
 *
 * @return none
 *
 */
void Adc_FifoDepthRedefine(const Adc_IdType AdcId, const Adc_FifoIdType FifoId,
                           const uint8 FifoDepth);

/**
 * @brief       ADC FIFO Watermark Configure Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 * @param[in]  FWMark:         FIFO watermark configuration.
 *
 * @return none
 *
 */
void Adc_FifoWatermarkConfig(const Adc_IdType AdcId, const Adc_FifoIdType FifoId,
                             const uint8 FWMark);

/**
 * @brief       ADC Get Data Size In FIFO Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return     Data size in FIFO.
 *
 */
uint32 Adc_GetNumOfFifoData(const Adc_IdType AdcId, const Adc_FifoIdType FifoId);

/**
 * @brief       ADC DMA Request Command Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 * @param[in]  Cmd:    COMMON_ENABLE / COMMON_DISABLE.
 *
 * @return none
 *
 */
void Adc_DmaRequestCmd(const Adc_IdType AdcId, const Adc_FifoIdType FifoId,
                       const Common_ControlStateType Cmd);

/**
 * @brief       ADC Sampling Time Configure Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  SampleTimeSelect: Select the sampling time configuration, ADC_SMP0, ...
 * @param[in]  SampleTimeValue: value for sampling time
 *
 * @return none
 *
 */
void Adc_SmpTimeConfig(const Adc_IdType AdcId, const Adc_SampleTimeType SampleTimeSelect,
                       const uint16 SampleTimeValue);

/**
 * @brief       ADC Channel Sampling Time Configure Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ChannelId:  Select the ADC channel, ADC_CH0, ...
 * @param[in]  SampleTimeSelect: Select the sampling time configuration, ADC_SMP0, ...
 *
 * @return none
 *
 */
void Adc_ChannelSmpTimeSelect(const Adc_IdType AdcId, const Adc_ChannelType ChannelId,
                              const Adc_SampleTimeType SampleTimeSelect);

/**
 * @brief       ADC FIFO Selection Function for ADC Group
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:  Select the ADC Group, ADC_GROUP0, ..., ADC_GROUP5, ADC_GROUP_INJT.
 * @param[in]  FifoId: Select the FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return none
 *
 */
void Adc_GroupFifoSelect(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                         const Adc_FifoIdType FifoId);

/**
 * @brief       ADC FIFO Selection Function for Self-test S Algorithm
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId: Select the FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return none
 *
 */
void Adc_SelfTestSFifoSelect(const Adc_IdType AdcId, const Adc_FifoIdType FifoId);

/**
 * @brief       ADC Software Trigger Control Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return none
 *
 */
void Adc_SoftwareTrigger(const Adc_IdType AdcId, const Adc_GroupIdType GroupId);

/**
 * @brief       ADC Calibration Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GainValue:  Gain value, CAL_GAIN is 13bit fixed point unsigned value,
 *                         The CAL_GAIN is expressed in the GAIN_INT.GAIN_FRAC binary format.
 *                         The integer part of the CAL_GAIN(GAIN_INT = GCC[12]) contains a
 *                         single binary digit while its fractional part (GAIN_FRAC = GCC[0:11])
 *                         contains 12 bits.  Gain is in[0~1.99975](1+2^(-1)+2^(-2)+...+2^(-12)).
 * @param[in]  OffsetValue:offset value, 12bit signed value(OCC[12] is sign bit, 0 means positive
 *                         1 means negative;and OCC[11:0] is value.
 *
 * @return none
 *
 */
void Adc_CalibrationParamConfig(const Adc_IdType AdcId, const uint32 GainValue,
                                const uint32 OffsetValue);

/**
 * @brief       ADC Temperature Sensor (TS) Calibration Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GainValue:  Gain value, CAL_GAIN is 13bit fixed point unsigned value,
 *                         The CAL_GAIN is expressed in the GAIN_INT.GAIN_FRAC binary format.
 *                         The integer part of the CAL_GAIN(GAIN_INT = GCC[12]) contains a
 *                         single binary digit while its fractional part (GAIN_FRAC = GCC[0:11])
 *                         contains 12 bits.  Gain is in[0~1.99975](1+2^(-1)+2^(-2)+...+2^(-12)).
 * @param[in]  OffsetValue:offset value, 12bit signed value(OCC[12] is sign bit, 0 means positive
 *                         1 means negative;and OCC[11:0] is value.
 *
 * @return none
 *
 */
void Adc_TSCalibrationParamConfig(const Adc_IdType AdcId, const uint32 GainValue,
                                  const uint32 OffsetValue);

/**
 * @brief      Adc Get Calibration Parameter Function
 *
 * @param[in]  AdcId: Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     Calibration Result Value:
 *                           - bit[12:0] is ADC calibration Offset Value;
 *                           - bit[28:16] is ADC calibration Gain Value.
 *
 */
uint32 Adc_GetCalibrationParam(const Adc_IdType AdcId);

/**
 * @brief      Adc Get Temperature Sensor (TS) Calibration Parameter Function
 *
 * @param[in]  AdcId: Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     Calibration Result Value:
 *                           - bit[12:0] is ADC calibration Offset Value;
 *                           - bit[28:16] is ADC calibration Gain Value.
 *
 */
uint32 Adc_GetTSCalibrationParam(const Adc_IdType AdcId);

/**
 * @brief       ADC Get Conversion Result Function
 *
 * @param[in]  AdcId:  Select the ADC ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return     Conversion Result:
 *                           - bit[12:0] is conversion data;
 *                           - bit[18:13] is conversion channel.
 *                           - bit[21:19] is conversion group.
 *                           - bit[31:22] is conversion timestamp.
 *
 */
uint32 Adc_GetConversionResult(const Adc_IdType AdcId, const Adc_FifoIdType FifoId);

/**
 * @brief       ADC Get Conversion Result Function
 *
 * @param[in]  AdcId:  Select the ADC ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return     Conversion Result(Type: struct ADC_ResultType).
 *
 */
Adc_ResultType Adc_GetConversionResultStruct(const Adc_IdType AdcId, const Adc_FifoIdType FifoId);

/**
 * @brief       ADC Get Status Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:       Status Type :
 *                                      - ADC_STATUS_FWM0_INT = 0U,
 *                                      - ADC_STATUS_FWM1_INT,
 *                                      - ADC_STATUS_FOF0_INT,
 *                                      - ADC_STATUS_FOF1_INT,
 *                                      - ADC_STATUS_DMA0_REQ,
 *                                      - ADC_STATUS_DMA1_REQ,
 *                                      - ADC_STATUS_AWDG_INT,
 *                                      - ADC_STATUS_SCOM0_INT,
 *                                      - ADC_STATUS_SCOM1_INT,
 *                                      - ADC_STATUS_SCOM2_INT,
 *                                      - ADC_STATUS_SCOM3_INT,
 *                                      - ADC_STATUS_SCOM4_INT,
 *                                      - ADC_STATUS_SCOM5_INT,
 *                                      - ADC_STATUS_SCOM_INJT_INT,
 *                                      - ADC_STATUS_CCOM0_INT,
 *                                      - ADC_STATUS_CCOM1_INT,
 *                                      - ADC_STATUS_CCOM2_INT,
 *                                      - ADC_STATUS_CCOM3_INT,
 *                                      - ADC_STATUS_CCOM4_INT,
 *                                      - ADC_STATUS_CCOM5_INT,
 *                                      - ADC_STATUS_CCOM_INJT_INT,
 *                                      - ADC_STATUS_NORMAL_ABORT,
 *                                      - ADC_STATUS_INJT_ABORT,
 *                                      - ADC_STATUS_SELFTEST_S_COM,
 *                                      - ADC_STATUS_TC_ERR_INT,
 *                                      - ADC_STATUS_INJT_BUSY,
 *                                      - ADC_STATUS_NORMAL_BUSY,
 *                                      - ADC_STATUS_CLK_AUTO_ON,
 *                                      - ADC_STATUS_ANALOG_PWON
 *
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetStatus(const Adc_IdType AdcId, const Adc_StatusType Type);

/**
 * @brief       ADC Set Interrupt Mask Function
 *
 * @param[in]  AdcId:       Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:        Interrupt Type :
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 *                                      - ADC_INT_ALL
 * @param[in]  Mask:        Mask Type :    COMMON_UNMASK, COMMON_MASK.
 *
 * @return     none.
 *
 * @note       For ADC_SCOM0_INT ~ ADC_SCOM5_INT and ADC_CCOM0_INT ~ ADC_CCOM5_INT, the mask only
 *             takes effect when all groups have completed.
 */
void Adc_SetIntMask(const Adc_IdType AdcId, const Adc_IntType Type, const Common_IntMaskType Mask);

/**
 * @brief       Adc Clear Interrupt Status Function
 *
 * @param[in]  AdcId:       Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:        Interrupt Type :
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 *                                      - ADC_INT_ALL
 * @return     none.
 *
 */
void Adc_ClearIntStatus(const Adc_IdType AdcId, const Adc_IntType Type);

/**
 * @brief       ADC Get Interrupt Status Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:     Interrupt Type :
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 *                                      - ADC_INT_ALL
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetIntStatus(const Adc_IdType AdcId, const Adc_IntType Type);

/**
 * @brief      Install Callback Function
 *
 * @param[in]  AdcId:   Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:    select the interrupt
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 * @param[in]  CbFun:   Pointer to callback function
 *
 * @return none
 *
 */
void Adc_InstallCallBackFunc(const Adc_IdType AdcId, const Adc_IntType Type,
                             Isr_CbFuncType *const CbFun);

/**
 * @brief      ADC Get Group Busy Status
 *
 * @param[in]  AdcId: Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId: Select the group ID.
 *
 * @return     Status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetGroupStatus(const Adc_IdType AdcId, const Adc_GroupIdType GroupId);

/**
 * @brief       ADC Pre-sampling Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  VRefSel:    Voltage reference selection, ADC_PRE_SMP_VREFL, ADC_PRE_SMP_VREFH.
 * @param[in]  PreConvertSel:  Pre-conversion selection, ADC_NORMAL_CONV, ADC_PRE_SMP_CONV.
 *
 * @return none
 *
 */
void Adc_PreSampleConfig(const Adc_IdType AdcId, const Adc_PreSampVRefType VRefSel,
                         const Adc_PreSampConvType PreConvertSel);

/**
 * @brief       ADC Pre-sampling Channel Enable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ChannelId:  Select the ADC channel, ADC_CH0, ...
 *
 * @return none
 *
 */
void Adc_PreSampleEnable(const Adc_IdType AdcId, const Adc_ChannelType ChannelId);

/**
 * @brief       ADC Pre-sampling Channel Disable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ChannelId:  Select the ADC channel, ADC_CH0, ...
 *
 * @return none
 *
 */
void Adc_PreSampleDisable(const Adc_IdType AdcId, const Adc_ChannelType ChannelId);

/**
 * @brief       ADC Self-test Software Trigger Function by Self-test S Algorithm,
 *              the module will automatically check bandgap / VrefH, bandgap / VrefL,
 *              and VrefH / VrefL supply.
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return none
 *
 */
void Adc_SoftwareTriggerSelfTestS(const Adc_IdType AdcId);

/**
 * @brief       ADC Temperature Sensor (TS) Calibration Calculation Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GainValue:  Gain value, CAL_GAIN is 13bit fixed point unsigned value,
 *                         The CAL_GAIN is expressed in the GAIN_INT.GAIN_FRAC binary format.
 *                         The integer part of the CAL_GAIN(GAIN_INT = GCC[12]) contains a
 *                         single binary digit while its fractional part (GAIN_FRAC = GCC[0:11])
 *                         contains 12 bits.  Gain is in[0~1.99975](1+2^(-1)+2^(-2)+...+2^(-12)).
 * @param[in]  OffsetValue:offset value, 12bit signed value(OCC[12] is sign bit, 0 means positive
 *                         1 means negative;and OCC[11:0] is value.
 *
 * @return none
 *
 * @note       1. The temperature sensor calibration calculation parameters are used to calculate
 *             the temperature value from the ADC output. The temperature value is calculated
 *             by the following formula:
 *             TEMP = (ADC_OUT * GainValue) + OffsetValue
 *             2. To make a distinction between Adc_TSCalibrationCalcParamConfig() and
 *             Adc_TSCalibrationParamConfig(), the former is directly used to calculate the
 *             temperature value, while the latter is used for further calculations.
 */
void Adc_TSCalibrationCalcParamConfig(const Adc_IdType AdcId, const uint32 GainValue,
                                      const uint32 OffsetValue);

/** @} end of group Adc_Public_FunctionDeclaration */

/** @} end of group ADC */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* ADC_DRV_H */
