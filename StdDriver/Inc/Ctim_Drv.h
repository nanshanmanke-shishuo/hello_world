/**************************************************************************************************/
/**
 * @file      : Ctim_Drv.h
 * @brief     : CTIM module driver header file
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef CTIM_DRV_H
#define CTIM_DRV_H

#include "common_drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup  CTIM
 *  @{
 */

/** @defgroup Ctim_Public_MacroDefinition
 *  @{
 */

/** @} end of Ctim_Public_MacroDefinition */

/** @defgroup Ctim_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief Ctim Channel ID type definition
 */
typedef enum
{
    CTIM_CHANNEL_0 = 0U, /*!< Ctim Channel 0*/
    CTIM_CHANNEL_1 = 1U, /*!< Ctim Channel 1*/
    CTIM_CHANNEL_2 = 2U, /*!< Ctim Channel 2*/
    CTIM_CHANNEL_3 = 3U  /*!< Ctim Channel 3*/
} Ctim_ChannelIdType;

/**
 *  @brief Ctim channel input filter type definition
 */
typedef enum
{
    CTIM_INPUT_FILTER_DISABLED = 0U, /*!< the channel input filter: disabled*/
    CTIM_INPUT_FILTER_1 = 1U,        /*!< the channel input filter: 1*/
    CTIM_INPUT_FILTER_2 = 2U,        /*!< the channel input filter: 2*/
    CTIM_INPUT_FILTER_3 = 3U,        /*!< the channel input filter: 3*/
    CTIM_INPUT_FILTER_4 = 4U,        /*!< the channel input filter: 4*/
    CTIM_INPUT_FILTER_5 = 5U,        /*!< the channel input filter: 5*/
    CTIM_INPUT_FILTER_6 = 6U,        /*!< the channel input filter: 6*/
    CTIM_INPUT_FILTER_7 = 7U,        /*!< the channel input filter: 7*/
    CTIM_INPUT_FILTER_8 = 8U,        /*!< the channel input filter: 8*/
    CTIM_INPUT_FILTER_9 = 9U,        /*!< the channel input filter: 9*/
    CTIM_INPUT_FILTER_10 = 10U,      /*!< the channel input filter: 10*/
    CTIM_INPUT_FILTER_11 = 11U,      /*!< the channel input filter: 11*/
    CTIM_INPUT_FILTER_12 = 12U,      /*!< the channel input filter: 12*/
    CTIM_INPUT_FILTER_13 = 13U,      /*!< the channel input filter: 13*/
    CTIM_INPUT_FILTER_14 = 14U,      /*!< the channel input filter: 14*/
    CTIM_INPUT_FILTER_15 = 15U       /*!< the channel input filter: 15*/
} Ctim_FilterType;

/**
 *  @brief Ctim Clock Divide type definition
 */
typedef enum
{
    CTIM_CLK_DIVIDE_1 = 0U,  /*!< Ctim Clock Divide by 1*/
    CTIM_CLK_DIVIDE_2 = 1U,  /*!< Ctim Clock Divide by 2*/
    CTIM_CLK_DIVIDE_4 = 2U,  /*!< Ctim Clock Divide by 4*/
    CTIM_CLK_DIVIDE_8 = 3U,  /*!< Ctim Clock Divide by 8*/
    CTIM_CLK_DIVIDE_16 = 4U, /*!< Ctim Clock Divide by 16*/
    CTIM_CLK_DIVIDE_32 = 5U, /*!< Ctim Clock Divide by 32*/
    CTIM_CLK_DIVIDE_64 = 6U, /*!< Ctim Clock Divide by 64*/
    CTIM_CLK_DIVIDE_128 = 7U /*!< Ctim Clock Divide by 128*/
} Ctim_ClkDivideType;

/**
 *  @brief Ctim active capture edge selection
 */
typedef enum
{
    CTIM_CAPTURE_DISABLE = 0U,            /*!< Ctim channel disable*/
    CTIM_CAPTURE_RISING_EDGE = 1U,        /*!< Rising edge is selected as active capture edge*/
    CTIM_CAPTURE_FALLING_EDGE = 2U,       /*!< Falling edge is selected as active capture edge*/
    CTIM_CAPTURE_RISING_FALLING_EDGE = 3U /*!< Both rising and falling edge is selected as active
                               capture edge*/
} Ctim_CaptureEdgeType;

/**
 *  @brief Ctim Reset counter  capture event selection
 */
typedef enum
{
    CTIM_RESET_COUNTER_DISABLE = 0U,      /*!< Channel capture event does not reset counter */
    CTIM_RESET_COUNTER_RISING_EDGE = 1U,  /*!< Reset counter when channel rising edge capture event
                                        occurs*/
    CTIM_RESET_COUNTER_FALLING_EDGE = 2U, /*!< Reset counter when channel falling edge capture event
                                          occurs*/
    CTIM_RESET_COUNTER_RISING_FALLING_EDGE = 3U /*!< Reset counter when channel rising/falling edge
                                              capture event occurs*/
} Ctim_ResetCaptureType;

/**
 *  @brief Ctim DMA request type definition
 */
typedef enum
{
    CTIM_DMA_FALLING_EDGE_CH0 = 0U, /*!< Channel 0 falling edge capture event DMA enable*/
    CTIM_DMA_FALLING_EDGE_CH1 = 1U, /*!< Channel 1 falling edge capture event DMA enable*/
    CTIM_DMA_FALLING_EDGE_CH2 = 2U, /*!< Channel 2 falling edge capture event DMA enable*/
    CTIM_DMA_FALLING_EDGE_CH3 = 3U, /*!< Channel 3 falling edge capture event DMA enable*/
    CTIM_DMA_RISING_EDGE_CH0 = 4U,  /*!< Channel 0 rising edge capture event DMA enable*/
    CTIM_DMA_RISING_EDGE_CH1 = 5U,  /*!< Channel 1 rising edge capture event DMA enable*/
    CTIM_DMA_RISING_EDGE_CH2 = 6U,  /*!< Channel 2 rising edge capture event DMA enable*/
    CTIM_DMA_RISING_EDGE_CH3 = 7U,  /*!< Channel 3 rising edge capture event DMA enable*/
    CTIM_DMA_ALL = 8U               /*!< All DMA request enable*/
} Ctim_DmaRequestType;

/**
 *  @brief Ctim Interrupt type definition
 */
typedef enum
{
    CTIM_INT_FALLING_EDGE_CH0 = 0U, /*!< channel 0 falling edge capture event interrupt*/
    CTIM_INT_FALLING_EDGE_CH1 = 1U, /*!< channel 1 falling edge capture event interrupt*/
    CTIM_INT_FALLING_EDGE_CH2 = 2U, /*!< channel 2 falling edge capture event interrupt*/
    CTIM_INT_FALLING_EDGE_CH3 = 3U, /*!< channel 3 falling edge capture event interrupt*/
    CTIM_INT_RISING_EDGE_CH0 = 4U,  /*!< channel 0 rising edge capture event interrupt*/
    CTIM_INT_RISING_EDGE_CH1 = 5U,  /*!< channel 1 rising edge capture event interrupt*/
    CTIM_INT_RISING_EDGE_CH2 = 6U,  /*!< channel 2 rising edge capture event interrupt*/
    CTIM_INT_RISING_EDGE_CH3 = 7U,  /*!< channel 3 rising edge capture event interrupt*/
    CTIM_INT_OVERFLOW = 0x10U,      /*!< Overflow interrupt*/
    CTIM_INT_ALL = 0x11U            /*!< All interrupt*/
} Ctim_IntType;

/**
 *  @brief Ctim  channel config struct definition
 */
typedef struct
{
    Ctim_ChannelIdType    ChannelId;    /*!< Ctim channel Id */
    Ctim_FilterType       GlitchFilter; /*!< Chanel glitch filter */
    Ctim_CaptureEdgeType  CaptureEdge;  /*!< Active capture edge selection */
    Ctim_ResetCaptureType CounterReset; /*!< Counter reset capture event selection */
    boolean               FallInt; /*!< Falling edge capture event interrupt enable or disable*/
    boolean               RiseInt; /*!< Rising edge capture event interrupt enable or disable*/
    boolean               FallDMA; /*!< Falling edge capture event DMA enable or disable*/
    boolean               RiseDMA; /*!< Rising edge capture event DMA enable or disable*/
} Ctim_ChannelConfigType;

/**
 *  @brief Ctim   config struct definition
 */
typedef struct
{
    uint16                  ChannelNum;       /*!< Channel number for init */
    Ctim_ClkDivideType      ClkDiv;           /*!< Ctim clock divide */
    uint32                  ChannelModVaule;  /*!< Ctim chanel mode value */
    Ctim_ChannelConfigType *ChannelConfigPtr; /*!< Channel config for each channel*/
} Ctim_ConfigType;

/** @} end of group Ctim_Public_TypeDefinition */

/** @defgroup Ctim_Global_VariableDeclaration
 *  @{
 */
/**
 * @brief      Ctim init.
 *
 * @param[in]  ConfigPtr: Pointer to Ctim configuration set .

 *
 * @return none
 *
 */
void Ctim_Init(const Ctim_ConfigType *const ConfigPtr);

/**
 * @brief       Ctim  Set Mod value.
 *
 * @param[in]  ModVal: Counter MOD value.
 *
 * @return none.
 *
 */
void Ctim_SetModValue(const uint32 ModVal);

/**
 * @brief       Ctim  Get Mod value.
 *
 * @param[in]  none.
 *
 * @return Counter MOD value.
 *
 */
uint32 Ctim_GetModValue(void);

/**
 * @brief       Ctim INT mask/unmask function
 *
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  IntMask:  Mask/unmask .
 *
 * @return none
 *
 */
void Ctim_IntMask(const Ctim_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief       Ctim INT status clear function
 *
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return none
 *
 */
void Ctim_IntClear(const Ctim_IntType IntType);

/**
 * @brief       Ctim get channel input status.
 *
 * @param[in]  ChannelId:  Channel Id .
 *
 * @return channel input status.
 *
 */
boolean Ctim_GetInputStatus(const Ctim_ChannelIdType ChannelId);

/**
 * @brief       Ctim get channel glitch filter.
 *
 * @param[in]  ChannelId:  Channel Id.
 *
 * @return channel glitch filter
 *
 */
Ctim_FilterType Ctim_GetGlitchFilter(const Ctim_ChannelIdType ChannelId);

/**
 * @brief       Ctim set channel glitch filter.
 *
 * @param[in]  ChannelId:  Channel Id.
 * @param[in]  Filter:  glitch filter value.
 *
 * @return one
 *
 */
void Ctim_SetGlitchFilter(const Ctim_ChannelIdType ChannelId, const Ctim_FilterType Filter);

/**
 * @brief       Ctim enable/disable.
 *
 * @param[in]  Cmd:        COMMON_DISABLE/COMMON_ENABLE.
 *
 * @return one
 *
 */
void Ctim_EnableCmd(const Common_ControlStateType Cmd);

/**
 * @brief       Ctim get counter clock divider factor.
 *
 * @param[in]   none
 *
 * @return    counter clock divider factor.
 *
 */
Ctim_ClkDivideType Ctim_GetClockDiv(void);

/**
 * @brief       Ctim set counter clock divider factor.
 *
 * @param[in]   ClkDiv: counter clock divider factor.
 *
 * @return      none.
 *
 */
void Ctim_SetClockDiv(const Ctim_ClkDivideType ClkDiv);

/**
 * @brief       Ctim get channel active capture edge selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      channel active capture edge selection.
 *
 */
Ctim_CaptureEdgeType Ctim_GetCaptureEdge(const Ctim_ChannelIdType ChannelId);

/**
 * @brief       Ctim set channel active capture edge selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 * @param[in]   Active:     active capture edge selection.
 *
 * @return      none.
 *
 */
void Ctim_SetCaptureEdge(const Ctim_ChannelIdType ChannelId, const Ctim_CaptureEdgeType Active);

/**
 * @brief       Ctim get channel counter reset capture event selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      channel counter reset capture event selection.
 *
 */
Ctim_ResetCaptureType Ctim_GetCounterRstCapture(const Ctim_ChannelIdType ChannelId);

/**
 * @brief       Ctim set channel counter reset capture event selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 * @param[in]   ResetType:  channel counter reset capture event selection.
 *
 * @return      none.
 *
 */
void Ctim_SetCounterRstCapture(const Ctim_ChannelIdType    ChannelId,
                               const Ctim_ResetCaptureType ResetType);

/**
 * @brief       Ctim get counter value.
 *
 * @param[in]   none.
 *
 * @return      Current  counter’s value
 *
 */
uint32 Ctim_GetCounterValue(void);

/**
 * @brief       Ctim set counter value.
 *
 * @param[in]   Value:  counter’s value.
 *
 * @return      none
 *
 */
void Ctim_SetCounterValue(const uint32 Value);

/**
 * @brief       Ctim get rising edge capture value.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      Rising edge capture value.
 *
 */
uint32 Ctim_GetRisingCaptureValue(const Ctim_ChannelIdType ChannelId);

/**
 * @brief       Ctim get falling edge capture value.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      Falling edge capture value.
 *
 */
uint32 Ctim_GetFallingCaptureValue(const Ctim_ChannelIdType ChannelId);

/**
 * @brief       Ctim Install Call Back Function
 *
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  CbFun:    Callback function .
 *
 * @return none
 * @note   CTIM_INT_ALL is  invalid as input .
 */
void Ctim_InstallCallBackFunc(const Ctim_IntType IntType, Isr_CbFuncType *const CbFun);

/**
 * @brief  Ctim rising interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Ctim_Recf_DriverIrqHandler(void);

/**
 * @brief  Ctim falling interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Ctim_Fecf_DriverIrqHandler(void);

/**
 * @brief  Ctim overflow interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Ctim_Overflow_DriverIrqHandler(void);

/**
 * @brief       Ctim get INT status  function
 *
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return Int status.
 *
 */

uint32 Ctim_GetIntStatus(const Ctim_IntType IntType);

/**
 * @brief       Ctim DMA request mask/unmask function
 *
 * @param[in]  DmaType:  Select DMA request type.
 * @param[in]  IntMask:  Mask/unmask .
 *
 * @return none
 *
 */

void Ctim_DmaRequestMask(const Ctim_DmaRequestType DmaType, const Common_IntMaskType IntMask);

/** @} end of group Ctim_Global_VariableDeclaration */

/** @} end of group CTIM */

/** @} end of group Z20K48Ms_Peripheral_Driver */

#endif /* CTIM_DRV_H */
