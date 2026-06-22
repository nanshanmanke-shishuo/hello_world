/**************************************************************************************************/
/**
 * @file      : Pkcs1.h
 * @brief     : Pkcs1 module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef PKCS1_H
#define PKCS1_H

#include "CryptoCommon.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PKCS1
 *  @{
 */

/** @defgroup Pkcs1_Public_MacroDefinition
 *  @{
 */

/* The maximum number of trys to abtain a non-zero random number */
#define PKCS1_RANDOM_TRY_MAX_NUM 100U

/**
 * @brief Pkcs1 RSA size macro definition
 */
#define PKCS1_RSA_MAX_WORD_SIZE        (128U)
#define PKCS1_RSA_MAX_BYTE_SIZE        (512U)
#define PKCS1_RSA_MAX_DIGEST_BYTE_SIZE (64U)

#define PKCS1_RSA_MIN_WORD_SIZE (64U)
#define PKCS1_RSA_MIN_BYTE_SIZE (256U)

/**
 * @brief Pkcs1 result status macro definition
 */
#define PKCS1_SUCCESS               (0U)  /*!< PKCS1 success type */
#define PKCS1_ERR_INVALID_PARA      (1U)  /*!< PKCS1 parameter invalid error type */
#define PKCS1_ERR_INVALID_KEY       (2U)  /*!< PKCS1 key invalid error type */
#define PKCS1_ERR_ECC_SINGLE_BIT    (3U)  /*!< PKCS1 ECC single bit error type */
#define PKCS1_ERR_ECC_MULTI_BIT     (4U)  /*!< PKCS1 ECC multi bit error type */
#define PKCS1_ERR_RSA_MEXP_TIMEOUT  (5U)  /*!< PKCS1 RSA module exponent timeout error type  */
#define PKCS1_ERR_HASH              (6U)  /*!< PKCS1 HASH error type */
#define PKCS1_ERR_INVALID_M_OR_S    (7U)  /*!< PKCS1 M or S invalid error type */
#define PKCS1_ERR_INVALID_M_OR_C    (8U)  /*!< PKCS1 M or C invalid error type */
#define PKCS1_ERR_TRNG              (9U)  /*!< PKCS1 TRNG error type */
#define PKCS1_ERR_INVALID_SIGNATURE (10U) /*!< PKCS1 signature invalid error type */
#define PKCS1_ERR_MGF1              (11U) /*!< PKCS1 MGF1 error type */
#define PKCS1_ERR_MESSAGE_TOO_LONG  (12U) /*!< PKCS1 message too long error type */
#define PKCS1_ERR_ENCODING          (13U) /*!< PKCS1 encoding error type */
#define PKCS1_ERR_DECRYPTION        (14U) /*!< PKCS1 decryption error type */
#define PKCS1_ERR_KMU_KEY_LOAD      (15U) /*!< PKCS1 PKC load KMU key error type */

/** @} end of Pkcs1_Public_MacroDefinition */

/** @defgroup Pkcs1_Public_TypeDefinition
 *  @{
 */

/**
 * @brief Pkcs1 MGF1 public key struct type definition.
 */
typedef struct
{
    const uint8 *SeedPtr;      /*!< The input seed value */
    uint32       SeedByteSize; /*!< Size in bytes of seed */
    uint32       HashByteSize; /*!< Size in bytes of HASH digest */
} Pkcs1_Mgf1Type;

/**
 * @brief Pkcs1 RSA public key struct type definition
 *        The RSA key must be in big endian format.
 *        The range of NByteSize is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *        The range of EByteSize is 1 to NByteSize.
 */
typedef struct
{
    const uint8 *NPtr;      /*!< Public modulus (n)*/
    uint32       NByteSize; /*!< Size in bytes of public modulus */
    const uint8 *EPtr;      /*!< Exp exponent (e) */
    uint32       EByteSize; /*!< Size in bytes of public exponent */
} Pkcs1_RsaPubkeyType;

/**
 * @brief Pkcs1 RSA private key struct type definition
 *        The RSA key must be in big endian format.
 *        The range of NBytesSize is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 *        The range of DBytesSize is CRYPTO_RSA_2048_BYTE_SIZE to CRYPTO_RSA_4096_BYTE_SIZE.
 */
typedef struct
{
    const uint8     *NPtr;       /*!< Public modulus (n) */
    uint32           NByteSize;  /*!< Size in bytes of public modulus */
    const uint8     *DPtr;       /*!< Exp exponent (d) */
    uint32           DByteSize;  /*!< Size in bytes of public exponent */
    Kmu_KeyInfoType *KeyInfoPtr; /*!< The KMU key information */
} Pkcs1_RsaPrikeyType;

/**
 * @brief Pkcs1 RSA OAEP encrypt parameters struct type definition
 */
typedef struct
{
    const Pkcs1_RsaPubkeyType *PubkeyPtr;     /*!< RSA public key parameters */
    Crypto_HashModeType        HashMode;      /*!< The HASH mode type */
    const uint8               *LabelPtr;      /*!< The input label (L) */
    uint32                     LabelByteSize; /*!< Size in bytes of label */
} Pkcs1_RsaOaepEncryptType;

/**
 * @brief Pkcs1 RSA OAEP decrypt parameters struct type definition
 */
typedef struct
{
    const Pkcs1_RsaPrikeyType *PrikeyPtr;     /*!< RSA private key parameters */
    Crypto_HashModeType        HashMode;      /*!< The HASH mode type */
    const uint8               *LabelPtr;      /*!< The input label (L) */
    uint32                     LabelByteSize; /*!< Size in bytes of label */
} Pkcs1_RsaOaepDecryptType;

/**
 * @brief Pkcs1 RSA V1P5 signature parameters struct type definition
 */
typedef struct
{
    const Pkcs1_RsaPrikeyType *PrikeyPtr; /*!< RSA private key parameters */
    Crypto_HashModeType        HashMode;  /*!< The HASH mode type */
} Pkcs1_RsaV1P5SignType;

/**
 * @brief Pkcs RSA V1P5 verify parameters struct type definition
 */
typedef struct
{
    const Pkcs1_RsaPubkeyType *PubkeyPtr; /*!< RSA public key parameters */
    Crypto_HashModeType        HashMode;  /*!< The HASH mode type */
} Pkcs1_RsaV1P5VerifyType;

/**
 * @brief Pkcs1 RSA PSS signature parameters struct type definition
 *        The typical salt length is hash digest length.
 *
 * @note  The Pkcs1 PSS salt limitation: SaltByteSize < NByteSize - HByteSize - 2.
 *        NByteSize: The byte size of RSA key modulus N.
 *        HByteSize: The byte size of the hash digest.
 */
typedef struct
{
    const Pkcs1_RsaPrikeyType *PrikeyPtr;    /*!< RSA private key parameters */
    Crypto_HashModeType        HashMode;     /*!< The HASH mode type */
    uint32                     SaltByteSize; /*!< Size in bytes of salt */
} Pkcs1_RsaPssSignType;

/**
 * @brief Pkcs1 RSA PSS verify parameters struct type definition
 *        The typical salt length is hash digest length.
 *
 * @note  The Pkcs1 PSS salt limitation: SaltByteSize < NByteSize - HByteSize - 2.
 *        NByteSize: The byte size of RSA key modulus N.
 *        HByteSize: The byte size of the hash digest.
 */
typedef struct
{
    const Pkcs1_RsaPubkeyType *PubkeyPtr;    /*!< RSA public key parameters */
    Crypto_HashModeType        HashMode;     /*!< The HASH mode type */
    uint32                     SaltByteSize; /*!< Size in bytes of salt */
} Pkcs1_RsaPssVerifyType;

/**
 * @brief   Pkcs1 job information of RSA module struct type definition
 *
 */
typedef struct
{
    Crypto_StateType RsaState;       /*!< Module state indicating if a job has been started */
    boolean          ProcessingFlag; /*!< Flag indicating if a job is being processed */
} Pkcs1_RsaJobInfoType;

/** @} end of group Pkcs1_Public_TypeDefinition */

/** @defgroup Pkcs1_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Pkcs1_Global_VariableDeclaration */

/** @defgroup Pkcs1_Public_FunctionDeclaration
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
                                       const uint8 *const MessagePtr, const uint32 MByteSize);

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
                                   const uint32 NByteSize);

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
                                       const uint8 *const CiphertextPtr, const uint32 CByteSize);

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
                                   uint8 *const MessagePtr, uint32 *const MByteSizePtr);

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
                                       const uint8 *const MessagePtr, const uint32 MByteSize);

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
                                   const uint32 NByteSize);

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
                                       const uint8 *const CiphertextPtr, const uint32 CByteSize);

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
                                   const uint32 NByteSize);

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
                                    const uint8 *const MessagePtr, const uint32 MByteSize);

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
                                const uint32 NByteSize);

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
                                      const uint8 *const SignaturePtr, const uint32 SByteSize);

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
                                  const Crypto_HashModeType HashMode, const uint32 NByteSize);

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
                                   const uint8 *const MessagePtr, const uint32 MByteSize);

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
                               const uint32 NByteSize);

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
                                     const uint8 *const SignaturePtr, const uint32 SByteSize);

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
                                 const uint8 *const MessagePtr, const uint32 MByteSize);

/**
 * @brief     Initializes the Pkcs1 RSA driver and global variables.
 *
 * @param[in] None.
 *
 * @return    None
 *
 */
void Pkcs1_Init(void);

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
Crypto_StateType Pkcs1_MainFunction(void);

/** @} end of group Pkcs1_Public_FunctionDeclaration */

/** @} end of group PKCS1 */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* PKCS1_H */
