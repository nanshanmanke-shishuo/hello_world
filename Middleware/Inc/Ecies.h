/**************************************************************************************************/
/**
 * @file      : Ecies.h
 * @brief     : ECIES  module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef ECIES_H
#define ECIES_H

#include "CryptoCommon.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECIES
 *  @{
 */

/** @defgroup Ecies_Public_MacroDefinition
 *  @{
 */

/**
 * @brief ECIES  result status macro definition
 */
#define ECIES_SUCCESS                (0x00U) /*!< ECIES operation success type */
#define ECIES_ERR_INVALID_PARA       (0x61U) /*!< ECIES parameter invalid error type */
#define ECIES_ERR_INVALID_KEY        (0x62U) /*!< ECIES key invalid error type */
#define ECIES_ERR_ECC_SINGLE_BIT     (0x63U) /*!< ECIES ECC single bit error type */
#define ECIES_ERR_ECC_MULTI_BIT      (0x64U) /*!< ECIES ECC multi bit error type */
#define ECIES_ERR_TRNG               (0x65U) /*!< ECIES TRNG error type */
#define ECIES_ERR_POINT_NOT_ON_CURVE (0x66U) /*!< ECIES Point is not on the curve */
#define ECIES_ERR_OPERATION_TIMEOUT  (0x67U) /*!< ECIES operation timeout error type  */
#define ECIES_ERR_INVALID_INPUT      (0x68U) /*!< ECIES input invalid error type */
#define ECIES_ERR_ENCRYPT            (0x69U) /*!< ECIES encryption error type */
#define ECIES_ERR_DECRYPT            (0x6AU) /*!< ECIES decryption error type */
#define ECIES_ERR_MAC                (0x6BU) /*!< ECIES MAC error type */
#define ECIES_ERR_KDF                (0x6CU) /*!< ECIES key derivation function error type */
#define ECIES_ERR_INFINITY_POINT     (0x6DU) /*!< ECIES infinity point error type */
#define ECIES_ERR_KEYPAIR_GENERATE   (0x6EU) /*!< ECIES key pair generation error type */

/**
 * @brief ECIES compress magic number size
 */
#define ECIES_MAGIC_NUM_SIZE (4U)

/**
 * @brief  Size of AES key in byte for ECIES.
 */
#define ECIES_AES_CMAC_128_KEY_SIZE (16U)
#define ECIES_AES_CMAC_192_KEY_SIZE (24U)
#define ECIES_AES_CMAC_256_KEY_SIZE (32U)

/**
 * @brief  Maximum size of R' in word and byte for ECIES.
 */
#define ECIES_MAX_R_WORD_SIZE (17U)
#define ECIES_MAX_R_BYTE_SIZE (65U)

/**
 * @brief  Maximum size of ED string in byte for ECIES.
 */
#define ECIES_MAX_ED_BYTE_SIZE (32U)

/**
 * @brief  Tag length for ECIES in byte.
 */
#define ECIES_TAG_SIZE (16U)

/** @} end of group Ecies_Public_MacroDefinition */

/** @defgroup Ecies_Public_TypeDefinition
 *  @{
 */

/**
 * @brief  List of the different AES encryption mode supported in Ecies.
 */
typedef enum
{
    CRYPT_MODE_AES_CTR_128 = 0U,
    CRYPT_MODE_AES_CTR_192 = 1U,
    CRYPT_MODE_AES_CTR_256 = 2U,
    CRYPT_MODE_AES_CBC_128 = 3U,
    CRYPT_MODE_AES_CBC_192 = 4U,
    CRYPT_MODE_AES_CBC_256 = 5U
} Ecies_AesEncType;

/**
 * @brief  List of the different MAC supported in Ecies.
 */
typedef enum
{
    MAC_MODE_CMAC_128 = 0U,
    MAC_MODE_CMAC_192 = 1U,
    MAC_MODE_CMAC_256 = 2U
} Ecies_MacType;

/**
 * @brief ECIES encryption shared key parameters struct type definition
 */
typedef struct
{
    uint32              CurveId;            /*!< The id of ECC curve */
    const uint8        *QxPtr;              /*!< The x-coordinate of entity V public key (Q) */
    const uint8        *QyPtr;              /*!< The y-coordinate of entity V public key (Q) */
    const uint8        *RxPtr;              /*!< The x-coordinate of entity U public key (R) */
    const uint8        *RyPtr;              /*!< The y-coordinate of entity U public key (R) */
    const uint8        *KPtr;               /*!< The x-coordinate of entity U private key */
    Ecies_AesEncType    CipherMode;         /*!< The cipher mode of ECIES */
    Ecies_MacType       MacMode;            /*!< The MAC mode of ECIES */
    uint8              *ShareInfo1;         /*!< The shared info1 for Encryption */
    uint32              ShareInfo1ByteSize; /*!< Size in byte of shared info1 */
    uint8              *RPtr;               /*!< The output public key of entity U */
    uint32             *RIntByteSizePtr;    /*!< Size in byte of public key of entity U */
    Crypto_HashModeType HashMode;           /*!< The HASH mode for ECIES */
} Ecies_EncSharedKeyParaType;

/**
 * @brief ECIES AES cryption parameters struct type definition
 */
typedef struct
{
    uint8              *ShareInfo1Ptr;       /*!< The shared info1 for encryption/decryption */
    uint32              SharedInfo1ByteSize; /*!< Size in byte of shared info1 */
    uint8              *ShareInfo2Ptr;       /*!< The shared info2 for encryption/decryption */
    uint32              SharedInfo2ByteSize; /*!< Size in byte of shared info2 */
    uint8              *DPtr;                /*!< The D key for decryption */
    uint8              *Qvx;                 /*!< The Qvx key for encryption */
    uint8              *Qvy;                 /*!< The Qvy key for encryption */
    uint8              *Iv;                  /*!< The IV for encryption/decryption */
    uint32              CurveId;             /*!< The ECC curve ID */
    Crypto_HashModeType HashMode;            /*!< The hash mode for HMAC */
    Ecies_AesEncType    CipherMode;          /*!< The cipher mode of ECIES */
    Ecies_MacType       MacMode;             /*!< The MAC parameters of ECIES */
} Ecies_CipherParaType;

/**
 * @brief ECIES decryption shared key parameters struct type definition
 */
typedef struct
{
    uint32              CurveId;            /*!< The id of ecc curve */
    const uint8        *DPtr;               /*!< The x-coordinate of entity V private key */
    Ecies_AesEncType    CipherMode;         /*!< The cipher mode of ECIES */
    Ecies_MacType       MacMode;            /*!< The mac mode of ECIES */
    uint8              *ShareInfo1;         /*!< The shared info1 for decryption */
    uint32              ShareInfo1ByteSize; /*!< Size in byte of shared info1 */
    uint8              *CiphertextPtr;      /*!< The ECIES encrypted ciphertext */
    uint32              CByteSize;          /*!< Size in byte of ECIES encrypted ciphertext */
    Crypto_HashModeType HashMode;           /*!< The HASH mode for HMAC */
} Ecies_DecSharedKeyParaType;

/** @} end of group Ecies_Public_TypeDefinition */

/** @defgroup Ecies_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Ecies_Global_VariableDeclaration */

/** @defgroup Ecies_Public_FunctionDeclaration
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
 */
uint32 Ecies_EncryptMessage(const Ecies_CipherParaType *const EncParaType,
                            const uint8 *const MessagePtr, const uint32 MByteSize,
                            uint8 *const CiphertextPtr, uint32 *const CByteSizePtr);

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
 */
uint32 Ecies_DecryptMessage(const Ecies_CipherParaType *const DecParaPtr,
                            uint8 *const CiphertextPtr, const uint32 CByteSize,
                            uint8 *const MessagePtr, uint32 *const MByteSizePtr);

/** @} end of group Ecies_Public_FunctionDeclaration */

/** @} end of group ECIES */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* ECIES_H */
