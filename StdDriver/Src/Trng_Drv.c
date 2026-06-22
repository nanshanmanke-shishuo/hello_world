/**************************************************************************************************/
/**
 * @file      : Trng_Drv.c
 * @brief     : Trng module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Trng_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TRNG
 *  @{
 */

/** @defgroup Trng_Private_MacroDefinition
 *  @{
 */

/**
 * @brief Mask to determine if the current random number is valid
 */
#define TRNG_RAWCTRDRBGRND_VA_MASK (0x00010000U)

/**
 * @brief Random number mask
 */
#define TRNG_RAWCTRDRBGRND_DATA_MASK (0x0000FFFFU)

/**
 * @brief Flying test interval(set = 20 * 1000bit)
 */
#define TRNG_FLYING_TEST_INTERVAL (0x00000014U)

/**
 * @brief The maximum interval cycle between sampling 1 bit from entropy source
 */
#define TRNG_SAMPLE_DIV (15U)

/**
 * @brief Open whole entropy source
 */
#define TRNG_OPEN_WHOLE_ENTROPY_SRC (0x000000FFU)

/**
 * @brief Enable all flyingtests
 */
#define TRNG_ENABLE_ALL_TEST (0x0FU)

/** @} end of group Trng_Private_MacroDefinition */

/** @defgroup Trng_Private_TypeDefinition
 *  @{
 */

/** @} end of group Trng_Private_TypeDefinition */

/** @defgroup Trng_Global_VariableDefinition
 *  @{
 */

/** @} end of group Trng_Global_VariableDefinition */

/** @defgroup Trng_Private_VariableDefinition
 *  @{
 */

/**
 * @brief TRNG register pointer
 */
static Reg_Trng_WType *const Trng_RegWPtr = (Reg_Trng_WType *)TRNG_BASE_ADDR;

static Reg_Trng_BfType *const Trng_RegBfPtr = (Reg_Trng_BfType *)TRNG_BASE_ADDR;

/**
 * @brief TRNG install callback function vector
 */
static Isr_CbFuncType *Trng_IsrCallbackPtr[TRNG_INT_ALL] = {
    NULL_PTR, /*!< Seed generation interrupt. */
    NULL_PTR, /*!< Monobit test failure interrupt. */
    NULL_PTR, /*!< Run test failure interrupt. */
    NULL_PTR, /*!< Long run test failure interrupt. */
    NULL_PTR  /*!< Poker test failure interrupt. */
};

/**
 * @brief TRNG interrupt mask array
 */
static const uint32 Trng_IntBitMask[(uint32)TRNG_INT_ALL + 1U] = {
    0x00000001U, /*!< Seed generation interrupt mask. */
    0x00000100U, /*!< Monobit test failure interrupt mask. */
    0x00000200U, /*!< Run test failure interrupt mask. */
    0x00000400U, /*!< Long run test failure interrupt mask. */
    0x00000800U, /*!< Poker test failure interrupt mask. */
    0x00000F01U  /*!< All interrupt mask. */
};

/** @} end of group Trng_Private_VariableDefinition */

/** @defgroup Trng_Global_VariableDefinition
 *  @{
 */

/** @} end of group Trng_Global_VariableDefinition */

/** @defgroup Trng_Private_FunctionDeclaration
 *  @{
 */

void Trng_DriverIrqHandler(void);

/** @} end of group Trng_Private_FunctionDeclaration */

/** @defgroup Trng_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      TRNG interrupt handle
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_DriverIrqHandler(void)
{
    uint32 Status = Trng_RegWPtr->TRNG_INTERRUPT_STATUS;
    uint32 Loop, IntMask;
    IntMask = Trng_RegWPtr->TRNG_INTERRUPT_ENABLE;
    Status &= Trng_IntBitMask[TRNG_INT_ALL];
    Status &= IntMask;

    Trng_RegWPtr->TRNG_INTERRUPT_CLEAR = Status;
    for (Loop = (uint32)TRNG_INT_SEEDGEN; Loop < (uint32)TRNG_INT_ALL; Loop++)
    {
        if (0U != (Status & Trng_IntBitMask[Loop]))
        {
            if (NULL_PTR != Trng_IsrCallbackPtr[Loop])
            {
                Trng_IsrCallbackPtr[Loop]();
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
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Trng_Private_FunctionDefinition */

/** @defgroup Trng_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Get TRNG status
 *
 * @param[in]  none
 *
 * @return     Trng_StatusType: TRNG status type.
 * @retval     TRNG_IDLE: The TRNG IP is ready to accept a new operation.
 * @retval     TRNG_BUSY: The TRNG IP is busy.
 *
 */
Trng_StatusType Trng_GetStatus(void)
{
    Trng_StatusType Ret;
    if (1U == (uint32)(Trng_RegBfPtr->TRNG_STATUS.TRNG_STATUS))
    {
        Ret = TRNG_BUSY;
    }
    else
    {
        Ret = TRNG_IDLE;
    }
    return Ret;
}

/**
 * @brief      TRNG configuration function
 *
 * @param[in]  ConfigPtr: Point to configuration structure.
 *
 * @return     Common_ResultStatusType: Result of TRNG configure operation.
 * @retval     COMMON_ERR: Failed to configure TRNG.
 * @retval     COMMON_SUCC: Succeed to configure TRNG.
 *
 * @note       1) If the TRNG is already working, the user needs to first call the
 *                Trng_Disable() to disable the TRNG.
 *             2) ConfigPtr->ReseedInterval is the number of outputs that are produced during
 *                a seed period. One output is equal to getting 128bit length random data.
 *                When set to 0, no random data will be generated.
 *             3) Recommended enable all flying tests.
 *                Users can pass into the combination of several flying tests.
 *
 */
Common_ResultStatusType Trng_Config(const Trng_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    const uint32            Status = Trng_RegBfPtr->TRNG_STATUS.TRNG_STATUS;
    if ((0U == Status) && (NULL_PTR != ConfigPtr))
    {
        /* Immediately sample after turning on the entropy source */
        Trng_RegBfPtr->TRNG_CTRL.SAMPLE_ADJUST = 0U;
        Trng_RegBfPtr->TRNG_CTRL.SAMPLE_DIV = 0U;
        if (((uint32)(ConfigPtr->FlyingTestType) <= TRNG_ENABLE_ALL_TEST) &&
            ((uint32)(ConfigPtr->ReseedInterval) > 0U))
        {
            Trng_RegBfPtr->TRNG_FLYING_TEST_CTRL.FLYING_TEST_ENABLE =
                (uint32)(ConfigPtr->FlyingTestType);
            if (0U != (uint32)(Trng_RegBfPtr->TRNG_FLYING_TEST_CTRL.FLYING_TEST_ENABLE))
            {
                Trng_RegBfPtr->TRNG_FLYING_TEST_CTRL.FLYING_TEST_PARAMETER =
                    TRNG_FLYING_TEST_INTERVAL;
            }
            else
            {
                /* Do nothing */
            }
            Trng_RegWPtr->TRNG_RESEED_LIMIT = (uint32)(ConfigPtr->ReseedInterval);
            Trng_RegWPtr->TRNG_PERSONALIZATION_STRING0 = ConfigPtr->PersonalizationString0;
            Trng_RegWPtr->TRNG_PERSONALIZATION_STRING1 = ConfigPtr->PersonalizationString1;
            Trng_RegWPtr->TRNG_ADDITIONAL_INPUT0 = ConfigPtr->AdditionalInput0;
            Trng_RegWPtr->TRNG_ADDITIONAL_INPUT1 = ConfigPtr->AdditionalInput1;
            Ret = COMMON_SUCC;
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
    return Ret;
}

/**
 * @brief      Slightly adjust the frequency of sampling from entropy source function
 *
 * @param[in]  Offset: Offset value.
 *
 * @return     none
 *
 * @note       1) The user needs to call this function only if the seed is difficult to
 *                pass the flying test.
 *             2) Adjust the time(function clock period) before Trng_Enable() and after
 *                Trng_Config().
 *
 */
void Trng_AdjustSampleFrequency(const uint8 Offset)
{
    Trng_RegBfPtr->TRNG_CTRL.SAMPLE_ADJUST = Offset;
}

/**
 * @brief      Adjust the interval cycle of sampling from entropy source function
 *
 * @param[in]  Offset: Offset value.
 *
 * @return     none
 *
 * @note       1) Adjust the interval cycle between sampling 1 bit from entropy source.
 *             2) The adjustment value will not exceed 15.
 *             3) Call this API before Trng_Enable() and after Trng_Config().
 *
 */
void Trng_AdjustSampleDiv(const uint8 Offset)
{
    uint32 TempOffset = Offset;
    if (TempOffset > TRNG_SAMPLE_DIV)
    {
        TempOffset = TRNG_SAMPLE_DIV;
    }
    else
    {
        /* Do nothing */
    }
    Trng_RegBfPtr->TRNG_CTRL.SAMPLE_DIV = TempOffset;
}

/**
 * @brief      Enable TRNG function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_Enable(void)
{
    Trng_RegBfPtr->TRNG_CTRL.ENTROPY_GEN_ENABLE = TRNG_OPEN_WHOLE_ENTROPY_SRC;
    Trng_RegBfPtr->TRNG_CTRL.RNG_ENABLE = 1U;
}

/**
 * @brief      Disable TRNG function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_Disable(void)
{
    Trng_RegBfPtr->TRNG_CTRL.RNG_ENABLE = 0U;
    Trng_RegBfPtr->TRNG_CTRL.ENTROPY_GEN_ENABLE = 0U;
}

/**
 * @brief      Manually update the seed function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_Reseed(void)
{
    Trng_RegWPtr->TRNG_ENCRY_RESEED = 1U;
}

/**
 * @brief      Get 16-bit random data function
 *
 * @param[out] RandomPtr: Point to the buffer holding random data.
 *
 * @return     Common_ResultStatusType: Result of getting CTR-DRBG random data.
 * @retval     COMMON_ERR: The CTR-DRBG random data is invalid or RandomPtr is NULL.
 * @retval     COMMON_SUCC: Get CTR-DRBG random data successfully.
 *
 */
Common_ResultStatusType Trng_GetRandom(uint16 *const RandomPtr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint32                  RegValue = Trng_RegWPtr->TRNG_OUTPUT_DRBG;
    volatile uint32         Count = 0U;
    if (NULL_PTR != RandomPtr)
    {
        while ((Count < TRNG_TIMEOUT_WAIT_CNT) && (0U == (RegValue & TRNG_RAWCTRDRBGRND_VA_MASK)))
        {
            RegValue = Trng_RegWPtr->TRNG_OUTPUT_DRBG;
            Count = Count + 1U;
        }
        if (0U != (RegValue & TRNG_RAWCTRDRBGRND_VA_MASK))
        {
            *RandomPtr = (uint16)(RegValue & TRNG_RAWCTRDRBGRND_DATA_MASK);
            Ret = COMMON_SUCC;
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
    return Ret;
}

/**
 * @brief      Get TRNG interrupt flag function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: Can not be imported because can not get all interrupts
 *                                      status at once
 *
 * @return     Common_IntStatusType: Whether an interrupt is asserted or not.
 * @retval     COMMON_RESET: Interrupt is not asserted.
 * @retval     COMMON_SET : Interrupt is asserted.
 *
 */
Common_IntStatusType Trng_GetIntStatus(const Trng_IntType IntType)
{
    Common_IntStatusType Ret = COMMON_RESET;
    const uint32         Status = (uint32)Trng_RegWPtr->TRNG_INTERRUPT_STATUS;
    COMMON_ASSERT((uint32)IntType < (uint32)TRNG_INT_ALL);
    if (0U != (Status & Trng_IntBitMask[IntType]))
    {
        Ret = COMMON_SET;
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

/**
 * @brief      Clear TRNG interrupt flag function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: All interrupts.
 *
 * @return     none
 *
 */
void Trng_ClearIntStatus(const Trng_IntType IntType)
{
    COMMON_ASSERT((uint32)IntType <= (uint32)TRNG_INT_ALL);
    Trng_RegWPtr->TRNG_INTERRUPT_CLEAR = Trng_IntBitMask[IntType];
}

/**
 * @brief      Set interrupt mask function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: All interrupts
 * @param[in]  IntMask: Interrupt mask:
 *                      - COMMON_UNMASK: Unmask
 *                      - COMMON_MASK: Mask
 *
 * @return     none
 *
 */
void Trng_IntMask(const Trng_IntType IntType, const Common_IntMaskType IntMask)
{
    const uint32 IntStatus = Trng_RegWPtr->TRNG_INTERRUPT_ENABLE;
    COMMON_ASSERT((uint32)IntType <= (uint32)TRNG_INT_ALL);
    if (COMMON_UNMASK == IntMask)
    {
        Trng_RegWPtr->TRNG_INTERRUPT_ENABLE = (IntStatus | Trng_IntBitMask[IntType]);
    }
    else
    {
        Trng_RegWPtr->TRNG_INTERRUPT_ENABLE = (IntStatus & (~Trng_IntBitMask[IntType]));
    }
}

/**
 * @brief      Install interrupt callback function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: Can not be imported because can not install all interrupts
 *                                      callback functions at once
 * @param[in]  CallbackFuncPtr: Indicate callback function pointer.
 *
 * @return     Common_ResultStatusType: The result of installing interrupt callback function.
 * @retval     COMMON_ERR: Install failure.
 * @retval     COMMON_SUCC: Install successfully.
 *
 */
Common_ResultStatusType Trng_InstallCallBackFunc(const Trng_IntType    IntType,
                                                 Isr_CbFuncType *const CallbackFuncPtr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    if (IntType < TRNG_INT_ALL)
    {
        Trng_IsrCallbackPtr[IntType] = CallbackFuncPtr;
        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

/** @} end of group Trng_Public_FunctionDefinition */

/** @} end of group TRNG */

/** @} end of group Z20K148MS_Peripheral_Driver */
