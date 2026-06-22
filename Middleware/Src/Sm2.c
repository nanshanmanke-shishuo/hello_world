/**************************************************************************************************/
/**
 * @file      : Sm2.c
 * @brief     : sm2 middleware file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "Sm2.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SM2
 *  @{
 */

/** @defgroup Sm2_Private_MacroDefinition
 *  @{
 */

#define SM2_SIGNATURE_ZA_INPUT_MIN_BYTE_SIZE ((CRYPTO_ECC_SM2P256_P_BYTE_SIZE * 6U) + 2U)
#define SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE   (62U)
#define SM2_SIGNATURE_ZA_INPUT_MAX_BYTE_SIZE                                                       \
    (SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE + SM2_SIGNATURE_ZA_INPUT_MIN_BYTE_SIZE)

#define SM2_ENCRYPTION_C1_BYTE_SIZE   ((CRYPTO_ECC_SM2P256_P_BYTE_SIZE * 2U) + 1U)
#define SM2_ENCRYPTION_C1C3_BYTE_SIZE (SM2_ENCRYPTION_C1_BYTE_SIZE + CRYPTO_SM3_DIGEST_BYTE_SIZE)

#define SM2_POINT_BYTE_SIZE           (CRYPTO_ECC_SM2P256_P_BYTE_SIZE * 2U)
#define SM2_KDF_Z_LEN_BYTE_SIZE       (CRYPTO_ECC_SM2P256_P_BYTE_SIZE * 2U)
#define SM2_KDF_INPUT_BLOCK_BYTE_SIZE (SM2_KDF_Z_LEN_BYTE_SIZE + 4U)

#define SM2_ZA_USER_ID_POS (2U)

#define SM2_C1_X_OUT_POS (1U)
#define SM2_C1_Y_OUT_POS (CRYPTO_ECC_SM2P256_P_BYTE_SIZE + SM2_C1_X_OUT_POS)
#define SM2_C2_OUT_POS   (CRYPTO_ECC_SM2P256_P_BYTE_SIZE + SM2_C1_Y_OUT_POS)

/** @} end of Sm2_Private_MacroDefinition */

/** @defgroup Sm2_Private_TypeDefinition
 *  @{
 */
typedef struct
{
    uint32 PxBuf[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32 PyBuf[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
} Sm2_PointIntType;

typedef struct
{
    uint8 PxBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE];
    uint8 PyBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE];
} Sm2_PointOSType;
/** @} end of group Sm2_Private_TypeDefinition */

/** @defgroup Sm2_Private_VariableDefinition
 *  @{
 */

static const Hmac_ConfigType Sm2_HmacConfig = {
    .Algorithm = HMAC_SM3,
    .OutputFormat = TRUE,
    .InputFormat = TRUE,
    .CalculationType = FALSE,
    .KeyInfo = {.KeyUsageType = KMU_EXTERNAL_KEY,
                .CmdType = KMU_NORMAL_CMD,
                .KeyPtr = NULL_PTR,
                .KeyLen = 0U,
                .OpMode = KMU_SELF_CHECK,
                .KeyType = KMU_ZHX_MASTER,
                .KeyBank = 0U,
                .XtsDataKeyBank = 0U,
                .KeyId = 0U,
                .XtsDataKeyId = 0U}
};

static const Crypto_EccCurveGfpType *Sm2_CurvePtr = NULL_PTR;

/** @} end of group Sm2_Private_VariableDefinition */

/** @defgroup Sm2_Global_VariableDefinition
 *  @{
 */

/** @} end of group Sm2_Global_VariableDefinition */

/** @defgroup Sm2_Private_FunctionDeclaration
 *  @{
 */

static uint32 Sm2_HandlePkcDrvErrorCode(const uint32 ErrorCode);

static uint32 Sm2_CalculateSharePoint(const uint32 *const           UserADPtr,
                                      const Sm2_PointIntType *const UserBPubKeyPtr,
                                      Sm2_PointIntType *const       ZPointPtr);

static uint32 Sm2_CalculateSignatureZa(const Sm2_ZaType *const ZaParaPtr, uint8 *const ZaPtr);

static uint32 Sm2_CalculateSignatureE(const Sm2_ZaType *const ZaParaPtr, const uint8 *const MsgPtr,
                                      const uint32 MsgByteSize, uint32 *const HashInt);

static Common_ResultStatusType Sm2_DeriveOneSm3BlockSizeKey(const uint8 *const ZBufPtr,
                                                            const uint32       ZByteSize,
                                                            uint8 *const       KeyBufPtr);

static uint32 Sm2_GetEphemeralKeyForSign(const Sm2_SignType *const SignParaPtr,
                                         uint32 *const             EmKInt);

static uint32 Sm2_GetEphemeralKeyForEnc(const Sm2_EncryptType *const EncParaPtr,
                                        uint32 *const                EmKIntPtr,
                                        Sm2_PointIntType *const      EmPubKeyPtr);

static uint32 Sm2_CalculateEncryptionC2(const Sm2_PointOSType *const EcpOSPtr,
                                        const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                        uint8 *const CPtr);

static Common_ResultStatusType Sm2_CalculateEncryptionC3Long(const uint8 *const EcpOSPtr,
                                                             const uint8 *const MsgPtr,
                                                             const uint32       MsgByteSize);

static Common_ResultStatusType Sm2_CalculateEncryptionC3Short(const uint8 *const EcpOSPtr,
                                                              const uint8 *const MsgPtr,
                                                              const uint32       MsgByteSize);

static uint32 Sm2_CalculateEncryptionC3(const Sm2_PointOSType *const EcpOSPtr,
                                        const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                        uint8 *const HashPtr);

static uint32 Sm2_VerifyEncryptionC3(const Sm2_PointOSType *const EcpOSPtr,
                                     const uint8 *const InputHashPtr, const uint8 *const MsgPtr,
                                     const uint32 MsgByteSize);

static uint32 Sm2_CheckSignInputParas(const Sm2_SignType *const SignParaPtr,
                                      const uint32              MsgByteSize);

static uint32 Sm2_CheckVerifyInputParas(const Sm2_VerifyType *const VerifyParaPtr,
                                        const uint32 MsgByteSize, const uint8 *const RPtr,
                                        const uint8 *const SPtr);

static uint32 Sm2_CheckEncryptionMsgBufSize(const boolean GenerateHash, const uint32 MsgBufByteSize,
                                            const uint32 EncMsgBufSize);
static uint32 Sm2_CheckEncryptionInputParas(const Sm2_EncryptType *const EncParaPtr,
                                            const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                            const uint8 *const  EncMsgPtr,
                                            const uint32 *const EncMsgByteSizePtr);

static uint32 Sm2_CheckDecryptionMsgBufSize(const boolean VerifyHash, const uint32 EncMsgBufSize,
                                            uint32 const MsgBufByteSize);
static uint32 Sm2_CheckDecryptionInputParas(const Sm2_DecryptType *const DecParaPtr,
                                            const uint8 *const           EncMsgPtr,
                                            const uint32 EncMsgByteSize, const uint8 *const MsgPtr,
                                            const uint32 *const MsgByteSizePtr);
static uint32 Sm2_GetEccCurve(const uint32                         CurveId,
                              const Crypto_EccCurveGfpType **const CurveparaPtr);
/** @} end of group Sm2_Private_FunctionDeclaration */

/** @defgroup Sm2_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     Translate PkcDrv error code to Sm2 error code.
 *
 * @param[in] ErrorCode: The input PKC error code.
 *
 * @return    uint32: Error code of Sm2.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_INVALID_PARA.
 * @retval    SM2_ERR_PKC_KMU_KEY_LOAD.
 * @retval    SM2_ERR_PKC_OPERATION_TIMEOUT.
 * @retval    SM2_ERR_PKC_ECC_SINGLE_BIT.
 * @retval    SM2_ERR_PKC_ECC_MULTI_BIT.
 */
static uint32 Sm2_HandlePkcDrvErrorCode(const uint32 ErrorCode)
{
    uint32 Res;

    switch (ErrorCode)
    {
        case PKC_ERR_INVALID_PARA:
        case PKC_ERR_INVALID_KEY:
            Res = SM2_ERR_INVALID_PARA;
            break;
        case PKC_ERR_ECC_SINGLE_BIT:
            Res = SM2_ERR_PKC_ECC_SINGLE_BIT;
            break;
        case PKC_ERR_ECC_MULTI_BIT:
            Res = SM2_ERR_PKC_ECC_MULTI_BIT;
            break;
        case PKC_ERR_OPERATION_TIMEOUT:
            Res = SM2_ERR_PKC_OPERATION_TIMEOUT;
            break;
        case PKC_ERR_KMU_KEY_LOAD:
            Res = SM2_ERR_PKC_KMU_KEY_LOAD;
            break;

        default:
            Res = SM2_SUCCESS;
            break;
    }

    return Res;
}

/**
 * @brief      Calculate the shared point on the Sm2 curve (equivalent to the ECDH function)
 *
 * @param[in]  UserADPtr:     Stores the User A's private key d value.
 * @param[in]  UserBPubKeyPtr: Stores the User B's public key point value.
 * @param[out] ZPointPtr: Stores the output share secret Z value.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_ENC_CALCULATE_SHARESECRET.
 */
static uint32 Sm2_CalculateSharePoint(const uint32 *const           UserADPtr,
                                      const Sm2_PointIntType *const UserBPubKeyPtr,
                                      Sm2_PointIntType *const       ZPointPtr)
{
    uint32               Res;
    boolean              PxIsZero, PyIsZero;
    Pkc_MulPointParaType MulPointPara;

    MulPointPara.ParaReuse = 0U;
    MulPointPara.PPtr = Sm2_CurvePtr->PPtr;
    MulPointPara.APtr = Sm2_CurvePtr->APtr;
    MulPointPara.PxPtr = UserBPubKeyPtr->PxBuf;
    MulPointPara.PyPtr = UserBPubKeyPtr->PyBuf;
    MulPointPara.KeyWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;
    MulPointPara.KPtr = UserADPtr;
    MulPointPara.KWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;
    Res = Pkc_MulPoint(&MulPointPara, ZPointPtr->PxBuf, ZPointPtr->PyBuf);
    if (SM2_SUCCESS == Res)
    {
        PxIsZero =
            Crypto_IsZeroNum((const uint8 *)ZPointPtr->PxBuf, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        PyIsZero =
            Crypto_IsZeroNum((const uint8 *)ZPointPtr->PyBuf, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        if ((TRUE == (uint32)PxIsZero) && (TRUE == (uint32)PyIsZero))
        {
            Res = SM2_ERR_ENC_CALCULATE_SHARESECRET;
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        Res = Sm2_HandlePkcDrvErrorCode(Res);
    }

    return Res;
}

/**
 * @brief      Calculate the Za value in the Sm2 digital signature algorithm
 *             based on the Sm3 hash algorithm.
 *
 * @param[in]  ZaParaPtr: The Za parameters.
 * @param[out] ZaPtr: The output Za value.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_ZA.
 */
static uint32 Sm2_CalculateSignatureZa(const Sm2_ZaType *const ZaParaPtr, uint8 *const ZaPtr)
{
    uint32                  Res = SM2_SUCCESS;
    Common_ResultStatusType Status;
    uint8                   ZaInputBuffer[(SM2_SIGNATURE_ZA_INPUT_MAX_BYTE_SIZE)];
    uint32                  EntLenBitSize;
    uint32                  ZaBufPos;

    EntLenBitSize = ((uint32)(ZaParaPtr->EntLen)) * CRYPTO_BYTE_BIT_SIZE;

    ZaInputBuffer[0] = (uint8)(EntLenBitSize >> CRYPTO_RIGHT_SHIFT_8_BIT);
    ZaInputBuffer[1] = (uint8)(EntLenBitSize & CRYPTO_MASK_VALUE_FF);
    ZaBufPos = SM2_ZA_USER_ID_POS;
    if ((uint32)(ZaParaPtr->EntLen) > 0U)
    {
        Crypto_CpyMem(&ZaInputBuffer[ZaBufPos], ZaParaPtr->Id, (uint32)ZaParaPtr->EntLen);
        ZaBufPos += ZaParaPtr->EntLen;
    }
    else
    {
        /* do nothing */
    }

    Crypto_Integer2OctetString(&ZaInputBuffer[ZaBufPos], Sm2_CurvePtr->APtr,
                               CRYPTO_ECC_SM2P256_P_WORD_SIZE);
    ZaBufPos += CRYPTO_ECC_SM2P256_P_BYTE_SIZE;
    Crypto_Integer2OctetString(&ZaInputBuffer[ZaBufPos], Sm2_CurvePtr->BPtr,
                               CRYPTO_ECC_SM2P256_P_WORD_SIZE);
    ZaBufPos += CRYPTO_ECC_SM2P256_P_BYTE_SIZE;
    Crypto_Integer2OctetString(&ZaInputBuffer[ZaBufPos], Sm2_CurvePtr->PxPtr,
                               CRYPTO_ECC_SM2P256_P_WORD_SIZE);
    ZaBufPos += CRYPTO_ECC_SM2P256_P_BYTE_SIZE;
    Crypto_Integer2OctetString(&ZaInputBuffer[ZaBufPos], Sm2_CurvePtr->PyPtr,
                               CRYPTO_ECC_SM2P256_P_WORD_SIZE);
    ZaBufPos += CRYPTO_ECC_SM2P256_P_BYTE_SIZE;
    Crypto_CpyMem(&ZaInputBuffer[ZaBufPos], ZaParaPtr->QxPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
    ZaBufPos += CRYPTO_ECC_SM2P256_P_BYTE_SIZE;
    Crypto_CpyMem(&ZaInputBuffer[ZaBufPos], ZaParaPtr->QyPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
    Status = Hmac_GenerateHmac(ZaInputBuffer, ZaPtr,
                               ((uint32)ZaParaPtr->EntLen + SM2_SIGNATURE_ZA_INPUT_MIN_BYTE_SIZE),
                               &Sm2_HmacConfig);
    if (COMMON_SUCC != Status)
    {
        Res = SM2_ERR_SIG_CALCULATE_HASH_ZA;
    }
    else
    {
        /* do nothing */
    }

    return Res;
}

/**
 * @brief     Compute the Sm3 hash value of Za and user message.
 *
 * @param[in]  ZaParaPtr: The Za parameters.
 * @param[in]  MsgPtr: The input message (M) is plaintext message.
 * @param[in]  MsgByteSize: Size in bytes of input message.
 * @param[out] HashInt:  Stores the hash value in little-endian format.
 *
 * @return    uint32: Status of operation.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_SIG_CALCULATE_HASH_E.
 */
static uint32 Sm2_CalculateSignatureE(const Sm2_ZaType *const ZaParaPtr, const uint8 *const MsgPtr,
                                      const uint32 MsgByteSize, uint32 *const HashInt)
{
    uint32                  Res;
    Common_ResultStatusType Status;
    uint8                   BlockBuffer[CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE];
    const uint32 MsgLenThreshold = (CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE - CRYPTO_SM3_DIGEST_BYTE_SIZE);

    Res = Sm2_CalculateSignatureZa(ZaParaPtr, BlockBuffer);
    if (SM2_SUCCESS == Res)
    {
        Status = Hmac_Start(&Sm2_HmacConfig);
        if (COMMON_SUCC == Status)
        {
            if (MsgByteSize <= MsgLenThreshold)
            {
                Crypto_CpyMem(&BlockBuffer[CRYPTO_SM3_DIGEST_BYTE_SIZE], MsgPtr, MsgByteSize);

                Status =
                    Hmac_Update(BlockBuffer, CRYPTO_SM3_DIGEST_BYTE_SIZE + MsgByteSize, HMAC_SM3);
                if (COMMON_SUCC != Status)
                {
                    Res = SM2_ERR_SIG_CALCULATE_HASH_E;
                }
                else
                {
                    /* do nothing */
                }
            }
            else
            {
                Crypto_CpyMem(&BlockBuffer[CRYPTO_SM3_DIGEST_BYTE_SIZE], MsgPtr, MsgLenThreshold);

                Status = Hmac_Update(BlockBuffer, CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE, HMAC_SM3);
                if (COMMON_SUCC == Status)
                {
                    Status = Hmac_Update(&MsgPtr[MsgLenThreshold], (MsgByteSize - MsgLenThreshold),
                                         HMAC_SM3);
                    if (COMMON_SUCC != Status)
                    {
                        Res = SM2_ERR_SIG_CALCULATE_HASH_E;
                    }
                    else
                    {
                        /* do nothing */
                    }
                }
                else
                {
                    Res = SM2_ERR_SIG_CALCULATE_HASH_E;
                }
            }

            if (SM2_SUCCESS == Res)
            {
                Status = Hmac_Finish(BlockBuffer, HMAC_SM3);
                if (COMMON_SUCC != Status)
                {
                    Res = SM2_ERR_SIG_CALCULATE_HASH_E;
                }
                else
                {
                    Crypto_OctetString2Integer(HashInt, BlockBuffer, CRYPTO_SM3_DIGEST_BYTE_SIZE);
                }
            }
            else
            {
                /*do nothing*/
            }
        }
        else
        {
            Res = SM2_ERR_SIG_CALCULATE_HASH_E;
        }
    }
    else
    {
        /*do nothing*/
    }

    return Res;
}

/**
 * @brief      Derive a key with a length equal to the size of an Sm3 block using the Sm3 hash
 *             function.
 *
 * @param[in]  ZBufPtr: The bit string Z.
 * @param[in]  ZByteSize: Size in bytes of input Z .
 * @param[out] KeyBufPtr: Stores the derived key.
 *
 * @return    Common_ResultStatusType: Status of operation.
 * @retval    COMMON_SUCC: Derived key successfully generated.
 * @retval    COMMON_ERR: Derivation key failed.
 */
static Common_ResultStatusType Sm2_DeriveOneSm3BlockSizeKey(const uint8 *const ZBufPtr,
                                                            const uint32       ZByteSize,
                                                            uint8 *const       KeyBufPtr)
{
    Common_ResultStatusType Status;
    boolean                 ZeroNumFlag;

    Status = Hmac_GenerateHmac(ZBufPtr, KeyBufPtr, ZByteSize, &Sm2_HmacConfig);
    if (COMMON_SUCC == Status)
    {
        ZeroNumFlag = Crypto_IsZeroNum(KeyBufPtr, CRYPTO_SM3_DIGEST_BYTE_SIZE);
        if (TRUE == (uint32)ZeroNumFlag)
        {
            Status = COMMON_ERR;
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

    return Status;
}

/**
 * @brief     Get the temporary key used in the signature process
 *
 * @param[in]  SignParaPtr: The Sm2 signature parameters.
 * @param[out] EmKInt:  Stores the ephemeral key value in little-endian format.
 *
 * @return    uint32: Status of operation.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_SIG_GET_EPHEMERAlKEY.
 */
static uint32 Sm2_GetEphemeralKeyForSign(const Sm2_SignType *const SignParaPtr,
                                         uint32 *const             EmKInt)
{
    uint32                  Res = SM2_SUCCESS;
    uint8                   EmKBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE];
    uint8                   NBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE];
    Common_ResultStatusType Status;

    if (TRUE != (uint32)(SignParaPtr->UseInputEmKey))
    {
        Crypto_Integer2OctetString(NBuf, Sm2_CurvePtr->NPtr, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
        Status = Crypto_GetRandomKey(EmKBuf, CRYPTO_ECC_SM2P256_P_BYTE_SIZE, NBuf,
                                     CRYPTO_GEN_RANDOM_KEY_TRY_TIMES);
        if (COMMON_SUCC != Status)
        {
            Res = SM2_ERR_SIG_GET_EPHEMERAlKEY;
        }
        else
        {
            Crypto_OctetString2Integer(EmKInt, EmKBuf, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        }
    }
    else
    {
        Crypto_OctetString2Integer(EmKInt, SignParaPtr->EmKeyPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
    }

    return Res;
}

/**
 * @brief     Get the temporary key pair used in the encryption process
 *
 * @param[in]  EncParaPtr: The Sm2 encryption parameters.
 * @param[out] EmKIntPtr:  Stores the ephemeral key value in little-endian format.
 * @param[out] EmPubKeyPtr: Stores the ephemeral public key value in little-endian format.
 *
 * @return    uint32: Status of operation.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_ENC_GET_EPHEMERAlKEY.
 */
static uint32 Sm2_GetEphemeralKeyForEnc(const Sm2_EncryptType *const EncParaPtr,
                                        uint32 *const                EmKIntPtr,
                                        Sm2_PointIntType *const      EmPubKeyPtr)
{
    uint32                  Res;
    Common_ResultStatusType Status = COMMON_SUCC;
    Pkc_MulPointParaType    MulPointPara;
    uint8                   NBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE];
    uint8                   EmKBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE];

    if (TRUE != (uint32)(EncParaPtr->UseInputEmKey))
    {
        Crypto_Integer2OctetString(NBuf, Sm2_CurvePtr->NPtr, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
        Status = Crypto_GetRandomKey(EmKBuf, CRYPTO_ECC_SM2P256_P_BYTE_SIZE, NBuf,
                                     CRYPTO_GEN_RANDOM_KEY_TRY_TIMES);
    }
    else
    {
        Crypto_CpyMem(EmKBuf, EncParaPtr->EmKeyPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
    }

    if (COMMON_SUCC == Status)
    {
        Crypto_OctetString2Integer(EmKIntPtr, EmKBuf, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        MulPointPara.ParaReuse = 0U;
        MulPointPara.PPtr = Sm2_CurvePtr->PPtr;
        MulPointPara.APtr = Sm2_CurvePtr->APtr;
        MulPointPara.PxPtr = Sm2_CurvePtr->PxPtr;
        MulPointPara.PyPtr = Sm2_CurvePtr->PyPtr;
        MulPointPara.KeyWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;
        MulPointPara.KPtr = EmKIntPtr;
        MulPointPara.KWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;
        Res = Pkc_MulPoint(&MulPointPara, EmPubKeyPtr->PxBuf, EmPubKeyPtr->PyBuf);
        if (SM2_SUCCESS != Res)
        {
            Res = Sm2_HandlePkcDrvErrorCode(Res);
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        Res = SM2_ERR_ENC_GET_EPHEMERAlKEY;
    }

    return Res;
}

/**
 * @brief      Calculate the C2 data in the Sm2 public key encryption algorithm protocol.
 *
 * @param[in]  EcpOSPtr: The elliptic curve point data in the form of octet string
 * @param[in]  MsgPtr: The input message (M).
 * @param[in]  MsgByteSize: Size in bytes of input message.
 * @param[out] CPtr: The output ciphertext.
 *
 * @return    uint32: Status of operation.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_ENC_DERIVE_KEY.
 */
static uint32 Sm2_CalculateEncryptionC2(const Sm2_PointOSType *const EcpOSPtr,
                                        const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                        uint8 *const CPtr)
{
    uint32                  Res = SM2_SUCCESS;
    Common_ResultStatusType Status;
    uint8                   ZBuf[SM2_KDF_INPUT_BLOCK_BYTE_SIZE];
    uint8                   KeyBuf[CRYPTO_SM3_DIGEST_BYTE_SIZE];
    uint32                  Index;
    uint32                  RemainSize;
    uint32                  Cnt = 1U;
    uint32                  XorPos = 0U;

    /* Step 5: Compute t=KDF(x2||y2,klen) */
    Crypto_CpyMem(ZBuf, EcpOSPtr->PxBuf, SM2_KDF_Z_LEN_BYTE_SIZE);

    /* Process by block of 128bytes */
    for (Index = 0U; Index < (MsgByteSize / CRYPTO_SM3_DIGEST_BYTE_SIZE); Index++)
    {
        Crypto_Integer2OctetString(&ZBuf[SM2_KDF_Z_LEN_BYTE_SIZE], &Cnt, 1U);
        Status = Sm2_DeriveOneSm3BlockSizeKey(ZBuf, SM2_KDF_INPUT_BLOCK_BYTE_SIZE, KeyBuf);
        if (COMMON_SUCC == Status)
        {
            /* Step 6: Compute C2=M^t */
            Crypto_XorByteArray(KeyBuf, &MsgPtr[XorPos], CRYPTO_SM3_DIGEST_BYTE_SIZE);
            Crypto_CpyMem(&CPtr[XorPos], KeyBuf, CRYPTO_SM3_DIGEST_BYTE_SIZE);

            XorPos += CRYPTO_SM3_DIGEST_BYTE_SIZE;
            Cnt++;
        }
        else
        {
            Res = SM2_ERR_ENC_DERIVE_KEY;
            break;
        }
    }

    RemainSize = MsgByteSize % CRYPTO_SM3_DIGEST_BYTE_SIZE;
    if ((SM2_SUCCESS == Res) && (0U != (RemainSize)))
    {
        Crypto_Integer2OctetString(&ZBuf[SM2_KDF_Z_LEN_BYTE_SIZE], &Cnt, 1U);
        Status = Sm2_DeriveOneSm3BlockSizeKey(ZBuf, SM2_KDF_INPUT_BLOCK_BYTE_SIZE, KeyBuf);
        if (COMMON_SUCC == Status)
        {
            /* Step 6: Compute C2=M^t */
            Crypto_XorByteArray(KeyBuf, &MsgPtr[XorPos], RemainSize);
            Crypto_CpyMem(&CPtr[XorPos], KeyBuf, RemainSize);
        }
        else
        {
            Res = SM2_ERR_ENC_DERIVE_KEY;
        }
    }
    else
    {
        /* do nothing */
    }

    return Res;
}

/**
 * @brief      This function is used to perform Hmac update with a message length greater than
 *              (CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE - CRYPTO_ECC_SM2P256_P_BYTE_SIZE) when calculating
 *              C3.
 *
 * @param[in]  EcpOSPtr: The elliptic curve point data in the form of octet string
 * @param[in]  MsgPtr: The input message (M).
 * @param[in]  MsgByteSize: Size in bytes of input message.
 *
 * @return    Common_ResultStatusType: Status of operation.
 * @retval    COMMON_SUCCESS: Hmac update success.
 * @retval    COMMON_ERR: Hmac update fail.
 */
static Common_ResultStatusType Sm2_CalculateEncryptionC3Long(const uint8 *const EcpOSPtr,
                                                             const uint8 *const MsgPtr,
                                                             const uint32       MsgByteSize)
{
    const uint8 MsgLenThreshold = CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE - CRYPTO_ECC_SM2P256_P_BYTE_SIZE;
    Common_ResultStatusType Status;
    uint8  TempBuf[CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE + CRYPTO_ECC_SM2P256_P_BYTE_SIZE];
    uint32 OneUpdateDataSize;
    uint32 UnProcessMsgSize;
    uint32 UpdatePos;
    uint32 LastUpdateDataSize;

    UnProcessMsgSize = MsgByteSize;

    /* process first block */
    Crypto_CpyMem(TempBuf, EcpOSPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
    Crypto_CpyMem(&TempBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE], &MsgPtr[0], (uint32)MsgLenThreshold);
    OneUpdateDataSize = CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE;
    Status = Hmac_Update(TempBuf, OneUpdateDataSize, HMAC_SM3);
    UpdatePos = MsgLenThreshold;
    UnProcessMsgSize -= MsgLenThreshold;

    if (COMMON_SUCC == Status)
    {
        /* process middle blocks */
        if (UnProcessMsgSize > CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE)
        {
            OneUpdateDataSize = (UnProcessMsgSize / CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE) *
                                CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE;
            Status = Hmac_Update(&MsgPtr[UpdatePos], OneUpdateDataSize, HMAC_SM3);
            UpdatePos += OneUpdateDataSize;
            UnProcessMsgSize -= OneUpdateDataSize;
        }
        else
        {
            /* do nothing */
        }

        /* process last block */
        if (COMMON_SUCC == Status)
        {
            if (UnProcessMsgSize > 0U)
            {
                Crypto_CpyMem(TempBuf, &MsgPtr[UpdatePos], UnProcessMsgSize);
            }
            else
            {
                /* do nothing */
            }
            Crypto_CpyMem(&TempBuf[UnProcessMsgSize], &EcpOSPtr[CRYPTO_ECC_SM2P256_P_BYTE_SIZE],
                          CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
            LastUpdateDataSize = CRYPTO_ECC_SM2P256_P_BYTE_SIZE + UnProcessMsgSize;

            Status = Hmac_Update(TempBuf, LastUpdateDataSize, HMAC_SM3);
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

    return Status;
}

/**
 * @brief      This function is used to perform Hmac update with a message length less than or equal
 *             to  (CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE - CRYPTO_ECC_SM2P256_P_BYTE_SIZE) when
 *             calculating  C3.
 *
 * @param[in]  EcpOSPtr: The elliptic curve point data in the form of octet string
 * @param[in]  MsgPtr: The input message (M).
 * @param[in]  MsgByteSize: Size in bytes of input message.
 *
 * @return    Common_ResultStatusType: Status of operation.
 * @retval    COMMON_SUCCESS: Hmac update success.
 * @retval    COMMON_ERR: Hmac update fail.
 */
static Common_ResultStatusType Sm2_CalculateEncryptionC3Short(const uint8 *const EcpOSPtr,
                                                              const uint8 *const MsgPtr,
                                                              const uint32       MsgByteSize)
{
    uint8 TempBuf[CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE + CRYPTO_ECC_SM2P256_P_BYTE_SIZE];

    Crypto_CpyMem(TempBuf, EcpOSPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
    Crypto_CpyMem(&TempBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE], MsgPtr, MsgByteSize);
    Crypto_CpyMem(&TempBuf[CRYPTO_ECC_SM2P256_P_BYTE_SIZE + MsgByteSize],
                  &EcpOSPtr[CRYPTO_ECC_SM2P256_P_BYTE_SIZE], CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

    return Hmac_Update(TempBuf, SM2_POINT_BYTE_SIZE + MsgByteSize, HMAC_SM3);
}

/**
 * @brief      Calculate the C3 data in the Sm2 public key encryption algorithm protocol.
 *
 * @param[in]  EcpOSPtr: The elliptic curve point data in the form of octet string
 * @param[in]  MsgPtr: The input message (M).
 * @param[in]  MsgByteSize: Size in bytes of input message.
 * @param[out] HashPtr: Stores the hash data in big-endian format.
 *
 * @return    uint32: Status of operation.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_ENC_CALCULATE_HASH_C3.
 */
static uint32 Sm2_CalculateEncryptionC3(const Sm2_PointOSType *const EcpOSPtr,
                                        const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                        uint8 *const HashPtr)
{
    uint32                  Res = SM2_ERR_ENC_CALCULATE_HASH_C3;
    Common_ResultStatusType Status;

    Status = Hmac_Start(&Sm2_HmacConfig);
    if (COMMON_SUCC == Status)
    {
        if (MsgByteSize > (CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE - CRYPTO_ECC_SM2P256_P_BYTE_SIZE))
        {
            Status = Sm2_CalculateEncryptionC3Long(EcpOSPtr->PxBuf, MsgPtr, MsgByteSize);
        }
        else
        {
            Status = Sm2_CalculateEncryptionC3Short(EcpOSPtr->PxBuf, MsgPtr, MsgByteSize);
        }

        if (COMMON_SUCC == Status)
        {
            Status = Hmac_Finish(HashPtr, HMAC_SM3);
            if (COMMON_SUCC == Status)
            {
                Res = SM2_SUCCESS;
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
    else
    {
        /* do nothing */
    }

    return Res;
}

/**
 * @brief      Verify the C3 data in the Sm2 public key encryption algorithm protocol.
 *
 * @param[in]  EcpOSPtr: The elliptic curve point data in the form of octet string
 * @param[in]  InputHashPtr: The input hash value.
 * @param[in]  MsgPtr: The input message (M).
 * @param[in]  MsgByteSize: Size in bytes of input message.
 *
 * @return    uint32: Status of operation.
 * @retval    SM2_SUCCESS.
 * @retval    SM2_ERR_ENC_CALCULATE_HASH_C3.
 * @retval    SM2_ERR_ENC_VERIFY_HASH_C3
 */
static uint32 Sm2_VerifyEncryptionC3(const Sm2_PointOSType *const EcpOSPtr,
                                     const uint8 *const InputHashPtr, const uint8 *const MsgPtr,
                                     const uint32 MsgByteSize)
{
    uint32 Res;
    sint32 CmpRet;
    uint8  HashBuf[CRYPTO_SM3_DIGEST_BYTE_SIZE];

    Res = Sm2_CalculateEncryptionC3(EcpOSPtr, MsgPtr, MsgByteSize, HashBuf);
    if (SM2_SUCCESS == Res)
    {
        /* Compare u == C3 ? */
        CmpRet = Crypto_CmpOctetString(InputHashPtr, HashBuf, CRYPTO_SM3_DIGEST_BYTE_SIZE);
        if (0 != CmpRet)
        {
            Res = SM2_ERR_ENC_VERIFY_HASH_C3;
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

    return Res;
}

/**
 * @brief     Check the input parameters for the Sm2 calculation signature function.
 *
 * @param[in]  SignParaPtr: The Sm2 signature parameters.
 * @param[in]  MsgByteSize: Size in bytes of input message.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_ENTLEN.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 */
static uint32 Sm2_CheckSignInputParas(const Sm2_SignType *const SignParaPtr,
                                      const uint32              MsgByteSize)
{
    uint32 Res;

    if ((0U == MsgByteSize) || (NULL_PTR == SignParaPtr) ||
        ((NULL_PTR == SignParaPtr->DPtr) && (NULL_PTR == SignParaPtr->KmuKeyInfoPtr)) ||
        (NULL_PTR == SignParaPtr->QxPtr) || (NULL_PTR == SignParaPtr->QyPtr) ||
        (((uint32)(SignParaPtr->EntLen) > 0U) && (NULL_PTR == SignParaPtr->Id)))
    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else if ((uint32)(SignParaPtr->EntLen) > SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE)
    {
        Res = SM2_ERR_INVALID_ENTLEN;
    }
    else
    {
        Res = Sm2_GetEccCurve(SignParaPtr->CurveId, &Sm2_CurvePtr);
    }

    return Res;
}

/**
 * @brief     Check the input parameters for the Sm2 verify signature function.
 *
 * @param[in]  VerifyParaPtr: The Sm2 verification parameters.
 * @param[in]  MsgByteSize: Size in bytes of input message.
 * @param[in]  RPtr: The input signature value (r).
 * @param[in]  SPtr: The input signature value (s).
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_ENTLEN.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 */
static uint32 Sm2_CheckVerifyInputParas(const Sm2_VerifyType *const VerifyParaPtr,
                                        const uint32 MsgByteSize, const uint8 *const RPtr,
                                        const uint8 *const SPtr)
{
    uint32 Res;

    if ((NULL_PTR == VerifyParaPtr) || (0U == MsgByteSize) ||
        (((uint32)(VerifyParaPtr->EntLen) > 0U) && (NULL_PTR == VerifyParaPtr->Id)) ||
        (NULL_PTR == VerifyParaPtr->QxPtr) || (NULL_PTR == VerifyParaPtr->QyPtr) ||
        (NULL_PTR == RPtr) || (NULL_PTR == SPtr))

    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else if ((uint32)(VerifyParaPtr->EntLen) > SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE)
    {
        Res = SM2_ERR_INVALID_ENTLEN;
    }
    else
    {
        Res = Sm2_GetEccCurve(VerifyParaPtr->CurveId, &Sm2_CurvePtr);
    }

    return Res;
}

/**
 * @brief       Check whether the sizes of the buf used to store the input messages and the buf
 *              used to store the output messages are valid.
 *
 * @param[in]    GenerateHash: Indicate whether to generate the C3 data in the encryption protocol.
 * @param[in]    MsgBufByteSize: Size in bytes of the buffer for storing message.
 * @param[in]    EncMsgBufSize: Size in bytes of the buffer for storing encrypted message.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_OUTPUT_BUFF_SIZE.
 */
static uint32 Sm2_CheckEncryptionMsgBufSize(const boolean GenerateHash, const uint32 MsgBufByteSize,
                                            const uint32 EncMsgBufSize)
{
    uint32 Res = SM2_SUCCESS;

    if (TRUE == (uint32)GenerateHash)
    {
        if ((EncMsgBufSize <= SM2_ENCRYPTION_C1C3_BYTE_SIZE) ||
            ((EncMsgBufSize - SM2_ENCRYPTION_C1C3_BYTE_SIZE) < MsgBufByteSize))
        {
            Res = SM2_ERR_INVALID_OUTPUT_BUFF_SIZE;
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        if ((EncMsgBufSize <= SM2_ENCRYPTION_C1_BYTE_SIZE) ||
            ((EncMsgBufSize - SM2_ENCRYPTION_C1_BYTE_SIZE) < MsgBufByteSize))
        {
            Res = SM2_ERR_INVALID_OUTPUT_BUFF_SIZE;
        }
        else
        {
            /* do nothing */
        }
    }

    return Res;
}

/**
 * @brief       Check the input parameters for the Sm2 encryption message operation function.
 *
 * @param[in]    EncParaPtr: The Sm2 encryption parameters.
 * @param[in]    MsgPtr: The input message (M).
 * @param[in]    MsgByteSize: Size in bytes of input message.
 * @param[in]    EncMsgPtr: The ciphertext of encrypted message.
 * @param[in]    EncMsgByteSizePtr: In input, size in bytes of input buffer.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 * @retval     SM2_ERR_INVALID_OUTPUT_BUFF_SIZE.
 */
static uint32 Sm2_CheckEncryptionInputParas(const Sm2_EncryptType *const EncParaPtr,
                                            const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                            const uint8 *const  EncMsgPtr,
                                            const uint32 *const EncMsgByteSizePtr)
{
    uint32 Res;

    if ((NULL_PTR == MsgPtr) || (NULL_PTR == EncMsgPtr) || (NULL_PTR == EncMsgByteSizePtr) ||
        (0U == MsgByteSize) || (0U == *EncMsgByteSizePtr) || (NULL_PTR == EncParaPtr) ||
        (NULL_PTR == EncParaPtr->QxPtr) || (NULL_PTR == EncParaPtr->QyPtr) ||
        ((TRUE == (uint32)(EncParaPtr->UseInputEmKey)) && (NULL_PTR == EncParaPtr->EmKeyPtr)))
    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else
    {

        Res = Sm2_CheckEncryptionMsgBufSize(EncParaPtr->GenerateHash, MsgByteSize,
                                            *EncMsgByteSizePtr);
        if (SM2_SUCCESS == Res)
        {

            Res = Sm2_GetEccCurve(EncParaPtr->CurveId, &Sm2_CurvePtr);
        }
        else
        {
            /* do nothing */
        }
    }

    return Res;
}

/**
 * @brief       Check whether the sizes of the buf used to store the input messages and the buf
 *              used to store the output messages are valid.
 *
 * @param[in]    VerifyHash: Indicate whether to verify the C3 data in the Sm2 decryption protocol.
 * @param[in]    EncMsgBufSize: Size in bytes of the buffer for storing encrypted message.
 * @param[in]    MsgBufByteSize: Size in bytes of the buffer for storing message.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_OUTPUT_BUFF_SIZE.
 * @retval     SM2_ERR_INVALID_ENCMSG_SIZE.
 */
static uint32 Sm2_CheckDecryptionMsgBufSize(const boolean VerifyHash, const uint32 EncMsgBufSize,
                                            uint32 const MsgBufByteSize)
{
    uint32 CipherTextSize;
    uint32 Res = SM2_SUCCESS;

    if (TRUE == (uint32)VerifyHash)
    {
        if (EncMsgBufSize > SM2_ENCRYPTION_C1C3_BYTE_SIZE)
        {
            CipherTextSize = EncMsgBufSize - SM2_ENCRYPTION_C1C3_BYTE_SIZE;
        }
        else
        {
            Res = SM2_ERR_INVALID_ENCMSG_SIZE;
        }
    }
    else
    {
        if (EncMsgBufSize > SM2_ENCRYPTION_C1_BYTE_SIZE)
        {
            CipherTextSize = EncMsgBufSize - SM2_ENCRYPTION_C1_BYTE_SIZE;
        }
        else
        {
            Res = SM2_ERR_INVALID_ENCMSG_SIZE;
        }
    }

    if ((SM2_SUCCESS == Res) && (CipherTextSize > MsgBufByteSize))
    {
        Res = SM2_ERR_INVALID_OUTPUT_BUFF_SIZE;
    }
    else
    {
        /*do nothing */
    }

    return Res;
}

/**
 * @brief      Sm2 Get elliptic curve parameters.
 *
 * @param[in]  CurveId: The id of ecc curve.
 * @param[out] CurveparaPtr: The output ecc curve parameter.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 */
static uint32 Sm2_GetEccCurve(const uint32                         CurveId,
                              const Crypto_EccCurveGfpType **const CurveparaPtr)
{
    uint32 Res = SM2_SUCCESS;

    if (CurveId != CRYPTO_ECC_CURVE_ID_GM_SM2P256V1)
    {
        Res = SM2_ERR_INVALID_CURVE_ID;
    }
    else
    {
        *CurveparaPtr = (const Crypto_EccCurveGfpType *)&Ecc_Sm2P256;
    }

    return Res;
}

/**
 * @brief       Check the input parameters for the Sm2 decryption message operation function.
 *
 * @param[in]    DecParaPtr: The Sm2 decryption parameters.
 * @param[in]    EncMsgPtr: The ciphertext of encrypted message.
 * @param[in]    EncMsgByteSize: Size in bytes of ciphertext.
 * @param[in]    MsgPtr: The plaintext of message (M).
 * @param[in]    MsgByteSizePtr: In input, size in bytes of input buffer.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 * @retval     SM2_ERR_INVALID_OUTPUT_BUFF_SIZE.
 * @retval     SM2_ERR_INVALID_ENCMSG_SIZE
 */
static uint32 Sm2_CheckDecryptionInputParas(const Sm2_DecryptType *const DecParaPtr,
                                            const uint8 *const           EncMsgPtr,
                                            const uint32 EncMsgByteSize, const uint8 *const MsgPtr,
                                            const uint32 *const MsgByteSizePtr)
{
    uint32 Res;

    if ((NULL_PTR == DecParaPtr) || (NULL_PTR == DecParaPtr->DPtr) || (NULL_PTR == EncMsgPtr) ||
        (CRYPTO_ECC_POINT_OCTET_STRING_MAGIC != (uint32)(*EncMsgPtr)) || (NULL_PTR == MsgPtr) ||
        (NULL_PTR == MsgByteSizePtr) || (0U == EncMsgByteSize) || (0U == *MsgByteSizePtr))
    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else
    {
        Res =
            Sm2_CheckDecryptionMsgBufSize(DecParaPtr->VerifyHash, EncMsgByteSize, *MsgByteSizePtr);
        if (SM2_SUCCESS == Res)
        {
            Res = Sm2_GetEccCurve(DecParaPtr->CurveId, &Sm2_CurvePtr);
        }
        else
        {
            /*do nothing */
        }
    }

    return Res;
}

/** @} end of group Sm2_Private_FunctionDefinition */

/** @defgroup Sm2_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Calculate the Za value in the Sm2 digital signature algorithm
 *             based on the Sm3 hash algorithm.
 *
 * @param[in]  ZaParaPtr: The Za parameters.
 * @param[out] ZaPtr: The output Za value.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_ENTLEN
 * @retval     SM2_ERR_INVALID_CURVE_ID
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_ZA.
 *
 * @note       The EntLen (length of the user identifier) can be Zero. And the maximum value of
 *             Entlen on this platform is SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE.
 */
uint32 Sm2_GenerateDsaZa(const Sm2_ZaType *const ZaParaPtr, uint8 *const ZaPtr)
{
    uint32 Res;

    if ((NULL_PTR == ZaParaPtr) || (NULL_PTR == ZaPtr) || (NULL_PTR == ZaParaPtr->QxPtr) ||
        (NULL_PTR == ZaParaPtr->QyPtr) ||
        (((uint32)(ZaParaPtr->EntLen) > 0U) && (NULL_PTR == ZaParaPtr->Id)))
    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else if ((uint32)(ZaParaPtr->EntLen) > SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE)
    {
        Res = SM2_ERR_INVALID_ENTLEN;
    }
    else
    {
        Res = Sm2_GetEccCurve(ZaParaPtr->CurveId, &Sm2_CurvePtr);
        if (SM2_SUCCESS == Res)
        {
            Res = Sm2_CalculateSignatureZa(ZaParaPtr, ZaPtr);
        }
        else
        {
            /* do nothing */
        }
    }

    return Res;
}

/**
 * @brief     Start calculate the Sm2 signature.
 *
 * @param[in]  SignParaPtr: The Sm2 signature parameters.
 * @param[in]  MsgPtr: The input message (M) is plaintext message or hash value.
 * @param[in]  MsgByteSize: Size in bytes of input message.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS
 * @retval     SM2_ERR_INVALID_PARA
 * @retval     SM2_ERR_INVALID_ENTLEN
 * @retval     SM2_ERR_INVALID_CURVE_ID
 * @retval     SM2_ERR_PKC_KMU_KEY_LOAD
 * @retval     SM2_ERR_SIG_GET_EPHEMERAlKEY
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_ZA
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_E
 *
 * @note       1) If parameter SignParaPtr->MsgIsHashed equals 1, then the MsgPtr points to data of
 *                the Sm3 hash value type. The user's hash value SHALL first obtain the Za value by
 *                calling Sm2_GenerateDsaZa(), and then calculate the Sm3 hash value of the data
 *                (Za || User_Msg) by calling Hmac Drv APIs.
 *             2) The EntLen (length of the user identifier) can be Zero. And the maximum value of
 *                Entlen on this platform is SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE.
 *             3) If the user intends to use the private key stored in KMU, the user must first
 *                correctly initialize and configure KMU. Then, before calling the API, the user
 *                select the private key stored in the KMU by setting SignParaPtr->KmuKeyInfoPtr.
 *                If the user does not use the private key in the KMU, the
 *                SignParaPtr->KmuKeyInfoPtr SHALL be set to NULL_PTR.
 */
uint32 Sm2_StartCalculateSign(const Sm2_SignType *const SignParaPtr, const uint8 *const MsgPtr,
                              const uint32 MsgByteSize)
{
    uint32           Res;
    uint32           TempBuf[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32           HashInt[CRYPTO_SM3_DIGEST_WORD_SIZE] = {0};
    uint32           EmKInt[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    Pkc_SignParaType PkcSignPara;
    Sm2_ZaType       ZaPara;

    /* Check parameters */
    Res = Sm2_CheckSignInputParas(SignParaPtr, MsgByteSize);
    if (SM2_SUCCESS == Res)
    {
        if (TRUE != (uint32)(SignParaPtr->MsgIsHashed))
        {
            /* Step A1-A2: Calculate the Za and the e = Hv(Za || Msg) */
            ZaPara.CurveId = SignParaPtr->CurveId;
            ZaPara.Id = SignParaPtr->Id;
            ZaPara.EntLen = SignParaPtr->EntLen;
            ZaPara.QxPtr = SignParaPtr->QxPtr;
            ZaPara.QyPtr = SignParaPtr->QyPtr;
            Res = Sm2_CalculateSignatureE(&ZaPara, MsgPtr, MsgByteSize, HashInt);
        }
        else
        {
            Crypto_OctetString2Integer(HashInt, MsgPtr, CRYPTO_SM3_DIGEST_BYTE_SIZE);
        }

        if (SM2_SUCCESS == Res)
        {
            /* Step A3: Get one random Ephemeral Key */
            Res = Sm2_GetEphemeralKeyForSign(SignParaPtr, EmKInt);
            if (SM2_SUCCESS == Res)
            {
                PkcSignPara.AlgMode = PKC_DRV_SM2_ALG_MODE;
                PkcSignPara.ParaReuse = 0U;

                PkcSignPara.PPtr = Sm2_CurvePtr->PPtr;
                PkcSignPara.APtr = Sm2_CurvePtr->APtr;
                PkcSignPara.NPtr = Sm2_CurvePtr->NPtr;
                PkcSignPara.PxPtr = Sm2_CurvePtr->PxPtr;
                PkcSignPara.PyPtr = Sm2_CurvePtr->PyPtr;

                PkcSignPara.EkWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;
                PkcSignPara.EkPtr = EmKInt;

                PkcSignPara.KeyWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;
                if ((NULL_PTR == SignParaPtr->KmuKeyInfoPtr) ||
                    (KMU_EXTERNAL_KEY == SignParaPtr->KmuKeyInfoPtr->KeyUsageType))
                {
                    Crypto_OctetString2Integer(TempBuf, SignParaPtr->DPtr,
                                               CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
                    PkcSignPara.DPtr = TempBuf;
                    PkcSignPara.KeyInfoPtr = NULL_PTR;
                }
                else
                {
                    PkcSignPara.DPtr = NULL_PTR;
                    PkcSignPara.KeyInfoPtr = SignParaPtr->KmuKeyInfoPtr;
                }

                /* Step A4-6: Calculate Sm2 signature */
                Res =
                    Pkc_StartCalculationSignEcc(&PkcSignPara, HashInt, CRYPTO_SM3_DIGEST_WORD_SIZE);
                Res = Sm2_HandlePkcDrvErrorCode(Res);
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
    else
    {
        /* do nothing */
    }

    return Res;
}

/**
 * @brief      Read the Sm2 signature operation result function.
 *
 * @param[out] RPtr: The first part of the signature.
 * @param[out] SPtr: The second part of the signature.
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_PKC_ECC_SINGLE_BIT
 * @retval     SM2_ERR_PKC_ECC_MULTI_BIT
 */
uint32 Sm2_ReadOutputSign(uint8 *const RPtr, uint8 *const SPtr)
{
    uint32 Res;
    uint32 SigR[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32 SigS[CRYPTO_ECC_SM2P256_P_WORD_SIZE];

    if ((NULL_PTR == RPtr) || (NULL_PTR == SPtr))
    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else
    {
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        /* Check memory ECC status */
        Res = Pkc_CheckEccStatus();
        if (SM2_SUCCESS == Res)
        {
            /* Step A7: Read PKC signature operation result (r,s) */
            Pkc_ReadOutput(SigR, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
            Pkc_ReadOutput(SigS, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
            Crypto_Integer2OctetString(RPtr, SigR, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
            Crypto_Integer2OctetString(SPtr, SigS, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
        }
        else
        {
            Res = Sm2_HandlePkcDrvErrorCode(Res);
        }
    }

    return Res;
}

/**
 * @brief     Start the Sm2 verification operation function.
 *
 * @param[in] VerifyParaPtr: The Sm2 verification parameters.
 * @param[in] MsgPtr: The input message (M) is plaintext message or hash value.
 * @param[in] MsgByteSize: Size in bytes of input message.
 * @param[in]  RPtr: The input signature value (r).
 * @param[in]  SPtr: The input signature value (s).
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_ENTLEN.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 * @retval     SM2_ERR_INVALID_R_OR_S.
 * @retval     SM2_ERR_PKC_KMU_KEY_LOAD
 * @retval     SM2_ERR_SIG_GET_EPHEMERAlKEY
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_ZA
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_E
 *
 * @note      1) If parameter VerifyParaPtr->MsgIsHashed equals 1, then the MsgPtr points to data of
 *               the Sm3 hash value type. The user's hash value SHALL first obtain the Za value by
 *               calling Sm2_GenerateDsaZa(), and then calculate the Sm3 hash value of the data
 *               (Za || User_Msg) by calling Hmac Drv APIs.
 *             2) The EntLen (length of the user identifier) can be Zero. And the maximum value of
 *                Entlen on this platform is SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE.
 */
uint32 Sm2_StartCalculateVerify(const Sm2_VerifyType *const VerifyParaPtr,
                                const uint8 *const MsgPtr, const uint32 MsgByteSize,
                                const uint8 *const RPtr, const uint8 *const SPtr)
{
    uint32             Res;
    sint32             CmpRet;
    Pkc_VerifyParaType PkcPara;
    Sm2_ZaType         ZaPara;
    uint32             HashInt[CRYPTO_SM3_DIGEST_WORD_SIZE] = {0};
    uint32             UserPxInt[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32             UserPyInt[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32             SigRInt[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32             SigSInt[CRYPTO_ECC_SM2P256_P_WORD_SIZE];

    /* Check parameters */
    Res = Sm2_CheckVerifyInputParas(VerifyParaPtr, MsgByteSize, RPtr, SPtr);
    if (SM2_SUCCESS == Res)
    {
        Crypto_OctetString2Integer(SigRInt, RPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        Crypto_OctetString2Integer(SigSInt, SPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

        /* Step B1: Verify r' is integer in the interval [1, n-1] */
        CmpRet = Crypto_CmpLongInteger((const uint8 *)Sm2_CurvePtr->NPtr, (const uint8 *)SigRInt,
                                       CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

        /* Step B2: Verify s' is integer in the interval [1, n-1] */
        CmpRet += Crypto_CmpLongInteger((const uint8 *)Sm2_CurvePtr->NPtr, (const uint8 *)SigSInt,
                                        CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        if (CmpRet <= 1)
        {
            Res = SM2_ERR_INVALID_R_OR_S;
        }
        else
        {
            /* Step B3-B4: Calculate e = H256(M'), M' = Za||M */
            if (TRUE != (uint32)(VerifyParaPtr->MsgIsHashed))
            {
                ZaPara.CurveId = VerifyParaPtr->CurveId;
                ZaPara.Id = VerifyParaPtr->Id;
                ZaPara.EntLen = VerifyParaPtr->EntLen;
                ZaPara.QxPtr = VerifyParaPtr->QxPtr;
                ZaPara.QyPtr = VerifyParaPtr->QyPtr;
                Res = Sm2_CalculateSignatureE(&ZaPara, MsgPtr, MsgByteSize, HashInt);
            }
            else
            {
                Crypto_OctetString2Integer(HashInt, MsgPtr, CRYPTO_SM3_DIGEST_BYTE_SIZE);
            }

            if (SM2_SUCCESS == Res)
            {
                Crypto_OctetString2Integer(UserPxInt, VerifyParaPtr->QxPtr,
                                           CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
                Crypto_OctetString2Integer(UserPyInt, VerifyParaPtr->QyPtr,
                                           CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

                PkcPara.AlgMode = PKC_DRV_SM2_ALG_MODE;
                PkcPara.ParaReuse = 0U;
                PkcPara.KeyWordSize = CRYPTO_ECC_SM2P256_P_WORD_SIZE;

                PkcPara.PPtr = Sm2_CurvePtr->PPtr;
                PkcPara.APtr = Sm2_CurvePtr->APtr;
                PkcPara.NPtr = Sm2_CurvePtr->NPtr;
                PkcPara.PxPtr = Sm2_CurvePtr->PxPtr;
                PkcPara.PyPtr = Sm2_CurvePtr->PyPtr;

                PkcPara.QxPtr = UserPxInt;
                PkcPara.QyPtr = UserPyInt;
                PkcPara.RPtr = SigRInt;
                PkcPara.SPtr = SigSInt;

                /* Step B5-B6: Verify Sm2 signature */
                Res = Pkc_StartCalculationVerifyEcc(&PkcPara, HashInt, CRYPTO_SM3_DIGEST_WORD_SIZE);
                Res = Sm2_HandlePkcDrvErrorCode(Res);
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

    Sm2_CurvePtr = NULL_PTR;
    return Res;
}

/**
 * @brief      Read the Sm2 verification operation result function.
 *
 * @param[in]  RPtr: The input signature value (r).
 *
 * @return     uint32: Status of operation.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_PKC_ECC_SINGLE_BIT
 * @retval     SM2_ERR_PKC_ECC_MULTI_BIT
 * @retval     SM2_ERR_SIG_VERIFY_R
 */
uint32 Sm2_ReadOutputVerify(const uint8 *const RPtr)
{
    uint32 Res;
    sint32 CmpRet;
    uint32 OutRTemp[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    uint32 InRTemp[CRYPTO_ECC_SM2P256_P_WORD_SIZE];

    /* Check parameters */
    if (NULL_PTR == RPtr)
    {
        Res = SM2_ERR_INVALID_PARA;
    }
    else
    {
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        /* Check memory ECC status */
        Res = Pkc_CheckEccStatus();
        if (SM2_SUCCESS == Res)
        {
            /* Read PKC verification operation result */
            Pkc_ReadOutput(OutRTemp, CRYPTO_ECC_SM2P256_P_WORD_SIZE);
            Crypto_OctetString2Integer(InRTemp, RPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

            /* Step 9: Verify RPtr = RTemp */
            CmpRet = Crypto_CmpLongInteger((const uint8 *)InRTemp, (const uint8 *)OutRTemp,
                                           CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
            if (CmpRet != 0)
            {
                Res = SM2_ERR_SIG_VERIFY_R;
            }
            else
            {
                /* do nothing  */
            }
        }
        else
        {
            Res = Sm2_HandlePkcDrvErrorCode(Res);
        }
    }

    return Res;
}

/**
 * @brief       The encryption message operation function of the Sm2 public key encryption protocol.
 *
 * @param[in]    EncParaPtr: The Sm2 encryption parameters.
 * @param[in]    MsgPtr: The input message (M).
 * @param[in]    MsgByteSize: Size in bytes of input message.
 * @param[out]   EncMsgPtr: The ciphertext of encrypted message.
 * @param[inout] EncMsgByteSizePtr: In input, size in bytes of input buffer.
 *                                  In output, size in bytes of ciphertext.
 *
 * @return     uint32: Status of operation Sm2_Encryption.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 * @retval     SM2_ERR_INVALID_KEY.
 * @retval     SM2_ERR_INVALID_OUTPUT_BUFF_SIZE.
 * @retval     SM2_ERR_PKC_KMU_KEY_LOAD.
 * @retval     SM2_ERR_PKC_ECC_SINGLE_BIT.
 * @retval     SM2_ERR_PKC_ECC_MULTI_BIT.
 * @retval     SM2_ERR_ENC_CALCULATE_SHARESECRET.
 * @retval     SM2_ERR_ENC_DERIVE_KEY.
 * @retval     SM2_ERR_ENC_CALCULATE_HASH_C3
 */
uint32 Sm2_Encrypt(const Sm2_EncryptType *const EncParaPtr, const uint8 *const MsgPtr,
                   const uint32 MsgByteSize, uint8 *const EncMsgPtr,
                   uint32 *const EncMsgByteSizePtr)
{
    uint32           Res;
    uint32           KBuf[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    Sm2_PointIntType PointIntBuf;
    Sm2_PointOSType  PointOSBuf;
    uint32           OutEncPos;

    Res = Sm2_CheckEncryptionInputParas(EncParaPtr, MsgPtr, MsgByteSize, EncMsgPtr,
                                        EncMsgByteSizePtr);
    if (SM2_SUCCESS == Res)
    {
        /* Step 1-2: Generate one random ephemeral key */
        Res = Sm2_GetEphemeralKeyForEnc(EncParaPtr, KBuf, &PointIntBuf);
        if (SM2_SUCCESS == Res)
        {
            OutEncPos = 0U;
            EncMsgPtr[OutEncPos] = CRYPTO_ECC_POINT_OCTET_STRING_MAGIC;

            OutEncPos = SM2_C1_X_OUT_POS;
            Crypto_Integer2OctetString(&EncMsgPtr[OutEncPos], PointIntBuf.PxBuf,
                                       CRYPTO_ECC_SM2P256_P_WORD_SIZE);

            OutEncPos = SM2_C1_Y_OUT_POS;
            Crypto_Integer2OctetString(&EncMsgPtr[OutEncPos], PointIntBuf.PyBuf,
                                       CRYPTO_ECC_SM2P256_P_WORD_SIZE);

            /* Since the h value is 0x1 of SM2P256v1 curve, the S=[h]PB is not infinity point,
                which means we don't need to perform Step 3.
             */

            Crypto_OctetString2Integer(PointIntBuf.PxBuf, EncParaPtr->QxPtr,
                                       CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
            Crypto_OctetString2Integer(PointIntBuf.PyBuf, EncParaPtr->QyPtr,
                                       CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

            /* Step 4: Compute [k]PB=(x2,y2) */
            Res = Sm2_CalculateSharePoint(KBuf, &PointIntBuf, &PointIntBuf);
            if (SM2_SUCCESS == Res)
            {
                /* Step 5-6: Compute t=KDF(x2||y2,klen), C2=M^t */
                Crypto_Integer2OctetString(PointOSBuf.PxBuf, PointIntBuf.PxBuf,
                                           CRYPTO_ECC_SM2P256_P_WORD_SIZE);
                Crypto_Integer2OctetString(PointOSBuf.PyBuf, PointIntBuf.PyBuf,
                                           CRYPTO_ECC_SM2P256_P_WORD_SIZE);

                OutEncPos = SM2_C2_OUT_POS;
                Res = Sm2_CalculateEncryptionC2(&PointOSBuf, MsgPtr, MsgByteSize,
                                                &EncMsgPtr[OutEncPos]);
                if (SM2_SUCCESS == Res)
                {
                    *EncMsgByteSizePtr = MsgByteSize + SM2_ENCRYPTION_C1_BYTE_SIZE;
                    if (TRUE == (uint32)(EncParaPtr->GenerateHash))
                    {
                        *EncMsgByteSizePtr += CRYPTO_SM3_DIGEST_BYTE_SIZE;
                        OutEncPos += MsgByteSize;

                        /* Step 7: Compute C3=Hash(x2||M||y2) */
                        Res = Sm2_CalculateEncryptionC3(&PointOSBuf, MsgPtr, MsgByteSize,
                                                        &EncMsgPtr[OutEncPos]);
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
    else
    {
        /* do nothing */
    }

    Sm2_CurvePtr = NULL_PTR;
    return Res;
}

/**
 * @brief       The decryption message operation function of the Sm2 public key encryption protocol.
 *
 * @param[in]    DecParaPtr: The Sm2 decryption parameters.
 * @param[in]    EncMsgPtr: The ciphertext of encrypted message.
 * @param[in]    EncMsgByteSize: Size in bytes of ciphertext.
 * @param[out]   MsgPtr: The plaintext of message (M).
 * @param[inout] MsgByteSizePtr: In input, size in bytes of input buffer.
 *                               In output, size in bytes of message.
 *
 * @return     uint32: Status of operation Sm2_Decryption.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_CURVE_ID.
 * @retval     SM2_ERR_INVALID_OUTPUT_BUFF_SIZE.
 * @retval     SM2_ERR_INVALID_ENCMSG_SIZE.
 * @retval     SM2_ERR_PKC_KMU_KEY_LOAD.
 * @retval     SM2_ERR_PKC_ECC_SINGLE_BIT.
 * @retval     SM2_ERR_PKC_ECC_MULTI_BIT.
 * @retval     SM2_ERR_ENC_CALCULATE_SHARESECRET.
 * @retval     SM2_ERR_ENC_DERIVE_KEY.
 * @retval     SM2_ERR_ENC_CALCULATE_HASH_C3
 * @retval     SM2_ERR_ENC_VERIFY_HASH_C3
 *
 * @note      The Sm2 decryption function does not support the use of the private key stored
 *            in the KMU.
 */
uint32 Sm2_Decrypt(const Sm2_DecryptType *const DecParaPtr, const uint8 *const EncMsgPtr,
                   const uint32 EncMsgByteSize, uint8 *const MsgPtr, uint32 *const MsgByteSizePtr)
{
    uint32           Res;
    uint32           DBuf[CRYPTO_ECC_SM2P256_P_WORD_SIZE];
    Sm2_PointIntType PointIntBuf;
    Sm2_PointOSType  PointOSBuf;
    uint32           PlainTextLen;

    Res = Sm2_CheckDecryptionInputParas(DecParaPtr, EncMsgPtr, EncMsgByteSize, MsgPtr,
                                        MsgByteSizePtr);
    if (SM2_SUCCESS == Res)
    {
        Crypto_OctetString2Integer(PointIntBuf.PxBuf, &EncMsgPtr[1U],
                                   CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        Crypto_OctetString2Integer(PointIntBuf.PyBuf,
                                   &EncMsgPtr[CRYPTO_ECC_SM2P256_P_BYTE_SIZE + 1U],
                                   CRYPTO_ECC_SM2P256_P_BYTE_SIZE);
        Crypto_OctetString2Integer(DBuf, DecParaPtr->DPtr, CRYPTO_ECC_SM2P256_P_BYTE_SIZE);

        /* Step 3: Compute [dB]C1 = (x2,y2) */
        Res = Sm2_CalculateSharePoint(DBuf, &PointIntBuf, &PointIntBuf);
        if (SM2_SUCCESS == Res)
        {
            /* Step 4-5: Compute t=KDF(x2||y2,klen), M'=C2^t */
            Crypto_Integer2OctetString(PointOSBuf.PxBuf, PointIntBuf.PxBuf,
                                       CRYPTO_ECC_SM2P256_P_WORD_SIZE);
            Crypto_Integer2OctetString(PointOSBuf.PyBuf, PointIntBuf.PyBuf,
                                       CRYPTO_ECC_SM2P256_P_WORD_SIZE);
            if (TRUE == (uint32)(DecParaPtr->VerifyHash))
            {
                PlainTextLen = EncMsgByteSize - SM2_ENCRYPTION_C1C3_BYTE_SIZE;
            }
            else
            {
                PlainTextLen = EncMsgByteSize - SM2_ENCRYPTION_C1_BYTE_SIZE;
            }
            *MsgByteSizePtr = PlainTextLen;
            Res = Sm2_CalculateEncryptionC2(&PointOSBuf, &EncMsgPtr[SM2_ENCRYPTION_C1_BYTE_SIZE],
                                            PlainTextLen, MsgPtr);
            if ((SM2_SUCCESS == Res) && (TRUE == (uint32)(DecParaPtr->VerifyHash)))
            {
                Res = Sm2_VerifyEncryptionC3(&PointOSBuf,
                                             &EncMsgPtr[SM2_ENCRYPTION_C1_BYTE_SIZE + PlainTextLen],
                                             MsgPtr, PlainTextLen);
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
    else
    {
        /* do nothing */
    }

    Sm2_CurvePtr = NULL_PTR;
    return Res;
}

/** @} end of group Sm2_Public_FunctionDefinition */

/** @} end of group SM2 */

/** @} end of group Z20K148MS_Peripheral_Driver */
