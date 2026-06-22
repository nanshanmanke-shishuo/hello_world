/**************************************************************************************************/
/**
 * @file      : Seru_Drv.h
 * @brief     : SERU module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SERU_DRV_H
#define SERU_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SERU
 *  @{
 */

/** @defgroup Seru_Public_MacroDefinition
 *  @{
 */

/** @} end of group Seru_Public_MacroDefinition */

/** @defgroup Seru_Public_TypeDefinition
 *  @{
 */
/**
 *  @brief SERU mode type definition
 */
typedef enum
{
    SERU_NORMAL_MODE = 0U, /*!< In normal mode  */
    SERU_CONFIG_MODE       /*!< In config mode  */
} Seru_ModeType;

/**
 *  @brief Error output type definition
 */
typedef enum
{
    SERU_EOUT0_EN = 0U, /*!< EOUT0 to external pin  */
    SERU_EOUT1_EN       /*!< EOUT1 to external pin  */
} Seru_ErrorOutputNumType;

/**
 *  @brief EOUT bypass PORT control or not definition
 */
typedef enum
{
    SERU_EOUT_PORT = 0U, /*!< EOUT is controlled by PORT ALT selection to output */
    SERU_EOUT_EXTERNAL   /*!< EOUT is bypassed PORT control to output external pin directly */
} Seru_ControlEoutModeType;

/**
 *  @brief EOUT Polarity Selection definition
 */
typedef enum
{
    SERU_EOUT0_HIGH_EOUT1_LOW = 0U, /*!< EOUT1 is low, and EOUT0 is high as default */
    SERU_EOUT0_LOW_EOUT1_HIGH       /*!< EOUT1 is high, and EOUT0 is low as default */
} Seru_SelectEoutPolarityType;

/**
 *  @brief software error generate channel definition
 */
typedef enum
{
    SERU_SWERR_CH0 = 0U, /*!< software error generate channel 0 */
    SERU_SWERR_CH1,      /*!< software error generate channel 1 */
    SERU_SWERR_CH2       /*!< software error generate channel 2 */
} Seru_SoftwareErrChType;

/**
 *  @brief delay for reset generation type definition
 */
typedef enum
{
    SERU_RST_DELAY_NO = 0U, /*!< No delay for reset generation */
    SERU_RST_DELAY_32,      /*!< 2048 FRO64M cycle for reset delay (32us) */
    SERU_RST_DELAY_64,      /*!< 4096 FRO64M cycle for reset delay (64us) */
    SERU_RST_DELAY_128      /*!< 8192 FRO64M cycle for reset delay (128us) */
} Seru_ResetDelayType;

/**
 *  @brief select reset type definition
 */
typedef enum
{
    SERU_SEL_RST_NORMAL = 0U, /*!< Normal reset is selected */
    SERU_SEL_RST_COLD         /*!< Cold reset is selected */
} Seru_SelectResetType;

/**
 *  @brief SERU channel No. type definition
 */
typedef enum
{
    SERU_CHANNEL_0  = 0U,  /*!< Channel 0 is selected */
    SERU_CHANNEL_1  = 1U,  /*!< Channel 1 is selected */
    SERU_CHANNEL_2  = 2U,  /*!< Channel 2 is selected */
    SERU_CHANNEL_3  = 3U,  /*!< Channel 3 is selected */
    SERU_CHANNEL_4  = 4U,  /*!< Channel 4 is selected */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SERU_CHANNEL_5  = 5U,  /*!< Channel 5 is selected */
#endif
    SERU_CHANNEL_6  = 6U,  /*!< Channel 6 is selected */
    SERU_CHANNEL_7  = 7U,  /*!< Channel 7 is selected */
    SERU_CHANNEL_8  = 8U,  /*!< Channel 8 is selected */
    SERU_CHANNEL_9  = 9U,  /*!< Channel 9 is selected */
    SERU_CHANNEL_10 = 10U, /*!< Channel 10 is selected */
    SERU_CHANNEL_11 = 11U, /*!< Channel 11 is selected */
    SERU_CHANNEL_12 = 12U, /*!< Channel 12 is selected */
    SERU_CHANNEL_13 = 13U, /*!< Channel 13 is selected */
#ifndef DEV_Z20K146MB
    SERU_CHANNEL_14 = 14U, /*!< Channel 14 is selected */
#endif
    SERU_CHANNEL_16 = 16U, /*!< Channel 16 is selected */
    SERU_CHANNEL_17 = 17U, /*!< Channel 17 is selected */
    SERU_CHANNEL_18 = 18U, /*!< Channel 18 is selected */
    SERU_CHANNEL_19 = 19U, /*!< Channel 19 is selected */
    SERU_CHANNEL_20 = 20U, /*!< Channel 20 is selected */
    SERU_CHANNEL_21 = 21U, /*!< Channel 21 is selected */
    SERU_CHANNEL_22 = 22U, /*!< Channel 22 is selected */
    SERU_CHANNEL_23 = 23U  /*!< Channel 23 is selected */
} Seru_ChannelNOType;

/**
 *  @brief  Interrupt type definition
 */
typedef enum
{
    SERU_SEL_INT_NORMAL = 0U, /*!< Normal interrupt is selected*/
    SERU_SEL_INT_NMI          /*!< NMI is selected */
} Seru_IntType;

/**
 *  @brief SERU channel 0-23 callback function type
 */
typedef void(Seru_ChErrCbType)(Seru_ChannelNOType SeruCh);

/**
 *  @brief SERU channel configure type definition
 */
typedef struct
{
    /*!< Configure SERU reset type
     - SERU_SEL_RST_NORMAL (0): Normal reset is selected
     - SERU_SEL_RST_COLD   (1): Cold reset is selected */
    Seru_SelectResetType ResetType;

    /*!< Configure reset generation delay
     - SERU_RST_DELAY_NO (0) : no delay for reset generation
     - SERU_RST_DELAY_32 (1) : 2048 FRO64M cycle for reset delay (32us)
     - SERU_RST_DELAY_64 (2) : 4096 FRO64M cycle for reset delay (64us)
     - SERU_RST_DELAY_128 (3): 8192 FRO64M cycle for reset delay (128us) */
    Seru_ResetDelayType ResetDelay;

    /*!< Enable or disable fake fault injection
     - COMMON_DISABLE (0): no action
     - COMMON_ENABLE  (1): Fake fault injection at corresponding fault */
    Common_ControlStateType FFIEnable;

    /*!< Enable or disable reset generation
     - COMMON_DISABLE (0): Error input on this channel  does not generate reset
     - COMMON_ENABLE  (1): Error input on this channel generates reset */
    Common_ControlStateType ResetEnable;

    /*!< Set interrupt type
     - SERU_SEL_INT_NORMAL (0): Normal interrupt is selected
     - SERU_SEL_INT_NMI (1)   :  NMI is selected */
    Seru_IntType IntType;

    /*!< Enable or disable interrupt generation
     - COMMON_DISABLE (0): Error input on this channel  does not generate interrupt
     - COMMON_ENABLE  (1): Error input on this channel  generates interrupt */
    Common_ControlStateType IntEnable;

    /*!< Enable or disable channel
     - COMMON_DISABLE (0): Channel is disabled, no respond for error generation
     - COMMON_ENABLE  (1): Channel is enabled */
    Common_ControlStateType ChannelEnable;

    /*!< channel number
     - SERU_CHANNEL_0: Channel 0
     - SERU_CHANNEL_1: Channel 1
     - ***
     - SERU_CHANNEL_14: Channel 14
     - SERU_CHANNEL_16: Channel 16
     - ***
     - SERU_CHANNEL_23: Channel 23*/
    Seru_ChannelNOType ChannelNo;

    /*!< Enable or disable EOUT report
     - COMMON_DISABLE (0): Error input on this channel does not generate EOUT fault state
     - COMMON_ENABLE  (1): Error input on this channel generates EOUT fault state */
    Common_ControlStateType EoutEnable;

    /*!< default value selection for EOUT
 - SERU_EOUT0_HIGH_EOUT1_LOW (0): EOUT1 is low, and EOUT0 is high
 - SERU_EOUT0_LOW_EOUT1_HIGH (1): EOUT1 is high, and EOUT0 is low */
    Seru_SelectEoutPolarityType PolaritySel;
} Seru_ChannelConfigType;

/** @} end of group Seru_Public_TypeDefinition */

/** @defgroup Seru_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Seru_Global_VariableDeclaration */

/** @defgroup Seru_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Sets the SERU configuration structure to default values.
 *
 * @param[out] SeruConfig: a pointer to the configuration structure
 *
 * @return     None
 *
 * @note       The parameter SeruConfig should not be passed with NULL_PTR.
 *
 */
void Seru_GetDefaultConfig(Seru_ChannelConfigType *const SeruConfig);

/**
 * @brief      Query SERU mode
 *
 * @param[in]  None
 *
 * @return     Seru_ModeType
 * @retval     SERU_CONFIG_MODE : SERU is in config mode.
 * @retval     SERU_NORMAL_MODE : SERU is in normal mode.
 *
 * @note       If SERU is in normal mode, SERU_CSR[7:0] and SERU_CFG_CHx[7:0] are
 *             not writable.
 *             If SERU is in config mode, SERU_CSR[7:0] and SERU_CFG_CHx[7:0] are
 *             writable.
 *
 */
Seru_ModeType Seru_QueryMode(void);

/**
 * @brief      Config SERU, channel configuration can be changed through this function.
 *
 * @param[in]  ChannelConfig: points to the struct that stores the parameters.
 *
 * @return     None
 *
 * @note       The parameter ChannelConfig should not be passed with NULL_PTR.
 *
 */
void Seru_Init(const Seru_ChannelConfigType *const ChannelConfig);

/**
 * @brief      Enable or disable fake fault injection
 *
 * @param[in]  FfiCmd: control fake fault injection
 *                      - COMMON_DISABLE: Disable fake fault injection.
 *                      - COMMON_ENABLE : Enable fake fault injection.
 *
 * @return     None
 *
 */
void Seru_SetFFIEnable(const Common_ControlStateType FfiCmd);

/**
 * @brief        Set EOUT bypass PORT control or not
 *
 * @param[in]    EoutNum : Select error output
 *                         - SERU_EOUT0_EN: Enable EOUT0
 *                         - SERU_EOUT1_EN: Enable EOUT1
 *
 * @param[in]    EoutMode: Control error output mode
 *                         - SERU_EOUT_PORT    : EOUT is controlled by PORT ALT
 *                           selection to output.
 *                         - SERU_EOUT_EXTERNAL: EOUT is bypassed PORT control
                             to output external pin directly.
 *
 * @return       None
 *
 */
void Seru_SetEoutEnable(const Seru_ErrorOutputNumType  EoutNum,
                        const Seru_ControlEoutModeType EoutMode);

/**
 * @brief      Set default value Selection for EOUT (in the case of no fault generation)
 *
 * @param[in]  PolarityValue: EOUT Polarity Selection
 *                            - SERU_EOUT0_HIGH_EOUT1_LOW: EOUT1 is low, EOUT0
 *                              is high as default.
 *                            - SERU_EOUT0_LOW_EOUT1_HIGH: EOUT0 is low, EOUT1
 *                              is high as default.
 *
 * @return     None
 *
 */
void Seru_SetEoutPolarity(const Seru_SelectEoutPolarityType PolarityValue);

/**
 * @brief      SERU internal error flag will be set if the mismatch of
 *             configuration register parity is detected
 *
 * @param[in]  IntCmd: Control register parity error interrupt enable
 *                     - COMMON_DISABLE: SERU parity error interrupt is disabled
 *                     - COMMON_ENABLE : SERU parity error interrupt is enabled
 *
 * @return     None
 *
 */
void Seru_SetParityErrorIntEnable(const Common_ControlStateType IntCmd);

/**
 * @brief      Read Register Parity Error Flag
 *
 * @param[in]  None
 *
 * @return     Parity Error Flag
 * @retval     COMMON_RESET: No configuration register parity mismatch event occurred.
 * @retval     COMMON_SET  : Configuration register parity mismatch event occurred.
 *
 */
Common_FlagStatusType Seru_ReadParityErrorFlag(void);

/**
 * @brief      Clear register parity error flag
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Seru_ClearParityErrorFlag(void);

/**
 * @brief      Configure SERU mode, set SERU to config mode or return to normal mode
 *
 * @param[in]  SeruMode: select SERU mode
 *                       - SERU_CONFIG_MODE : SERU enters config mode.
 *                       - SERU_NORMAL_MODE : SERU enters normal mode.
 *
 * @return     None
 *
 */
void Seru_EnterMode(const Seru_ModeType SeruMode);

/**
 * @brief      Set fake fault injection at corresponding channel
 *
 * @param[in]  ChNo : channel number
 * @param[in]  ChCtrl: disable or enable channel
 *                     - COMMON_DISABLE: No fake fault injection on channel
 *                     - COMMON_ENABLE : Generate fake fault injection on channel
 *
 * @return     None
 *
 */
void Seru_SetFFIChannel(const Seru_ChannelNOType ChNo, const Common_ControlStateType ChCtrl);

/**
 * @brief      Select software error generate channel
 *
 * @param[in]  ErrCh : select channel
 *                     - SERU_SWERR_CH0: Software error generate on channel 0
 *                     - SERU_SWERR_CH1: Software error generate on channel 1
 *                     - SERU_SWERR_CH2: Software error generate on channel 2
 * @param[in]  ChCtrl: disable or enable channel
 *                     - COMMON_DISABLE: No action or software error cancelled
 *                     - COMMON_ENABLE : Generate software error
 *
 * @return     None
 *
 */
void Seru_GenerateSWErr(const Seru_SoftwareErrChType ErrCh, const Common_ControlStateType ChCtrl);

/**
 * @brief      Channel enable, no response for error generate when disable
 *
 * @param[in]  ChNo : channel number
 * @param[in]  ChCtrl: Disable or enable channel.
 *                     - COMMON_DISABLE: Disable channel
 *                     - COMMON_ENABLE : Enable channel
 *
 * @return     None
 *
 */
void Seru_SetChannelEnable(const Seru_ChannelNOType ChNo, const Common_ControlStateType ChCtrl);

/**
 * @brief      Channel interrupt enable
 *
 * @param[in]  ChNo : channel number.
 * @param[in]  ChCtrl: Disable or enable channel interrupt.
 *                     - COMMON_DISABLE: Disable channel interrupt
 *                     - COMMON_ENABLE : Enable channel interrupt
 *
 * @return     None
 *
 */
void Seru_SetChannelIntEnable(const Seru_ChannelNOType ChNo, const Common_ControlStateType ChCtrl);

/**
 * @brief      Read specific channel error flag
 *
 * @param[in]  ChNo : channel number of which user gets the error flag
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET : Specific channel does not generate error flag
 * @retval     COMMON_SET : Specific channel generates error flag
 *
 */
Common_FlagStatusType Seru_GetChannelErrFlag(const Seru_ChannelNOType ChNo);

/**
 * @brief      Clear channel error flag
 *
 * @param[in]  ChNo : channel number.
 *
 * @return     None
 *
 */
void Seru_ClearChannelErrFlag(const Seru_ChannelNOType ChNo);

/**
 * @brief      SERU install channel error callback function
 *
 * @param[in]  ChNo: SERU channel number
 * @param[in]  CbFun: Callback function pointer.
 *
 * @return     None
 *
 */
void Seru_InstallChannelErrCallbackFunc(const Seru_ChannelNOType ChNo,
                                        Seru_ChErrCbType *const  CbFun);

/**
 * @brief      SERU install parity error callback function
 *
 * @param[in]  ParityErrCb: Callback function pointer.
 *
 * @return     None
 *
 */
void Seru_InstallParityErrCallbackFunc(Isr_CbFuncType *const ParityErrCb);

/** @} end of group Seru_Public_FunctionDeclaration */

/** @} end of group SERU */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* EIRU_DRV_H */
