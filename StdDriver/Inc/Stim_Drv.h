/**************************************************************************************************/
/**
 * @file      : Stim_Drv.h
 * @brief     : Stim module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef STIM_DRV_H
#define STIM_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup STIM
 *  @{
 */

/** @defgroup Stim_Public_MacroDefinition
 *  @{
 */

/** @} end of group Stim_Public_MacroDefinition */

/** @defgroup Stim_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief STIM channel number type definition
 */
typedef enum
{
    STIM_0 = 0U, /*!< STIM_0 */
    STIM_1 = 1U, /*!< STIM_1 */
    STIM_2 = 2U, /*!< STIM_2 */
    STIM_3 = 3U  /*!< STIM_3 */
} Stim_ChannelType;

/**
 *  @brief STIM clock source type definition
 */
typedef enum
{
    STIM_FUNCTION_CLOCK = 0U, /*!< Select stim function clock as clock source. */
    STIM_SRC_BUS_CLOCK = 1U,  /*!< Select bus clock as clock source. */
    STIM_SRC_OSC = 2U,        /*!< Select OSC as clock source. */
    STIM_SRC_LPO32K = 3U      /*!< Select LPO32K as clock source. */
} Stim_ClkSrcType;

/**
 *  @brief STIM prescaler divider factor and glitch filter value type definition
 */
typedef enum
{
    STIM_DIV_2 = 0U,                   /*!< divide the clock by 2 as counter clock;
                                            glitch filter don't support this configuration. */
    STIM_DIV_4_FILTER_1 = 1U,          /*!< divide the clock by 4 as counter clock;
                                       pulse width less than 1 clock period will be
                                       filtered as glitch. */
    STIM_DIV_8_FILTER_3 = 2U,          /*!< divide the clock by 8 as counter clock;
                                       pulse width less than 3 clock period will be
                                       filtered as glitch. */
    STIM_DIV_16_FILTER_7 = 3U,         /*!< divide the clock by 16 as counter clock;
                                       pulse width less than 7 clock period will be
                                       filtered as glitch. */
    STIM_DIV_32_FILTER_15 = 4U,        /*!< divide the clock by 32 as counter clock;
                                       pulse width less than 15 clock period will be
                                       filtered as glitch. */
    STIM_DIV_64_FILTER_31 = 5U,        /*!< divide the clock by 64 as counter clock;
                                       pulse width less than 31 clock period will be
                                       filtered as glitch. */
    STIM_DIV_128_FILTER_63 = 6U,       /*!< divide the clock by 128 as counter clock;
                                       pulse width less than 63 clock period will be
                                       filtered as glitch. */
    STIM_DIV_256_FILTER_127 = 7U,      /*!< divide the clock by 256 as counter clock;
                                      pulse width less than 127 clock period will be
                                      filtered as glitch. */
    STIM_DIV_512_FILTER_255 = 8U,      /*!< divide the clock by 512 as counter clock;
                                       pulse width less than 255 clock period will be
                                       filtered as glitch. */
    STIM_DIV_1024_FILTER_511 = 9U,     /*!< divide the clock by 1024 as counter clock;
                                       pulse width less than 511 clock period will be
                                       filtered as glitch. */
    STIM_DIV_2048_FILTER_1023 = 10U,   /*!< divide the clock by 2048 as counter clock;
                                      pulse width less than 1023 clock period will
                                       be filtered as glitch. */
    STIM_DIV_4096_FILTER_2047 = 11U,   /*!< divide the clock by 4096 as counter clock;
                                      pulse width less than 2047 clock period will be
                                       filtered as glitch. */
    STIM_DIV_8192_FILTER_4095 = 12U,   /*!< divide the clock by 8192 as counter clock;
                                      pulse width less than 4095 clock period will be
                                       filtered as glitch. */
    STIM_DIV_16384_FILTER_8191 = 13U,  /*!< divide the clock by 16384 as counter clock;
                                      pulse width less than 8191 clock period will be
                                      filtered as glitch. */
    STIM_DIV_32768_FILTER_16383 = 14U, /*!< divide the clock by 32768 as counter clock;
                                      pulse width less than 16383 clock period will be
                                      filtered as glitch. */
    STIM_DIV_65536_FILTER_32767 = 15U  /*!< divide the clock by 65536 as counter clock;
                                      pulse width less than 32767 clock period will be
                                      filtered as glitch. */
} Stim_PsOrFilterType;

/**
 *  @brief STIM input pin polarity type definition
 */
typedef enum
{
    STIM_ACTIVE_HIGH = 0U, /*!< input pin polarity is active high. */
    STIM_ACTIVE_LOW = 1U   /*!< input pin polarity is active low. */
} Stim_PinPolarityType;

/**
 *  @brief STIM input pin source type definition
 */
typedef enum
{
    STIM_PIN_0 = 0U, /*!< input pin 0 is selected.Input pin 0 resource is come from TMU*/
    STIM_PIN_1 = 1U, /*!< input pin 1 is selected.Input pin 1 is from pads */
    STIM_PIN_2 = 2U, /*!< input pin 2 is selected.Input pin 2 is from pads */
    STIM_PIN_3 = 3U  /*!< input pin 3 is selected.Input pin 3 is from pads */
} Stim_PinSrcType;

/**
 *  @brief STIM mode type definition
 */
typedef enum
{
    STIM_FREE_COUNT = 0U, /*!< counter operates in free counting mode. */
    STIM_PULSE_COUNT = 1U /*!< counter operates in pulse counting mode. */
} Stim_ModeType;

/**
 *  @brief STIM counter reset disable on match type definition
 */
typedef enum
{
    STIM_INCREASE_FROM_0 = 0U,  /*!< stim counter reset and increments from 0 when counter
                                   match event occurs. */
    STIM_INCREASE_CONTINUE = 1U /*!< stim counter continue to increment when counter
                              match event occurs. */
} Stim_CountResetType;

/**
 *  @brief   STIM configuration struct definition
 *
 *  @note    1.The compare value should take consideration of one more tick, refer to RM for more
 *             details.
 *  @note    2.The compare value range of various work modes is different, in free counting mode,
 *            the compare value range is 1-0xFFFFFFFF, in pulse counting mode, the compare value
 *            range is 0-0xFFFFFFFF.
 *  @note    3.The compare value only can be set when the STIM is disabled.
 *
 */
typedef struct
{
    Stim_ModeType WorkMode;             /*!< Configure mode type.
                                           - STIM_FREE_COUNT
                                           - STIM_PULSE_COUNT*/
    uint32 CompareValue;                /*!< When the counter is enabled, update the compare value
                                             is not allowed. Please refer to RM and notes of the
                                             config structure for more details. */
    Stim_CountResetType CountResetMode; /*!< This defines whether counter reset when counter
                                             match event occurs.
                                           - STIM_INCREASE_FROM_0: stim counter reset and
                                             increments from 0 when counter match event occurs.
                                           - STIM_INCREASE_CONTINUE: stim counter continue to
                                             increment when counter match event occurs.*/
    Stim_ClkSrcType ClockSource;        /*!< Select which clock source as counter clock. */
    Stim_PinSrcType PinSource;          /*!< Input pin source was selected as input pulse
                                           for pulse counting mode. */
    Stim_PinPolarityType PinPolarity;   /*!< Input pin polarity was selected for pulse counting
                                           mode.In free counting mode,counter increments on the
                                           rising edge of divided clock source. */
    Stim_PsOrFilterType
        PrescalerOrFilterValue;            /*!< In pulse counting mode, if PrescalerMode is enabled,
                                              PrescalerOrFilterValue can not be configured as 0, otherwise will
                                               get unpredictable result.
                                              - In free counting mode: PrescalerOrFilterValue is used as the
                                                                      clock divider factor.
                                              - In pulse counting mode: PrescalerOrFilterValue is used as the
                                                                      glitch filter value. */
    Common_ControlStateType PrescalerMode; /*!< Prescaler enable/disable.
                                              - In free counting mode, PrescalerMode is used to
                                                                    enable the prescaler.
                                              - In pulse counting mode, PrescalerMode is used to
                                                                enable the glitch filter.*/
} Stim_ConfigType;

/** @} end of group Stim_Public_TypeDefinition */

/** @defgroup Stim_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Stim_Global_VariableDeclaration */

/** @defgroup Stim_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief     Install call back function
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 * @param[in] CbFuncPtr: Pointer to callback function.
 *
 * @return    none
 *
 */
void Stim_InstallCallBackFunc(const Stim_ChannelType StimCh, Isr_CbFuncType *const CbFuncPtr);

/**
 * @brief     Initialize STIM configuration
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 * @param[in] StimConfigStruct: Stim configuration struct.
 *
 * @return    none
 *
 * @note      The compare value should take consideration of one more tick and value range in
 *            various work modes, see also Stim_ConfigType
 *
 */
void Stim_Init(const Stim_ChannelType StimCh, const Stim_ConfigType *const StimConfigStruct);

/**
 * @brief     Set compare value.
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 * @param[in] CompareValue: Stim compare value.
 *
 * @return    none
 *
 * @note      The compare value have restriction in different work modes, see also Stim_ConfigType
 *
 */
void Stim_SetCompareValue(const Stim_ChannelType StimCh, const uint32 CompareValue);

/**
 * @brief     Current Value of stim
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    Value of stim.
 *
 */
uint32 Stim_GetCurrentCounterValue(const Stim_ChannelType StimCh);

/**
 * @brief     Enable stim. This API should be called after finishing configuration.
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    none
 *
 */
void Stim_Enable(const Stim_ChannelType StimCh);

/**
 * @brief      Disable stim
 *
 * @param[in]  StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return     none
 *
 */
void Stim_Disable(const Stim_ChannelType StimCh);

/**
 * @brief     UnMask/Mask the stim interrupt
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 * @param[in] IntMask: Unmask/Mask function state.
 *            - COMMON_UNMASK: enable interrupt
 *            - COMMON_MASK: disable interrupt
 *
 * @return    none
 *
 */
void Stim_SetIntMask(const Stim_ChannelType StimCh, const Common_IntMaskType IntMask);

/**
 * @brief     Enable or disable the STIM DMA function.
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 * @param[in] NewState: Enable/Disable function state.
 *            - COMMON_ENABLE: enable DMA request
 *            - COMMON_DISABLE: disable DMA request
 *
 * @return    none.
 *
 */
void Stim_EnableDma(const Stim_ChannelType StimCh, const Common_ControlStateType NewState);

/**
 * @brief     Checks if the status flag is set when the counter match event occurs
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    The status flag.
 *            - COMMON_SET: The status flag is set.
 *            - COMMON_RESET: The status flag is not set.
 *
 */
Common_FlagStatusType Stim_GetStatus(const Stim_ChannelType StimCh);

/**
 * @brief     Clear the interrupt of stim
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    none
 *
 */
void Stim_ClearInt(const Stim_ChannelType StimCh);

/** @} end of group Stim_Public_FunctionDeclaration */

/** @} end of group STIM */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* STIM_DRV_H */
