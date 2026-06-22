/**************************************************************************************************/
/**
 * @file      : Stim_Drv.c
 * @brief     : Stim module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Stim_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup STIM
 *  @{
 */

/** @defgroup Stim_Private_MacroDefinition
 *  @{
 */
#define STIM_CHANNEL_NUM (0x4U)

#define STIM_SC_FREE_COUNT_CONFIG_MASK ((uint32)0x00008C7FU)
#define STIM_SC_PSRC_POL_MASK          ((uint32)0x00008380U)
#define STIM_SC_DMAE_MASK              ((uint32)0x00009000U)
#define STIM_SC_IE_MASK                ((uint32)0x0000A000U)
#define STIM_SC_EN_MASK                ((uint32)0x0000C000U)

#define STIM_SC_PSDIV_SHIFT  (2U)
#define STIM_SC_PSEN_SHIFT   (6U)
#define STIM_SC_POL_SHIFT    (7U)
#define STIM_SC_PSRC_SHIFT   (8U)
#define STIM_SC_MODE_SHIFT   (10U)
#define STIM_SC_RSTDIS_SHIFT (11U)
#define STIM_SC_DMAE_SHIFT   (12U)
#define STIM_SC_IE_SHIFT     (13U)
#define STIM_SC_EN_SHIFT     (14U)

/** @} end of group Stim_Private_MacroDefinition */

/** @defgroup Stim_Private_TypeDefinition
 *  @{
 */

/** @} end of group Stim_Private_TypeDefinition */

/** @defgroup Stim_Global_VariableDefinition
 *  @{
 */

/** @} end of group Stim_Global_VariableDefinition */

/** @defgroup Stim_Private_VariableDefinition
 *  @{
 */

/**
 * @brief     Stim register address.
 */
static Reg_Stim_BfType *const Stim_RegBfPtr = (Reg_Stim_BfType *)STIM_BASE_ADDR;
static Reg_Stim_WType *const  Stim_RegWPtr = (Reg_Stim_WType *)STIM_BASE_ADDR;

/**
 *  @brief STIM ISR callback function pointer array
 */
static Isr_CbFuncType *Stim_IsrCb[STIM_CHANNEL_NUM] = {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};

/** @} end of group Stim_Private_VariableDefinition */

/** @defgroup Stim_Private_FunctionDeclaration
 *  @{
 */
static void Stim_IntHandler(const Stim_ChannelType StimCh);
void        Stim_Ch0_DriverIrqHandler(void);
void        Stim_Ch1_DriverIrqHandler(void);
void        Stim_Ch2_DriverIrqHandler(void);
void        Stim_Ch3_DriverIrqHandler(void);

/** @} end of group Stim_Private_FunctionDeclaration */

/** @defgroup Stim_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     Stim interrupt handler.
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    None
 *
 */
static void Stim_IntHandler(const Stim_ChannelType StimCh)
{
    uint32 IntStatus;

    /* Read the interrupt status */
    IntStatus = Stim_RegBfPtr->STIM_SC[StimCh].FLAG;
    /* only check enabled interrupt */
    IntStatus = IntStatus & (uint32)(Stim_RegBfPtr->STIM_SC[StimCh].IE);
    /* clear the interrupt */
    Stim_RegBfPtr->STIM_SC[StimCh].FLAG = IntStatus;

    if (IntStatus != 0U)
    {
        if (Stim_IsrCb[StimCh] != NULL_PTR)
        {
            Stim_IsrCb[StimCh]();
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

/**
 * @brief  STIM Channel 0 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Stim_Ch0_DriverIrqHandler(void)
{
    Stim_IntHandler(STIM_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  STIM Channel 1 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Stim_Ch1_DriverIrqHandler(void)
{
    Stim_IntHandler(STIM_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  STIM Channel 2 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Stim_Ch2_DriverIrqHandler(void)
{
    Stim_IntHandler(STIM_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  STIM Channel 3 interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Stim_Ch3_DriverIrqHandler(void)
{
    Stim_IntHandler(STIM_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
/** @} end of group Stim_Private_FunctionDefinition */

/** @defgroup Stim_Public_FunctionDefinition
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
void Stim_InstallCallBackFunc(const Stim_ChannelType StimCh, Isr_CbFuncType *const CbFuncPtr)
{
    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    Stim_IsrCb[StimCh] = CbFuncPtr;
}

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
void Stim_Init(const Stim_ChannelType StimCh, const Stim_ConfigType *const StimConfigStruct)
{
    uint32 StimSc;

    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));
    COMMON_ASSERT(NULL_PTR != StimConfigStruct);

    if (STIM_PULSE_COUNT == StimConfigStruct->WorkMode)
    {
        StimSc = Stim_RegWPtr->STIM_SC[StimCh];
        StimSc &= (~STIM_SC_PSRC_POL_MASK);
        StimSc |= ((((uint32)StimConfigStruct->PinSource) << STIM_SC_PSRC_SHIFT) |
                   (((uint32)StimConfigStruct->PinPolarity) << STIM_SC_POL_SHIFT));
        Stim_RegWPtr->STIM_SC[StimCh] = StimSc;
    }
    else
    {
        /* Do nothing */
    }

    Stim_RegBfPtr->STIM_CV[StimCh].CV = (uint32)StimConfigStruct->CompareValue;

    StimSc = Stim_RegWPtr->STIM_SC[StimCh];
    StimSc &= (~STIM_SC_FREE_COUNT_CONFIG_MASK);
    StimSc |= (((uint32)StimConfigStruct->ClockSource) |
               (((uint32)StimConfigStruct->WorkMode) << STIM_SC_MODE_SHIFT) |
               (((uint32)StimConfigStruct->CountResetMode) << STIM_SC_RSTDIS_SHIFT) |
               (((uint32)StimConfigStruct->PrescalerMode) << STIM_SC_PSEN_SHIFT) |
               (((uint32)StimConfigStruct->PrescalerOrFilterValue) << STIM_SC_PSDIV_SHIFT));
    Stim_RegWPtr->STIM_SC[StimCh] = StimSc;
}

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
void Stim_SetCompareValue(const Stim_ChannelType StimCh, const uint32 CompareValue)
{
    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    /* Set compare value */
    Stim_RegWPtr->STIM_CV[StimCh] = (uint32)CompareValue;
}

/**
 * @brief     Current Value of stim
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    Value of stim.
 *
 */
uint32 Stim_GetCurrentCounterValue(const Stim_ChannelType StimCh)
{
    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    return ((uint32)Stim_RegWPtr->STIM_CNT[StimCh]);
}

/**
 * @brief     Enable stim. This API should be called after finishing configuration.
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    none
 *
 */
void Stim_Enable(const Stim_ChannelType StimCh)
{
    uint32 TempX;

    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    TempX = Stim_RegWPtr->STIM_SC[StimCh];
    TempX = (TempX & (~STIM_SC_EN_MASK)) | (((uint32)0x1U) << STIM_SC_EN_SHIFT);
    Stim_RegWPtr->STIM_SC[StimCh] = TempX;
}

/**
 * @brief      Disable stim
 *
 * @param[in]  StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return     none
 *
 */
void Stim_Disable(const Stim_ChannelType StimCh)
{
    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    Stim_RegWPtr->STIM_SC[StimCh] &= (~STIM_SC_EN_MASK);
}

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
void Stim_SetIntMask(const Stim_ChannelType StimCh, const Common_IntMaskType IntMask)
{
    uint32 TempX;

    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    TempX = Stim_RegWPtr->STIM_SC[StimCh];

    /* Mask/Unmask the timer interrupt */
    if (COMMON_UNMASK == IntMask)
    {
        TempX = (TempX & (~STIM_SC_IE_MASK)) | (((uint32)0x1U) << STIM_SC_IE_SHIFT);
    }
    else
    {
        TempX = (TempX & (~STIM_SC_IE_MASK));
    }

    Stim_RegWPtr->STIM_SC[StimCh] = TempX;
}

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
void Stim_EnableDma(const Stim_ChannelType StimCh, const Common_ControlStateType NewState)
{
    uint32 TempX;

    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    TempX = Stim_RegWPtr->STIM_SC[StimCh];
    TempX = ((TempX & (~STIM_SC_DMAE_MASK)) | (((uint32)NewState) << STIM_SC_DMAE_SHIFT));
    Stim_RegWPtr->STIM_SC[StimCh] = TempX;
}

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
Common_FlagStatusType Stim_GetStatus(const Stim_ChannelType StimCh)
{

    Common_FlagStatusType IntBitStatus;

    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    IntBitStatus = (((uint32)(Stim_RegBfPtr->STIM_SC[StimCh].FLAG) != (uint32)0x0U) ? COMMON_SET
                                                                                    : COMMON_RESET);

    return IntBitStatus;
}

/**
 * @brief     Clear the interrupt of stim
 *
 * @param[in] StimCh: Select the stim number,should be STIM_0, STIM_1, STIM_2, STIM_3.
 *
 * @return    none
 *
 */
void Stim_ClearInt(const Stim_ChannelType StimCh)
{
    COMMON_ASSERT(((uint32)StimCh < STIM_CHANNEL_NUM));

    /* Write 1 to clear interrupt */
    Stim_RegBfPtr->STIM_SC[StimCh].FLAG = (uint32)0x1U;
}

/** @} end of group Stim_Public_FunctionDefinition */

/** @} end of group STIM */

/** @} end of group Z20K148MS_Peripheral_Driver */
