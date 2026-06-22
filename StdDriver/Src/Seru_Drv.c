/**************************************************************************************************/
/**
 * @file      : Seru_Drv.c
 * @brief     : SERU module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Seru_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SERU
 *  @{
 */

/** @defgroup Seru_Private_MacroDefinition
 *  @{
 */
#define SERU_CHANNEL_NUM        ((uint32)24U)         /*!< SERU total channel number*/
#define SERU_RESERVED_CHANNEL   ((uint32)15U)         /*!< SERU reserved channel 15 */
#define SERU_RESERVED1_CHANNEL  ((uint32)14U)         /*!< SERU reserved channel 14 */
#define SERU_RESERVED2_CHANNEL  ((uint32)5U)          /*!< SERU reserved channel 5 */
#define SERU_CONFIG_KEY         ((uint32)0x7F1A2DFEU) /*!< SERU Config Mode Key*/
#define SERU_NORMAL_KEY         ((uint32)0x6CC92DD9U) /*!< SERU Normal Mode Key*/
#define SERU_RESET_DLY_BITWIDTH (2U)
#define SERU_CH_FLAG_MASK       (0xFFFFFEFFU)
#define SERU_CH_EN_SHIFT        ((uint32)0x0U)
#define SERU_CH_INT_CFG_SHIFT   ((uint32)0x1U)
#define SERU_CH_INT_TYP_SHIFT   ((uint32)0x2U)
#define SERU_CH_EOUT_CFG_SHIFT  ((uint32)0x3U)
#define SERU_CH_RESET_CFG_SHIFT ((uint32)0x4U)
#define SERU_CH_RESET_TYP_SHIFT ((uint32)0x5U)
#define SERU_CH_RESET_DLY_SHIFT ((uint32)0x6U)

/** @} end of group Seru_Private_MacroDefinition */

/** @defgroup Seru_Private_TypeDefinition
 *  @{
 */

/** @} end of group Seru_Private_TypeDefinition */

/** @defgroup Seru_Global_VariableDefinition
 *  @{
 */

/** @} end of group Seru_Global_VariableDefinition */

/** @defgroup Seru_Private_VariableDefinition
 *  @{
 */
/*!< SERU Register */
static Reg_Seru_BfType *const Seru_RegBfPtr = (Reg_Seru_BfType *)SERU_BASE_ADDR;
/*!< SERU Word Register */
static Reg_Seru_WType *const Seru_RegWPtr = (Reg_Seru_WType *)SERU_BASE_ADDR;

/**
 *  @brief SERU Channel Error ISR callback function pointer array
 */
static Seru_ChErrCbType *Seru_ChErrCbFunc[SERU_CHANNEL_NUM] = {
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};

/**
 *  @brief SERU Parity Error ISR callback function
 */
static Isr_CbFuncType *Seru_PErrCbFunc = NULL_PTR;

/**
 *  @brief SERU FFI channel array
 */
static const uint32 Seru_FfiCh[SERU_CHANNEL_NUM] = {
    0x00000001U, /*!< Fake Fault Injection on channel0 */
    0x00000002U, /*!< Fake Fault Injection on channel1*/
    0x00000004U, /*!< Fake Fault Injection on channel2 */
    0x00000008U, /*!< Fake Fault Injection on channel3 */
    0x00000010U, /*!< Fake Fault Injection on channel4 */
    0x00000020U, /*!< Fake Fault Injection on channel5 */
    0x00000040U, /*!< Fake Fault Injection on channel6 */
    0x00000080U, /*!< Fake Fault Injection on channel7 */
    0x00000100U, /*!< Fake Fault Injection on channel8 */
    0x00000200U, /*!< Fake Fault Injection on channel9 */
    0x00000400U, /*!< Fake Fault Injection on channel10 */
    0x00000800U, /*!< Fake Fault Injection on channel11 */
    0x00001000U, /*!< Fake Fault Injection on channel12 */
    0x00002000U, /*!< Fake Fault Injection on channel13 */
    0x00004000U, /*!< Fake Fault Injection on channel14 */
    0x00000000U, /*!< No channel15 */
    0x00010000U, /*!< Fake Fault Injection on channel16 */
    0x00020000U, /*!< Fake Fault Injection on channel17 */
    0x00040000U, /*!< Fake Fault Injection on channel18 */
    0x00080000U, /*!< Fake Fault Injection on channel19 */
    0x00100000U, /*!< Fake Fault Injection on channel20 */
    0x00200000U, /*!< Fake Fault Injection on channel21 */
    0x00400000U, /*!< Fake Fault Injection on channel22 */
    0x00800000U  /*!< Fake Fault Injection on channel23 */
};
/** @} end of group Seru_Private_VariableDefinition */

/** @defgroup Seru_Private_FunctionDeclaration
 *  @{
 */
static void Seru_WriteCfgCHnRegWithUnmaskChFlag(const Seru_ChannelNOType ChNo,
                                                const uint32 BitShift, const uint32 NewValue,
                                                const uint32 BitWidth);
static void Seru_ParityErrHandler(void);
static void Seru_ChErrHandler(void);
void        Seru_ParityErr_DriverIrqHandler(void);
void        Seru_ChErr_DriverIrqHandler(void);

/** @} end of group Seru_Private_FunctionDeclaration */

/** @defgroup Seru_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      SERU write configuration value
 *
 * @param[in]  ChNo: channel number
 * @param[in]  BitShift: field bit to be shifted
 * @param[in]  NewValue: new value to be written
 * @param[in]  BitWidth: the width of this bit field, range of [1:32]
 *
 * @return     none
 *
 */
static void Seru_WriteCfgCHnRegWithUnmaskChFlag(const Seru_ChannelNOType ChNo,
                                                const uint32 BitShift, const uint32 NewValue,
                                                const uint32 BitWidth)
{
    uint32 ConfigVal;
    ConfigVal =
        ((Seru_RegWPtr->SERU_CFG_CHn[(uint32)ChNo]) & ~(((1UL << BitWidth) - 1UL) << BitShift));
    ConfigVal |= (NewValue << BitShift);
    ConfigVal &= SERU_CH_FLAG_MASK;
    Seru_RegWPtr->SERU_CFG_CHn[(uint32)ChNo] = ConfigVal;
}

/**
 * @brief      SERU Parity Error interrupt handler
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
static void Seru_ParityErrHandler(void)
{
    /* clear parity error interrupt status */
    Seru_RegWPtr->SERU_INTF = 0x1U;

    if (Seru_PErrCbFunc != NULL_PTR)
    {
        Seru_PErrCbFunc();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SERU channel Error interrupt handler
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
static void Seru_ChErrHandler(void)
{
    uint32 IntStatus;
    uint32 ChStatus;
    uint32 ChNo;

    /* record interrupt status */
    IntStatus = (uint32)Seru_RegWPtr->SERU_CH_FLAG;

    /* clear all channel interrupt flag */
    Seru_RegWPtr->SERU_CH_FLAG = IntStatus;

    for (ChNo = (uint32)SERU_CHANNEL_0; ChNo < (uint32)SERU_CHANNEL_NUM; ChNo++)
    {

#if defined(DEV_Z20K146MB)
        if ((SERU_RESERVED_CHANNEL == ChNo) || (SERU_RESERVED1_CHANNEL == ChNo) ||
            (SERU_RESERVED2_CHANNEL == ChNo))
        {
            continue;
        }
#elif defined(DEV_Z20K148MB)
        if ((SERU_RESERVED_CHANNEL == ChNo) || (SERU_RESERVED2_CHANNEL == ChNo))
        {
            continue;
        }
#else
        if (SERU_RESERVED_CHANNEL == ChNo)
        {
            continue;
        }
#endif
        else
        {
            /* Do nothing */
        }

        ChStatus = IntStatus & (1UL << ChNo);

        if (ChStatus != 0x0U)
        {
            if (Seru_ChErrCbFunc[ChNo] != NULL_PTR)
            {
                Seru_ChErrCbFunc[ChNo]((Seru_ChannelNOType)ChNo);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      SERU Parity Error Interrupt Handler.
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Seru_ParityErr_DriverIrqHandler(void)
{
    Seru_ParityErrHandler();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      SERU channel error interrupt handler.
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Seru_ChErr_DriverIrqHandler(void)
{
    Seru_ChErrHandler();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
/** @} end of group Seru_Private_FunctionDefinition */

/** @defgroup Seru_Public_FunctionDefinition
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
void Seru_GetDefaultConfig(Seru_ChannelConfigType *const SeruConfig)
{
    COMMON_ASSERT(SeruConfig != NULL_PTR);
    SeruConfig->ResetType     = SERU_SEL_RST_NORMAL;
    SeruConfig->ResetDelay    = SERU_RST_DELAY_NO;
    SeruConfig->FFIEnable     = COMMON_DISABLE;
    SeruConfig->ResetEnable   = COMMON_DISABLE;
    SeruConfig->IntType       = SERU_SEL_INT_NORMAL;
    SeruConfig->IntEnable     = COMMON_ENABLE;
    SeruConfig->ChannelEnable = COMMON_ENABLE;
    SeruConfig->ChannelNo     = SERU_CHANNEL_0;
    SeruConfig->EoutEnable    = COMMON_DISABLE;
    SeruConfig->PolaritySel   = SERU_EOUT0_HIGH_EOUT1_LOW;
}

/**
 * @brief      Query SERU mode
 *
 * @param[in]  None
 *
 * @return     Seru_ModeType
 * @retval     SERU_CONFIG_MODE : SERU is in config mode.
 * @retval     SERU_NORMAL_MODE : SERU is in normal mode.
 *
 * @note       If SERU is in normal mode, SERU_CSR[7:0] and SERU_CFG_CHn[7:0] are
 *             not writable.
 *             If SERU is in config mode, SERU_CSR[7:0] and SERU_CFG_CHn[7:0] are
 *             writable.
 *
 */
Seru_ModeType Seru_QueryMode(void)
{
    return (((uint32)Seru_RegBfPtr->SERU_CSR.CFG_MODE != 0U) ? SERU_CONFIG_MODE : SERU_NORMAL_MODE);
}

/**
 * @brief      Config SERU, channel configuration can be changed through this function.
 *
 * @param[in]  ChannelConfig: points to the structure that stores the parameters.
 *
 * @return     None
 *
 * @note       The parameter ChannelConfig should not be passed with NULL_PTR.
 *
 */
void Seru_Init(const Seru_ChannelConfigType *const ChannelConfig)
{
    COMMON_ASSERT(ChannelConfig != NULL_PTR);
    Seru_EnterMode(SERU_CONFIG_MODE);

    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_INT_TYP_SHIFT,
                                        (uint32)(ChannelConfig->IntType), 1U);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_INT_CFG_SHIFT,
                                        (uint32)(ChannelConfig->IntEnable), 1U);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_EOUT_CFG_SHIFT,
                                        (uint32)(ChannelConfig->EoutEnable), 1U);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_RESET_TYP_SHIFT,
                                        (uint32)(ChannelConfig->ResetType), 1U);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_RESET_DLY_SHIFT,
                                        (uint32)(ChannelConfig->ResetDelay),
                                        SERU_RESET_DLY_BITWIDTH);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_RESET_CFG_SHIFT,
                                        (uint32)(ChannelConfig->ResetEnable), 1U);

    Seru_RegBfPtr->SERU_CSR.EOUT_PS = (uint32)(ChannelConfig->PolaritySel);

    if (COMMON_DISABLE == ChannelConfig->FFIEnable)
    {
        Seru_RegWPtr->SERU_CH_FFI &= ~(((uint32)1U << (uint32)ChannelConfig->ChannelNo));
    }
    else
    {
        Seru_RegWPtr->SERU_CH_FFI |= ((uint32)1U << (uint32)ChannelConfig->ChannelNo);
    }
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChannelConfig->ChannelNo, SERU_CH_EN_SHIFT,
                                        (uint32)(ChannelConfig->ChannelEnable), 1U);

    Seru_EnterMode(SERU_NORMAL_MODE);
}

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
void Seru_SetFFIEnable(const Common_ControlStateType FfiCmd)
{
    Seru_EnterMode(SERU_CONFIG_MODE);
    Seru_RegBfPtr->SERU_CSR.FFI_EN = (uint32)FfiCmd;
    Seru_EnterMode(SERU_NORMAL_MODE);
}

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
                        const Seru_ControlEoutModeType EoutMode)
{
    Seru_EnterMode(SERU_CONFIG_MODE);
    if (SERU_EOUT0_EN == EoutNum)
    {
        Seru_RegBfPtr->SERU_CSR.EOUT0_IO_EN = (uint32)EoutMode;
    }
    else if (SERU_EOUT1_EN == EoutNum)
    {
        Seru_RegBfPtr->SERU_CSR.EOUT1_IO_EN = (uint32)EoutMode;
    }
    else
    {
        /* Do nothing */
    }
    Seru_EnterMode(SERU_NORMAL_MODE);
}

/**
 * @brief      Set default value selection for EOUT (in the case of no fault generation)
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
void Seru_SetEoutPolarity(const Seru_SelectEoutPolarityType PolarityValue)
{
    Seru_EnterMode(SERU_CONFIG_MODE);
    Seru_RegBfPtr->SERU_CSR.EOUT_PS = (uint32)PolarityValue;
    Seru_EnterMode(SERU_NORMAL_MODE);
}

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
void Seru_SetParityErrorIntEnable(const Common_ControlStateType IntCmd)
{
    Seru_EnterMode(SERU_CONFIG_MODE);
    Seru_RegBfPtr->SERU_CSR.CRPAR_INT_EN = (uint32)IntCmd;
    Seru_EnterMode(SERU_NORMAL_MODE);
}

/**
 * @brief      Read register parity error flag
 *
 * @param[in]  None
 *
 * @return     Parity Error Flag
 * @retval     COMMON_RESET: No configuration register parity mismatch event occurred.
 * @retval     COMMON_SET  : Configuration register parity mismatch event occurred.
 *
 */
Common_FlagStatusType Seru_ReadParityErrorFlag(void)
{
    return ((uint32)(Seru_RegBfPtr->SERU_INTF.S_CRPAR_ERR) != 0U) ? COMMON_SET : COMMON_RESET;
}

/**
 * @brief      Clear register parity error flag
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Seru_ClearParityErrorFlag(void)
{
    Seru_RegBfPtr->SERU_INTF.S_CRPAR_ERR = 0x1U;
}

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
void Seru_EnterMode(const Seru_ModeType SeruMode)
{
    if (SERU_CONFIG_MODE == SeruMode)
    {
        Seru_RegWPtr->SERU_CFG_KEY = SERU_CONFIG_KEY;
    }
    else /* SERU_NORMAL_MODE == SeruMode */
    {
        Seru_RegWPtr->SERU_CFG_KEY = SERU_NORMAL_KEY;
    }
}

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
void Seru_SetFFIChannel(const Seru_ChannelNOType ChNo, const Common_ControlStateType ChCtrl)
{
    if (COMMON_DISABLE == ChCtrl)
    {
        Seru_RegWPtr->SERU_CH_FFI &= (~Seru_FfiCh[ChNo]);
    }
    else
    {
        Seru_RegWPtr->SERU_CH_FFI |= Seru_FfiCh[ChNo];
    }
}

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
void Seru_GenerateSWErr(const Seru_SoftwareErrChType ErrCh, const Common_ControlStateType ChCtrl)
{
    if (COMMON_DISABLE == ChCtrl)
    {
        Seru_RegWPtr->SERU_SWERR_GNT &= ~(1UL << ((uint32)ErrCh));
    }
    else
    {
        Seru_RegWPtr->SERU_SWERR_GNT |= (1UL << ((uint32)ErrCh));
    }
}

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
void Seru_SetChannelEnable(const Seru_ChannelNOType ChNo, const Common_ControlStateType ChCtrl)
{
    Seru_EnterMode(SERU_CONFIG_MODE);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChNo, SERU_CH_EN_SHIFT, (uint32)ChCtrl, 1U);
    Seru_EnterMode(SERU_NORMAL_MODE);
}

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
void Seru_SetChannelIntEnable(const Seru_ChannelNOType ChNo, const Common_ControlStateType ChCtrl)
{
    Seru_EnterMode(SERU_CONFIG_MODE);
    Seru_WriteCfgCHnRegWithUnmaskChFlag(ChNo, SERU_CH_INT_CFG_SHIFT, (uint32)ChCtrl, 1U);
    Seru_EnterMode(SERU_NORMAL_MODE);
}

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
Common_FlagStatusType Seru_GetChannelErrFlag(const Seru_ChannelNOType ChNo)
{
    return (0U == (((uint32)Seru_RegWPtr->SERU_CH_FLAG) & ((uint32)Seru_FfiCh[ChNo])))
               ? COMMON_RESET
               : COMMON_SET;
}

/**
 * @brief      Clear channel error flag
 *
 * @param[in]  ChNo : channel number.
 *
 * @return     None
 *
 */
void Seru_ClearChannelErrFlag(const Seru_ChannelNOType ChNo)
{
    Seru_RegWPtr->SERU_CH_FLAG = Seru_FfiCh[ChNo];
}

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
                                        Seru_ChErrCbType *const  CbFun)
{
    Seru_ChErrCbFunc[ChNo] = CbFun;
}

/**
 * @brief      SERU install parity error callback function
 *
 * @param[in]  ParityErrCb: Callback function pointer.
 *
 * @return     None
 *
 */
void Seru_InstallParityErrCallbackFunc(Isr_CbFuncType *const ParityErrCb)
{
    Seru_PErrCbFunc = ParityErrCb;
}

/** @} end of group Seru_Public_FunctionDeclaration */

/** @} end of group SERU */

/** @} end of group Z20K148MS_Peripheral_Driver */
