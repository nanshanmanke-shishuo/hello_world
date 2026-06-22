/**************************************************************************************************/
/**
 * @file      : Pkc_Drv.c
 * @brief     : Pkc module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Pkc_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PKC
 *  @{
 */

/** @defgroup Pkc_Private_MacroDefinition
 * @{
 */

/**
 * @brief PKC memory ECC interrupt select macro definition
 */
#define PKC_DRV_MEM_ECC_MULTI_INT_SEL  0x000AAA00U
#define PKC_DRV_MEM_ECC_SINGLE_INT_SEL 0x00055500U

/**
 * @brief PKC ECC exponent size definition
 */
#define PKC_DRV_ECC_EXP_SIZE 7U

/**
 * @brief PKC modulus N mask value definition
 */
#define PKC_RSA_MODULUS_N_FIRST_BIT_MASK 0x80000000U
#define PKC_RSA_MODULUS_N_LAST_BIT_MASK  0x1U

/**
 * @brief PKC interrupt number definition
 */
#define PKC_DRV_INT_TOTAL_NUM          14U
#define PKC_DRV_INT_CALLBACK_TOTAL_NUM 13U

/** @} end of Pkc_Private_MacroDefinition */

/** @defgroup Pkc_Private_TypeDefinition
 * @{
 */

/** @} end of group Pkc_Private_TypeDefinition */

/** @defgroup Pkc_Private_VariableDefinition
 *  @{
 */

static Reg_Pkc_WType *const  Pkc_RegWPtr = (Reg_Pkc_WType *)PKC_BASE_ADDR;
static Reg_Pkc_BfType *const Pkc_RegBfPtr = (Reg_Pkc_BfType *)PKC_BASE_ADDR;

/**
 * @brief PKC interrupt mask table definition
 */
static const uint32 Pkc_IntTable[PKC_DRV_INT_TOTAL_NUM] = {
    0x00000001U, /*!< PKC_INT_OPERATION_DONE status mask */
    0x00000100U, /*!< PKC_INT_MEM0_ECC_SINGLE status mask */
    0x00000200U, /*!< PKC_INT_MEM0_ECC_DOUBLE status mask */
    0x00000400U, /*!< PKC_INT_MEM1_ECC_SINGLE status mask */
    0x00000800U, /*!< PKC_INT_MEM1_ECC_DOUBLE status mask */
    0x00001000U, /*!< PKC_INT_MEM2_ECC_SINGLE status mask */
    0x00002000U, /*!< PKC_INT_MEM2_ECC_DOUBLE status mask */
    0x00004000U, /*!< PKC_INT_MEM3_ECC_SINGLE status mask */
    0x00008000U, /*!< PKC_INT_MEM3_ECC_DOUBLE status mask */
    0x00010000U, /*!< PKC_INT_MEM4_ECC_SINGLE status mask */
    0x00020000U, /*!< PKC_INT_MEM4_ECC_DOUBLE status mask */
    0x00040000U, /*!< PKC_INT_MEM5_ECC_SINGLE status mask */
    0x00080000U, /*!< PKC_INT_MEM5_ECC_DOUBLE status mask */
    0x000FFF01U  /*!< PKC_INT_All status mask*/
};

/**
 * @brief PKC ISR Callback function vector
 */
static Isr_CbFuncType *Pkc_IsrCbFuncPtr[PKC_DRV_INT_CALLBACK_TOTAL_NUM] = {
    NULL_PTR, /*!< PKC_INT_OPERATION_DONE callback function */
    NULL_PTR, /*!< PKC_INT_MEM0_ECC_SINGLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM0_ECC_DOUBLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM1_ECC_SINGLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM1_ECC_DOUBLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM2_ECC_SINGLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM2_ECC_DOUBLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM3_ECC_SINGLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM3_ECC_DOUBLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM4_ECC_SINGLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM4_ECC_DOUBLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM5_ECC_SINGLE callback function */
    NULL_PTR, /*!< PKC_INT_MEM5_ECC_DOUBLE callback function */
};

/** @} end of group Pkc_Private_VariableDefinition */

/** @defgroup Pkc_Global_VariableDefinition
 * @{
 */

/** @} end of group Pkc_Global_VariableDefinition */

/** @defgroup Pkc_Private_FunctionDeclaration
 *  @{
 */
static void           Pkc_ConfigAlgMode(const uint32 AlgMode);
static void           Pkc_ConfigRsaWorkMode(const uint32 NWordSize);
static void           Pkc_WriteN(const uint32 *const NPtr, const uint32 WordSize);
static void           Pkc_WriteM(const uint32 *const MPtr, const uint32 WordSize);
static void           Pkc_WriteD(const uint32 *const DPtr, const uint32 WordSize);
static void           Pkc_WriteExponent(const uint32 *const EPtr, const uint32 WordSize);
static void           Pkc_StartOp(void);
static void           Pkc_EnableMemoryAccessRecover(void);
static Pkc_ReturnType Pkc_StartCalculationRsaWithKmu(const Pkc_ExponentType *const ExpPara,
                                                     const uint32 *const           MPtr);
static void Pkc_ConfigRsaParameters(const Pkc_ExponentType *const ExpPara, const uint32 ParaReuse,
                                    const uint32 *const MPtr);
static Pkc_ReturnType Pkc_ConfigSignEccParameters(const Pkc_SignParaType *const SignParaPtr,
                                                  const uint32 *const           MessagePtr,
                                                  const uint32                  MessageWordSize);
static void           Pkc_ConfigVerifyEccParameters(const Pkc_VerifyParaType *const VerifyParaPtr,
                                                    const uint32 *const             MessagePtr,
                                                    const uint32                    MessageWordSize);
void                  Pkc_DriverIrqHandler(void);
void                  Pkc_Ecc_DriverIrqHandler(void);

/** @} end of group Pkc_Private_FunctionDeclaration */

/** @defgroup Pkc_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      Config PKC algorithm mode.
 *
 * @param[in]  AlgMode: The algorithm mode of PKC.
 *
 * @return     None.
 */
static void Pkc_ConfigAlgMode(const uint32 AlgMode)
{
    Pkc_RegBfPtr->PKC_CTRL.ALG_MODE = AlgMode;
}

/**
 * @brief      Config PKC RSA work mode, support mode 2048, 3072 and 4096.
 *
 * @param[in]  NWordSize: The word size of modulus N.
 *
 * @return     None.
 */
static void Pkc_ConfigRsaWorkMode(const uint32 NWordSize)
{
    Pkc_RsaWorkModeType Mode;

    switch (NWordSize)
    {
        case PKC_DRV_RSA_2048_WORD_SIZE:
            Mode = PKC_DRV_MODE_RSA_2048;
            break;
        case PKC_DRV_RSA_3072_WORD_SIZE:
            Mode = PKC_DRV_MODE_RSA_3072;
            break;
        case PKC_DRV_RSA_4096_WORD_SIZE:
            Mode = PKC_DRV_MODE_RSA_4096;
            break;
        default:
            Mode = PKC_DRV_MODE_RSA_2048;
            break;
    }

    Pkc_RegBfPtr->PKC_CTRL.RSA_MODE = (uint32)Mode;
}

/**
 * @brief      Write public modulus N to register PKC_N_WR.
 *
 * @param[in]  NPtr: The value of public modulus N, in LSB.
 * @param[in]  WordSize: The word size of modulus N.
 *
 * @return     None.
 */
static void Pkc_WriteN(const uint32 *const NPtr, const uint32 WordSize)
{
    uint32 Index;

    if (NULL_PTR != NPtr)
    {
        for (Index = 0U; Index < WordSize; Index++)
        {
            Pkc_RegWPtr->PKC_N_WR = NPtr[Index];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Write message M to register PKC_M_WR.
 *
 * @param[in]  MPtr: The value of message M, in LSB.
 * @param[in]  WordSize: The word size of message M.
 *
 * @return     None.
 */
static void Pkc_WriteM(const uint32 *const MPtr, const uint32 WordSize)
{
    uint32 Index;

    if (NULL_PTR != MPtr)
    {
        for (Index = 0U; Index < WordSize; Index++)
        {
            Pkc_RegWPtr->PKC_M_WR = MPtr[Index];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Write D to register PKC_D_WR, the D is the private key or signature value.
 *
 * @param[in]  DPtr: The value of D, in LSB.
 * @param[in]  WordSize: The word size of D.
 *
 * @return     None.
 */
static void Pkc_WriteD(const uint32 *const DPtr, const uint32 WordSize)
{
    uint32 Index;

    if (NULL_PTR != DPtr)
    {
        for (Index = 0U; Index < WordSize; Index++)
        {
            Pkc_RegWPtr->PKC_D_WR = DPtr[Index];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Write exponent E to register PKC_EXP_WR.
 *
 * @param[in]  EPtr: The value of exponent E, in LSB.
 * @param[in]  WordSize: The word size of exponent E.
 *
 * @return     None.
 */
static void Pkc_WriteExponent(const uint32 *const EPtr, const uint32 WordSize)
{
    uint32 Index;

    if (NULL_PTR != EPtr)
    {
        for (Index = 0U; Index < WordSize; Index++)
        {
            Pkc_RegWPtr->PKC_EXP_WR = EPtr[Index];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Trigger PKC hardware start to perform operation.
 *
 * @param[in]  None.
 *
 * @return     None.
 */
static void Pkc_StartOp(void)
{
    Pkc_RegBfPtr->PKC_START.PKC_START = 1U;
}

/**
 * @brief      Enable PKC memory access recover.
 *
 * @param[in]  None.
 *
 * @return     None.
 */
static void Pkc_EnableMemoryAccessRecover(void)
{
    Pkc_RegBfPtr->PKC_MEM_ACCESS_REC.MEM_ACCESS_REC = 1U;
}

/**
 * @brief      PKC RSA module start calculate exponent operation with kmu, requirement 0 < m < n.
 *             M^e (Mod N) = S.
 *
 * @param[in]  ExpPara: The input parameters of RSA exponent, in LSB.
 * @param[in]  MPtr: Long integer corresponding to the message (m), in LSB.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The PKC RSA key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      The KMU only stores RSA private key pairs (n, d).
 */
static Pkc_ReturnType Pkc_StartCalculationRsaWithKmu(const Pkc_ExponentType *const ExpPara,
                                                     const uint32 *const           MPtr)
{
    Pkc_ReturnType          Ret = PKC_SUCCESS;
    Common_ResultStatusType Status;

    /* Process KMU RSA private key */
    if ((NULL_PTR == ExpPara) || (NULL_PTR == ExpPara->KeyInfoPtr))
    {
        Ret = PKC_ERR_INVALID_KEY;
    }
    else
    {
        /* Check other parameters */
        if (NULL_PTR == MPtr)
        {
            Ret = PKC_ERR_INVALID_PARA;
        }
        else
        {
            /* Config PKC algorithm mode */
            Pkc_ConfigAlgMode(PKC_DRV_RSA_ALG_MODE);

            /* Set RSA work mode */
            Pkc_ConfigRsaWorkMode(ExpPara->NWordSize);

            Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 0U;

            /* Enable RSA memory access recover */
            Pkc_EnableMemoryAccessRecover();

            /* Load RSA private key (n, d) from KMU */
            Status = Kmu_LoadKey(ExpPara->KeyInfoPtr->KeyBank, ExpPara->KeyInfoPtr->KeyId,
                                 ExpPara->KeyInfoPtr->OpMode, ExpPara->KeyInfoPtr->KeyType,
                                 KMU_NORMAL_CMD);
            if (COMMON_SUCC != Status)
            {
                Ret = PKC_ERR_KMU_KEY_LOAD;
            }
            else
            {
                Pkc_EnableMemoryAccessRecover();

                /* Write parameter M to register */
                Pkc_WriteM(MPtr, ExpPara->NWordSize);

                /* Config Exp size */
                Pkc_RegBfPtr->PKC_EXP_SIZE.EXP_SIZE = ExpPara->ExpWordSize - 1U;

                /* Start PKC hw modulus exponent operation */
                Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);
                Pkc_StartOp();
            }
        }
    }

    return Ret;
}

/**
 * @brief      PKC config RSA parameter operation.
 *
 * @param[in]  ExpPara: The input parameters of RSA exponent, in LSB.
 * @param[in]  ParaReuse: The parameter is reused, include public modulus N.
 * @param[in]  MPtr: Long integer corresponding to the message (m), in LSB.
 *
 * @return     None.
 */
static void Pkc_ConfigRsaParameters(const Pkc_ExponentType *const ExpPara, const uint32 ParaReuse,
                                    const uint32 *const MPtr)
{
    if ((NULL_PTR != ExpPara) && (NULL_PTR != MPtr))
    {
        /* Set RSA work mode */
        Pkc_ConfigRsaWorkMode(ExpPara->NWordSize);

        /* Enable RSA memory access recover */
        Pkc_EnableMemoryAccessRecover();

        /* Write parameter N, E and M to register */
        /* Check if parameters reuse */
        if (PKC_DRV_KEY_REUSE == ParaReuse)
        {
            Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 1U;
        }
        else
        {
            Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 0U;
            Pkc_WriteN(ExpPara->NPtr, ExpPara->NWordSize);
        }

        Pkc_WriteExponent(ExpPara->ExpPtr, ExpPara->ExpWordSize);
        /* Config Exp size */
        Pkc_RegBfPtr->PKC_EXP_SIZE.EXP_SIZE = ExpPara->ExpWordSize - 1U;

        Pkc_EnableMemoryAccessRecover();
        Pkc_WriteM(MPtr, ExpPara->NWordSize);
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      PKC config sign ECC parameters operation.
 *
 * @param[in]  SignParaPtr: The input parameters of Ecc signature.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_KMU_KEY_LOAD: PKC load KMU key error.
 *
 * @note      The KMU only stores ECC/SM2 private key (d).
 */
static Pkc_ReturnType Pkc_ConfigSignEccParameters(const Pkc_SignParaType *const SignParaPtr,
                                                  const uint32 *const           MessagePtr,
                                                  const uint32                  MessageWordSize)
{
    Pkc_ReturnType          Ret = PKC_SUCCESS;
    Common_ResultStatusType Status;

    if ((NULL_PTR != SignParaPtr) && (NULL_PTR != MessagePtr))
    {
        /* Enable PKC memory access recover */
        Pkc_EnableMemoryAccessRecover();

        /* Config P(Px,Py) to M_WR */
        Pkc_WriteM(SignParaPtr->PxPtr, SignParaPtr->KeyWordSize);
        Pkc_WriteM(SignParaPtr->PyPtr, SignParaPtr->KeyWordSize);

        /* Config M to N_WR */
        Pkc_WriteN(MessagePtr, MessageWordSize);

        /* Process KMU ECC private key */
        if ((NULL_PTR != SignParaPtr->KeyInfoPtr) &&
            ((KMU_INTERNAL_KEY == SignParaPtr->KeyInfoPtr->KeyUsageType)))
        {
            Status = Kmu_LoadKey(SignParaPtr->KeyInfoPtr->KeyBank, SignParaPtr->KeyInfoPtr->KeyId,
                                 SignParaPtr->KeyInfoPtr->OpMode, SignParaPtr->KeyInfoPtr->KeyType,
                                 KMU_NORMAL_CMD);
            if (COMMON_SUCC != Status)
            {
                Ret = PKC_ERR_KMU_KEY_LOAD;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            if (NULL_PTR == SignParaPtr->DPtr)
            {
                Ret = PKC_ERR_INVALID_KEY;
            }
            else
            {
                /* Config D to D_WR */
                Pkc_WriteD(SignParaPtr->DPtr, SignParaPtr->KeyWordSize);
            }
        }

        /* Config Random and curve parameters to EXP_WR */
        Pkc_WriteExponent(SignParaPtr->EkPtr, SignParaPtr->EkWordSize);
        if (PKC_DRV_KEY_REUSE != SignParaPtr->ParaReuse)
        {
            Pkc_WriteExponent(SignParaPtr->PPtr, SignParaPtr->KeyWordSize);
            Pkc_WriteExponent(SignParaPtr->APtr, SignParaPtr->KeyWordSize);
            Pkc_WriteExponent(SignParaPtr->NPtr, SignParaPtr->KeyWordSize);
        }
        else
        {
            /* do nothing */
        }

        /* Config EXP_SIZE */
        Pkc_RegBfPtr->PKC_EXP_SIZE.EXP_SIZE = PKC_DRV_ECC_EXP_SIZE;
    }
    else
    {
        Ret = PKC_ERR_INVALID_PARA;
    }

    return Ret;
}

/**
 * @brief      PKC config verify ECC parameter operation.
 *
 * @param[in]  VerifyParaPtr: The input parameters of Ecc signature verification.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return     None.
 */
static void Pkc_ConfigVerifyEccParameters(const Pkc_VerifyParaType *const VerifyParaPtr,
                                          const uint32 *const             MessagePtr,
                                          const uint32                    MessageWordSize)
{
    if ((NULL_PTR != VerifyParaPtr) && (NULL_PTR != MessagePtr))
    {
        /* Enable PKC memory access recover */
        Pkc_EnableMemoryAccessRecover();

        /* Config G to M_WR */
        Pkc_WriteM(VerifyParaPtr->PxPtr, VerifyParaPtr->KeyWordSize);
        Pkc_WriteM(VerifyParaPtr->PyPtr, VerifyParaPtr->KeyWordSize);
        Pkc_WriteM(VerifyParaPtr->QxPtr, VerifyParaPtr->KeyWordSize);
        Pkc_WriteM(VerifyParaPtr->QyPtr, VerifyParaPtr->KeyWordSize);

        /* Config M to N_WR */
        Pkc_WriteN(MessagePtr, MessageWordSize);

        /* Config R to D_WR */
        Pkc_WriteD(VerifyParaPtr->RPtr, VerifyParaPtr->KeyWordSize);

        /* Config curve parameters to EXP_WR */
        Pkc_WriteExponent(VerifyParaPtr->SPtr, VerifyParaPtr->KeyWordSize);
        if (PKC_DRV_KEY_REUSE != VerifyParaPtr->ParaReuse)
        {
            Pkc_WriteExponent(VerifyParaPtr->PPtr, VerifyParaPtr->KeyWordSize);
            Pkc_WriteExponent(VerifyParaPtr->APtr, VerifyParaPtr->KeyWordSize);
            Pkc_WriteExponent(VerifyParaPtr->NPtr, VerifyParaPtr->KeyWordSize);
        }
        else
        {
            /* do nothing */
        }

        /* Config EXP_SIZE */
        Pkc_RegBfPtr->PKC_EXP_SIZE.EXP_SIZE = PKC_DRV_ECC_EXP_SIZE;
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      PKC operation done interrupt handler.
 *
 * @param[in]  None.
 *
 * @return     None.
 *
 */
void Pkc_DriverIrqHandler(void)
{
    uint32 IntEnable;
    uint32 IntStatus;

    /* Get interrupt status */
    IntEnable = Pkc_RegBfPtr->PKC_INTERRUPT_ENABLE.PKC_INTR_ENABLE;
    IntStatus = Pkc_RegBfPtr->PKC_INTERRUPT_STATUS.PKC_INIR_STATUS;

    /* Handle PKC_INT_OPERATION_DONE interrupt */
    if ((0U != IntEnable) && (0U != IntStatus))
    {
        /* Clear interrupt status */
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        if (NULL_PTR != Pkc_IsrCbFuncPtr[PKC_INT_OPERATION_DONE])
        {
            Pkc_IsrCbFuncPtr[PKC_INT_OPERATION_DONE]();
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      PKC ECC interrupt handler.
 *
 * @param[in]  None.
 *
 * @return     None.
 *
 */
void Pkc_Ecc_DriverIrqHandler(void)
{
    uint32 IntEnable;
    uint32 IntStatus;
    uint32 Loop;

    /* Get interrupt status */
    IntEnable = Pkc_RegWPtr->PKC_INTERRUPT_ENABLE;
    IntStatus = Pkc_RegWPtr->PKC_INTERRUPT_STATUS;

    /* Handle PKC ECC interrupt */
    for (Loop = (uint32)PKC_INT_MEM0_ECC_SINGLE; Loop < (uint32)PKC_INT_ALL; Loop++)
    {
        if ((0U != (IntEnable & Pkc_IntTable[Loop])) && (0U != (IntStatus & Pkc_IntTable[Loop])))
        {
            /* Clear interrupt status */
            Pkc_ClearIntStatus((Pkc_IntType)Loop);

            if (NULL_PTR != Pkc_IsrCbFuncPtr[Loop])
            {
                Pkc_IsrCbFuncPtr[Loop]();
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            /* do nothing */
        }
    }

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Pkc_Private_FunctionDefinition */

/** @defgroup Pkc_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Check PKC modulus N size.
 *
 * @param[in]  NWordSize: The word size of modulus N.
 *
 * @return     boolean: Check status.
 * @retval     TRUE: The size of modulus N is valid.
 * @retval     FALSE: The size of modulus N is invalid.
 */
boolean Pkc_CheckNValid(const uint32 NWordSize)
{
    boolean Status;

    if ((PKC_DRV_RSA_2048_WORD_SIZE == NWordSize) || (PKC_DRV_RSA_3072_WORD_SIZE == NWordSize) ||
        (PKC_DRV_RSA_4096_WORD_SIZE == NWordSize))
    {
        Status = TRUE;
    }
    else
    {
        Status = FALSE;
    }

    return Status;
}

/**
 * @brief      Install PKC interrupt callback function.
 *             For IntType PKC_INT_ALL not support install callback function.
 *
 * @param[in]  IntType: PKC interrupt type.
 * @param[in]  CbFuncPtr: Indicate callback function.
 *
 * @return     None.
 *
 */
void Pkc_InstallCbFunc(const Pkc_IntType IntType, Isr_CbFuncType *const CbFuncPtr)
{
    if (NULL_PTR != CbFuncPtr)
    {
        if (IntType < PKC_INT_ALL)
        {
            Pkc_IsrCbFuncPtr[IntType] = CbFuncPtr;
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Set PKC interrupt status, COMMON_RESET or COMMON_SET.
 *
 * @param[in]  IntType: PKC interrupt type.
 * @param[in]  IntMask: PKC interrupt mask type.
 *
 * @return     None.
 */
void Pkc_SetIntMask(const Pkc_IntType IntType, const Common_IntMaskType IntMask)
{
    COMMON_ASSERT((uint32)(IntType) <= (uint32)PKC_INT_ALL);

    if (COMMON_MASK == IntMask)
    {
        Pkc_RegWPtr->PKC_INTERRUPT_ENABLE &= (~Pkc_IntTable[IntType]);
    }
    else
    {
        Pkc_RegWPtr->PKC_INTERRUPT_ENABLE |= Pkc_IntTable[IntType];
    }
}

/**
 * @brief      Get PKC interrupt status function.
 *
 * @param[in]  IntType: PKC interrupt type. PKC_INT_ALL is invalid, because can not get all
 *                      interrupts status at once.
 *
 * @return     Common_FlagStatusType: PKC interrupt status type.
 * @retval     COMMON_RESET: Reset status.
 * @retval     COMMON_SET: Set status.
 */
Common_FlagStatusType Pkc_GetIntStatus(const Pkc_IntType IntType)
{
    Common_FlagStatusType IntStatus;

    COMMON_ASSERT((uint32)(IntType) < (uint32)PKC_INT_ALL);

    if (0U != (Pkc_RegWPtr->PKC_INTERRUPT_STATUS & Pkc_IntTable[IntType]))
    {
        IntStatus = COMMON_SET;
    }
    else
    {
        IntStatus = COMMON_RESET;
    }

    return IntStatus;
}

/**
 * @brief      Clear PKC interrupt status.
 *
 * @param[in]  IntType: PKC interrupt type.
 *
 * @return     None.
 */
void Pkc_ClearIntStatus(const Pkc_IntType IntType)
{
    COMMON_ASSERT((uint32)(IntType) <= (uint32)PKC_INT_ALL);

    Pkc_RegWPtr->PKC_INTERRUPT_CLEAR = Pkc_IntTable[IntType];
}

/**
 * @brief      PKC hardware module initialization operation.
 *
 * @param[in]  None.
 *
 * @return     None.
 */
void Pkc_Init(void)
{
    /* Enable PKC hardware clock */
    Pkc_RegBfPtr->PKC_CTRL.CLK_EN = 1U;

    /* Enable PKC memory ECC check */
    Pkc_RegBfPtr->PKC_CTRL.MEM_ECC_EN = 1U;

    /* Clear Interrupt status */
    Pkc_ClearIntStatus(PKC_INT_ALL);
}

/**
 * @brief      PKC hardware module de-initialization operation.
 *
 * @param[in]  None.
 *
 * @return     None.
 */
void Pkc_DeInit(void)
{
    /* Disable PKC hardware clock */
    Pkc_RegBfPtr->PKC_CTRL.CLK_EN = 0U;

    /* Clear Interrupt status */
    Pkc_ClearIntStatus(PKC_INT_ALL);
}

/**
 * @brief      PKC RSA module start calculate exponent operation, requirement 0 < m < n.
 *             M^e (Mod N) = S.
 *
 * @param[in]  ExpPara: The input parameters of RSA exponent, in LSB.
 * @param[in]  ParaReuse: The parameter is reused, include public modulus N.
 * @param[in]  MPtr: Long integer corresponding to the message (m), in LSB.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The PKC RSA key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 */
Pkc_ReturnType Pkc_StartCalculationRsa(const Pkc_ExponentType *const ExpPara,
                                       const uint32 ParaReuse, const uint32 *const MPtr)
{
    Pkc_ReturnType Ret = PKC_SUCCESS;
    boolean        Flag;

    /* Process KMU RSA private key */
    if ((NULL_PTR != ExpPara) && (NULL_PTR != ExpPara->KeyInfoPtr) &&
        (KMU_INTERNAL_KEY == ExpPara->KeyInfoPtr->KeyUsageType))
    {
        Ret = Pkc_StartCalculationRsaWithKmu(ExpPara, MPtr);
    }
    else
    {
        /* Check PKC RSA key parameters */
        if ((NULL_PTR == ExpPara) || (NULL_PTR == ExpPara->NPtr) || (NULL_PTR == ExpPara->ExpPtr) ||
            (0U == ExpPara->ExpWordSize))
        {
            Ret = PKC_ERR_INVALID_KEY;
        }
        else
        {
            /* Check N size */
            Flag = Pkc_CheckNValid(ExpPara->NWordSize);
            if (FALSE == (uint32)Flag)
            {
                Ret = PKC_ERR_INVALID_KEY;
            }
            else
            {
                /* Check other parameters */
                if (NULL_PTR == MPtr)
                {
                    Ret = PKC_ERR_INVALID_PARA;
                }
                else
                {
                    /* Check if n is odd and MSB(n) equals 1 */
                    if ((0U == (ExpPara->NPtr[0U] & PKC_RSA_MODULUS_N_LAST_BIT_MASK)) ||
                        (0U == (ExpPara->NPtr[ExpPara->NWordSize - 1U] &
                                PKC_RSA_MODULUS_N_FIRST_BIT_MASK)))
                    {
                        Ret = PKC_ERR_INVALID_KEY;
                    }
                    else
                    {
                        /* Config PKC algorithm mode */
                        Pkc_ConfigAlgMode(PKC_DRV_RSA_ALG_MODE);

                        /* Pkc config parameters N, E and M */
                        Pkc_ConfigRsaParameters(ExpPara, ParaReuse, MPtr);

                        /* Start PKC hw modulus exponent operation */
                        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);
                        Pkc_StartOp();
                    }
                }
            }
        }
    }

    return Ret;
}

/**
 * @brief      PKC ECC start calculate signature operation.
 *
 * @param[in]  SignParaPtr: The input parameters of Ecc signature.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      The KMU only stores ECC/SM2 private key (d).
 *            This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_StartCalculationSignEcc(const Pkc_SignParaType *const SignParaPtr,
                                           const uint32 *const           MessagePtr,
                                           const uint32                  MessageWordSize)
{
    Pkc_ReturnType Ret;

    /* Check PKC ECC key parameters */
    if ((NULL_PTR == SignParaPtr) || (NULL_PTR == SignParaPtr->PPtr) ||
        (NULL_PTR == SignParaPtr->APtr) || (NULL_PTR == SignParaPtr->NPtr) ||
        (NULL_PTR == SignParaPtr->PxPtr) || (NULL_PTR == SignParaPtr->PyPtr) ||
        (PKC_DRV_ECC_KEY_WORD_SIZE != SignParaPtr->KeyWordSize))
    {
        Ret = PKC_ERR_INVALID_KEY;
    }
    else
    {
        /* Check other parameters */
        if ((NULL_PTR == SignParaPtr->EkPtr) || (NULL_PTR == MessagePtr) ||
            (PKC_DRV_ECC_KEY_WORD_SIZE != MessageWordSize))
        {
            Ret = PKC_ERR_INVALID_PARA;
        }
        else
        {
            /* Check if n is odd */
            if (0U == (SignParaPtr->NPtr[0U] & 1U))
            {
                Ret = PKC_ERR_INVALID_KEY;
            }
            else
            {
                /* Config PKC algorithm mode */
                Pkc_ConfigAlgMode(SignParaPtr->AlgMode);

                /* Config verify disable */
                Pkc_RegBfPtr->PKC_CTRL.VER_EN = 0U;

                /* Check if parameters reuse */
                if (PKC_DRV_KEY_REUSE == SignParaPtr->ParaReuse)
                {
                    Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 1U;
                }
                else
                {
                    Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 0U;
                }

                /* Config sign ECC parameters */
                Ret = Pkc_ConfigSignEccParameters(SignParaPtr, MessagePtr, MessageWordSize);
                if (PKC_SUCCESS == Ret)
                {
                    /* Start PKC signature operation */
                    Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);
                    Pkc_StartOp();
                }
                else
                {
                    /* do nothing */
                }
            }
        }
    }

    return Ret;
}

/**
 * @brief      PKC ECC start calculate verification operation.
 *
 * @param[in]  VerifyParaPtr: The input parameters of Ecc signature verification.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 *
 * @note      This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_StartCalculationVerifyEcc(const Pkc_VerifyParaType *const VerifyParaPtr,
                                             const uint32 *const             MessagePtr,
                                             const uint32                    MessageWordSize)
{
    Pkc_ReturnType Ret = PKC_SUCCESS;

    /* Check PKC ECC key parameters */
    if ((NULL_PTR == VerifyParaPtr) || (NULL_PTR == VerifyParaPtr->PPtr) ||
        (NULL_PTR == VerifyParaPtr->APtr) || (NULL_PTR == VerifyParaPtr->NPtr) ||
        (NULL_PTR == VerifyParaPtr->PxPtr) || (NULL_PTR == VerifyParaPtr->PyPtr) ||
        (NULL_PTR == VerifyParaPtr->QxPtr) || (NULL_PTR == VerifyParaPtr->QyPtr) ||
        (PKC_DRV_ECC_KEY_WORD_SIZE != VerifyParaPtr->KeyWordSize))
    {
        Ret = PKC_ERR_INVALID_KEY;
    }
    else
    {
        /* Check other parameters */
        if ((NULL_PTR == MessagePtr) || (NULL_PTR == VerifyParaPtr->RPtr) ||
            (NULL_PTR == VerifyParaPtr->SPtr) || (PKC_DRV_ECC_KEY_WORD_SIZE != MessageWordSize))
        {
            Ret = PKC_ERR_INVALID_PARA;
        }
        else
        {
            /* Check if n is odd */
            if (0U == (VerifyParaPtr->NPtr[0U] & 1U))
            {
                Ret = PKC_ERR_INVALID_KEY;
            }
            else
            {
                /* Config PKC algorithm mode */
                Pkc_ConfigAlgMode(VerifyParaPtr->AlgMode);

                /* Config verify enable */
                Pkc_RegBfPtr->PKC_CTRL.VER_EN = 1U;

                /* Check if key reuse */
                if (PKC_DRV_KEY_REUSE == VerifyParaPtr->ParaReuse)
                {
                    Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 1U;
                }
                else
                {
                    Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 0U;
                }

                /* Config verify ECC parameters */
                Pkc_ConfigVerifyEccParameters(VerifyParaPtr, MessagePtr, MessageWordSize);

                /* Start PKC ECC verify operation */
                Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);
                Pkc_StartOp();
            }
        }
    }

    return Ret;
}

/**
 * @brief      PKC ECC start calculate mul-point operation.
 *
 * @param[in]  MulPointParaPtr: The input parameters of mulpoint.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 */
Pkc_ReturnType Pkc_StartCalculationMulPoint(const Pkc_MulPointParaType *const MulPointParaPtr)
{
    Pkc_ReturnType Ret = PKC_SUCCESS;

    /* Check PKC ECC key parameters */
    if ((NULL_PTR == MulPointParaPtr) || (NULL_PTR == MulPointParaPtr->PPtr) ||
        (NULL_PTR == MulPointParaPtr->APtr) || (NULL_PTR == MulPointParaPtr->PxPtr) ||
        (NULL_PTR == MulPointParaPtr->PyPtr) ||
        (PKC_DRV_ECC_KEY_WORD_SIZE != MulPointParaPtr->KeyWordSize))
    {
        Ret = PKC_ERR_INVALID_KEY;
    }
    else
    {
        /* Check other parameters */
        if ((NULL_PTR == MulPointParaPtr->KPtr) ||
            (PKC_DRV_ECC_KEY_WORD_SIZE != MulPointParaPtr->KWordSize))
        {
            Ret = PKC_ERR_INVALID_PARA;
        }
        else
        {
            /* Check if P is odd */
            if (0U == (MulPointParaPtr->PPtr[0U] & 1U))
            {
                Ret = PKC_ERR_INVALID_KEY;
            }
            else
            {
                /* Config PKC algorithm mode */
                Pkc_ConfigAlgMode(PKC_DRV_MULPOINT_ALG_MODE);

                /* Check if key reuse */
                if (PKC_DRV_KEY_REUSE == MulPointParaPtr->ParaReuse)
                {
                    Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 1U;
                }
                else
                {
                    Pkc_RegBfPtr->PKC_CTRL.REUSE_PAR = 0U;
                }

                /* Enable PKC memory access recover */
                Pkc_EnableMemoryAccessRecover();

                /* Config P to M_WR */
                Pkc_WriteM(MulPointParaPtr->PxPtr, MulPointParaPtr->KeyWordSize);
                Pkc_WriteM(MulPointParaPtr->PyPtr, MulPointParaPtr->KeyWordSize);

                /* Config K to EXP_WR */
                Pkc_WriteExponent(MulPointParaPtr->KPtr, MulPointParaPtr->KWordSize);
                if (PKC_DRV_KEY_REUSE != MulPointParaPtr->ParaReuse)
                {
                    Pkc_WriteExponent(MulPointParaPtr->PPtr, MulPointParaPtr->KeyWordSize);
                    Pkc_WriteExponent(MulPointParaPtr->APtr, MulPointParaPtr->KeyWordSize);
                }
                else
                {
                    /* do nothing */
                }

                /* Config EXP_SIZE */
                Pkc_RegBfPtr->PKC_EXP_SIZE.EXP_SIZE = PKC_DRV_ECC_EXP_SIZE;

                /* Start PKC mulpoint operation */
                Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);
                Pkc_StartOp();
            }
        }
    }

    return Ret;
}

/**
 * @brief      Wait for PKC module operation finish.
 *
 * @param[in]  AlgMode: PKC algorithm mode.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Success status.
 * @retval     COMMON_ERR: Error status.
 */
Common_ResultStatusType Pkc_WaitForOperationFinish(const uint32 AlgMode)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    volatile uint32         ULoop = 0U;
    uint32                  TimeoutCnt;
    Common_FlagStatusType   Status = COMMON_RESET;

    switch (AlgMode)
    {
        case PKC_DRV_SM2_ALG_MODE:
        case PKC_DRV_ECC_ALG_MODE:
        case PKC_DRV_MULPOINT_ALG_MODE:
            TimeoutCnt = PKC_ECC_TIMEOUT_WAIT_CNT;
            break;
        case PKC_DRV_RSA_ALG_MODE:
            TimeoutCnt = PKC_RSA_TIMEOUT_WAIT_CNT;
            break;

        default:
            Ret = COMMON_ERR;
            break;
    }

    if (COMMON_SUCC == Ret)
    {
        while (COMMON_SET != Status)
        {
            Status = Pkc_GetIntStatus(PKC_INT_OPERATION_DONE);

            if (ULoop >= TimeoutCnt)
            {
                Ret = COMMON_ERR;
                break;
            }
            else
            {
                /* do nothing */
            }

            ULoop = ULoop + 1U;
        }
    }
    else
    {
        /* do nothing */
    }

    return Ret;
}

/**
 * @brief      Check PKC memory ECC status.
 *
 * @param[in]  None.
 *
 * @return Pkc_ReturnType
 * @retval PKC_SUCCESS: No ECC error.
 * @retval PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 */
Pkc_ReturnType Pkc_CheckEccStatus(void)
{
    Pkc_ReturnType Ret;
    const uint32   PkcInt = Pkc_RegWPtr->PKC_INTERRUPT_STATUS;

    if ((PkcInt & PKC_DRV_MEM_ECC_MULTI_INT_SEL) > 0U)
    {
        Ret = PKC_ERR_ECC_MULTI_BIT;
    }
    else if ((PkcInt & PKC_DRV_MEM_ECC_SINGLE_INT_SEL) > 0U)
    {
        Ret = PKC_ERR_ECC_SINGLE_BIT;
    }
    else
    {
        Ret = PKC_SUCCESS;
    }

    return Ret;
}

/**
 * @brief      Read PKC output values of the operation.
 *
 * @param[out] OutputPtr: The output value of the operation.
 * @param[in]  WordSize: The word size of output value.
 *
 * @return     None.
 */
void Pkc_ReadOutput(uint32 *const OutputPtr, const uint32 WordSize)
{
    uint32 Index;

    if (NULL_PTR != OutputPtr)
    {
        for (Index = 0U; Index < WordSize; Index++)
        {
            OutputPtr[Index] = Pkc_RegWPtr->PKC_OUTPUT_RD;
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      PKC RSA module exponent operation, requirement 0 < m < n.
 *             M^e (Mod N) = S.
 *
 * @param[in]  ExpPara: The input parameters of RSA exponent.
 * @param[in]  ParaReuse: The parameter is reused, include public modulus N.
 * @param[in]  MPtr: Long integer corresponding to the message (m), in LSB.
 * @param[out] SPtr: Long integer corresponding to signature (s), in LSB.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_MEXP_TIMEOUT: RSA module exponent timeout error.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 */
Pkc_ReturnType Pkc_Mexp(const Pkc_ExponentType *const ExpPara, const uint32 ParaReuse,
                        const uint32 *const MPtr, uint32 *const SPtr)
{
    Pkc_ReturnType          Ret;
    Common_ResultStatusType Status;

    Ret = Pkc_StartCalculationRsa(ExpPara, ParaReuse, MPtr);
    if (PKC_SUCCESS == Ret)
    {
        /* Wait for PKC RSA exponent operation finish */
        Status = Pkc_WaitForOperationFinish(PKC_DRV_RSA_ALG_MODE);
        if (COMMON_SUCC == Status)
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Ret = Pkc_CheckEccStatus();
            if (PKC_SUCCESS == Ret)
            {
                if (NULL_PTR == SPtr)
                {
                    Ret = PKC_ERR_INVALID_PARA;
                }
                else
                {
                    /* Read PKC RSA hw modulus exponent operation result */
                    Pkc_ReadOutput(SPtr, ExpPara->NWordSize);
                }
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            Ret = PKC_ERR_OPERATION_TIMEOUT;
        }
    }
    else
    {
        /* do nothing */
    }

    return Ret;
}

/**
 * @brief      PKC ECC signature operation, requirement private key d.
 *
 * @param[in]  SignParaPtr: The input parameters of Ecc signature.
 * @param[in]  MessagePtr: The input message.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 * @param[out] RPtr: The first part of the signature.
 * @param[out] SPtr: The second part of the signature.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_OPERATION_TIMEOUT: PKC operation timeout error.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_SignEcc(const Pkc_SignParaType *const SignParaPtr,
                           const uint32 *const MessagePtr, const uint32 MessageWordSize,
                           uint32 *const RPtr, uint32 *const SPtr)
{
    Pkc_ReturnType          Ret;
    Common_ResultStatusType Status;

    Ret = Pkc_StartCalculationSignEcc(SignParaPtr, MessagePtr, MessageWordSize);
    if (PKC_SUCCESS == Ret)
    {
        /* Wait for PKC ECC operation finish */
        Status = Pkc_WaitForOperationFinish(SignParaPtr->AlgMode);
        if (COMMON_SUCC == Status)
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Ret = Pkc_CheckEccStatus();
            if (PKC_SUCCESS == Ret)
            {
                if ((NULL_PTR == RPtr) || (NULL_PTR == SPtr))
                {
                    Ret = PKC_ERR_INVALID_PARA;
                }
                else
                {
                    /* Read PKC signature operation result */
                    Pkc_ReadOutput(RPtr, SignParaPtr->KeyWordSize);
                    Pkc_ReadOutput(SPtr, SignParaPtr->KeyWordSize);
                }
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            Ret = PKC_ERR_OPERATION_TIMEOUT;
        }
    }
    else
    {
        /* do nothing */
    }

    return Ret;
}

/**
 * @brief      PKC ECC verification operation, requirement public key Q(Qx, Qy).
 *
 * @param[in]  VerifyParaPtr: The input parameters of Ecc signature verification.
 * @param[in]  MessagePtr: The input message.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 * @param[out] ResultPtr: The result(R') of ECC verify. Need to compare with the R of the signature,
 *             if it is equal, the signature verification pass, otherwise the verification fail.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_OPERATION_TIMEOUT: PKC operation timeout error.
 *
 * @note      This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_VerifyEcc(const Pkc_VerifyParaType *const VerifyParaPtr,
                             const uint32 *const MessagePtr, const uint32 MessageWordSize,
                             uint32 *const ResultPtr)
{
    Pkc_ReturnType          Ret;
    Common_ResultStatusType Status;

    Ret = Pkc_StartCalculationVerifyEcc(VerifyParaPtr, MessagePtr, MessageWordSize);
    if (PKC_SUCCESS == Ret)
    {
        /* Wait for PKC ECC operation finish */
        Status = Pkc_WaitForOperationFinish(VerifyParaPtr->AlgMode);
        if (COMMON_SUCC == Status)
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Ret = Pkc_CheckEccStatus();
            if (PKC_SUCCESS == Ret)
            {
                if (NULL_PTR == ResultPtr)
                {
                    Ret = PKC_ERR_INVALID_PARA;
                }
                else
                {
                    /* Read PKC verification operation result */
                    Pkc_ReadOutput(ResultPtr, VerifyParaPtr->KeyWordSize);
                }
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            Ret = PKC_ERR_OPERATION_TIMEOUT;
        }
    }
    else
    {
        /* do nothing */
    }

    return Ret;
}

/**
 * @brief      PKC ECC mul-point operation, R(Rx,Ry) = k * P(Px, Py).
 *
 * @param[in]  MulPointParaPtr: The input parameters of ECC mulpoint.
 * @param[out] RxPtr: The x-coordinate of the mul-point operation.
 * @param[out] RyPtr: The y-coordinate of the mul-point operation.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_OPERATION_TIMEOUT: PKC operation timeout error.
 */
Pkc_ReturnType Pkc_MulPoint(const Pkc_MulPointParaType *const MulPointParaPtr, uint32 *const RxPtr,
                            uint32 *const RyPtr)
{
    Pkc_ReturnType          Ret;
    Common_ResultStatusType Status;

    Ret = Pkc_StartCalculationMulPoint(MulPointParaPtr);
    if (PKC_SUCCESS == Ret)
    {
        /* Wait for PKC mulpoint operation finish */
        Status = Pkc_WaitForOperationFinish(PKC_DRV_MULPOINT_ALG_MODE);
        if (COMMON_SUCC == Status)
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Ret = Pkc_CheckEccStatus();
            if (PKC_SUCCESS == Ret)
            {
                if ((NULL_PTR == RxPtr) || (NULL_PTR == RyPtr))
                {
                    Ret = PKC_ERR_INVALID_PARA;
                }
                else
                {
                    /* Read PKC mulpoint operation result */
                    Pkc_ReadOutput(RxPtr, MulPointParaPtr->KeyWordSize);
                    Pkc_ReadOutput(RyPtr, MulPointParaPtr->KeyWordSize);
                }
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            Ret = PKC_ERR_OPERATION_TIMEOUT;
        }
    }
    else
    {
        /* do nothing */
    }

    return Ret;
}

/** @} end of group Pkc_Public_FunctionDefinition */

/** @} end of group PKC */

/** @} end of group Z20K148MS_Peripheral_Driver */
