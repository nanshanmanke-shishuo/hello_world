/**************************************************************************************************/
/**
 * @file      : Ecies.c
 * @brief     : ECIES module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Ecies.h"
#include "Ecdh.h"
#include "EccKeyPair.h"
#include "Aes_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECIES
 *  @{
 */

/** @defgroup Ecies_Private_MacroDefinition
 *  @{
 */

/** @} end of Ecies_Private_MacroDefinition */

/** @defgroup Ecies_Private_TypeDefinition
 *  @{
 */

/**
 * @brief ECIES Kdf parameters struct type definition
 */
typedef struct
{
    uint8              *ZPtr;               /*!< The input shared secret value (Z) */
    uint32              ZByteSize;          /*!< The size in bytes of shared secret value */
    uint8              *SharedInfoPtr;      /*!< The input shared info data (SharedInfo) */
    uint32              SharedInfoByteSize; /*!< The size in bytes of shared info data */
    Crypto_HashModeType HashMode;           /*!< The HASH mode for ECIES */
} Ecies_KdfParaType;

/** @} end of group Ecies_Private_TypeDefinition */

/** @defgroup Ecies_Private_VariableDefinition
 *  @{
 */

/** @} end of group Ecies_Private_VariableDefinition */

/** @defgroup Ecies_Global_VariableDefinition
 *  @{
 */

/** @} end of group Ecies_Global_VariableDefinition */

/** @defgroup Ecies_Private_FunctionDeclaration
 *  @{
 */

static uint32 Ecies_HandleErrorCode(const uint32 ErrorCode);

static uint32 Ecies_GetHmacBlockByteSize(const Crypto_HashModeType HashMode);

static uint32 Ecies_GetCipherKeyLength(uint32 *const          KeyByteSize,
                                       const Ecies_AesEncType CipherMode);

static uint32 Ecies_GetAesMode(Aes_ConfigType *const  AesEncConfig,
                               const Ecies_AesEncType CipherMode);

static uint32 Ecies_GetAesEncMacMode(Aes_ConfigType *const  AesEncConfig,
                                     Aes_ConfigType *const  AesMacConfig,
                                     const Ecies_AesEncType CipherMode,
                                     const Ecies_MacType    MacMode);

static uint32 Ecies_GetMacKeyLength(uint32 *const KeyByteSize, const Ecies_MacType MacMode);

static void Ecies_EccPoint2OctetString(uint8 *const RPtr, const uint8 *const RxPtr,
                                       const uint8 *const RyPtr);

static Common_ResultStatusType Ecies_ConfigHmacCnt(const Ecies_KdfParaType *const KdfParaPtr,
                                                   const uint32                   Index,
                                                   Hmac_ConfigType *const         Config,
                                                   uint8 *const                   Message);

static Common_ResultStatusType Ecies_CalculateKdf(const Ecies_KdfParaType *const KdfParaPtr,
                                                  const uint32 MulUpdateFlag, uint8 *const Message,
                                                  uint8 *const KeyPtr, const uint32 KeyByteSize);

static uint32 Ecies_AnsiKdf(const Ecies_KdfParaType *const KdfParaPtr, uint8 *const KeyPtr,
                            const uint32 KeyByteSize);

static uint32 Ecies_ExtractPublicKeyPoint(const Ecies_DecSharedKeyParaType *const DecParaPtr,
                                          uint8 *const Rx, uint8 *const Ry);

static uint32 Ecies_CalculateEncryptSharedKey(const Ecies_EncSharedKeyParaType *const EncParaPtr,
                                              uint8 *const                            CipherKeyPtr,
                                              uint32 *const CipherKeyByteSizePtr,
                                              uint8 *const  MacKeyPtr,
                                              uint32 *const MacKeyByteSizePtr);

static uint32 Ecies_CalculateDecryptSharedKey(const Ecies_DecSharedKeyParaType *const DecParaPtr,
                                              uint8 *const                            CipherKeyPtr,
                                              uint32 *const CipherKeyByteSizePtr,
                                              uint8 *const  MacKeyPtr,
                                              uint32 *const MacKeyByteSizePtr);

static Common_ResultStatusType Ecies_CalculateCmac(const Kmu_KeyInfoType *const KmuConfig,
                                                   const Aes_ConfigType *const  Config,
                                                   const uint8 *const           ShareInfo2Ptr,
                                                   const uint32                 ShareInfo2Byte,
                                                   Aes_CryptDataType *const     CryptDataStruct);
/** @} end of group Ecies_Private_FunctionDeclaration */

/** @defgroup Ecies_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     Ecies_HandleErrorCode, translate PKC error code to ECIES error code.
 *
 * @param[in] ErrorCode: The input PKC error code.
 *
 * @return    uint32: Error code of Ecies.
 * @retval    ECIES_SUCCESS: The operation succeeds.
 * @retval    ECIES_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    ECIES_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    ECIES_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval    ECIES_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval    ECIES_ERR_OPERATION_TIMEOUT: The operation is timeout.
 * @retval    ECIES_ERR_TRNG: The trng error.
 * @retval    ECIES_ERR_INFINITY_POINT: The curve point is infinity point.
 */
static uint32 Ecies_HandleErrorCode(const uint32 ErrorCode)
{
    uint32 Res;

    switch (ErrorCode)
    {
        case ECC_KEY_PAIR_ERR_INVALID_PARA:
        case ECDH_ERR_INVALID_PARA:
            Res = ECIES_ERR_INVALID_PARA;
            break;
        case ECC_KEY_PAIR_ERR_INVALID_KEY:
        case ECDH_ERR_INVALID_KEY:
            Res = ECIES_ERR_INVALID_KEY;
            break;
        case ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT:
        case ECDH_ERR_ECC_SINGLE_BIT:
            Res = ECIES_ERR_ECC_SINGLE_BIT;
            break;
        case ECC_KEY_PAIR_ERR_ECC_MULTI_BIT:
        case ECDH_ERR_ECC_MULTI_BIT:
            Res = ECIES_ERR_ECC_MULTI_BIT;
            break;
        case ECC_KEY_PAIR_ERR_OPERATION_TIMEOUT:
        case ECDH_ERR_OPERATION_TIMEOUT:
            Res = ECIES_ERR_OPERATION_TIMEOUT;
            break;
        case ECC_KEY_PAIR_ERR_TRNG:
            Res = ECIES_ERR_TRNG;
            break;
        case ECC_KEY_PAIR_ERR_INFINITY_POINT:
        case ECDH_ERR_INVALID_INFINITY_POINT:
            Res = ECIES_ERR_INFINITY_POINT;
            break;
        default:
            Res = ECIES_SUCCESS;
            break;
    }

    return Res;
}

/**
 * @brief      Get HMAC HASH algorithm block size in bytes.
 *
 * @param[in]  HashMode: The input HMAC HASH mode.
 *
 * @return     uint32: The block byte size in bytes.
 */
static uint32 Ecies_GetHmacBlockByteSize(const Crypto_HashModeType HashMode)
{
    uint32 BlockByteSize;

    switch (HashMode)
    {
        case CRYPTO_MODE_SHA2_256:
        case CRYPTO_MODE_SHA2_256_NONE:
            BlockByteSize = CRYPTO_HMAC_SHA256_BLOCK_BYTE_SIZE;
            break;
        case CRYPTO_MODE_SHA2_384:
        case CRYPTO_MODE_SHA2_384_NONE:
            BlockByteSize = CRYPTO_HMAC_SHA384_BLOCK_BYTE_SIZE;
            break;
        case CRYPTO_MODE_SHA2_512:
        case CRYPTO_MODE_SHA2_512_NONE:
            BlockByteSize = CRYPTO_HMAC_SHA512_BLOCK_BYTE_SIZE;
            break;
        default:
            BlockByteSize = CRYPTO_HMAC_SHA256_BLOCK_BYTE_SIZE;
            break;
    }

    return BlockByteSize;
}

/**
 * @brief      Configure HMAC parameters and generate counter block for ECIES KDF.
 *
 * @param[in]  KdfParaPtr: Pointer to ECIES KDF parameters (contains hash settings).
 * @param[in]  Index:      Counter value to be converted to big-endian octet string.
 * @param[out] Config:     Pointer to HMAC configuration structure to be populated.
 * @param[out] Message:    Output buffer where the counter block will be written.
 *
 * @return    Common_ResultStatusType: Operation execution status.
 * @retval    COMMON_SUCC:  HMAC configuration and counter generation completed successfully.
 * @retval    COMMON_ERR:   Invalid HASH mode detected in KdfParaPtr.
 */
static Common_ResultStatusType Ecies_ConfigHmacCnt(const Ecies_KdfParaType *const KdfParaPtr,
                                                   const uint32                   Index,
                                                   Hmac_ConfigType *const         Config,
                                                   uint8 *const                   Message)
{
    Common_ResultStatusType Res = COMMON_SUCC;

    /* Initialize the HMAC configuration parameters */
    Crypto_InitHmacConfigPara(Config);

    switch (KdfParaPtr->HashMode)
    {
        case CRYPTO_MODE_SHA2_256:
            Config->Algorithm = HMAC_SHA256;
            break;
        case CRYPTO_MODE_SHA2_384:
            Config->Algorithm = HMAC_SHA384;
            break;
        case CRYPTO_MODE_SHA2_512:
            Config->Algorithm = HMAC_SHA512;
            break;
        default:
            Res = COMMON_ERR;
            break;
    }

    if (COMMON_SUCC == Res)
    {
        /* Translate Index to big-endian octet string counter */
        Message[KdfParaPtr->ZByteSize] = (uint8)(Index >> CRYPTO_RIGHT_SHIFT_24_BIT);
        Message[KdfParaPtr->ZByteSize + CRYPTO_OFFSET_1] =
            (uint8)((Index >> CRYPTO_RIGHT_SHIFT_16_BIT) & CRYPTO_MASK_VALUE_FF);
        Message[KdfParaPtr->ZByteSize + CRYPTO_OFFSET_2] =
            (uint8)((Index >> CRYPTO_RIGHT_SHIFT_8_BIT) & CRYPTO_MASK_VALUE_FF);
        Message[KdfParaPtr->ZByteSize + CRYPTO_OFFSET_3] = (uint8)(Index & CRYPTO_MASK_VALUE_FF);
    }
    else
    {
        /* Do nothing */
    }

    return Res;
}

/**
 * @brief      Get the cipher key length through the Cipher mode.
 *
 * @param[out] KeyByteSize: The byte size of ECIES cipher key.
 * @param[in]  CipherMode: The cipher mode of Ecies.
 *
 * @return    uint32: The status of operation Ecies_GetCipherKeyLength.
 * @retval    ECIES_SUCCESS: The operation success.
 * @retval    ECIES_ERR_INVALID_PARA: The parameter is invalid.
 */
static uint32 Ecies_GetCipherKeyLength(uint32 *const KeyByteSize, const Ecies_AesEncType CipherMode)
{
    uint32 Res = ECIES_SUCCESS;

    if (NULL_PTR == KeyByteSize)
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        switch (CipherMode)
        {
            case CRYPT_MODE_AES_CTR_128:
            case CRYPT_MODE_AES_CBC_128:
                *KeyByteSize = ECIES_AES_CMAC_128_KEY_SIZE;
                break;
            case CRYPT_MODE_AES_CTR_192:
            case CRYPT_MODE_AES_CBC_192:
                *KeyByteSize = ECIES_AES_CMAC_192_KEY_SIZE;
                break;
            case CRYPT_MODE_AES_CTR_256:
            case CRYPT_MODE_AES_CBC_256:
                *KeyByteSize = ECIES_AES_CMAC_256_KEY_SIZE;
                break;
            default:
                Res = ECIES_ERR_INVALID_PARA;
                break;
        }
    }

    return Res;
}

/**
 * @brief      Get the AES mode through the cipher mode.
 * @param[out] AesEncConfig: The AES configuration structure to be populated.
 * @param[in]  CipherMode: The cipher mode of ECIES.
 *
 * @return    uint32: The status of operation Ecies_GetAesMode.
 * @retval    ECIES_SUCCESS: The operation success.
 * @retval    ECIES_ERR_INVALID_PARA: The parameter is invalid.
 */
static uint32 Ecies_GetAesMode(Aes_ConfigType *const  AesEncConfig,
                               const Ecies_AesEncType CipherMode)
{
    uint32 Res = ECIES_SUCCESS;

    if (NULL_PTR == AesEncConfig)
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        switch (CipherMode)
        {
            case CRYPT_MODE_AES_CTR_128:
                AesEncConfig->Algo = AES_ALG_AES_128;
                AesEncConfig->CipherMode = AES_MODE_CTR;
                break;
            case CRYPT_MODE_AES_CBC_128:
                AesEncConfig->Algo = AES_ALG_AES_128;
                AesEncConfig->CipherMode = AES_MODE_CBC;
                break;
            case CRYPT_MODE_AES_CTR_192:
                AesEncConfig->Algo = AES_ALG_AES_192;
                AesEncConfig->CipherMode = AES_MODE_CTR;
                break;
            case CRYPT_MODE_AES_CBC_192:
                AesEncConfig->Algo = AES_ALG_AES_192;
                AesEncConfig->CipherMode = AES_MODE_CBC;
                break;
            case CRYPT_MODE_AES_CTR_256:
                AesEncConfig->Algo = AES_ALG_AES_256;
                AesEncConfig->CipherMode = AES_MODE_CTR;
                break;
            case CRYPT_MODE_AES_CBC_256:
                AesEncConfig->Algo = AES_ALG_AES_256;
                AesEncConfig->CipherMode = AES_MODE_CBC;
                break;
            default:
                Res = ECIES_ERR_INVALID_PARA;
                break;
        }
    }
    return Res;
}

/**
 * @brief Get the AES MAC mode and encryption mode.
 *
 * @param[out] AesEncConfig: The AES encryption configuration.
 * @param[out] AesMacConfig: The AES MAC configuration.
 * @param[in]  CipherMode: The cipher mode of ECIES.
 * @param[in]  MacMode: The MAC mode of ECIES.
 *
 * @return    uint32: The status of operation Ecies_GetAesEncMacMode.
 * @retval    ECIES_SUCCESS: The operation success.
 * @retval    ECIES_ERR_INVALID_PARA: The parameter is invalid.
 */
static uint32 Ecies_GetAesEncMacMode(Aes_ConfigType *const  AesEncConfig,
                                     Aes_ConfigType *const  AesMacConfig,
                                     const Ecies_AesEncType CipherMode, const Ecies_MacType MacMode)
{
    uint32 Res;

    /* Check input parameter */
    if ((NULL_PTR == AesEncConfig) || (NULL_PTR == AesMacConfig))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        Res = Ecies_GetAesMode(AesEncConfig, CipherMode);
        if (ECIES_SUCCESS == Res)
        {
            switch (MacMode)
            {
                case MAC_MODE_CMAC_128:
                    AesMacConfig->Algo = AES_ALG_AES_128;
                    AesMacConfig->CipherMode = AES_MODE_CMAC;
                    break;
                case MAC_MODE_CMAC_192:
                    AesMacConfig->Algo = AES_ALG_AES_192;
                    AesMacConfig->CipherMode = AES_MODE_CMAC;
                    break;
                case MAC_MODE_CMAC_256:
                    AesMacConfig->Algo = AES_ALG_AES_256;
                    AesMacConfig->CipherMode = AES_MODE_CMAC;
                    break;
                default:
                    Res = ECIES_ERR_INVALID_PARA;
                    break;
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    return Res;
}

/**
 * @brief      Get the cipher key length through the MAC mode.
 *
 * @param[out] KeyByteSize: The byte size of ECIES MAC key.
 * @param[in]  MacMode: The MAC mode of ECIES.
 *
 * @return    uint32: The status of operation Ecies_GetMacKeyLength.
 * @retval    ECIES_SUCCESS: The operation success.
 * @retval    ECIES_ERR_INVALID_PARA: The parameter is invalid.
 */
static uint32 Ecies_GetMacKeyLength(uint32 *const KeyByteSize, const Ecies_MacType MacMode)
{
    uint32 Res = ECIES_SUCCESS;

    /* Check input parameters */
    if (NULL_PTR == KeyByteSize)
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        switch (MacMode)
        {
            case MAC_MODE_CMAC_128:
                *KeyByteSize = ECIES_AES_CMAC_128_KEY_SIZE;
                break;
            case MAC_MODE_CMAC_192:
                *KeyByteSize = ECIES_AES_CMAC_192_KEY_SIZE;
                break;
            case MAC_MODE_CMAC_256:
                *KeyByteSize = ECIES_AES_CMAC_256_KEY_SIZE;
                break;
            default:
                Res = ECIES_ERR_INVALID_PARA;
                break;
        }
    }

    return Res;
}

/**
 * @brief      ECC point to octet string.
 *
 * @param[out] RPtr: The output octet string.
 * @param[in]  RxPtr: The input x coordinate of ECC point.
 * @param[in]  RyPtr: The input y coordinate of ECC point.
 *
 * @return void
 */
static void Ecies_EccPoint2OctetString(uint8 *const RPtr, const uint8 *const RxPtr,
                                       const uint8 *const RyPtr)
{
    /* Output M = 04||X||Y, X and Y length curve byte size */
    RPtr[0U] = CRYPTO_ECC_POINT_OCTET_STRING_MAGIC;
    Crypto_CpyMem(&(RPtr[1U]), RxPtr, CRYPTO_ECC_KEY_BYTE_SIZE);
    Crypto_CpyMem(&(RPtr[1U + CRYPTO_ECC_KEY_BYTE_SIZE]), RyPtr, CRYPTO_ECC_KEY_BYTE_SIZE);
}

/**
 * @brief      ANSI-X9.63-KDF, calculate key derivation function.
 *
 * @param[in]  KdfParaPtr: The input key derivation parameters.
 * @param[in]  MulUpdateFlag: The update update flag for Hmac_Update.
 * @param[in]  Message: The input message for KDF.
 * @param[out] KeyPtr: The output key data (K).
 * @param[in]  KeyByteSize: The size in bytes of key data.
 *
 * @return    Common_ResultStatusType: ECIES calculate KDF result status.
 * @retval    COMMON_SUCC: The KDF operation success.
 * @retval    COMMON_ERR: The KDF operation failed.
 *
 * @note      This function is used to calculate key derivation function with ANSI-X9.63-KDF.
 */
static Common_ResultStatusType Ecies_CalculateKdf(const Ecies_KdfParaType *const KdfParaPtr,
                                                  const uint32 MulUpdateFlag, uint8 *const Message,
                                                  uint8 *const KeyPtr, const uint32 KeyByteSize)
{
    Common_ResultStatusType Status = COMMON_ERR;
    uint8                   Buf[CRYPTO_HMAC_MAX_DIGEST_BYTE_SIZE];
    uint32                  Index;
    uint32                  HashNum;
    uint32                  DataLen;
    uint32                  AlignByteSize;
    uint32                  HmacBlockSize;
    uint32                  HashByteSize;
    Hmac_ConfigType         Config;
    uint32                  HmacCopySize;

    /* Check input parameters */
    if ((NULL_PTR == KdfParaPtr) || (NULL_PTR == Message) || (NULL_PTR == KeyPtr))
    {
        Status = COMMON_ERR;
    }
    else
    {
        HashByteSize = Crypto_GetHashDigestSize(KdfParaPtr->HashMode);
        /* Calculate how many times the hash function needs to be called */
        HashNum = ((KeyByteSize + HashByteSize) - 1U) / HashByteSize;

        /* K = K1||K2||...||K[hashnum] */
        for (Index = 0U; Index < HashNum; Index++)
        {
            Crypto_CpyMem(Message, KdfParaPtr->ZPtr, KdfParaPtr->ZByteSize);

            Status = Ecies_ConfigHmacCnt(KdfParaPtr, Index, &Config, Message);
            if (COMMON_SUCC == Status)
            {
                /* Compute Ki = Hash(Z||Counter||[SharedInfo]) */
                Status = Hmac_Start(&Config);

                if (COMMON_SUCC == Status)
                {
                    if (0U == MulUpdateFlag)
                    {
                        DataLen = (KdfParaPtr->ZByteSize + CRYPTO_WORD_SIZE) +
                                  KdfParaPtr->SharedInfoByteSize;
                        Status = Hmac_Update(Message, DataLen, Config.Algorithm);
                    }
                    else
                    {
                        HmacBlockSize = Ecies_GetHmacBlockByteSize(KdfParaPtr->HashMode);
                        AlignByteSize = HmacBlockSize - KdfParaPtr->ZByteSize - CRYPTO_WORD_SIZE;
                        DataLen = KdfParaPtr->SharedInfoByteSize - AlignByteSize;
                        Status = Hmac_Update(Message, HmacBlockSize, Config.Algorithm);
                        if (COMMON_SUCC == Status)
                        {
                            Status = Hmac_Update(&(KdfParaPtr->SharedInfoPtr[AlignByteSize]),
                                                 DataLen, Config.Algorithm);
                        }
                        else
                        {
                            Status = COMMON_ERR;
                        }
                    }

                    if (COMMON_SUCC == Status)
                    {
                        Status = Hmac_Finish(Buf, Config.Algorithm);
                        if (COMMON_SUCC == Status)
                        {
                            /* Copy the last key block to the buffer */
                            HmacCopySize = ((KeyByteSize - (Index * HashByteSize)) > HashByteSize)
                                               ? HashByteSize
                                               : (KeyByteSize - (Index * HashByteSize));
                            Crypto_CpyMem(&KeyPtr[(Index * HashByteSize)], Buf, HmacCopySize);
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
                else
                {
                    /* Do nothing */
                }
            }
            else
            {
                /* Do nothing */
            }
            if (COMMON_SUCC != Status)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
    }

    return Status;
}

/**
 * @brief      ANSI-X9.63-KDF, key derivation function corresponding to sec1-v2.
 *
 * @param[in]  KdfParaPtr: The input key derivation parameters.
 * @param[out] KeyPtr: The output key data (K).
 * @param[in]  KeyByteSize: The size in bytes of key data.
 *
 * @return     uint32: Status of operation.
 * @retval     ECIES_SUCCESS: The operation succeeds.
 * @retval     ECIES_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECIES_ERR_KDF: The key derivation function error.
 */
static uint32 Ecies_AnsiKdf(const Ecies_KdfParaType *const KdfParaPtr, uint8 *const KeyPtr,
                            const uint32 KeyByteSize)
{
    uint32                  Res;
    Common_ResultStatusType Status;
    uint8                   Message[CRYPTO_HMAC_MAX_BLOCK_BYTE_SIZE];
    uint32                  MulUpdateFlag;
    uint32                  AlignByteSize;
    uint32                  HmacBlockSize;

    /* Check input parameters */
    if ((NULL_PTR == KdfParaPtr) || (NULL_PTR == KeyPtr))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        HmacBlockSize = Ecies_GetHmacBlockByteSize(KdfParaPtr->HashMode);
        if ((NULL_PTR == KdfParaPtr->SharedInfoPtr) || (0U == KdfParaPtr->SharedInfoByteSize))
        {
            MulUpdateFlag = 0U;
        }
        else if (KdfParaPtr->SharedInfoByteSize <=
                 (HmacBlockSize - KdfParaPtr->ZByteSize - ECIES_MAGIC_NUM_SIZE))
        {
            MulUpdateFlag = 0U;
            Crypto_CpyMem(&Message[KdfParaPtr->ZByteSize + ECIES_MAGIC_NUM_SIZE],
                          KdfParaPtr->SharedInfoPtr, KdfParaPtr->SharedInfoByteSize);
        }
        else
        {
            MulUpdateFlag = 1U;
            AlignByteSize = (uint32)(HmacBlockSize - KdfParaPtr->ZByteSize - ECIES_MAGIC_NUM_SIZE);
            Crypto_CpyMem(&Message[KdfParaPtr->ZByteSize + ECIES_MAGIC_NUM_SIZE],
                          KdfParaPtr->SharedInfoPtr, AlignByteSize);
        }

        Status = Ecies_CalculateKdf(KdfParaPtr, MulUpdateFlag, Message, KeyPtr, KeyByteSize);
        if (COMMON_SUCC == Status)
        {
            Res = ECIES_SUCCESS;
        }
        else
        {
            Res = ECIES_ERR_KDF;
        }
    }

    return Res;
}

/**
 * @brief        Ecies_ExtractPublicKeyPoint, the ECIES start calculates decryption key
 *               and MAC key operation function.
 *
 * @param[in]    DecParaPtr: The ECIES decryption parameters.
 * @param[out]   Rx: The output Rx data of public key point.
 * @param[out]   Ry: The output Ry data of public key point.
 *
 * @return   uint32: Status of operation Ecies_ExtractPublicKeyPoint.
 * @retval   ECIES_SUCCESS: The operation succeeds.
 * @retval   ECIES_ERR_INVALID_PARA: The parameter is invalid.
 * @retval   ECIES_ERR_INVALID_INPUT: The input invalid error.
 */
static uint32 Ecies_ExtractPublicKeyPoint(const Ecies_DecSharedKeyParaType *const DecParaPtr,
                                          uint8 *const Rx, uint8 *const Ry)
{
    uint32       Res = ECIES_SUCCESS;
    const uint8 *RValuePtr;

    /* Check input parameters, the curve id shall be ECC curve. */
    if ((NULL_PTR == DecParaPtr) || (NULL_PTR == DecParaPtr->DPtr) ||
        (NULL_PTR == DecParaPtr->CiphertextPtr) ||
        (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == DecParaPtr->CurveId))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        /* Step 1: Check RInt, the leftmost octet of C is 0x04 */
        RValuePtr = DecParaPtr->CiphertextPtr;
        if (CRYPTO_ECC_POINT_OCTET_STRING_MAGIC != (uint32)(*RValuePtr))
        {
            Res = ECIES_ERR_INVALID_INPUT;
        }
        else
        {
            /*
             * Step 2-3: Convert octet string R' to an elliptic curve point R=(Rx, Ry).
             *           R is a valid elliptic curve public key which generated uses the
             *           method specified in Section 3.2.1 of spec sec1-v2.pdf.
             */
            Crypto_CpyMem(Rx, &(DecParaPtr->CiphertextPtr[1]), CRYPTO_ECC_KEY_BYTE_SIZE);
            Crypto_CpyMem(Ry, &(DecParaPtr->CiphertextPtr[(1U + CRYPTO_ECC_KEY_BYTE_SIZE)]),
                          CRYPTO_ECC_KEY_BYTE_SIZE);
        }
    }

    return Res;
}

/**
 * @brief        Ecies_ReadOutputEncryptSharedKey, the ECIES calculates encryption key and MAC key
 *               operation function.
 *
 * @param[in]    EncParaPtr: The ECIES encryption calculate shared key parameters.
 * @param[out]   CipherKeyPtr: The output AES cipher key.
 * @param[inout] CipherKeyByteSizePtr: In input, AES cipher key buffer size.
 *                                  In output, size in bytes of AES cipher key.
 * @param[out]   MacKeyPtr: The output MAC key.
 * @param[inout] MacKeyByteSizePtr: In input, MAC key buffer size.
 *                                  In output, size in bytes of MAC key.
 *
 * @return   uint32: Status of operation Ecies_CalculateEncryptSharedKey.
 * @retval   ECIES_SUCCESS: The operation succeeds.
 * @retval   ECIES_ERR_INVALID_PARA: The parameter is invalid.
 * @retval   ECIES_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval   ECIES_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval   ECIES_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval   ECIES_ERR_INVALID_INPUT: The input invalid error.
 * @retval   ECIES_ERR_KDF: The key derivation function error.
 */
static uint32 Ecies_CalculateEncryptSharedKey(const Ecies_EncSharedKeyParaType *const EncParaPtr,
                                              uint8 *const                            CipherKeyPtr,
                                              uint32 *const CipherKeyByteSizePtr,
                                              uint8 *const  MacKeyPtr,
                                              uint32 *const MacKeyByteSizePtr)
{
    uint32            Res;
    uint8             Z[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8             RValuePtr[ECIES_MAX_R_BYTE_SIZE];
    uint8             K[ECIES_MAX_R_BYTE_SIZE] = {0};
    uint32            EccKeyByteSize;
    uint32            KdfKeyByteSize;
    uint32            EncKeyByteSize;
    uint32            MacKeyByteSize;
    uint32            RLen;
    Ecdh_ParaType     EcdhPara;
    Ecies_KdfParaType KdfPara;

    /* Check input parameters */
    if ((NULL_PTR == EncParaPtr) || (NULL_PTR == EncParaPtr->RPtr) ||
        (NULL_PTR == EncParaPtr->RIntByteSizePtr) || (NULL_PTR == CipherKeyPtr) ||
        (NULL_PTR == CipherKeyByteSizePtr) || (NULL_PTR == MacKeyPtr) ||
        (NULL_PTR == MacKeyByteSizePtr) ||
        (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == EncParaPtr->CurveId))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        /* Get EncKeyByteSize and MacKeyByteSize */
        Res = Ecies_GetCipherKeyLength(&EncKeyByteSize, EncParaPtr->CipherMode);
        Res |= Ecies_GetMacKeyLength(&MacKeyByteSize, EncParaPtr->MacMode);
        if (ECIES_SUCCESS == Res)
        {
            /* Step 2: Convert R to an octet string R' */
            Ecies_EccPoint2OctetString(RValuePtr, EncParaPtr->RxPtr, EncParaPtr->RyPtr);
            RLen = ECIES_MAX_R_BYTE_SIZE;

            /* Check input buffer size */
            if (RLen > *(EncParaPtr->RIntByteSizePtr))
            {
                Res = ECIES_ERR_INVALID_INPUT;
            }
            else
            {
                /* Step 3-4: calculate shared key P = d*R, and get Z = Px */
                EcdhPara.CurveId = EncParaPtr->CurveId;
                EcdhPara.DPtr = EncParaPtr->KPtr;
                EcdhPara.QxPtr = EncParaPtr->QxPtr;
                EcdhPara.QyPtr = EncParaPtr->QyPtr;
                Res = Ecdh_CalculateSharedKey(&EcdhPara, Z);
                if (ECDH_SUCCESS != Res)
                {
                    /* Convert result status */
                    Res = Ecies_HandleErrorCode(Res);
                }
                else
                {
                    /* Step 5: Key derivation KDF, k = KDF(z) */
                    EccKeyByteSize = CRYPTO_ECC_KEY_BYTE_SIZE;
                    KdfKeyByteSize = EncKeyByteSize + MacKeyByteSize;
                    KdfPara.ZPtr = Z;
                    KdfPara.ZByteSize = EccKeyByteSize;
                    KdfPara.SharedInfoPtr = EncParaPtr->ShareInfo1;
                    KdfPara.SharedInfoByteSize = EncParaPtr->ShareInfo1ByteSize;
                    KdfPara.HashMode = EncParaPtr->HashMode;
                    Res = Ecies_AnsiKdf(&KdfPara, K, KdfKeyByteSize);
                    if (ECIES_SUCCESS == Res)
                    {
                        /* Step 6: get Ek and Mk */
                        Crypto_CpyMem(CipherKeyPtr, K, EncKeyByteSize);
                        *CipherKeyByteSizePtr = EncKeyByteSize;
                        Crypto_CpyMem(MacKeyPtr, &(K[EncKeyByteSize]), MacKeyByteSize);
                        *MacKeyByteSizePtr = MacKeyByteSize;

                        /* Get R' */
                        Crypto_CpyMem(EncParaPtr->RPtr, RValuePtr, RLen);
                        *(EncParaPtr->RIntByteSizePtr) = RLen;
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return Res;
}

/**
 * @brief        Ecies_ReadOutputDecryptSharedKey, the ECIES calculates decryption key and MAC key
 *               operation function.
 *
 * @param[in]    DecParaPtr: The ECIES decryption parameters.
 * @param[out]   CipherKeyPtr: The output cipher key.
 * @param[out]   CipherKeyByteSizePtr: In input, cipher key buffer size.
 *                                  In output, Size in bytes of cipher key.
 * @param[out]   MacKeyPtr: The output MAC key.
 * @param[out]   MacKeyByteSizePtr: In input, MAC key buffer size.
 *                                  In output, Size in bytes of MAC key.
 *
 * @return   uint32: Status of operation Ecies_CalculateDecryptSharedKey.
 * @retval   ECIES_SUCCESS: The operation succeeds.
 * @retval   ECIES_ERR_INVALID_PARA: The parameter is invalid.
 * @retval   ECIES_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval   ECIES_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval   ECIES_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval   ECIES_ERR_INVALID_INPUT: The input invalid error.
 * @retval   ECIES_ERR_KDF: The key derivation function error.
 */
static uint32 Ecies_CalculateDecryptSharedKey(const Ecies_DecSharedKeyParaType *const DecParaPtr,
                                              uint8 *const                            CipherKeyPtr,
                                              uint32 *const CipherKeyByteSizePtr,
                                              uint8 *const  MacKeyPtr,
                                              uint32 *const MacKeyByteSizePtr)
{
    uint32            Res;
    uint8             K[ECIES_MAX_R_BYTE_SIZE] = {0};
    uint8             Z[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint32            EccKeyByteSize;
    uint32            KdfKeyByteSize;
    uint32            DecKeyByteSize;
    uint32            MacKeyByteSize;
    uint8             Rx[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8             Ry[CRYPTO_ECC_KEY_BYTE_SIZE];
    Ecdh_ParaType     EcdhPara;
    Ecies_KdfParaType KdfPara;

    /* Check parameters */
    if ((NULL_PTR == DecParaPtr) || (NULL_PTR == DecParaPtr->DPtr) ||
        (NULL_PTR == DecParaPtr->CiphertextPtr) || (NULL_PTR == CipherKeyPtr) ||
        (NULL_PTR == CipherKeyByteSizePtr) || (NULL_PTR == MacKeyPtr) ||
        (NULL_PTR == MacKeyByteSizePtr) ||
        (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == DecParaPtr->CurveId))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        /* Get EncKeyByteSize and MacKeyByteSize */
        Res = Ecies_GetCipherKeyLength(&DecKeyByteSize, DecParaPtr->CipherMode);
        Res |= Ecies_GetMacKeyLength(&MacKeyByteSize, DecParaPtr->MacMode);
        if (ECIES_SUCCESS == Res)
        {
            /* Step 4-5: calculate shared key P = d*R, and get Z = Px */
            Res = Ecies_ExtractPublicKeyPoint(DecParaPtr, Rx, Ry);
            if (ECIES_SUCCESS != Res)
            {
                Res = ECIES_ERR_INVALID_INPUT;
            }
            else
            {
                EcdhPara.CurveId = DecParaPtr->CurveId;
                EcdhPara.DPtr = DecParaPtr->DPtr;
                EcdhPara.QxPtr = Rx;
                EcdhPara.QyPtr = Ry;
                Res = Ecdh_CalculateSharedKey(&EcdhPara, Z);
                if (ECDH_SUCCESS != Res)
                {
                    /* Convert result status */
                    Res = Ecies_HandleErrorCode(Res);
                }
                else
                {
                    /* Step 6: Key derivation KDF, k = KDF(z) */
                    EccKeyByteSize = CRYPTO_ECC_KEY_BYTE_SIZE;
                    KdfKeyByteSize = DecKeyByteSize + MacKeyByteSize;
                    KdfPara.ZPtr = Z;
                    KdfPara.ZByteSize = EccKeyByteSize;
                    KdfPara.SharedInfoPtr = DecParaPtr->ShareInfo1;
                    KdfPara.SharedInfoByteSize = DecParaPtr->ShareInfo1ByteSize;
                    KdfPara.HashMode = DecParaPtr->HashMode;
                    Res = Ecies_AnsiKdf(&KdfPara, K, KdfKeyByteSize);
                    if (ECIES_SUCCESS == Res)
                    {
                        /* Step 7: get Ek and Mk */
                        Crypto_CpyMem(CipherKeyPtr, (const uint8 *)K, DecKeyByteSize);
                        *CipherKeyByteSizePtr = DecKeyByteSize;
                        Crypto_CpyMem(MacKeyPtr, &K[DecKeyByteSize], MacKeyByteSize);
                        *MacKeyByteSizePtr = MacKeyByteSize;
                    }
                    else
                    {
                        /* Do nothing */
                    }
                }
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return Res;
}

/**
 * @brief        Ecies_CalculateCmac, the ECIES calculates decryption MAC value function.
 *
 * @param[in]    KmuConfig: Kmu key information definition.
 *               The length of the key shall be 16/24/32 bytes(Only 16 bytes in burst mode)
 * @param[in]    Config: The cipher configuration.
 * @param[in]    ShareInfo2Ptr: The shared info2 for decryption.
 * @param[in]    ShareInfo2Byte: Size in byte of shared info2.
 * @param[inout] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *               encryption/decryption/mac calculation.
 *               The TagLen is an element of [1, 16].
 *
 * @return    Common_ResultStatusType: Operation execution status.
 * @retval    COMMON_SUCC:  ECIES decryption CMAC calculation completed successfully.
 * @retval    COMMON_ERR:   ECIES decryption CMAC calculation completed failed.
 */
static Common_ResultStatusType Ecies_CalculateCmac(const Kmu_KeyInfoType *const KmuConfig,
                                                   const Aes_ConfigType *const  Config,
                                                   const uint8 *const           ShareInfo2Ptr,
                                                   const uint32                 ShareInfo2Byte,
                                                   Aes_CryptDataType *const     CryptDataStruct)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == KmuConfig) || (NULL_PTR == Config) || (NULL_PTR == CryptDataStruct) ||
        (NULL_PTR == CryptDataStruct->Tag) || (0U == (uint32)(CryptDataStruct->TagLen)) ||
        (AES_BLOCKSIZE_IN_BYTES < (uint32)(CryptDataStruct->TagLen)) ||
        (AES_MODE_CMAC != (Config->CipherMode)))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Ret = Aes_StartCmac(KmuConfig, Config);
        if (COMMON_SUCC == Ret)
        {
            Ret = Aes_UpdateCmac(CryptDataStruct->InText, CryptDataStruct->TextLen);
            if ((COMMON_SUCC == Ret) && (NULL_PTR != ShareInfo2Ptr) && (0U != ShareInfo2Byte))
            {
                CryptDataStruct->InText = ShareInfo2Ptr;
                CryptDataStruct->TextLen = ShareInfo2Byte;
                Ret = Aes_UpdateCmac(CryptDataStruct->InText, CryptDataStruct->TextLen);
            }
            else
            {
                /* Do nothing */
            }
            if (COMMON_SUCC == Ret)
            {
                Ret = Aes_FinishCmac(CryptDataStruct->Tag, CryptDataStruct->TagLen);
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

    return Ret;
}

/** @} end of group Ecies_Private_FunctionDefinition */

/** @defgroup Ecies_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Ecies_EncryptMessage, the ECIES encryption operation function.
 *
 * @param[in]    EncParaPtr: The ECIES encryption parameters.
 * @param[in]    MessagePtr: The input message (M) is plaintext message.
 * @param[in]    MByteSize: Size in bytes of input message.
 * @param[out]   CiphertextPtr: The output encrypted message.
 * @param[inout] CByteSizePtr:  Size in bytes of output encrypted message.
 *
 * @return     uint32: Status of operation Ecies_EncryptMessage.
 * @retval     ECIES_SUCCESS: The operation succeeds.
 * @retval     ECIES_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECIES_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECIES_ERR_TRNG: The TRNG random generation error.
 * @retval     ECIES_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECIES_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval     ECIES_ERR_ENCRYPT: The encryption error.
 *
 * @note       The ECIES encryption operation can not use internal KMU key.
 */
uint32 Ecies_EncryptMessage(const Ecies_CipherParaType *const EncParaType,
                            const uint8 *const MessagePtr, const uint32 MByteSize,
                            uint8 *const CiphertextPtr, uint32 *const CByteSizePtr)
{
    uint32                     Res;
    Common_ResultStatusType    Ret;
    uint8                      SubCiphertextPtr[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8                      SubMacPtr[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8                      RValue[ECIES_MAX_R_BYTE_SIZE] = {0};
    uint8                      DValue[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8                      RxValue[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8                      RyValue[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint32                     SubCipherByteSize = CRYPTO_ECC_KEY_MAX_BYTE_SIZE;
    uint32                     SubMacKByteSize = CRYPTO_ECC_KEY_MAX_BYTE_SIZE;
    uint32                     RIntByteSize;
    Aes_ConfigType             AesConfig;
    Aes_ConfigType             AesMacConfig;
    Kmu_KeyInfoType            KmuKeyInfo;
    Aes_CryptDataType          AesCryptData;
    Ecies_EncSharedKeyParaType EciesEncShareKeyPara;

    if ((NULL_PTR == EncParaType) || (NULL_PTR == MessagePtr) || (NULL_PTR == CiphertextPtr) ||
        (NULL_PTR == CByteSizePtr) || (NULL_PTR == EncParaType->Qvx) ||
        (NULL_PTR == EncParaType->Qvy) || (0U == MByteSize) ||
        ((NULL_PTR == EncParaType->ShareInfo1Ptr) && (0U != EncParaType->SharedInfo1ByteSize)) ||
        ((NULL_PTR == EncParaType->ShareInfo2Ptr) && (0U != EncParaType->SharedInfo2ByteSize)) ||
        (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == EncParaType->CurveId))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        Res = Ecies_GetAesEncMacMode(&AesConfig, &AesMacConfig, EncParaType->CipherMode,
                                     EncParaType->MacMode);
        if (Res == ECIES_SUCCESS)
        {
            Res = EccKeyPair_Generate(EncParaType->CurveId, CRYPTO_ECC_KEY_BYTE_SIZE, DValue,
                                      RxValue, RyValue);
            if (Res == ECC_KEY_PAIR_SUCCESS)
            {
                RIntByteSize = ECIES_MAX_R_BYTE_SIZE;
                EciesEncShareKeyPara.CipherMode = EncParaType->CipherMode;
                EciesEncShareKeyPara.CurveId = EncParaType->CurveId;
                EciesEncShareKeyPara.KPtr = DValue;
                EciesEncShareKeyPara.MacMode = EncParaType->MacMode;
                EciesEncShareKeyPara.QxPtr = EncParaType->Qvx;
                EciesEncShareKeyPara.QyPtr = EncParaType->Qvy;
                EciesEncShareKeyPara.RIntByteSizePtr = &RIntByteSize;
                EciesEncShareKeyPara.RPtr = RValue;
                EciesEncShareKeyPara.RxPtr = RxValue;
                EciesEncShareKeyPara.RyPtr = RyValue;
                EciesEncShareKeyPara.ShareInfo1 = EncParaType->ShareInfo1Ptr;
                EciesEncShareKeyPara.ShareInfo1ByteSize = EncParaType->SharedInfo1ByteSize;
                EciesEncShareKeyPara.HashMode = EncParaType->HashMode;

                /** Step 1-4. 1. Calculate the Rx, Ry and the private k.
                 *            2. Concat the 04 || Rx || Ry to RInt.
                 *            3. Calculate the share kQv value of U, V with ECDH.
                 *            4. Generate the EK and MK with the ANSI x9.63 algorithm.
                 */
                Res = Ecies_CalculateEncryptSharedKey(&EciesEncShareKeyPara, SubCiphertextPtr,
                                                      &SubCipherByteSize, SubMacPtr,
                                                      &SubMacKByteSize);
                if (ECIES_SUCCESS == Res)
                {
                    Crypto_CpyMem(CiphertextPtr, (const uint8 *)RValue, RIntByteSize);
                    *CByteSizePtr = RIntByteSize;

                    /* Step 5. Encrypt the message and generate the MAC value. */
                    /* Step 5.1 Encrypt the message. */
                    AesConfig.Iv = EncParaType->Iv;
                    AesConfig.IvLen = AES_BLOCKSIZE_IN_BYTES;
                    AesConfig.InEndianMode = AES_ENDIAN_BIG;
                    AesConfig.OutEndianMode = AES_ENDIAN_BIG;
                    AesConfig.Opt = AES_ENCRYPTION;
                    KmuKeyInfo.KeyUsageType = KMU_EXTERNAL_KEY;
                    KmuKeyInfo.KeyPtr = SubCiphertextPtr;
                    KmuKeyInfo.KeyLen = SubCipherByteSize;
                    KmuKeyInfo.KeyBank = 0U;
                    KmuKeyInfo.KeyId = 0U;
                    KmuKeyInfo.CmdType = KMU_NORMAL_CMD;
                    KmuKeyInfo.OpMode = KMU_SHE_ENCRYPT;
                    KmuKeyInfo.XtsDataKeyBank = 0U;
                    KmuKeyInfo.XtsDataKeyId = 0U;
                    KmuKeyInfo.KeyType = KMU_ZHX_AES;
                    AesCryptData.InText = MessagePtr;
                    AesCryptData.OutText = &CiphertextPtr[RIntByteSize];
                    AesCryptData.TextLen = MByteSize;
                    AesCryptData.Aad = NULL_PTR;
                    AesCryptData.AadLen = 0U;
                    AesCryptData.Tag = NULL_PTR;
                    AesCryptData.TagLen = 0U;
                    Ret = Aes_Crypt(&KmuKeyInfo, &AesConfig, &AesCryptData);
                    if (Ret == COMMON_SUCC)
                    {
                        *CByteSizePtr = *CByteSizePtr + MByteSize;

                        /* Step 5.2 Compute the tag of EK || ShareInfo2 */
                        AesCryptData.TextLen = MByteSize;
                        AesMacConfig.Iv = NULL_PTR;
                        AesMacConfig.IvLen = 0U;
                        AesMacConfig.InEndianMode = AES_ENDIAN_BIG;
                        AesMacConfig.OutEndianMode = AES_ENDIAN_BIG;
                        AesMacConfig.Opt = AES_ENCRYPTION;
                        AesCryptData.InText = &CiphertextPtr[RIntByteSize];
                        KmuKeyInfo.KeyPtr = SubMacPtr;
                        KmuKeyInfo.KeyLen = SubMacKByteSize;
                        AesCryptData.Tag = &CiphertextPtr[RIntByteSize + MByteSize];
                        AesCryptData.TagLen = ECIES_TAG_SIZE;
                        Ret = Ecies_CalculateCmac(&KmuKeyInfo, &AesMacConfig,
                                                  EncParaType->ShareInfo2Ptr,
                                                  EncParaType->SharedInfo2ByteSize, &AesCryptData);
                        if (Ret == COMMON_SUCC)
                        {
                            *CByteSizePtr = (uint32)(*CByteSizePtr + ECIES_TAG_SIZE);
                        }
                        else
                        {
                            Res = ECIES_ERR_MAC;
                        }
                    }
                    else
                    {
                        Res = ECIES_ERR_ENCRYPT;
                    }
                }
                else
                {
                    /* Do nothing */
                }
            }
            else
            {
                Res = Ecies_HandleErrorCode(Res);
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    return Res;
}

/**
 * @brief      Ecies_DecryptMessage, the ECIES decryption operation function.
 *
 * @param[in]  DecParaType: The ECIES Decryption parameters.
 * @param[in]  CiphertextPtr: The input ciphertext message.
 * @param[in]  CByteSize: Size in bytes of input ciphertext message.
 * @param[out] MessagePtr: The output plaintext message.
 * @param[inout] MByteSizePtr: In input, message buffer size.
 *                             In output, Size in bytes of output plaintext message
 *
 * @return     uint32: Status of operation Ecies_DecryptMessage.
 * @retval     ECIES_SUCCESS: The operation succeeds.
 * @retval     ECIES_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECIES_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECIES_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECIES_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval     ECIES_ERR_DECRYPT: The decryption error.
 *
 * @note       The ECIES Decryption operation can not use internal KMU key.
 */
uint32 Ecies_DecryptMessage(const Ecies_CipherParaType *const DecParaPtr,
                            uint8 *const CiphertextPtr, const uint32 CByteSize,
                            uint8 *const MessagePtr, uint32 *const MByteSizePtr)
{
    Common_ResultStatusType    Ret;
    uint32                     Res;
    sint32                     CmpRes;
    uint8                      TagValue[ECIES_TAG_SIZE];
    uint8                      EdPtr[ECIES_MAX_ED_BYTE_SIZE];
    uint8                      SubCipherKeyPtr[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint8                      SubMacKeyPtr[CRYPTO_ECC_KEY_BYTE_SIZE];
    uint32                     SubCipherKByteSize = 0U;
    uint32                     SubMacKByteSize = 0U;
    uint8                      EmOffset;
    Aes_ConfigType             AesConfig;
    Aes_ConfigType             AesMacConfig;
    Kmu_KeyInfoType            KmuKeyInfo;
    Aes_CryptDataType          AesCryptData;
    Ecies_DecSharedKeyParaType EciesDecShareKeyPara;

    if ((DecParaPtr == NULL_PTR) || (NULL_PTR == CiphertextPtr) ||
        (CByteSize < (ECIES_TAG_SIZE + ECIES_MAX_R_BYTE_SIZE)) || (NULL_PTR == MessagePtr) ||
        (NULL_PTR == MByteSizePtr) || (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == DecParaPtr->CurveId) ||
        ((NULL_PTR == DecParaPtr->ShareInfo2Ptr) && (0U != DecParaPtr->SharedInfo2ByteSize)) ||
        ((NULL_PTR == DecParaPtr->ShareInfo1Ptr) && (0U != DecParaPtr->SharedInfo1ByteSize)))
    {
        Res = ECIES_ERR_INVALID_PARA;
    }
    else
    {
        Res = Ecies_GetAesEncMacMode(&AesConfig, &AesMacConfig, DecParaPtr->CipherMode,
                                     DecParaPtr->MacMode);
        /* Step 1. Covert the R to the Qx, Qy info from the Ciphertext. */
        if (ECIES_SUCCESS == Res)
        {
            EciesDecShareKeyPara.CByteSize = CByteSize;
            EciesDecShareKeyPara.CipherMode = DecParaPtr->CipherMode;
            EciesDecShareKeyPara.CiphertextPtr = CiphertextPtr;
            EciesDecShareKeyPara.CurveId = DecParaPtr->CurveId;
            EciesDecShareKeyPara.DPtr = DecParaPtr->DPtr;
            EciesDecShareKeyPara.HashMode = DecParaPtr->HashMode;
            EciesDecShareKeyPara.MacMode = DecParaPtr->MacMode;
            EciesDecShareKeyPara.ShareInfo1 = DecParaPtr->ShareInfo1Ptr;
            EciesDecShareKeyPara.ShareInfo1ByteSize = DecParaPtr->SharedInfo1ByteSize;
            Res = Ecies_CalculateDecryptSharedKey(&EciesDecShareKeyPara, SubCipherKeyPtr,
                                                  &SubCipherKByteSize, SubMacKeyPtr,
                                                  &SubMacKByteSize);
            EmOffset = ECIES_MAX_R_BYTE_SIZE;
            *MByteSizePtr = (uint32)(CByteSize - EmOffset - ECIES_TAG_SIZE);
            if (ECIES_SUCCESS == Res)
            {
                AesMacConfig.InEndianMode = AES_ENDIAN_BIG;
                AesMacConfig.OutEndianMode = AES_ENDIAN_BIG;
                AesMacConfig.IvLen = 0U;
                AesMacConfig.Iv = NULL_PTR;
                AesMacConfig.Opt = AES_ENCRYPTION;
                KmuKeyInfo.KeyUsageType = KMU_EXTERNAL_KEY;
                KmuKeyInfo.KeyPtr = SubMacKeyPtr;
                KmuKeyInfo.KeyLen = SubMacKByteSize;
                KmuKeyInfo.KeyBank = 0U;
                KmuKeyInfo.KeyId = 0U;
                KmuKeyInfo.CmdType = KMU_NORMAL_CMD;
                KmuKeyInfo.OpMode = KMU_SHE_ENCRYPT;
                KmuKeyInfo.XtsDataKeyBank = 0U;
                KmuKeyInfo.XtsDataKeyId = 0U;
                KmuKeyInfo.KeyType = KMU_ZHX_AES;
                AesCryptData.InText = &CiphertextPtr[EmOffset];
                AesCryptData.TextLen = *MByteSizePtr;
                AesCryptData.Tag = TagValue;
                AesCryptData.TagLen = ECIES_TAG_SIZE;
                AesCryptData.Aad = NULL_PTR;
                AesCryptData.AadLen = 0U;
                AesCryptData.OutText = NULL_PTR;
                Ret = Ecies_CalculateCmac(&KmuKeyInfo, &AesMacConfig, DecParaPtr->ShareInfo2Ptr,
                                          DecParaPtr->SharedInfo2ByteSize, &AesCryptData);
                if (COMMON_SUCC == Ret)
                {
                    Crypto_CpyMem(EdPtr, &CiphertextPtr[EmOffset + (*MByteSizePtr)],
                                  ECIES_TAG_SIZE);
                    CmpRes = Crypto_CmpOctetString(TagValue, EdPtr, ECIES_TAG_SIZE);
                    if (0 == CmpRes)
                    {
                        /* Step 6. Decrypt the message. */
                        AesConfig.Iv = DecParaPtr->Iv;
                        AesConfig.IvLen = AES_BLOCKSIZE_IN_BYTES;
                        AesConfig.InEndianMode = AES_ENDIAN_BIG;
                        AesConfig.OutEndianMode = AES_ENDIAN_BIG;
                        AesConfig.Opt = AES_DECRYPTION;
                        AesCryptData.InText = &CiphertextPtr[EmOffset];
                        AesCryptData.TextLen = *MByteSizePtr;
                        AesCryptData.OutText = MessagePtr;
                        AesCryptData.Aad = NULL_PTR;
                        AesCryptData.AadLen = 0U;
                        KmuKeyInfo.KeyPtr = SubCipherKeyPtr;
                        KmuKeyInfo.KeyLen = SubCipherKByteSize;
                        Ret = Aes_Crypt(&KmuKeyInfo, &AesConfig, &AesCryptData);
                        if (Ret == COMMON_SUCC)
                        {
                            Res = ECIES_SUCCESS;
                        }
                        else
                        {
                            Res = ECIES_ERR_DECRYPT;
                        }
                    }
                    else
                    {
                        Res = ECIES_ERR_MAC;
                    }
                }
                else
                {
                    Res = ECIES_ERR_MAC;
                }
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
    return Res;
}

/** @} end of group Ecies_Public_FunctionDefinition */

/** @} end of group ECIES */

/** @} end of group Z20K148MS_Peripheral_Driver */
