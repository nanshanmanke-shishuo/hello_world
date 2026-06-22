/**************************************************************************************************/
/**
 * @file      : Aes_Drv.h
 * @brief     : Aes driver module header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef AES_DRV_H
#define AES_DRV_H

#include "Common_Drv.h"
#include "Kmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup AES
 *  @{
 */

/** @defgroup Aes_Public_MacroDefinition
 *  @{
 */

#define AES_KEY128_LEN_IN_BYTES (16U) /*!< AES128 key length in bytes */
#define AES_KEY192_LEN_IN_BYTES (24U) /*!< AES192 key length in bytes */
#define AES_KEY256_LEN_IN_BYTES (32U) /*!< AES256 key length in bytes */

#define AES_BLOCKSIZE_IN_WORDS (4U)   /*!< AES block size in words */
#define AES_BLOCKSIZE_IN_BYTES (16U)  /*!< AES block size in bytes */
#define AES_BLOCKSIZE_IN_BITS  (128U) /*!< AES block size in bits */

/** @} end of group Aes_Public_MacroDefinition */

/** @defgroup Aes_Public_TypeDefinition
 *  @{
 */

/**
 * @brief   cryptographic algorithm type definition
 */
typedef enum
{
    AES_ALG_AES_128 = 0x00U, /*!< AES-128 algorithm */
    AES_ALG_AES_192 = 0x01U, /*!< AES-192 algorithm */
    AES_ALG_AES_256 = 0x02U, /*!< AES-256 algorithm */
    AES_ALG_SM4 = 0x03U      /*!< SM4 algorithm */
} Aes_AlgorithmType;

/**
 * @brief   AES block cipher mode type definition
 */
typedef enum
{
    AES_MODE_ECB = 0x00U, /*!< ECB mode */
    AES_MODE_CBC = 0x01U, /*!< CBC mode */
    AES_MODE_OFB = 0x02U, /*!< OFB mode */
    AES_MODE_CTR = 0x03U, /*!< CTR mode */
    AES_MODE_CFB = 0x04U, /*!< CFB mode */
    AES_MODE_GCM = 0x05U, /*!< GCM mode */
    AES_MODE_CCM = 0x06U, /*!< CCM mode */
    AES_MODE_XTS = 0x07U, /*!< XTS mode */
    AES_MODE_CMAC = 0x08U /*!< CMAC mode */
} Aes_CipherModeType;

/**
 * @brief   AES data endian mode type definition
 */
typedef enum
{
    AES_ENDIAN_LITTLE = 0U, /*!< little endian mode */
    AES_ENDIAN_BIG = 1U     /*!< big endian mode */
} Aes_EndianModeType;

/**
 * @brief   AES cryptographic operation type definition
 */
typedef enum
{
    AES_ENCRYPTION = 0U, /*!< AES encryption */
    AES_DECRYPTION = 1U  /*!< AES decryption */
} Aes_OperationType;

/**
 *  @brief AES interrupt type definition
 */
typedef enum
{
    AES_INTR_INT = 0U, /*!< AES interrupt */
    AES_ERROR_INT = 1U /*!< AES error */
} Aes_IntType;

/**
 * @brief   AES configuration of parameters type definition
 */
typedef struct
{
    Aes_AlgorithmType  Algo;          /*!< cipher algo */
    Aes_OperationType  Opt;           /*!< cipher operation */
    Aes_CipherModeType CipherMode;    /*!< block cipher mode */
    Aes_EndianModeType InEndianMode;  /*!< data endian mode for input.
                                          The data includes key, iv, aad and input text */
    Aes_EndianModeType OutEndianMode; /*!< data endian mode for output.
                                          The data includes output text */
    uint32 IvLen;                     /*!< iv length, in bytes */
    uint8 *Iv;                        /*!< point to iv/nonce/tweak buffer */
} Aes_ConfigType;

/**
 * @brief   AES data type definition for encryption/decryption calculation
 */
typedef struct
{
    const uint8 *InText;  /*!< The buffer holding the input plaintext/ciphertext. */
    uint32       TextLen; /*!< The length of the input/output text in bytes. */
    uint8       *OutText; /*!< The buffer for the output ciphertext/plaintext. */

    const uint8 *Aad;    /*!< The buffer holding the input AAD. */
    uint32       AadLen; /*!< The length of the AAD in bytes. */

    uint8 *Tag;   /*!< The buffer holding the MAC for GCM/CCM/CMAC.
                     1) if the operation is authenticated encryption,
                     the buffer contains output tag;
                     2) if the operation is authenticated decryption,
                     the buffer contains the input Tag to be verified. */
    uint8 TagLen; /*!< The length of the tag in bytes.
                     If cipher mode is GCM/CMAC, the tag length can be 1~16 bytes;
                     If cipher mode is CCM, The tag length of CCM can be
                     4/6/8/10/12/14/16 bytes;
*/
} Aes_CryptDataType;

/** @} end of group Aes_Public_TypeDefinition */

/** @defgroup Aes_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Aes_Global_VariableDeclaration */

/** @defgroup Aes_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief     The generic encryption/decryption start function for ECB/CBC/CFB/OFB/CTR/XTS mode.
 *            This function must be called firstly to configure cipher mode, key, iv, etc.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *            The iv length shall be 16 bytes. The key length is 16/24/32 bytes except for
 *            XTS mode. The key length of XTS mode is 32/48/64 bytes, the first 16/24/32 bytes
 *            are the tweak key, and the last 16/24/32 bytes are the data key.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_Start(const Kmu_KeyInfoType *const KmuConfig,
                                  const Aes_ConfigType *const  Config);

/**
 * @brief      The generic encryption/decryption update text function for
 *             ECB/CBC/CFB/OFB/CTR/XTS mode.
 *             This function must be called after start function to encrypt/decrypt input data.
 *
 * @param[in]  InText: The buffer holding the input text.
 * @param[in]  TextLen: The length of the text in bytes.The length of the text
 *             shall be greater than 0 and is a multiple of the block size(128 bits).
 * @param[out] OutText: The buffer for the output text.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 * @note       This function can be called multiple times.
 *
 */
Common_ResultStatusType Aes_Update(const uint8 InText[], const uint32 TextLen, uint8 OutText[]);

/**
 * @brief     The generic encryption/decryption finish function for ECB/CBC/CFB/OFB/CTR/XTS mode.
 *            This function is used to complete the encryption/decryption operation after start and
 *            update stage and reset hardware status.
 *
 * @param[in] none
 *
 * @return    none
 *
 */
void Aes_Finish(void);

/**
 * @brief     The authenticated encryption/decryption start function for CCM cipher mode.
 *            This function must be called firstly to configure cipher mode, key, iv, etc.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *            1) The length of the key shall be 16/24/32 bytes.
 *            2) The length of the iv can be 7~13 bytes.
 *            3) If the Iv pointer is stored in a little endian, the iv buffer size needs
 *               to be a multiple of 4 bytes. If the iv length is not a multiple of 4 bytes,
 *               then the last word should be 0 in the low order, for example:
 *               0xF1000000(IvLen == 1), 0xF1F20000(IvLen == 2), 0xF1F2F300(IvLen == 3).
 * @param[in] TextLen: The length of the input/output text in bytes.
 * @param[in] AadLen: The length of the AAD in bytes.
 * @param[in] TagLen: The length of the tag in bytes.
 *            The tag length is 4/6/8/10/12/14/16 bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 *
 */
Common_ResultStatusType Aes_StartCcm(const Kmu_KeyInfoType *const KmuConfig,
                                     const Aes_ConfigType *const Config, const uint32 TextLen,
                                     const uint32 AadLen, const uint8 TagLen);

/**
 * @brief     The authenticated encryption/decryption update AAD function for CCM cipher mode.
 *            This function must be called after start function and before data update function to
 *            authenticate associated data.
 *
 * @param[in] Aad: The buffer holding the input AAD.
 * @param[in] AadLen: The length of the AAD in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update AAD successful.
 * @retval    COMMON_ERR : update AAD failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      1) To simplify the design, this function can only be called once
 *               during the entire CCM protocol computation.
 *            2) If there is no AAD, that is, AadLen is equal to 0, it does not
 *               need to call this function.
 *            3) If the Aad is stored in a little endian, the Aad buffer size
 *               needs to be a multiple of 4 bytes. If the Aad length is not a
 *               multiple of 4 bytes, then the last word should be 0 in the low
 *               order, for example:
 *               0xF1000000(AadLen == 1), 0xF1F20000(AadLen == 2), 0xF1F2F300(AadLen == 3).
 *
 */
Common_ResultStatusType Aes_UpdateCcmAad(const uint8 Aad[], const uint32 AadLen);

/**
 * @brief      The authenticated encryption/decryption update text function for CCM cipher mode.
 *             This function must be called after AAD update function to encrypt/decrypt input data.
 *
 * @param[in]  InText: The buffer holding the input plaintext/ciphertext.
 * @param[in]  TextLen: The length of the text in bytes.The length of the data
 *             shall be greater than 0.
 * @param[out] OutText: The buffer for the output ciphertext/plaintext.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 * @note       1) This function can be called multiple times. However, if the
 *                size of the incoming data is not a multiple of the block
 *                size(128bits), the update can not be called again.
 *             2) If the data is stored in a little endian, the data buffer size
 *                needs to be a multiple of 4 bytes. If the data length is not a
 *                multiple of 4 bytes, then the last word should be 0 in the low
 *                order, for example:
 *                0xF1000000(TextLen == 1), 0xF1F20000(TextLen == 2), 0xF1F2F300(TextLen == 3).
 *
 */
Common_ResultStatusType Aes_UpdateCcm(const uint8 InText[], const uint32 TextLen, uint8 OutText[]);

/**
 * @brief      The authenticated encryption/decryption finish function for CCM block cipher mode.
 *             This function is used to get a message authentication code (MAC) on input data
 *             after start and update stage and reset hardware status.
 *
 * @param[out] Tag: The buffer for the output tag.
 * @param[in]  TagLen: The length of the tag in bytes.
 *             The tag length can be 4/6/8/10/12/14/16 bytes.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: finish successful.
 * @retval     COMMON_ERR : finish failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_FinishCcm(uint8 Tag[], const uint8 TagLen);

/**
 * @brief     The authenticated encryption/decryption start function for GCM block cipher mode.
 *            This function must be called firstly to configure cipher mode, key, iv, etc.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *            1) The length of the key shall be 16/24/32 bytes.
 *            2) The length of the iv shall be greater than 0.
 *            3) If the Iv pointer is stored in a little endian, the iv buffer size needs
 *               to be a multiple of 4 bytes. If the iv length is not a multiple of 4 bytes,
 *               then the last word should be 0 in the low order, for example:
 *               0xF1000000(IvLen == 1), 0xF1F20000(IvLen == 2), 0xF1F2F300(IvLen == 3).
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_StartGcm(const Kmu_KeyInfoType *const KmuConfig,
                                     const Aes_ConfigType *const  Config);

/**
 * @brief     The authenticated encryption/decryption update AAD function for GCM cipher mode.
 *            This function must be called after start function and before data update function to
 *            authenticate associated data.
 *
 * @param[in] Aad: The buffer holding the input AAD.
 * @param[in] AadLen: The length of the AAD in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update AAD successful.
 * @retval    COMMON_ERR : update AAD failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      1) This function can be called multiple times. However, if the
 *               size of the incoming data is 0 or not a multiple of the block
 *               size(128bits), the update can not be called again.
 *            2) If there is no AAD, that is, AadLen is equal to 0, it does not
 *               need to call this function.
 *            3) If the Aad is stored in a little endian, the Aad buffer size
 *               needs to be a multiple of 4 bytes. If the Aad length is not a
 *               multiple of 4 bytes, then the last word should be 0 in the low
 *               order, for example:
 *               0xF1000000(AadLen == 1), 0xF1F20000(AadLen == 2), 0xF1F2F300(AadLen == 3).
 *
 */
Common_ResultStatusType Aes_UpdateGcmAad(const uint8 Aad[], const uint32 AadLen);

/**
 * @brief      The authenticated encryption/decryption update text function for GCM cipher mode.
 *             This function must be called after AAD update function to encrypt/decrypt input data.
 *
 * @param[in]  InText: The buffer holding the input plaintext/ciphertext.
 * @param[in]  TextLen: The length of the text in bytes.The length of the data
 *             is greater than 0.
 * @param[out] OutText: The buffer for the output ciphertext/plaintext.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 * @note       1) This function can be called multiple times. However, if the
 *                size of the incoming data is not a multiple of the block
 *                size(128bits), the update can not be called again.
 *             2) If the data is stored in a little endian, the data buffer size
 *                needs to be a multiple of 4 bytes. If the data length is not a
 *                multiple of 4 bytes, then the last word should be 0 in the low
 *                order, for example:
 *                0xF1000000(TextLen == 1), 0xF1F20000(TextLen == 2), 0xF1F2F300(TextLen == 3).
 *
 */
Common_ResultStatusType Aes_UpdateGcm(const uint8 InText[], const uint32 TextLen, uint8 OutText[]);

/**
 * @brief      The authenticated encryption/decryption finish function for GCM cipher mode.
 *             This function is used to get a message authentication code (MAC) on input data
 *             after start and update stage and reset hardware status.
 *
 * @param[in]  TextLen: The length of the text in bytes.
 * @param[in]  AadLen: The length of the AAD in bytes.
 * @param[out] Tag: The buffer for the output tag.
 * @param[in]  TagLen: The length of the tag in bytes.
 *             The tag length can be 1~16 bytes.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: finish successful.
 * @retval     COMMON_ERR : finish failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_FinishGcm(const uint32 TextLen, const uint32 AadLen, uint8 Tag[],
                                      const uint8 TagLen);

/**
 * @brief     The CMAC start function.
 *            This function must be called firstly to configure cipher mode, key, etc.
 *            The length of the key shall be 16/24/32 bytes.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      1) The endian mode of mac value loaded through Kmu_LoadMac() must be little endian
 *               mode for KMU CMAC-verify mode.
 *            2) In KMU verification mode, Kmu_LoadMac() should be called before this API to
 *               load mac into KMU module.
 */
Common_ResultStatusType Aes_StartCmac(const Kmu_KeyInfoType *const KmuConfig,
                                      const Aes_ConfigType *const  Config);

/**
 * @brief     The CMAC update function.
 *            This function must be called after start function to process plaintext for
 *            generating a message authentication code (MAC).
 *
 * @param[in] InText: The buffer holding the input data.
 * @param[in] TextLen: The length of the data in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update successful.
 * @retval    COMMON_ERR : update failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      1) This function can be called multiple times.
 *            2) If the size of the incoming data is 0 or not a multiple of the
 *               block size(128bits), the update can not be called again.
 *            3) If the data length is 0, the interface must also be called.
 *            4) If the data is stored in a little endian, the data buffer size
 *               needs to be a multiple of 4 bytes. If the data length is not a
 *               multiple of 4 bytes, then the last word should be 0 in the low
 *               order, for example:
 *               0xF1000000(TextLen == 1), 0xF1F20000(TextLen == 2), 0xF1F2F300(TextLen == 3).
 *
 */
Common_ResultStatusType Aes_UpdateCmac(const uint8 InText[], const uint32 TextLen);

/**
 * @brief        The CMAC finish function.
 *               This function is used to get a message authentication code (MAC) on input data
 *               after start and update stage and reset hardware status.
 *
 * @param[inout] Tag: The buffer for the generated MAC.
 *               if the operation is CMAC generation, the buffer contains output tag.
 * @param[in]    TagLen: The length of the tag in bytes.
 *               The tag length can be 1~16 bytes.
 *
 * @return       Ret:
 * @retval       COMMON_SUCC: finish successful.
 * @retval       COMMON_ERR : finish failed.
 * @retval       COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_FinishCmac(uint8 Tag[], const uint8 TagLen);

/**
 * @brief     The generic encryption/decryption start function for ECB/CBC/CFB
 *            /OFB/CTR mode that uses DMA to transfer data.
 *            This function must be called firstly to configure cipher mode, key, iv, etc.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *            The length of the key shall be 16/24/32 bytes.
 *            The length of iv shall be 16 bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_StartWithDma(const Kmu_KeyInfoType *const KmuConfig,
                                         const Aes_ConfigType *const  Config);

/**
 * @brief     The generic encryption/decryption update text function for ECB/CBC/CFB
 *            /OFB/CTR mode that uses DMA to transfer data.
 *            This function must be called after start function to encrypt/decrypt input data.
 *
 * @param[in] TextLen: The length of the text in bytes. The text length shall
 *            be greater than 0 and a multiple of the AES block size(128 bits).
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update successful.
 * @retval    COMMON_ERR : update failed.
 *
 * @note      1) The data source and destination addresses shall be aligned with 4 bytes.
 *            2) This function can be called multiple times.
 *
 */
Common_ResultStatusType Aes_UpdateWithDma(const uint32 TextLen);

/**
 * @brief     The generic encryption/decryption finish function for ECB/CBC/
 *            CFB/OFB/CTR mode that uses DMA to transfer data.
 *            This function is used to complete the encryption/decryption operation after start and
 *            update stage and reset hardware status.
 *
 * @param[in] none
 *
 * @return    none
 *
 */
void Aes_FinishWithDma(void);

/**
 * @brief     The CMAC start function that uses DMA to transfer data.
 *            This function must be called firstly to configure cipher mode, key, etc.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *            1) The length of the key shall be 16/24/32 bytes.
 *            2) The endian mode of mac value loaded through Kmu_LoadMac() must be little endian
 *               mode for KMU CMAC-verify mode.
 * @param[in] TextLen: The length of the data in bytes. The data length shall be greater than 0.
 * @param[in] TagLen: The length of the tag in bytes.
 *            The tag length can be 1~16 bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_StartCmacWithDma(const Kmu_KeyInfoType *const KmuConfig,
                                             const Aes_ConfigType *const  Config,
                                             const uint32 TextLen, const uint8 TagLen);

/**
 * @brief     The CMAC update function that uses DMA to transfer data.
 *            This function must be called after start function to process plaintext for
 *            generating a message authentication code (MAC).
 *
 * @param[in] none
 *
 * @return    none
 *
 * @note      The data source and destination addresses shall be aligned with 4 bytes.
 *
 */
void Aes_UpdateCmacWithDma(void);

/**
 * @brief      The CMAC finish function that uses DMA to transfer data.
 *             This function is used to get a message authentication code (MAC) on input data
 *             after start and update stage and reset hardware status.
 *
 * @param[out] Tag: The buffer for the generated MAC.
 * @param[in]  TagLen: The length of the tag in bytes.
 *             The tag length can be 1~16 bytes.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: get tag successful.
 * @retval     COMMON_ERR : get tag failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_FinishCmacWithDma(uint8 Tag[], const uint8 TagLen);

/**
 * @brief     The CMAC start function that uses KMU generation/verification burst mode to load data.
 *            This function must be called firstly to configure cipher mode, key, etc.
 *            The length of the key shall be 16 bytes(SHE 128 bits user key).
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 * @param[in] InText: The buffer holding the input data.
 * @param[in] TextLen: The length of the data in bytes. The data length shall be greater than 0.
 * @param[in] TagLen: The length of the tag in bytes. The tag length can be 1~16 bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: start successful.
 * @retval    COMMON_ERR : start failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      1) The start address of InText pointer must be aligned with word in KMU
 *               internal key modes.
 *            2) The endian mode of mac value loaded through Kmu_LoadMac() must be little endian
 *               mode for KMU CMAC-verify-burst mode.
 *            3) If this API is used for CMAC verify_burst, Kmu_LoadMac() need to be
 *               called manually before Aes_StartCmacWithBurst().
 */
Common_ResultStatusType Aes_StartCmacWithBurst(const Kmu_KeyInfoType *const KmuConfig,
                                               const Aes_ConfigType *const  Config,
                                               const uint8 InText[], const uint32 TextLen,
                                               const uint8 TagLen);

/**
 * @brief     The CMAC update function for KMU generation/verification burst mode.
 *            This function must be called after start function to process plaintext for
 *            generating a message authentication code (MAC).
 *
 * @param[in] None
 *
 * @return    None
 *
 */
void Aes_UpdateCmacWithBurst(void);

/**
 * @brief      The CMAC finish function for KMU generation burst mode to read tag data.
 *             This function is used to get a message authentication code (MAC) on input data
 *             after start and update stage and reset hardware status.
 *
 * @param[out] Tag: The buffer for the generated MAC.
 * @param[in]  TagLen: The length of the tag in bytes.
 *             The tag length can be 1~16 bytes.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: get tag successful.
 * @retval     COMMON_ERR : get tag failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 */
Common_ResultStatusType Aes_FinishCmacWithBurst(uint8 Tag[], const uint8 TagLen);

/**
 * @brief        The generic encryption/decryption function for ECB/CBC/CFB/OFB/CTR/XTS mode,
 *               which constains the whole encryption/decryption process(start, update and finish).
 *
 * @param[in]    KmuConfig: Kmu key information definition.
 * @param[in]    Config: The cipher configuration.
 *               1)The iv length shall be 16 bytes.
 *               2)The key length is 16/24/32 bytes except for XTS mode. The key length
 *               of XTS mode is 32/48/64 bytes, the first 16/24/32 bytes are the tweak key,
 *               and the last 16/24/32 bytes are the data key.
 * @param[inout] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *               encryption/decryption/mac calculation.
 *
 * @return       Ret:
 * @retval       COMMON_SUCC: encryption/decryption successful.
 * @retval       COMMON_ERR : encryption/decryption failed.
 * @retval       COMMON_BUSY: KMU or AES is busy.
 *
 * @note         The text length must be a multiple of the AES block size(128 bits).
 */
Common_ResultStatusType Aes_Crypt(const Kmu_KeyInfoType *const   KmuConfig,
                                  const Aes_ConfigType *const    Config,
                                  const Aes_CryptDataType *const CryptDataStruct);

/**
 * @brief        The generic authenticated encryption/decryption function for
 *               GCM and CCM block cipher mode, which constains the whole encryption/decryption
 *               process(start, update and finish).
 *
 * @param[in]    KmuConfig: Kmu key information definition.
 *               The length of the key shall be 16/24/32 bytes.
 * @param[in]    Config: The cipher configuration.
 *               1) In the case of CCM mode, the length of the iv is 7~13 bytes.
 *               2) In the case of GCM mode, The length of the iv shall be greater than 0.
 * @param[inout] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *               encryption/decryption/mac calculation.
 *               1) If cipher mode is GCM, the tag length can be 1~16 bytes;
 *               2) If cipher mode is CCM, The tag length of CCM can be 4/6/8/10/12/14/16 bytes;

 *
 * @return       Ret:
 * @retval       COMMON_SUCC: authenticated encryption/decryption successful.
 * @retval       COMMON_ERR : authenticated encryption/decryption failed.
 * @retval       COMMON_BUSY: KMU or AES is busy.
 *
 * @note         If the data is stored in a little endian, the data buffer size
 *               needs to be a multiple of 4 bytes. If the data length is not a
 *               multiple of 4 bytes, then the last word should be 0 in the low
 *               order, for example:
 *               0xF1000000(DataLen == 1), 0xF1F20000(DataLen == 2), 0xF1F2F300(DataLen == 3)
 *
 */
Common_ResultStatusType Aes_CryptWithAuth(const Kmu_KeyInfoType *const   KmuConfig,
                                          const Aes_ConfigType *const    Config,
                                          const Aes_CryptDataType *const CryptDataStruct);

/**
 * @brief        The generic MAC function for CMAC block cipher mode, which constains the
 *               whole mac generation process(start, update and finish).
 *               In CMAC mode, KMU-burst mode used to transfer data is not supported.
 *
 * @param[in]    KmuConfig: Kmu key information definition.
 *               The length of the key shall be 16/24/32 bytes(Only 16 bytes in burst mode)
 * @param[in]    Config: The cipher configuration.
 * @param[inout] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *               encryption/decryption/mac calculation.
 *               The TagLen is an element of [1, 16].
 *
 * @return       Ret:
 * @retval       COMMON_SUCC: generate MAC successful.
 * @retval       COMMON_ERR : generate MAC failed.
 * @retval       COMMON_BUSY: KMU or AES is busy.
 *
 * @note         If the data is stored in a little endian, the data buffer size
 *               needs to be a multiple of 4 bytes. If the data length is not a
 *               multiple of 4 bytes, then the last word should be 0 in the low
 *               order, for example:
 *               0xF1000000(DataLen == 1), 0xF1F20000(DataLen == 2), 0xF1F2F300(DataLen == 3).
 *
 */
Common_ResultStatusType Aes_GenerateMac(const Kmu_KeyInfoType *const   KmuConfig,
                                        const Aes_ConfigType *const    Config,
                                        const Aes_CryptDataType *const CryptDataStruct);

/**
 * @brief     Get AES interrupt flag Function
 *
 * @param[in] Type:  select the interrupt
 *                   - AES_INTR_INT
 *                   - AES_ERROR_INT
 *
 * @return    Common_IntStatusType: Whether an interrupt or error flag is asserted or not.
 * @retval    COMMON_SET
 * @retval    COMMON_RESET
 *
 */
Common_IntStatusType Aes_GetIntStatus(const Aes_IntType Type);

/**
 * @brief     Clear AES interrupt or error status Function
 *
 * @param[in] Type:  select the interrupt
 *                   - AES_INTR_INT
 *                   - AES_ERROR_INT
 *
 * @return    none.
 *
 */
void Aes_ClearIntStatus(const Aes_IntType Type);

/**
 * @brief     Set AES interrupt mask Function
 *
 * @param[in] IntMask: interrupt mask
 *                     - COMMON_UNMASK: enable interrupt
 *                     - COMMON_MASK: disable interrupt
 *
 * @return    none.
 *
 */
void Aes_SetIntMask(const Common_IntMaskType IntMask);

/**
 * @brief     Install callback function
 *
 * @param[in] Type:  select the interrupt
 *                   - AES_INTR_INT
 *                   - AES_ERROR_INT
 * @param[in] CbFun: indicate callback function
 *
 * @return    none
 *
 */
void Aes_InstallCallBackFunc(const Aes_IntType Type, Isr_CbFuncType *const CbFun);

/** @} end of group Aes_Public_FunctionDeclaration */

/** @} end of group AES */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* AES_DRV_H */
