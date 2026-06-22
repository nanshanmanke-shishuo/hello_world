/**************************************************************************************************/
/**
 * @file      : Tmu_Drv.h
 * @brief     : TMU module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef TMU_DRV_H
#define TMU_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TMU
 *  @{
 */

/** @defgroup Tmu_Public_MacroDefinition
 *  @{
 */

/** @} end of group Tmu_Public_MacroDefinition */

/** @defgroup Tmu_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief TMU ID type definition
 */
typedef enum
{
    TMU_MODULE_OUT0 = 0U,           /*!< IO OUTPUT0  */
    TMU_MODULE_OUT1 = 1U,           /*!< IO OUTPUT1  */
    TMU_MODULE_OUT2 = 2U,           /*!< IO OUTPUT2  */
    TMU_MODULE_OUT3 = 3U,           /*!< IO OUTPUT3  */
    TMU_MODULE_OUT4 = 4U,           /*!< IO OUTPUT4  */
    TMU_MODULE_OUT5 = 5U,           /*!< IO OUTPUT5  */
    TMU_MODULE_OUT6 = 6U,           /*!< IO OUTPUT6  */
    TMU_MODULE_OUT7 = 7U,           /*!< IO OUTPUT7  */
    TMU_MODULE_ADC0_OPT0 = 8U,      /*!< ADC0 hw trigger OPT0  */
    TMU_MODULE_ADC0_OPT1 = 9U,      /*!< ADC0 hw trigger OPT1  */
    TMU_MODULE_ADC0_OPT2 = 10U,     /*!< ADC0 hw trigger OPT2  */
    TMU_MODULE_ADC0_OPT3 = 11U,     /*!< ADC0 hw trigger OPT3  */
#if (ADC_INSTANCE_NUM > 1U)
    TMU_MODULE_ADC1_OPT0 = 12U,     /*!< ADC1 hw trigger OPT0  */
    TMU_MODULE_ADC1_OPT1 = 13U,     /*!< ADC1 hw trigger OPT1  */
    TMU_MODULE_ADC1_OPT2 = 14U,     /*!< ADC1 hw trigger OPT2  */
    TMU_MODULE_ADC1_OPT3 = 15U,     /*!< ADC1 hw trigger OPT3  */
#endif
#if (CMP_INSTANCE_NUM > 0U)
    TMU_MODULE_CMP_SAMPLE = 16U,    /*!< CMP Sample  */
    TMU_MODULE_CMP_EXT_EN = 17U,    /*!< CMP external enable  */
#endif
    TMU_MODULE_TDG0_TRIG_IN = 18U,  /*!< TDG0 trig in */
#if (TDG_INSTANCE_NUM > 1U)
    TMU_MODULE_TDG1_TRIG_IN = 19U,  /*!< TDG1 trig in */
#endif
    TMU_MODULE_TIM0_FAULT0 = 20U,   /*!< Timer0 fault 0  */
    TMU_MODULE_TIM0_FAULT1 = 21U,   /*!< Timer0 fault 1  */
    TMU_MODULE_TIM1_FAULT0 = 22U,   /*!< Timer1 fault 0  */
    TMU_MODULE_TIM1_FAULT1 = 23U,   /*!< Timer1 fault 1  */
    TMU_MODULE_TIM2_FAULT0 = 24U,   /*!< Timer2 fault 0  */
    TMU_MODULE_TIM2_FAULT1 = 25U,   /*!< Timer2 fault 1  */
#if (TIM_INSTANCE_NUM > 3U)
    TMU_MODULE_TIM3_FAULT0 = 26U,   /*!< Timer3 fault 0  */
    TMU_MODULE_TIM3_FAULT1 = 27U,   /*!< Timer3 fault 1  */
#endif
#if (MCPWM_INSTANCE_NUM > 0U)
    TMU_MODULE_MCPWM0_FAULT0 = 28U, /*!< MCPWM0 fault0 */
    TMU_MODULE_MCPWM0_FAULT1 = 29U, /*!< MCPWM0 fault1 */
    TMU_MODULE_MCPWM0_FAULT2 = 30U, /*!< MCPWM0 fault2 */
    TMU_MODULE_MCPWM0_FAULT3 = 31U, /*!< MCPWM0 fault3 */
    TMU_MODULE_MCPWM1_FAULT0 = 32U, /*!< MCPWM1 fault0 */
    TMU_MODULE_MCPWM1_FAULT1 = 33U, /*!< MCPWM1 fault1 */
    TMU_MODULE_MCPWM1_FAULT2 = 34U, /*!< MCPWM1 fault2 */
    TMU_MODULE_MCPWM1_FAULT3 = 35U, /*!< MCPWM1 fault3 */
#endif
    TMU_MODULE_STIM_TRIG_IN0 = 36U, /*!< STIM trigger input 0  */
    TMU_MODULE_STIM_TRIG_IN1 = 37U, /*!< STIM trigger input 1  */
    TMU_MODULE_STIM_TRIG_IN2 = 38U, /*!< STIM trigger input 2  */
    TMU_MODULE_STIM_TRIG_IN3 = 39U, /*!< STIM trigger input 3  */
    TMU_MODULE_ADC0_OPT4 = 41U,     /*!< ADC0 hw trigger OPT4  */
    TMU_MODULE_ADC0_OPT5 = 42U,     /*!< ADC0 hw trigger OPT5  */
#if (ADC_INSTANCE_NUM > 1U)
    TMU_MODULE_ADC1_OPT4 = 43U,     /*!< ADC1 hw trigger OPT4  */
    TMU_MODULE_ADC1_OPT5 = 44U,     /*!< ADC1 hw trigger OPT5  */
    TMU_MODULE_ADC2_OPT0 = 45U,     /*!< ADC2 hw trigger OPT0  */
    TMU_MODULE_ADC2_OPT1 = 46U,     /*!< ADC2 hw trigger OPT1  */
    TMU_MODULE_ADC2_OPT2 = 47U,     /*!< ADC2 hw trigger OPT2  */
    TMU_MODULE_ADC2_OPT3 = 48U,     /*!< ADC2 hw trigger OPT3  */
    TMU_MODULE_ADC2_OPT4 = 49U,     /*!< ADC2 hw trigger OPT4  */
    TMU_MODULE_ADC2_OPT5 = 50U,     /*!< ADC2 hw trigger OPT5  */
#endif
#if (TDG_INSTANCE_NUM > 1U)
    TMU_MODULE_TDG2_TRIG_IN = 51U,  /*!< TDG2 trig in */
#endif
    TMU_MODULE_TIM0_FAULT2 = 52U,   /*!< Timer0 fault 2  */
    TMU_MODULE_TIM0_FAULT3 = 53U,   /*!< Timer0 fault 3  */
    TMU_MODULE_TIM1_FAULT2 = 54U,   /*!< Timer1 fault 2  */
    TMU_MODULE_TIM1_FAULT3 = 55U,   /*!< Timer1 fault 3  */
    TMU_MODULE_TIM2_FAULT2 = 56U,   /*!< Timer2 fault 2  */
    TMU_MODULE_TIM2_FAULT3 = 57U,   /*!< Timer2 fault 3  */
#if (TIM_INSTANCE_NUM > 3U)
    TMU_MODULE_TIM3_FAULT2 = 58U,   /*!< Timer3 fault 2  */
    TMU_MODULE_TIM3_FAULT3 = 59U,   /*!< Timer3 fault 3  */
#endif
#if (MCPWM_INSTANCE_NUM > 0U)
    TMU_MODULE_MCPWM2_FAULT0 = 60U, /*!< MCPWM2 fault0 */
    TMU_MODULE_MCPWM2_FAULT1 = 61U, /*!< MCPWM2 fault1 */
    TMU_MODULE_MCPWM2_FAULT2 = 62U, /*!< MCPWM2 fault2 */
    TMU_MODULE_MCPWM2_FAULT3 = 63U, /*!< MCPWM2 fault3 */
#endif
    TMU_MODULE_ADC0_OPT6 = 64U, /*!< ADC0 hw trigger OPT6  */
#if (ADC_INSTANCE_NUM > 1U)
    TMU_MODULE_ADC1_OPT6 = 65U, /*!< ADC1 hw trigger OPT6  */
    TMU_MODULE_ADC2_OPT6 = 66U  /*!< ADC2 hw trigger OPT6  */
#endif
} Tmu_ModuleType;

/**
 *  @brief TMU Input Select type definition
 */
typedef enum
{
    TMU_SOURCE_DISABLED = 0U,           /*!< VSS  */
    TMU_SOURCE_VDD = 1U,                /*!< VDD  */
    TMU_SOURCE_IN0 = 2U,                /*!< TMU  IN0  */
    TMU_SOURCE_IN1 = 3U,                /*!< TMU  IN1  */
    TMU_SOURCE_IN2 = 4U,                /*!< TMU  IN2  */
    TMU_SOURCE_IN3 = 5U,                /*!< TMU  IN3  */
    TMU_SOURCE_IN4 = 6U,                /*!< TMU  IN4  */
    TMU_SOURCE_IN5 = 7U,                /*!< TMU  IN5  */
    TMU_SOURCE_IN6 = 8U,                /*!< TMU  IN6  */
    TMU_SOURCE_IN7 = 9U,                /*!< TMU  IN7  */
    TMU_SOURCE_IN8 = 10U,               /*!< TMU  IN8  */
    TMU_SOURCE_IN9 = 11U,               /*!< TMU  IN9 */
    TMU_SOURCE_IN10 = 12U,              /*!< TMU  IN10 */
    TMU_SOURCE_IN11 = 13U,              /*!< TMU  IN1 */
    TMU_SOURCE_RTC_1Hz = 14U,           /*!< RTC_1HZ_MUX_OUT */
    TMU_SOURCE_RTC_ALARM = 15U,         /*!< RTC  Alarm  */
    TMU_SOURCE_STIM_OUT0 = 16U,         /*!< stim_trig_out[0] */
    TMU_SOURCE_STIM_OUT1 = 17U,         /*!< stim_trig_out[1] */
    TMU_SOURCE_STIM_OUT2 = 18U,         /*!< stim_trig_out[2] */
    TMU_SOURCE_STIM_OUT3 = 19U,         /*!< stim_trig_out[3] */
    TMU_SOURCE_TIM0_MATCH = 20U,        /*!< Timer0 Match Trigger  */
    TMU_SOURCE_TIM0_INITIAL = 21U,      /*!< Timer0 Initialization Trigger */
    TMU_SOURCE_TIM1_MATCH = 22U,        /*!< Timer1 Match Trigger  */
    TMU_SOURCE_TIM1_INITIAL = 23U,      /*!< Timer1 Initialization Trigger */
    TMU_SOURCE_TIM2_MATCH = 24U,        /*!< Timer2 Match Trigger  */
    TMU_SOURCE_TIM2_INITIAL = 25U,      /*!< Timer2 Initialization Trigger */
#if (TIM_INSTANCE_NUM > 3U)
    TMU_SOURCE_TIM3_MATCH = 26U,        /*!< Timer3 Match Trigger  */
    TMU_SOURCE_TIM3_INITIAL = 27U,      /*!< Timer3 Initialization Trigger */
#endif
    TMU_SOURCE_ADC0 = 28U,              /*!< ADC0 COCO  */
#if (ADC_INSTANCE_NUM > 1U)
    TMU_SOURCE_ADC1 = 29U,              /*!< ADC1 COCO  */
#endif
#if (CMP_INSTANCE_NUM > 0U)
    TMU_SOURCE_CMP = 30U,               /*!< CMP Cout  */
#endif
    TMU_SOURCE_TDG0_CH0 = 31U,          /*!< TDG0 channel 0 trigger out */
    TMU_SOURCE_TDG0_CH1 = 32U,          /*!< TDG0 channel 1 trigger out */
    TMU_SOURCE_TDG0_CH2 = 33U,          /*!< TDG0 channel 2 trigger out */
    TMU_SOURCE_TDG0_CH3 = 34U,          /*!< TDG0 channel 3 trigger out */
    TMU_SOURCE_TDG0_CH4 = 35U,          /*!< TDG0 channel 4 trigger out */
    TMU_SOURCE_TDG0_CH5 = 36U,          /*!< TDG0 channel 5 trigger out */
#if (TDG_INSTANCE_NUM > 1U)
    TMU_SOURCE_TDG1_CH0 = 37U,          /*!< TDG1 channel 0 trigger out */
    TMU_SOURCE_TDG1_CH1 = 38U,          /*!< TDG1 channel 1 trigger out */
    TMU_SOURCE_TDG1_CH2 = 39U,          /*!< TDG1 channel 2 trigger out */
    TMU_SOURCE_TDG1_CH3 = 40U,          /*!< TDG1 channel 3 trigger out */
    TMU_SOURCE_TDG1_CH4 = 41U,          /*!< TDG1 channel 4 trigger out */
    TMU_SOURCE_TDG1_CH5 = 42U,          /*!< TDG1 channel 5 trigger out */
#endif
    TMU_SOURCE_SPI0_RX = 43U,           /*!< SPI0 Rx Data  */
    TMU_SOURCE_SPI0_TX = 44U,           /*!< SPI0 Tx Data  */
    TMU_SOURCE_SPI1_RX = 45U,           /*!< SPI1 Rx Data  */
    TMU_SOURCE_SPI1_TX = 46U,           /*!< SPI1 Tx Data  */
#if (SPI_INSTANCE_NUM > 2U)
    TMU_SOURCE_SPI2_RX = 47U,           /*!< SPI2 Rx Data  */
    TMU_SOURCE_SPI2_TX = 48U,           /*!< SPI2 Tx Data  */
    TMU_SOURCE_SPI3_RX = 49U,           /*!< SPI3 Rx Data  */
    TMU_SOURCE_SPI3_TX = 50U,           /*!< SPI3 Tx Data  */
#endif
    TMU_SOURCE_I2C0_RX = 51U,           /*!< I2C0 Rx Data  */
    TMU_SOURCE_I2C0_TX = 52U,           /*!< I2C0 Tx Data  */
#if (I2C_INSTANCE_NUM > 1U)
    TMU_SOURCE_I2C1_RX = 53U,           /*!< I2C1 Rx Data  */
    TMU_SOURCE_I2C1_TX = 54U,           /*!< I2C1 Tx Data  */
#endif
    TMU_SOURCE_SCM_0 = 55U,             /*!< SCM Trigger  */
    TMU_SOURCE_SCM_1 = 56U,             /*!< SCM Trigger  */
    TMU_SOURCE_SCM_2 = 57U,             /*!< SCM Trigger  */
    TMU_SOURCE_SCM_3 = 58U,             /*!< SCM Trigger  */
#if (MCPWM_INSTANCE_NUM > 0U)
    TMU_SOURCE_MCPWM0_EXT_TRIG0 = 59U,  /*!< MCPWM0 MATCH_TRIG[0]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG1 = 60U,  /*!< MCPWM0 MATCH_TRIG[1]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG2 = 61U,  /*!< MCPWM0 MATCH_TRIG[2]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG3 = 62U,  /*!< MCPWM0 MATCH_TRIG[3]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG4 = 63U,  /*!< MCPWM0 MATCH_TRIG[4]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG5 = 64U,  /*!< MCPWM0 MATCH_TRIG[5]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG6 = 65U,  /*!< MCPWM0 MATCH_TRIG[6]  */
    TMU_SOURCE_MCPWM0_EXT_TRIG7 = 66U,  /*!< MCPWM0 MATCH_TRIG[7]  */
    TMU_SOURCE_MCPWM0_INIT_TRIG0 = 67U, /*!< MCPWM0 INIT_TRIG[0]  */
    TMU_SOURCE_MCPWM0_INIT_TRIG1 = 68U, /*!< MCPWM0 INIT_TRIG[1]  */
    TMU_SOURCE_MCPWM0_INIT_TRIG2 = 69U, /*!< MCPWM0 INIT_TRIG[2]  */
    TMU_SOURCE_MCPWM0_INIT_TRIG3 = 70U, /*!< MCPWM0 INIT_TRIG[3]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG0 = 71U,  /*!< MCPWM1 MATCH_TRIG[0]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG1 = 72U,  /*!< MCPWM1 MATCH_TRIG[1]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG2 = 73U,  /*!< MCPWM1 MATCH_TRIG[2]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG3 = 74U,  /*!< MCPWM1 MATCH_TRIG[3]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG4 = 75U,  /*!< MCPWM1 MATCH_TRIG[4]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG5 = 76U,  /*!< MCPWM1 MATCH_TRIG[5]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG6 = 77U,  /*!< MCPWM1 MATCH_TRIG[6]  */
    TMU_SOURCE_MCPWM1_EXT_TRIG7 = 78U,  /*!< MCPWM1 MATCH_TRIG[7]  */
    TMU_SOURCE_MCPWM1_INIT_TRIG0 = 79U, /*!< MCPWM1 INIT_TRIG[0]  */
    TMU_SOURCE_MCPWM1_INIT_TRIG1 = 80U, /*!< MCPWM1 INIT_TRIG[1]  */
    TMU_SOURCE_MCPWM1_INIT_TRIG2 = 81U, /*!< MCPWM1 INIT_TRIG[2]  */
    TMU_SOURCE_MCPWM1_INIT_TRIG3 = 82U, /*!< MCPWM1 INIT_TRIG[3]  */
#endif
    TMU_SOURCE_TIM0_CH0 = 83U,          /*!< timer0_ch[0]  */
    TMU_SOURCE_TIM0_CH1 = 84U,          /*!< timer0_ch[1]  */
    TMU_SOURCE_TIM1_CH0 = 85U,          /*!< timer1_ch[0]  */
    TMU_SOURCE_TIM1_CH1 = 86U,          /*!< timer1_ch[1]  */
    TMU_SOURCE_TIM2_CH0 = 87U,          /*!< timer2_ch[0]  */
    TMU_SOURCE_TIM2_CH1 = 88U,          /*!< timer2_ch[1]  */
#if (TIM_INSTANCE_NUM > 3U)
    TMU_SOURCE_TIM3_CH0 = 89U,          /*!< timer3_ch[0]  */
    TMU_SOURCE_TIM4_CH1 = 90U,          /*!< timer3_ch[1]  */
#endif
    TMU_SOURCE_TIM0_PWM0 = 91U,         /*!< TIM0 PWM0 trigger out  */
    TMU_SOURCE_TIM0_PWM1 = 92U,         /*!< TIM0 PWM1 trigger out  */
    TMU_SOURCE_TIM1_PWM0 = 93U,         /*!< TIM1 PWM0 trigger out  */
    TMU_SOURCE_TIM1_PWM1 = 94U,         /*!< TIM1 PWM1 trigger out  */
    TMU_SOURCE_TIM2_PWM0 = 95U,         /*!< TIM2 PWM0 trigger out  */
    TMU_SOURCE_TIM2_PWM1 = 96U,         /*!< TIM2 PWM1 trigger out  */
#if (TIM_INSTANCE_NUM > 3U)
    TMU_SOURCE_TIM3_PWM0 = 97U,         /*!< TIM3 PWM0 trigger out  */
    TMU_SOURCE_TIM3_PWM1 = 98U,         /*!< TIM3 PWM1 trigger out  */
#endif
#if (ADC_INSTANCE_NUM > 1U)
    TMU_SOURCE_ADC2 = 99U,              /*!< ADC2 COCO  */
#endif
#if (TDG_INSTANCE_NUM > 1U)
    TMU_SOURCE_TDG2_CH0 = 100U,         /*!< TDG2 channel 0 trigger out */
    TMU_SOURCE_TDG2_CH1 = 101U,         /*!< TDG2 channel 1 trigger out */
    TMU_SOURCE_TDG2_CH2 = 102U,         /*!< TDG2 channel 2 trigger out */
    TMU_SOURCE_TDG2_CH3 = 103U,         /*!< TDG2 channel 3 trigger out */
    TMU_SOURCE_TDG2_CH4 = 104U,         /*!< TDG2 channel 4 trigger out */
    TMU_SOURCE_TDG2_CH5 = 105U,         /*!< TDG2 channel 5 trigger out */
#endif
#if (SPI_INSTANCE_NUM > 4U)
    TMU_SOURCE_SPI4_RX = 106U, /*!< SPI4 Rx Data  */
    TMU_SOURCE_SPI4_TX = 107U, /*!< SPI4 Tx Data  */
    TMU_SOURCE_SPI5_RX = 108U, /*!< SPI5 Rx Data  */
    TMU_SOURCE_SPI5_TX = 109U, /*!< SPI5 Tx Data  */
#endif
#if (I2C_INSTANCE_NUM > 1U)
    TMU_SOURCE_I2C2_RX = 110U, /*!< I2C2 Rx Data  */
    TMU_SOURCE_I2C2_TX = 111U, /*!< I2C2 Tx Data  */
    TMU_SOURCE_I2C3_RX = 112U, /*!< I2C3 Rx Data  */
    TMU_SOURCE_I2C3_TX = 113U, /*!< I2C3 Tx Data  */
#endif
#if (MCPWM_INSTANCE_NUM > 2U)
    TMU_SOURCE_MCPWM2_EXT_TRIG0 = 114U,  /*!< MCPWM2 MATCH_TRIG[0]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG1 = 115U,  /*!< MCPWM2 MATCH_TRIG[1]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG2 = 116U,  /*!< MCPWM2 MATCH_TRIG[2]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG3 = 117U,  /*!< MCPWM2 MATCH_TRIG[3]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG4 = 118U,  /*!< MCPWM2 MATCH_TRIG[4]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG5 = 119U,  /*!< MCPWM2 MATCH_TRIG[5]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG6 = 120U,  /*!< MCPWM2 MATCH_TRIG[6]  */
    TMU_SOURCE_MCPWM2_EXT_TRIG7 = 121U,  /*!< MCPWM2 MATCH_TRIG[7]  */
    TMU_SOURCE_MCPWM2_INIT_TRIG0 = 122U, /*!< MCPWM2 INIT_TRIG[0]  */
    TMU_SOURCE_MCPWM2_INIT_TRIG1 = 123U, /*!< MCPWM2 INIT_TRIG[1]  */
    TMU_SOURCE_MCPWM2_INIT_TRIG2 = 124U, /*!< MCPWM2 INIT_TRIG[2]  */
    TMU_SOURCE_MCPWM2_INIT_TRIG3 = 125U, /*!< MCPWM2 INIT_TRIG[3]  */
#endif
    TMU_SOURCE_TDG0_CH6 = 126U, /*!< TDG0 channel 6 trigger out  */
#if (TDG_INSTANCE_NUM > 1U)
    TMU_SOURCE_TDG1_CH6 = 127U, /*!< TDG1 channel 6 trigger out  */
    TMU_SOURCE_TDG2_CH6 = 128U  /*!< TDG2 channel 6 trigger out  */
#endif
} Tmu_SourceType;

/** @} end of group Tmu_Public_TypeDefinition*/

/** @defgroup Tmu_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Tmu_Global_VariableDeclaration */

/** @defgroup Tmu_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Set source for TMU target module.
 *
 * @param[in]  Source: Selects one of the TMU sources
 * @param[in]  Module: Selects target module of the TMU modules
 *
 * @return     none
 *
 */
void Tmu_SetSourceForModule(const Tmu_SourceType Source, const Tmu_ModuleType Module);

/**
 * @brief      Get source for TMU target module.
 *
 * @param[in]  module: Selects target module of the TMU modules
 *
 * @return     Tmu_SourceType: The selected source for target module.
 *
 */
Tmu_SourceType Tmu_GetSourceOfModule(const Tmu_ModuleType Module);

/**
 * @brief      Enable/Disable target module in TMU modules.
 *
 * @param[in]  Module: Selects target module of the TMU modules
 * @param[in]  Cmd:  TMU Module Control:
 *                   - COMMON_ENABLE;
 *                   - COMMON_DISABLE.
 *
 * @return     none
 *
 */
void Tmu_ModuleCmd(const Tmu_ModuleType Module, const Common_ControlStateType Cmd);

/** @} end of group Tmu_Public_FunctionDeclaration */

/** @} end of group TMU */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* TMU_DRV_H */
