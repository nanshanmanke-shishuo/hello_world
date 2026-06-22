/**************************************************************************************************/
/**
 * @file      : CryptoCommon.h
 * @brief     : CryptoCommon module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef CRYPTOCOMMON_H
#define CRYPTOCOMMON_H

#include "Common_Drv.h"
#include "Kmu_Drv.h"
#include "Pkc_Drv.h"
#include "Hmac_Drv.h"
#include "Trng_Drv.h"
#include "Dma_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CRYPTOCOMMON
 *  @{
 */

/** @defgroup CryptoCommon_Public_MacroDefinition
 *  @{
 */
#define CRYPTO_ECC_POINT_OCTET_STRING_MAGIC (0x4U)
/**
 * @brief Crypto ECC key size macro definition
 */
#define CRYPTO_ECC_KEY_MAX_WORD_SIZE   (8U)
#define CRYPTO_ECC_KEY_MAX_BYTE_SIZE   (32U)
#define CRYPTO_ECC_KEY_WORD_SIZE       (8U)
#define CRYPTO_ECC_KEY_BYTE_SIZE       (32U)
#define CRYPTO_ECC_KEY_PRIME_WORD_SIZE (4U)

#define CRYPTO_ECC_MAX_DIGEST_WORD_SIZE (8U)
#define CRYPTO_ECC_MAX_DIGEST_BYTE_SIZE (32U)

/**
 * @brief Crypto Elliptic Curve ID macro definition
 */
#define CRYPTO_ECC_CURVE_ID_SECG_P256R1          (0x00U)
#define CRYPTO_ECC_CURVE_ID_SECG_P256K1          (0x01U)
#define CRYPTO_ECC_CURVE_ID_GM_SM2P256V1         (0x10U)
#define CRYPTO_ECC_CURVE_ID_GM_SM2TEST           (0x11U)
#define CRYPTO_ECC_CURVE_ID_IETF_BRAINPOOLP256R1 (0x20U)

/**
 * @brief Crypto RSA size macro definition
 */
#define CRYPTO_RSA_MAX_WORD_SIZE  (128U)
#define CRYPTO_RSA_MAX_BYTE_SIZE  (512U)
#define CRYPTO_RSA_2048_BYTE_SIZE (256U)
#define CRYPTO_RSA_3072_BYTE_SIZE (384U)
#define CRYPTO_RSA_4096_BYTE_SIZE (512U)

/**
 * @brief Crypto Hmac Hash block size macro definition
 */
#define CRYPTO_HMAC_MAX_BLOCK_BYTE_SIZE    (128U)
#define CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE    (64U)
#define CRYPTO_HMAC_SHA256_BLOCK_BYTE_SIZE (64U)
#define CRYPTO_HMAC_SHA384_BLOCK_BYTE_SIZE (128U)
#define CRYPTO_HMAC_SHA512_BLOCK_BYTE_SIZE (128U)

/**
 * @brief Crypto Hmac Hash digest size macro definition
 */
#define CRYPTO_HMAC_MAX_DIGEST_BYTE_SIZE (64U)
#define CRYPTO_SM3_DIGEST_WORD_SIZE      (8U)
#define CRYPTO_SM3_DIGEST_BYTE_SIZE      (32U)
#define CRYPTO_SHA256_DIGEST_BYTE_SIZE   (32U)
#define CRYPTO_SHA384_DIGEST_BYTE_SIZE   (48U)
#define CRYPTO_SHA512_DIGEST_BYTE_SIZE   (64U)

/**
 * @brief Crypto common configuration definition
 */
#define CRYPTO_BYTE_BIT_SIZE      (8U)
#define CRYPTO_WORD_SIZE          (4U)
#define CRYPTO_RIGHT_SHIFT_8_BIT  (8U)
#define CRYPTO_RIGHT_SHIFT_16_BIT (16U)
#define CRYPTO_RIGHT_SHIFT_24_BIT (24U)
#define CRYPTO_OFFSET_0           (0U)
#define CRYPTO_OFFSET_1           (1U)
#define CRYPTO_OFFSET_2           (2U)
#define CRYPTO_OFFSET_3           (3U)
#define CRYPTO_OFFSET_8           (8U)
#define CRYPTO_MASK_VALUE_FF      (0xFFU)

#define CRYPTO_GEN_RANDOM_KEY_TRY_TIMES (100U)

/** @} end of group CryptoCommon_Public_MacroDefinition */

/** @defgroup CryptoCommon_Public_TypeDefinition
 *  @{
 */

/**
 * @brief Middleware Hash work mode type definition
 *   Normal mode: The input message is plaintext message.
 *   NONE mode: The input message is hash value.
 */
typedef enum
{
    CRYPTO_MODE_SHA2_256 = 0U,      /*!< CRYPTO SHA2 256 mode */
    CRYPTO_MODE_SHA2_256_NONE = 1U, /*!< CRYPTO SHA2 256 NONE mode */
    CRYPTO_MODE_SHA2_384 = 2U,      /*!< CRYPTO SHA2 384 mode */
    CRYPTO_MODE_SHA2_384_NONE = 3U, /*!< CRYPTO SHA2 384 NONE mode */
    CRYPTO_MODE_SHA2_512 = 4U,      /*!< CRYPTO SHA2 512 mode */
    CRYPTO_MODE_SHA2_512_NONE = 5U, /*!< CRYPTO SHA2 512 NONE mode */
    CRYPTO_MODE_SM3 = 6U,           /*!< CRYPTO SM3 mode */
    CRYPTO_MODE_SM3_NONE = 7U       /*!< CRYPTO SM3 NONE mode */
} Crypto_HashModeType;

/**
 * @brief Crypto curve parameters over GF(p) type definition.
 */
typedef struct
{
    const uint32 *PPtr;      /*!< The Ecc curve parameter (p) */
    const uint32 *PPrimePtr; /*!< The Ecc curve parameter (pprime) */
    const uint32 *APtr;      /*!< The Ecc curve parameter (a) */
    const uint32 *BPtr;      /*!< The Ecc curve parameter (b) */
    const uint32 *PxPtr;     /*!< The x-coordinate of Ecc curve base point (P) */
    const uint32 *PyPtr;     /*!< The y-coordinate of Ecc curve base point (P) */
    const uint32 *NPtr;      /*!< The Ecc curve parameter (n) */
    uint32        H;         /*!< The Ecc curve parameter (h) */
    uint32        ByteSize;  /*!< The size in byte of Ecc curve parameter */
    uint32        WordSize;  /*!< The size in word of Ecc curve parameter */
    const sint8  *NamePtr;   /*!< The name of Ecc curve */
} Crypto_EccCurveGfpType;

/**
 * @brief Crypto operation state type definition
 *
 */
typedef enum
{
    CRYPTO_STATUS_IDLE = 0U,       /*!< Crypto operation state is idle */
    CRYPTO_STATUS_PROCESSING = 1U, /*!< Crypto operation state is processing */
    CRYPTO_STATUS_DONE = 2U        /*!< Crypto operation state is done */
} Crypto_StateType;

/** @} end of group CryptoCommon_Public_TypeDefinition */

/** @defgroup CryptoCommon_Global_VariableDeclaration
 *  @{
 */

/**
 * @brief Crypto hash job information declaration
 *
 */

/**
 * @brief Crypto Ecc curve parameters declaration
 *
 */
extern const Crypto_EccCurveGfpType Ecc_SecP256R1;
extern const Crypto_EccCurveGfpType Ecc_BrainpoolP256R1;
extern const Crypto_EccCurveGfpType Ecc_SecP256K1;
extern const Crypto_EccCurveGfpType Ecc_Sm2P256;
extern const Crypto_EccCurveGfpType Ecc_Sm2P256Test;

/** @} end of group CryptoCommon_Global_VariableDeclaration */

/** @defgroup CryptoCommon_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Determines whether a number of any length is 0.
 *
 * @param[in]  NumPtr: the input number.
 *
 * @param[in]   NumByteSize: The length of a number, in bytes.
 *
 * @return     boolean type.
 * @retval:    TRUE: The num is zero.
 * @retval:    FALSE: The num is not zero.
 */
boolean Crypto_IsZeroNum(const uint8 *const NumPtr, const uint32 NumByteSize);

/**
 * @brief      Set all values of the byte array to input value Data.
 *
 * @param[out] ArrPtr: Byte array.
 * @param[in]  Data: Input value.
 * @param[in]  ByteSize: The byte size of array ArrPtr.
 *
 * @return     None.
 */
void Crypto_SetMem(uint8 *const ArrPtr, const uint8 Data, const uint32 ByteSize);

/**
 * @brief      Copy data from source array to destination array.
 *
 * @param[out] DstPtr: The output destination byte array.
 * @param[in]  SrcPtr: The input source byte array.
 * @param[in]  ByteSize: The byte size of input source byte array.
 *
 * @return     None.
 */
void Crypto_CpyMem(uint8 *const DstPtr, const uint8 *const SrcPtr, const uint32 ByteSize);

/**
 * @brief      Compare two octet sting (big-endian) IntA and IntB.
 *
 * @param[in]  IntAPtr: The octet sting IntA.
 * @param[in]  IntBPtr: The octet sting IntB.
 * @param[in]  IntByteSize: Size in byte of compare integer.
 *
 * @return     sint32: Compare result.
 * @retval:    0: IntA == IntB.
 * @retval:    -1: IntA < IntB.
 * @retval:    1: IntA > IntB.
 */
sint32 Crypto_CmpOctetString(const uint8 *const IntAPtr, const uint8 *const IntBPtr,
                             const uint32 IntByteSize);

/**
 * @brief      Compare two long integers (little-endian) IntA and IntB, in LSB.
 *
 * @param[in]  IntAPtr: The long integer IntA, in LSB.
 * @param[in]  IntBPtr: The long integer IntB, in LSB.
 * @param[in]  IntByteSize: Size in byte of compare integer.
 *
 * @return     sint32: Compare result.
 * @retval:    0: IntA == IntB.
 * @retval:    -1: IntA < IntB.
 * @retval:    1: IntA > IntB.
 */
sint32 Crypto_CmpLongInteger(const uint8 *const IntAPtr, const uint8 *const IntBPtr,
                             const uint32 IntByteSize);

/**
 * @brief      OS2IP, Octet-String-to-Integer primitive.
 *
 * @param[out] DstPtr: The output long integer array, in LSB.
 * @param[in]  SrcPtr: The input octet string array.
 * @param[in]  ByteSize: The byte size of input array SrcPtr. The ByteSize shall be less than or
 *             equal to CRYPTO_RSA_MAX_BYTE_SIZE.
 *
 * @return     None.
 */
void Crypto_OctetString2Integer(uint32 *const DstPtr, const uint8 *const SrcPtr,
                                const uint32 ByteSize);

/**
 * @brief      I2OSP, Integer-to-Octet-String primitive.
 *
 * @param[out] DstPtr: Output octet string array.
 * @param[in]  SrcPtr: Long integer array.
 * @param[in]  WordSize: The word size of input array. The WordSize shall be less than or equal to
 *             CRYPTO_RSA_MAX_WORD_SIZE
 *
 * @return     None.
 */
void Crypto_Integer2OctetString(uint8 *const DstPtr, const uint32 *const SrcPtr,
                                const uint32 WordSize);

/**
 * @brief      Get the random values form the TRNG module.
 *
 * @param[out] BufferPtr: The output buffer of random data array.
 * @param[in]  ByteSize: The byte Size of trng random.
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC: The operation succeeds.
 * @retval    COMMON_ERR: The operation error.
 */
Common_ResultStatusType Crypto_GetTrngRandom(uint8 *const BufferPtr, const uint32 ByteSize);

/**
 * @brief      Get a random key with a length of KeyLenByteSize bytes.
 *
 * @param[out] RandomKeyPtr: The output buffer of random key array, in OctetString format.
 * @param[in]  KeyLenByteSize: The byte Size of random key.
 * @param[in]  UpperBoundPtr: (optional)The Upper bound of random key, in OctetString format.
 * @param[in]  TryTimes: The number of attempts to internally generate a true random key less than
 * upper bound.
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC: The operation succeeds.
 * @retval    COMMON_ERR: The operation error.
 */
Common_ResultStatusType Crypto_GetRandomKey(uint8 *const RandomKeyPtr, const uint32 KeyLenByteSize,
                                            const uint8 *const UpperBoundPtr, const uint8 TryTimes);

/**
 * @brief      Get elliptic curve parameters.
 *
 * @param[in]  CurveId: The id of ecc curve.
 * @param[out] CurveparaPtr: The output ecc curve parameter.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: The operation succeeds.
 * @retval     COMMON_ERR: The operation error.
 */
Common_ResultStatusType Crypto_GetEccCurve(const uint32                         CurveId,
                                           const Crypto_EccCurveGfpType **const CurveparaPtr);

/**
 * @brief       Xor two byte array A and array B.
 *
 * @param[inout] APtr: The input byte array A.
 * @param[in]    BPtr: The input byte array B.
 * @param[in]    ArrayByteSize: The size in bytes of input array.
 *
 * @return     None.
 */
void Crypto_XorByteArray(uint8 *const APtr, const uint8 *const BPtr, const uint32 ArrayByteSize);

/**
 * @brief      Verify whether a ecc point is on a curve
 *
 * @param[in]  CurveId: The id of ecc curve.
 * @param[in]  QxPtr: The x-coordinate of the Ecc point.
 * @param[in]  QyPtr: The y-coordinate of the Ecc point.
 *
 * @return     boolean.
 * @retval     TRUE: the ecc point is on the curve.
 * @retval     FALSE: the ecc point is not on the curve.
 */
boolean Crypto_VerifyEccPointIsOnCurve(const uint32 CurveId, const uint32 *const QxPtr,
                                       const uint32 *const QyPtr);

/**
 * @brief      Get the hash digest byte size.
 *
 * @param[in]  HashMode: The HASH function work mode.
 *
 * @return    uint32: The hash digest byte size.
 */
uint32 Crypto_GetHashDigestSize(const Crypto_HashModeType HashMode);

/**
 * @brief      Init Hmac configuration parameters function.
 *
 * @param[in]  HmacConfigPtr: The Hmac configuration parameters.
 *
 * @return     None.
 *
 */
void Crypto_InitHmacConfigPara(Hmac_ConfigType *const HmacConfigPtr);

/**
 * @brief      Get hmac hash algorithm block size in bytes.
 *
 * @param[in]  Algo: The input hash algorithm type.
 *
 * @return     uint32: The block byte size in bytes.
 */
uint32 Crypto_GetHmacBlockByteSize(const Hmac_AlgorithmType Algo);

/**
 * @brief      Crypto get hash normal mode function.
 *
 * @param[in]  HashMode: The input all hash mode, include normal mode and NONE mode.
 *
 * @return     Crypto_HashModeType
 * @retval     CRYPTO_MODE_SHA2_256: CRYPTO SHA2 256 mode.
 * @retval     CRYPTO_MODE_SHA2_384: CRYPTO SHA2 384 mode.
 * @retval     CRYPTO_MODE_SHA2_512: CRYPTO SHA2 512 mode.
 * @retval     CRYPTO_MODE_SM3: CRYPTO SM3 mode.
 *
 */
Crypto_HashModeType Crypto_GetHashNormalMode(const Crypto_HashModeType HashMode);

/**
 * @brief      Crypto generate hash digest for message function.
 *
 * @param[in]  HashMode: The input hash mode type.
 * @param[in]  MessagePtr: The data buffer holding the input message.
 * @param[in]  MessageByteSize: The message length in bytes.
 *             The length of the message shall be greater than 0.
 * @param[out] HashPtr: The output hash digest.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Successful.
 * @retval     COMMON_ERR: Failed.
 *
 */
Common_ResultStatusType Crypto_GenerateHash(const Crypto_HashModeType HashMode,
                                            const uint8 *const        MessagePtr,
                                            const uint32 MessageByteSize, uint8 *const HashPtr);

/** @} end of group CryptoCommon_Public_FunctionDeclaration */

/** @} end of group CRYPTOCOMMON */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* CRYPTOCOMMON_H */
