/**************************************************************************************************/
/**
 * @file      : Kmu_Drv.c
 * @brief     : Kmu module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Kmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup KMU
 *  @{
 */

/** @defgroup Kmu_Private_MacroDefinition
 *  @{
 */

#define KMU_KEY_TYPE_MUM     (7U)
#define KMU_WORD_IN_BYTES    (4U)
#define KMU_MAC_BIT_LEN_MAX  (128U)
#define KMU_HMAC_BIT_LEN_MAX (512U)
#define KMU_SHE_BANK_NUM     (6U)
#define KMU_ARRAY_INDEX_0    (0U)
#define KMU_ARRAY_INDEX_1    (1U)
#define KMU_ARRAY_INDEX_2    (2U)
#define KMU_ARRAY_INDEX_3    (3U)
#define KMU_ARRAY_INDEX_4    (4U)
#define KMU_ARRAY_INDEX_5    (5U)
#define KMU_ARRAY_INDEX_6    (6U)
#define KMU_ARRAY_INDEX_7    (7U)
#define KMU_ADDR_INFO_LEN    (4U)
#define KMU_INT_NUM          (2U)
#define KMU_SHIFT_BITS_24    (24U)
#define KMU_AAD_BIT_LEN      (8U)
#define KMU_BYTE_LEN_IN_BITS (8U)

/** @} end of group Kmu_Private_MacroDefinition */

/** @defgroup Kmu_Private_TypeDefinition
 *  @{
 */

/** @} end of group Kmu_Private_TypeDefinition */

/** @defgroup Kmu_Global_VariableDefinition
 *  @{
 */

/** @} end of group Kmu_Global_VariableDefinition */

/** @defgroup Kmu_Private_VariableDefinition
 *  @{
 */

/**
 * @brief KMU register address
 */
static Reg_Kmu_WType *const  Kmu_RegWPtr = (Reg_Kmu_WType *)KMU_BASE_ADDR;
static Reg_Kmu_BfType *const Kmu_RegBfPtr = (Reg_Kmu_BfType *)KMU_BASE_ADDR;

/**
 * @brief KMU interrupt callback function vector structure
 */
static Isr_CbFuncType *Kmu_IsrCb[KMU_INT_NUM] = {NULL_PTR, NULL_PTR};

/**
 * @brief KMU interrupt mask array
 */
static const uint32 Kmu_IntMaskTable[KMU_INT_NUM + 1U] = {
    0x00000001U, /*!< OP Done Interrupt. */
    0x00000002U, /*!< ECC Error Interrupt. */
    0x00000003U  /*!< All the interrupts. */
};

/** @} end of group Kmu_Private_VariableDefinition */

/** @defgroup Kmu_Private_FunctionDeclaration
 *  @{
 */

static boolean Kmu_IsAlignedWithInt(const uint32 DataPtr);
static void    Kmu_LoadMInWords(const uint32 *const M1SrcPtr, const uint32 *const M2SrcPtr,
                                const uint32 *const M3SrcPtr);
static void    Kmu_CopyMInWords(uint32 *const M4DstPtr, uint32 *const M5DstPtr);
static Common_ResultStatusType Kmu_CheckKey(const uint8 KeyBank, const uint8 KeyId,
                                            const Kmu_OperationType Operation,
                                            const Kmu_KeyType       KeyType);
static Common_ResultStatusType Kmu_Start(void);
static Common_ResultStatusType Kmu_StartWithInt(void);
void                           Kmu_DriverIrqHandler(void);
void                           Kmu_Ecc_DriverIrqHandler(void);

/** @} end of group Kmu_Private_FunctionDeclaration */

/** @defgroup Kmu_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      Check whether the data buffer is aligned with 4 bytes
 *
 * @param[in]  DataPtr: The source data pointer.
 *
 * @return     boolean: The result.
 * @retval     TRUE: The pointer is aligned with 4 bytes.
 * @retval     FALSE: The pointer is not aligned with 4 bytes.
 *
 */
static boolean Kmu_IsAlignedWithInt(const uint32 DataPtr)
{
    boolean Ret;
    if (0U == (DataPtr & (KMU_WORD_IN_BYTES - 1U)))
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
 * @brief      Load M1 ~ M3 from source buffer to destination buffer in words
 *
 * @param[in]  M1SrcPtr: Point to the source buffer holding M1 data.
 * @param[in]  M2SrcPtr: Point to the source buffer holding M2 data, it can not be NULL_PTR.
 * @param[in]  M3SrcPtr: Point to the source buffer holding M3 data, it can not be NULL_PTR.
 *
 * @return     none
 *
 * @note       Input data in the form of MSB - LSB.
 *
 */
static void Kmu_LoadMInWords(const uint32 *const M1SrcPtr, const uint32 *const M2SrcPtr,
                             const uint32 *const M3SrcPtr)
{
    Kmu_RegWPtr->KMU_M1_0 = M1SrcPtr[KMU_ARRAY_INDEX_3];
    Kmu_RegWPtr->KMU_M1_1 = M1SrcPtr[KMU_ARRAY_INDEX_2];
    Kmu_RegWPtr->KMU_M1_2 = M1SrcPtr[KMU_ARRAY_INDEX_1];
    Kmu_RegWPtr->KMU_M1_3 = M1SrcPtr[KMU_ARRAY_INDEX_0];
    Kmu_RegWPtr->KMU_M2_0 = M2SrcPtr[KMU_ARRAY_INDEX_7];
    Kmu_RegWPtr->KMU_M2_1 = M2SrcPtr[KMU_ARRAY_INDEX_6];
    Kmu_RegWPtr->KMU_M2_2 = M2SrcPtr[KMU_ARRAY_INDEX_5];
    Kmu_RegWPtr->KMU_M2_3 = M2SrcPtr[KMU_ARRAY_INDEX_4];
    Kmu_RegWPtr->KMU_M2_4 = M2SrcPtr[KMU_ARRAY_INDEX_3];
    Kmu_RegWPtr->KMU_M2_5 = M2SrcPtr[KMU_ARRAY_INDEX_2];
    Kmu_RegWPtr->KMU_M2_6 = M2SrcPtr[KMU_ARRAY_INDEX_1];
    Kmu_RegWPtr->KMU_M2_7 = M2SrcPtr[KMU_ARRAY_INDEX_0];
    Kmu_RegWPtr->KMU_M3_0 = M3SrcPtr[KMU_ARRAY_INDEX_3];
    Kmu_RegWPtr->KMU_M3_1 = M3SrcPtr[KMU_ARRAY_INDEX_2];
    Kmu_RegWPtr->KMU_M3_2 = M3SrcPtr[KMU_ARRAY_INDEX_1];
    Kmu_RegWPtr->KMU_M3_3 = M3SrcPtr[KMU_ARRAY_INDEX_0];
}

/**
 * @brief      Copy M4 and M5 from register to destination in words
 *
 * @param[out] M4DstPtr: Point to the destination buffer holding M4 data, it can not be NULL_PTR.
 * @param[out] M5DstPtr: Point to the destination buffer holding M5 data, it can not be NULL_PTR.
 *
 * @return     none
 *
 * @note       Output data in the form of MSB - LSB.
 *
 */
static void Kmu_CopyMInWords(uint32 *const M4DstPtr, uint32 *const M5DstPtr)
{
    M4DstPtr[KMU_ARRAY_INDEX_7] = Kmu_RegWPtr->KMU_M2_0;
    M4DstPtr[KMU_ARRAY_INDEX_6] = Kmu_RegWPtr->KMU_M2_1;
    M4DstPtr[KMU_ARRAY_INDEX_5] = Kmu_RegWPtr->KMU_M2_2;
    M4DstPtr[KMU_ARRAY_INDEX_4] = Kmu_RegWPtr->KMU_M2_3;
    M4DstPtr[KMU_ARRAY_INDEX_3] = Kmu_RegWPtr->KMU_M2_4;
    M4DstPtr[KMU_ARRAY_INDEX_2] = Kmu_RegWPtr->KMU_M2_5;
    M4DstPtr[KMU_ARRAY_INDEX_1] = Kmu_RegWPtr->KMU_M2_6;
    M4DstPtr[KMU_ARRAY_INDEX_0] = Kmu_RegWPtr->KMU_M2_7;
    M5DstPtr[KMU_ARRAY_INDEX_3] = Kmu_RegWPtr->KMU_M3_0;
    M5DstPtr[KMU_ARRAY_INDEX_2] = Kmu_RegWPtr->KMU_M3_1;
    M5DstPtr[KMU_ARRAY_INDEX_1] = Kmu_RegWPtr->KMU_M3_2;
    M5DstPtr[KMU_ARRAY_INDEX_0] = Kmu_RegWPtr->KMU_M3_3;
}

/**
 * @brief      Check whether the key type, bank and index match current
 *             operation or not
 *
 * @param[in]  KeyBank: The key bank of SHE user key is within [0, 5],
 *                      SHE master key bank is 0.
 * @param[in]  KeyId: The index of ZHX AES key within [0, 19].
 *                    The index of ZHX HMAC key within [0, 4].
 *                    The index of ZHX RSA key within [0, 1].
 *                    The index of ZHX ECC key within [0, 5].
 *                    index of SHE user key is within [4, 13].
 *                    SHE master key index is 1, ZHX master key index is 0.
 * @param[in]  Operation: Current OP mode.
 * @param[in]  KeyType: Current key type.
 *
 * @return     Common_ResultStatusType: The result.
 * @retval     COMMON_SUCC: The key information matches current operation.
 * @retval     COMMON_ERR: The key information do not match current operation.
 *
 */
static Common_ResultStatusType Kmu_CheckKey(const uint8 KeyBank, const uint8 KeyId,
                                            const Kmu_OperationType Operation,
                                            const Kmu_KeyType       KeyType)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    /* KMU operation checklist structure:
       <BankIdMax, KeyIdMin/Max, OperationMin/Max, OperationExtra> */
    const Kmu_CheckListType Kmu_CheckList[KMU_KEY_TYPE_MUM] = {
        {0xFFU, 0U, 0U,  15U, 15U, 15U}, /*!< ZHX master key. */
        {0xFFU, 0U, 19U, 8U,  10U, 15U}, /*!< ZHX AES key. */
        {0xFFU, 0U, 4U,  11U, 12U, 15U}, /*!< ZHX HMAC key. */
        {0xFFU, 0U, 1U,  13U, 13U, 15U}, /*!< ZHX RSA key. */
        {0xFFU, 0U, 5U,  14U, 14U, 15U}, /*!< ZHX ECC key. */
        {5U,    4U, 13U, 1U,  6U,  1U }, /*!< SHE user key. */
        {0U,    1U, 1U,  1U,  1U,  1U }  /*!< SHE master key. */
    };
    COMMON_ASSERT((uint32)KeyType <= (uint32)KMU_SHE_MASTER);
    if (Kmu_CheckList[KeyType].BankIdMax >= KeyBank)
    {
        if ((Kmu_CheckList[KeyType].KeyIdMin <= KeyId) &&
            (Kmu_CheckList[KeyType].KeyIdMax >= KeyId))
        {
            if ((Kmu_CheckList[KeyType].OperationMin <= (uint8)Operation) &&
                (Kmu_CheckList[KeyType].OperationMax >= (uint8)Operation))
            {
                Ret = COMMON_SUCC;
            }
            else if ((uint8)Operation == Kmu_CheckList[KeyType].OperationExtra)
            {
                Ret = COMMON_SUCC;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }
    return Ret;
}

/**
 * @brief      Start KMU OP and wait for it done
 *
 * @param[in]  none
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done without error.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
static Common_ResultStatusType Kmu_Start(void)
{
    uint32                  Count = 0U;
    Common_ResultStatusType Ret = COMMON_SUCC;
    if (0U == (uint32)Kmu_RegBfPtr->KMU_BUSY_STATUS.BUSY)
    {
        Kmu_RegBfPtr->KMU_INTERRUPT_ENABLE.DONE_INTR_ENABLE = 0U;
        Kmu_RegWPtr->KMU_INTERRUPT_CLEAR = 1U;
        Kmu_RegBfPtr->KMU_START.START = 1U;
        /* wait for the operation done */
        while (0U == (uint32)Kmu_RegBfPtr->KMU_INTERRUPT_STATUS.DONE)
        {
            Count = Count + 1U;
            if (KMU_TIMEOUT_WAIT_CNT < Count)
            {
                Ret = COMMON_ERR;
                break;
            }
            else
            {
                /* do nothing */
            }
        }
        if (1U == (uint32)Kmu_RegBfPtr->KMU_INTERRUPT_STATUS.DONE)
        {
            Kmu_RegWPtr->KMU_INTERRUPT_CLEAR = 1U;
            if (0U != (uint32)Kmu_RegWPtr->KMU_ERROR_STATUS)
            {
                Ret = COMMON_ERR;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        Ret = COMMON_BUSY;
    }
    return Ret;
}

/**
 * @brief      Start KMU OP without waiting for it done
 *
 * @param[in]  none
 *
 * @return     Common_ResultStatusType: The result of this trigger.
 * @retval     COMMON_SUCC: Succeed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
static Common_ResultStatusType Kmu_StartWithInt(void)
{
    /* need to check Kmu idle status. */
    Common_ResultStatusType Ret = COMMON_SUCC;
    if (0U == (uint32)Kmu_RegBfPtr->KMU_BUSY_STATUS.BUSY)
    {
        Kmu_RegBfPtr->KMU_INTERRUPT_ENABLE.DONE_INTR_ENABLE = 1U;
        Kmu_RegWPtr->KMU_INTERRUPT_CLEAR = 1U;
        Kmu_RegBfPtr->KMU_START.START = 1U;
    }
    else
    {
        Ret = COMMON_BUSY;
    }
    return Ret;
}

/**
 * @brief      KMU OP done interrupt handler operation
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Kmu_DriverIrqHandler(void)
{
    uint32       Status = Kmu_RegWPtr->KMU_INTERRUPT_STATUS;
    const uint32 IntMask = Kmu_RegWPtr->KMU_INTERRUPT_ENABLE;
    Status &= Kmu_IntMaskTable[0U];
    Status &= IntMask;
    Kmu_RegWPtr->KMU_INTERRUPT_CLEAR = Status;
    if (0U != Status)
    {
        if (NULL_PTR != Kmu_IsrCb[0U])
        {
            Kmu_IsrCb[0U]();
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
       return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      KMU ECC error interrupt handler operation
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Kmu_Ecc_DriverIrqHandler(void)
{
    uint32       Status = Kmu_RegWPtr->KMU_INTERRUPT_STATUS;
    const uint32 IntMask = Kmu_RegWPtr->KMU_INTERRUPT_ENABLE;
    Status &= Kmu_IntMaskTable[1U];
    Status &= IntMask;
    Kmu_RegWPtr->KMU_INTERRUPT_CLEAR = Status;
    if (0U != Status)
    {
        if (NULL_PTR != Kmu_IsrCb[1U])
        {
            Kmu_IsrCb[1U]();
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
       return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Kmu_Private_FunctionDefinition */

/** @defgroup Kmu_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      KMU perform one self-check
 *
 * @param[in]  CmdType: The mode of commanding this operation.
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done, when using normal command means no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
Common_ResultStatusType Kmu_SelfCheck(const Kmu_CmdExeType CmdType)
{
    Common_ResultStatusType Ret;
    /* disable DFLASH erase operation*/
    Kmu_RegBfPtr->KMU_GLB_CTRL.INIT_ERASE_EN = 0U;
    /* select the OP mode */
    Kmu_RegBfPtr->KMU_GLB_CTRL.OP_MODE = (uint32)KMU_SELF_CHECK;
    /* trigger start */
    if (KMU_INT_CMD == CmdType)
    {
        Ret = Kmu_StartWithInt();
    }
    else
    {
        /* check the result */
        Ret = Kmu_Start();
    }
    return Ret;
}

/**
 * @brief      KMU perform one self-check, and DFLASH will be erased
 *             if ECC error occurred
 *
 * @param[in]  CmdType: The mode of commanding this operation.
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done, when using normal command means no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
Common_ResultStatusType Kmu_RecoverSector(const Kmu_CmdExeType CmdType)
{
    Common_ResultStatusType Ret;
    /* enable DFLASH erase operation */
    Kmu_RegBfPtr->KMU_GLB_CTRL.INIT_ERASE_EN = 1U;
    /* select the OP mode */
    Kmu_RegBfPtr->KMU_GLB_CTRL.OP_MODE = (uint32)KMU_SELF_CHECK;
    /* trigger start */
    if (KMU_INT_CMD == CmdType)
    {
        Ret = Kmu_StartWithInt();
    }
    else
    {
        /* check the result */
        Ret = Kmu_Start();
    }
    /* get the result */
    return Ret;
}

/**
 * @brief      Loading key for further operation
 *             (except key update and self-check)
 *
 * @param[in]  KeyBank: The key bank of SHE user key is within [0, 5],
 * @param[in]  KeyId: The index of ZHX AES key within [0, 19].
 *                    The index of ZHX HMAC key within [0, 4].
 *                    The index of ZHX RSA key within [0, 1].
 *                    The index of ZHX ECC key within [0, 5].
 *                    The index of SHE user key is within [4, 13].
 * @param[in]  Operation: Current OP mode,
 *                        do not support key update and self-check.
 * @param[in]  KeyType: Current key type, and both master key are not allowed to load.
 * @param[in]  CmdType: The mode of commanding this operation.
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done, when using normal command means no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
Common_ResultStatusType Kmu_LoadKey(const uint8 KeyBank, const uint8 KeyId,
                                    const Kmu_OperationType Operation, const Kmu_KeyType KeyType,
                                    const Kmu_CmdExeType CmdType)
{
    Common_ResultStatusType Ret;
    /* check whether the key matches current operation */
    Ret = Kmu_CheckKey(KeyBank, KeyId, Operation, KeyType);
    if (COMMON_SUCC == Ret)
    {
        /* OP switch */
        if ((Operation <= KMU_SHE_MAC_VERIFY_BURST) && (Operation >= KMU_SHE_ENCRYPT))
        {
            Kmu_RegBfPtr->KMU_GLB_CTRL.OP_MODE = (uint32)Operation;
            Kmu_RegBfPtr->KMU_SHE_CTRL.USR_KEY_ID = KeyId;
            Kmu_RegBfPtr->KMU_SHE_CTRL.USR_KEY_BANK = KeyBank;
        }
        else if ((Operation <= KMU_ZHX_ECC_SIGN) && (Operation >= KMU_ZHX_ENCRYPT))
        {
            Kmu_RegBfPtr->KMU_GLB_CTRL.OP_MODE = (uint32)Operation;
            Kmu_RegBfPtr->KMU_ZHX_CTRL.KEY_TYPE = (uint32)KeyType;
            Kmu_RegBfPtr->KMU_ZHX_CTRL.KEY_ID = KeyId;
        }
        else
        {
            /* do nothing, OP is not suitable */
            Ret = COMMON_ERR;
        }

        if (COMMON_SUCC == Ret)
        {
            /* trigger start */
            if (KMU_INT_CMD == CmdType)
            {
                Ret = Kmu_StartWithInt();
            }
            else
            {
                Ret = Kmu_Start();
            }
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }
    return Ret;
}

/**
 * @brief      Load source data for AES MAC generation/verification in burst mode
 *             using OP KMU_SHE_MAC_GEN_BURST or KMU_SHE_MAC_VERIFY_BURST with SHE user key.
 *
 * @param[in]  SrcAddr: Data buffer address,
 *                      must be 4 bytes aligned and in form of MSB - LSB.
 *
 * @return     Common_ResultStatusType: The result of this load.
 * @retval     COMMON_SUCC: Data load successfully.
 * @retval     COMMON_ERR: Data is not 4 bytes aligned.
 *
 */
Common_ResultStatusType Kmu_LoadData(const uint32 SrcAddr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    const boolean           Res = Kmu_IsAlignedWithInt(SrcAddr);
    if ((boolean)TRUE == Res)
    {
        Kmu_RegWPtr->KMU_M1_0 = SrcAddr;
        Ret = COMMON_SUCC;
    }
    else
    {
        /* do nothing */
    }
    return Ret;
}

/**
 * @brief      Load MAC/CMAC/HMAC for MAC verification
 *
 * @param[in]  KeyType: Current key type, only support SHE user key, ZHX AES key and ZHX HMAC key.
 * @param[in]  MacLen: CMAC length in bit, within [1, 128] using ZHX AES key.
 *                     HMAC length in bit, within [1, 512] using ZHX HMAC key(different from
 *                     algorithm). Must be 128bit using SHE user key for MAC verification.
 * @param[in]  MacPtr: Point to the authentic MAC value in form of MSB - LSB.
 *
 * @return     Common_ResultStatusType: The result of this load.
 * @retval     COMMON_SUCC: The MAC load successfully.
 * @retval     COMMON_ERR: Failed to load the mac because of error key type
 *                         or MAC length.
 *
 */
Common_ResultStatusType Kmu_LoadMac(const Kmu_KeyType KeyType, const uint32 MacLen,
                                    const uint32 *const MacPtr)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    if ((KMU_SHE_USER == KeyType) && (KMU_MAC_BIT_LEN_MAX == MacLen))
    {
        Kmu_RegWPtr->KMU_M3_0 = MacPtr[KMU_ARRAY_INDEX_3];
        Kmu_RegWPtr->KMU_M3_1 = MacPtr[KMU_ARRAY_INDEX_2];
        Kmu_RegWPtr->KMU_M3_2 = MacPtr[KMU_ARRAY_INDEX_1];
        Kmu_RegWPtr->KMU_M3_3 = MacPtr[KMU_ARRAY_INDEX_0];
    }
    else if ((KMU_ZHX_AES == KeyType) && (KMU_MAC_BIT_LEN_MAX >= MacLen))
    {
        Kmu_RegWPtr->KMU_ZHX_KEY_MAC_LEN = MacLen;
        Kmu_RegWPtr->KMU_ZHX_KEY_MAC_ADDR = (uint32)MacPtr;
    }
    else if ((KMU_ZHX_HMAC == KeyType) && (KMU_HMAC_BIT_LEN_MAX >= MacLen))
    {
        Kmu_RegWPtr->KMU_ZHX_KEY_MAC_LEN = MacLen;
        Kmu_RegWPtr->KMU_ZHX_KEY_MAC_ADDR = (uint32)MacPtr;
    }
    else
    {
        /* the input is error */
        Ret = COMMON_ERR;
    }
    return Ret;
}

/**
 * @brief      Get MAC/CMAC/HMAC verification result
 *
 * @param[in]  none
 *
 * @return     boolean: The result of MAC verification.
 * @retval     FALSE: MAC is not matched.
 * @retval     TRUE: MAC is matched.
 *
 */
boolean Kmu_GetMacVerifyResult(void)
{
    const boolean Ret = (boolean)Kmu_RegBfPtr->KMU_MAC_CHECK_STATUS.MAC_MATCH;
    return Ret;
}

/**
 * @brief        SHE key update operation
 *
 * @param[in]    KeyBank: The bank of SHE user key within [0, 5].
 *                        SHE master key bank is 0.
 * @param[in]    M1DataPtr: Point to confirmed M1 value in form of MSB - LSB.
 * @param[inout] M2DataPtr: Point to confirmed M2 value and restore M4 value
 *                          in form of MSB - LSB, it can not be NULL_PTR.
 * @param[inout] M3DataPtr: Point to confirmed M3 value and restore M5 value
 *                          in form of MSB - LSB, it can not be NULL_PTR.
 *
 * @return       Common_ResultStatusType: The result of current operation.
 * @retval       COMMON_SUCC: Current OP done and no error occurred.
 * @retval       COMMON_ERR: Current OP failed.
 * @retval       COMMON_BUSY: KMU is busy now.
 *
 * @note         1) new counter > old counter.
 *               2) SHE key can be updated by master key or it self.
 *               3) UID withdraw from high 120bit of register SCM_UNIQUEn.
 *               4) M1 and M3 should reserve 4 word space, M2 should reserve 8 word space.
 *               5) If update successfully without error, M4 will return to input M2 buffer
 *                  M5 will return to input M3 buffer.
 *
 */
Common_ResultStatusType Kmu_SetSheKey(const uint8 KeyBank, const uint32 *const M1SrcPtr,
                                      uint32 *const M2SrcPtr, uint32 *const M3SrcPtr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    if ((uint8)KMU_SHE_BANK_NUM > KeyBank)
    {
        /* store the OP, bank */
        Kmu_RegBfPtr->KMU_SHE_CTRL.USR_KEY_BANK = KeyBank;
        Kmu_RegBfPtr->KMU_GLB_CTRL.OP_MODE = (uint32)KMU_SHE_UPDATE;
        COMMON_ASSERT(M2SrcPtr != NULL_PTR);
        COMMON_ASSERT(M3SrcPtr != NULL_PTR);
        Kmu_LoadMInWords(M1SrcPtr, M2SrcPtr, M3SrcPtr);
        /* trigger start */
        Ret = Kmu_Start();
        if (COMMON_SUCC == Ret)
        {
            Kmu_CopyMInWords(M2SrcPtr, M3SrcPtr);
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        /* do nothing */
    }
    return Ret;
}

/**
 * @brief      ZHX key update operation
 *
 * @param[in]  KeyId: The index of ZHX AES key within [0, 19].
 *                    The index of ZHX HMAC key within [0, 4].
 *                    The index of ZHX RSA key within [0, 1].
 *                    The index of ZHX ECC key within [0, 5].
 *                    ZHX master key index is 0.
 * @param[in]  AddrInfo: Address structure, point to AES-256-GCM algorithm related source data
 *                       buffer. Must be 4 bytes aligned and in form of MSB - LSB.
 * @param[in]  KeyType: Only support ZHX key.
 * @param[in]  KeyLen: Key length in byte(new key data + new key header).
 *
 * @return     Common_ResultStatusType: OP done status.
 * @retval     COMMON_SUCC: Current OP done and no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 * @note       1) new counter > old counter.
 *             2) IV/Tag must be 128bit.
 *             3) ZHX key can only be updated by master key.
 *
 */
Common_ResultStatusType Kmu_SetZhxKey(const uint8 KeyId, const Kmu_AddrInfoType AddrInfo,
                                      const Kmu_KeyType KeyType, const uint32 KeyLen)
{
    Common_ResultStatusType Ret;
    uint32                  Aad[KMU_ADDR_INFO_LEN] = {0};
    uint32                  LenX[KMU_ADDR_INFO_LEN] = {0};
    boolean                 AlignedStatus = Kmu_IsAlignedWithInt(AddrInfo.IvAddr);
    AlignedStatus &= Kmu_IsAlignedWithInt(AddrInfo.NewKeyAddr);
    AlignedStatus &= Kmu_IsAlignedWithInt(AddrInfo.TagAddr);
    /* check whether the key matches current operation */
    Ret = Kmu_CheckKey(0U, KeyId, KMU_ZHX_UPDATE, KeyType);
    if ((COMMON_SUCC == Ret) && ((boolean)TRUE == AlignedStatus))
    {
        Aad[0U] = ((uint32)KeyId << KMU_SHIFT_BITS_24);
        LenX[KMU_ARRAY_INDEX_1] = KMU_AAD_BIT_LEN;
        LenX[KMU_ARRAY_INDEX_3] = KeyLen * KMU_BYTE_LEN_IN_BITS;
        Kmu_RegBfPtr->KMU_GLB_CTRL.OP_MODE = (uint32)KMU_ZHX_UPDATE;
        Kmu_RegBfPtr->KMU_ZHX_CTRL.KEY_TYPE = (uint32)KeyType;
        Kmu_RegBfPtr->KMU_ZHX_CTRL.KEY_ID = KeyId;
        Kmu_RegWPtr->KMU_ZHX_KEY_IV_ADDR = AddrInfo.IvAddr;
        Kmu_RegWPtr->KMU_ZHX_NEW_KEY_ADDR = AddrInfo.NewKeyAddr;
        Kmu_RegWPtr->KMU_ZHX_KEY_MAC_ADDR = AddrInfo.TagAddr;
        Kmu_RegWPtr->KMU_ZHX_KEY_AAD_ADDR = (uint32)Aad;
        Kmu_RegWPtr->KMU_ZHX_KEY_LENX_ADDR = (uint32)LenX;
        /* trigger start */
        Ret = Kmu_Start();
    }
    else
    {
        Ret = COMMON_ERR;
    }
    return Ret;
}

/**
 * @brief      Get the status of KMU module
 *
 * @param[in]  none
 *
 * @return     Kmu_StatusType: KMU status.
 * @retval     KMU_IDLE: KMU is idle.
 * @retval     KMU_BUSY: KMU is busy.
 *
 */
Kmu_StatusType Kmu_GetStatus(void)
{
    const uint32         KmuStatus = (uint32)Kmu_RegBfPtr->KMU_BUSY_STATUS.BUSY;
    const Kmu_StatusType Ret = ((KmuStatus == 1U) ? KMU_BUSY : KMU_IDLE);
    return Ret;
}

/**
 * @brief      Get the status of KMU interrupt flag
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 *
 * @return     Common_IntStatusType: Whether the interrupt asserted.
 * @retval     COMMON_RESET: Not asserted.
 * @retval     COMMON_SET: Asserted.
 *
 */
Common_IntStatusType Kmu_GetIntStatus(const Kmu_IntType IntType)
{
    /* KMU interrupt bit shift array */
    const uint32 Kmu_IntBitShift[KMU_INT_NUM] = {0U, 1U};
    const uint32 IntStatus = (uint32)Kmu_RegWPtr->KMU_INTERRUPT_STATUS;
    COMMON_ASSERT((uint32)IntType <= (uint32)KMU_ECC_ERROR);
    return ((((IntStatus >> Kmu_IntBitShift[IntType]) & 1U) == 1U) ? COMMON_SET : COMMON_RESET);
}

/**
 * @brief      Clear interrupt flag
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 *
 * @return     none
 *
 */
void Kmu_ClearIntStatus(const Kmu_IntType IntType)
{
    COMMON_ASSERT((uint32)IntType <= (uint32)KMU_ECC_ERROR);
    Kmu_RegWPtr->KMU_INTERRUPT_CLEAR = Kmu_IntMaskTable[IntType];
}

/**
 * @brief      Interrupt mask set
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 * @param[in]  IntMask: Interrupt mask type:
 *                      - COMMON_UNMASK: Unmask.
 *                      - COMMON_MASK: Mask.
 *
 * @return     none
 *
 */
void Kmu_SetIntMask(const Kmu_IntType IntType, const Common_IntMaskType IntMask)
{
    const uint32 IntStatus = Kmu_RegWPtr->KMU_INTERRUPT_ENABLE;
    COMMON_ASSERT((uint32)IntType <= (uint32)KMU_ECC_ERROR);
    if (COMMON_UNMASK == IntMask)
    {
        Kmu_RegWPtr->KMU_INTERRUPT_ENABLE = IntStatus | Kmu_IntMaskTable[IntType];
    }
    else
    {
        Kmu_RegWPtr->KMU_INTERRUPT_ENABLE = IntStatus & (~Kmu_IntMaskTable[IntType]);
    }
}

/**
 * @brief      KMU install callback function
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 * @param[in]  CallbackFuncPtr: Point to the callback function.
 *
 * @return     none
 *
 */
void Kmu_InstallCallBackFunc(const Kmu_IntType IntType, Isr_CbFuncType *const CallbackFuncPtr)
{
    COMMON_ASSERT((uint32)IntType <= (uint32)KMU_ECC_ERROR);
    Kmu_IsrCb[IntType] = CallbackFuncPtr;
}

/**
 * @brief      Get KMU sector status
 *
 * @param[in]  SecStatusType: One specific sector status or all sectors status.
 *
 * @return     uint32: Sector status.
 *             when input type is not KMU_ALL_SEC_STATUS
 *             - 0: Chosen sector related flag not set.
 *             - 1: Chosen sector related flag set.
 *             when input type is KMU_ALL_SEC_STATUS
 *             - All sectors related flag status.
 *
 */
uint32 Kmu_GetSecStatus(const Kmu_SecStatusType SecStatusType)
{
    uint32       Ret;
    const uint32 SecStatus = (uint32)Kmu_RegWPtr->KMU_SECTOR_STATUS;
    if (KMU_ALL_SEC_STATUS > SecStatusType)
    {
        Ret = (((SecStatus & (uint32)SecStatusType) == 0U) ? 0U : 1U);
    }
    else
    {
        Ret = SecStatus & (uint32)KMU_ALL_SEC_STATUS;
    }
    return Ret;
}

/**
 * @brief      Get KMU error status
 *
 * @param[in]  ErrType: One specific error status or all errors status.
 *
 * @return     uint32: Errors status.
 *             when input type is not KMU_ALL_ERR
 *             - 0: Current error not emerged.
 *             - 1: Current error emerged.
 *             when input type is KMU_ALL_ERR
 *             - All related error flag status.
 *
 */
uint32 Kmu_GetErrStatus(const Kmu_ErrorType ErrType)
{
    uint32       Ret;
    const uint32 ErrStatus = (uint32)Kmu_RegWPtr->KMU_ERROR_STATUS;
    if (KMU_ALL_ERR > ErrType)
    {
        Ret = (((ErrStatus & (uint32)ErrType) == 0U) ? 0U : 1U);
    }
    else
    {
        Ret = ErrStatus & (uint32)KMU_ALL_ERR;
    }
    return Ret;
}

/** @} end of group Kmu_Public_FunctionDefinition */

/** @} end of group KMU */

/** @} end of group Z20K148MS_Peripheral_Driver */
