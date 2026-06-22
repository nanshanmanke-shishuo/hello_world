/**************************************************************************************************/
/**
 * @file      : Ecdsa.c
 * @brief     : ECDSA module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Ecdsa.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECDSA
 *  @{
 */

/** @defgroup Ecdsa_Private_MacroDefinition
 *  @{
 */

/** @} end of Ecdsa_Private_MacroDefinition */

/** @defgroup Ecdsa_Private_TypeDefinition
 *  @{
 */

/** @} end of group Ecdsa_Private_TypeDefinition */

/** @defgroup Ecdsa_Private_VariableDefinition
 *  @{
 */

/** @} end of group Ecdsa_Private_VariableDefinition */

/** @defgroup Ecdsa_Global_VariableDefinition
 *  @{
 */

/** @} end of group Ecdsa_Global_VariableDefinition */

/** @defgroup Ecdsa_Private_FunctionDeclaration
 *  @{
 */
static uint32 Ecdsa_HandleErrorCode(const uint32 ErrorCode);

static uint32 Ecdsa_CalculateHash(const Crypto_HashModeType HashMode, const uint8 *const MessagePtr,
                                  const uint32 MByteSize, uint8 *const HashPtr,
                                  uint32 *const HashByteSize);

static uint32 Ecdsa_StartCalculationSignEcc(const Pkc_SignParaType *const SignParaPtr,
                                            const uint32 *const           MessagePtr,
                                            const uint32                  MessageWordSize);
/** @} end of group Ecdsa_Private_FunctionDeclaration */

/** @defgroup Ecdsa_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     Ecdsa_HandleErrorCode, translate PKC error code to ECDSA error code.
 *
 * @param[in] ErrorCode: The input PKC error code.
 *
 * @return    uint32: Error code of Ecdsa.
 * @retval    ECDSA_SUCCESS: The operation succeeds.
 * @retval    ECDSA_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    ECDSA_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    ECDSA_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval    ECDSA_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval    ECDSA_ERR_OPERATION_TIMEOUT: The operation timeout error.
 */
static uint32 Ecdsa_HandleErrorCode(const uint32 ErrorCode)
{
    uint32 Res;

    switch (ErrorCode)
    {
        case PKC_ERR_INVALID_PARA:
            Res = ECDSA_ERR_INVALID_PARA;
            break;
        case PKC_ERR_KMU_KEY_LOAD:
        case PKC_ERR_INVALID_KEY:
            Res = ECDSA_ERR_INVALID_KEY;
            break;
        case PKC_ERR_ECC_SINGLE_BIT:
            Res = ECDSA_ERR_ECC_SINGLE_BIT;
            break;
        case PKC_ERR_ECC_MULTI_BIT:
            Res = ECDSA_ERR_ECC_MULTI_BIT;
            break;
        case PKC_ERR_OPERATION_TIMEOUT:
            Res = ECDSA_ERR_OPERATION_TIMEOUT;
            break;
        default:
            Res = ECDSA_SUCCESS;
            break;
    }

    return Res;
}

/**
 * @brief     Ecdsa_CalculateHash, calculate the hash digest function.
 *            The supported HASH algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in] HashMode: The HASH mode.
 * @param[in] MessagePtr: The input message (M) is plaintext message or HASH value.
 * @param[in] MByteSize: Size in bytes of input message.
 * @param[out] HashPtr: The output HASH digest.
 * @param[out] HashByteSize: Size in bytes of output HASH digest.
 *
 * @return    uint32: Status of operation Ecdsa_CalculateHash.
 * @retval    ECDSA_SUCCESS: The operation succeeds.
 * @retval    ECDSA_ERR_INVALID_PARA: The parameter is invalid.
 * @retval    ECDSA_ERR_HASH: The hash error.
 */
static uint32 Ecdsa_CalculateHash(const Crypto_HashModeType HashMode, const uint8 *const MessagePtr,
                                  const uint32 MByteSize, uint8 *const HashPtr,
                                  uint32 *const HashByteSize)
{
    uint32                  Res = ECDSA_SUCCESS;
    Common_ResultStatusType Status;

    /* Check parameters */
    if ((0U == MByteSize) || (NULL_PTR == HashPtr))
    {
        Res = ECDSA_ERR_INVALID_PARA;
    }
    else
    {
        /* Check HashMode and get hash digest size */
        switch (HashMode)
        {
            case CRYPTO_MODE_SHA2_256_NONE:
            case CRYPTO_MODE_SHA2_384_NONE:
            case CRYPTO_MODE_SHA2_512_NONE:
                *HashByteSize = MByteSize;
                break;
            case CRYPTO_MODE_SHA2_256:
                *HashByteSize = ECDSA_SHA2_256_HASH_BYTE_SIZE;
                break;
            case CRYPTO_MODE_SHA2_384:
                *HashByteSize = ECDSA_SHA2_384_HASH_BYTE_SIZE;
                break;
            case CRYPTO_MODE_SHA2_512:
                *HashByteSize = ECDSA_SHA2_512_HASH_BYTE_SIZE;
                break;
            default:
                Res = ECDSA_ERR_HASH;
                break;
        }

        if (ECDSA_SUCCESS == Res)
        {
            /* Step 1: Calculate hash H of message M, H = Hash(M) */
            if ((CRYPTO_MODE_SHA2_256_NONE == HashMode) ||
                (CRYPTO_MODE_SHA2_384_NONE == HashMode) || (CRYPTO_MODE_SHA2_512_NONE == HashMode))
            {
                Crypto_CpyMem(HashPtr, MessagePtr, MByteSize);
            }
            else
            {
                Status = Crypto_GenerateHash(HashMode, MessagePtr, MByteSize, HashPtr);
                if (COMMON_SUCC != Status)
                {
                    Res = ECDSA_ERR_HASH;
                }
                else
                {
                    /* do nothing */
                }
            }
        }
        else
        {
            /* do nothing */
        }
    }

    return Res;
}

/**
 * @brief      ECDSA ECC start calculate signature operation.
 *
 * @param[in]  SignParaPtr: The input parameters of ECC signature.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return    uint32: Error code of Ecdsa.
 * @retval    ECDSA_SUCCESS: The operation succeeds.
 * @retval    ECDSA_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    ECDSA_ERR_INVALID_PARA: The input parameter is invalid.
 *
 * @note      The KMU only stores ECC/SM2 private key (d).
 *            This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
static uint32 Ecdsa_StartCalculationSignEcc(const Pkc_SignParaType *const SignParaPtr,
                                            const uint32 *const           MessagePtr,
                                            const uint32                  MessageWordSize)
{
    uint32 Res;
    Res = Pkc_StartCalculationSignEcc(SignParaPtr, MessagePtr, MessageWordSize);
    if (PKC_SUCCESS != Res)
    {
        Res = Ecdsa_HandleErrorCode(Res);
    }
    else
    {
        Res = ECDSA_SUCCESS;
    }
    return Res;
}

/** @} end of group Ecdsa_Private_FunctionDefinition */

/** @defgroup Ecdsa_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief     Ecdsa_StartCalculateSign, start calculate the ECDSA signature.
 *            The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in] SignParaPtr: The ECDSA signature parameters.
 * @param[in] MessagePtr: The input message (M) is plaintext message or hash value.
 * @param[in] MByteSize: Size in bytes of input message.
 *
 * @return    uint32: Status of operation Ecdsa_StartCalculateSign.
 * @retval    ECDSA_SUCCESS: The operation succeeds.
 * @retval    ECDSA_ERR_INVALID_PARA: The parameter is invalid.
 * @retval    ECDSA_ERR_INVALID_KEY: The key is invalid.
 * @retval    ECDSA_ERR_HASH: The HASH error.
 * @retval    ECDSA_ERR_TRNG: The TRNG error.
 */
uint32 Ecdsa_StartCalculateSign(const Ecdsa_SignType *const SignParaPtr,
                                const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32                        Res;
    Common_ResultStatusType       Status;
    uint8                         Hash[ECDSA_HASH_MAX_BYTE_SIZE];
    uint32                        HashByteSize = 0U;
    uint32                        MesLen;
    uint8                         Random[ECDSA_ECC_P256_KEY_BYTE_SIZE];
    uint32                        HashInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32                        RandomInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32                        DInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    const Crypto_EccCurveGfpType *CurvePtr = NULL_PTR;
    Pkc_SignParaType              PkcSignPara;
    uint8                         NBuf[CRYPTO_ECC_KEY_BYTE_SIZE] = {0};

    /* Check parameters */
    if ((NULL_PTR == SignParaPtr) || (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == SignParaPtr->CurveId) ||
        ((NULL_PTR == SignParaPtr->DPtr) && (NULL_PTR == SignParaPtr->KeyInfoPtr)) ||
        (0U == MByteSize))
    {
        Res = ECDSA_ERR_INVALID_PARA;
    }
    else
    {
        /* Get Ecc Curve Parameters */
        Status = Crypto_GetEccCurve(SignParaPtr->CurveId, &CurvePtr);
        if (COMMON_SUCC != Status)
        {
            Res = ECDSA_ERR_INVALID_PARA;
        }
        else
        {
            /* Step 1: Calculate hash H of message M, H = Hash(M) */
            Res = Ecdsa_CalculateHash(SignParaPtr->HashMode, MessagePtr, MByteSize, Hash,
                                      &HashByteSize);
            if (ECDSA_SUCCESS == Res)
            {
                /* Step 2.a: If len(n)>= hashlen */
                if (ECDSA_ECC_P256_KEY_BYTE_SIZE >= HashByteSize)
                {
                    MesLen = HashByteSize;
                }
                else
                {
                    MesLen = ECDSA_ECC_P256_KEY_BYTE_SIZE;
                }

                /* Step 2.b: Convert the bit string to the integer */
                Crypto_OctetString2Integer(HashInt, Hash, MesLen);

                /* Step 3: Generate a per-message secret number k, 0 < k < n. */
                if (FALSE == (uint32)(SignParaPtr->UseInputEmKey))
                {
                    Crypto_Integer2OctetString(NBuf, CurvePtr->NPtr, CRYPTO_ECC_KEY_WORD_SIZE);
                    Status = Crypto_GetRandomKey(Random, ECDSA_ECC_P256_KEY_BYTE_SIZE, NBuf,
                                                 CRYPTO_GEN_RANDOM_KEY_TRY_TIMES);
                }
                else
                {
                    Crypto_CpyMem(Random, SignParaPtr->EkPtr, ECDSA_ECC_P256_KEY_BYTE_SIZE);
                }

                if (COMMON_SUCC != Status)
                {
                    Res = ECDSA_ERR_TRNG;
                }
                else
                {
                    Crypto_OctetString2Integer(RandomInt, Random, ECDSA_ECC_P256_KEY_BYTE_SIZE);
                    if ((NULL_PTR == SignParaPtr->KeyInfoPtr) ||
                        (KMU_EXTERNAL_KEY == SignParaPtr->KeyInfoPtr->KeyUsageType))
                    {
                        Crypto_OctetString2Integer(DInt, SignParaPtr->DPtr,
                                                   ECDSA_ECC_P256_KEY_BYTE_SIZE);
                        PkcSignPara.DPtr = DInt;
                        PkcSignPara.KeyInfoPtr = NULL_PTR;
                    }
                    else
                    {
                        PkcSignPara.DPtr = NULL_PTR;
                        PkcSignPara.KeyInfoPtr = SignParaPtr->KeyInfoPtr;
                    }

                    PkcSignPara.PPtr = CurvePtr->PPtr;
                    PkcSignPara.APtr = CurvePtr->APtr;
                    PkcSignPara.NPtr = CurvePtr->NPtr;
                    PkcSignPara.PxPtr = CurvePtr->PxPtr;
                    PkcSignPara.PyPtr = CurvePtr->PyPtr;
                    PkcSignPara.EkPtr = RandomInt;
                    PkcSignPara.AlgMode = PKC_DRV_ECC_ALG_MODE;
                    PkcSignPara.ParaReuse = PKC_DRV_KEY_NOT_REUSE;
                    PkcSignPara.KeyWordSize = ECDSA_ECC_P256_KEY_WORD_SIZE;
                    PkcSignPara.EkWordSize = ECDSA_ECC_P256_KEY_WORD_SIZE;

                    /* Step 4-12: Calculate ECDSA signature */
                    Res = Ecdsa_StartCalculationSignEcc(&PkcSignPara, HashInt,
                                                        MesLen / CRYPTO_WORD_SIZE);
                }
            }
            else
            {
                /* do nothing */
            }
        }
    }

    return Res;
}

/**
 * @brief      Ecdsa_ReadOutputSign, the ECDSA signature operation function.
 *
 * @param[out] RPtr: The first part of the signature.
 * @param[out] SPtr: The second part of the signature.
 *
 * @return     uint32: Status of operation Ecdsa_ReadOutputSign.
 * @retval     ECDSA_SUCCESS: The operation succeeds.
 * @retval     ECDSA_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECDSA_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECDSA_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 */
uint32 Ecdsa_ReadOutputSign(uint8 *const RPtr, uint8 *const SPtr)
{
    uint32 Res;
    uint32 SigR[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32 SigS[ECDSA_ECC_P256_KEY_WORD_SIZE];

    if ((NULL_PTR == RPtr) || (NULL_PTR == SPtr))
    {
        Res = ECDSA_ERR_INVALID_PARA;
    }
    else
    {
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        /* Check memory ECC status */
        Res = Pkc_CheckEccStatus();
        if (PKC_SUCCESS == Res)
        {
            /* Read PKC signature operation result */
            Pkc_ReadOutput(SigR, ECDSA_ECC_P256_KEY_WORD_SIZE);
            Pkc_ReadOutput(SigS, ECDSA_ECC_P256_KEY_WORD_SIZE);
            Crypto_Integer2OctetString(RPtr, SigR, ECDSA_ECC_P256_KEY_WORD_SIZE);
            Crypto_Integer2OctetString(SPtr, SigS, ECDSA_ECC_P256_KEY_WORD_SIZE);
        }
        else
        {
            Res = Ecdsa_HandleErrorCode(Res);
        }
    }

    return Res;
}

/**
 * @brief     Ecdsa_StartCalculateVerify, the ECDSA verification operation function.
 *            The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in] VerifyParaPtr: The ECDSA verification parameters.
 * @param[in] MessagePtr: The input message (M) is plaintext message or hash value.
 * @param[in] MByteSize: Size in bytes of input message.
 * @param[in] RPtr: The first part of the signature.
 * @param[in] SPtr: The second part of the signature.
 *
 * @return    uint32: Status of operation Ecdsa_StartCalculateVerify.
 * @retval    ECDSA_SUCCESS: The operation succeeds.
 * @retval    ECDSA_ERR_INVALID_PARA: The parameter is invalid.
 * @retval    ECDSA_ERR_INVALID_KEY: The key is invalid.
 * @retval    ECDSA_ERR_HASH: The hash error.
 * @retval    ECDSA_ERR_INVALID_R_OR_S The R or S is invalid.
 */
uint32 Ecdsa_StartCalculateVerify(const Ecdsa_VerifyType *const VerifyParaPtr,
                                  const uint8 *const MessagePtr, const uint32 MByteSize,
                                  const uint8 *const RPtr, const uint8 *const SPtr)
{
    uint32                        Res;
    Common_ResultStatusType       Status;
    uint8                         Hash[ECDSA_HASH_MAX_BYTE_SIZE];
    uint32                        HashByteSize = 0U;
    uint32                        MesLen;
    uint32                        HashInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32                        QxInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32                        QyInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32                        SigRInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint32                        SigSInt[ECDSA_ECC_P256_KEY_WORD_SIZE];
    sint32                        CmpR;
    sint32                        CmpS;
    const Crypto_EccCurveGfpType *CurvePtr = NULL_PTR;
    Pkc_VerifyParaType            PkcPara;

    /* Check parameters */
    if ((NULL_PTR == VerifyParaPtr) || (NULL_PTR == VerifyParaPtr->QxPtr) ||
        (NULL_PTR == VerifyParaPtr->QyPtr) || (NULL_PTR == RPtr) || (NULL_PTR == SPtr) ||
        (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == VerifyParaPtr->CurveId) || (0U == MByteSize))
    {
        Res = ECDSA_ERR_INVALID_PARA;
    }
    else
    {
        /* Get Ecc Curve Parameters */
        Status = Crypto_GetEccCurve(VerifyParaPtr->CurveId, &CurvePtr);
        if (COMMON_SUCC != Status)
        {
            Res = ECDSA_ERR_INVALID_PARA;
        }
        else
        {
            /* Step 1: Verify that both r and s are integers in the interval [1, n-1] */
            Crypto_OctetString2Integer(SigRInt, RPtr, ECDSA_ECC_P256_KEY_BYTE_SIZE);
            Crypto_OctetString2Integer(SigSInt, SPtr, ECDSA_ECC_P256_KEY_BYTE_SIZE);

            CmpR = Crypto_CmpLongInteger((const uint8 *)SigRInt, (const uint8 *)CurvePtr->NPtr,
                                         ECDSA_ECC_P256_KEY_BYTE_SIZE);
            CmpS = Crypto_CmpLongInteger((const uint8 *)SigSInt, (const uint8 *)CurvePtr->NPtr,
                                         ECDSA_ECC_P256_KEY_BYTE_SIZE);
            if ((CmpR >= 0) || (CmpS >= 0))
            {
                Res = ECDSA_ERR_INVALID_R_OR_S;
            }
            else
            {
                /* Step 1: Calculate hash H of message M, H = Hash(M) */
                Res = Ecdsa_CalculateHash(VerifyParaPtr->HashMode, (const uint8 *)MessagePtr,
                                          MByteSize, Hash, &HashByteSize);
                if (ECDSA_SUCCESS == Res)
                {
                    /* Step 3.a: If len(n)>= hashlen */
                    if (ECDSA_ECC_P256_KEY_BYTE_SIZE >= HashByteSize)
                    {
                        MesLen = HashByteSize;
                    }
                    else
                    {
                        MesLen = ECDSA_ECC_P256_KEY_BYTE_SIZE;
                    }

                    /* Step 3.b: Convert the bit string to the integer */
                    Crypto_OctetString2Integer(HashInt, Hash, MesLen);
                    Crypto_OctetString2Integer(QxInt, VerifyParaPtr->QxPtr,
                                               ECDSA_ECC_P256_KEY_BYTE_SIZE);
                    Crypto_OctetString2Integer(QyInt, VerifyParaPtr->QyPtr,
                                               ECDSA_ECC_P256_KEY_BYTE_SIZE);
                    PkcPara.AlgMode = PKC_DRV_ECC_ALG_MODE;
                    PkcPara.ParaReuse = PKC_DRV_KEY_NOT_REUSE;
                    PkcPara.PPtr = CurvePtr->PPtr;
                    PkcPara.APtr = CurvePtr->APtr;
                    PkcPara.NPtr = CurvePtr->NPtr;
                    PkcPara.PxPtr = CurvePtr->PxPtr;
                    PkcPara.PyPtr = CurvePtr->PyPtr;
                    PkcPara.QxPtr = QxInt;
                    PkcPara.QyPtr = QyInt;
                    PkcPara.KeyWordSize = ECDSA_ECC_P256_KEY_WORD_SIZE;
                    PkcPara.RPtr = SigRInt;
                    PkcPara.SPtr = SigSInt;

                    /* Step 4-8: Verify ECDSA signature */
                    Res =
                        Pkc_StartCalculationVerifyEcc(&PkcPara, HashInt, MesLen / CRYPTO_WORD_SIZE);
                    if (PKC_SUCCESS != Res)
                    {
                        Res = Ecdsa_HandleErrorCode(Res);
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
        }
    }

    return Res;
}

/**
 * @brief      Ecdsa_ReadOutputVerify, the ECDSA verification operation function.
 *             Support hash mode CRYPTO_MODE_SHA2_256, and CRYPTO_MODE_NONE_SHA2_256.
 *
 * @param[in]  RPtr: The input signature value (r).
 *
 * @return     uint32: Status of operation Ecdsa_ReadOutputVerify.
 * @retval     ECDSA_SUCCESS: The operation succeeds.
 * @retval     ECDSA_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECDSA_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECDSA_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECDSA_ERR_INVALID_SIGNATURE: The signature is invalid.
 */
uint32 Ecdsa_ReadOutputVerify(const uint8 *const RPtr)
{
    uint32 Res;
    uint32 RWTemp[ECDSA_ECC_P256_KEY_WORD_SIZE];
    uint8  RBTemp[ECDSA_ECC_P256_KEY_BYTE_SIZE];
    sint32 CmpRes;

    /* Check parameters */
    if (NULL_PTR == RPtr)
    {
        Res = ECDSA_ERR_INVALID_PARA;
    }
    else
    {
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        /* Check memory ECC status */
        Res = Pkc_CheckEccStatus();
        if (PKC_SUCCESS == Res)
        {
            /* Read PKC verification operation result */
            Pkc_ReadOutput(RWTemp, ECDSA_ECC_P256_KEY_WORD_SIZE);

            /* Step 9: Verify RPtr = RTemp */
            Crypto_Integer2OctetString(RBTemp, RWTemp, ECDSA_ECC_P256_KEY_WORD_SIZE);
            CmpRes = Crypto_CmpOctetString(RPtr, RBTemp, ECDSA_ECC_P256_KEY_BYTE_SIZE);
            if (CmpRes != 0)
            {
                Res = ECDSA_ERR_INVALID_SIGNATURE;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            Res = Ecdsa_HandleErrorCode(Res);
        }
    }

    return Res;
}

/** @} end of group Ecdsa_Public_FunctionDefinition */

/** @} end of group ECDSA */

/** @} end of group Z20K148MS_Peripheral_Driver */
