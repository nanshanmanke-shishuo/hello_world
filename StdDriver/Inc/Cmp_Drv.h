/**************************************************************************************************/
/**
 * @file      : Cmp_Drv.h
 * @brief     : CMP module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef CMP_DRV_H
#define CMP_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CMP
 *  @{
 */

/** @defgroup Cmp_Public_MacroDefinition
 *  @{
 */


/** @} end of Cmp_Public_MacroDefinition */

/** @defgroup Cmp_Public_TypeDefinition 
 *  @{
 */

/**
 *  @brief CMP trigger type definition
 */
typedef enum
{
    CMP_SW_TRIGGER = 0U,      /*!< software trigger */
    CMP_HW_TRIGGER            /*!< hardware trigger by trigger signal from TMU*/
} Cmp_TriggerType;

/**
 *  @brief CMP speed type definition
 */
typedef enum
{
    CMP_SPEED_LOW = 0U,        /*!< speed: low */
    CMP_SPEED_HIGH             /*!< speed: high */
} Cmp_SpeedType;

/**
 *  @brief CMP hysteresis in low-speed mode type definition
 */
typedef enum
{
    CMP_HYST_L_NO = 0U,    /*!< hysteresis in low-speed mode: no hysteresis */
    CMP_HYST_L_16MV,       /*!< hysteresis in low-speed mode: 16mv */
    CMP_HYST_L_25MV,       /*!< hysteresis in low-speed mode: 25mv */
    CMP_HYST_L_32MV        /*!< hysteresis in low-speed mode: 32mv */
} Cmp_LowSpeedHystType;

/**
 *  @brief CMP hysteresis in high-speed mode type definition
 */
typedef enum
{
    CMP_HYST_H_NO = 0U,    /*!< hysteresis in high-speed mode: no hysteresis */
    CMP_HYST_H_21MV,       /*!< hysteresis in high-speed mode: 21mv */
    CMP_HYST_H_34MV,       /*!< hysteresis in high-speed mode: 34mv */
    CMP_HYST_H_45MV        /*!< hysteresis in high-speed mode: 45mv */
} Cmp_HighSpeedHystType;
   
/**
 *  @brief CMP output selection type definition
 */
typedef enum
{ 
    CMP_OUT_FILTER_SAMPLE = 0U,  /*!< output after filter/sample */
    CMP_OUT_WINDOW               /*!< output after window */
} Cmp_OutputSelectionType;

/**
 *  @brief CMP input selection type definition
 */
typedef enum
{
    CMP_IN_0 = 0U,                /*!< CMP0_IN0 pin*/
    CMP_IN_1 = 1U,                /*!< CMP0_IN1 pin*/
    CMP_IN_2 = 2U,                /*!< CMP0_IN2 pin */
    CMP_IN_3 = 3U,                /*!< CMP0_IN3 pin */
    CMP_IN_4 = 4U,                /*!< CMP0_IN4 pin */
    CMP_IN_5 = 5U,                /*!< CMP0_IN5 pin */
    CMP_IN_6 = 6U,                /*!< CMP0_IN6 pin */
    CMP_IN_7 = 7U,                /*!< CMP0_IN7 pin */
    CMP_IN_8 = 8U,                /*!< CMP0_IN8 pin */
    CMP_IN_9 = 9U,                /*!< CMP0_IN9 pin */
    CMP_IN_10 = 10U,              /*!< CMP0_IN10 pin */
    CMP_IN_11 = 11U,              /*!< CMP0_IN11 pin */
    CMP_IN_12 = 12U,              /*!< CMP0_IN12 pin */
    CMP_IN_13 = 13U,              /*!< CMP0_IN13 pin */
    CMP_IN_DACOUT = 15U           /*!< DAC Output */
} Cmp_InputSelectionType;

/**
 *  @brief CMP output level when window is closed type definition
 */
typedef enum
{
    CMP_WIN_OUT_LVL_LAST = 0U,    /*!< COUTA hold the value of the last sample */
    CMP_WIN_OUT_LVL_0,            /*!< COUTA is 0 when window is closed */
    CMP_WIN_OUT_LVL_1             /*!< COUTA is 1 when window is closed */
} Cmp_WinOutputLevelType;

/**
 *  @brief CMP working mode type definition
 */
typedef enum
{
    CMP_MODE_BASIC = 0U,     /*!< basic mode: the analog output is not handled by 
                                  window/filter/sample */
    CMP_MODE_WINDOW,         /*!< window mode: the analog output is processed 
                                  by window signal from TMU */
    CMP_MODE_FILTER,         /*!< filter mode: the analog output is processed 
                                  by filter*/
    CMP_MODE_SAMPLE,         /*!< sample mode: the analog output is sampled by 
                                  signal from TMU */
    CMP_MODE_WINDOW_FILTER   /*!< window + filter mode: the analog output is 
                                  first processed by window signal from TMU,
                                  then it is processed by filter */
} Cmp_ModeType;

/**
 *  @brief CMP interrupt/DMA request option type definition
 */
typedef enum
{
    CMP_REQ_INT = 0U,   /*!< generate interrupt request on rising/falling edge of output */
    CMP_REQ_DMA         /*!< generate DMA request on rising/falling edge of output*/
} Cmp_RequestType;

/**
 *  @brief CMP interrupt type definition
 */
typedef enum
{
    CMP_INT_RAISE = 0U,          /*!< output raising edge interrupt */
    CMP_INT_FALL,                /*!< output falling edge interrupt */
    CMP_INT_ALL                  /*!< all interrupt */ 
} Cmp_IntType;

/**
 *  @brief  DAC reference voltage type definition
 */
typedef enum
{
    CMP_DAC_VREF_VDDA = 0U,      /*!< VDDA */
    CMP_DAC_VREF_VREFH           /*!< VREFH */
} Cmp_DacRefVoltageType;

/**
 *  @brief  Filter sample count type definition
 */
typedef enum
{
    CMP_FILTER_BYPASSED = 0U,                   /*!< Filter is bypassed */
    CMP_FILTER_1_CONSECUTIVE_SAMPLE,            /*!< 1 consecutive sample must agree */
    CMP_FILTER_3_CONSECUTIVE_SAMPLE,            /*!< 3 consecutive sample must agree */
    CMP_FILTER_4_CONSECUTIVE_SAMPLE,            /*!< 4 consecutive sample must agree */
    CMP_FILTER_5_CONSECUTIVE_SAMPLE,            /*!< 5 consecutive sample must agree */
    CMP_FILTER_6_CONSECUTIVE_SAMPLE,            /*!< 6 consecutive sample must agree */
    CMP_FILTER_7_CONSECUTIVE_SAMPLE,            /*!< 7 consecutive sample must agree */
    CMP_FILTER_8_CONSECUTIVE_SAMPLE             /*!< 8 consecutive sample must agree */
} Cmp_FilterSampleCountType;


/**
 *  @brief CMP configuration structure type definition
 */
typedef struct
{
    Cmp_SpeedType Speed;            /*!< speed */
    union
    {
        Cmp_LowSpeedHystType LowSpeedHyst;
        Cmp_HighSpeedHystType HighSpeedHyst;      
    } Hysteresis;                                         /*!< hysteresis */  
    Cmp_InputSelectionType PositiveInput;                 /*!< positive input selection */    
    Cmp_InputSelectionType NegativeInput;                 /*!< Negative input selection */
    Cmp_ModeType Mode;                                    /*!< select working mode */
    Cmp_RequestType Request;                              /*!< generate Interrupt or DMA request on 
                                                                  rising/falling edge of output */
    Common_ControlStateType InvertEn;                     /*!< whether invert cout
                                                             - COMMON_ENABLE: invert
                                                             - COMMON_DISABLE: not invert  */
    Common_ControlStateType OutToPad;                     /*!< whether output to pad
                                                            - COMMON_ENABLE: output to pad
                                                            - COMMON_DISABLE: do not output to pad*/
    Common_ControlStateType StopReqEn;                    /*!< whether generate interrupt/DMA in stop
                                                             mode */
} Cmp_ConfigType;



/** @} end of group Cmp_Public_TypeDefinition */

/** @defgroup Cmp_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Cmp_Global_VariableDeclaration */

/** @defgroup Cmp_Public_FunctionDeclaration
 *  @brief CMP functions declaration
 *  @{
 */

/**
 * @brief      Initialize CMP
 *
 * @param[in]  ConfigPtr: the configuration parameters.
 *                  if ConfigPtr->mode == CMP_MODE_WINDOW or CMP_MODE_WINDOW_FILTER,
 *                  Cmp_WindowConfig() need to be called to ConfigPtr window para.
 *                  if ConfigPtr->mode == CMP_MODE_FILTER or CMP_MODE_WINDOW_FILTER,
 *                  Cmp_FilterConfig() need to be called to ConfigPtr filter para.
 *
 * @return     none
 *
 */
void Cmp_Init(const Cmp_ConfigType *const ConfigPtr);

/**
 * @brief      Config filter parameters
 *
 * @param[in]  Count: the consecutive sample count number that agree the output 
 *                  value to be changed. The range is 1 - 7. If it is 0, the 
 *                  filter is bypassed.
 * @param[in]  Period: the sampling period in bus clock of the output filter.
 *                     The range is 1-0xff. If it is 0, filter is bypassed
 *
 * @return     None
 *
 */
void Cmp_FilterConfig(const Cmp_FilterSampleCountType Count,const  uint8 Period);

/**
 * @brief      Config window mode parameter
 *
 * @param[in]  ClosedLevel: Select the output level when window is closed
 *
 * @return     None
 *
 */ 
void Cmp_WindowConfig(const Cmp_WinOutputLevelType ClosedLevel);

/**
 * @brief      select the output 
 *
 * @param[in]  Output: select the output position
 *                    - CMP_OUT_FILTER_SAMPLE
 *                    - CMP_OUT_WINDOW
 *
 * @return     None
 *
 */
void Cmp_SelectOutput(const Cmp_OutputSelectionType Output);

/**
 * @brief      Set DAC reference voltage
 *
 * @param[in]  RefVoltage: Select the reference voltage
 *                     - CMP_DAC_VREF_VDDA
 *                     - CMP_DAC_VREF_VREFH
 *
 * @return     None
 *
 */
void Cmp_DacSetRefVoltage(const Cmp_DacRefVoltageType RefVoltage);

/**
 * @brief      Control the DAC output.
 *
 * @param[in]  Cmd: COMMON_ENABLE or COMMON_DISABLE
 *
 * @return     None
 * 
 * @note       In the DAC enable case, if COMMON_ENABLE is set, the DAC output will be output via 
 *             PTD5. In this case, the user should set PTD5 as a DAC output pin and should not 
 *             configure it as a GPIO or other PINMUX function. Otherwise, the output level of PTD5 
 *             may have an unintended impact on the circuits connected to it.
 */
void Cmp_DacBufferControl(const Common_ControlStateType Cmd);

/**
 * @brief      Enable DAC
 *
 * @param[in]  None
 *
 * @return     None
 * 
 */
void Cmp_DacEnable(void);

/**
 * @brief      Disable DAC
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Cmp_DacDisable(void);

/**
 * @brief      set DAC output value
 *
 * @param[in]  Data: the data to be converted. The range is 0 - 0xFF.
 *
 * @return     None
 *
 */
void Cmp_DacSetValue(const uint8 Data);

/**
 * @brief      Trigger CMP
 *
 * @param[in]  Type: Select CMP Trigger Type 
 *                     - CMP_SW_TRIGGER
 *                     - CMP_HW_TRIGGER
 *
 * @return     None
 *
 */ 
void Cmp_Trigger(const Cmp_TriggerType Type);

/**
 * @brief      Clear CMP trigger
 *
 * @param[in]  none
 *
 * @return     None
 *
 */ 
void Cmp_TriggerClear(void);

/**
 * @brief      Get CMP output value
 *
 * @param[in]  None
 *
 * @return     CMP Out Voltage Level
 *             0: - low level
 *             1: - high level
 *
 */
Common_LevelType Cmp_GetOutput(void);

/**
 * @brief      Install callback function
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return    None
 * @note      CMP_INT_ALL is invalid as input .
 */ 
void Cmp_InstallCallBackFunc(const Cmp_IntType IntType, Isr_CbFuncType *const  CbFun);

/**
 * @brief      Mask/Unmask interrupt
 *
 * @param[in]  IntType: select interrupt type
 *                        - CMP_INT_RAISE
 *                        - CMP_INT_FALL
 *                        - CMP_INT_ALL
 * @param[in]  IntMask: 
 *                        - COMMON_MASK
 *                        - COMMON_UNMASK
 *
 * @return    None
 *
 */
void Cmp_IntMask(const Cmp_IntType IntType,const Common_IntMaskType IntMask);

/**
 * @brief      Clear interrupt
 *
 * @param[in]  IntType: select interrupt type
 *                        - CMP_INT_RAISE
 *                        - CMP_INT_FALL
 *                        - CMP_INT_ALL
 *
 * @return    None
 *
 */
void Cmp_IntClear(const Cmp_IntType IntType);

/** @} end of group Cmp_Public_FunctionDeclaration */

/** @} end of group CMP */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* CMP_DRV_H */
