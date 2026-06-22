/**************************************************************************************************/
/**
 * @file      : Crc_Drv.h
 * @brief     : Crc driver module header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef CRC_DRV_H
#define CRC_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CRC
 *  @{
 */

/** @defgroup Crc_Public_MacroDefinition
 *  @{
 */

/** @} end of group Crc_Public_MacroDefinition */

/** @defgroup Crc_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief CRC protocol mode type definition
 */
typedef enum
{
    CRC_MODE_16BIT = 0U, /*!< 16-bit CRC protocol mode */
    CRC_MODE_32BIT       /*!< 32-bit CRC protocol mode */
} Crc_ModeType;

/**
 *  @brief CRC result reading XOR type definition
 */
typedef enum
{
    CRC_COMPREAD_NO_XOR = 0U, /*!< No XOR on reading */
    CRC_COMPREAD_INVERT_COMP  /*!< Invert the complete result in the CRC data register */
} Crc_CompReadType;

/**
 *  @brief CRC read transpose type definition
 *  @note: For example, in the case where the required checksum endian is consistent
 *         with the input (big endian), if bit reflection is not performed, select
 *         CRC_READ_NO. If bit reflection is performed, select CRC_READ_BIT_Y_BYTE_Y.
 */
typedef enum
{
    CRC_READ_NO = 0U,      /*!< No transposition */
    CRC_READ_BIT_Y_BYTE_N, /*!< Bits in bytes are transposed; bytes are not transposed */
    CRC_READ_BIT_Y_BYTE_Y, /*!< Both bits in bytes and bytes are transposed */
    CRC_READ_BIT_N_BYTE_Y  /*!< Only bytes are transposed; no bits in a byte are transposed */
} Crc_TransposeReadType;

/**
 *  @brief CRC write transpose type definition
 */
typedef enum
{
    CRC_WRITE_NO = 0U,     /*!< No transposition */
    CRC_WRITE_BIT_Y_BYTE_N /*!< Bits in bytes are transposed; bytes are not transposed */
} Crc_TransposeWriteType;

/**
 *  @brief CRC configuration structure type definition
 */
typedef struct
{
    uint32                 SeedValue; /*!< Seed values */
    uint32                 Poly;      /*!< Polynomial */
    Crc_CompReadType       CompRead;  /*!< CRC result reading XOR type */
    Crc_ModeType           DataMode;  /*!< CRC protocol mode type */
    Crc_TransposeReadType  ReadType;  /*!< CRC read transpose type */
    Crc_TransposeWriteType WriteType; /*!< CRC write transpose type */
} Crc_ConfigType;

/** @} end of group Crc_Public_TypeDefinition */

/** @defgroup Crc_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Crc_Global_VariableDeclaration */

/** @defgroup Crc_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief        Initialization of CRC
 *
 * @param[in]    CrcConfigStructPtr: Point to a CRC configuration structure.
 *
 * @return       Common_ResultStatusType: The result of CRC configuration.
 * @retval       COMMON_ERR: Failed to configure CRC.
 * @retval       COMMON_SUCC: Configure CRC successfully.
 *
 * @note         1) In this version of the CRC, if user's configuration write type is CRC_WRITE_NO
 *                  (No Transposition), the actual configuration is bits not transposed, bytes
 *                  transposed. If user's configuration write type is CRC_WRITE_BIT_Y_BYTE_N
 *                  (bits in bytes transposed, bytes not transposed), the actual configuration
 *                  is both bits in bytes and bytes transposed.
 *               2) The CRC_CTRL register will be locked after calling Crc_Init().
 *
 */
Common_ResultStatusType Crc_Init(const Crc_ConfigType *const CrcConfigStructPtr);

/**
 * @brief        CRC calculation in 16 bits mode
 *
 * @param[in]    DataValue: 8 bits input data array.
 * @param[in]    Length: The length of the input value array.
 * @param[in]    NewSeed: Sets new CRC calculations:
 *                        - COMMON_ENABLE: New seed sets and start a new calculation
 *                        - COMMON_DISABLE: Seed argument ignored, continues old calculation
 * @param[in]    SeedValue: New seed data if new seed is enabled, else ignored.
 *
 * @return       16-bit calculation results.
 *
 * @note         1) If want to start a new calculation must enable new seed.
 *               2) It can be multiply called if the input is subcontracting transferred.
 *
 */
uint16 Crc_Calc16Bit(const uint8 DataValue[], const uint32 Length,
                     const Common_ControlStateType NewSeed, const uint16 SeedValue);

/**
 * @brief        CRC calculation in 32 bits mode
 *
 * @param[in]    DataValue: 8 bits input data array.
 * @param[in]    Length: The length of the input array.
 * @param[in]    NewSeed: Sets new CRC calculations:
 *                        - COMMON_ENABLE: New seed sets and start a new calculation
 *                        - COMMON_DISABLE: Seed argument ignored, continues old calculation
 * @param[in]    SeedValue: New seed data if new seed is enabled, else ignored.
 *
 * @return       32-bit calculation results.
 *
 * @note         1) If want to start a new calculation must enable new seed.
 *               2) It can be multiply called if the input is subcontracting transferred.
 *
 */
uint32 Crc_Calc32Bit(const uint8 DataValue[], const uint32 Length,
                     const Common_ControlStateType NewSeed, const uint32 SeedValue);

/** @} end of group Crc_Public_FunctionDeclaration */

/** @} end of group CRC */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* CRC_DRV_H */
