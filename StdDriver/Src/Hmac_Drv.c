/**************************************************************************************************/
/**
 * @file      : Hmac_Drv.c
 * @brief     : Hmac module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Hmac_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup HMAC
 *  @{
 */

/** @defgroup Hmac_Private_MacroDefinition
 *  @{
 */

#define HMAC_ALGO_NUM           (4U)
#define HMAC_WORD_IN_BYTES      (4U)
#define HMAC_BYTE_IN_BITS       (8U)
#define HMAC_OPT_FIRST          (0x101U)
#define HMAC_OPT_UPDATE         (1U)
#define HMAC_BLOCK_WORD_LEN_MAX (32U)
#define HMAC_BLOCK_PADDING      (0x80U)
#define HMAC_OUT_BYTES_LEN_MAX  (64U)
#define HMAC_BIT_LEN_PTR_NUM    (2U)
#define HMAC_BIT_SHIFT_24       (24U)
#define HMAC_BIT_SHIFT_8        (8U)
#define HMAC_BYTE_MASK_1        (0x0000ff00U)
#define HMAC_BYTE_MASK_2        (0x00ff0000U)
#define HMAC_ARRAY_INDEX_3      (3U)
#define HMAC_ARRAY_INDEX_2      (2U)
#define HMAC_PAD_MASK           (0x80000000U)

/**
 * @brief HMAC Utils Macro functions
 */
#define HMAC_UTIL_SIZE_IN_WORDS(a)    (((a) + (3U)) / (4U))
#define HMAC_UTIL_SIZE_IN_BLOCKS_1(a) (((a) + (63U)) / (64U))
#define HMAC_UTIL_SIZE_IN_BLOCKS_2(a) (((a) + (127U)) / (128U))

/** @} end of group Hmac_Private_MacroDefinition */

/** @defgroup Hmac_Private_TypeDefinition
 *  @{
 */

/** @} end of group Hmac_Private_TypeDefinition */

/** @defgroup Hmac_Global_VariableDefinition
 *  @{
 */

/** @} end of group Hmac_Global_VariableDefinition */

/** @defgroup Hmac_Private_VariableDefinition
 *  @{
 */

/**
 * @brief HMAC register address
 */
static Reg_Hmac_WType *const  Hmac_RegWPtr = (Reg_Hmac_WType *)HMAC_BASE_ADDR;
static Reg_Hmac_BfType *const Hmac_RegBfPtr = (Reg_Hmac_BfType *)HMAC_BASE_ADDR;

static Isr_CbFuncType               *Hmac_IsrCb = NULL_PTR;
static volatile Common_IntStatusType Hmac_IntFlag = COMMON_RESET;
static volatile boolean              Hmac_KeyInFlag = FALSE;
static volatile boolean              Hmac_KeyLenAdd = FALSE;
static volatile boolean              Hmac_InputEndian = FALSE;
static uint32                        Hmac_CurDataLen = 0U;
static boolean                       Hmac_CurCalculationType = TRUE;
static const Hmac_DataFormatType     Hmac_DataFormatInfoList[HMAC_ALGO_NUM] = {
    {64U,  32U, 56U,  8U }, /*!< SM3 algorithm. */
    {64U,  32U, 56U,  8U }, /*!< SHA-256 algorithm. */
    {128U, 48U, 112U, 16U}, /*!< SHA-384 algorithm. */
    {128U, 64U, 112U, 16U}  /*!< SHA-512 algorithm. */
};

/** @} end of group Hmac_Private_VariableDefinition */

/** @defgroup Hmac_Private_FunctionDeclaration
 *  @{
 */
static boolean Hmac_IsAlignedWithInt(const uint32 SrcAddr);
static void    Hmac_CopyCharToIntBlock(const uint8 *const SrcPtr, uint32 *const DstPtr,
                                       const uint32 DataLen, const Hmac_AlgorithmType Algorithm);
static Common_ResultStatusType Hmac_ExecuteOpt(void);
static void Hmac_SetInputData(const uint32 *const SrcPtr, const uint8 BlockSizeInWords);
static Common_ResultStatusType Hmac_UpdateInBlock(const uint32 *const SrcPtr,
                                                  const uint8         BlockSizeInWords);
static uint32                  Hmac_ByteInvert(const uint32 SrcWord);
static Common_ResultStatusType Hmac_ProcessPadBlock(const uint32             TotalDataLen,
                                                    const Hmac_AlgorithmType Algorithm,
                                                    uint32                   BlockBuf[]);
static Common_ResultStatusType Hmac_UpdateLastOneBlock(const uint8 *const       LastDataPtr,
                                                       const uint32             TotalDataLen,
                                                       const Hmac_AlgorithmType Algorithm);
static void Hmac_CopyInBytes(const uint8 *const SrcPtr, uint8 *const DstPtr, const uint32 DataLen,
                             const Hmac_AlgorithmType Algorithm);
static Common_ResultStatusType Hmac_UpdateInWords(const uint32 *const      SrcPtr,
                                                  const Hmac_AlgorithmType Algorithm,
                                                  const uint32             BlockNums);
static Common_ResultStatusType Hmac_UpdateInBytes(const uint8 *const       SrcPtr,
                                                  const Hmac_AlgorithmType AlgorithmType,
                                                  const uint32             BlockNums);
static Common_ResultStatusType Hmac_WaitOpDone(const uint32 ChunkNum);
static Common_ResultStatusType Hmac_ProcessKmuKey(const Hmac_ConfigType *const ConfigPtr);
static Common_ResultStatusType Hmac_ProcessExtKey(const Hmac_ConfigType *const ConfigPtr);
static Common_ResultStatusType Hmac_Config(const Hmac_ConfigType *const ConfigPtr);

void Hmac_DriverIrqHandler(void);

/** @} end of group Hmac_Private_FunctionDeclaration */

/** @defgroup Hmac_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      HMAC interrupt handler
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Hmac_DriverIrqHandler(void)
{
    uint32 Status, IntEn;
    IntEn = (uint32)Hmac_RegBfPtr->HMAC_INTERRUPT_ENABLE.INTR_ENABLE;
    Status = (uint32)Hmac_RegBfPtr->HMAC_INTERRUPT_STATUS.INTR_STATUS;
    Status &= IntEn;
    Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
    if (1U == Status)
    {
        Hmac_IntFlag = COMMON_SET;
        if (NULL_PTR != Hmac_IsrCb)
        {
            Hmac_IsrCb();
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
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
       return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief       Check whether the buffer is aligned with 4 bytes
 *
 * @param[in]   SrcAddr: Address of source buffer.
 *
 * @return      boolean: The result.
 * @retval      TRUE: The buffer is aligned with 4 bytes;
 * @retval      FALSE: The buffer is not aligned with 4 bytes.
 *
 */
static boolean Hmac_IsAlignedWithInt(const uint32 SrcAddr)
{
    boolean Ret;
    if ((SrcAddr & (HMAC_WORD_IN_BYTES - 1U)) == 0U)
    {
        Ret = TRUE;
    }
    else
    {
        Ret = FALSE;
    }
    return Ret;
}

/**
 * @brief        Copy data in bytes for composing one block function
 *
 * @param[in]    SrcPtr: The buffer holding input data.
 * @param[out]   DstPtr: The buffer storing output data, it can not be NULL_PTR.
 * @param[in]    DataLen: The length of input data in bytes.
 * @param[in]    Algorithm: HMAC algorithm type.
 *
 * @return       none
 *
 */
static void Hmac_CopyCharToIntBlock(const uint8 *const SrcPtr, uint32 *const DstPtr,
                                    const uint32 DataLen, const Hmac_AlgorithmType Algorithm)
{
    const uint32 ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    uint64       Loop, ByteNums;
    uint32       TempDataLen;

    if ((HMAC_SHA384 == Algorithm) || (HMAC_SHA512 == Algorithm))
    {
        ByteNums = HMAC_UTIL_SIZE_IN_BLOCKS_2((uint64)DataLen) * ByteBlockSize;
    }
    else
    {
        ByteNums = HMAC_UTIL_SIZE_IN_BLOCKS_1((uint64)DataLen) * ByteBlockSize;
    }
    if (FALSE == Hmac_InputEndian)
    {
        TempDataLen = HMAC_UTIL_SIZE_IN_WORDS(DataLen) * HMAC_WORD_IN_BYTES;
    }
    else
    {
        TempDataLen = DataLen;
    }
    for (Loop = 0U; Loop < ByteNums; Loop++)
    {
        if (TempDataLen > Loop)
        {
            ((uint8 *)DstPtr)[Loop] = SrcPtr[Loop];
        }
        else
        {
            ((uint8 *)DstPtr)[Loop] = 0U;
        }
    }
}

/**
 * @brief      Execute one HMAC calculation function
 *
 * @param[in]  none
 *
 * @return     Common_ResultStatusType: The result of this calculation.
 * @retval     COMMON_SUCC: Successful.
 * @retval     COMMON_ERR: Failed.
 *
 */
static Common_ResultStatusType Hmac_ExecuteOpt(void)
{
    Common_ResultStatusType Ret;
    Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
    Hmac_IntFlag = COMMON_RESET;
    if (FALSE == Hmac_KeyInFlag)
    {
        Hmac_RegWPtr->HMAC_CTRL = HMAC_OPT_FIRST;
        Hmac_KeyInFlag = TRUE;
    }
    else
    {
        Hmac_RegWPtr->HMAC_CTRL = HMAC_OPT_UPDATE;
    }
    Ret = Hmac_WaitOpDone(1U);
    return Ret;
}

/**
 * @brief      Set HMAC input data
 *
 * @param[in]  SrcPtr: Point to source buffer.
 * @param[in]  BlockSizeInWords: Block size in words.
 *
 * @return     none
 *
 */
static void Hmac_SetInputData(const uint32 *const SrcPtr, const uint8 BlockSizeInWords)
{
    uint8                  Loop;
    volatile uint32 *const DstPtr = (volatile uint32 *)&(Hmac_RegWPtr->HMAC_INPUT_DATA0);
    for (Loop = 0U; Loop < BlockSizeInWords; Loop++)
    {
        DstPtr[Loop] = SrcPtr[BlockSizeInWords - 1U - Loop];
    }
}

/**
 * @brief      Update one block data function
 *
 * @param[in]  SrcPtr: Point to the buffer holding input text.
 * @param[in]  BlockSizeInWords: Block size in words.
 *
 * @return     Common_ResultStatusType: The result of update.
 * @retval     COMMON_SUCC: Update successfully.
 * @retval     COMMON_ERR: Failed.
 *
 */
static Common_ResultStatusType Hmac_UpdateInBlock(const uint32 *const SrcPtr,
                                                  const uint8         BlockSizeInWords)
{
    Hmac_SetInputData(SrcPtr, BlockSizeInWords);
    return Hmac_ExecuteOpt();
}

/**
 * @brief      Invert one word function
 *
 * @param[in]  SrcWord: Point to source word.
 *
 * @return     uint32: Inverted word.
 *
 */
static uint32 Hmac_ByteInvert(const uint32 SrcWord)
{
    const uint32 Ret =
        ((SrcWord >> HMAC_BIT_SHIFT_24) | ((SrcWord >> HMAC_BIT_SHIFT_8) & HMAC_BYTE_MASK_1) |
         ((SrcWord << HMAC_BIT_SHIFT_8) & HMAC_BYTE_MASK_2) | (SrcWord << HMAC_BIT_SHIFT_24));
    return Ret;
}

/**
 * @brief      HMAC process padding block function
 *
 * @param[in]  TotalDataLen: The data length is in bytes.
 * @param[in]  Algorithm: HMAC algorithm type.
 * @param[in]  BlockBuf: Point to padding block buffer.
 *
 * @return     Common_ResultStatusType: Result of HMAC padding block process execution.
 * @retval     COMMON_ERR: Failed to process padding block.
 * @retval     COMMON_SUCC: Successfully to process padding block.
 *
 */
static Common_ResultStatusType Hmac_ProcessPadBlock(const uint32             TotalDataLen,
                                                    const Hmac_AlgorithmType Algorithm,
                                                    uint32                   BlockBuf[])
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint64                  BitLen[HMAC_BIT_LEN_PTR_NUM] = {0};
    uint32                 *BitLenPtr;
    uint8                   Loop, Index;
    const uint8             ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    const uint8             WordBlockSize = HMAC_UTIL_SIZE_IN_WORDS(ByteBlockSize);
    const uint32            LastDataLen = TotalDataLen % ByteBlockSize;
    const uint8             BytePadSize = Hmac_DataFormatInfoList[Algorithm].PadSizeInBytes;
    /* Pad whatever data is left in the buffer. */
    if (LastDataLen >= BytePadSize)
    {
        Ret = Hmac_UpdateInBlock(BlockBuf, WordBlockSize);
        /* Check operation result. */
        if (COMMON_SUCC == Ret)
        {
            for (Loop = 0U; Loop < WordBlockSize; Loop++)
            {
                BlockBuf[Loop] = 0U;
            }
        }
        else
        {
            /* Do nothing  */
        }
    }
    else
    {
        /* Do nothing  */
    }
    /* Append to the padding the total message's length in bits */
    if (COMMON_SUCC == Ret)
    {
        BitLenPtr = (uint32 *)((uint32)&BitLen);
        Index = ((ByteBlockSize / HMAC_WORD_IN_BYTES) - 1U);
        BitLen[1U] = (uint64)(((uint64)TotalDataLen + ((uint64)Hmac_KeyLenAdd * ByteBlockSize)) *
                              HMAC_BYTE_IN_BITS);
        if (TRUE == Hmac_InputEndian)
        {
            BitLenPtr[HMAC_ARRAY_INDEX_3] = Hmac_ByteInvert(BitLenPtr[HMAC_ARRAY_INDEX_3]);
            BitLenPtr[HMAC_ARRAY_INDEX_2] = Hmac_ByteInvert(BitLenPtr[HMAC_ARRAY_INDEX_2]);
        }
        else
        {
            /* Do nothing */
        }
        BlockBuf[Index - 1U] = BitLenPtr[HMAC_ARRAY_INDEX_3];
        BlockBuf[Index] = BitLenPtr[HMAC_ARRAY_INDEX_2];

        Ret = Hmac_UpdateInBlock(BlockBuf, WordBlockSize);
        if ((COMMON_SUCC == Ret) && (TRUE == Hmac_CurCalculationType) && (TRUE == Hmac_KeyLenAdd))
        {
            Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
            Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_DONE;
            Hmac_RegWPtr->HMAC_CTRL = (uint32)HMAC_OPT_FIRST;
            Ret = Hmac_WaitOpDone(1U);
        }
        else
        {
            /* Do nothing  */
        }
    }
    else
    {
        /* Do nothing  */
    }
    return Ret;
}

/**
 * @brief      Update less than one block data function
 *
 * @param[in]  LastDataPtr: Point to last block data buffer.
 * @param[in]  TotalDataLen: The data length is in bytes.
 * @param[in]  Algorithm: HMAC algorithm type.
 *
 * @return     Common_ResultStatusType: The result of update.
 * @retval     COMMON_SUCC: Update successfully.
 * @retval     COMMON_ERR: Failed.
 *
 */
static Common_ResultStatusType Hmac_UpdateLastOneBlock(const uint8 *const       LastDataPtr,
                                                       const uint32             TotalDataLen,
                                                       const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret;
    const uint8             ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    const uint8             WordBlockSize = HMAC_UTIL_SIZE_IN_WORDS(ByteBlockSize);
    uint32                  Loop;
    uint32                  BlockBuf[HMAC_BLOCK_WORD_LEN_MAX + 1U] = {0};
    const uint32            LastDataLen = TotalDataLen % ByteBlockSize;
    if (LastDataLen > 0U)
    {
        Hmac_CopyCharToIntBlock(LastDataPtr, BlockBuf, LastDataLen, Algorithm);
    }
    else
    {
        for (Loop = 0U; Loop < WordBlockSize; Loop++)
        {
            BlockBuf[Loop] = 0U;
        }
    }
    if (FALSE == Hmac_InputEndian)
    {
        if (0U == (LastDataLen % HMAC_WORD_IN_BYTES))
        {
            BlockBuf[LastDataLen / HMAC_WORD_IN_BYTES] = HMAC_PAD_MASK;
        }
        else
        {
            BlockBuf[LastDataLen / HMAC_WORD_IN_BYTES] |=
                (HMAC_PAD_MASK >> ((LastDataLen % HMAC_WORD_IN_BYTES) * HMAC_BYTE_IN_BITS));
        }
    }
    else
    {
        ((uint8 *)BlockBuf)[LastDataLen] = HMAC_BLOCK_PADDING;
    }
    Ret = Hmac_ProcessPadBlock(TotalDataLen, Algorithm, BlockBuf);
    return Ret;
}

/**
 * @brief       Copy data in bytes function
 *
 * @param[in]   SrcPtr: The buffer holding input data.
 * @param[out]  DstPtr: The buffer storing output data, it can not be NULL_PTR.
 * @param[in]   DataLen: The length of source data in bytes.
 * @param[in]   Algorithm: HMAC algorithm type.
 *
 * @return      none
 *
 */
static void Hmac_CopyInBytes(const uint8 *const SrcPtr, uint8 *const DstPtr, const uint32 DataLen,
                             const Hmac_AlgorithmType Algorithm)
{
    uint32       Loop, TempDataLen;
    const uint32 ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    if (FALSE == Hmac_InputEndian)
    {
        TempDataLen = HMAC_UTIL_SIZE_IN_WORDS(DataLen) * HMAC_WORD_IN_BYTES;
    }
    else
    {
        TempDataLen = DataLen;
    }
    for (Loop = 0U; Loop < ByteBlockSize; Loop++)
    {
        if (TempDataLen > Loop)
        {
            DstPtr[Loop] = SrcPtr[Loop];
        }
        else
        {
            DstPtr[Loop] = 0U;
        }
    }
}

/**
 * @brief      Update word aligned multi blocks data function
 *
 * @param[in]  SrcPtr: Point to the buffer holding the input data.
 * @param[in]  Algorithm: HMAC algorithm type.
 * @param[in]  BlockNums: The block numbers.
 *
 * @return     Common_ResultStatusType: The result of this operation.
 * @retval     COMMON_SUCC : Update successfully.
 * @retval     COMMON_ERR: Update Unsuccessfully.
 *
 */
static Common_ResultStatusType Hmac_UpdateInWords(const uint32 *const      SrcPtr,
                                                  const Hmac_AlgorithmType Algorithm,
                                                  const uint32             BlockNums)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint32                  Pos, Loop;
    const uint8             BlockSizeInWords =
        (Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes) / HMAC_WORD_IN_BYTES;
    for (Loop = 0U; Loop < BlockNums; Loop++)
    {
        Pos = Loop * BlockSizeInWords;
        Ret = Hmac_UpdateInBlock(&SrcPtr[Pos], BlockSizeInWords);
        if (COMMON_SUCC != Ret)
        {
            break;
        }
        else
        {
            /* Do nothing  */
        }
    }
    return Ret;
}

/**
 * @brief      Update multi blocks data function
 *
 * @param[in]  SrcPtr: Point to the buffer holding the input data.
 * @param[in]  Algorithm: HMAC algorithm type.
 * @param[in]  BlockNums: The block numbers.
 *
 * @return     Common_ResultStatusType: The result of this operation.
 * @retval     COMMON_SUCC : Update successfully.
 * @retval     COMMON_ERR: Update Unsuccessfully.
 *
 */
static Common_ResultStatusType Hmac_UpdateInBytes(const uint8 *const       SrcPtr,
                                                  const Hmac_AlgorithmType AlgorithmType,
                                                  const uint32             BlockNums)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    uint64                  Pos, Loop;
    const uint8             ByteBlockSize = Hmac_DataFormatInfoList[AlgorithmType].BlockSizeInBytes;
    uint32                  BlockBuf[HMAC_BLOCK_WORD_LEN_MAX] = {0};
    for (Loop = 0U; Loop < BlockNums; Loop++)
    {
        Pos = Loop * ByteBlockSize;
        Hmac_CopyCharToIntBlock(&SrcPtr[Pos], BlockBuf, (uint32)ByteBlockSize, AlgorithmType);
        Ret = Hmac_UpdateInBlock(BlockBuf, ByteBlockSize / HMAC_WORD_IN_BYTES);
        if (COMMON_SUCC != Ret)
        {
            break;
        }
        else
        {
            /* Do nothing  */
        }
    }
    return Ret;
}

/**
 * @brief      Wait calculation finished
 *
 * @param[in]  ChunkNum: Calculated block numbers.
 *
 * @return     Common_ResultStatusType: The result of this operation.
 * @retval     COMMON_SUCC : Calculate successfully.
 * @retval     COMMON_ERR: Calculate unsuccessfully.
 *
 */
static Common_ResultStatusType Hmac_WaitOpDone(const uint32 ChunkNum)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    volatile uint32         LocalCnt = 0U;
    uint32                  WaitCnt = HMAC_TIMEOUT_WAIT_CNT;
    uint8                   CurIntFlag = Hmac_RegBfPtr->HMAC_INTERRUPT_STATUS.INTR_STATUS;
    if (0U < ChunkNum)
    {
        WaitCnt = ChunkNum * HMAC_TIMEOUT_WAIT_CNT;
    }
    else
    {
        /* Do nothing  */
    }

    while ((COMMON_RESET == Hmac_IntFlag) && (0U == CurIntFlag))
    {
        if (WaitCnt <= LocalCnt)
        {
            Ret = COMMON_ERR;
            break;
        }
        else
        {
            LocalCnt = LocalCnt + 1U;
            CurIntFlag = Hmac_RegBfPtr->HMAC_INTERRUPT_STATUS.INTR_STATUS;
        }
    }
    return Ret;
}

/**
 * @brief      HMAC KMU key process function
 *
 * @param[in]  ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return     Common_ResultStatusType: Result of HMAC KMU key process execution.
 * @retval     COMMON_ERR: Failed to process KMU key.
 * @retval     COMMON_SUCC: Successfully to process KMU key.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
static Common_ResultStatusType Hmac_ProcessKmuKey(const Hmac_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType Ret;
    Hmac_KeyLenAdd = TRUE;
    Ret = Kmu_LoadKey(ConfigPtr->KeyInfo.KeyBank, ConfigPtr->KeyInfo.KeyId,
                      ConfigPtr->KeyInfo.OpMode, ConfigPtr->KeyInfo.KeyType, KMU_NORMAL_CMD);
    if (COMMON_SUCC == Ret)
    {
        Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_EXTERNAL_KEY;
        Ret = Hmac_ExecuteOpt();
    }
    else
    {
        /* do nothing */
    }
    return Ret;
}

/**
 * @brief      HMAC external key process function
 *
 * @param[in]  ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return     Common_ResultStatusType: Result of HMAC external key process execution.
 * @retval     COMMON_ERR: Failed to process external key.
 * @retval     COMMON_SUCC: Successfully to process external key.
 *
 */
static Common_ResultStatusType Hmac_ProcessExtKey(const Hmac_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType  Ret;
    const Hmac_AlgorithmType CurAlgorithm = ConfigPtr->Algorithm;
    const uint8              ByteBlockSize = Hmac_DataFormatInfoList[CurAlgorithm].BlockSizeInBytes;
    const uint32             KeyBlockNums = ConfigPtr->KeyInfo.KeyLen / ByteBlockSize;
    const uint32             LastKeyLen = ConfigPtr->KeyInfo.KeyLen % ByteBlockSize;
    uint32                   KeyBuffer[HMAC_BLOCK_WORD_LEN_MAX + 1U] = {0};
    COMMON_ASSERT(ConfigPtr->KeyInfo.KeyPtr != NULL_PTR);
    Hmac_KeyLenAdd = TRUE;
    if ((0U == KeyBlockNums) || ((1U == KeyBlockNums) && (0U == LastKeyLen)))
    {
        Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_EXTERNAL_KEY;
        Hmac_CopyInBytes(ConfigPtr->KeyInfo.KeyPtr, (uint8 *)&KeyBuffer, ConfigPtr->KeyInfo.KeyLen,
                         CurAlgorithm);
        Ret = Hmac_UpdateInBlock(KeyBuffer, ByteBlockSize / HMAC_WORD_IN_BYTES);
    }
    else
    {
        Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_NORMAL_HASH;
        Ret = Hmac_UpdateInBytes(ConfigPtr->KeyInfo.KeyPtr, CurAlgorithm, KeyBlockNums);

        if (COMMON_SUCC == Ret)
        {
            Hmac_CopyInBytes(&ConfigPtr->KeyInfo.KeyPtr[KeyBlockNums * ByteBlockSize],
                             (uint8 *)&KeyBuffer, LastKeyLen, CurAlgorithm);
            Hmac_KeyLenAdd = FALSE;
            Ret = Hmac_UpdateLastOneBlock((uint8 *)&KeyBuffer, ConfigPtr->KeyInfo.KeyLen,
                                          CurAlgorithm);
            Hmac_CurDataLen = 0U;
            Hmac_KeyLenAdd = TRUE;
        }
        else
        {
            /* Do nothing  */
        }

        if (COMMON_SUCC == Ret)
        {
            Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_INTERNAL_KEY;
            Hmac_RegWPtr->HMAC_CTRL = HMAC_OPT_FIRST;
            Ret = Hmac_WaitOpDone(1U);
        }
        else
        {
            /* Do nothing  */
        }
    }
    return Ret;
}

/**
 * @brief       HMAC configuration function
 *
 * @param[in]   ConfigPtr: Point to the configuration structure, it can not be NULL_PTR.
 *
 * @return      Common_ResultStatusType: Result of HMAC configuration execution.
 * @retval      COMMON_ERR: Failed to configure HMAC.
 * @retval      COMMON_SUCC: Configure HMAC successfully.
 * @retval      COMMON_BUSY: KMU is busy now.
 *
 */
static Common_ResultStatusType Hmac_Config(const Hmac_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    Kmu_KeyUsageType        KeyUsage;
    boolean                 TempEndian;
    if (NULL_PTR != ConfigPtr)
    {
        COMMON_ASSERT((uint32)(ConfigPtr->Algorithm) <= (uint32)HMAC_SHA512);
        Hmac_CurCalculationType = ConfigPtr->CalculationType;
        KeyUsage = ConfigPtr->KeyInfo.KeyUsageType;
        Hmac_InputEndian = ConfigPtr->InputFormat;
        Hmac_KeyLenAdd = FALSE;
        Hmac_KeyInFlag = FALSE;
        Hmac_RegBfPtr->HMAC_CONFIG.BIG_ENDIAN_OUT = ConfigPtr->OutputFormat;
        TempEndian = Hmac_InputEndian;
        Hmac_RegBfPtr->HMAC_CONFIG.BIG_ENDIAN_IN = TempEndian;
        Hmac_RegBfPtr->HMAC_CONFIG.ALG_MODE = (uint32)ConfigPtr->Algorithm;
        if (TRUE == Hmac_CurCalculationType)
        {
            if (KMU_EXTERNAL_KEY == KeyUsage)
            {
                Ret = Hmac_ProcessExtKey(ConfigPtr);
            }
            else
            {
                Ret = Hmac_ProcessKmuKey(ConfigPtr);
            }
        }
        else
        {
            /* Do nothing  */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }
    return Ret;
}

/** @} end of group Hmac_Private_FunctionDefinition */

/** @defgroup Hmac_Public_FunctionDefinition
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
Common_ResultStatusType Hmac_Start(const Hmac_ConfigType *const ConfigPtr)
{
    const Common_ResultStatusType Ret = Hmac_Config(ConfigPtr);
    if (COMMON_SUCC == Ret)
    {
        Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_NORMAL_HASH;
        Hmac_CurDataLen = 0U;
        Hmac_RegBfPtr->HMAC_CONFIG.DMA_EN = 0U;
        Hmac_RegBfPtr->HMAC_CONFIG.HMAC_DMA_EN = 0U;
        Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
    }
    else
    {
        /* Do nothing  */
    }
    return Ret;
}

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
                                    const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    const boolean           AlignedStatus = Hmac_IsAlignedWithInt((uint32)SrcPtr);
    uint32                  ByteBlockSize, BlockNums, LastDataLen, Nums;

    COMMON_ASSERT((uint32)Algorithm <= (uint32)HMAC_SHA512);
    ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    BlockNums = DataLen / ByteBlockSize;
    LastDataLen = DataLen % ByteBlockSize;
    Nums = BlockNums * ByteBlockSize;
    if (0U != DataLen)
    {
        Hmac_CurDataLen = Hmac_CurDataLen + DataLen;
        if (BlockNums > 0U)
        {
            if (TRUE == AlignedStatus)
            {
                Ret = Hmac_UpdateInWords((const uint32 *)(uint32)SrcPtr, Algorithm, BlockNums);
            }
            else
            {
                Ret = Hmac_UpdateInBytes(SrcPtr, Algorithm, BlockNums);
            }
        }
        else
        {
            /* Do nothing  */
        }
        if ((COMMON_SUCC == Ret) && (LastDataLen > 0U))
        {
            Ret = Hmac_UpdateLastOneBlock(&SrcPtr[Nums], Hmac_CurDataLen, Algorithm);
        }
        else
        {
            /* Do nothing  */
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }
    return Ret;
}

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
Common_ResultStatusType Hmac_Finish(uint8 *const HmacPtr, const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint8                   ByteBlockSize, HmacLen;
    COMMON_ASSERT((uint32)Algorithm <= (uint32)HMAC_SHA512);
    ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    HmacLen = Hmac_DataFormatInfoList[Algorithm].OutputSizeInBytes;
    if ((0U == Hmac_CurDataLen) || (NULL_PTR == HmacPtr))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        if (0U == (Hmac_CurDataLen % ByteBlockSize))
        {
            Ret = Hmac_UpdateLastOneBlock(NULL_PTR, Hmac_CurDataLen, Algorithm);
        }
        else
        {
            /* Do nothing  */
        }
        if (COMMON_SUCC == Ret)
        {
            Hmac_GetOutputData(HmacPtr, HmacLen);
        }
        else
        {
            /* Do nothing  */
        }
    }
    return Ret;
}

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
Common_ResultStatusType Hmac_StartWithHmacDma(const Hmac_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    if (NULL_PTR != ConfigPtr)
    {
        COMMON_ASSERT((uint32)(ConfigPtr->Algorithm) <= (uint32)HMAC_SHA512);
        Hmac_KeyLenAdd = FALSE;
        Hmac_KeyInFlag = FALSE;
        Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
        Hmac_RegBfPtr->HMAC_CONFIG.DMA_EN = 1U;
        Hmac_RegBfPtr->HMAC_CONFIG.HMAC_DMA_EN = 1U;
        Hmac_RegBfPtr->HMAC_CONFIG.BIG_ENDIAN_OUT = ConfigPtr->OutputFormat;
        Hmac_RegBfPtr->HMAC_CONFIG.BIG_ENDIAN_IN = ConfigPtr->InputFormat;
        Hmac_RegBfPtr->HMAC_CONFIG.ALG_MODE = (uint32)ConfigPtr->Algorithm;
        Hmac_CurDataLen = 0U;
    }
    else
    {
        Ret = COMMON_ERR;
    }
    return Ret;
}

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
                                               const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint8                   ByteBlockSize;
    COMMON_ASSERT((uint32)Algorithm <= (uint32)HMAC_SHA512);
    ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    if ((DataLen > 0U) && (0U == (DataLen % ByteBlockSize)) && (KeyLen > 0U) &&
        (0U == (KeyLen % ByteBlockSize)))
    {
        Hmac_RegWPtr->HMAC_KEY_SIZE_0 = ((KeyLen / ByteBlockSize) - 1U);
        Hmac_RegWPtr->HMAC_CODE_SIZE_0 = ((DataLen / ByteBlockSize) - 1U);
        Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
        Hmac_IntFlag = COMMON_RESET;
        Hmac_RegWPtr->HMAC_CTRL = HMAC_OPT_FIRST;
    }
    else
    {
        Ret = COMMON_ERR;
    }
    return Ret;
}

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
                                               const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint8                   HmacLen;
    COMMON_ASSERT((uint32)Algorithm <= (uint32)HMAC_SHA512);
    HmacLen = Hmac_DataFormatInfoList[Algorithm].OutputSizeInBytes;
    Hmac_RegBfPtr->HMAC_CONFIG.DMA_EN = 0U;
    Hmac_RegBfPtr->HMAC_CONFIG.HMAC_DMA_EN = 0U;
    if (NULL_PTR == HmacPtr)
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Hmac_GetOutputData(HmacPtr, HmacLen);
    }
    return Ret;
}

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
Common_ResultStatusType Hmac_StartWithNormalDma(const Hmac_ConfigType *const ConfigPtr)
{
    const Common_ResultStatusType Ret = Hmac_Config(ConfigPtr);
    if (COMMON_SUCC == Ret)
    {
        Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
        Hmac_RegBfPtr->HMAC_CONFIG.DMA_EN = 1U;
        Hmac_RegBfPtr->HMAC_CONFIG.HMAC_DMA_EN = 0U;
        Hmac_RegBfPtr->HMAC_CONFIG.OP_MODE = (uint32)HMAC_NORMAL_HASH;
        Hmac_CurDataLen = 0U;
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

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
                                                 const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint8                   ByteBlockSize;
    COMMON_ASSERT((uint32)Algorithm <= (uint32)HMAC_SHA512);
    ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    if ((DataLen > 0U) && (0U == (DataLen % ByteBlockSize)))
    {
        Hmac_CurDataLen = Hmac_CurDataLen + DataLen;
        if ((TRUE == Hmac_CurCalculationType) && (KMU_EXTERNAL_KEY == KeyUsage) && (KeyLen > 0U) &&
            (0U == (KeyLen % ByteBlockSize)))
        {
            Hmac_RegWPtr->HMAC_KEY_SIZE_0 = ((KeyLen / ByteBlockSize) - 1U);
        }
        else
        {
            Hmac_RegWPtr->HMAC_KEY_SIZE_0 = 0U;
        }
        Hmac_RegWPtr->HMAC_CODE_SIZE_0 = ((DataLen / ByteBlockSize) - 1U);
        Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
        Hmac_IntFlag = COMMON_RESET;
        if (FALSE == Hmac_KeyInFlag)
        {
            Hmac_RegWPtr->HMAC_CTRL = HMAC_OPT_FIRST;
            Hmac_KeyInFlag = TRUE;
        }
        else
        {
            Hmac_RegWPtr->HMAC_CTRL = HMAC_OPT_UPDATE;
        }
    }
    else
    {
        Ret = COMMON_ERR;
    }
    return Ret;
}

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
                                                 const Hmac_AlgorithmType Algorithm)
{
    Common_ResultStatusType Ret;
    uint8                   HmacLen, ByteBlockSize;
    COMMON_ASSERT((uint32)Algorithm <= (uint32)HMAC_SHA512);
    HmacLen = Hmac_DataFormatInfoList[Algorithm].OutputSizeInBytes;
    ByteBlockSize = Hmac_DataFormatInfoList[Algorithm].BlockSizeInBytes;
    Hmac_CurDataLen = Hmac_CurDataLen + LastDataLen;
    if ((0U == Hmac_CurDataLen) || (ByteBlockSize <= LastDataLen) || (NULL_PTR == HmacPtr))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        Hmac_RegBfPtr->HMAC_CONFIG.DMA_EN = 0U;
        Ret = Hmac_UpdateLastOneBlock(LastDataPtr, Hmac_CurDataLen, Algorithm);
        if (COMMON_SUCC == Ret)
        {
            Hmac_GetOutputData(HmacPtr, HmacLen);
        }
        else
        {
            /* Do nothing  */
        }
    }
    return Ret;
}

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
void Hmac_GetOutputData(uint8 *const DstPtr, const uint8 HmacLen)
{
    const uint8 *const DataReg = (uint8 *)(uint32) & (Hmac_RegWPtr->HMAC_OUTPUT_DATA0);
    uint8              Loop;
    uint8              Index;
    COMMON_ASSERT(DstPtr != NULL_PTR);
    COMMON_ASSERT(HmacLen <= HMAC_OUT_BYTES_LEN_MAX);
    for (Loop = 0U; Loop < HmacLen; Loop++)
    {
        Index =
            (HMAC_OUT_BYTES_LEN_MAX - (((Loop / HMAC_WORD_IN_BYTES) + 1U) * HMAC_WORD_IN_BYTES)) +
            (Loop % HMAC_WORD_IN_BYTES);
        DstPtr[Loop] = DataReg[Index];
    }
}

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
                                          const Hmac_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    Hmac_AlgorithmType      CurAlgorithm;
    if (0U != DataLen)
    {
        Ret = Hmac_Start(ConfigPtr);
        if (COMMON_SUCC == Ret)
        {
            CurAlgorithm = ConfigPtr->Algorithm;
            Ret = Hmac_Update(SrcPtr, DataLen, CurAlgorithm);
            if (COMMON_SUCC == Ret)
            {
                Ret = Hmac_Finish(DstPtr, CurAlgorithm);
            }
            else
            {
                /* Do nothing  */
            }
        }
        else
        {
            /* Do nothing  */
        }
    }
    else
    {
        /* Do nothing  */
    }
    return Ret;
}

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
void Hmac_SetIntMask(const Common_IntMaskType IntMask)
{
    if (COMMON_UNMASK == IntMask)
    {
        Hmac_RegBfPtr->HMAC_INTERRUPT_ENABLE.INTR_ENABLE = 1U;
    }
    else
    {
        Hmac_RegBfPtr->HMAC_INTERRUPT_ENABLE.INTR_ENABLE = 0U;
    }
}

/**
 * @brief      Clear HMAC interrupt flag function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Hmac_ClearIntStatus(void)
{
    Hmac_RegBfPtr->HMAC_INTERRUPT_CLEAR.INTR_CLEAR = 1U;
}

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
Common_FlagStatusType Hmac_GetIntStatus(void)
{
    Common_FlagStatusType Ret;
    if (1U == (uint32)Hmac_RegBfPtr->HMAC_INTERRUPT_STATUS.INTR_STATUS)
    {
        Ret = COMMON_SET;
    }
    else
    {
        Ret = COMMON_RESET;
    }

    return Ret;
}

/**
 * @brief      Install HMAC interrupt callback function
 *
 * @param[in]  CallbackFuncPtr: Indicate callback function
 *
 * @return     none
 *
 */
void Hmac_InstallCallBackFunc(Isr_CbFuncType *const CallbackFuncPtr)
{
    Hmac_IsrCb = CallbackFuncPtr;
}

/** @} end of group Hmac_Public_FunctionDefinition */

/** @} end of group HMAC */

/** @} end of group Z20K148MS_Peripheral_Driver */
