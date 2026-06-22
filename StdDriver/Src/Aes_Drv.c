/**************************************************************************************************/
/**
 * @file      : Aes_Drv.c
 * @brief     : Aes module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Aes_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup AES
 *  @{
 */

/** @defgroup Aes_Private_MacroDefinition
 *  @{
 */

/**
 * @brief AES number of interrupt flags.
 */
#define AES_INT_NUM (0x02U)

#define AES_INT_MASK_ALL (0x3U)

#define AES_TOTAL_ALGORITHMS (0x4U)

/**
 * @brief AES cipher mode code
 */
#define AES_CIPHER_GCM_GHASH     (0x51U)
#define AES_CIPHER_GCM_UPDATE    (0x52U)
#define AES_CIPHER_GCM_FINISH_IV (0x53U)
#define AES_CIPHER_GCM_FINISH    (0x54U)

#define AES_CIPHER_CCM_MAC    (0x61U)
#define AES_CIPHER_CCM_UPDATE (0x62U)
#define AES_CIPHER_CCM_FINISH (0x63U)

#define AES_CIPHER_XTS_TWEAK (0x70U)
#define AES_CIPHER_XTS_INIT  (0x71U)

#define AES_CIPHER_CMAC_UPDATE    (0x81U)
#define AES_CIPHER_CMAC_FINISH_K1 (0x82U)
#define AES_CIPHER_CMAC_FINISH_K2 (0x83U)

/**
 * @brief AES Utils Macro functions to convert data size to words or blocks
 */
#define AES_UTIL_SIZE_IN_WORDS(DataSize)                                                           \
    (((DataSize) + AES_MAX_INDEX_BYTES_OF_WORD) / AES_WORDSIZE_IN_BYTES)
#define AES_UTIL_SIZE_IN_BLOCKS(DataSize)                                                          \
    (((uint64)(DataSize) + (uint64)AES_MAX_INDEX_BYTES_OF_BLOCK) / (uint64)AES_BLOCKSIZE_IN_BYTES)

/**
 * @brief AES Reverse all bytes of 32-bit input data and output the result to 'OutData'
 */
#define AES_UTIL_REV(InData, OutData) ASMV_KEYWORD("REV %0, %1" : "=r"((OutData)) : "r"((InData)))

#define AES_INDEX_0 (0x0U)
#define AES_INDEX_1 (0x1U)
#define AES_INDEX_2 (0x2U)
#define AES_INDEX_3 (0x3U)
#define AES_INDEX_4 (0x4U)
#define AES_INDEX_5 (0x5U)
#define AES_INDEX_6 (0x6U)
#define AES_INDEX_7 (0x7U)

/**
 * @brief AES max index in bytes of one block and one word
 */
#define AES_MAX_INDEX_BYTES_OF_BLOCK (15U)
#define AES_MAX_INDEX_BYTES_OF_WORD  (0x3U)

#define AES_WORDSIZE_IN_BYTES      (0x4U)
#define AES_WORDSIZE_IN_BITS       (32U)
#define AES_BYTESIZE_IN_BITS       (0x8U)
#define AES_HALF_WORD_SIZE_IN_BITS (16U)
#define AES_BYTE0_MASK             (0x000000FFU)
#define AES_BYTE1_MASK             (0x0000FF00U)
#define AES_BYTE2_MASK             (0x00FF0000U)
#define AES_BYTE3_MASK             (0xFF000000U)
#define AES_UPPER_HALF_WORD_MASK   (0xFFFF0000U)
#define AES_LOWER_HALF_WORD_MASK   (0x0000FFFFU)
#define AES_WORD_MASK              (0xFFFFFFFFU)

#define AES_SHIFT_LENGTH_4BITS  (0x4U)
#define AES_SHIFT_LENGTH_6BITS  (0x6U)
#define AES_SHIFT_LENGTH_8BITS  (0x8U)
#define AES_SHIFT_LENGTH_16BITS (0x10U)
#define AES_SHIFT_LENGTH_24BITS (0x18U)

#define AES_XTS_KEY_NUM (0x2U)

#define AES_MAX_KEY_LENGTH_IN_WORDS (AES_KEY256_LEN_IN_BYTES / AES_WORDSIZE_IN_BYTES)
#define AES_MAX_BLOCK_NUMS          (AES_WORD_MASK / AES_BLOCKSIZE_IN_BYTES)

/**
 * @brief AES-CCM TAG length lower limit
 */
#define AES_CCM_TAG_LENGTH_MIN (0x4U)

/**
 * @brief AES-CCM DATA length limits
 */
#define AES_CCM_DATA_LENGTH_MIN1 (0x00FFFFU)
#define AES_CCM_DATA_LENGTH_MIN2 (0x00FFFFFFU)

/**
 * @brief AES-CCM IV length limits
 */
#define AES_CCM_IV_LENGTH_MIN (0x7U)
#define AES_CCM_IV_LENGTH_MAX (0xDU)
#define AES_CCM_TEMP_LENGTH_2 (0x2U)
#define AES_CCM_TEMP_LENGTH_3 (0x3U)

/**
 * @brief AES-CCM B0 flag
 */
#define AES_CCM_B0_FLAG_BIT_5_3(TagLen) (((((uint32)(TagLen) - 0x2U) / 0x2U)) << 0x3U)

/**
 * @brief AES-CCM AAD format parameters
 */
#define AES_CCM_AAD_PAD_LEN_LITTLE  (0x2U)
#define AES_CCM_AAD_PAD_LEN_LARGE   (0x6U)
#define AES_CCM_AAD_FORMAT_DIVIDE   (0xFF00U)
#define AES_CCM_AAD_FORMAT_BYTE_1_2 (0xFEU)
#define AES_CCM_AAD_FORMAT_BYTE_0_3 (0xFFU)

/**
 * @brief AES-GCM IV parameters
 */
#define AES_GCM_IV_BYTESIZE_96BITS (0xCU)

#define AES_CMAC_PADDING_DATA_LITTLE (0x80000000U)
#define AES_CMAC_PADDING_DATA_BIG    (0x80U)

/** @} end of group Aes_Private_MacroDefinition */

/** @defgroup Aes_Private_TypeDefinition
 *  @{
 */

/** @} end of group Aes_Private_TypeDefinition */

/** @defgroup Aes_Global_VariableDefinition
 *  @{
 */

/** @} end of group Aes_Global_VariableDefinition */

/** @defgroup Aes_Private_VariableDefinition
 *  @{
 */

/**
 * @brief     Aes register address.
 */
static Reg_Aes_BfType *const Aes_RegBfPtr = (Reg_Aes_BfType *)AES_BASE_ADDR;
static Reg_Aes_WType *const  Aes_RegWPtr = (Reg_Aes_WType *)AES_BASE_ADDR;

static boolean              Aes_IsInUpdate = FALSE;
static uint32               Aes_UpdateCount = 0U;
static Common_IntStatusType Aes_CmacVerifyFlag = COMMON_RESET;

static volatile Common_IntStatusType Aes_IntFlag = COMMON_SET;
static volatile Common_IntStatusType Aes_ErrorFlag = COMMON_RESET;

/**
 * @brief     AES ISR CallBack Vector structure
 */
static Isr_CbFuncType *Aes_IsrCb[AES_INT_NUM] = {NULL_PTR, NULL_PTR};

/**
 *  @brief AES key length in bytes
 */
static const uint32 Aes_KeyLengthInBytes[AES_TOTAL_ALGORITHMS] = {
    AES_KEY128_LEN_IN_BYTES, /*!< AES-128 length of key in bytes */
    AES_KEY192_LEN_IN_BYTES, /*!< AES-192 length of key in bytes */
    AES_KEY256_LEN_IN_BYTES, /*!< AES-256 length of key in bytes */
    AES_KEY128_LEN_IN_BYTES, /*!< SM4 length of key in bytes */
};

/** @} end of group Aes_Private_VariableDefinition */

/** @defgroup Aes_Private_FunctionDeclaration
 *  @{
 */
void              Aes_DriverIrqHandler(void);
static boolean    Aes_CheckParasForGenCcmB0(const uint8 TagLen, const uint32 IvLen,
                                            const uint32 DataLen);
static boolean    Aes_CheckAuthCryptParas(const Kmu_KeyInfoType *const   KmuConfig,
                                          const Aes_ConfigType *const    Config,
                                          const Aes_CryptDataType *const CryptDataStruct);
static boolean    Aes_CheckConfig(const Kmu_KeyInfoType *const KmuConfig,
                                  const Aes_ConfigType *const  Config);
static boolean    Aes_CheckKey(const Kmu_KeyInfoType *const KmuConfig,
                               const Aes_ConfigType *const  Config);
static boolean    Aes_CheckIv(const Aes_ConfigType *const Config);
static uint32     Aes_GetIntFromChar(const uint8 *const DataPtr, const uint32 DataLen);
static void       Aes_RevOneBlock(const uint32 InBlock[], uint32 OutBlock[]);
static void       Aes_CopyCharToIntBlock(const uint8 *const CharBlock, uint32 *const LongBlock,
                                         const uint32 DataLen);
static void       Aes_CopyIntToCharBlock(const uint32 *const LongBlock, uint8 *const CharBlock,
                                         const uint32 DataLen);
static void       Aes_SetKey(const uint32 Key[], const Aes_AlgorithmType AlgoMode);
static void       Aes_SetIv(const uint32 Iv[]);
static void       Aes_SetInputData(const uint32 InputData[]);
static void       Aes_GetOutputData(uint32 OutputData[]);
LOCAL_INLINE void Aes_SetCipherMode(const uint32 Mode);
static Common_ResultStatusType Aes_ExecuteCipherOpt(void);
static Common_ResultStatusType Aes_UpdateOneBlock(const uint32 InBlock[], uint32 OutBlock[]);
static Common_ResultStatusType Aes_UpdateOneBlockWithoutOutput(const uint32 InBlock[]);
static Common_ResultStatusType Aes_UpdateInWords(const uint8 InBlock[], uint8 OutBlock[],
                                                 const uint32 BlockNums);
static Common_ResultStatusType Aes_UpdateLessThanOneBlock(const uint8 InBlock[], uint8 OutBlock[],
                                                          const uint32 DataLen);
static Common_ResultStatusType Aes_UpdateInWordsWithoutOutput(const uint8  InBlock[],
                                                              const uint32 BlockNums);
static Common_ResultStatusType Aes_UpdateLessThanOneBlockWithoutOutput(const uint8  InBlock[],
                                                                       const uint32 DataLen);
static void                    Aes_GetTag(uint8 OutTag[], const uint8 TagLen);
static Common_ResultStatusType Aes_GenCcmB0AndCtrB0(const uint8 Iv[], const uint32 IvLen,
                                                    const Aes_CryptDataType *const AesLength,
                                                    uint32 B0[], uint32 CtrB0[]);
static Common_ResultStatusType Aes_UpdateCcmLittleAad(const uint8 Aad[], const uint32 AadLen);
static Common_ResultStatusType Aes_ExecuteGcmGhashForSettingGcmIv(const uint8  Iv[],
                                                                  const uint32 IvLen);
static Common_ResultStatusType Aes_SetGcmIv(const uint8 Iv[], const uint32 IvLen);
static Common_ResultStatusType Aes_SetCcmIv(const uint8 *const Iv, const uint32 IvLen,
                                            const uint32 TextLen, const uint32 AadLen,
                                            const uint8 TagLen);
static Common_ResultStatusType Aes_SetXtsDataKey(const Kmu_KeyInfoType *const KmuConfig,
                                                 const uint32 *const          DataKey,
                                                 const Aes_AlgorithmType      AlgoMode);
static Common_ResultStatusType Aes_SetModeIv(const Kmu_KeyInfoType *const KmuConfig,
                                             const Aes_ConfigType *const  Config,
                                             const uint32 TextLen, const uint32 AadLen,
                                             const uint8 TagLen);
static Common_ResultStatusType Aes_Config(const Kmu_KeyInfoType *const KmuConfig,
                                          const Aes_ConfigType *const Config, const uint32 TextLen,
                                          const uint32 AadLen, const uint8 TagLen);
static void                    Aes_Reset(void);
static void Aes_SetCmacFinishMode(const uint8 LastData[], const uint32 LastDataLen);
static Common_ResultStatusType Aes_UpdateCmacInternally(const uint8  InBlock[],
                                                        const uint32 DataLen);
static Common_ResultStatusType
Aes_CryptWithAuthByGcm(const Kmu_KeyInfoType *const KmuConfig, const Aes_ConfigType *const Config,
                       const Aes_CryptDataType *const CryptDataStruct, uint8 GenTag[]);
static Common_ResultStatusType
Aes_CryptWithAuthByCcm(const Kmu_KeyInfoType *const KmuConfig, const Aes_ConfigType *const Config,
                       const Aes_CryptDataType *const CryptDataStruct, uint8 GenTag[]);

/** @} end of group Aes_Private_FunctionDeclaration */

/** @defgroup Aes_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     AES done interrupt handle
 *
 * @param[in] none
 *
 * @return    none
 *
 */
void Aes_DriverIrqHandler(void)
{
    uint32 IntStatus;
    uint32 IntMaskStatus;

    /* Read the interrupt and error status */
    IntStatus = Aes_RegWPtr->AES_INTERRUPT_STATUS;
    /* only check enabled interrupt */
    IntMaskStatus = Aes_RegWPtr->AES_INTERRUPT_ENABLE;
    IntMaskStatus |= (IntMaskStatus << AES_INDEX_1);
    IntStatus = IntStatus & IntMaskStatus;
    /* clear the interrupt or error status */
    Aes_RegWPtr->AES_INTERRUPT_CLEAR = IntStatus;

    if (0U != (IntStatus & ((uint32)0x1U << (uint32)AES_INTR_INT)))
    {
        Aes_IntFlag = COMMON_SET;

        if (NULL_PTR != Aes_IsrCb[AES_INTR_INT])
        {
            Aes_IsrCb[AES_INTR_INT]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* This else clause is required */
    }

    if (0U != (IntStatus & ((uint32)0x1U << (uint32)AES_ERROR_INT)))
    {
        Aes_ErrorFlag = COMMON_SET;

        if (NULL_PTR != Aes_IsrCb[AES_ERROR_INT])
        {
            Aes_IsrCb[AES_ERROR_INT]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* This else clause is required */
    }

    Common_Dsb();
}

/**
 * @brief     check parameters for generating B0 and CTRB0
 *
 * @param[in] TagLen: The length of the tag in bytes.
 * @param[in] IvLen: The length of the iv in bytes.
 * @param[in] DataLen: The length of the data in bytes.
 *
 * @return    Ret:
 * @retval    TRUE: The parameters are valid
 * @retval    FALSE:The parameters are invalid
 *
 */
static boolean Aes_CheckParasForGenCcmB0(const uint8 TagLen, const uint32 IvLen,
                                         const uint32 DataLen)
{
    boolean      Ret = TRUE;
    const uint32 TempLen = AES_MAX_INDEX_BYTES_OF_BLOCK - IvLen;

    /*
     * TagLen is an element of  {4, 6, 8, 10, 12, 14, 16};
     * IvLen is an element of {7, 8, 9, 10, 11, 12, 13};
     * TempLen is an element of {2, 3, 4, 5, 6, 7, 8};
     * IvLen + TempLen =15;
     */
    if ((AES_CCM_TAG_LENGTH_MIN > (uint32)TagLen) || (AES_BLOCKSIZE_IN_BYTES < (uint32)TagLen) ||
        (0U != ((uint32)TagLen % AES_INDEX_2)))
    {
        Ret = FALSE;
    }
    /* IvLen is checked in Aes_CheckIv() */
    else if (((AES_CCM_TEMP_LENGTH_2 == TempLen) && (AES_CCM_DATA_LENGTH_MIN1 < DataLen)) ||
             ((AES_CCM_TEMP_LENGTH_3 == TempLen) && (AES_CCM_DATA_LENGTH_MIN2 < DataLen)))
    {
        Ret = FALSE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     check parameters validity of authenticated encryption/decryption function.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 * @param[in] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *            encryption/decryption/mac calculation.
 *
 * @return    IsValid:
 * @retval    TRUE: The parameters are valid
 * @retval    FALSE:The parameters are invalid
 *
 */
static boolean Aes_CheckAuthCryptParas(const Kmu_KeyInfoType *const   KmuConfig,
                                       const Aes_ConfigType *const    Config,
                                       const Aes_CryptDataType *const CryptDataStruct)
{
    boolean IsValid = FALSE;

    /* Check NULL pointers */
    if ((NULL_PTR != KmuConfig) && (NULL_PTR != Config) && (NULL_PTR != CryptDataStruct))
    {
        /* Check output buffer and text length */
        if ((NULL_PTR != (CryptDataStruct->OutText)) || (0U == (CryptDataStruct->TextLen)))
        {
            /* Check AAD buffer and AAD length */
            if ((NULL_PTR != (CryptDataStruct->Aad)) || (0U == (CryptDataStruct->AadLen)))
            {
                /* Check Tag buffer and Tag length */
                if ((NULL_PTR != CryptDataStruct->Tag) &&
                    (0U < (uint32)(CryptDataStruct->TagLen)) &&
                    (AES_BLOCKSIZE_IN_BYTES >= (uint32)CryptDataStruct->TagLen))
                {
                    IsValid = TRUE;
                }
                else
                {
                    /* Do nothing */
                }
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return IsValid;
}

/**
 * @brief     Check the validity of key and iv.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *
 * @return    IsValid:
 * @retval    TRUE: The key and iv are valid
 * @retval    FALSE:The key and iv are invalid
 *
 */
static boolean Aes_CheckConfig(const Kmu_KeyInfoType *const KmuConfig,
                               const Aes_ConfigType *const  Config)
{
    boolean IsValid = FALSE;

    if ((NULL_PTR != KmuConfig) && (NULL_PTR != Config))
    {
        COMMON_ASSERT((AES_ALG_AES_128 == (Config->Algo)) || (AES_ALG_AES_192 == (Config->Algo)) ||
                      (AES_ALG_AES_256 == (Config->Algo)) || (AES_ALG_SM4 == (Config->Algo)));

        if (KMU_EXTERNAL_KEY == KmuConfig->KeyUsageType)
        {
            IsValid = Aes_CheckKey(KmuConfig, Config);
        }
        else
        {
            IsValid = TRUE;
        }
        IsValid = Aes_CheckIv(Config) & IsValid;
    }
    else
    {
        /* do nothing */
    }

    return IsValid;
}

/**
 * @brief     Check the key validity.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 *
 * @return    Ret:
 * @retval    TRUE: The key is valid
 * @retval    FALSE:The key is invalid
 *
 */
static boolean Aes_CheckKey(const Kmu_KeyInfoType *const KmuConfig,
                            const Aes_ConfigType *const  Config)
{
    boolean            IsValid = TRUE;
    Aes_CipherModeType AlgoMode;

    if (NULL_PTR != KmuConfig->KeyPtr)
    {
        AlgoMode = Config->CipherMode;

        /* check keylen */
        if ((AES_MODE_XTS != AlgoMode) && (Aes_KeyLengthInBytes[Config->Algo] != KmuConfig->KeyLen))
        {
            IsValid = FALSE;
        }
        else
        {
            /* Do nothing */
        }

        if ((AES_MODE_XTS == AlgoMode) &&
            ((Aes_KeyLengthInBytes[Config->Algo] * AES_XTS_KEY_NUM) != KmuConfig->KeyLen))
        {
            IsValid = FALSE;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        IsValid = FALSE;
    }

    return IsValid;
}

/**
 * @brief     Check the IV validity.
 *
 * @param[in] Config: The cipher configuration.
 *
 * @return    Ret:
 * @retval    TRUE: The IV is valid
 * @retval    FALSE:The IV is invalid
 *
 */
static boolean Aes_CheckIv(const Aes_ConfigType *const Config)
{
    boolean                  IsValid = TRUE;
    const Aes_CipherModeType AlgoMode = Config->CipherMode;

    if ((AES_MODE_ECB != AlgoMode) && (AES_MODE_CMAC != AlgoMode))
    {
        if (NULL_PTR == Config->Iv)
        {
            IsValid = FALSE;
        }
        else
        {
            /* IvLen == 16 bytes is required for CBC, CFB, OFB, CTR and XTS modes. */
            if (((AES_MODE_CCM != AlgoMode) && (AES_MODE_GCM != AlgoMode)) &&
                (AES_BLOCKSIZE_IN_BYTES != Config->IvLen))
            {
                IsValid = FALSE;
            }
            /* In CCM modes, IvLen is an element of {7, 8, 9, 10, 11, 12, 13}. */
            else if ((AES_MODE_CCM == AlgoMode) && ((AES_CCM_IV_LENGTH_MIN > Config->IvLen) ||
                                                    (AES_CCM_IV_LENGTH_MAX < Config->IvLen)))
            {
                IsValid = FALSE;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    /* Iv is not required for ECB and CMAC mode. */
    else
    {
        /* Do nothing */
    }

    return IsValid;
}

/**
 * @brief     Combines four consecutive bytes of data in a character buffer into an integer
 *
 * @param[in] DataPtr: The char buffer holding the input data
 * @param[in] DataLen: The length in bytes of the char buffer holding the input data
 *
 * @return    an integer data.
 *
 */
static uint32 Aes_GetIntFromChar(const uint8 *const DataPtr, const uint32 DataLen)
{
    uint32 Count;
    uint32 OutData = 0U;

    if (DataLen <= AES_WORDSIZE_IN_BYTES)
    {
        for (Count = 0U; Count < DataLen; Count++)
        {
            OutData |= (((uint32)DataPtr[Count]) << (AES_BYTESIZE_IN_BITS * Count));
        }
    }
    else
    {
        /* Do nothing */
    }

    return OutData;
}

/**
 * @brief      Revert one block data function.
 *
 * @param[in]  InBlock: The int buffer holding the raw input data
 * @param[out] OutBlock: The int buffer for the storing reversed output data.
 *
 * @return     none
 *
 */
static void Aes_RevOneBlock(const uint32 InBlock[], uint32 OutBlock[])
{
    AES_UTIL_REV(InBlock[AES_INDEX_0], OutBlock[AES_INDEX_0]);
    AES_UTIL_REV(InBlock[AES_INDEX_1], OutBlock[AES_INDEX_1]);
    AES_UTIL_REV(InBlock[AES_INDEX_2], OutBlock[AES_INDEX_2]);
    AES_UTIL_REV(InBlock[AES_INDEX_3], OutBlock[AES_INDEX_3]);
}

/**
 * @brief      Copy data from char buffer to int buffer.
 *
 * @param[in]  CharBlock: The char buffer holding the input data
 * @param[out] LongBlock: The int buffer for the storing output data.
 * @param[in]  DataLen:The length of the data in bytes.
 *
 * @return     none
 *
 */
static void Aes_CopyCharToIntBlock(const uint8 *const CharBlock, uint32 *const LongBlock,
                                   const uint32 DataLen)
{
    uint32       Count;
    const uint32 WordNum = DataLen / AES_WORDSIZE_IN_BYTES;
    const uint32 LastWordLen = DataLen % AES_WORDSIZE_IN_BYTES;

    if (WordNum <= AES_MAX_KEY_LENGTH_IN_WORDS)
    {
        /* Loop process the complete words */
        for (Count = 0U; Count < WordNum; Count++)
        {
            LongBlock[Count] = Aes_GetIntFromChar(&CharBlock[Count * AES_WORDSIZE_IN_BYTES],
                                                  AES_WORDSIZE_IN_BYTES);
        }
        /* Process the last incomplete word */
        if (0U != LastWordLen)
        {
            LongBlock[Count] =
                Aes_GetIntFromChar(&CharBlock[Count * AES_WORDSIZE_IN_BYTES], LastWordLen);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Copy data from int buffer to char buffer.
 *
 * @param[in]  LongBlock: The int buffer holding the input data
 * @param[out] CharBlock: The char buffer for the storing output data.
 * @param[in]  DataLen:The length of the data in bytes.
 *
 * @return     none
 *
 */
static void Aes_CopyIntToCharBlock(const uint32 *const LongBlock, uint8 *const CharBlock,
                                   const uint32 DataLen)
{
    uint32 Count;

    if (DataLen <= AES_BLOCKSIZE_IN_BYTES)
    {
        for (Count = 0U; Count < DataLen; Count++)
        {
            CharBlock[Count] = (uint8)((LongBlock[Count / AES_WORDSIZE_IN_BYTES] >>
                                        (AES_BYTESIZE_IN_BITS * (Count % AES_WORDSIZE_IN_BYTES))) &
                                       AES_BYTE0_MASK);
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief     Set key data function
 *
 * @param[in] Key: Pointer to AES key array, key length must be 128/192/256 bits.
 * @param[in] AlgoMode: Cypher algorithm: AES-128, AES-192, AES-256, SM4
 *
 * @return    none
 *
 */
static void Aes_SetKey(const uint32 Key[], const Aes_AlgorithmType AlgoMode)
{
    const uint32 KeyLenInWord = Aes_KeyLengthInBytes[AlgoMode] / AES_WORDSIZE_IN_BYTES;

    Aes_RegWPtr->AES_KEY0 = Key[KeyLenInWord - AES_INDEX_1];
    Aes_RegWPtr->AES_KEY1 = Key[KeyLenInWord - AES_INDEX_2];
    Aes_RegWPtr->AES_KEY2 = Key[KeyLenInWord - AES_INDEX_3];
    Aes_RegWPtr->AES_KEY3 = Key[KeyLenInWord - AES_INDEX_4];

    if (AES_ALG_AES_192 == AlgoMode)
    {
        Aes_RegWPtr->AES_KEY4 = Key[AES_INDEX_1];
        Aes_RegWPtr->AES_KEY5 = Key[AES_INDEX_0];
    }
    else if (AES_ALG_AES_256 == AlgoMode)
    {
        Aes_RegWPtr->AES_KEY4 = Key[AES_INDEX_3];
        Aes_RegWPtr->AES_KEY5 = Key[AES_INDEX_2];
        Aes_RegWPtr->AES_KEY6 = Key[AES_INDEX_1];
        Aes_RegWPtr->AES_KEY7 = Key[AES_INDEX_0];
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief     Set iv data function
 *
 * @param[in] Iv:  Pointer to AES iv array, iv length must be 128 bits.
 *
 * @return    none
 *
 */
static void Aes_SetIv(const uint32 Iv[])
{
    Aes_RegWPtr->AES_INIT_VECTOR0 = Iv[AES_INDEX_3];
    Aes_RegWPtr->AES_INIT_VECTOR1 = Iv[AES_INDEX_2];
    Aes_RegWPtr->AES_INIT_VECTOR2 = Iv[AES_INDEX_1];
    Aes_RegWPtr->AES_INIT_VECTOR3 = Iv[AES_INDEX_0];
}

/**
 * @brief     Set one block input data function.
 *
 * @param[in] InputData:  Pointer to AES input data array.
 *
 * @return    none
 *
 */
static void Aes_SetInputData(const uint32 InputData[])
{
    Aes_RegWPtr->AES_INPUT_DATA0 = InputData[AES_INDEX_3];
    Aes_RegWPtr->AES_INPUT_DATA1 = InputData[AES_INDEX_2];
    Aes_RegWPtr->AES_INPUT_DATA2 = InputData[AES_INDEX_1];
    Aes_RegWPtr->AES_INPUT_DATA3 = InputData[AES_INDEX_0];
}

/**
 * @brief      Get one block output data function.
 *
 * @param[out] OutputData: Point to the buffer used to store the output data.
 *
 * @return     none.
 *
 */
static void Aes_GetOutputData(uint32 OutputData[])
{
    OutputData[AES_INDEX_0] = Aes_RegWPtr->AES_OUTPUT_DATA3;
    OutputData[AES_INDEX_1] = Aes_RegWPtr->AES_OUTPUT_DATA2;
    OutputData[AES_INDEX_2] = Aes_RegWPtr->AES_OUTPUT_DATA1;
    OutputData[AES_INDEX_3] = Aes_RegWPtr->AES_OUTPUT_DATA0;
}

/**
 * @brief     Set AES block cipher mode function.
 *
 * @param[in] Mode:  AES cipher mode code
 *
 * @return    none
 *
 */
LOCAL_INLINE void Aes_SetCipherMode(const uint32 Mode)
{
    Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE = Mode;
}

/**
 * @brief     Execute one AES operation function.
 *
 * @param[in] none
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update successful.
 * @retval    COMMON_ERR : update failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_ExecuteCipherOpt(void)
{
    Common_IntStatusType    IntStatus;
    Common_IntStatusType    ErrorStatus;
    Common_IntStatusType    IntFlagStatus;
    Common_IntStatusType    ErrorFlagStatus;
    volatile uint32         TimeoutValue = 0U;
    Common_ResultStatusType Ret = COMMON_ERR;

    IntFlagStatus = Aes_IntFlag;
    if (COMMON_RESET == IntFlagStatus)
    {
        Ret = COMMON_BUSY;
    }
    else
    {
        Aes_IntFlag = COMMON_RESET;
        Aes_ErrorFlag = COMMON_RESET;
        Aes_RegWPtr->AES_INTERRUPT_CLEAR = AES_INT_MASK_ALL;
        Aes_RegWPtr->AES_CTRL = 0x1U;

        while (TimeoutValue < AES_TIMEOUT_WAIT_CNT)
        {
            IntStatus = (Common_IntStatusType)(Aes_RegBfPtr->AES_INTERRUPT_STATUS.INTR_STATUS);
            ErrorStatus = (Common_IntStatusType)(Aes_RegBfPtr->AES_INTERRUPT_STATUS.ERROR_STATUS);
            IntFlagStatus = Aes_IntFlag;
            ErrorFlagStatus = Aes_ErrorFlag;
            if (((COMMON_SET == IntStatus) || (COMMON_SET == IntFlagStatus)) ||
                (COMMON_SET == ErrorFlagStatus) || (COMMON_SET == ErrorStatus))
            {
                if ((COMMON_RESET == ErrorFlagStatus) && (COMMON_RESET == ErrorStatus))
                {
                    Ret = COMMON_SUCC;
                }
                else
                {
                    /* Do nothing */
                }
                break;
            }
            else
            {
                /* Do nothing */
            }

            TimeoutValue++;
        }

        Aes_IntFlag = COMMON_SET;
    }

    return Ret;
}

/**
 * @brief      Update one block text data function.
 *
 * @param[in]  InBlock: The buffer holding the input text
 * @param[out] OutBlock: The buffer for the storing output text.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_UpdateOneBlock(const uint32 InBlock[], uint32 OutBlock[])
{
    Common_ResultStatusType Ret;

    Aes_SetInputData(InBlock);
    Ret = Aes_ExecuteCipherOpt();
    if (COMMON_SUCC == Ret)
    {
        Aes_GetOutputData(OutBlock);
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     Update one block unencrypted/non-decrypted AAD and iv data function.
 *
 * @param[in] InBlock: The buffer holding the input text
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update successful.
 * @retval    COMMON_ERR : update failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_UpdateOneBlockWithoutOutput(const uint32 InBlock[])
{
    Aes_SetInputData(InBlock);
    return Aes_ExecuteCipherOpt();
}

/**
 * @brief      Update multi blocks of text data function.
 *             The input and output buffer type is int array.
 *
 * @param[in]  InBlock: The buffer holding the input text
 * @param[out] OutBlock: The buffer for the storing output text.
 * @param[in]  BlockNums: The block numbers.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 * @note       This function will automatically convert the data endian.
 *
 */
static Common_ResultStatusType Aes_UpdateInWords(const uint8 InBlock[], uint8 OutBlock[],
                                                 const uint32 BlockNums)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint32                  Count;
    uint32                  Pos;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};

    if (BlockNums <= AES_MAX_BLOCK_NUMS)
    {
        for (Count = 0U; Count < BlockNums; Count++)
        {
            Pos = Count * AES_BLOCKSIZE_IN_BYTES;
            Aes_CopyCharToIntBlock(&InBlock[Pos], BlockBuf, AES_BLOCKSIZE_IN_BYTES);
            Ret = Aes_UpdateOneBlock(BlockBuf, BlockBuf);
            if (COMMON_SUCC != Ret)
            {
                break;
            }
            else
            {
                Aes_CopyIntToCharBlock(BlockBuf, &OutBlock[Pos], AES_BLOCKSIZE_IN_BYTES);
            }
        }
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

/**
 * @brief      Update less than one block size of text data function.
 *             The input and output buffer type is char array.
 *
 * @param[in]  InBlock: The buffer holding the input text
 * @param[out] OutBlock: The buffer for the storing output text.
 * @param[in]  DataLen: The data length is in bytes.
 *                      It data length can be 1~15 bytes.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 *
 * @note       This function will automatically convert the data endian.
 *
 */
static Common_ResultStatusType Aes_UpdateLessThanOneBlock(const uint8 InBlock[], uint8 OutBlock[],
                                                          const uint32 DataLen)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};
    uint32                  TempDataLen = AES_UTIL_SIZE_IN_WORDS(DataLen) * AES_WORDSIZE_IN_BYTES;
    uint32                  EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    TempDataLen = (0U == EndianMode) ? TempDataLen : DataLen;

    if ((DataLen > 0U) && (DataLen < AES_BLOCKSIZE_IN_BYTES))
    {
        Aes_CopyCharToIntBlock(InBlock, BlockBuf, TempDataLen);
        Ret = Aes_UpdateOneBlock(BlockBuf, BlockBuf);
        if (COMMON_SUCC == Ret)
        {
            EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_OUT);
            TempDataLen = (0U == EndianMode) ? TempDataLen : DataLen;
            Aes_CopyIntToCharBlock(BlockBuf, OutBlock, TempDataLen);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Update multi blocks of AAD and iv data function.
 *             The input and output buffer type is int array.
 *
 * @param[in]  InBlock: The buffer holding the input data
 * @param[in]  BlockNums: The block numbers.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: update successful.
 * @retval     COMMON_ERR : update failed.
 * @retval     COMMON_BUSY: KMU or AES is busy.
 *
 * @note       This function will automatically convert the data endian.
 *
 */
static Common_ResultStatusType Aes_UpdateInWordsWithoutOutput(const uint8  InBlock[],
                                                              const uint32 BlockNums)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint32                  Count;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};

    if (BlockNums <= AES_MAX_BLOCK_NUMS)
    {
        for (Count = 0U; Count < BlockNums; Count++)
        {
            Aes_CopyCharToIntBlock(&InBlock[Count * AES_BLOCKSIZE_IN_BYTES], BlockBuf,
                                   AES_BLOCKSIZE_IN_BYTES);
            Ret = Aes_UpdateOneBlockWithoutOutput(BlockBuf);
            if (COMMON_SUCC != Ret)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     Update less than one block size of AAD and iv data function.
 *            The input buffer type is char array.
 *
 * @param[in] InBlock: The buffer holding the input text
 * @param[in] DataLen: The data length is in bytes.
 *                     It data length can be 1~15 bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update successful.
 * @retval    COMMON_ERR : update failed.
 *
 * @note      This function will automatically convert the data endian.
 *
 */
static Common_ResultStatusType Aes_UpdateLessThanOneBlockWithoutOutput(const uint8  InBlock[],
                                                                       const uint32 DataLen)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};
    uint32                  TempDataLen = AES_UTIL_SIZE_IN_WORDS(DataLen) * AES_WORDSIZE_IN_BYTES;
    const uint32            EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    TempDataLen = (0U == EndianMode) ? TempDataLen : DataLen;

    if ((0U < DataLen) && (AES_BLOCKSIZE_IN_BYTES > DataLen))
    {
        Aes_CopyCharToIntBlock(InBlock, BlockBuf, TempDataLen);
        Ret = Aes_UpdateOneBlockWithoutOutput(BlockBuf);
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Get tag data function.
 *
 * @param[out] OutTag: The buffer for storing the tag.
 * @param[in]  TagLen: The length of the tag in bytes
 *
 * @return     none
 *
 */
static void Aes_GetTag(uint8 OutTag[], const uint8 TagLen)
{
    uint32       BlockBuf[AES_BLOCKSIZE_IN_WORDS];
    uint32       TempTagLen = AES_UTIL_SIZE_IN_WORDS((uint32)TagLen) * AES_WORDSIZE_IN_BYTES;
    const uint32 EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_OUT);

    TempTagLen = (0U == EndianMode) ? TempTagLen : TagLen;
    Aes_GetOutputData(BlockBuf);
    Aes_CopyIntToCharBlock(BlockBuf, OutTag, TempTagLen);
}

/**
 * @brief      Generate B0 and CTRB0 function for CCM block cipher mode.
 *
 * @param[in]  Iv:  The buffer holding the iv data
 * @param[in]  IvLen: The length of the iv in bytes.
 * @param[in]  AesLength: The struct contains lengths of text, AAD and tag in bytes.
 * @param[out] B0: The buffer for the output B0.
 * @param[out] CtrB0: The buffer for the output ctrB0.
 *
 * @return     Ret:
 * @retval     COMMON_SUCC: generate successful.
 * @retval     COMMON_ERR : generate failed.
 *
 * @note       The output B0 and ctrB0 data endian mode is big-endian.
 *
 */
static Common_ResultStatusType Aes_GenCcmB0AndCtrB0(const uint8 Iv[], const uint32 IvLen,
                                                    const Aes_CryptDataType *const AesLength,
                                                    uint32 B0[], uint32 CtrB0[])
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  Count;
    uint8                   TempLen;
    uint32                  DataLen = AesLength->TextLen;
    uint32                  Flags;
    uint8                   B0Ptr[AES_BLOCKSIZE_IN_BYTES];
    uint8                   CtrB0Ptr[AES_BLOCKSIZE_IN_BYTES];

    if (TRUE == Aes_CheckParasForGenCcmB0(AesLength->TagLen, IvLen, DataLen))
    {
        TempLen = (uint8)(AES_MAX_INDEX_BYTES_OF_BLOCK - IvLen);
        /**
         * Formatted B0:
         * Octet number:  |0     |1 ... 15-TempLen |16-TempLen ... 15|
         * Contents    :  |Flags |N                |Q                |
         *
         * With Flags as (bits):
         * 7        0
         * 6        AAD present?
         * 5 .. 3   (TagLen - 2) / 2
         * 2 .. 0   TempLen - 1
         *
         * Formatted CtrB0:
         * Octet number:  |0     |1 ... IvLen|iv_len+1 ... 15|
         * Contents    :  |Flags |N          |counter(0)     |
         *
         * With Flags as (bits):
         * 7 .. 3   0
         * 2 .. 0   TempLen - 1
         */
        /* set B0 and CTRB0 Flags */
        if ((AesLength->AadLen) > 0U)
        {
            Flags = (uint32)0x1U << AES_SHIFT_LENGTH_6BITS;
        }
        else
        {
            Flags = 0U;
        }
        Flags |= (AES_CCM_B0_FLAG_BIT_5_3(AesLength->TagLen));
        Flags |= ((uint32)TempLen - 0x1U);

        B0Ptr[AES_INDEX_0] = (uint8)Flags;
        CtrB0Ptr[AES_INDEX_0] = (uint8)((uint32)TempLen - 0x1U);

        for (Count = 0U; Count < AES_MAX_INDEX_BYTES_OF_BLOCK; Count++)
        {
            if (Count < IvLen)
            {
                B0Ptr[Count + AES_INDEX_1] = Iv[Count];
                CtrB0Ptr[Count + AES_INDEX_1] = Iv[Count];
            }
            else
            {
                B0Ptr[Count + AES_INDEX_1] = 0U;
                CtrB0Ptr[Count + AES_INDEX_1] = 0U;
            }
        }

        /* Set B0's Q */
        Count = 0U;
        for (; Count < (uint32)TempLen; Count++)
        {
            B0Ptr[AES_MAX_INDEX_BYTES_OF_BLOCK - Count] = (uint8)(DataLen & AES_BYTE0_MASK);
            DataLen >>= AES_BYTESIZE_IN_BITS;
            if (0U == DataLen)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
        /* set CTRB0 counter to 0 */
        CtrB0Ptr[AES_MAX_INDEX_BYTES_OF_BLOCK] = 0U;

        Aes_CopyCharToIntBlock(B0Ptr, B0, AES_BLOCKSIZE_IN_BYTES);
        Aes_CopyCharToIntBlock(CtrB0Ptr, CtrB0, AES_BLOCKSIZE_IN_BYTES);
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

/**
 * @brief     Update little endian CCM AAD function.
 *
 * @param[in] Aad: The buffer holding the input additional authenticated data(AAD).
 * @param[in] AadLen: The length of the AAD in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: encryption/decryption update AAD successful.
 * @retval    COMMON_ERR : encryption/decryption update AAD failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      1) To simplify the design, this function can only be called once
 *               during the entire CCM protocol computation.
 *            2) If the Aad is stored in a little endian, the Aad buffer size
 *               needs to be a multiple of 4 bytes. If the Aad length is not a
 *               multiple of 4 bytes, then the last word should be 0 in the low
 *               order, for example:
 *               0xF1000000(AadLen == 1), 0xF1F20000(AadLen == 2), 0xF1F2F300(AadLen == 3).
 *
 */
static Common_ResultStatusType Aes_UpdateCcmLittleAad(const uint8 Aad[], const uint32 AadLen)
{
    Common_ResultStatusType Ret;
    uint32                  Count;
    uint32                  DataLen;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS + 0x1U];
    uint8                   PadLen;
    uint32                  AdIndex = 0U;
    uint32                  BlockNums;
    uint32                  LastData;

    if (AadLen < AES_CCM_AAD_FORMAT_DIVIDE)
    {
        /*
         * BlockBuf:  Byte3            | Byte2            | Byte1 | Byte0
         * AadLen:    AadLen(Bit15:8)  | AadLen(Bit7:0)   |   0   |   0
         */
        BlockBuf[AES_INDEX_0] = AadLen << AES_SHIFT_LENGTH_16BITS;
        BlockBuf[AES_INDEX_1] = 0U;
        BlockBuf[AES_INDEX_2] = 0U;
        BlockBuf[AES_INDEX_3] = 0U;
        BlockBuf[AES_INDEX_4] = 0U;
        PadLen = AES_CCM_AAD_PAD_LEN_LITTLE;
    }
    else
    {
        /*
         * BlockBuf[0]:  Byte3           | Byte2          | Byte1            | Byte0
         * AadLen:       0xFF            | 0xFE           | AadLen(Bit31:24) | AadLen(Bit23:16)
         *
         * BlockBuf[1]:  Byte7           | Byte6          | Byte5            | Byte4
         * AadLen:       AadLen(Bit15:8) | AadLen(Bit7:0) |   0              |   0
         */
        BlockBuf[0U] = ((uint32)AES_CCM_AAD_FORMAT_BYTE_0_3 << AES_SHIFT_LENGTH_24BITS) |
                       ((uint32)AES_CCM_AAD_FORMAT_BYTE_1_2 << AES_SHIFT_LENGTH_16BITS) |
                       (AadLen >> AES_SHIFT_LENGTH_16BITS);
        BlockBuf[AES_INDEX_1] = AadLen << AES_SHIFT_LENGTH_16BITS;
        BlockBuf[AES_INDEX_2] = 0U;
        BlockBuf[AES_INDEX_3] = 0U;
        BlockBuf[AES_INDEX_4] = 0U;
        PadLen = AES_CCM_AAD_PAD_LEN_LARGE;
    }

    BlockNums = (uint32)AES_UTIL_SIZE_IN_BLOCKS((uint64)AadLen + (uint64)PadLen);
    DataLen = (uint32)PadLen / AES_WORDSIZE_IN_BYTES;

    for (Count = 0U; Count < BlockNums; Count++)
    {
        while (DataLen < AES_BLOCKSIZE_IN_WORDS)
        {
            if (AES_WORDSIZE_IN_BYTES <= (AadLen - AdIndex))
            {
                BlockBuf[DataLen] &= AES_UPPER_HALF_WORD_MASK;
                BlockBuf[DataLen] |=
                    (((uint32)Aad[AdIndex + AES_INDEX_2]) |
                     (((uint32)Aad[AdIndex + AES_INDEX_3]) << AES_SHIFT_LENGTH_8BITS));
                BlockBuf[DataLen + 0x1U] &= AES_LOWER_HALF_WORD_MASK;
                BlockBuf[DataLen + 0x1U] |=
                    ((((uint32)Aad[AdIndex]) << AES_SHIFT_LENGTH_16BITS) |
                     (((uint32)Aad[AdIndex + 0x1U]) << AES_SHIFT_LENGTH_24BITS));

                AdIndex += AES_WORDSIZE_IN_BYTES;
                if (AdIndex == AadLen)
                {
                    BlockBuf[DataLen + 0x1U] &= AES_UPPER_HALF_WORD_MASK;

                    DataLen += 0x1U;
                }
                else
                {
                    /* Do nothing */
                }
                DataLen += 0x1U;
            }
            else if (0x1U <= (AadLen - AdIndex))
            {
                LastData = Aes_GetIntFromChar(&Aad[AdIndex], AES_WORDSIZE_IN_BYTES);

                BlockBuf[DataLen] &= AES_UPPER_HALF_WORD_MASK;
                BlockBuf[DataLen] |= (LastData >> AES_HALF_WORD_SIZE_IN_BITS);

                DataLen += 0x1U;
                BlockBuf[DataLen] = (LastData << AES_HALF_WORD_SIZE_IN_BITS);

                DataLen += 0x1U;
                AdIndex = AadLen;
            }
            else
            {
                break;
            }
        }
        DataLen = 0U;

        /* AES_IP_ENDIAN_MODE == AES_ENDIAN_LITTLE */
        Aes_SetInputData(BlockBuf);

        Ret = Aes_ExecuteCipherOpt();
        if (COMMON_SUCC != Ret)
        {
            break;
        }
        else
        {
            /* Do nothing */
        }

        BlockBuf[AES_INDEX_0] = BlockBuf[AES_BLOCKSIZE_IN_WORDS] & AES_UPPER_HALF_WORD_MASK;
        BlockBuf[AES_INDEX_1] = 0U;
        BlockBuf[AES_INDEX_2] = 0U;
        BlockBuf[AES_INDEX_3] = 0U;
    }

    return Ret;
}

/**
 * @brief     Execute GCM GHASH Function.
 *
 * @param[in] Iv:  The buffer holding the iv data
 * @param[in] IvLen: The length of the iv in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: set successful.
 * @retval    COMMON_ERR : set failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_ExecuteGcmGhashForSettingGcmIv(const uint8  Iv[],
                                                                  const uint32 IvLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  LastDataLen;
    uint32                  BlockNums;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS];
    uint64                  IvLenBit;
    const uint32            EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    if (0U == IvLen)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        LastDataLen = IvLen % AES_BLOCKSIZE_IN_BYTES;
        BlockNums = IvLen / AES_BLOCKSIZE_IN_BYTES;
        if (BlockNums > 0U)
        {
            Ret = Aes_UpdateInWordsWithoutOutput(Iv, BlockNums);
        }
        else
        {
            /* Do nothing */
        }

        if ((COMMON_SUCC == Ret) && (LastDataLen > 0U))
        {
            Ret = Aes_UpdateLessThanOneBlockWithoutOutput(&Iv[BlockNums * AES_BLOCKSIZE_IN_BYTES],
                                                          LastDataLen);
        }
        else
        {
            /* Do nothing */
        }

        if (COMMON_SUCC == Ret)
        {
            IvLenBit = (uint64)IvLen * (uint64)AES_BYTESIZE_IN_BITS;

            BlockBuf[AES_INDEX_3] =
                (((uint32)IvLenBit & AES_BYTE0_MASK) << AES_SHIFT_LENGTH_24BITS) |
                (((uint32)IvLenBit & AES_BYTE1_MASK) << AES_SHIFT_LENGTH_8BITS) |
                (((uint32)IvLenBit & AES_BYTE2_MASK) >> AES_SHIFT_LENGTH_8BITS) |
                (((uint32)IvLenBit & AES_BYTE3_MASK) >> AES_SHIFT_LENGTH_24BITS);
            BlockBuf[AES_INDEX_2] = ((uint32)(IvLenBit >> AES_SHIFT_LENGTH_8BITS)) & AES_BYTE3_MASK;
            BlockBuf[AES_INDEX_1] = 0U;
            BlockBuf[AES_INDEX_0] = 0U;

            if ((uint32)AES_ENDIAN_LITTLE == EndianMode)
            {
                Aes_RevOneBlock(BlockBuf, BlockBuf);
            }
            else
            {
                /* Do nothing */
            }
            Ret = Aes_UpdateOneBlockWithoutOutput(BlockBuf);
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

/**
 * @brief     Set GCM IV function
 *
 * @param[in] Iv:  The buffer holding the iv data
 * @param[in] IvLen: The length of the iv in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: set successful.
 * @retval    COMMON_ERR : set failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_SetGcmIv(const uint8 Iv[], const uint32 IvLen)
{
    Common_ResultStatusType Ret;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};

    if (AES_GCM_IV_BYTESIZE_96BITS == IvLen)
    {
        Aes_CopyCharToIntBlock(Iv, BlockBuf, AES_GCM_IV_BYTESIZE_96BITS);
        Aes_SetIv(BlockBuf);
        Ret = Aes_ExecuteCipherOpt();
    }
    else
    {
        Ret = Aes_ExecuteCipherOpt();
        if (COMMON_SUCC == Ret)
        {
            Aes_SetCipherMode(AES_CIPHER_GCM_GHASH);
            Ret = Aes_ExecuteGcmGhashForSettingGcmIv(Iv, IvLen);
            if (COMMON_SUCC == Ret)
            {
                Aes_SetCipherMode(AES_CIPHER_GCM_FINISH_IV);
                Ret = Aes_ExecuteCipherOpt();
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

/**
 * @brief     Set CCM IV function
 *
 * @param[in] Config: The cipher configuration.
 * @param[in] TextLen: The length of the text in bytes.
 * @param[in] AadLen: The length of the AAD in bytes.
 * @param[in] TagLen: The length of the tag in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: set successful.
 * @retval    COMMON_ERR : set failed.
 *
 */
static Common_ResultStatusType Aes_SetCcmIv(const uint8 *const Iv, const uint32 IvLen,
                                            const uint32 TextLen, const uint32 AadLen,
                                            const uint8 TagLen)
{
    Common_ResultStatusType Ret;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};
    uint32                  B0[AES_BLOCKSIZE_IN_WORDS] = {0};
    uint32                  CtrB0[AES_BLOCKSIZE_IN_WORDS] = {0};
    const uint8            *IvPtr;
    uint8                   IvBuf[AES_BLOCKSIZE_IN_BYTES];
    Aes_CryptDataType       AesLength;
    const uint32            EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    AesLength.TextLen = TextLen;
    AesLength.AadLen = AadLen;
    AesLength.TagLen = TagLen;
    AesLength.InText = NULL_PTR;
    AesLength.OutText = NULL_PTR;
    AesLength.Aad = NULL_PTR;
    AesLength.Tag = NULL_PTR;

    IvPtr = Iv;
    if ((uint32)AES_ENDIAN_LITTLE == EndianMode)
    {
        Aes_CopyCharToIntBlock(Iv, BlockBuf,
                               (AES_UTIL_SIZE_IN_WORDS(IvLen) * AES_WORDSIZE_IN_BYTES));
        Aes_RevOneBlock(BlockBuf, BlockBuf);
        Aes_CopyIntToCharBlock(BlockBuf, IvBuf, IvLen);
        IvPtr = IvBuf;
    }
    else
    {
        /* Do nothing */
    }

    Ret = Aes_GenCcmB0AndCtrB0(IvPtr, IvLen, &AesLength, B0, CtrB0);

    if (COMMON_SUCC == Ret)
    {
        if ((uint32)AES_ENDIAN_LITTLE == EndianMode)
        {
            Aes_RevOneBlock(B0, B0);
            Aes_RevOneBlock(CtrB0, CtrB0);
        }
        else
        {
            /* Do nothing */
        }

        Aes_SetIv(CtrB0);
        Aes_SetInputData(B0);
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     Set Data Key of XTS mode.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] DataKey: The buffer holding the data key.
 * @param[in] KeyLenInWord: The length of key in words, which is 4, 6, 8 words.
 * @param[in] AlgoMode: Cypher algorithm: AES-128, AES-192, AES-256, SM4
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: config successful.
 * @retval    COMMON_ERR : config failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_SetXtsDataKey(const Kmu_KeyInfoType *const KmuConfig,
                                                 const uint32 *const          DataKey,
                                                 const Aes_AlgorithmType      AlgoMode)
{
    Common_ResultStatusType Ret;

    Aes_SetCipherMode(AES_CIPHER_XTS_TWEAK);
    Ret = Aes_ExecuteCipherOpt();
    if (COMMON_SUCC == Ret)
    {
        if (KMU_INTERNAL_KEY == KmuConfig->KeyUsageType)
        {
            /* set XTS internal data key */
            Ret = Kmu_LoadKey(KmuConfig->XtsDataKeyBank, KmuConfig->XtsDataKeyId, KmuConfig->OpMode,
                              KmuConfig->KeyType, KMU_NORMAL_CMD);
        }
        else
        {
            /* set XTS external data key */
            Aes_SetKey(DataKey, AlgoMode);
        }

        if (COMMON_SUCC == Ret)
        {
            /* xts_tweak_enc-->xts_init */
            Aes_SetCipherMode(AES_CIPHER_XTS_INIT);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     Set IV data for all block cipher modes.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 * @param[in] Config: The cipher configuration.
 * @param[in] TextLen: The length of the text in bytes.
 * @param[in] AadLen: The length of the AAD in bytes.
 * @param[in] TagLen: The length of the tag in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: Set IV successful.
 * @retval    COMMON_ERR : Set IV failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      Only CCM mode needs to set the length of text, AAD and tag.
 *
 */
static Common_ResultStatusType Aes_SetModeIv(const Kmu_KeyInfoType *const KmuConfig,
                                             const Aes_ConfigType *const  Config,
                                             const uint32 TextLen, const uint32 AadLen,
                                             const uint8 TagLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  BlockBuf[AES_KEY256_LEN_IN_BYTES / AES_WORDSIZE_IN_BYTES] = {0};

    switch (Config->CipherMode)
    {
        case AES_MODE_ECB:
        case AES_MODE_CMAC:
            Ret = COMMON_SUCC;
            break;

        case AES_MODE_CBC:
        case AES_MODE_OFB:
        case AES_MODE_CTR:
        case AES_MODE_CFB:
        case AES_MODE_XTS:
            /* set iv */
            Aes_CopyCharToIntBlock(Config->Iv, BlockBuf, AES_BLOCKSIZE_IN_BYTES);
            Aes_SetIv(BlockBuf);

            if (AES_MODE_XTS == Config->CipherMode)
            {
                /* set XTS data key */
                Aes_CopyCharToIntBlock(&KmuConfig->KeyPtr[Aes_KeyLengthInBytes[Config->Algo]],
                                       BlockBuf, Aes_KeyLengthInBytes[Config->Algo]);
                Ret = Aes_SetXtsDataKey(KmuConfig, BlockBuf, Config->Algo);
            }
            else
            {
                /* Do nothing */
            }
            break;

        case AES_MODE_CCM:
            Ret = Aes_SetCcmIv(Config->Iv, Config->IvLen, TextLen, AadLen, TagLen);
            break;

        case AES_MODE_GCM:
            Ret = Aes_SetGcmIv(Config->Iv, Config->IvLen);
            break;

        default:
            Ret = COMMON_ERR;
            break;
    }

    return Ret;
}

/**
 * @brief     Config AES function for all block cipher mode. AES must work in 2-divided clock.
 *
 * @param[in] KmuConfig: Kmu key information definition.
 *            Only KMU_NORMAL_CMD is supported for KmuConfig->CmdType.
 * @param[in] Config: The cipher configuration.
 * @param[in] TextLen: The length of the text in bytes.
 * @param[in] AadLen: The length of the AAD in bytes.
 * @param[in] TagLen: The length of the tag in bytes.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: config successful.
 * @retval    COMMON_ERR : config failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 * @note      Only CCM mode needs to set the length of text, AAD and tag.
 *
 */
static Common_ResultStatusType Aes_Config(const Kmu_KeyInfoType *const KmuConfig,
                                          const Aes_ConfigType *const Config, const uint32 TextLen,
                                          const uint32 AadLen, const uint8 TagLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  BlockBuf[AES_KEY256_LEN_IN_BYTES / AES_WORDSIZE_IN_BYTES] = {0};

    Aes_IsInUpdate = FALSE;
    Aes_RegBfPtr->AES_DMA_CTRL.DMA_EN = 0U;
    Aes_RegBfPtr->AES_DIV_CTRL.DIV_EN = 0x1U;
    Aes_RegBfPtr->AES_CIPHER_CTRL.CIPHER_OPERATION = (uint32)Config->Opt;
    Aes_RegBfPtr->AES_CIPHER_CTRL.ALG_MODE = (uint32)Config->Algo;
    Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN = (uint32)Config->InEndianMode;
    Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_OUT = (uint32)Config->OutEndianMode;
    Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;
    Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE =
        (((uint32)(Config->CipherMode)) << AES_SHIFT_LENGTH_4BITS);

    if (KMU_INTERNAL_KEY == KmuConfig->KeyUsageType)
    {
        /* set kmu internal key */
        Ret = Kmu_LoadKey(KmuConfig->KeyBank, KmuConfig->KeyId, KmuConfig->OpMode,
                          KmuConfig->KeyType, KMU_NORMAL_CMD);
    }
    else
    {
        /* set external key */
        Aes_CopyCharToIntBlock(KmuConfig->KeyPtr, BlockBuf, Aes_KeyLengthInBytes[Config->Algo]);
        Aes_SetKey(BlockBuf, Config->Algo);
    }

    if (COMMON_SUCC == Ret)
    {
        /* set iv */
        Ret = Aes_SetModeIv(KmuConfig, Config, TextLen, AadLen, TagLen);
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     The reset function is used to clear some security data cached in the register.
 *
 * @param[in] none
 *
 * @return    none
 *
 */
static void Aes_Reset(void)
{
    const uint32 ZeroData[AES_KEY256_LEN_IN_BYTES / AES_WORDSIZE_IN_BYTES] = {0};

    Aes_IsInUpdate = FALSE;
    Aes_UpdateCount = 0U;
    Aes_RegBfPtr->AES_DMA_CTRL.DMA_EN = 0U;
    Aes_RegBfPtr->AES_DIV_CTRL.DIV_EN = 0x1U;
    Aes_RegWPtr->AES_CODE_SIZE = 0U;
    Aes_RegBfPtr->AES_CIPHER_CTRL.CIPHER_OPERATION = (uint32)AES_ENCRYPTION;
    Aes_RegBfPtr->AES_CIPHER_CTRL.ALG_MODE = 0U;
    Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN = (uint32)AES_ENDIAN_BIG;
    Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_OUT = (uint32)AES_ENDIAN_BIG;
    Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;
    Aes_SetCipherMode((uint32)AES_MODE_ECB << AES_SHIFT_LENGTH_4BITS);

    Aes_SetKey(ZeroData, AES_ALG_AES_256);
    Aes_SetIv(ZeroData);
    Aes_SetInputData(ZeroData);
    Aes_CmacVerifyFlag = COMMON_RESET;
}

/**
 * @brief     Set CMAC finish mode function.
 *
 * @param[in] LastData: The buffer holding the last data.
 * @param[in] LastDataLen: The last data length in bytes. The length size
 *            cannot be greater than one block size.
 *
 * @return    none
 *
 */
static void Aes_SetCmacFinishMode(const uint8 LastData[], const uint32 LastDataLen)
{
    uint32       BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};
    uint32       FinishMode;
    uint32       TempDataLen = AES_UTIL_SIZE_IN_WORDS(LastDataLen) * AES_WORDSIZE_IN_BYTES;
    const uint32 EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    TempDataLen = (0U == EndianMode) ? TempDataLen : LastDataLen;

    /**
     * 1) if TextLen > 0U and 0U == (TextLen % 16U),
     *    then 16U == LastDataLen and finish mode is K1.
     * 2) if 0U == TextLen, then 0U == LastDataLen and finish mode is K2
     * 3) if (TextLen % 16U) != 0U,
     *    then LastDataLen == (TextLen % 16U) and finish mode is K2.
     */
    if (LastDataLen <= AES_BLOCKSIZE_IN_BYTES)
    {
        if (AES_BLOCKSIZE_IN_BYTES == LastDataLen)
        {
            FinishMode = AES_CIPHER_CMAC_FINISH_K1;
        }
        else
        {
            FinishMode = AES_CIPHER_CMAC_FINISH_K2;
        }

        Aes_CopyCharToIntBlock(LastData, BlockBuf, TempDataLen);

        if (AES_CIPHER_CMAC_FINISH_K2 == FinishMode)
        {
            if ((uint32)AES_ENDIAN_LITTLE == EndianMode)
            {
                BlockBuf[LastDataLen / AES_WORDSIZE_IN_BYTES] |=
                    (AES_CMAC_PADDING_DATA_LITTLE >>
                     ((LastDataLen % AES_WORDSIZE_IN_BYTES) * AES_BYTESIZE_IN_BITS));
            }
            else
            {
                BlockBuf[LastDataLen / AES_WORDSIZE_IN_BYTES] |=
                    ((uint32)AES_CMAC_PADDING_DATA_BIG
                     << ((LastDataLen % AES_WORDSIZE_IN_BYTES) * AES_BYTESIZE_IN_BITS));
            }
        }
        else
        {
            /* Do nothing */
        }

        Aes_SetCipherMode(FinishMode);
        Aes_SetInputData(BlockBuf);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief     Update CMAC internally function.
 *
 * @param[in] InBlock: The buffer holding the input data.
 *
 * @return    Ret:
 * @retval    COMMON_SUCC: update successful.
 * @retval    COMMON_ERR : update failed.
 * @retval    COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType Aes_UpdateCmacInternally(const uint8 InBlock[], const uint32 DataLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  BlockNums;
    uint32                  LastDataLen;

    BlockNums = DataLen / AES_BLOCKSIZE_IN_BYTES;
    LastDataLen = DataLen % AES_BLOCKSIZE_IN_BYTES;
    if ((BlockNums > 0U) && (0U == LastDataLen))
    {
        BlockNums -= 0x1U;
        LastDataLen = AES_BLOCKSIZE_IN_BYTES;
    }
    else
    {
        /* Do nothing */
    }

    if (BlockNums > 0U)
    {
        Ret = Aes_UpdateInWordsWithoutOutput(InBlock, BlockNums);
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_SUCC == Ret)
    {
        Aes_SetCmacFinishMode(&InBlock[BlockNums * AES_BLOCKSIZE_IN_BYTES], LastDataLen);
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief        The authenticated encryption/decryption function by using GCM mode.
 *
 * @param[in]    KmuConfig: Kmu key information definition.
 * @param[in]    Config: The cipher configuration.
 * @param[inout] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *               encryption/decryption/mac calculation.
 * @param[inout] GenTag: The buffer contains output tag
 *
 * @return       Ret:
 * @retval       COMMON_SUCC: authenticated encryption/decryption successful.
 * @retval       COMMON_ERR : authenticated encryption/decryption failed.
 * @retval       COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType
Aes_CryptWithAuthByGcm(const Kmu_KeyInfoType *const KmuConfig, const Aes_ConfigType *const Config,
                       const Aes_CryptDataType *const CryptDataStruct, uint8 GenTag[])
{
    Common_ResultStatusType Ret;

    Ret = Aes_StartGcm(KmuConfig, Config);
    if (COMMON_SUCC == Ret)
    {
        Ret = Aes_UpdateGcmAad(CryptDataStruct->Aad, CryptDataStruct->AadLen);
        if (COMMON_SUCC == Ret)
        {
            if ((CryptDataStruct->TextLen) > 0U)
            {
                Ret = Aes_UpdateGcm(CryptDataStruct->InText, CryptDataStruct->TextLen,
                                    CryptDataStruct->OutText);
            }
            else
            {
                /* Do nothing */
            }
            if (COMMON_SUCC == Ret)
            {
                Ret = Aes_FinishGcm(CryptDataStruct->TextLen, CryptDataStruct->AadLen, GenTag,
                                    CryptDataStruct->TagLen);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief        The authenticated encryption/decryption function by using CCM mode.
 *
 * @param[in]    KmuConfig: Kmu key information definition.
 * @param[in]    Config: The cipher configuration.
 * @param[inout] CryptDataStruct: AES data structure pointer containing data pointer and length for
 *               encryption/decryption/mac calculation.
 * @param[inout] GenTag: The buffer contains output tag
 *
 * @return       Ret:
 * @retval       COMMON_SUCC: authenticated encryption/decryption successful.
 * @retval       COMMON_ERR : authenticated encryption/decryption failed.
 * @retval       COMMON_BUSY: KMU or AES is busy.
 *
 */
static Common_ResultStatusType
Aes_CryptWithAuthByCcm(const Kmu_KeyInfoType *const KmuConfig, const Aes_ConfigType *const Config,
                       const Aes_CryptDataType *const CryptDataStruct, uint8 GenTag[])
{
    Common_ResultStatusType Ret;

    Ret = Aes_StartCcm(KmuConfig, Config, CryptDataStruct->TextLen, CryptDataStruct->AadLen,
                       CryptDataStruct->TagLen);
    if (COMMON_SUCC == Ret)
    {
        Ret = Aes_UpdateCcmAad(CryptDataStruct->Aad, CryptDataStruct->AadLen);
        if (COMMON_SUCC == Ret)
        {
            if ((CryptDataStruct->TextLen) > 0U)
            {
                Ret = Aes_UpdateCcm(CryptDataStruct->InText, CryptDataStruct->TextLen,
                                    CryptDataStruct->OutText);
            }
            else
            {
                /* Do nothing */
            }
            if (COMMON_SUCC == Ret)
            {
                Ret = Aes_FinishCcm(GenTag, CryptDataStruct->TagLen);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/** @} end of group Aes_Private_FunctionDefinition */

/** @defgroup Aes_Public_FunctionDefinition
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
                                  const Aes_ConfigType *const  Config)
{
    boolean                 IsValid;
    Common_ResultStatusType Ret;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if (TRUE == IsValid)
    {
        Ret = Aes_Config(KmuConfig, Config, 0U, 0U, 0U);
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
Common_ResultStatusType Aes_Update(const uint8 InText[], const uint32 TextLen, uint8 OutText[])
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  BlockNums;
    uint32                  Offset;
    uint32                  TempCipherMode;

    if ((NULL_PTR == OutText) || (0U == TextLen) || (0U != (TextLen % AES_BLOCKSIZE_IN_BYTES)))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        BlockNums = TextLen / AES_BLOCKSIZE_IN_BYTES;
        Offset = 0U;
        if (FALSE == Aes_IsInUpdate)
        {
            Ret = Aes_UpdateInWords(InText, OutText, 0x1U);
            Aes_IsInUpdate = TRUE;
            TempCipherMode = Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE;
            Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE = TempCipherMode + 0x1U;
            BlockNums -= 0x1U;
            Offset = AES_BLOCKSIZE_IN_BYTES;
        }
        else
        {
            /* Do nothing */
        }

        if ((COMMON_SUCC == Ret) && (BlockNums > 0U))
        {
            Ret = Aes_UpdateInWords(&InText[Offset], &OutText[Offset], BlockNums);
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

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
void Aes_Finish(void)
{
    Aes_Reset();
}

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
                                     const uint32 AadLen, const uint8 TagLen)
{
    Common_ResultStatusType Ret;
    boolean                 IsValid;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if (TRUE == IsValid)
    {
        Ret = Aes_Config(KmuConfig, Config, TextLen, AadLen, TagLen);
        if (COMMON_SUCC == Ret)
        {
            Ret = Aes_ExecuteCipherOpt();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
Common_ResultStatusType Aes_UpdateCcmAad(const uint8 Aad[], const uint32 AadLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  Count;
    uint32                  DataLen;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS] = {0};
    uint8                   BlockBufPtr[AES_BLOCKSIZE_IN_BYTES];
    uint8                   PadLen;
    uint32                  AdIndex;
    uint32                  BlockNums;
    const uint32            EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    if ((AadLen > 0U) && ((NULL_PTR == Aad)))
    {
        Ret = COMMON_ERR;
    }
    else if (AadLen > 0U)
    {
        Aes_SetCipherMode(AES_CIPHER_CCM_MAC);
        if ((uint32)AES_ENDIAN_LITTLE == EndianMode)
        {
            Ret = Aes_UpdateCcmLittleAad(Aad, AadLen);
        }
        else
        {
            if (AadLen < AES_CCM_AAD_FORMAT_DIVIDE)
            {
                /*
                 * BlockBufPtr[3]   | BlockBufPtr[2]   | BlockBufPtr[1]   | BlockBufPtr[0]
                 * 0                | 0                | AadLen(Bit7:0)   | AadLen(Bit15:8)
                 */
                BlockBufPtr[AES_INDEX_0] = (uint8)(AadLen >> AES_SHIFT_LENGTH_8BITS);
                BlockBufPtr[AES_INDEX_1] = (uint8)(AadLen & AES_BYTE0_MASK);
                BlockBufPtr[AES_INDEX_2] = 0U;
                BlockBufPtr[AES_INDEX_3] = 0U;
                PadLen = AES_CCM_AAD_PAD_LEN_LITTLE;
            }
            else
            {
                /*
                 * BlockBufPtr[3]   | BlockBufPtr[2]   | BlockBufPtr[1]   | BlockBufPtr[0]
                 * AadLen(Bit23:16) | AadLen(Bit31:24) | 0xFE             | 0xFF
                 *
                 * BlockBufPtr[7]   | BlockBufPtr[6]   | BlockBufPtr[5]   | BlockBufPtr[4]
                 * 0                | 0                | AadLen(Bit7:0)   | AadLen(Bit15:8)
                 */
                BlockBufPtr[AES_INDEX_0] = AES_CCM_AAD_FORMAT_BYTE_0_3;
                BlockBufPtr[AES_INDEX_1] = AES_CCM_AAD_FORMAT_BYTE_1_2;
                BlockBufPtr[AES_INDEX_2] = (uint8)(AadLen >> AES_SHIFT_LENGTH_24BITS);
                BlockBufPtr[AES_INDEX_3] =
                    (uint8)((AadLen >> AES_SHIFT_LENGTH_16BITS) & AES_BYTE0_MASK);

                BlockBufPtr[AES_INDEX_4] =
                    (uint8)((AadLen >> AES_SHIFT_LENGTH_8BITS) & AES_BYTE0_MASK);
                BlockBufPtr[AES_INDEX_5] = (uint8)(AadLen & AES_BYTE0_MASK);
                BlockBufPtr[AES_INDEX_6] = 0U;
                BlockBufPtr[AES_INDEX_7] = 0U;
                PadLen = AES_CCM_AAD_PAD_LEN_LARGE;
            }

            BlockNums = (uint32)AES_UTIL_SIZE_IN_BLOCKS((uint64)AadLen + (uint64)PadLen);
            AdIndex = 0U;
            DataLen = PadLen;

            for (Count = 0U; Count < BlockNums; Count++)
            {
                for (; DataLen < AES_BLOCKSIZE_IN_BYTES; DataLen++)
                {
                    if (AdIndex < AadLen)
                    {
                        BlockBufPtr[DataLen] = Aad[AdIndex];
                        AdIndex++;
                    }
                    else
                    {
                        BlockBufPtr[DataLen] = 0U;
                    }
                }
                DataLen = 0U;

                Aes_CopyCharToIntBlock(BlockBufPtr, BlockBuf, AES_BLOCKSIZE_IN_BYTES);

                /* AES_ENDIAN_BIG */
                Aes_SetInputData(BlockBuf);

                Ret = Aes_ExecuteCipherOpt();
                if (COMMON_SUCC != Ret)
                {
                    break;
                }
                else
                {
                    /* Do nothing */
                }
            }
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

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
Common_ResultStatusType Aes_UpdateCcm(const uint8 InText[], const uint32 TextLen, uint8 OutText[])
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    const uint32            BlockNums = TextLen / AES_BLOCKSIZE_IN_BYTES;
    const uint32            LastDataLen = TextLen % AES_BLOCKSIZE_IN_BYTES;

    if ((NULL_PTR == OutText) || (0U == TextLen))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Aes_SetCipherMode(AES_CIPHER_CCM_UPDATE);

        if (BlockNums > 0U)
        {
            Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;
            Ret = Aes_UpdateInWords(InText, OutText, BlockNums);
        }
        else
        {
            /* Do nothing */
        }

        if ((COMMON_SUCC == Ret) && (LastDataLen > 0U))
        {
            Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = LastDataLen * AES_BYTESIZE_IN_BITS;
            Ret = Aes_UpdateLessThanOneBlock(&InText[BlockNums * AES_BLOCKSIZE_IN_BYTES],
                                             &OutText[BlockNums * AES_BLOCKSIZE_IN_BYTES],
                                             LastDataLen);
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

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
Common_ResultStatusType Aes_FinishCcm(uint8 Tag[], const uint8 TagLen)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == Tag) || (0U == (uint32)TagLen) || ((uint32)TagLen > AES_BLOCKSIZE_IN_BYTES))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = (uint32)TagLen * AES_BYTESIZE_IN_BITS;
        Aes_SetCipherMode(AES_CIPHER_CCM_FINISH);
        Ret = Aes_ExecuteCipherOpt();
        if (COMMON_SUCC == Ret)
        {
            Aes_GetTag(Tag, TagLen);
        }
        else
        {
            /* Do nothing */
        }

        Aes_Reset();
    }

    return Ret;
}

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
                                     const Aes_ConfigType *const  Config)
{
    Common_ResultStatusType Ret;
    boolean                 IsValid;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if (TRUE == IsValid)
    {
        Ret = Aes_Config(KmuConfig, Config, 0U, 0U, 0U);
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
Common_ResultStatusType Aes_UpdateGcmAad(const uint8 Aad[], const uint32 AadLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    const uint32            BlockNums = AadLen / AES_BLOCKSIZE_IN_BYTES;
    const uint32            LastDataLen = AadLen % AES_BLOCKSIZE_IN_BYTES;

    if ((AadLen > 0U) && (NULL_PTR == Aad))
    {
        Ret = COMMON_ERR;
    }
    else if (AadLen > 0U)
    {
        Aes_SetCipherMode(AES_CIPHER_GCM_GHASH);
        Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;

        if (BlockNums > 0U)
        {
            Ret = Aes_UpdateInWordsWithoutOutput(Aad, BlockNums);
        }
        else
        {
            /* Do nothing */
        }

        if ((COMMON_SUCC == Ret) && (LastDataLen > 0U))
        {
            Ret = Aes_UpdateLessThanOneBlockWithoutOutput(&Aad[BlockNums * AES_BLOCKSIZE_IN_BYTES],
                                                          LastDataLen);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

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
Common_ResultStatusType Aes_UpdateGcm(const uint8 InText[], const uint32 TextLen, uint8 OutText[])
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    const uint32            BlockNums = TextLen / AES_BLOCKSIZE_IN_BYTES;
    const uint32            LastDataLen = TextLen % AES_BLOCKSIZE_IN_BYTES;

    if ((NULL_PTR == OutText) || (0U == TextLen))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Aes_SetCipherMode(AES_CIPHER_GCM_UPDATE);

        if (BlockNums > 0U)
        {
            Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;
            Ret = Aes_UpdateInWords(InText, OutText, BlockNums);
        }
        else
        {
            /* Do nothing */
        }

        if ((COMMON_SUCC == Ret) && (LastDataLen > 0U))
        {
            Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = LastDataLen * AES_BYTESIZE_IN_BITS;
            Ret = Aes_UpdateLessThanOneBlock(&InText[BlockNums * AES_BLOCKSIZE_IN_BYTES],
                                             &OutText[BlockNums * AES_BLOCKSIZE_IN_BYTES],
                                             LastDataLen);
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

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
                                      const uint8 TagLen)
{
    Common_ResultStatusType Ret;
    uint32                  BlockBuf[AES_BLOCKSIZE_IN_WORDS];
    uint64                  TempLen;
    const uint32            EndianMode = (uint32)(Aes_RegBfPtr->AES_CIPHER_CTRL.BIG_ENDIAN_IN);

    if ((NULL_PTR == Tag) || (0U == (uint32)TagLen) || ((uint32)TagLen > AES_BLOCKSIZE_IN_BYTES))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        TempLen = (uint64)AadLen * (uint64)AES_BYTESIZE_IN_BITS;
        BlockBuf[AES_INDEX_0] = (uint32)(TempLen >> AES_WORDSIZE_IN_BITS);
        BlockBuf[AES_INDEX_1] = (uint32)(TempLen & (uint64)AES_WORD_MASK);

        TempLen = (uint64)TextLen * (uint64)AES_BYTESIZE_IN_BITS;
        BlockBuf[AES_INDEX_2] = (uint32)(TempLen >> AES_WORDSIZE_IN_BITS);
        BlockBuf[AES_INDEX_3] = (uint32)(TempLen & (uint64)AES_WORD_MASK);

        if ((uint32)AES_ENDIAN_BIG == EndianMode)
        {
            Aes_RevOneBlock(BlockBuf, BlockBuf);
        }
        else
        {
            /* Do nothing */
        }

        Aes_SetInputData(BlockBuf);

        Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = (uint32)TagLen * AES_BYTESIZE_IN_BITS;
        Aes_SetCipherMode(AES_CIPHER_GCM_GHASH);
        Ret = Aes_ExecuteCipherOpt();
        if (COMMON_SUCC == Ret)
        {
            Aes_SetCipherMode(AES_CIPHER_GCM_FINISH);
            Ret = Aes_ExecuteCipherOpt();
            if (COMMON_SUCC == Ret)
            {
                Aes_GetTag(Tag, TagLen);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }

        Aes_Reset();
    }

    return Ret;
}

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
                                      const Aes_ConfigType *const  Config)
{
    boolean                 IsValid;
    Common_ResultStatusType Ret;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if (TRUE == IsValid)
    {
        Ret = Aes_Config(KmuConfig, Config, 0U, 0U, 0U);
        if (COMMON_SUCC == Ret)
        {
            Ret = Aes_ExecuteCipherOpt();
            if (((KMU_SHE_MAC_VERIFY == KmuConfig->OpMode) ||
                 (KMU_ZHX_CMAC_VERIFY == KmuConfig->OpMode)) &&
                (KMU_INTERNAL_KEY == KmuConfig->KeyUsageType))
            {
                Aes_CmacVerifyFlag = COMMON_SET;
            }
            else
            {
                Aes_CmacVerifyFlag = COMMON_RESET;
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
Common_ResultStatusType Aes_UpdateCmac(const uint8 InText[], const uint32 TextLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  CurCipherMode;

    CurCipherMode = Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE;

    if (AES_CIPHER_CMAC_FINISH_K2 == CurCipherMode)
    {
        Ret = COMMON_ERR;
    }
    else if (TextLen > 0U)
    {
        Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;

        if (AES_CIPHER_CMAC_FINISH_K1 == CurCipherMode)
        {
            Aes_SetCipherMode(AES_CIPHER_CMAC_UPDATE);
            Ret = Aes_ExecuteCipherOpt();
        }
        else
        {
            /* Do nothing */
        }
        if (COMMON_SUCC == Ret)
        {
            Aes_SetCipherMode(AES_CIPHER_CMAC_UPDATE);

            Ret = Aes_UpdateCmacInternally(InText, TextLen);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        Aes_SetCmacFinishMode(NULL_PTR, 0U);
        Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = AES_BLOCKSIZE_IN_BITS;
        Ret = COMMON_SUCC;
    }

    return Ret;
}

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
Common_ResultStatusType Aes_FinishCmac(uint8 Tag[], const uint8 TagLen)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == Tag) || (0U == (uint32)TagLen) || ((uint32)TagLen > AES_BLOCKSIZE_IN_BYTES))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = (uint32)TagLen * AES_BYTESIZE_IN_BITS;
        Ret = Aes_ExecuteCipherOpt();
        if ((Aes_CmacVerifyFlag == COMMON_RESET) && (COMMON_SUCC == Ret))
        {
            Aes_GetTag(Tag, TagLen);
        }
        else
        {
            /* Do nothing */
        }

        Aes_Reset();
    }

    return Ret;
}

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
                                         const Aes_ConfigType *const  Config)
{
    boolean                 IsValid;
    Common_ResultStatusType Ret;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if (TRUE == IsValid)
    {
        Ret = Aes_Config(KmuConfig, Config, 0U, 0U, 0U);
        if (COMMON_SUCC == Ret)
        {
            Aes_UpdateCount = 0U;
            Aes_RegBfPtr->AES_DMA_CTRL.DMA_EN = 0x1U;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
Common_ResultStatusType Aes_UpdateWithDma(const uint32 TextLen)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  TempCipherMode;

    if ((0U != TextLen) && (0U == (TextLen % AES_BLOCKSIZE_IN_BYTES)))
    {
        if (0x1U == Aes_UpdateCount)
        {
            TempCipherMode = Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE;
            Aes_RegBfPtr->AES_CIPHER_MODE.CIPHER_MODE = TempCipherMode + 0x1U;
        }
        else
        {
            /* Do nothing */
        }

        Aes_UpdateCount += 0x1U;
        Aes_RegWPtr->AES_CODE_SIZE = TextLen;
        Aes_RegWPtr->AES_INTERRUPT_CLEAR = AES_INT_MASK_ALL;
        Aes_RegWPtr->AES_CTRL = 0x1U;
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
void Aes_FinishWithDma(void)
{
    Aes_Reset();
}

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
                                             const uint32 TextLen, const uint8 TagLen)
{
    boolean                 IsValid;
    Common_ResultStatusType Ret;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if ((TRUE == IsValid) && (0U != TextLen) && (0U != (uint32)TagLen) &&
        ((uint32)TagLen <= AES_BLOCKSIZE_IN_BYTES))
    {
        Ret = Aes_Config(KmuConfig, Config, 0U, 0U, 0U);
        if (COMMON_SUCC == Ret)
        {
            Aes_RegWPtr->AES_CODE_SIZE = TextLen;
            Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = ((uint32)TagLen * AES_BYTESIZE_IN_BITS);
            Aes_RegBfPtr->AES_DMA_CTRL.DMA_EN = 0x1U;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
void Aes_UpdateCmacWithDma(void)
{
    Aes_RegWPtr->AES_INTERRUPT_CLEAR = AES_INT_MASK_ALL;
    Aes_RegWPtr->AES_CTRL = 0x1U;
}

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
Common_ResultStatusType Aes_FinishCmacWithDma(uint8 Tag[], const uint8 TagLen)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == Tag) || (0U == (uint32)TagLen) || ((uint32)TagLen > AES_BLOCKSIZE_IN_BYTES))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Aes_GetTag(Tag, TagLen);
        Ret = COMMON_SUCC;
    }

    Aes_Reset();
    return Ret;
}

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
                                               const uint8 TagLen)
{
    boolean                 IsValid;
    Common_ResultStatusType Ret;

    IsValid = Aes_CheckConfig(KmuConfig, Config);
    if ((TRUE == IsValid) && (0U != TextLen) && (0U != (uint32)TagLen) &&
        ((uint32)TagLen <= AES_BLOCKSIZE_IN_BYTES))
    {
        Aes_RegWPtr->AES_CODE_SIZE = TextLen;
        Ret = Kmu_LoadData((uint32)InText);
        if (COMMON_SUCC == Ret)
        {
            Ret = Aes_Config(KmuConfig, Config, 0U, 0U, 0U);
            Aes_RegBfPtr->AES_CIPHER_MODE.SIZE = (uint32)TagLen * AES_BYTESIZE_IN_BITS;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }

    return Ret;
}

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
void Aes_UpdateCmacWithBurst(void)
{
    Aes_RegWPtr->AES_INTERRUPT_CLEAR = AES_INT_MASK_ALL;
    Aes_RegWPtr->AES_CTRL = 0x1U;
}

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
Common_ResultStatusType Aes_FinishCmacWithBurst(uint8 Tag[], const uint8 TagLen)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == Tag) || (0U == (uint32)TagLen) || ((uint32)TagLen > AES_BLOCKSIZE_IN_BYTES))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Aes_GetTag(Tag, TagLen);
        Ret = COMMON_SUCC;
    }
    Aes_Reset();

    return Ret;
}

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
                                  const Aes_CryptDataType *const CryptDataStruct)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == KmuConfig) || (NULL_PTR == Config) || (NULL_PTR == CryptDataStruct) ||
        (NULL_PTR == CryptDataStruct->OutText) || (0U == CryptDataStruct->TextLen) ||
        (0U != (CryptDataStruct->TextLen % AES_BLOCKSIZE_IN_BYTES)))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Ret = Aes_Start(KmuConfig, Config);
        if (COMMON_SUCC == Ret)
        {
            Ret = Aes_Update(CryptDataStruct->InText, CryptDataStruct->TextLen,
                             CryptDataStruct->OutText);
        }
        else
        {
            /* Do nothing */
        }
    }

    Aes_Finish();
    return Ret;
}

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
                                          const Aes_CryptDataType *const CryptDataStruct)
{
    Common_ResultStatusType Ret;
    boolean                 CheckResult;
    uint32                  Count;
    uint8                   BlockBuf[AES_BLOCKSIZE_IN_BYTES];
    uint8                  *GenTagPtr;
    uint32                  CheckLen;

    CheckResult = Aes_CheckAuthCryptParas(KmuConfig, Config, CryptDataStruct);
    if (TRUE == CheckResult)
    {
        if (AES_ENCRYPTION == Config->Opt)
        {
            GenTagPtr = CryptDataStruct->Tag;
        }
        else
        {
            GenTagPtr = BlockBuf;
        }

        switch (Config->CipherMode)
        {
            case AES_MODE_GCM:
                Ret = Aes_CryptWithAuthByGcm(KmuConfig, Config, CryptDataStruct, GenTagPtr);
                break;

            case AES_MODE_CCM:
                Ret = Aes_CryptWithAuthByCcm(KmuConfig, Config, CryptDataStruct, GenTagPtr);
                break;

            default:
                Ret = COMMON_ERR;
                break;
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }

    if ((COMMON_SUCC == Ret) && (AES_DECRYPTION == Config->Opt))
    {
        if (AES_ENDIAN_LITTLE == Config->OutEndianMode)
        {
            CheckLen =
                AES_UTIL_SIZE_IN_WORDS((uint32)(CryptDataStruct->TagLen)) * AES_WORDSIZE_IN_BYTES;
        }
        else
        {
            CheckLen = CryptDataStruct->TagLen;
        }

        for (Count = 0U; Count < CheckLen; Count++)
        {
            /* In decryption mode, GenTagPtr points to BlockBuf used to store the generated tag. */
            if (BlockBuf[Count] != CryptDataStruct->Tag[Count])
            {
                Ret = COMMON_ERR;
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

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
                                        const Aes_CryptDataType *const CryptDataStruct)
{
    Common_ResultStatusType Ret;

    if ((NULL_PTR == KmuConfig) || (NULL_PTR == Config) || (NULL_PTR == CryptDataStruct) ||
        (NULL_PTR == CryptDataStruct->Tag) || (0U == (uint32)(CryptDataStruct->TagLen)) ||
        (AES_BLOCKSIZE_IN_BYTES < (uint32)(CryptDataStruct->TagLen)) ||
        (AES_MODE_CMAC != (Config->CipherMode)))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Ret = Aes_StartCmac(KmuConfig, Config);
        if (COMMON_SUCC == Ret)
        {
            Ret = Aes_UpdateCmac(CryptDataStruct->InText, CryptDataStruct->TextLen);
            if (COMMON_SUCC == Ret)
            {
                Ret = Aes_FinishCmac(CryptDataStruct->Tag, CryptDataStruct->TagLen);
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }

    return Ret;
}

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
Common_IntStatusType Aes_GetIntStatus(const Aes_IntType Type)
{
    const uint32 IntStatus = (uint32)(Aes_RegWPtr->AES_INTERRUPT_STATUS);
    return (((IntStatus & ((uint32)0x1U << (uint32)Type)) != 0U) ? COMMON_SET : COMMON_RESET);
}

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
void Aes_ClearIntStatus(const Aes_IntType Type)
{
    Aes_RegWPtr->AES_INTERRUPT_CLEAR = (uint32)0x1U << (uint32)Type;
}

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
void Aes_SetIntMask(const Common_IntMaskType IntMask)
{
    if (COMMON_UNMASK == IntMask)
    {
        Aes_RegWPtr->AES_INTERRUPT_ENABLE = 0x1U;
    }
    else
    {
        Aes_RegWPtr->AES_INTERRUPT_ENABLE = 0U;
    }
}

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
void Aes_InstallCallBackFunc(const Aes_IntType Type, Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT((AES_INTR_INT == Type) || (AES_ERROR_INT == Type));

    Aes_IsrCb[Type] = CbFun;
}

/** @} end of group Aes_Public_FunctionDefinition */

/** @} end of group AES */

/** @} end of group Z20K148MS_Peripheral_Driver */
