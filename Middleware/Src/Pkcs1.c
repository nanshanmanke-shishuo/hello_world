/**************************************************************************************************/
/**
 * @file      : Pkcs1.c
 * @brief     : Pkcs1 module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "Pkcs1.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PKCS1
 *  @{
 */

/** @defgroup Pkcs1_Private_MacroDefinition
 *  @{
 */

/**
 * @brief SHA2 identifier size definition
 */
#define PKCS1_SHA2_ID_BYTE_SIZE (19U)

/**
 * @brief Pkcs1 common configuration definition
 */
#define PKCS1_MFG_CNT_SIZE (4U)

/**
 * @brief Pkcs1 V1P5 encode configuration definition
 */
#define PKCS1_V1P5_ENCODE_PS_VALUE       (0xFFU)
#define PKCS1_V1P5_ENCODE_PS_OFFSET      (2U)
#define PKCS1_V1P5_ENCODE_LIMIT_SIZE     (11U)
#define PKCS1_V1P5_ENCODE_PADDING_VALUE2 (2U)

/**
 * @brief Pkcs1 PSS encode configuration definition
 */
#define PKCS1_PSS_PADDING_VALUE0_SIZE         (8U)
#define PKCS1_PSS_ENCODE_LIMIT_SIZE           (2U)
#define PKCS1_PSS_ENCODING_FIRST_BIT_SET_MASK (0x7FU)
#define PKCS1_PSS_ENCODING_LAST_BYTE_VALUE    (0xBCU)

/**
 * @brief Pkcs1 OAEP configuration definition
 */
#define PKCS1_OAEP_MESSAGE_LIMIT_SIZE (2U)

/** @} end of Pkcs1_Private_MacroDefinition */

/** @defgroup Pkcs1_Private_TypeDefinition
 *  @{
 */

/**
 * @brief Pkcs1 RSA PSS encode message struct type definition
 */
typedef struct
{
    uint8 *EmessagePtr; /*!< The encode message */
    uint32 EmByteSize;  /*!< Size in bytes of encode message */
} Pkcs1_RsaEncodeMessageType;

/** @} end of group Pkcs1_Private_TypeDefinition */

/** @defgroup Pkcs1_Global_VariableDefinition
 *  @{
 */

/** @} end of group Pkcs1_Global_VariableDefinition */

/** @defgroup Pkcs1_Private_VariableDefinition
 *  @{
 */

/* Pkcs1 Rsa job information */
static Pkcs1_RsaJobInfoType Pkcs1_RsaJobInfo = {.RsaState = CRYPTO_STATUS_IDLE,
                                                .ProcessingFlag = FALSE};

/** @} end of group Pkcs1_Private_VariableDefinition */

/** @defgroup Pkcs1_Private_FunctionDeclaration
 *  @{
 */
static uint32  Pkcs1_CheckHashMode(const Crypto_HashModeType HashMode);
static boolean Pkcs1_CheckRsaNValid(const uint32 NByteSize);
static void    Pkcs1_EncodeEmsaV1p5GetHashId(const Crypto_HashModeType HashMode,
                                             uint8 *const HashIdPtr, const uint32 HashIdSize);
static uint32  Pkcs1_EncodeEmsaV1P5(const Crypto_HashModeType HashMode,
                                    const uint8 *const MessagePtr, const uint32 MByteSize,
                                    uint8 *const EmessagePtr, const uint32 EmByteSize);
static uint32  Pkcs1_CheckParaEmsaPss(const Crypto_HashModeType HashMode, const uint32 MByteSize,
                                      const uint8 *const EmessagePtr, const uint32 EmByteSize);
static uint32  Pkcs1_EncodeEmsaPss(const Pkcs1_RsaPssSignType *const SignParaPtr,
                                   const uint8 *const MessagePtr, const uint32 MByteSize,
                                   uint8 *const EmessagePtr, const uint32 EmByteSize);
static uint32  Pkcs1_EncodeEmsaPssSub(const Pkcs1_RsaPssSignType *const SignParaPtr,
                                      uint8 *const EmessagePtr, const uint32 EmByteSize);
static uint32  Pkcs1_SubVerifyEmsaPss(const Pkcs1_RsaPssVerifyType *const     VerifyParaPtr,
                                      const Pkcs1_RsaEncodeMessageType *const EnMessageParaPtr,
                                      uint8 *const EmPaddingPtr, const uint32 HashByteSize);
static uint32  Pkcs1_VerifyEmsaPss(const Pkcs1_RsaPssVerifyType *const VerifyParaPtr,
                                   const uint8 *const MessagePtr, const uint32 MByteSize,
                                   uint8 *const EmessagePtr, const uint32 EmByteSize);
static Common_ResultStatusType Pkcs1_Mgf1(uint8 *const MaskPtr, const uint32 MaskByteSize,
                                          const Pkcs1_Mgf1Type *const Mfg1ParaPtr,
                                          const Crypto_HashModeType   HashMode);
static uint32 Pkcs1_CheckParaEncryptOaep(const Pkcs1_RsaOaepEncryptType *const EncryptParaPtr,
                                         const uint8 *const MessagePtr, const uint32 MByteSize);
static uint32 Pkcs1_CheckParaDecryptOaep(const Pkcs1_RsaOaepDecryptType *const DecryptParaPtr);
static uint32 Pkcs1_GenerateLabelHash(const Crypto_HashModeType HashMode, uint8 *const LHashPtr,
                                      const uint8 *const LabelPtr, const uint32 LByteSize);
static uint32 Pkcs1_GenerateMgf1Oaep(const Crypto_HashModeType HashMode,
                                     uint8 *const EncodeMessagePtr, const uint32 NByteSize,
                                     const uint32 HashByteSize);
static uint32 Pkcs1_GetPaddingStringSizeOaep(const uint8 *const DbPtr, const uint32 StartIndex,
                                             const uint32 PaddingStrMaxSize);
static uint32 Pkcs1_GenerateNoZeroTrng(uint8 *const BufferPtr, const uint32 ByteSize);
static Crypto_StateType Pkcs1_CheckStatusRsa(void);
static uint32
Pkcs1_StartCalculateEncryptOaepGenerate(const Pkcs1_RsaOaepEncryptType *const EncryptParaPtr,
                                        uint8 *const                          EncodeMessagePtr);
static uint32
Pkcs1_ReadOutputDecryptOaepVerify(const Pkcs1_RsaOaepDecryptType *const DecryptParaPtr,
                                  uint8 *const MessagePtr, uint32 *const MByteSizePtr,
                                  uint8 *const EncodeMessagePtr, const uint8 *const LHashPtr);

static uint32 Pkcs1_StartCalculateSignatureSp1(const Pkcs1_RsaPrikeyType *const PrikeyPtr,
                                               const uint32 *const              MPtr);
static uint32 Pkcs1_ReadOutputSignatureSp1(uint32 *const SPtr, const uint32 NByteSize);
static uint32 Pkcs1_StartCalculateVerificationVp1(const Pkcs1_RsaPubkeyType *const PubkeyPtr,
                                                  const uint32 *const              SPtr);
static uint32 Pkcs1_ReadOutputVerificationVp1(uint32 *const MPtr, const uint32 NByteSize);
static uint32 Pkcs1_StartCalculateEncryptionEp(const Pkcs1_RsaPubkeyType *const PubkeyPtr,
                                               const uint32 *const              MPtr);
static uint32 Pkcs1_ReadOutputEncryptionEp(uint32 *const CPtr, const uint32 NByteSize);
static uint32 Pkcs1_StartCalculateDecryptDp(const Pkcs1_RsaPrikeyType *const PrikeyPtr,
                                            const uint32 *const              CPtr);
static uint32 Pkcs1_ReadOutputDecryptDp(uint32 *const MPtr, const uint32 NByteSize);

/** @} end of group Pkcs1_Private_FunctionDeclaration */

/** @defgroup Pkcs1_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      Check hash mode for Pkcs1 hash operation.
 *
 * @param[in]  HashMode: The HASH function work mode.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 */
static uint32 Pkcs1_CheckHashMode(const Crypto_HashModeType HashMode)
{
    uint32 Res = PKCS1_SUCCESS;

    /* Check Hash mode */
    switch (HashMode)
    {
        case CRYPTO_MODE_SHA2_256:
        case CRYPTO_MODE_SHA2_256_NONE:
        case CRYPTO_MODE_SHA2_384:
        case CRYPTO_MODE_SHA2_384_NONE:
        case CRYPTO_MODE_SHA2_512:
        case CRYPTO_MODE_SHA2_512_NONE:
            break;
        default:
            Res = PKCS1_ERR_HASH;
            break;
    }

    return Res;
}

/**
 * @brief      Check PKC RSA modulus N size.
 *
 * @param[in]  NByteSize: The bytes size of modulus N.
 *
 * @return     boolean: Check status.
 * @retval     TRUE: The size of modulus N is valid.
 * @retval     FALSE: The size of modulus N is invalid.
 */
static boolean Pkcs1_CheckRsaNValid(const uint32 NByteSize)
{
    boolean Status;

    if ((CRYPTO_RSA_2048_BYTE_SIZE == NByteSize) || (CRYPTO_RSA_3072_BYTE_SIZE == NByteSize) ||
        (CRYPTO_RSA_4096_BYTE_SIZE == NByteSize))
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
 * @brief      Check PKC RSA modulus N size.
 *
 * @param[in]  HashMode: The input HASH mode type.
 * @param[out] HashIdPtr: The output Hash identifier in DER format.
 * @param[in]  HashIdSize: The bytes size of Hash identifier.
 *
 * @return     boolean: None.
 */
static void Pkcs1_EncodeEmsaV1p5GetHashId(const Crypto_HashModeType HashMode,
                                          uint8 *const HashIdPtr, const uint32 HashIdSize)
{
    const uint8 *HashIdTmp;

    /* SHA256 identifier in DER format */
    const uint8 Pkcs1_Sha256Id[PKCS1_SHA2_ID_BYTE_SIZE] = {
        0x30U, 0x31U, 0x30U, 0x0DU, 0x06U, 0x09U, 0x60U, 0x86U, 0x48U, 0x01U,
        0x65U, 0x03U, 0x04U, 0x02U, 0x01U, 0x05U, 0x00U, 0x04U, 0x20U};

    /* SHA384 identifier in DER format */
    const uint8 Pkcs1_Sha384Id[PKCS1_SHA2_ID_BYTE_SIZE] = {
        0x30U, 0x41U, 0x30U, 0x0DU, 0x06U, 0x09U, 0x60U, 0x86U, 0x48U, 0x01U,
        0x65U, 0x03U, 0x04U, 0x02U, 0x02U, 0x05U, 0x00U, 0x04U, 0x30U};

    /* SHA512 identifier in DER format */
    const uint8 Pkcs1_Sha512Id[PKCS1_SHA2_ID_BYTE_SIZE] = {
        0x30U, 0x51U, 0x30U, 0x0DU, 0x06U, 0x09U, 0x60U, 0x86U, 0x48U, 0x01U,
        0x65U, 0x03U, 0x04U, 0x02U, 0x03U, 0x05U, 0x00U, 0x04U, 0x40U};

    /* Check input parameters */
    if ((NULL_PTR != HashIdPtr) && (0U != HashIdSize))
    {
        /* Check HashMode and get hash digest size */
        switch (HashMode)
        {
            case CRYPTO_MODE_SHA2_256:
            case CRYPTO_MODE_SHA2_256_NONE:
                HashIdTmp = Pkcs1_Sha256Id;
                break;
            case CRYPTO_MODE_SHA2_384:
            case CRYPTO_MODE_SHA2_384_NONE:
                HashIdTmp = Pkcs1_Sha384Id;
                break;
            case CRYPTO_MODE_SHA2_512:
            case CRYPTO_MODE_SHA2_512_NONE:
                HashIdTmp = Pkcs1_Sha512Id;
                break;
            default:
                HashIdTmp = Pkcs1_Sha256Id;
                break;
        }

        Crypto_CpyMem(HashIdPtr, HashIdTmp, HashIdSize);
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      EMSA-PKCS1-v1_5-ENCODE(M, emLen), PKCS1 encoding method.
 *
 * @param[in]  HashMode: The input HASH mode type.
 * @param[in]  MessagePtr: The input plaintext message (M).
 * @param[in]  MByteSize: The bytes size of input plaintext message.
 * @param[out] EmessagePtr: The output encoding message.
 * @param[in]  EmByteSize: The bytes size of encoding message (emLen).
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 */
static uint32 Pkcs1_EncodeEmsaV1P5(const Crypto_HashModeType HashMode,
                                   const uint8 *const MessagePtr, const uint32 MByteSize,
                                   uint8 *const EmessagePtr, const uint32 EmByteSize)
{
    uint32                  Res;
    Common_ResultStatusType Status;
    uint8                   HashId[PKCS1_SHA2_ID_BYTE_SIZE] = {0};
    uint8                  *PaddingStringPtr;
    uint32                  TempHashByteSize;
    uint32                  TByteSize;
    uint32                  PsByteSize;
    uint32                  Index;
    uint32                  HashIdSize;

    /* Check input parameters */
    if ((NULL_PTR == EmessagePtr) || (0U == MByteSize) || (PKCS1_RSA_MIN_BYTE_SIZE > EmByteSize) ||
        (PKCS1_RSA_MAX_BYTE_SIZE < EmByteSize))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check HashMode and get hash digest size */
        Res = Pkcs1_CheckHashMode(HashMode);
        if (PKCS1_SUCCESS == Res)
        {
            HashIdSize = (uint32)PKCS1_SHA2_ID_BYTE_SIZE;
            TempHashByteSize = Crypto_GetHashDigestSize(HashMode);
            Pkcs1_EncodeEmsaV1p5GetHashId(HashMode, HashId, HashIdSize);

            /* Step 1: Calculate hash H of message M, H = Hash(M) */
            if ((CRYPTO_MODE_SHA2_256_NONE == HashMode) ||
                (CRYPTO_MODE_SHA2_384_NONE == HashMode) || (CRYPTO_MODE_SHA2_512_NONE == HashMode))
            {
                Crypto_CpyMem(&(EmessagePtr[EmByteSize - TempHashByteSize]), MessagePtr, MByteSize);
            }
            else
            {
                Status = Crypto_GenerateHash(HashMode, MessagePtr, MByteSize,
                                             &(EmessagePtr[EmByteSize - TempHashByteSize]));
                if (COMMON_SUCC != Status)
                {
                    Crypto_SetMem(EmessagePtr, 0U, EmByteSize);
                    Res = PKCS1_ERR_HASH;
                }
                else
                {
                    /* do nothing */
                }
            }

            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2: T = HashId || hash(m), HashId is DER format */
                TByteSize = PKCS1_SHA2_ID_BYTE_SIZE + TempHashByteSize;
                PsByteSize = (EmByteSize - TByteSize) - PKCS1_V1P5_ENCODE_PS_OFFSET - 1U;
                Crypto_CpyMem(&(EmessagePtr[PsByteSize + PKCS1_V1P5_ENCODE_PS_OFFSET + 1U]), HashId,
                              HashIdSize);

                /* Step 3: Check if emLen < tLen + 11, output intended encoded message error and
                stop. */
                /* Since the range of EmByteSize(emLen) is PKCS1_RSA_MIN_BYTE_SIZE to
                PKCS1_RSA_MAX_BYTE_SIZE, this constraint is always satisfied and no further checking
                is required. */

                /* Step 4: Generate PS, size(emLen - tLen - 3), value(0xFF) */
                PaddingStringPtr = &EmessagePtr[CRYPTO_OFFSET_2];
                for (Index = 0U; Index < PsByteSize; Index++)
                {
                    PaddingStringPtr[Index] = PKCS1_V1P5_ENCODE_PS_VALUE;
                }

                /* Step 5: Encoded message EM: EM = 0x00 || 0x01 || PS || 0x00 || T */
                EmessagePtr[0U] = 0x00U;
                EmessagePtr[1U] = 0x01U;

                EmessagePtr[PsByteSize + CRYPTO_OFFSET_2] = 0x00U;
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

    return Res;
}

/**
 * @brief      Check the parameters for PSS verify and encode operation.
 *
 * @param[in]  HashMode: The HASH function work mode.
 * @param[in]  MByteSize: Size in bytes of input plaintext message.
 * @param[in]  EmessagePtr: The input encoded message.
 * @param[in]  EmByteSize: Size in bytes of encoded message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 */
static uint32 Pkcs1_CheckParaEmsaPss(const Crypto_HashModeType HashMode, const uint32 MByteSize,
                                     const uint8 *const EmessagePtr, const uint32 EmByteSize)
{
    uint32 Res;

    /* Check input parameters */
    if ((NULL_PTR == EmessagePtr) || (0U == MByteSize) || (PKCS1_RSA_MIN_BYTE_SIZE > EmByteSize) ||
        (PKCS1_RSA_MAX_BYTE_SIZE < EmByteSize))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        Res = Pkcs1_CheckHashMode(HashMode);
    }

    return Res;
}

/**
 * @brief      EMSA-PSS-ENCODE(M, emLen), PKCS1 PSS encoding method sub function.
 *
 * @param[in]  SignParaPtr: The Pkcs1 RSA PSS signature parameters.
 * @param[out] EmessagePtr: The output encoded message.
 * @param[in]  EmByteSize: Size in bytes of encoded message (emLen).
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 */
static uint32 Pkcs1_EncodeEmsaPssSub(const Pkcs1_RsaPssSignType *const SignParaPtr,
                                     uint8 *const EmessagePtr, const uint32 EmByteSize)
{
    uint32                  Res = PKCS1_SUCCESS;
    Common_ResultStatusType Status;
    uint8                  *EmPtr;
    uint8                   EmPadding[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint8                   HashTmp[PKCS1_RSA_MAX_DIGEST_BYTE_SIZE] = {0};
    uint8                   DbMask[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32                  Index;
    uint32                  TempHashByteSize;
    uint32                  PsByteSize;
    uint32                  DbByteSize;
    Pkcs1_Mgf1Type          Mfg1Config;
    Crypto_HashModeType     TempHashMode;

    /* Check input parameters */
    TempHashByteSize = Crypto_GetHashDigestSize(SignParaPtr->HashMode);
    PsByteSize =
        EmByteSize - TempHashByteSize - SignParaPtr->SaltByteSize - PKCS1_PSS_ENCODE_LIMIT_SIZE;
    EmPtr = &EmessagePtr[PsByteSize + 1U];
    DbByteSize = EmByteSize - TempHashByteSize - 1U;

    /* Step 4: Generate M' = (0x)00 00 00 00 00 00 00 00 || mHash || salt */
    Crypto_CpyMem(&(EmPadding[PKCS1_PSS_PADDING_VALUE0_SIZE]),
                  &(EmessagePtr[EmByteSize - TempHashByteSize]), TempHashByteSize);
    Crypto_CpyMem(&(EmPadding[PKCS1_PSS_PADDING_VALUE0_SIZE + TempHashByteSize]), EmPtr,
                  SignParaPtr->SaltByteSize);

    /* Step 5: Calculate hash H of M', H = Hash(M') */
    TempHashMode = Crypto_GetHashNormalMode(SignParaPtr->HashMode);
    Status = Crypto_GenerateHash(
        TempHashMode, EmPadding,
        TempHashByteSize + SignParaPtr->SaltByteSize + PKCS1_PSS_PADDING_VALUE0_SIZE, HashTmp);
    if (COMMON_SUCC != Status)
    {
        Crypto_SetMem(EmessagePtr, 0U, EmByteSize);
        Res = PKCS1_ERR_HASH;
    }
    else
    {
        Crypto_CpyMem(&(EmessagePtr[DbByteSize]), HashTmp, TempHashByteSize);

        /* Step 6: Generate PS consisting emLen - sLen - hLen - 2 zero octets */
        EmPtr = EmessagePtr;
        Crypto_SetMem(EmessagePtr, 0U, PsByteSize);

        /* Step 7: Generate DB = PS || 0x01 || salt */
        EmPtr[PsByteSize] = 0x01U;

        /* Step 8: Calculate dbMask = MGF(H, emLen - hLen - 1) */
        Mfg1Config.SeedPtr = &(EmessagePtr[DbByteSize]);
        Mfg1Config.SeedByteSize = TempHashByteSize;
        Mfg1Config.HashByteSize = TempHashByteSize;
        Status = Pkcs1_Mgf1(DbMask, DbByteSize, &Mfg1Config, TempHashMode);
        if (COMMON_SUCC != Status)
        {
            Res = PKCS1_ERR_MGF1;
        }
        else
        {
            /* Step 9: maskedDB = DB xor dbMask. */
            for (Index = 0U; Index < DbByteSize; Index++)
            {
                EmessagePtr[Index] = EmessagePtr[Index] ^ DbMask[Index];
            }

            /*
             * Step 10: EM = maskedDB || H || 0xbc
             * fixed bits: the first bit is 0 and the last eight bits is 0xbc.
             */
            EmessagePtr[0U] &= (uint8)PKCS1_PSS_ENCODING_FIRST_BIT_SET_MASK;
            EmessagePtr[EmByteSize - 1U] = PKCS1_PSS_ENCODING_LAST_BYTE_VALUE;
        }
    }

    return Res;
}

/**
 * @brief      EMSA-PSS-ENCODE(M, emLen), PKCS1 PSS encoding method.
 *
 * @param[in]  SignParaPtr: The Pkcs1 RSA PSS signature parameters.
 * @param[in]  MessagePtr: The input plaintext message (M).
 * @param[in]  MByteSize: Size in bytes of input plaintext message.
 * @param[out] EmessagePtr: The output encoded message.
 * @param[in]  EmByteSize: Size in bytes of encoded message (emLen).
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_TRNG: The trng error.
 * @retval    PKCS1_ERR_ENCODING: RSA encoding error.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 */
static uint32 Pkcs1_EncodeEmsaPss(const Pkcs1_RsaPssSignType *const SignParaPtr,
                                  const uint8 *const MessagePtr, const uint32 MByteSize,
                                  uint8 *const EmessagePtr, const uint32 EmByteSize)
{
    uint32                  Res;
    Common_ResultStatusType Status;
    uint8                  *EmPtr;
    uint32                  TempHashByteSize;
    uint32                  PsByteSize;
    Crypto_HashModeType     TempHashMode;

    if ((NULL_PTR == SignParaPtr) || (PKCS1_RSA_MAX_BYTE_SIZE < SignParaPtr->SaltByteSize))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check input parameters */
        TempHashMode = SignParaPtr->HashMode;
        Res = Pkcs1_CheckParaEmsaPss(TempHashMode, MByteSize, EmessagePtr, EmByteSize);
        if (PKCS1_SUCCESS == Res)
        {
            TempHashByteSize = Crypto_GetHashDigestSize(TempHashMode);
            EmPtr = &(EmessagePtr[EmByteSize - TempHashByteSize]);

            /* Step 1: Calculate hash mHash of MessagePtr, mHash = Hash(MessagePtr) */
            if ((CRYPTO_MODE_SHA2_256_NONE == TempHashMode) ||
                (CRYPTO_MODE_SHA2_384_NONE == TempHashMode) ||
                (CRYPTO_MODE_SHA2_512_NONE == TempHashMode))
            {
                Crypto_CpyMem(EmPtr, MessagePtr, MByteSize);
            }
            else
            {
                /* Step 1: Calculate hash H of message M, H = Hash(M) */
                Status = Crypto_GenerateHash(TempHashMode, MessagePtr, MByteSize, EmPtr);
                if (COMMON_SUCC != Status)
                {
                    Crypto_SetMem(EmessagePtr, 0U, EmByteSize);
                    Res = PKCS1_ERR_HASH;
                }
                else
                {
                    /* do nothing */
                }
            }

            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2: Check if emLen < hLen + sLen + 2 */
                if (EmByteSize <
                    (TempHashByteSize + SignParaPtr->SaltByteSize + PKCS1_PSS_ENCODE_LIMIT_SIZE))
                {
                    Crypto_SetMem(EmessagePtr, 0U, EmByteSize);
                    Res = PKCS1_ERR_ENCODING;
                }
                else
                {
                    /* Step 3: Generate a random salt of length sLen */
                    PsByteSize = EmByteSize - TempHashByteSize - SignParaPtr->SaltByteSize -
                                 PKCS1_PSS_ENCODE_LIMIT_SIZE;
                    EmPtr = &(EmessagePtr[PsByteSize + 1U]);
                    Status = Crypto_GetTrngRandom(EmPtr, SignParaPtr->SaltByteSize);
                    if (COMMON_SUCC != Status)
                    {
                        Crypto_SetMem(EmessagePtr, 0U, EmByteSize);
                        Res = PKCS1_ERR_TRNG;
                    }
                    else
                    {
                        /* Step 4-10: Encode Emsa PSS */
                        Res = Pkcs1_EncodeEmsaPssSub(SignParaPtr, EmessagePtr, EmByteSize);
                    }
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

    return Res;
}

/**
 * @brief      The sub function for PKCS1 PSS EMSA verify method.
 *
 * @param[in]  VerifyParaPtr: The Pkcs1 RSA PSS verify parameters.
 * @param[in]  EnMessagePtr: The encoding message parameters.
 * @param[in]  EmPaddingPtr: The padding of encode message.
 * @param[in]  HashByteSize: Size in bytes of HASH digest.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_MGF1: The mask generation error.
 * @retval    PKCS1_ERR_INVALID_SIGNATURE: The RSA signature is invalid.
 */
static uint32 Pkcs1_SubVerifyEmsaPss(const Pkcs1_RsaPssVerifyType *const     VerifyParaPtr,
                                     const Pkcs1_RsaEncodeMessageType *const EnMessageParaPtr,
                                     uint8 *const EmPaddingPtr, const uint32 HashByteSize)
{
    uint32                  Res = PKCS1_SUCCESS;
    Common_ResultStatusType Status;
    uint8                   HashTmp[PKCS1_RSA_MAX_DIGEST_BYTE_SIZE] = {0};
    uint8                   DbMask[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32                  EmPaddingByteSize;
    uint32                  DbByteSize;
    uint32                  PsByteSize;
    uint32                  Index;
    sint32                  CmpRes;
    Pkcs1_Mgf1Type          Mfg1Config;
    Crypto_HashModeType     TempHashMode;

    if ((NULL_PTR == VerifyParaPtr) || (NULL_PTR == EnMessageParaPtr) ||
        (NULL_PTR == EmPaddingPtr) || (PKCS1_RSA_MIN_BYTE_SIZE > EnMessageParaPtr->EmByteSize) ||
        (PKCS1_RSA_MAX_BYTE_SIZE < EnMessageParaPtr->EmByteSize) ||
        (PKCS1_RSA_MAX_DIGEST_BYTE_SIZE < HashByteSize) ||
        (PKCS1_RSA_MAX_BYTE_SIZE < VerifyParaPtr->SaltByteSize))

    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Step 4: Get maskedDB and H */
        DbByteSize = EnMessageParaPtr->EmByteSize - HashByteSize - 1U;

        /* Step 5: Calculate dbMask = MGF(H, emLen - hLen - 1) */
        Mfg1Config.SeedPtr = &(EnMessageParaPtr->EmessagePtr[DbByteSize]);
        Mfg1Config.SeedByteSize = HashByteSize;
        Mfg1Config.HashByteSize = HashByteSize;

        TempHashMode = Crypto_GetHashNormalMode(VerifyParaPtr->HashMode);
        Status = Pkcs1_Mgf1(DbMask, DbByteSize, &Mfg1Config, TempHashMode);
        if (COMMON_SUCC != Status)
        {
            Res = PKCS1_ERR_MGF1;
        }
        else
        {
            /* Step 6: maskedDB = DB xor dbMask. */
            for (Index = 0U; Index < DbByteSize; Index++)
            {
                EnMessageParaPtr->EmessagePtr[Index] =
                    EnMessageParaPtr->EmessagePtr[Index] ^ DbMask[Index];
            }

            /* Step 7:  Set the leftmost bits of DB to zero */
            EnMessageParaPtr->EmessagePtr[0] &= (uint8)PKCS1_PSS_ENCODING_FIRST_BIT_SET_MASK;
            PsByteSize = DbByteSize - VerifyParaPtr->SaltByteSize - 1U;

            /*
             * Step 8: Check if the emLen - hLen - sLen - 2 leftmost octets of
             *         DB are not zero.
             */
            for (Index = 0U; Index < PsByteSize; Index++)
            {
                if (0U != (uint32)(EnMessageParaPtr->EmessagePtr[Index]))
                {
                    Crypto_SetMem(EnMessageParaPtr->EmessagePtr, 0U, EnMessageParaPtr->EmByteSize);
                    Res = PKCS1_ERR_INVALID_SIGNATURE;
                }
                else
                {
                    /* do nothing */
                }
            }

            /*
             * Step 9: Check if the octet at position emLen - hLen - sLen - 1 does
             *         not have value 0x01
             */
            if (0x01U != (uint32)(EnMessageParaPtr->EmessagePtr[PsByteSize]))
            {
                Crypto_SetMem(EnMessageParaPtr->EmessagePtr, 0U, EnMessageParaPtr->EmByteSize);
                Res = PKCS1_ERR_INVALID_SIGNATURE;
            }
            else
            {
                /* do nothing */
            }

            if (PKCS1_SUCCESS == Res)
            {
                /* Step 10: Let salt be the last sLen octets of DB */
                EmPaddingByteSize =
                    HashByteSize + VerifyParaPtr->SaltByteSize + PKCS1_PSS_PADDING_VALUE0_SIZE;
                Crypto_CpyMem(&(EmPaddingPtr[HashByteSize + PKCS1_PSS_PADDING_VALUE0_SIZE]),
                              &((EnMessageParaPtr->EmessagePtr)[PsByteSize + 1U]),
                              VerifyParaPtr->SaltByteSize);

                /* Step 11:  Calculate H' = Hash(M') */
                Status =
                    Crypto_GenerateHash(TempHashMode, EmPaddingPtr, EmPaddingByteSize, HashTmp);
                if (COMMON_SUCC != Status)
                {
                    Crypto_SetMem(EnMessageParaPtr->EmessagePtr, 0U, EnMessageParaPtr->EmByteSize);
                    Res = PKCS1_ERR_HASH;
                }
                else
                {
                    /* Step 12: Check if H = H' */
                    Crypto_CpyMem(EmPaddingPtr, &((EnMessageParaPtr->EmessagePtr)[DbByteSize]),
                                  HashByteSize);
                    CmpRes = Crypto_CmpOctetString(HashTmp, EmPaddingPtr, HashByteSize);
                    if (0 != CmpRes)
                    {
                        Crypto_SetMem(EnMessageParaPtr->EmessagePtr, 0U,
                                      EnMessageParaPtr->EmByteSize);
                        Res = PKCS1_ERR_INVALID_SIGNATURE;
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

            Crypto_SetMem(EmPaddingPtr, 0U, PKCS1_RSA_MAX_BYTE_SIZE);
        }
    }

    return Res;
}

/**
 * @brief      EMSA-PSS-VERIFY(M, EM, emLen), PKCS1 PSS verify method.
 *
 * @param[in]  VerifyParaPtr: The Pkcs1 RSA PSS verify parameters.
 * @param[in]  MessagePtr: The input message (M) is plaintext message or hash value.
 *                        - PKCS1_MODE_SHA2_256/384/512: The input message is plaintext message.
 *                        - PKCS1_MODE_NONE_SHA2_256/384/512: The input message is hash value.
 * @param[in]  MByteSize: Size in bytes of input plaintext message or hash value.
 * @param[in]  EmessagePtr: The input encoded message.
 * @param[in]  EmByteSize: Size in bytes of encoded message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_MGF1: The mask generation error.
 * @retval    PKCS1_ERR_INVALID_SIGNATURE: The RSA signature is invalid.
 */
static uint32 Pkcs1_VerifyEmsaPss(const Pkcs1_RsaPssVerifyType *const VerifyParaPtr,
                                  const uint8 *const MessagePtr, const uint32 MByteSize,
                                  uint8 *const EmessagePtr, const uint32 EmByteSize)
{
    uint32                     Res;
    Common_ResultStatusType    Status = COMMON_SUCC;
    uint8                      EmPadding[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32                     TempHashByteSize;
    Pkcs1_RsaEncodeMessageType EnMessage;
    Crypto_HashModeType        TempHashMode;

    if ((NULL_PTR == VerifyParaPtr) || (PKCS1_RSA_MAX_BYTE_SIZE < VerifyParaPtr->SaltByteSize))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check input parameters */
        TempHashMode = VerifyParaPtr->HashMode;
        Res = Pkcs1_CheckParaEmsaPss(TempHashMode, MByteSize, EmessagePtr, EmByteSize);
        if (PKCS1_SUCCESS == Res)
        {
            TempHashByteSize = Crypto_GetHashDigestSize(TempHashMode);

            /* Step 1: Calculate hash mHash of MessagePtr, mHash = Hash(MessagePtr) */
            if ((CRYPTO_MODE_SHA2_256_NONE == TempHashMode) ||
                (CRYPTO_MODE_SHA2_384_NONE == TempHashMode) ||
                (CRYPTO_MODE_SHA2_512_NONE == TempHashMode))
            {
                Crypto_CpyMem(&(EmPadding[PKCS1_PSS_PADDING_VALUE0_SIZE]), MessagePtr, MByteSize);
            }
            else
            {
                Status = Crypto_GenerateHash(TempHashMode, MessagePtr, MByteSize,
                                             &(EmPadding[PKCS1_PSS_PADDING_VALUE0_SIZE]));
            }

            if (COMMON_SUCC != Status)
            {
                Res = PKCS1_ERR_HASH;
            }
            else
            {
                /* Step 2: Check if emLen < hLen + sLen + 2 */
                if (EmByteSize <
                    (TempHashByteSize + VerifyParaPtr->SaltByteSize + PKCS1_PSS_ENCODE_LIMIT_SIZE))
                {
                    Res = PKCS1_ERR_INVALID_SIGNATURE;
                }
                else
                {
                    /* Step 3: Check fixed bits: the first bit is 0 and the last eight bit is 0xbc*/
                    if ((PKCS1_PSS_ENCODING_LAST_BYTE_VALUE !=
                         (uint32)(EmessagePtr[EmByteSize - 1U])) ||
                        ((EmessagePtr[0] & (uint8)(~PKCS1_PSS_ENCODING_FIRST_BIT_SET_MASK)) != 0U))
                    {
                        Res = PKCS1_ERR_INVALID_SIGNATURE;
                    }
                    else
                    {
                        EnMessage.EmessagePtr = EmessagePtr;
                        EnMessage.EmByteSize = EmByteSize;

                        Res = Pkcs1_SubVerifyEmsaPss(VerifyParaPtr, &EnMessage, EmPadding,
                                                     TempHashByteSize);
                    }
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
 * @brief      Mask Generation Function corresponding to PKCS #1 V2.2.
 *
 * @param[out] MaskPtr: The output mask value (T).
 * @param[in]  MaskByteSize: The size in bytes of mask.
 * @param[in]  Mfg1ParaPtr: The input Mgf1 parameters.
 * @param[in]  HashMode: The input hash mode type.
 *
 * @return    Common_ResultStatusType.
 * @retval    COMMON_SUCC: The MGF1 operation success.
 * @retval    COMMON_ERR: The MGF1 operation failed.
 */
static Common_ResultStatusType Pkcs1_Mgf1(uint8 *const MaskPtr, const uint32 MaskByteSize,
                                          const Pkcs1_Mgf1Type *const Mfg1ParaPtr,
                                          const Crypto_HashModeType   HashMode)
{
    Common_ResultStatusType Status = COMMON_SUCC;
    uint32                  Index = 0U;
    uint32                  OutByteSize = 0U;
    uint8                   Cnt[PKCS1_MFG_CNT_SIZE];
    uint8                   Buf[PKCS1_RSA_MAX_DIGEST_BYTE_SIZE] = {0};
    uint8                   Message[PKCS1_RSA_MAX_BYTE_SIZE] = {0};

    if ((NULL_PTR == MaskPtr) || (NULL_PTR == Mfg1ParaPtr) || (NULL_PTR == Mfg1ParaPtr->SeedPtr) ||
        (PKCS1_RSA_MAX_BYTE_SIZE < MaskByteSize) ||
        (PKCS1_RSA_MAX_BYTE_SIZE < Mfg1ParaPtr->SeedByteSize) ||
        (PKCS1_RSA_MAX_DIGEST_BYTE_SIZE < Mfg1ParaPtr->HashByteSize))
    {
        Status = COMMON_ERR;
    }
    else
    {
        Crypto_CpyMem(Message, Mfg1ParaPtr->SeedPtr, Mfg1ParaPtr->SeedByteSize);

        while (OutByteSize < MaskByteSize)
        {
            /* Step 1: D = I2BS(counter, 4) */
            Cnt[CRYPTO_OFFSET_0] = (uint8)(Index >> CRYPTO_RIGHT_SHIFT_24_BIT);
            Cnt[CRYPTO_OFFSET_1] =
                (uint8)((Index >> CRYPTO_RIGHT_SHIFT_16_BIT) & CRYPTO_MASK_VALUE_FF);
            Cnt[CRYPTO_OFFSET_2] =
                (uint8)((Index >> CRYPTO_RIGHT_SHIFT_8_BIT) & CRYPTO_MASK_VALUE_FF);
            Cnt[CRYPTO_OFFSET_3] = (uint8)(Index & CRYPTO_MASK_VALUE_FF);

            /* Step 2: T = T || hash(mgfSeed || D) */
            Crypto_CpyMem(&(Message[Mfg1ParaPtr->SeedByteSize]), Cnt, PKCS1_MFG_CNT_SIZE);

            if ((OutByteSize + Mfg1ParaPtr->HashByteSize) <= MaskByteSize)
            {
                Status = Crypto_GenerateHash(HashMode, Message,
                                             Mfg1ParaPtr->SeedByteSize + PKCS1_MFG_CNT_SIZE,
                                             &(MaskPtr[OutByteSize]));
                if (COMMON_SUCC == Status)
                {
                    OutByteSize += Mfg1ParaPtr->HashByteSize;
                }
                else
                {
                    /* do nothing */
                }
            }
            else
            {
                Status = Crypto_GenerateHash(HashMode, Message,
                                             Mfg1ParaPtr->SeedByteSize + PKCS1_MFG_CNT_SIZE, Buf);
                if (COMMON_SUCC == Status)
                {
                    Crypto_CpyMem(&(MaskPtr[OutByteSize]), Buf, MaskByteSize - OutByteSize);
                    OutByteSize = MaskByteSize;
                }
                else
                {
                    /* do nothing */
                }
            }

            if (COMMON_SUCC != Status)
            {
                break;
            }
            else
            {
                Index = Index + 1U;
            }
        }
    }

    return Status;
}

/**
 * @brief      Check the parameters for OAEP encrypt operation.
 *
 * @param[in]  EncryptParaPtr: The PKCS1 RSA OAEP encrypt parameters.
 * @param[in]  MessagePtr: The input plaintext message (M).
 * @param[in]  MByteSize: Size in bytes of input plaintext message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 */
static uint32 Pkcs1_CheckParaEncryptOaep(const Pkcs1_RsaOaepEncryptType *const EncryptParaPtr,
                                         const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32  Res = PKCS1_SUCCESS;
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == EncryptParaPtr) || (NULL_PTR == EncryptParaPtr->PubkeyPtr) ||
        (NULL_PTR == EncryptParaPtr->PubkeyPtr->NPtr) ||
        (NULL_PTR == EncryptParaPtr->PubkeyPtr->EPtr) ||
        (0U == EncryptParaPtr->PubkeyPtr->EByteSize))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(EncryptParaPtr->PubkeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if ((NULL_PTR == MessagePtr) || (0U == MByteSize))
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Check hash mode */
                switch (EncryptParaPtr->HashMode)
                {
                    case CRYPTO_MODE_SHA2_256:
                    case CRYPTO_MODE_SHA2_384:
                    case CRYPTO_MODE_SHA2_512:
                        break;
                    default:
                        Res = PKCS1_ERR_HASH;
                        break;
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      Check the parameters for OAEP decrypt operation.
 *
 * @param[in]  DecryptParaPtr: The PKCS1 RSA OAEP decrypt parameters.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 */
static uint32 Pkcs1_CheckParaDecryptOaep(const Pkcs1_RsaOaepDecryptType *const DecryptParaPtr)
{
    uint32  Res = PKCS1_SUCCESS;
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == DecryptParaPtr) || (NULL_PTR == DecryptParaPtr->PrikeyPtr))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(DecryptParaPtr->PrikeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check hash mode */
            switch (DecryptParaPtr->HashMode)
            {
                case CRYPTO_MODE_SHA2_256:
                case CRYPTO_MODE_SHA2_384:
                case CRYPTO_MODE_SHA2_512:
                    break;
                default:
                    Res = PKCS1_ERR_HASH;
                    break;
            }
        }
    }

    return Res;
}

/**
 * @brief      Generate the hash digest for OAEP label.
 *
 * @param[in]  HashMode: The HASH mode type.
 * @param[out] LHashPtr: The output HASH digest for label.
 * @param[in]  labelPtr: The input label (L).
 * @param[in]  LByteSize: Size in bytes of input label.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCC: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 */
static uint32 Pkcs1_GenerateLabelHash(const Crypto_HashModeType HashMode, uint8 *const LHashPtr,
                                      const uint8 *const LabelPtr, const uint32 LByteSize)
{
    uint32                  Res = PKCS1_SUCCESS;
    Common_ResultStatusType Status;

    /* The corresponding hash value for empty string in Sha256 */
    const uint8 Pkcs1_Sha256Empty_BigEndian[CRYPTO_SHA256_DIGEST_BYTE_SIZE] = {
        0xE3U, 0xB0U, 0xC4U, 0x42U, 0x98U, 0xFCU, 0x1CU, 0x14U, 0x9AU, 0xFBU, 0xF4U,
        0xC8U, 0x99U, 0x6FU, 0xB9U, 0x24U, 0x27U, 0xAEU, 0x41U, 0xE4U, 0x64U, 0x9BU,
        0x93U, 0x4CU, 0xA4U, 0x95U, 0x99U, 0x1BU, 0x78U, 0x52U, 0xB8U, 0x55U};

    /* The corresponding hash value for empty string in Sha384 */
    const uint8 Pkcs1_Sha384Empty_BigEndian[CRYPTO_SHA384_DIGEST_BYTE_SIZE] = {
        0x38U, 0xB0U, 0x60U, 0xA7U, 0x51U, 0xACU, 0x96U, 0x38U, 0x4CU, 0xD9U, 0x32U, 0x7EU,
        0xB1U, 0xB1U, 0xE3U, 0x6AU, 0x21U, 0xFDU, 0xB7U, 0x11U, 0x14U, 0xBEU, 0x07U, 0x43U,
        0x4CU, 0x0CU, 0xC7U, 0xBFU, 0x63U, 0xF6U, 0xE1U, 0xDAU, 0x27U, 0x4EU, 0xDEU, 0xBFU,
        0xE7U, 0x6FU, 0x65U, 0xFBU, 0xD5U, 0x1AU, 0xD2U, 0xF1U, 0x48U, 0x98U, 0xB9U, 0x5BU};

    /* The corresponding hash value for empty string in Sha512 */
    const uint8 Pkcs1_Sha512Empty_BigEndian[CRYPTO_SHA512_DIGEST_BYTE_SIZE] = {
        0xCFU, 0x83U, 0xE1U, 0x35U, 0x7EU, 0xEFU, 0xB8U, 0xBDU, 0xF1U, 0x54U, 0x28U, 0x50U, 0xD6U,
        0x6DU, 0x80U, 0x07U, 0xD6U, 0x20U, 0xE4U, 0x05U, 0x0BU, 0x57U, 0x15U, 0xDCU, 0x83U, 0xF4U,
        0xA9U, 0x21U, 0xD3U, 0x6CU, 0xE9U, 0xCEU, 0x47U, 0xD0U, 0xD1U, 0x3CU, 0x5DU, 0x85U, 0xF2U,
        0xB0U, 0xFFU, 0x83U, 0x18U, 0xD2U, 0x87U, 0x7EU, 0xECU, 0x2FU, 0x63U, 0xB9U, 0x31U, 0xBDU,
        0x47U, 0x41U, 0x7AU, 0x81U, 0xA5U, 0x38U, 0x32U, 0x7AU, 0xF9U, 0x27U, 0xDAU, 0x3EU};

    if (NULL_PTR == LHashPtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        if (NULL_PTR == LabelPtr)
        {
            switch (HashMode)
            {
                case CRYPTO_MODE_SHA2_256:
                    Crypto_CpyMem(LHashPtr, Pkcs1_Sha256Empty_BigEndian,
                                  CRYPTO_SHA256_DIGEST_BYTE_SIZE);
                    break;
                case CRYPTO_MODE_SHA2_384:
                    Crypto_CpyMem(LHashPtr, Pkcs1_Sha384Empty_BigEndian,
                                  CRYPTO_SHA384_DIGEST_BYTE_SIZE);
                    break;
                case CRYPTO_MODE_SHA2_512:
                    Crypto_CpyMem(LHashPtr, Pkcs1_Sha512Empty_BigEndian,
                                  CRYPTO_SHA512_DIGEST_BYTE_SIZE);
                    break;
                default:
                    Res = PKCS1_ERR_INVALID_PARA;
                    break;
            }
        }
        else
        {
            Status = Crypto_GenerateHash(HashMode, LabelPtr, LByteSize, LHashPtr);
            if (COMMON_SUCC != Status)
            {
                Res = PKCS1_ERR_HASH;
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
 * @brief  Generate masked message for OAEP.
 *
 * @param[in]    HashMode: The input hash mode type.
 * @param[inout] EncodeMessagePtr: The input message and output encode message.
 * @param[in]    NByteSize: Size in bytes of public modulus.
 * @param[in]    HashByteSize: Size in bytes of HASH digest.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCC: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 */
static uint32 Pkcs1_GenerateMgf1Oaep(const Crypto_HashModeType HashMode,
                                     uint8 *const EncodeMessagePtr, const uint32 NByteSize,
                                     const uint32 HashByteSize)
{
    uint32                  Res = PKCS1_SUCCESS;
    Common_ResultStatusType Status;
    const uint8            *MaskedSeedPtr;
    uint8                  *SeedValuePtr;
    uint8                  *DbPtr;
    const uint8            *MaskedDbPtr;
    uint8                   DbMask[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint8                   SeedMask[PKCS1_RSA_MAX_DIGEST_BYTE_SIZE] = {0};
    uint32                  SeedMaskLen;
    uint32                  DbMaskLen;
    uint32                  Index;
    Pkcs1_Mgf1Type          Mfg1Config;
    Crypto_HashModeType     HashNormalMode;

    if (NULL_PTR == EncodeMessagePtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        MaskedSeedPtr = &(EncodeMessagePtr[1U]);
        MaskedDbPtr = &(EncodeMessagePtr[HashByteSize + 1U]);

        /* Step 3.c: seedMask = MGF(maskedDB, hLen) */
        SeedMaskLen = HashByteSize;
        DbMaskLen = NByteSize - HashByteSize - 1U;

        Mfg1Config.SeedPtr = MaskedDbPtr;
        Mfg1Config.SeedByteSize = DbMaskLen;
        Mfg1Config.HashByteSize = HashByteSize;

        HashNormalMode = Crypto_GetHashNormalMode(HashMode);
        Status = Pkcs1_Mgf1(SeedMask, SeedMaskLen, &Mfg1Config, HashNormalMode);
        if (COMMON_SUCC != Status)
        {
            Res = PKCS1_ERR_MGF1;
        }
        else
        {
            /* Step 3.d: seed = maskedSeed xor seedMask */
            SeedValuePtr = &(EncodeMessagePtr[1U]);
            for (Index = 0U; Index < SeedMaskLen; Index++)
            {
                SeedValuePtr[Index] = MaskedSeedPtr[Index] ^ SeedMask[Index];
            }

            /* Step 3.e: dbMask = MGF(seed, k - hLen - 1) */
            Mfg1Config.SeedPtr = SeedValuePtr;
            Mfg1Config.SeedByteSize = HashByteSize;
            Mfg1Config.HashByteSize = HashByteSize;
            Status = Pkcs1_Mgf1(DbMask, DbMaskLen, &Mfg1Config, HashNormalMode);
            if (COMMON_SUCC != Status)
            {
                Res = PKCS1_ERR_MGF1;
            }
            else
            {
                /* Step 3.f: DB = maskedDB xor dbMask */
                DbPtr = &(EncodeMessagePtr[HashByteSize + 1U]);
                for (Index = 0U; Index < DbMaskLen; Index++)
                {
                    DbPtr[Index] = MaskedDbPtr[Index] ^ DbMask[Index];
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      Get OAEP padding string byte size.
 *
 * @param[in]  DbPtr: The input data block array.
 * @param[in]  StartIndex: Padding start index of Db array.
 * @param[in]  PaddingStrMaxSize: The max padding string length.
 *
 * @return    uint32: The Padding string length.
 */
static uint32 Pkcs1_GetPaddingStringSizeOaep(const uint8 *const DbPtr, const uint32 StartIndex,
                                             const uint32 PaddingStrMaxSize)
{
    uint32 PaddingStrByteSize = 0U;
    uint32 Index;

    if (NULL_PTR == DbPtr)
    {
        PaddingStrByteSize = 0U;
    }
    else
    {
        /* Get Padding string size */
        for (Index = StartIndex; Index < (StartIndex + PaddingStrMaxSize); Index++)
        {
            if (0x0U == (uint32)(DbPtr[Index]))
            {
                PaddingStrByteSize = PaddingStrByteSize + 1U;
            }
            else
            {
                break;
            }
        }
    }

    return PaddingStrByteSize;
}

/**
 * @brief      Generate no zero trng.
 *
 * @param[out] BufferPtr: The output buffer for trng value.
 * @param[in]  MByteSize: Size in bytes of trng.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCC: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_TRNG: The trng is invalid.
 */
static uint32 Pkcs1_GenerateNoZeroTrng(uint8 *const BufferPtr, const uint32 ByteSize)
{
    uint32                  Res = PKCS1_SUCCESS;
    uint8                   RandomValue = 0U;
    uint32                  TryNum;
    uint32                  Index;
    Common_ResultStatusType Status;

    if (NULL_PTR == BufferPtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        for (Index = 0U; Index < ByteSize; Index++)
        {
            TryNum = 0U;
            while ((0U == (uint32)RandomValue) && (TryNum < PKCS1_RANDOM_TRY_MAX_NUM))
            {
                Status = Crypto_GetTrngRandom(&RandomValue, 1U);
                if (COMMON_SUCC != Status)
                {
                    Res = PKCS1_ERR_TRNG;
                    break;
                }
                else
                {
                    TryNum = TryNum + 1U;
                }
            }

            if (TryNum >= PKCS1_RANDOM_TRY_MAX_NUM)
            {
                Res = PKCS1_ERR_TRNG;
            }
            else
            {
                /* do nothing */
            }

            if (Res != PKCS1_SUCCESS)
            {
                break;
            }
            else
            {
                /* do nothing */
            }

            BufferPtr[Index] = RandomValue;
            RandomValue = 0U;
        }
    }
    return Res;
}

/**
 * @brief      Check RSA module operation status.
 *
 * @param[in]  None.
 *
 * @return     Crypto_StateType.
 * @retval     CRYPTO_STATUS_IDLE: RSA hardware is idle status.
 * @retval     CRYPTO_STATUS_PROCESSING: RSA hardware is processing status.
 * @retval     CRYPTO_STATUS_DONE: RSA hardware is done status.
 */
static Crypto_StateType Pkcs1_CheckStatusRsa(void)
{
    Common_FlagStatusType Status;
    Crypto_StateType      RsaStatus;

    Status = Pkc_GetIntStatus(PKC_INT_OPERATION_DONE);
    if (TRUE == (uint32)(Pkcs1_RsaJobInfo.ProcessingFlag))
    {
        if (COMMON_SET == Status)
        {
            RsaStatus = CRYPTO_STATUS_DONE;
        }
        else
        {
            RsaStatus = CRYPTO_STATUS_PROCESSING;
        }
    }
    else
    {
        RsaStatus = CRYPTO_STATUS_IDLE;
    }

    return RsaStatus;
}

/**
 * @brief      Generate OAEP encrypt message.
 *
 * @param[in]  EncryptParaPtr: The Pkcs1 RSA OAEP encrypt parameters.
 * @param[inout]  EncodeMessagePtr: The OAEP encode message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 *
 */
static uint32
Pkcs1_StartCalculateEncryptOaepGenerate(const Pkcs1_RsaOaepEncryptType *const EncryptParaPtr,
                                        uint8 *const                          EncodeMessagePtr)
{
    uint32                  Res;
    Common_ResultStatusType Status;
    uint8                  *SeedValuePtr;
    uint8                  *DbPtr;
    uint8                   DbMask[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint8                   SeedMask[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32                  TempHashByteSize;
    uint32                  DbMaskLen;
    uint32                  SeedMaskLen;
    uint32                  Index;
    uint32                  MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32                  NTempByteSize;
    Pkcs1_Mgf1Type          Mgf1Config;

    NTempByteSize = EncryptParaPtr->PubkeyPtr->NByteSize;
    TempHashByteSize = Crypto_GetHashDigestSize(EncryptParaPtr->HashMode);

    /* Step 2.e: dbMask = MGF(seed, NByteSize - hLen - 1). */
    SeedValuePtr = &(EncodeMessagePtr[1U]);
    DbPtr = &(EncodeMessagePtr[TempHashByteSize + 1U]);

    DbMaskLen = NTempByteSize - TempHashByteSize - 1U;
    Mgf1Config.SeedPtr = SeedValuePtr;
    Mgf1Config.SeedByteSize = TempHashByteSize;
    Mgf1Config.HashByteSize = TempHashByteSize;

    Status = Pkcs1_Mgf1(DbMask, DbMaskLen, &Mgf1Config, EncryptParaPtr->HashMode);
    if (COMMON_SUCC != Status)
    {
        Res = PKCS1_ERR_MGF1;
    }
    else
    {
        /* Step 2.f: maskedDB = DB xor dbMask. */
        for (Index = 0U; Index < DbMaskLen; Index++)
        {
            DbPtr[Index] = DbPtr[Index] ^ DbMask[Index];
        }

        /* Step 2.g: seedMask = MGF(maskedDB, hLen). */
        SeedMaskLen = TempHashByteSize;
        Mgf1Config.SeedPtr = DbPtr;
        Mgf1Config.SeedByteSize = DbMaskLen;
        Mgf1Config.HashByteSize = TempHashByteSize;
        Status = Pkcs1_Mgf1(SeedMask, SeedMaskLen, &Mgf1Config, EncryptParaPtr->HashMode);
        if (COMMON_SUCC != Status)
        {
            Res = PKCS1_ERR_MGF1;
        }
        else
        {
            /* Step 2.h: maskedSeed = seed xor seedMask.. */
            for (Index = 0U; Index < SeedMaskLen; Index++)
            {
                SeedValuePtr[Index] = SeedValuePtr[Index] ^ SeedMask[Index];
            }

            /* Step 2.i: EM = 0x00 || maskedSeed || maskedDB */
            *EncodeMessagePtr = 0x00U;

            /* Step 3.a: Convert MInt = OS2IP (EM) */
            Crypto_OctetString2Integer(MInt, EncodeMessagePtr, NTempByteSize);

            /* Step 3.b: CipherInt = RSAEP ((n, e), m) */
            Res = Pkcs1_StartCalculateEncryptionEp(EncryptParaPtr->PubkeyPtr, MInt);
        }
    }

    return Res;
}

/**
 * @brief      Verify OAEP ciphertext message, and output plaintext message.
 *
 * @param[in]  DecryptParaPtr: The Pkcs1 RSA OAEP decrypt parameters.
 * @param[out] MessagePtr: The output message (M) is plaintext message.
 * @param[inout] MByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                             plaintext message.
 *                             In output, the real size in bytes of plaintext message.
 * @param[inout] EncodeMessagePtr: The encode message.
 * @param[in]  LHashPtr: The input hash digest for Label.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 * @retval    PKCS1_ERR_DECRYPTION: The decryption error.
 *
 */
static uint32
Pkcs1_ReadOutputDecryptOaepVerify(const Pkcs1_RsaOaepDecryptType *const DecryptParaPtr,
                                  uint8 *const MessagePtr, uint32 *const MByteSizePtr,
                                  uint8 *const EncodeMessagePtr, const uint8 *const LHashPtr)
{
    uint32       Res;
    uint8 const *LHashDecodePtr;
    uint8 const *DbPtr;
    uint32       TempHashByteSize;
    uint32       PaddingStrByteSize;
    uint32       PaddingStrMaxSize;
    uint32       MessageByteSize;
    uint32       NTempByteSize;
    sint32       CmpRes;

    NTempByteSize = DecryptParaPtr->PrikeyPtr->NByteSize;
    TempHashByteSize = Crypto_GetHashDigestSize(DecryptParaPtr->HashMode);

    /* Step 3.c-3.f: Generate MGF1  */
    Res = Pkcs1_GenerateMgf1Oaep(DecryptParaPtr->HashMode, EncodeMessagePtr, NTempByteSize,
                                 TempHashByteSize);
    if (PKCS1_SUCCESS == Res)
    {
        /* Step 3.g: DB = LHash || PS || 0x01 || M, check LHash */
        LHashDecodePtr = &(EncodeMessagePtr[TempHashByteSize + 1U]);
        CmpRes = Crypto_CmpOctetString(LHashDecodePtr, LHashPtr, TempHashByteSize);
        if (0 != CmpRes)
        {
            Res = PKCS1_ERR_DECRYPTION;
        }
        else
        {
            /* Step 3.g: get Padding string size */
            DbPtr = &(EncodeMessagePtr[TempHashByteSize + 1U]);
            PaddingStrMaxSize =
                NTempByteSize - TempHashByteSize - TempHashByteSize - PKCS1_OAEP_MESSAGE_LIMIT_SIZE;
            PaddingStrByteSize =
                Pkcs1_GetPaddingStringSizeOaep(DbPtr, TempHashByteSize, PaddingStrMaxSize);

            /* Step 3.g: check 0x01 */
            if ((uint32)(DbPtr[TempHashByteSize + PaddingStrByteSize]) != 0x01U)
            {
                Res = PKCS1_ERR_DECRYPTION;
            }
            else
            {
                /* Step 4: Output the message M */
                MessageByteSize = NTempByteSize - TempHashByteSize - TempHashByteSize -
                                  PaddingStrByteSize - PKCS1_OAEP_MESSAGE_LIMIT_SIZE;
                if (*MByteSizePtr < MessageByteSize)
                {
                    Res = PKCS1_ERR_DECRYPTION;
                }
                else
                {
                    *MByteSizePtr = MessageByteSize;
                    Crypto_CpyMem(MessagePtr, &(DbPtr[TempHashByteSize + PaddingStrByteSize + 1U]),
                                  MessageByteSize);
                }
            }
        }
    }
    else
    {
        /* do nothing */
    }

    return Res;
}

/**
 * @brief      RSASP1((n,d), m), start RSA signature generation primitive calculate, a valid private
 *             key (n,d) is required. The length of input message is equal to the length of modulus
 *             N.
 *
 * @param[in]  PrikeyPtr: The Pkcs1 RSA private key parameters.
 * @param[in]  MPtr: Long integer corresponding to the message (m). The start address of message
 *                   needs to be aligned with 4 bytes.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 */
static uint32 Pkcs1_StartCalculateSignatureSp1(const Pkcs1_RsaPrikeyType *const PrikeyPtr,
                                               const uint32 *const              MPtr)
{
    uint32           Res = PKCS1_SUCCESS;
    Pkc_ExponentType ExpPara;
    boolean          Flag;
    sint32           CmpRes;
    uint32           UserNInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};
    uint32           UserDInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};

    /* Check RSA key parameters */
    if (NULL_PTR == PrikeyPtr)
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N Size */
        Flag = Pkcs1_CheckRsaNValid(PrikeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if (NULL_PTR == MPtr)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Process External RSA private key */
                if ((NULL_PTR == PrikeyPtr->KeyInfoPtr) ||
                    (KMU_EXTERNAL_KEY == PrikeyPtr->KeyInfoPtr->KeyUsageType))
                {
                    /* Check RSA key parameters */
                    if ((NULL_PTR == PrikeyPtr->NPtr) || (NULL_PTR == PrikeyPtr->DPtr))
                    {
                        Res = PKCS1_ERR_INVALID_KEY;
                    }
                    else
                    {
                        Crypto_OctetString2Integer(UserNInt, PrikeyPtr->NPtr, PrikeyPtr->NByteSize);
                        Crypto_OctetString2Integer(UserDInt, PrikeyPtr->DPtr, PrikeyPtr->DByteSize);

                        /* Check public modulo N and M */
                        CmpRes = Crypto_CmpLongInteger((const uint8 *)UserNInt, (const uint8 *)MPtr,
                                                       PrikeyPtr->NByteSize);
                        if (CmpRes <= 0)
                        {
                            Res = PKCS1_ERR_INVALID_M_OR_C;
                        }
                        else
                        {
                            /* do nothing */
                        }
                    }
                }
                else
                {
                    /* do nothing, KMU RSA private key */
                }

                if (PKCS1_SUCCESS == Res)
                {
                    ExpPara.NPtr = UserNInt;
                    ExpPara.NWordSize = (PrikeyPtr->NByteSize) >> CRYPTO_OFFSET_2;
                    ExpPara.ExpPtr = UserDInt;
                    ExpPara.ExpWordSize = (PrikeyPtr->DByteSize) >> CRYPTO_OFFSET_2;
                    ExpPara.KeyInfoPtr = PrikeyPtr->KeyInfoPtr;

                    Res = Pkc_StartCalculationRsa(&ExpPara, PKC_DRV_KEY_NOT_REUSE, MPtr);

                    /* Update job state */
                    Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_PROCESSING;
                    Pkcs1_RsaJobInfo.ProcessingFlag = TRUE;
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
 * @brief      RSASP1((n,d), m), read output of RSA signature generation primitive.
 *
 * @param[out] SPtr: Long integer corresponding to signature (s). The start address of signature
 *                   needs to be aligned with 4 bytes.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                   is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
static uint32 Pkcs1_ReadOutputSignatureSp1(uint32 *const SPtr, const uint32 NByteSize)
{
    uint32  Res;
    boolean Flag;

    /* Check other parameters */
    if (NULL_PTR == SPtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Res = Pkc_CheckEccStatus();
            if (PKC_SUCCESS == Res)
            {
                /* Read RSA hw modulus exponent operation result */
                Pkc_ReadOutput(SPtr, NByteSize >> CRYPTO_OFFSET_2);

                /* Update job state */
                Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_IDLE;
                Pkcs1_RsaJobInfo.ProcessingFlag = FALSE;
            }
            else
            {
                /* Do nothing */
            }
        }
    }

    return Res;
}

/**
 * @brief      RSAVP1((n, e), s), start RSA signature verification primitive calculate, a valid
 *             public key (n,e) is required. The length of input signature is equal to the length of
 *             modulus N.
 *
 * @param[in]  PubkeyPtr: The Pkcs1 RSA public key parameters.
 * @param[in]  SPtr: Long integer corresponding to signature (s). The start address of signature
 *                   needs to be aligned with 4 bytes.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_S: The input integer m or s is invalid.
 */
static uint32 Pkcs1_StartCalculateVerificationVp1(const Pkcs1_RsaPubkeyType *const PubkeyPtr,
                                                  const uint32 *const              SPtr)
{
    uint32           Res;
    Pkc_ExponentType ExpPara;
    boolean          Flag;
    sint32           CmpRes;
    uint32           UserNInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};
    uint32           UserEInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};

    /* Check RSA key parameters */
    if ((NULL_PTR == PubkeyPtr) || (NULL_PTR == PubkeyPtr->NPtr) || (NULL_PTR == PubkeyPtr->EPtr) ||
        (0U == PubkeyPtr->EByteSize))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N Size */
        Flag = Pkcs1_CheckRsaNValid(PubkeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if (NULL_PTR == SPtr)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                Crypto_OctetString2Integer(UserNInt, PubkeyPtr->NPtr, PubkeyPtr->NByteSize);
                Crypto_OctetString2Integer(UserEInt, PubkeyPtr->EPtr, PubkeyPtr->EByteSize);

                /* Check public modulo N and S */
                CmpRes = Crypto_CmpLongInteger((const uint8 *)UserNInt, (const uint8 *)SPtr,
                                               PubkeyPtr->NByteSize);
                if (CmpRes <= 0)
                {
                    Res = PKCS1_ERR_INVALID_M_OR_S;
                }
                else
                {
                    ExpPara.NPtr = UserNInt;
                    ExpPara.NWordSize = (PubkeyPtr->NByteSize) >> CRYPTO_OFFSET_2;
                    ExpPara.ExpPtr = UserEInt;
                    ExpPara.ExpWordSize =
                        ((PubkeyPtr->EByteSize) + CRYPTO_OFFSET_3) >> CRYPTO_OFFSET_2;
                    ExpPara.KeyInfoPtr = NULL_PTR;

                    Res = Pkc_StartCalculationRsa(&ExpPara, PKC_DRV_KEY_NOT_REUSE, SPtr);

                    /* Update job state */
                    Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_PROCESSING;
                    Pkcs1_RsaJobInfo.ProcessingFlag = TRUE;
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      RSAVP1((n, e), s), read output of RSA signature verification primitive.
 *
 * @param[out] MPtr: Long integer corresponding to the message (m). The start address of message
 *                   needs to be aligned with 4 bytes.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                   is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
static uint32 Pkcs1_ReadOutputVerificationVp1(uint32 *const MPtr, const uint32 NByteSize)
{
    uint32  Res;
    boolean Flag;

    /* Check other parameters */
    if (NULL_PTR == MPtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Res = Pkc_CheckEccStatus();
            if (PKCS1_SUCCESS == Res)
            {
                /* Read RSA hw modulus exponent operation result */
                Pkc_ReadOutput(MPtr, NByteSize >> CRYPTO_OFFSET_2);

                /* Update job state */
                Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_IDLE;
                Pkcs1_RsaJobInfo.ProcessingFlag = FALSE;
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
 * @brief      RSAEP((n,e), m), start RSA encryption primitive calculate, a valid public key (n,e)
 *             is required. The length of input message is equal to the length of modulus N.
 *
 * @param[in]  PubkeyPtr: The Pkcs1 RSA public key parameters.
 * @param[in]  MPtr: Long integer corresponding to the message (m). The start address of message
 *                   needs to be aligned with 4 bytes.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 */
static uint32 Pkcs1_StartCalculateEncryptionEp(const Pkcs1_RsaPubkeyType *const PubkeyPtr,
                                               const uint32 *const              MPtr)
{
    uint32           Res;
    Pkc_ExponentType ExpPara;
    boolean          Flag;
    sint32           CmpRes;
    uint32           UserNInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};
    uint32           UserEInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};

    /* Check RSA key parameters */
    if ((NULL_PTR == PubkeyPtr) || (NULL_PTR == PubkeyPtr->NPtr) || (NULL_PTR == PubkeyPtr->EPtr) ||
        (0U == PubkeyPtr->EByteSize))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(PubkeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if (NULL_PTR == MPtr)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                Crypto_OctetString2Integer(UserNInt, PubkeyPtr->NPtr, PubkeyPtr->NByteSize);
                Crypto_OctetString2Integer(UserEInt, PubkeyPtr->EPtr, PubkeyPtr->EByteSize);

                /* Check public modulo N and M */
                CmpRes = Crypto_CmpLongInteger((const uint8 *)UserNInt, (const uint8 *)MPtr,
                                               PubkeyPtr->NByteSize);
                if (CmpRes <= 0)
                {
                    Res = PKCS1_ERR_INVALID_M_OR_C;
                }
                else
                {
                    ExpPara.NPtr = UserNInt;
                    ExpPara.NWordSize = (PubkeyPtr->NByteSize) >> CRYPTO_OFFSET_2;
                    ExpPara.ExpPtr = UserEInt;
                    ExpPara.ExpWordSize =
                        ((PubkeyPtr->EByteSize) + CRYPTO_OFFSET_3) >> CRYPTO_OFFSET_2;
                    ExpPara.KeyInfoPtr = NULL_PTR;

                    Res = Pkc_StartCalculationRsa(&ExpPara, PKC_DRV_KEY_NOT_REUSE, MPtr);

                    /* Update job state */
                    Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_PROCESSING;
                    Pkcs1_RsaJobInfo.ProcessingFlag = TRUE;
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      RSAEP((n,e), m), read output of RSA encryption primitive.
 *
 * @param[out] CPtr: Long integer corresponding to the ciphertext (c). The start address of
 *                   ciphertext needs to be aligned with 4 bytes.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                   is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
static uint32 Pkcs1_ReadOutputEncryptionEp(uint32 *const CPtr, const uint32 NByteSize)
{
    uint32  Res;
    boolean Flag;

    /* Check other parameters */
    if (NULL_PTR == CPtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Res = Pkc_CheckEccStatus();
            if (PKCS1_SUCCESS == Res)
            {
                /* Read RSA hw modulus exponent operation result */
                Pkc_ReadOutput(CPtr, NByteSize >> CRYPTO_OFFSET_2);

                /* Update job state */
                Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_IDLE;
                Pkcs1_RsaJobInfo.ProcessingFlag = FALSE;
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
 * @brief      RSADP((n,d), c), start RSA decryption primitive calculate, a valid private key (n,d)
 *             is required. The length of input ciphertext is equal to the length of modulus N.
 *
 * @param[in]  PrikeyPtr: The Pkcs1 RSA private key parameters.
 * @param[in]  CPtr: Long integer corresponding to the ciphertext (c). The start address of
 *                   ciphertext needs to be aligned with 4 bytes.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 */
static uint32 Pkcs1_StartCalculateDecryptDp(const Pkcs1_RsaPrikeyType *const PrikeyPtr,
                                            const uint32 *const              CPtr)
{
    uint32           Res = PKCS1_SUCCESS;
    Pkc_ExponentType ExpPara;
    boolean          Flag;
    sint32           CmpRes;
    uint32           UserNInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};
    uint32           UserDInt[CRYPTO_RSA_MAX_WORD_SIZE] = {0};

    /* Check RSA key parameters */
    if (NULL_PTR == PrikeyPtr)
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(PrikeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if (NULL_PTR == CPtr)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Process External RSA private key */
                if ((NULL_PTR == PrikeyPtr->KeyInfoPtr) ||
                    (KMU_EXTERNAL_KEY == PrikeyPtr->KeyInfoPtr->KeyUsageType))
                {
                    /* Check RSA key parameters */
                    if ((NULL_PTR == PrikeyPtr->NPtr) || (NULL_PTR == PrikeyPtr->DPtr))
                    {
                        Res = PKCS1_ERR_INVALID_KEY;
                    }
                    else
                    {
                        Crypto_OctetString2Integer(UserNInt, PrikeyPtr->NPtr, PrikeyPtr->NByteSize);
                        Crypto_OctetString2Integer(UserDInt, PrikeyPtr->DPtr, PrikeyPtr->DByteSize);

                        /* Check public modulo N and C */
                        CmpRes = Crypto_CmpLongInteger((const uint8 *)UserNInt, (const uint8 *)CPtr,
                                                       PrikeyPtr->NByteSize);
                        if (CmpRes <= 0)
                        {
                            Res = PKCS1_ERR_INVALID_M_OR_C;
                        }
                        else
                        {
                            /* do nothing */
                        }
                    }
                }
                else
                {
                    /* do nothing, KMU RSA private key */
                }

                if (PKCS1_SUCCESS == Res)
                {
                    ExpPara.NPtr = UserNInt;
                    ExpPara.NWordSize = (PrikeyPtr->NByteSize) >> CRYPTO_OFFSET_2;
                    ExpPara.ExpPtr = UserDInt;
                    ExpPara.ExpWordSize = (PrikeyPtr->DByteSize) >> CRYPTO_OFFSET_2;
                    ExpPara.KeyInfoPtr = PrikeyPtr->KeyInfoPtr;

                    Res = Pkc_StartCalculationRsa(&ExpPara, PKC_DRV_KEY_NOT_REUSE, CPtr);

                    /* Update job state */
                    Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_PROCESSING;
                    Pkcs1_RsaJobInfo.ProcessingFlag = TRUE;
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
 * @brief      RSADP((n,d), c), read output of RSA decryption primitive.
 *
 * @param[out] MPtr: Long integer to store the resulting message (m). The start address of message
 *                   needs to be aligned with 4 bytes.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                   is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
static uint32 Pkcs1_ReadOutputDecryptDp(uint32 *const MPtr, const uint32 NByteSize)
{
    uint32  Res;
    boolean Flag;

    /* Check other parameters */
    if (NULL_PTR == MPtr)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

            /* Check memory ECC status */
            Res = Pkc_CheckEccStatus();
            if (PKCS1_SUCCESS == Res)
            {
                /* Read RSA hw modulus exponent operation result */
                Pkc_ReadOutput(MPtr, NByteSize >> CRYPTO_OFFSET_2);

                /* Update job state */
                Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_IDLE;
                Pkcs1_RsaJobInfo.ProcessingFlag = FALSE;
            }
            else
            {
                /* do nothing */
            }
        }
    }

    return Res;
}
/** @} end of group Pkcs1_Private_FunctionDefinition */

/** @defgroup Pkcs1_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      RSAES-OAEP-ENCRYPT((n, e), M, L), start RSAES OAEP encrypt calculate, a valid
 *             RSA public key (n,e) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  EncryptParaPtr: The Pkcs1 RSA OAEP encrypt parameters.
 * @param[in]  MessagePtr: The input message (M) is plaintext message.
 * @param[in]  MByteSize: Size in bytes of input plaintext message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_TRNG: The trng is invalid.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 *
 * @note      The Pkcs1 OAEP message limitation: MByteSize <= NByteSize - 2*HashByteSize - 2.
 *            MByteSize: The byte size of plaintext message.
 *            NByteSize: The byte size of RSA key modulus N.
 *            HashByteSize: The byte size of hash digest for input HashMode.
 */
uint32 Pkcs1_StartCalculateEncryptOaep(const Pkcs1_RsaOaepEncryptType *const EncryptParaPtr,
                                       const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32                  Res;
    Common_ResultStatusType Status;
    uint8                  *SeedValuePtr;
    uint8                  *DbPtr;
    uint8                   LHash[PKCS1_RSA_MAX_DIGEST_BYTE_SIZE] = {0};
    uint8                   EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32                  TempHashByteSize;
    uint32                  DbByteSize;
    uint32                  NTempByteSize;
    uint32                  PaddingStrByteSize;

    Res = Pkcs1_CheckParaEncryptOaep(EncryptParaPtr, MessagePtr, MByteSize);
    if (PKCS1_SUCCESS == Res)
    {
        NTempByteSize = EncryptParaPtr->PubkeyPtr->NByteSize;
        TempHashByteSize = Crypto_GetHashDigestSize(EncryptParaPtr->HashMode);

        /* Step 1.b: Check if mLen > NByteSize - 2hLen - 2 */
        if (MByteSize >
            (NTempByteSize - TempHashByteSize - TempHashByteSize - PKCS1_OAEP_MESSAGE_LIMIT_SIZE))
        {
            Res = PKCS1_ERR_INVALID_PARA;
        }
        else
        {
            /* Step 2.a: LHash = Hash(L) */
            Res = Pkcs1_GenerateLabelHash(EncryptParaPtr->HashMode, LHash, EncryptParaPtr->LabelPtr,
                                          EncryptParaPtr->LabelByteSize);
            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2.b: Padding string length NByteSize - mLen - 2hLen - 2 */
                PaddingStrByteSize = NTempByteSize - MByteSize - TempHashByteSize -
                                     TempHashByteSize - PKCS1_OAEP_MESSAGE_LIMIT_SIZE;

                /* Step 2.c: Generate DB = LHash || PS || 0x01 || M */
                SeedValuePtr = &(EncodeMessage[1U]);
                DbPtr = &(EncodeMessage[TempHashByteSize + 1U]);

                DbByteSize = TempHashByteSize + PaddingStrByteSize + MByteSize + 1U;
                Crypto_SetMem(DbPtr, 0U, DbByteSize);
                Crypto_CpyMem(DbPtr, LHash, TempHashByteSize);

                DbPtr[TempHashByteSize + PaddingStrByteSize] = 0x01U;
                Crypto_CpyMem(&(DbPtr[TempHashByteSize + PaddingStrByteSize + 1U]), MessagePtr,
                              MByteSize);

                /* Step 2.d:  Generate a random seed */
                Status = Crypto_GetTrngRandom(SeedValuePtr, TempHashByteSize);
                if (COMMON_SUCC != Status)
                {
                    Crypto_SetMem(SeedValuePtr, 0U, TempHashByteSize);
                    Res = PKCS1_ERR_TRNG;
                }
                else
                {
                    /* Step 2.e - 3.b: Encrypt message. */
                    Res = Pkcs1_StartCalculateEncryptOaepGenerate(EncryptParaPtr, EncodeMessage);
                }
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

    return Res;
}

/**
 * @brief      RSAES-OAEP-ENCRYPT((n, e), M, L), read output of RSAES OAEP encrypt.
 *
 * @param[out] CiphertextPtr: The ciphertext of encrypted message.
 * @param[inout] CByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                             ciphertext message. The size of ciphertext message buffer must be
 *                             greater than or equal to the size of public modulus N.
 *                             In output, the real size in bytes of ciphertext message.
 * @param[in] NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                       is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
uint32 Pkcs1_ReadOutputEncryptOaep(uint8 *const CiphertextPtr, uint32 *const CByteSizePtr,
                                   const uint32 NByteSize)
{
    uint32  Res;
    uint32  CiphtertextByteSize;
    uint32  CipherInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    boolean Flag;

    if ((NULL_PTR == CiphertextPtr) || (NULL_PTR == CByteSizePtr))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check output buffer size */
            CiphtertextByteSize = NByteSize;
            if ((*CByteSizePtr) < CiphtertextByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 3.b: CipherInt = RSAEP ((n, e), m) */
                Res = Pkcs1_ReadOutputEncryptionEp(CipherInt, NByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 3.c: Ciphertext = I2OSP (CipherInt, NWordSize) */
                    Crypto_Integer2OctetString(CiphertextPtr, CipherInt,
                                               NByteSize >> CRYPTO_OFFSET_2);
                    (*CByteSizePtr) = CiphtertextByteSize;
                }
                else
                {
                    /* Do nothing */
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      RSAES-OAEP-DECRYPT((n,d), C, L), start RSAES OAEP decrypt calculate, a valid RSA
 *             private key (n,d) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  DecryptParaPtr: The Pkcs1 RSA OAEP decrypt parameters.
 * @param[in]  CiphertextPtr: The ciphertext of encrypted message (C).
 * @param[in]  CByteSize: Size in bytes of input ciphertext message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_DECRYPTION: The decryption error.
 * @retval    PKCS1_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      The Pkcs1 OAEP message limitation: MByteSize <= NByteSize - 2*HashByteSize - 2.
 *            MByteSize: The byte size of plaintext message.
 *            NByteSize: The byte size of RSA key modulus N.
 *            HashByteSize: The byte size of hash digest for input HashMode.
 */
uint32 Pkcs1_StartCalculateDecryptOaep(const Pkcs1_RsaOaepDecryptType *const DecryptParaPtr,
                                       const uint8 *const CiphertextPtr, const uint32 CByteSize)
{
    uint32 Res;
    uint32 NTempByteSize;
    uint32 TempHashByteSize;
    uint32 CipherInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};

    /* Check OAEP decrypt parameters */
    Res = Pkcs1_CheckParaDecryptOaep(DecryptParaPtr);
    if (PKCS1_SUCCESS == Res)
    {
        /* Check other parameters */
        if ((NULL_PTR == CiphertextPtr) || (0U == CByteSize))
        {
            Res = PKCS1_ERR_INVALID_PARA;
        }
        else
        {
            /* Step 1.b: Check the length of ciphertext is equal to modulus N */
            NTempByteSize = DecryptParaPtr->PrikeyPtr->NByteSize;
            if (NTempByteSize != CByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 1.c: Check if NByteSize < 2hLen + 2 */
                TempHashByteSize = Crypto_GetHashDigestSize(DecryptParaPtr->HashMode);
                if (NTempByteSize <
                    ((TempHashByteSize * CRYPTO_OFFSET_2) + PKCS1_OAEP_MESSAGE_LIMIT_SIZE))
                {
                    Res = PKCS1_ERR_INVALID_PARA;
                }
                else
                {
                    /* Step 2.a: Convert CipherInt = OS2IP (Ciphertext) */
                    Crypto_OctetString2Integer(CipherInt, CiphertextPtr, CByteSize);

                    /* Step 2.b: RSADP decryption primitive, Mint = RSADP (K, CipherInt) */
                    Res = Pkcs1_StartCalculateDecryptDp(DecryptParaPtr->PrikeyPtr, CipherInt);
                }
            }
        }
    }
    else
    {
        /* do nothing */
    }

    return Res;
}

/**
 * @brief      RSAES-OAEP-DECRYPT((n,d), C, L), read output of RSAEP OAEP decrypt, a valid RSA
 *             private key (n,d) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  DecryptParaPtr: The Pkcs1 RSA OAEP decrypt parameters.
 * @param[out] MessagePtr: The output message (M) is plaintext message.
 * @param[inout] MByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                             plaintext message.
 *                             In output, the real size in bytes of plaintext message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 * @retval    PKCS1_ERR_DECRYPTION: The decryption error.
 *
 * @note      The Pkcs1 OAEP message limitation: MByteSize <= NByteSize - 2*HashByteSize - 2.
 *            MByteSize: The byte size of plaintext message.
 *            NByteSize: The byte size of RSA key modulus N.
 *            HashByteSize: The byte size of hash digest for input HashMode.
 */
uint32 Pkcs1_ReadOutputDecryptOaep(const Pkcs1_RsaOaepDecryptType *const DecryptParaPtr,
                                   uint8 *const MessagePtr, uint32 *const MByteSizePtr)
{
    uint32 Res;
    uint8  LHash[PKCS1_RSA_MAX_DIGEST_BYTE_SIZE] = {0};
    uint8  EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32 NTempByteSize;
    uint32 Mint[PKCS1_RSA_MAX_WORD_SIZE] = {0};

    /* Check OAEP decrypt parameters */
    Res = Pkcs1_CheckParaDecryptOaep(DecryptParaPtr);
    if (PKCS1_SUCCESS == Res)
    {
        /* Check other parameters */
        if ((NULL_PTR == MessagePtr) || (NULL_PTR == MByteSizePtr))
        {
            Res = PKCS1_ERR_INVALID_PARA;
        }
        else
        {
            NTempByteSize = DecryptParaPtr->PrikeyPtr->NByteSize;

            /* Step 2.b: RSADP decryption primitive, Mint = RSADP (K, CipherInt) */
            Res = Pkcs1_ReadOutputDecryptDp(Mint, NTempByteSize);
            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2.c: Convert EncodeMessagePtr = I2OSP (Mint, NWordSize) */
                Crypto_Integer2OctetString(EncodeMessage, Mint, NTempByteSize >> CRYPTO_OFFSET_2);

                /* Step 3: EME-OAEP decoding */
                /* Step 3.a: LHash = Hash(L) */
                Res = Pkcs1_GenerateLabelHash(DecryptParaPtr->HashMode, LHash,
                                              DecryptParaPtr->LabelPtr,
                                              DecryptParaPtr->LabelByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /*
                     * Step 3.b: Separate the encoded message EM,
                     *     EM = Y || maskedSeed || maskedDB
                     */
                    if ((uint32)(*EncodeMessage) != 0x0U)
                    {
                        Res = PKCS1_ERR_DECRYPTION;
                    }
                    else
                    {
                        /* Step 3.c-4: Verify and get the message M  */
                        Res = Pkcs1_ReadOutputDecryptOaepVerify(DecryptParaPtr, MessagePtr,
                                                                MByteSizePtr, EncodeMessage, LHash);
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
    }
    else
    {
        /* Do nothing */
    }

    return Res;
}

/**
 * @brief      RSAES-PKCS1-V1_5-ENCRYPT((n,e), M), start RSAES PKCS1 V1P5 encrypt calculate, a valid
 *             RSA public key (n,e) is required.
 *
 * @param[in]  PubkeyPtr: The Pkcs1 RSA public key parameters.
 * @param[in]  MessagePtr: The input message (M) is plaintext message.
 * @param[in]  MByteSize: Size in bytes of input plaintext message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_TRNG: The trng is invalid.
 * @retval    PKCS1_ERR_MESSAGE_TOO_LONG: The message too long error.
 *
 * @note      The Pkcs1 V1P5 crypt message limitation: MByteSize <= NByteSize - 11.
 *            MByteSize: The byte size of plaintext message.
 *            NByteSize: The byte size of RSA key modulus N.
 */
uint32 Pkcs1_StartCalculateEncryptV1P5(const Pkcs1_RsaPubkeyType *const PubkeyPtr,
                                       const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32  Res = PKCS1_SUCCESS;
    uint8  *PaddingStringPtr;
    uint8   EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32  PsByteSize;
    uint32  MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32  NTempByteSize;
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == PubkeyPtr) || (NULL_PTR == PubkeyPtr->NPtr) || (NULL_PTR == PubkeyPtr->EPtr) ||
        (0U == PubkeyPtr->EByteSize))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        NTempByteSize = PubkeyPtr->NByteSize;
        Flag = Pkcs1_CheckRsaNValid(NTempByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if ((NULL_PTR == MessagePtr) || (0U == MByteSize))
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* do nothing */
            }

            /* Step 1: Check if MByteSize > NByteSize - 11 */
            if (MByteSize > (NTempByteSize - PKCS1_V1P5_ENCODE_LIMIT_SIZE))
            {
                Res = PKCS1_ERR_MESSAGE_TOO_LONG;
            }
            else
            {
                /* do nothing */
            }

            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2.a: Generate PS string of length NByteSize - MByteSize - 3, non-zero */
                PsByteSize = NTempByteSize - MByteSize - PKCS1_V1P5_ENCODE_PS_OFFSET - 1U;
                PaddingStringPtr = &(EncodeMessage[PKCS1_V1P5_ENCODE_PS_OFFSET]);

                Res = Pkcs1_GenerateNoZeroTrng(PaddingStringPtr, PsByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 2.b: Generate EncodeMessage = 0x00 || 0x02 || PS || 0x00 || M */
                    EncodeMessage[0U] = 0x00U;
                    EncodeMessage[1U] = PKCS1_V1P5_ENCODE_PADDING_VALUE2;
                    EncodeMessage[PsByteSize + PKCS1_V1P5_ENCODE_PS_OFFSET] = 0x00U;

                    Crypto_CpyMem(&(EncodeMessage[PsByteSize + PKCS1_V1P5_ENCODE_PS_OFFSET + 1U]),
                                  MessagePtr, MByteSize);

                    /* Step 3.a: Convert MInt = OS2IP (EncodeMessage) */
                    Crypto_OctetString2Integer(MInt, EncodeMessage, NTempByteSize);

                    /* Step 3.b: RSAEP encryption primitive, CipherInt = RSAEP ((n, e), MInt) */
                    Res = Pkcs1_StartCalculateEncryptionEp(PubkeyPtr, MInt);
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

    return Res;
}

/**
 * @brief      RSAES-PKCS1-V1_5-ENCRYPT((n,e), M), read output of RSAES PKCS1 V1P5 encrypt.
 *
 * @param[out] CiphertextPtr: The ciphertext of encrypted message.
 * @param[inout] CByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                             ciphertext message.
 *                             In output, the real size in bytes of ciphertext message.
 * @param[in] NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                       is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
uint32 Pkcs1_ReadOutputEncryptV1P5(uint8 *const CiphertextPtr, uint32 *const CByteSizePtr,
                                   const uint32 NByteSize)
{
    uint32  Res;
    uint32  CipherInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    boolean Flag;

    /* Check parameters */
    if ((NULL_PTR == CiphertextPtr) || (NULL_PTR == CByteSizePtr))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check the output ciphertext buffer size */
            if ((*CByteSizePtr) < NByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 3.b: RSAEP encryption primitive, CipherInt = RSAEP ((n, e), MInt) */
                Res = Pkcs1_ReadOutputEncryptionEp(CipherInt, NByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 3.c: Convert Ciphertext = I2OSP (CipherInt, NWordSize) */
                    Crypto_Integer2OctetString(CiphertextPtr, CipherInt,
                                               NByteSize >> CRYPTO_OFFSET_2);
                    (*CByteSizePtr) = NByteSize;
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
 * @brief      RSAES-PKCS1-V1_5-DECRYPT((n,d), C), start RSAES PKCS1 V1P5 decrypt calculate, a valid
 *             RSA private key (n,d) is required.
 *
 * @param[in]  PrikeyPtr: The Pkcs1 RSA private key parameters.
 * @param[in]  CiphertextPtr: The ciphertext of encrypted message (C).
 * @param[in]  CByteSize: Size in bytes of input ciphertext message.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_DECRYPTION: The decryption error.
 * @retval    PKCS1_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      The Pkcs1 V1P5 crypt message limitation: MByteSize <= NByteSize - 11.
 *            MByteSize: The byte size of plaintext message.
 *            NByteSize: The byte size of RSA key modulus N.
 */
uint32 Pkcs1_StartCalculateDecryptV1P5(const Pkcs1_RsaPrikeyType *const PrikeyPtr,
                                       const uint8 *const CiphertextPtr, const uint32 CByteSize)
{
    uint32  Res;
    uint32  CipherInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32  NTempByteSize;
    boolean Flag;

    /* Check RSA key parameters */
    if (NULL_PTR == PrikeyPtr)
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        NTempByteSize = PrikeyPtr->NByteSize;
        Flag = Pkcs1_CheckRsaNValid(NTempByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {

            /* Check other parameters */
            if ((NULL_PTR == CiphertextPtr) || (0U == CByteSize))
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /*
                 * Step 1: Check if the ciphertext length is not NByteSize octets
                 * (or if NByteSize < 11)
                 */
                if ((CByteSize != NTempByteSize) || (NTempByteSize < PKCS1_V1P5_ENCODE_LIMIT_SIZE))
                {
                    Res = PKCS1_ERR_DECRYPTION;
                }
                else
                {
                    /* Step 2.a: Convert CipherInt = OS2IP (Ciphertext). */
                    Crypto_OctetString2Integer(CipherInt, CiphertextPtr, CByteSize);

                    /* Step 2.b: RSADP decryption primitive, MInt = RSADP ((n, d), CipherInt) */
                    Res = Pkcs1_StartCalculateDecryptDp(PrikeyPtr, CipherInt);
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      RSAES-PKCS1-V1_5-DECRYPT((n,d), C), read output of RSAES PKCS1 V1P5 decrypt.
 *
 * @param[out] MessagePtr: The output message is plaintext message.
 * @param[inout] MByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                             plaintext message.
 *                             In output, the real size in bytes of plaintext message.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                        is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_DECRYPTION: The decryption error.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 *
 * @note      The Pkcs1 V1P5 crypt message limitation: MByteSize <= NByteSize - 11.
 *            MByteSize: The byte size of plaintext message.
 *            NByteSize: The byte size of RSA key modulus N.
 */
uint32 Pkcs1_ReadOutputDecryptV1P5(uint8 *const MessagePtr, uint32 *const MByteSizePtr,
                                   const uint32 NByteSize)
{
    uint32 Res;
    uint8  EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32 MessageByteSize;
    uint32 Index;
    uint32 PsByteSize = 0U;
    uint32 MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};

    if ((NULL_PTR == MessagePtr) || (NULL_PTR == MByteSizePtr))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Step 2.b: RSADP decryption primitive, MInt = RSADP ((n, d), CipherInt) */
        Res = Pkcs1_ReadOutputDecryptDp(MInt, NByteSize);
        if (PKCS1_SUCCESS == Res)
        {
            /* Step 2.c: Convert EncodeMessage = I2OSP (MInt, NWordSize) */
            Crypto_Integer2OctetString(EncodeMessage, MInt, NByteSize >> CRYPTO_OFFSET_2);

            /* Step 3: EME-PKCS1-v1_5 decoding */
            /* Separate EncodeMessage = 0x00 || 0x02 || PS || 0x00 || M */
            for (Index = PKCS1_V1P5_ENCODE_PS_OFFSET; Index < NByteSize; Index++)
            {
                if ((uint32)(EncodeMessage[Index]) != 0U)
                {
                    PsByteSize = PsByteSize + 1U;
                }
                else
                {
                    break;
                }
            }

            /*
             * Check if there is no octet with hexadecimal value 0x00 to separate PS
             * from M, or if the length of PS is less than 8.
             */
            if ((PsByteSize < PKCS1_PSS_PADDING_VALUE0_SIZE) ||
                (PsByteSize > (NByteSize - PKCS1_V1P5_ENCODE_PS_OFFSET - 1U)))
            {
                Res = PKCS1_ERR_DECRYPTION;
            }
            else
            {
                /* do nothing */
            }

            /*
             * Check the first octet of EM, the second octet of EM and the separate
             * value 0x00.
             */
            if (((uint32)(EncodeMessage[0U]) != 0x00U) ||
                ((uint32)(EncodeMessage[1U]) != PKCS1_V1P5_ENCODE_PADDING_VALUE2) ||
                ((uint32)(EncodeMessage[PsByteSize + PKCS1_V1P5_ENCODE_PS_OFFSET]) != 0x00U))
            {
                Res = PKCS1_ERR_DECRYPTION;
            }
            else
            {
                /* do nothing */
            }

            if (PKCS1_SUCCESS == Res)
            {
                /* Step 4: Output M */
                MessageByteSize = NByteSize - PsByteSize - PKCS1_V1P5_ENCODE_PS_OFFSET - 1U;

                /* Check output buffer */
                if ((*MByteSizePtr) < MessageByteSize)
                {
                    Res = PKCS1_ERR_INVALID_PARA;
                }
                else
                {
                    /* do nothing */
                }

                if (PKCS1_SUCCESS == Res)
                {
                    /* Copy decrypted mesage to output buffer */
                    Crypto_CpyMem(MessagePtr,
                                  &(EncodeMessage[PsByteSize + PKCS1_V1P5_ENCODE_PS_OFFSET + 1U]),
                                  MessageByteSize);
                    (*MByteSizePtr) = MessageByteSize;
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

    return Res;
}

/**
 * @brief      RSASSA-PKCS1-V1_5-SIGN((n,d), M), start RSASSA PKCS1 V1P5 sign calculate, a valid
 *             RSA private key (n,d) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  SignParaPtr: The Pkcs1 RSA V1P5 signature parameters.
 * @param[in]  MessagePtr: The input message(M) is plaintext message or hash value.
 *                         - CRYPTO hash normal: The input message is plaintext message.
 *                         - CRYPTO hash NONE: The input message is hash value.
 * @param[in]  MByteSize: Size in bytes of input plaintext message or hash value.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      If the input message is long, calculating the message hash value will take a long
 *            time. It is recommended to compute the message hash first. The signature is then
 *            calculated using the hash value of the message and the CRYPTO hash NONE mode.
 */
uint32 Pkcs1_StartCalculateSignV1P5(const Pkcs1_RsaV1P5SignType *const SignParaPtr,
                                    const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32  Res;
    uint8   EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32  MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32  EncodeMessageByteSize;
    uint32  NTempByteSize;
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == SignParaPtr) || (NULL_PTR == SignParaPtr->PrikeyPtr))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(SignParaPtr->PrikeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if (0U == MByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Check output buffer */
                NTempByteSize = SignParaPtr->PrikeyPtr->NByteSize;
                EncodeMessageByteSize = NTempByteSize;

                /* Step 1: EM = EMSA-PKCS1-V1_5-ENCODE (M, EmByteSize) */
                Res = Pkcs1_EncodeEmsaV1P5(SignParaPtr->HashMode, MessagePtr, MByteSize,
                                           EncodeMessage, EncodeMessageByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 2.a: Convert MInt = OS2IP (EncodeMessage) */
                    Crypto_OctetString2Integer(MInt, EncodeMessage, EncodeMessageByteSize);

                    /* Step 2.b: RSASP1 signature primitive, SigInt = RSASP1 (K, MInt) */
                    Res = Pkcs1_StartCalculateSignatureSp1(SignParaPtr->PrikeyPtr, MInt);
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
 * @brief      RSASSA-PKCS1-V1_5-SIGN((n,d), M), read output of RSASSA PKCS1 V1P5 sign.
 *
 * @param[out] SignaturePtr: The Pkcs1 RSA V1P5 signature.
 * @param[inout] SByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                             signature. The size of signature buffer must be greater than or equal
 *                             to the size of public modulus N.
 *                             In output, the real size in bytes of signature.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                        is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
uint32 Pkcs1_ReadOutputSignV1P5(uint8 *const SignaturePtr, uint32 *const SByteSizePtr,
                                const uint32 NByteSize)
{
    uint32  Res;
    uint32  SigInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32  EncodeMessageByteSize;
    boolean Flag;

    /* Check other parameters */
    if ((NULL_PTR == SignaturePtr) || (NULL_PTR == SByteSizePtr))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check output buffer */
            EncodeMessageByteSize = NByteSize;
            if ((*SByteSizePtr) < EncodeMessageByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 2.b: RSASP1 signature primitive, SigInt = RSASP1 (K, MInt) */
                Res = Pkcs1_ReadOutputSignatureSp1(SigInt, NByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 2.c: Convert Signature = I2OSP (SigInt, NWordSize) */
                    Crypto_Integer2OctetString(SignaturePtr, SigInt, NByteSize >> CRYPTO_OFFSET_2);
                    (*SByteSizePtr) = EncodeMessageByteSize;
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
 * @brief      RSASSA-PKCS1-V1_5-VERIFY((n,e), M, S), start RSASSA PKCS1 V1P5 verify calculate,
 *             a valid RSA public key (n,e) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  VerifyParaPtr: The Pkcs1 RSA V1P5 verify parameters.
 * @param[in]  SignaturePtr: The Pkcs1 RSA V1P5 signature.
 * @param[in]  SByteSize: Size in bytes of input signature.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_S: The input integer m or s is invalid.
 * @retval    PKCS1_ERR_INVALID_SIGNATURE: The RSA signature is invalid.
 */
uint32 Pkcs1_StartCalculateVerifyV1P5(const Pkcs1_RsaV1P5VerifyType *const VerifyParaPtr,
                                      const uint8 *const SignaturePtr, const uint32 SByteSize)
{
    uint32  Res;
    uint32  SigInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32  NTempByteSize;
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == VerifyParaPtr) || (NULL_PTR == VerifyParaPtr->PubkeyPtr) ||
        (NULL_PTR == VerifyParaPtr->PubkeyPtr->NPtr) ||
        (NULL_PTR == VerifyParaPtr->PubkeyPtr->EPtr) || (0U == VerifyParaPtr->PubkeyPtr->EByteSize))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        NTempByteSize = VerifyParaPtr->PubkeyPtr->NByteSize;
        Flag = Pkcs1_CheckRsaNValid(NTempByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if ((NULL_PTR == SignaturePtr) || (0U == SByteSize))
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 1: Check signature length */
                if (SByteSize != NTempByteSize)
                {
                    Res = PKCS1_ERR_INVALID_SIGNATURE;
                }
                else
                {
                    /* Step 2.a: Convert SigInt = OS2IP (Signature) */
                    Crypto_OctetString2Integer(SigInt, SignaturePtr, NTempByteSize);

                    /* Step 2.b: RSAVP1 verification primitive, MInt = RSAVP1((n, e), SigInt) */
                    Res = Pkcs1_StartCalculateVerificationVp1(VerifyParaPtr->PubkeyPtr, SigInt);
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      RSASSA-PKCS1-V1_5-VERIFY((n,e), M, S), read output of RSASSA PKCS1 V1P5 verify.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  MessagePtr: The input message (M) is plaintext message or hash value.
 *                         - CRYPTO hash normal: The input message is plaintext message.
 *                         - CRYPTO hash NONE: The input message is hash value.
 * @param[in]  MByteSize: Size in bytes of input plaintext message or hash value.
 * @param[in]  HashMode: The HASH mode type.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                        is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCC: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_INVALID_SIGNATURE: The RSA signature is invalid.
 *
 * @note      If the input message is long, calculating the message hash value will take a long
 *            time. It is recommended to compute the message hash first. The signature is then
 *            calculated using the hash value of the message and the CRYPTO hash NONE mode.
 */
uint32 Pkcs1_ReadOutputVerifyV1P5(const uint8 *const MessagePtr, const uint32 MByteSize,
                                  const Crypto_HashModeType HashMode, const uint32 NByteSize)
{
    uint32  Res;
    uint8   EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint8   EncodeMessageTmp[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32  EncodeMessageByteSize;
    uint32  MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    sint32  CmpRes;
    boolean Flag;

    /* Check other parameters */
    if (0U == MByteSize)
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Step 2.b: RSAVP1 verification primitive, MInt = RSAVP1((n, e), SigInt) */
            Res = Pkcs1_ReadOutputVerificationVp1(MInt, NByteSize);
            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2.c: Convert EncodeMessage = I2OSP (MInt, NWordSize) */
                Crypto_Integer2OctetString(EncodeMessage, MInt, NByteSize >> CRYPTO_OFFSET_2);

                /* Step 3: EncodeMessageTmp = EMSA-PKCS1-V1_5-ENCODE (M, EmByteSize) */
                EncodeMessageByteSize = NByteSize;
                Res = Pkcs1_EncodeEmsaV1P5(HashMode, MessagePtr, MByteSize, EncodeMessageTmp,
                                           EncodeMessageByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 4: Compare EncodeMessageTmp and EncodeMessage */
                    CmpRes = Crypto_CmpOctetString(EncodeMessageTmp, EncodeMessage, NByteSize);
                    if (CmpRes != 0)
                    {
                        Res = PKCS1_ERR_INVALID_SIGNATURE;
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
    }

    return Res;
}

/**
 * @brief      RSASSA-PSS-SIGN((n,d), M), start RSASSA PSS sign calculate, a valid RSA private
 *             key (n,d) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  SignParaPtr: The Pkcs1 RSA PSS signature parameters.
 * @param[in]  MessagePtr: The input message (M) is plaintext message or hash value.
 *                         - CRYPTO hash normal: The input message is plaintext message.
 *                         - CRYPTO hash NONE: The input message is hash value.
 * @param[in]  MByteSize: Size in bytes of input plaintext message or hash value.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_C: The input integer m or c is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid.
 * @retval    PKCS1_ERR_TRNG: The trng is invalid.
 * @retval    PKCS1_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 * @retval    PKCS1_ERR_ENCODING: RSA encoding error.
 * @retval    PKCS1_ERR_MGF1: The operation MGF1 error.
 *
 * @note      If the input message is long, calculating the message hash value will take a long
 *            time. It is recommended to compute the message hash first. The signature is then
 *            calculated using the hash value of the message and the CRYPTO hash NONE mode.
 */
uint32 Pkcs1_StartCalculateSignPss(const Pkcs1_RsaPssSignType *const SignParaPtr,
                                   const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32  Res;
    uint8   EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32  EncodeMessageByteSize;
    uint32  MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == SignParaPtr) || (NULL_PTR == SignParaPtr->PrikeyPtr))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(SignParaPtr->PrikeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if (0U == MByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Check output buffer */
                EncodeMessageByteSize = SignParaPtr->PrikeyPtr->NByteSize;

                /* Step 1: Generate EM = EMSA-PSS-ENCODE (M, modBits - 1). */
                Res = Pkcs1_EncodeEmsaPss(SignParaPtr, MessagePtr, MByteSize, EncodeMessage,
                                          EncodeMessageByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 2.a: Convert MInt = OS2IP(EncodeMessage) */
                    Crypto_OctetString2Integer(MInt, EncodeMessage, EncodeMessageByteSize);

                    /* Step 2.b: RSASP1 signature primitive, SigInt = RSASP1 ((n,d), MInt) */
                    Res = Pkcs1_StartCalculateSignatureSp1(SignParaPtr->PrikeyPtr, MInt);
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
 * @brief      RSASSA-PSS-SIGN((n,d), M), read output of RSASSA PSS sign.
 *
 * @param[out] SignaturePtr: The Pkcs1 RSA PSS signature.
 * @param[inout] SByteSizePtr: In input, the size in bytes of the allocated buffer to store
 *                           signature. The size of signature buffer must be greater than or equal
 *                           to the size of public modulus N.
 *                           In output, the real size in bytes of signature.
 * @param[in]  NByteSize: Size in bytes of public modulus. The range of NByteSize
 *                        is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 */
uint32 Pkcs1_ReadOutputSignPss(uint8 *const SignaturePtr, uint32 *const SByteSizePtr,
                               const uint32 NByteSize)
{
    uint32  Res;
    uint32  EncodeMessageByteSize;
    uint32  SigInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    boolean Flag;

    /* Check parameters */
    if ((NULL_PTR == SignaturePtr) || (NULL_PTR == SByteSizePtr))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check output buffer */
            EncodeMessageByteSize = NByteSize;
            if ((*SByteSizePtr) < EncodeMessageByteSize)
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 2.b: RSASP1 signature primitive, SigInt = RSASP1 ((n,d), MInt) */
                Res = Pkcs1_ReadOutputSignatureSp1(SigInt, NByteSize);
                if (PKCS1_SUCCESS == Res)
                {
                    /* Step 2.c: Convert Signature = I2OSP (SigInt, NWordSize) */
                    Crypto_Integer2OctetString(SignaturePtr, SigInt, NByteSize >> CRYPTO_OFFSET_2);
                    *SByteSizePtr = EncodeMessageByteSize;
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
 * @brief      RSASSA-PSS-VERIFY((n,e), M, S), start RSASSA PSS verify calculate, a valid RSA
 *             public key (n,e) is required.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  VerifyParaPtr: The Pkcs1 RSA PSS verify parameters.
 * @param[in]  SignaturePtr: The Pkcs1 RSA PSS signature.
 * @param[in]  SByteSize: Size in bytes of input signature.
 *
 * @return    uint32.
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_INVALID_M_OR_S: The input integer m or s is invalid.
 * @retval    PKCS1_ERR_INVALID_SIGNATURE: The RSA signature is invalid.
 */
uint32 Pkcs1_StartCalculateVerifyPss(const Pkcs1_RsaPssVerifyType *const VerifyParaPtr,
                                     const uint8 *const SignaturePtr, const uint32 SByteSize)
{
    uint32  Res;
    uint32  SigInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    uint32  NTempByteSize;
    boolean Flag;

    /* Check RSA key parameters */
    if ((NULL_PTR == VerifyParaPtr) || (NULL_PTR == VerifyParaPtr->PubkeyPtr) ||
        (NULL_PTR == VerifyParaPtr->PubkeyPtr->NPtr) ||
        (NULL_PTR == VerifyParaPtr->PubkeyPtr->EPtr) || (0U == VerifyParaPtr->PubkeyPtr->EByteSize))
    {
        Res = PKCS1_ERR_INVALID_KEY;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(VerifyParaPtr->PubkeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Check other parameters */
            if ((NULL_PTR == SignaturePtr) || (0U == SByteSize))
            {
                Res = PKCS1_ERR_INVALID_PARA;
            }
            else
            {
                /* Step 1: Check signature length */
                NTempByteSize = VerifyParaPtr->PubkeyPtr->NByteSize;
                if (SByteSize != NTempByteSize)
                {
                    Res = PKCS1_ERR_INVALID_SIGNATURE;
                }
                else
                {
                    /* Step 2.a: Convert SigInt = OS2IP (Signature) */
                    Crypto_OctetString2Integer(SigInt, SignaturePtr,
                                               VerifyParaPtr->PubkeyPtr->NByteSize);

                    /* Step 2.b: RSAVP1 verification primitive, MInt = RSAVP1 ((n,e), SigInt) */
                    Res = Pkcs1_StartCalculateVerificationVp1(VerifyParaPtr->PubkeyPtr, SigInt);
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      RSASSA-PSS-VERIFY((n,e), M, S), read output of RSASSA PSS verify.
 *             The supported hash algorithm include SHA256, SHA384 and SHA512.
 *
 * @param[in]  VerifyParaPtr: The Pkcs1 RSA PSS verify parameters.
 * @param[in]  MessagePtr: The input message (M) is plaintext message or hash value.
 *                         - CRYPTO hash normal: The input message is plaintext message.
 *                         - CRYPTO hash NONE: The input message is hash value.
 * @param[in]  MByteSize: Size in bytes of input plaintext message or hash value.
 *
 * @return    uint32
 * @retval    PKCS1_SUCCESS: The operation succeeds.
 * @retval    PKCS1_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKCS1_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKCS1_ERR_HASH: The HASH mode or HASH digest is invalid
 * @retval    PKCS1_ERR_MGF1: The mask generation error.
 * @retval    PKCS1_ERR_INVALID_SIGNATURE: The RSA signature is invalid.
 * @retval    PKCS1_ERR_ECC_SINGLE_BIT: RSA ECC single bit error.
 * @retval    PKCS1_ERR_ECC_MULTI_BIT: RSA ECC multi bit error.
 *
 * @note      If the input message is long, calculating the message hash value will take a long
 *            time. It is recommended to compute the message hash first. The signature is then
 *            calculated using the hash value of the message and the CRYPTO hash NONE mode.
 */
uint32 Pkcs1_ReadOutputVerifyPss(const Pkcs1_RsaPssVerifyType *const VerifyParaPtr,
                                 const uint8 *const MessagePtr, const uint32 MByteSize)
{
    uint32  Res;
    uint8   EncodeMessage[PKCS1_RSA_MAX_BYTE_SIZE] = {0};
    uint32  EncodeMessageByteSize;
    uint32  MInt[PKCS1_RSA_MAX_WORD_SIZE] = {0};
    boolean Flag;

    /* Check other parameters */
    if ((NULL_PTR == VerifyParaPtr) || (NULL_PTR == VerifyParaPtr->PubkeyPtr) || (0U == MByteSize))
    {
        Res = PKCS1_ERR_INVALID_PARA;
    }
    else
    {
        /* Check N size */
        Flag = Pkcs1_CheckRsaNValid(VerifyParaPtr->PubkeyPtr->NByteSize);
        if (FALSE == (uint32)Flag)
        {
            Res = PKCS1_ERR_INVALID_KEY;
        }
        else
        {
            /* Step 2.b: RSAVP1 verification primitive, MInt = RSAVP1 ((n,e), SigInt) */
            Res = Pkcs1_ReadOutputVerificationVp1(MInt, VerifyParaPtr->PubkeyPtr->NByteSize);
            if (PKCS1_SUCCESS == Res)
            {
                /* Step 2.c: Convert MInt to EncodeMessage, EM = I2OSP (m, emLen) */
                EncodeMessageByteSize = VerifyParaPtr->PubkeyPtr->NByteSize;
                Crypto_Integer2OctetString(EncodeMessage, MInt,
                                           EncodeMessageByteSize >> CRYPTO_OFFSET_2);

                /* Step 3: Result = EMSA-PSS-VERIFY (M, EM, modBits - 1). */
                Res = Pkcs1_VerifyEmsaPss(VerifyParaPtr, MessagePtr, MByteSize, EncodeMessage,
                                          EncodeMessageByteSize);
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
 * @brief     Initializes the Pkcs1 RSA driver and global variables.
 *
 * @param[in] None.
 *
 * @return    None
 *
 */
void Pkcs1_Init(void)
{
    /* Initialize Rsa driver */
    Pkc_Init();

    /* Initialize the global variables */
    Pkcs1_RsaJobInfo.ProcessingFlag = FALSE;
    Pkcs1_RsaJobInfo.RsaState = CRYPTO_STATUS_IDLE;
}

/**
 * @brief     Pkcs1 main function.
 *
 * @param[in] None.
 *
 * @return    Crypto_StateType.
 * @retval    CRYPTO_STATUS_IDLE: Job is idle status.
 * @retval    CRYPTO_STATUS_PROCESSING: Job is processing status.
 * @retval    CRYPTO_STATUS_DONE: Job is done status.
 */
Crypto_StateType Pkcs1_MainFunction(void)
{
    Crypto_StateType State = CRYPTO_STATUS_IDLE;

    if (TRUE == (uint32)(Pkcs1_RsaJobInfo.ProcessingFlag))
    {
        State = Pkcs1_CheckStatusRsa();
        Pkcs1_RsaJobInfo.RsaState = State;
    }
    else
    {
        /* do nothing */
    }

    return State;
}

/** @} end of group Pkcs1_Public_FunctionDefinition */

/** @} end of group PKCS1 */

/** @} end of group Z20K148MS_Peripheral_Driver */
