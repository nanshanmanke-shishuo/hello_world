/**************************************************************************************************/
/**
 * @file      : EccKeyPair.h
 * @brief     : EccKeyPair module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef ECCKEYPAIR_H
#define ECCKEYPAIR_H

#include "CryptoCommon.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECCKEYPAIR
 *  @{
 */

/** @defgroup EccKeyPair_Public_MacroDefinition
 *  @{
 */

/**
 * @brief Ecc Key Pair result status macro definition
 */
#define ECC_KEY_PAIR_SUCCESS            (0x00U) /*!< Ecc Key Pair operation success type */
#define ECC_KEY_PAIR_ERR_INVALID_PARA   (0x81U) /*!< Ecc Key Pair parameter invalid error type */
#define ECC_KEY_PAIR_ERR_INVALID_KEY    (0x82U) /*!< Ecc Key Pair key invalid error type */
#define ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT (0x83U) /*!< Ecc Key Pair ECC single bit error type */
#define ECC_KEY_PAIR_ERR_ECC_MULTI_BIT  (0x84U) /*!< Ecc Key Pair ECC multi bit error type */
#define ECC_KEY_PAIR_ERR_OPERATION_TIMEOUT                                                         \
    (0x85U)                                     /*!< Ecc Key Pair operation timeout error type     \
                                                 */
#define ECC_KEY_PAIR_ERR_TRNG           (0x86U) /*!< Ecc Key Pair TRNG error type */
#define ECC_KEY_PAIR_ERR_INFINITY_POINT (0x87U) /*!< Ecc Key Pair infinity point error type */

/** @} end of EccKeyPair_Public_MacroDefinition */

/** @defgroup EccKeyPair_Public_TypeDefinition
 *  @{
 */

/** @} end of group EccKeyPair_Public_TypeDefinition */

/** @defgroup EccKeyPair_Global_VariableDeclaration
 *  @{
 */

/** @} end of group EccKeyPair_Global_VariableDeclaration */

/** @defgroup EccKeyPair_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Start to generate Ecc key pair over elliptic curve defined in weierstrass on GF(p)
 *             finite field. Generate private key (d) from trng.
 *
 * @param[in]  CurveId: The id of ECC curve.
 * @param[in]  KeyByteSize: The size in bytes of ECC key.
 * @param[out] DPtr: The output private key (d).
 *
 * @return     uint32.
 * @retval     ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval     ECC_KEY_PAIR_ERR_TRNG: The trng error.
 */
uint32 EccKeyPair_StartCalculate(const uint32 CurveId, const uint32 KeyByteSize, uint8 *const DPtr);

/**
 * @brief      Read output generated Ecc key pair.
 *
 * @param[in]  KeyByteSize: The size in bytes of ECC key.
 * @param[out] QxPtr: The output x-coordinate of generated public key (Q).
 * @param[out] QyPtr: The output y-coordinate of generated public key (Q).
 *
 * @return     uint32.
 * @retval     ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval     ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECC_KEY_PAIR_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECC_KEY_PAIR_ERR_INFINITY_POINT: The point is infinity point.
 */
uint32 EccKeyPair_ReadOutputGenerate(const uint32 KeyByteSize, uint8 *const QxPtr,
                                     uint8 *const QyPtr);

/**
 * @brief      Generate Ecc key pair over elliptic curve defined in Weierstrass on GF(p) finite
 *             field.
 *
 * @param[in]  CurveId: The id of ECC curve.
 * @param[in]  KeyByteSize: The size in bytes of ECC key.
 * @param[out] DPtr: The output private key (d).
 * @param[out] QxPtr: The output x-coordinate of generated public key (Q).
 * @param[out] QyPtr: The output y-coordinate of generated public key (Q).
 *
 * @return     uint32.
 * @retval     ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval     ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECC_KEY_PAIR_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECC_KEY_PAIR_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval     ECC_KEY_PAIR_ERR_TRNG: The trng error.
 * @retval     ECC_KEY_PAIR_ERR_INFINITY_POINT: The curve point is infinity point.
 */
uint32 EccKeyPair_Generate(const uint32 CurveId, const uint32 KeyByteSize, uint8 *const DPtr,
                           uint8 *const QxPtr, uint8 *const QyPtr);

/** @} end of group EccKeyPair_Public_FunctionDeclaration */

/** @} end of group ECCKEYPAIR */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* ECCKEYPAIR_H */
