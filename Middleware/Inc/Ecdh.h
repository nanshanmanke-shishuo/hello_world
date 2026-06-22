/**************************************************************************************************/
/**
 * @file      : Ecdh.h
 * @brief     : ECDH module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef ECDH_H
#define ECDH_H

#include "CryptoCommon.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECDH
 *  @{
 */

/** @defgroup Ecdh_Public_MacroDefinition
 *  @{
 */

/**
 * @brief ECDH key size macro definition
 */
#define ECDH_ECC_P256_KEY_BYTE_SIZE (32U)

/**
 * @brief ECDH result status macro definition
 */
#define ECDH_SUCCESS                    (0x00U) /*!< ECDH operation success type */
#define ECDH_ERR_INVALID_PARA           (0x41U) /*!< ECDH parameter invalid error type */
#define ECDH_ERR_INVALID_KEY            (0x42U) /*!< ECDH key invalid error type */
#define ECDH_ERR_ECC_SINGLE_BIT         (0x43U) /*!< ECDH ECC single bit error type */
#define ECDH_ERR_ECC_MULTI_BIT          (0x44U) /*!< ECDH ECC multi bit error type */
#define ECDH_ERR_OPERATION_TIMEOUT      (0x45U) /*!< ECDH operation timeout error type */
#define ECDH_ERR_INVALID_INFINITY_POINT (0x46U) /*!< ECDH infinity point error type */

/** @} end of group Ecdh_Public_MacroDefinition */

/** @defgroup Ecdh_Public_TypeDefinition
 *  @{
 */

/**
 * @brief ECDH parameters struct type definition
 */
typedef struct
{
    uint32       CurveId; /*!< The id of ecc curve */
    const uint8 *DPtr;    /*!< The input private key (d) of entity U */
    const uint8 *QxPtr;   /*!< The x-coordinate of entity V public key (Q) */
    const uint8 *QyPtr;   /*!< The y-coordinate of entity V public key (Q) */
} Ecdh_ParaType;

/** @} end of group Ecdh_Public_TypeDefinition */

/** @defgroup Ecdh_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Ecdh_Global_VariableDeclaration */

/** @defgroup Ecdh_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief     Ecdh_StartCalculateSharedKey, Start calculate shared key over elliptic curve defined
 *            in weierstrass on GF(p) finite field.
 *
 * @param[in] ParaPtr: The input ECDH parameters for calculate shared key.
 *
 * @return    uint32: Status of operation Ecdh_StartCalculateSharedKey.
 * @retval    ECDH_SUCCESS: The operation succeeds.
 * @retval    ECDH_ERR_INVALID_PARA: The parameter is invalid.
 * @retval    ECDH_ERR_INVALID_KEY: The ECC key is invalid.
 */
uint32 Ecdh_StartCalculateSharedKey(const Ecdh_ParaType *const ParaPtr);

/**
 * @brief      Ecdh_ReadOutputSharedKey, read output shared key.
 *
 * @param[out] ZPtr: The output shared key (z = Px).
 * @param[in]  KeyByteSize: Size in byte of key.
 *
 * @return     uint32: Status of operation Ecdh_ReadOutputSharedKey.
 * @retval     ECDH_SUCCESS: The operation succeeds.
 * @retval     ECDH_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECDH_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECDH_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECDH_ERR_INVALID_INFINITY_POINT: The point is infinity point.
 */
uint32 Ecdh_ReadOutputSharedKey(uint8 *const ZPtr, const uint32 KeyByteSize);

/**
 * @brief      Ecdh_CalculateSharedKey, calculate shared key over elliptic curve defined in
 *             weierstrass on GF(p) finite field.
 *
 * @param[in]  ParaPtr: The input ECDH parameters for calculate shared key.
 * @param[out] ZPtr: The output shared key (z = Px).
 *
 * @return     uint32: Status of operation Ecdh_CalculateSharedKey.
 * @retval     ECDH_SUCCESS: The operation succeeds.
 * @retval     ECDH_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECDH_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval     ECDH_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECDH_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECDH_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval     ECDH_ERR_INVALID_INFINITY_POINT: The point is infinity point.
 */
uint32 Ecdh_CalculateSharedKey(const Ecdh_ParaType *const ParaPtr, uint8 *const ZPtr);

/** @} end of group Ecdh_Public_FunctionDeclaration */

/** @} end of group ECDH */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* ECDH_H */
