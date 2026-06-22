/**************************************************************************************************/
/**
 * @file      : Ecdsa.h
 * @brief     : ECDSA module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef ECDSA_H
#define ECDSA_H

#include "CryptoCommon.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECDSA
 *  @{
 */

/** @defgroup Ecdsa_Public_MacroDefinition
 *  @{
 */

/**
 * @brief ECDSA ecc curve key size macro definition
 */
#define ECDSA_ECC_P256_KEY_WORD_SIZE (8U)
#define ECDSA_ECC_P256_KEY_BYTE_SIZE (32U)

/**
 * @brief ECDSA hash byte size macro definition
 */
#define ECDSA_HASH_MAX_BYTE_SIZE (64U)

/**
 * @brief ECDSA result status macro definition
 */
#define ECDSA_SUCCESS               (0x00U) /*!< ECDSA operation success type */
#define ECDSA_ERR_INVALID_PARA      (0x20U) /*!< ECDSA parameter invalid error type */
#define ECDSA_ERR_INVALID_KEY       (0x21U) /*!< ECDSA key invalid error type */
#define ECDSA_ERR_ECC_SINGLE_BIT    (0x22U) /*!< ECDSA ECC single bit error type */
#define ECDSA_ERR_ECC_MULTI_BIT     (0x23U) /*!< ECDSA ECC multi bit error type */
#define ECDSA_ERR_INVALID_SIGNATURE (0x24U) /*!< ECDSA signature invalid error type */
#define ECDSA_ERR_HASH              (0x25U) /*!< ECDSA HASH error type */
#define ECDSA_ERR_TRNG              (0x26U) /*!< ECDSA TRNG error type */
#define ECDSA_ERR_INVALID_R_OR_S    (0x27U) /*!< ECDSA R or S invalid error type */
#define ECDSA_ERR_OPERATION_TIMEOUT (0x28U) /*!< ECDSA operation timeout error type  */

/**
 * @brief ECDSA hash byte size macro definition
 */
#define ECDSA_SHA2_256_HASH_BYTE_SIZE (32U)
#define ECDSA_SHA2_384_HASH_BYTE_SIZE (48U)
#define ECDSA_SHA2_512_HASH_BYTE_SIZE (64U)

/** @} end of group Ecdsa_Public_MacroDefinition */

/** @defgroup Ecdsa_Public_TypeDefinition
 *  @{
 */

/**
 * @brief ECDSA signature parameters struct type definition
 */
typedef struct
{
    Crypto_HashModeType HashMode;      /*!< The HASH mode for ECDSA signature */
    uint32              CurveId;       /*!< The id of ecc curve */
    const uint8        *DPtr;          /*!< The input private key (d) */
    const uint8        *EkPtr;         /*!< The input ephemeral key (ek) */
    boolean             UseInputEmKey; /*!< Whether to use input ephemeral key */
    Kmu_KeyInfoType    *KeyInfoPtr;    /*!< The KMU key information */
} Ecdsa_SignType;

/**
 * @brief ECDSA verification parameters struct type definition
 */
typedef struct
{
    Crypto_HashModeType HashMode; /*!< The HASH mode for ECDSA verification */
    uint32              CurveId;  /*!< The id of ecc curve */
    const uint8        *QxPtr;    /*!< The x-coordinate of public key (Q) */
    const uint8        *QyPtr;    /*!< The y-coordinate of public key (Q) */
} Ecdsa_VerifyType;

/** @} end of group Ecdsa_Public_TypeDefinition */

/** @defgroup Ecdsa_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Ecdsa_Global_VariableDeclaration */

/** @defgroup Ecdsa_Public_FunctionDeclaration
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
                                const uint8 *const MessagePtr, const uint32 MByteSize);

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
uint32 Ecdsa_ReadOutputSign(uint8 *const RPtr, uint8 *const SPtr);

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
                                  const uint8 *const RPtr, const uint8 *const SPtr);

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
uint32 Ecdsa_ReadOutputVerify(const uint8 *const RPtr);

/** @} end of group Ecdsa_Public_FunctionDeclaration */

/** @} end of group ECDSA */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* ECDSA_H */
