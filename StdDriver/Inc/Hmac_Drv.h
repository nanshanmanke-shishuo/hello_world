/**************************************************************************************************/
/**
 * @file      : Hmac_Drv.h
 * @brief     : Hmac module driver header file
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef HMAC_DRV_H
#define HMAC_DRV_H

#include "Common_Drv.h"
#include "Kmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup HMAC
 *  @{
 */

/** @defgroup Hmac_Public_MacroDefinition
 *  @{
 */

/** @} end of group Hmac_Public_MacroDefinition */

/** @defgroup Hmac_Public_TypeDefinition
 *  @{
 */

/**
 * @brief HMAC algorithm type definition
 */
typedef enum
{
    HMAC_SM3 = 0U, /*!< Choose SM3 algorithm. */
    HMAC_SHA256,   /*!< Choose SHA-256 algorithm. */
    HMAC_SHA384,   /*!< Choose SHA-384 algorithm. */
    HMAC_SHA512    /*!< Choose SHA-512 algorithm. */
} Hmac_AlgorithmType;

/**
 * @brief HMAC operation type definition
 */
typedef enum
{
    HMAC_NORMAL_HASH = 0U, /*!< Generate HASH. */
    HMAC_EXTERNAL_KEY,     /*!< Key process OP. Length(key) <= Blocksize */
    HMAC_INTERNAL_KEY,     /*!< Key process OP. Length(key) > Blocksize */
    HMAC_DONE              /*!< OP done. */
} Hmac_OperationType;

/**
 * @brief HMAC configuration type definition
 */
typedef struct
{
    Hmac_AlgorithmType Algorithm;       /*!< Choose algorithm. */
    boolean            OutputFormat;    /*!< Output store mode. TRUE - big endian */
    boolean            InputFormat;     /*!< Input store mode. TRUE - big endian */
    boolean            CalculationType; /*!< Calculation type. TRUE - HMAC, FALSE - HASH */
    Kmu_KeyInfoType    KeyInfo;         /*!< Key information. */
} Hmac_ConfigType;

/**
 * @brief HMAC algorithm related data format type definition
 */
typedef struct
{
    uint8 BlockSizeInBytes;     /*!< Algorithm block size in bytes. */
    uint8 OutputSizeInBytes;    /*!< Algorithm output size in bytes. */
    uint8 PadSizeInBytes;       /*!< Algorithm pad size in bytes. */
    uint8 BitLenPadSizeInBytes; /*!< Algorithm bit length pad size in bytes. */
} Hmac_DataFormatType;

/** @} end of group Hmac_Public_TypeDefinition */

/** @defgroup Hmac_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Hmac_Global_VariableDeclaration */

/** @defgroup Hmac_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief       HMAC start operation function
 *
 * @param[in]   ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return      Common_ResultStatusType: The result of operation.
 * @retval      COMMON_SUCC: Start successfully.
 * @retval      COMMON_ERR: Start unsuccessfully.
 * @retval      COMMON_BUSY: KMU is busy now.
 *
 * @note        1) The current input array is stored in the MSB-LSB format.
 *              2) When using KMU key, do not change the endian mode while change the input message
 *                 endian. (default little)
 *
 */
Common_ResultStatusType Hmac_Start(const Hmac_ConfigType *const ConfigPtr);

/**
 * @brief      The HMAC update function
 *
 * @param[in]  SrcPtr: Point to the buffer holding the input message.
 * @param[in]  DataLen: Message length in bytes.
 * @param[in]  Algorithm: HMAC algorithm type.
 *
 * @return     Common_ResultStatusType: The result of update operation.
 * @retval     COMMON_SUCC: Update successfully.
 * @retval     COMMON_ERR: Update unsuccessfully.
 *
 * @note       1) This function can be called multiple times;
 *             2) The input array is stored in the MSB-LSB format.
 *             3) If the length of the incoming message is not a multiple of the
 *                supported block size(512bits/1024bits), this API can not be
 *                called again;
 *             4) If the message/key is stored in a little endian, the message buffer size
 *                needs to be a multiple of 4 bytes. If the message length is not a
 *                multiple of 4 bytes, then the last word should be 0 in the low
 *                order, for example: 0xF1000000, 0xF1F20000, 0xF1F2F300.
 *             5) The total message/key length should within [1, (2^(32) - 129)] in bytes.
 *             6) If HASH calculation is performed and the message has already been padded
 *                according to the rules, there is no need to call Hmac_Finish(), but to
 *                call the Hmac_GetOutputData() interface to obtain the results.
 *             7) If doing HMAC calculations, the message does not need to be padded and the
 *                call Hmac_Finish() interface to obtain the results.
 *
 */
Common_ResultStatusType Hmac_Update(const uint8 *const SrcPtr, const uint32 DataLen,
                                    const Hmac_AlgorithmType Algorithm);

/**
 * @brief      HMAC finish operation function
 *
 * @param[out] HmacPtr: Point to the buffer storing HMAC/HASH result.
 *                      The buffer size shall meet the requirement of algorithm.
 *                      It can not be NULL_PTR.
 * @param[in]  Algorithm: HMAC algorithm type.
 *
 * @return     Common_ResultStatusType: The result of this finish operation.
 * @retval     COMMON_SUCC: Finish successfully.
 * @retval     COMMON_ERR: Failed to finish current calculation.
 *
 */
Common_ResultStatusType Hmac_Finish(uint8 *const HmacPtr, const Hmac_AlgorithmType Algorithm);

/**
 * @brief       Start HMAC calculation using HMAC DMA flow function
 *
 * @param[in]   ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return      Common_ResultStatusType: The result of operation.
 * @retval      COMMON_SUCC: Start successfully.
 * @retval      COMMON_ERR: Start unsuccessfully.
 *
 * @note        1) The current input array is stored in the MSB-LSB format.
 *              2) Do not support KMU key in HMAC DMA flow mode.
 *              3) Only support HMAC calculation.
 *
 */
Common_ResultStatusType Hmac_StartWithHmacDma(const Hmac_ConfigType *const ConfigPtr);

/**
 * @brief       HMAC update operation based on HMAC DMA flow
 *
 * @param[in]   DataLen: The message length in bytes(including the padding section).
 *                      The length of the message shall be greater than 0 and a multiple of
 *                      supported block size(512bits/1024bits).
 * @param[in]   KeyLen: The Key length in bytes(including the padding section)
 *                     The length of the key shall be greater than 0 and a multiple of
 *                     supported block size(512bits/1024bits).
 * @param[in]   Algorithm: HMAC algorithm type.
 *
 * @return      Common_ResultStatusType: The result of update operation.
 * @retval      COMMON_SUCC: Update successfully.
 * @retval      COMMON_ERR: Update unsuccessfully.
 *
 * @note        1) Please complete the key/message padding by yourself. If the key is greater than
 *                 one block, padding needs to be done according to HASH standard rules.
 *              2) When configuring DMA, the source address space should be stored in the order of
 *                 key | message and data length should be an integer multiple of block size.
 *                 (including the padding section)
 *              3) The total message/key length should within [1, (2^(32) - 129)] in bytes.
 *              4) API can only be called once.
 *
 */
Common_ResultStatusType Hmac_UpdateWithHmacDma(const uint32 DataLen, const uint32 KeyLen,
                                               const Hmac_AlgorithmType Algorithm);

/**
 * @brief       HMAC finish operation based on HMAC DMA flow
 *
 * @param[out]  HmacPtr: Point to the buffer storing HMAC/HASH result.
 *                       The buffer size shall meet the requirement of algorithm.
 *                       It can not be NULL_PTR.
 * @param[in]   Algorithm: HMAC algorithm type.
 *
 * @return      Common_ResultStatusType: Whether the HMAC finish operation is successful.
 * @retval      COMMON_SUCC: Finish successfully.
 * @retval      COMMON_ERR: Finish unsuccessfully.
 *
 * @note        Before calling this API, please make sure the update operation is successful.
 *
 */
Common_ResultStatusType Hmac_FinishWithHmacDma(uint8 *const             HmacPtr,
                                               const Hmac_AlgorithmType Algorithm);

/**
 * @brief       HMAC start operation using normal DMA function
 *
 * @param[in]   ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return      Common_ResultStatusType: The result of operation.
 * @retval      COMMON_SUCC: Start successfully.
 * @retval      COMMON_ERR: Start unsuccessfully.
 * @retval      COMMON_BUSY: KMU is busy now.
 *
 * @note        1) The current input array is stored in the MSB-LSB format.
 *              2) When using KMU key, do not change the endian mode while change the input message
 *                 endian. (default little)
 *
 */
Common_ResultStatusType Hmac_StartWithNormalDma(const Hmac_ConfigType *const ConfigPtr);

/**
 * @brief       HMAC update operation based on normal DMA function
 *
 * @param[in]   DataLen: The message length in bytes.
 *                       The length of the message shall be greater than 0 and a multiple of
 *                       supported block size(512bits/1024bits).
 * @param[in]   KeyUsage: Key source.
 * @param[in]   KeyLen: The Key length in bytes.
 *                     The length of the key shall be greater than 0 and a multiple of
 *                     supported block size(512bits/1024bits).
 * @param[in]   Algorithm: HMAC algorithm type.
 *
 * @return      Common_ResultStatusType: The result of operation.
 * @retval      COMMON_SUCC: Update successfully.
 * @retval      COMMON_ERR: Update unsuccessfully.
 *
 * @note        1) This function can be called multiple times;
 *              2) The input array is stored in the MSB-LSB format.
 *              3) The total message/key length should within [1, (2^(32) - 129)] in bytes.
 *              4) If HASH calculation is performed and the message has already been padded
 *                 according to the rules, there is no need to call Hmac_FinishWithNormalDma(),
 *                 but to call the Hmac_GetOutputData() interface to obtain the results.
 *              5) If doing HMAC calculations, the message does not need to be padded and the
 *                 call Hmac_FinishWithNormalDma() interface to obtain the results.
 *
 */
Common_ResultStatusType Hmac_UpdateWithNormalDma(const uint32             DataLen,
                                                 const Kmu_KeyUsageType   KeyUsage,
                                                 const uint32             KeyLen,
                                                 const Hmac_AlgorithmType Algorithm);

/**
 * @brief       HMAC finish operation based on normal DMA function
 *
 * @param[out]  HmacPtr: Point to the buffer storing HMAC/HASH result.
 *                       The buffer size shall meet the requirement of algorithm.
 *                       It can not be NULL_PTR.
 * @param[in]   LastDataPtr: Point to the last block message buffer.
 * @param[in]   LastDataLen: The last block message length in bytes, less than one block size.
 * @param[in]   Algorithm: HMAC algorithm type.
 *
 * @return      Common_ResultStatusType: Whether the HMAC finish operation is successful.
 * @retval      COMMON_SUCC: Finish successfully.
 * @retval      COMMON_ERR: Finish unsuccessfully.
 *
 * @note        1) Before calling this API, please make sure the update operation is successful.
 *              2) If message length is less than one block size, call this API
 *                 to start calculation instead of calling Hmac_UpdateWithNormalDma().
 *
 */
Common_ResultStatusType Hmac_FinishWithNormalDma(uint8 *const             HmacPtr,
                                                 const uint8 *const       LastDataPtr,
                                                 const uint32             LastDataLen,
                                                 const Hmac_AlgorithmType Algorithm);

/**
 * @brief       Get HMAC/HASH
 *
 * @param[out]  DstPtr: Output data buffer pointer,
 *                      buffer length should 4 bytes aligned, it can not be NULL_PTR.
 * @param[in]   HmacLen: HMAC/HASH length in bytes.
 *
 * @return      none
 *
 */
void Hmac_GetOutputData(uint8 *const DstPtr, const uint8 HmacLen);

/**
 * @brief      Generate HMAC/HASH function normally
 *
 * @param[in]  SrcPtr: Point to the buffer holding the input data.
 * @param[out] DstPtr: Point to the buffer storing result, it can not be NULL_PTR.
 *                     The buffer size shall meet the requirement of algorithm.
 * @param[in]  DataLen: The message length in bytes. shall be greater than 0.
 * @param[in]  ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return     Common_ResultStatusType: Whether the HMAC/HASH is successfully generated.
 * @retval     COMMON_SUCC: Successful.
 * @retval     COMMON_ERR: Failed.
 *
 * @note       1) The input array is stored in the MSB-LSB format.
 *             2) The total message/key length should within [1, (2^(32) - 129)] in bytes.
 *
 */
Common_ResultStatusType Hmac_GenerateHmac(const uint8 *const SrcPtr, uint8 *const DstPtr,
                                          const uint32                 DataLen,
                                          const Hmac_ConfigType *const ConfigPtr);

/**
 * @brief      Mask/Unmask HMAC interrupt
 *
 * @param[in]  IntMask: Mask or not.
 *             -COMMON_UNMASK: Interrupt unmask
 *             -COMMON_MASK: Interrupt mask
 *
 * @return     none
 *
 */
void Hmac_SetIntMask(const Common_IntMaskType IntMask);

/**
 * @brief      Clear HMAC interrupt flag function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Hmac_ClearIntStatus(void);

/**
 * @brief      Get HMAC operation status function
 *
 * @param[in]  none
 *
 * @return     Common_FlagStatusType: Whether HMAC operation done flag is asserted or not.
 * @retval     COMMON_RESET: HMAC operation is not done.
 * @retval     COMMON_SET: HMAC operation is done.
 *
 */
Common_FlagStatusType Hmac_GetIntStatus(void);

/**
 * @brief      Install HMAC interrupt callback function
 *
 * @param[in]  CallbackFuncPtr: Indicate callback function
 *
 * @return     none
 *
 */
void Hmac_InstallCallBackFunc(Isr_CbFuncType *const CallbackFuncPtr);

/** @} end of Hmac_group Public_FunctionDeclaration */

/** @} end of group HMAC */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* HMAC_DRV_H */
