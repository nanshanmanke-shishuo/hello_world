/**************************************************************************************************/
/**
 * @file      : Sm2.h
 * @brief     : sm2 middleware header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef SM2_H
#define SM2_H

#include "CryptoCommon.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SM2
 *  @{
 */

/** @defgroup Sm2_Public_MacroDefinition
 *  @{
 */

#define CRYPTO_ECC_SM2P256_P_WORD_SIZE                                                             \
    (8U) /*!< The word size of the p parameter of the Curve SM2 P256V1 */
#define CRYPTO_ECC_SM2P256_P_BYTE_SIZE                                                             \
    (32U) /*!< The byte size of the p parameter of the Curve SM2 P256V1 */
/**
 * @brief SM2 result status macro definition
 */
#define SM2_SUCCESS              (0x00U) /*!< SM2 operation success type. */
#define SM2_ERR_INVALID_PARA     (0x01U) /*!< SM2 parameter invalid error type. */
#define SM2_ERR_INVALID_ENTLEN   (0x02U) /*!< The length of the user id is incorrect.*/
#define SM2_ERR_INVALID_CURVE_ID (0x03U) /*!< Invalid curve id */
#define SM2_ERR_INVALID_R_OR_S   (0x04U) /*!< SM2 R or S is invalid error type */
#define SM2_ERR_INVALID_OUTPUT_BUFF_SIZE                                                           \
    (0x05U)                                 /*!< The size of the output buffer is                  \
                                               incorrect.*/
#define SM2_ERR_INVALID_ENCMSG_SIZE (0x06U) /*!< The size of the input message is incorrect.*/

#define SM2_ERR_PKC_KMU_KEY_LOAD      (0x10U) /*!< KMU load SM2 private key error. */
#define SM2_ERR_PKC_OPERATION_TIMEOUT (0x11U) /*!< SM2 operation timeout error type.  */
#define SM2_ERR_PKC_ECC_SINGLE_BIT    (0x12U) /*!< SM2 ECC single bit error type. */
#define SM2_ERR_PKC_ECC_MULTI_BIT     (0x13U) /*!< SM2 ECC multi bit error type. */

#define SM2_ERR_SIG_GET_EPHEMERAlKEY  (0x20U) /*!< SM2 get ephemeral key error type. */
#define SM2_ERR_SIG_CALCULATE_HASH_ZA (0x21U) /*!< SM2 calculate the ZA value error type. */
#define SM2_ERR_SIG_CALCULATE_HASH_E  (0x22U) /*!< SM2 calculate the SM3(ZA || Msg) error type. */
#define SM2_ERR_SIG_VERIFY_R          (0x23U) /*!< SM2 verify the R error type. */

#define SM2_ERR_ENC_GET_EPHEMERAlKEY (0x30U) /*!< SM2 get ephemeral key error type. */
#define SM2_ERR_ENC_CALCULATE_SHARESECRET                                                          \
    (0x31U)                                   /*!< SM2 calculate the share secret error type.      \
                                               */
#define SM2_ERR_ENC_DERIVE_KEY        (0x32U) /*!< SM2 calculate the KDF error type. */
#define SM2_ERR_ENC_CALCULATE_HASH_C3 (0x33U) /*!< SM2 calculate the C3 error type. */
#define SM2_ERR_ENC_VERIFY_HASH_C3    (0x34U) /*!< SM2 verify the C3 error type. */

/** @} end of group Sm2_Public_MacroDefinition */

/** @defgroup Sm2_Public_TypeDefinition
 *  @{
 */

typedef struct
{
    uint32 CurveId;
    uint8  EntLen; /*!< The bit length of IDA */
    uint8 *Id;     /*!< The identity of the user */
    uint8 *QxPtr;  /*!< The x-coordinate of public key (Q)  */
    uint8 *QyPtr;  /*!< The y-coordinate of public key (Q) */
} Sm2_ZaType;

/**
 * @brief SM2 signature parameters struct type definition
 */
typedef struct
{
    uint32 CurveId; /*!< The id of ecc curve */
    uint8 *Id;      /*!< The identity of the user */
    uint8  EntLen;  /*!< The length of IDA, in Bytes */

    uint8 *DPtr;  /*!< The user private key (d) */
    uint8 *QxPtr; /*!< The x-coordinate of user public key (Q)  */
    uint8 *QyPtr; /*!< The y-coordinate of user public key (Q)  */

    Kmu_KeyInfoType *KmuKeyInfoPtr; /*!< The KMU key information */

    boolean MsgIsHashed; /*!< FALSE:indicates that the input is the user's original
                            message; while TRUE indicates that the input is the hash
                            value. */

    boolean UseInputEmKey; /*!< When conducting the SM2 signature test, you can set
                             this value to TRUE, indicating that an externally generated
                             Ephemeral key is to be used. */
    uint8 *EmKeyPtr;       /*!< The ephemeral key (ek) */
} Sm2_SignType;

/**
 * @brief SM2 verification parameters struct type definition
 */
typedef struct
{
    uint32 CurveId; /*!< The id of ecc curve */
    uint8 *Id;      /*!< The identity of the user */
    uint8  EntLen;  /*!< The length of IDA, in Bytes */

    uint8 *QxPtr; /*!< The x-coordinate of public key (Q) */
    uint8 *QyPtr; /*!< The y-coordinate of public key (Q) */

    boolean MsgIsHashed; /*!< FALSE:indicates that the input is the user's original
                            message; while TRUE indicates that the input is the hash
                            value. */
} Sm2_VerifyType;

/**
 * @brief SM2 encryption parameters struct type definition
 */
typedef struct
{
    uint32  CurveId;      /*!< The id of ecc curve */
    uint8  *QxPtr;        /*!< The x-coordinate of User B public key (Q) */
    uint8  *QyPtr;        /*!< The y-coordinate of User B public key (Q) */
    boolean GenerateHash; /*!< FALSE indicates that C3 will not be generated,
                               while TRUE indicates that C3 will be generated.  */

    boolean UseInputEmKey; /*!< When conducting the SM2 encryption test, you can set
                                this value to TRUE, indicating that an externally generated
                                Ephemeral key is to be used. */
    uint8 *EmKeyPtr;       /*!< The ephemeral key (ek) */
} Sm2_EncryptType;

/**
 * @brief SM2 decryption parameters struct type definition
 */
typedef struct
{
    uint32  CurveId;    /*!< The id of ecc curve */
    uint8  *DPtr;       /*!< The input private key (d) */
    boolean VerifyHash; /*!< TRUE indicates the verification of C3. FALSE indicates the
                           disregard of the verification of C3.*/
} Sm2_DecryptType;

/** @} end of group Sm2_Public_TypeDefinition */

/** @defgroup Sm2_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Sm2_Global_VariableDeclaration */

/** @defgroup Sm2_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Calculate the Za value in the Sm2 digital signature algorithm
 *             based on the Sm3 hash algorithm.
 *
 * @param[in]  ZaParaPtr: The Za parameters.
 * @param[out] ZaPtr: The output Za value.
 *
 * @return     uint32: Status of operation Sm2_GenerateDsaZa.
 * @retval     SM2_SUCCESS.
 * @retval     SM2_ERR_INVALID_PARA.
 * @retval     SM2_ERR_INVALID_ENTLEN
 * @retval     SM2_ERR_INVALID_CURVE_ID
 * @retval     SM2_ERR_SIG_CALCULATE_HASH_ZA.
 *
 * @note       The EntLen (length of the user identifier) can be Zero. And the maximum value of
 *             Entlen on this platform is SM2_SIGNATURE_ENTLEN_MAX_BYTE_SIZE.
 */
uint32 Sm2_GenerateDsaZa(const Sm2_ZaType *const ZaParaPtr, uint8 *const ZaPtr);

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
                              const uint32 MsgByteSize);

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
uint32 Sm2_ReadOutputSign(uint8 *const RPtr, uint8 *const SPtr);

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
                                const uint8 *const RPtr, const uint8 *const SPtr);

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
uint32 Sm2_ReadOutputVerify(const uint8 *const RPtr);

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
                   uint32 *const EncMsgByteSizePtr);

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
                   const uint32 EncMsgByteSize, uint8 *const MsgPtr, uint32 *const MsgByteSizePtr);

/** @} end of group Sm2_Public_FunctionDeclaration */

/** @} end of group SM2 */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* SM2_H */
