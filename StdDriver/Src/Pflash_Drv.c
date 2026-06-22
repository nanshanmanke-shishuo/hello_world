/**************************************************************************************************/
/**
 * @file      : Pflash_Drv.c
 * @brief     : PFLASH module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Pflash_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PFLASH
 *  @{
 */

/** @defgroup Pflash_Private_MacroDefinition
 *  @{
 */
/* Flash size */
#define FLASH_PHRASE_SIZE ((uint32)16U)
#define FLASH_SECTOR_SIZE ((uint32)0x2000U)

/* Flash address */
#define FLASH_PROTECT0_ADDR    ((uint32)0x02202000U)
#define FLASH_PROTECT1_ADDR    ((uint32)0x02202010U)
#define FLASH_PROTECT_KEY_ADDR ((uint32)0x02202020U)
#define FLASH_OTP_CODE_ADDR    ((uint32)0x02204000U)
#define FLASH_OTP0_CTRL_ADDR   ((uint32)0x02204010U)
#define FLASH_OTP1_CTRL_ADDR   ((uint32)0x02204020U)
#define FLASH0_ABS0_ADDR       ((uint32)0x02000000U)
#define FLASH0_ABS1_ADDR       ((uint32)0x02000010U)
#define FLASH0_ABS2_ADDR       ((uint32)0x02001FF0U)
#define FLASH1_ABS0_ADDR       ((uint32)0x02008000U)
#define FLASH1_ABS1_ADDR       ((uint32)0x02008010U)
#define FLASH1_ABS2_ADDR       ((uint32)0x02009FF0U)
#define FLASH_ADDR_ALIGNED     ((uint32)4U)

/* Flash num & length */
#define FLASH_INT_NUM      ((uint32)4U)
#define FLASH_RWSC_MAX_VAL ((uint32)15U)

/* flash mask/shift/length/max value */
#define FLASH_8BIT_IN_32BIT_LENGTH ((uint8)4U)
#define FLASH_8BIT_MAX_VAL         ((uint8)0xFFU)
#define FLASH_32_BYTE_SIZE         ((uint32)32U)

/* Flash index define*/
#define FLASH_IDX_0  ((uint32)0U)
#define FLASH_IDX_1  ((uint32)1U)
#define FLASH_IDX_2  ((uint32)2U)
#define FLASH_IDX_3  ((uint32)3U)
#define FLASH_IDX_4  ((uint32)4U)
#define FLASH_IDX_5  ((uint32)5U)
#define FLASH_IDX_6  ((uint32)6U)
#define FLASH_IDX_7  ((uint32)7U)
#define FLASH_IDX_8  ((uint32)8U)
#define FLASH_IDX_9  ((uint32)9U)
#define FLASH_IDX_10 ((uint32)10U)
#define FLASH_IDX_11 ((uint32)11U)
#define FLASH_IDX_12 ((uint32)12U)
#define FLASH_IDX_13 ((uint32)13U)
#define FLASH_IDX_14 ((uint32)14U)
#define FLASH_IDX_15 ((uint32)15U)
#define FLASH_IDX_16 ((uint32)16U)

/* Flash code & key */
#define FLASH_UNLOCK_KEY            ((uint32)0x5C000000U)
#define FLASH_OTP_CODE              ((uint32)0xC0DEC0DEU)
#define FLASH_OTP_ENABLE_CODE_0     ((uint8)0xDEU)
#define FLASH_OTP_ENABLE_CODE_1     ((uint8)0xC0U)
#define FLASH_32BIT_MAX_VALUE       (0xFFFFFFFFU)
#define FLASH_ABS_VERION_VALID_CODE ((uint8)0x5AU)

/* Flash Mask */
#define FLASH_FAIL_MSK     ((uint32)0x00000001U)
#define FLASH_CMDABT_MSK   ((uint32)0x00000004U)
#define FLASH_ACCERR_MSK   ((uint32)0x00000020U)
#define FLASH_PREABT_MSK   ((uint32)0x00000040U)
#define FLASH_CMD_ERR_MASK ((uint32)FLASH_CMDABT_MSK | (uint32)FLASH_ACCERR_MSK)
#define FLASH_ALL_CMD_ERR_MASK                                                                     \
    ((uint32)FLASH_CMDABT_MSK | (uint32)FLASH_ACCERR_MSK | (uint32)FLASH_FAIL_MSK)
#define FLASH_PRECLEAR_ERR_MASK                                                                    \
    ((uint32)FLASH_ACCERR_MSK | (uint32)FLASH_CMDABT_MSK | (uint32)FLASH_PREABT_MSK)

#define FLASH_INT_CCIF_MASK  ((uint32)0x00000080U)
#define FLASH_INT_DFDIF_MASK ((uint32)0x00010000U)
#define FLASH_INT_SFDIF_MASK ((uint32)0x00020000U)
#define FLASH_INT_ALL_MASK   (FLASH_INT_CCIF_MASK | FLASH_INT_DFDIF_MASK | FLASH_INT_SFDIF_MASK)
#define FLASH_ECC_MASK       (FLASH_INT_DFDIF_MASK | FLASH_INT_SFDIF_MASK)
#define FLASH_ADDR_MASK      ((uint32)0xFFFFFFF0U)
/** @} end of group Pflash_Private_MacroDefinition */

/** @defgroup Pflash_Private_TypeDefinition
 *  @{
 */
/**
 *  @brief PFLASH command type definition
 */
typedef enum
{
    PFLASH_CMD_RD1ALL = 0x00U,  /*!< Verify that all flash and IFR space is
                                   erased*/
    PFLASH_CMD_RD1BLK = 0x01U,  /*!< Verify that a flash block is erased */
    PFLASH_CMD_RD1SCR = 0x02U,  /*!< Verify that a flash sector is erased */
    PFLASH_CMD_RD1PG = 0x03U,   /*!< Verify that a flash page is erased */
    PFLASH_CMD_RD1PHR = 0x04U,  /*!< Verify that a flash phrase is erased */
    PFLASH_CMD_RDMISR = 0x05U,  /*!< Generate MISR signature for range of flash
                                    pages */
    PFLASH_CMD_RD1ISCR = 0x12U, /*!< Verify that an IFR sector is erased */
    PFLASH_CMD_RD1IPG = 0x13U,  /*!< Verify that an IFR page is erased */
    PFLASH_CMD_RD1IPHR = 0x14U, /*!< Verify that an IFR phrase is erased */
    PFLASH_CMD_RDIMISR = 0x15U, /*!< Generate MISR signature for range of IFR
                                    pages */
    PFLASH_CMD_PGMPHR = 0x24U,  /*!< Program data to a flash or IFR phrase */
    PFLASH_CMD_ERSALL = 0x40U,  /*!< Erase all flash and IFR space */
    PFLASH_CMD_ERSSCR = 0x42U   /*!< Erase a flash sector */
} Pflash_CmdType;

/** @} end of group Pflash_Private_TypeDefinition */

/** @defgroup Pflash_Global_VariableDefinition
 *  @{
 */

/** @} end of group Pflash_Global_VariableDefinition */

/** @defgroup Pflash_Private_VariableDefinition
 *  @{
 */
static Reg_Pflash_BfType *const Pflash_RegBfPtr = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;
static Reg_Pflash_WType *const  Pflash_RegWPtr = (Reg_Pflash_WType *)PFLASH_BASE_ADDR;

/**
 *  @brief Flash ISR callback function array
 */
static Isr_CbFuncType *PFlash_IsrCbFunc[PFLASH_INT_ALL] = {NULL_PTR, NULL_PTR, NULL_PTR};

/**
 *  @brief Flash interrupt mask array
 */
static const uint32 PFlash_InterruptMaskTable[FLASH_INT_NUM] = {
    FLASH_INT_CCIF_MASK,  /* FLASH_INT_CCIF */
    FLASH_INT_DFDIF_MASK, /* FLASH_INT_DFDIF */
    FLASH_INT_SFDIF_MASK, /* FLASH_INT_SFDIF */
    FLASH_INT_ALL_MASK    /* FLASH_INT_ALL */
};

/** @} end of group Pflash_Private_VariableDefinition */

/** @defgroup Pflash_Private_FunctionDeclaration
 *  @{
 */
void Pflash_CmdComplete_DriverIrqHandler(void);
void Pflash_Ecc_DriverIrqHandler(void);

#if (FLASH_CMD_FUNC_IN_RAM == 1U)

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_WaitCmdComplete(const Pflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_WaitEraseAllComplete(const Pflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_ExecuteCommand(const Pflash_CmdType Cmd, 
                                                            const Pflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_ExecuteVerifyCommand(const Pflash_CmdType Cmd,
                                                            const Pflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_ExecuteCommandInt(const Pflash_CmdType Cmd)
END_FUNCTION_DECLARATION_RAMSECTION

#else
static Common_ResultStatusType Flash_WaitCmdComplete(const Pflash_CbType CallBack);
static Common_ResultStatusType Flash_WaitEraseAllComplete(const Pflash_CbType CallBack);
static Common_ResultStatusType Flash_ExecuteCommand(const Pflash_CmdType Cmd,
                                                    const Pflash_CbType  CallBack);
static Common_ResultStatusType Flash_ExecuteVerifyCommand(const Pflash_CmdType Cmd,
                                                          const Pflash_CbType  CallBack);
static Common_ResultStatusType Flash_ExecuteCommandInt(const Pflash_CmdType Cmd);
#endif

#if (1 == PFLASH_PROGRAM_VERIFICATION_ENABLED)
static Common_ResultStatusType Flash_Compare(const uint32 SrcAddr, const uint8 *const CompareBuff,
                                             const uint32 Length);
#endif

#if (1 == PFLASH_ERASE_VERIFICATION_ENABLED)
static Common_ResultStatusType Flash_SectorBlankCheck(const uint32 SrcAddr);
#endif

static Common_FlagStatusType Flash_UnlockEccInjectReg(void);
static void                  Flash_LockEccInjectReg(const Common_FlagStatusType RegLockFlag);
/** @} end of group Pflash_Private_FunctionDeclaration */

/** @defgroup Pflash_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief      Waiting for completion of flash erase all command.
 *
 * @param[in]  CallBack: It points to the callback function that will be called while waiting for
 *                       completing the command. If no callback function is needed, please set
 *                       this parameter to NULL_PTR.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
static Common_ResultStatusType Flash_WaitCmdComplete(const Pflash_CbType CallBack)
{
    volatile uint32                LocalCnt     = 0U;
    Common_ResultStatusType        Stat         = COMMON_ERR;
    const Reg_Pflash_BfType *const PflashRegPtr = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;

    while (LocalCnt < FLASH_TIMEOUT_WAIT_CNT)
    {
        if ((uint32)(PflashRegPtr->PFLASH_FSTAT.CCIF) != 0U)
        {
            Stat = COMMON_SUCC;
            break;
        }
        else
        {
            if (CallBack != NULL_PTR)
            {
                DISABLE_CHECK_RAMSECTION_FUNCTION_CALL
                CallBack();
                ENABLE_CHECK_RAMSECTION_FUNCTION_CALL
            }
            else
            {
                /* Do nothing */
            }
        }
        LocalCnt++;
    }
    return Stat;
}

/**
 * @brief      Waiting for completion of flash erase all command.
 *
 * @param[in]  CallBack: It points to the callback function that will be called while waiting for
 *                       completing the command. If no callback function is needed, please set
 *                       this parameter to NULL_PTR.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
static Common_ResultStatusType Flash_WaitEraseAllComplete(const Pflash_CbType CallBack)
{
    volatile uint32                LocalCnt     = 0U;
    Common_ResultStatusType        Stat         = COMMON_ERR;
    const Reg_Pflash_BfType *const PflashRegPtr = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;

    while (LocalCnt < FLASH_TIMEOUT_WAIT_CNT_ERASE_ALL)
    {
        if ((uint32)(PflashRegPtr->PFLASH_FSTAT.CCIF) != 0U)
        {
            Stat = COMMON_SUCC;
            break;
        }
        else
        {
            LocalCnt++;

            if (CallBack != NULL_PTR)
            {
                DISABLE_CHECK_RAMSECTION_FUNCTION_CALL
                CallBack();
                ENABLE_CHECK_RAMSECTION_FUNCTION_CALL
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    return Stat;
}

/**
 * @brief      Execute command and wait for the completion.
 *
 * @param[in]  Cmd: The command to be executed.
 * @param[in]  CallBack: It points to the callback function that will be called while waiting for
                         completing the command.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash command execution is ongoing.
 *
 */
static Common_ResultStatusType Flash_ExecuteCommand(const Pflash_CmdType Cmd,
                                                    const Pflash_CbType  CallBack)
{
    Common_ResultStatusType  Stat;
    Reg_Pflash_BfType *const PflashRegPtr  = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;
    Reg_Pflash_WType  *const PflashRegWPtr = (Reg_Pflash_WType *)PFLASH_BASE_ADDR;
    if (0U == (uint32)(PflashRegPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        /* disable command complete interrupt */
        PflashRegPtr->PFLASH_FCNFG.CCIE = 0U;
        PflashRegPtr->PFLASH_FCMD.CMDCODE = (uint32)Cmd;

        PflashRegPtr->PFLASH_FCTRL.ABTREQ = 0U;

        /* clear ACCERR, CMDABT, PREABT if any is set */
        PflashRegWPtr->PFLASH_FSTAT = FLASH_PRECLEAR_ERR_MASK;

        /* clear CCIF to start Cmd */
        PflashRegWPtr->PFLASH_FSTAT = FLASH_INT_CCIF_MASK;

        if (PFLASH_CMD_ERSALL == Cmd)
        {
            Stat = Flash_WaitEraseAllComplete(CallBack);
        }
        else
        {
            Stat = Flash_WaitCmdComplete(CallBack);
        }

        if ((PflashRegWPtr->PFLASH_FSTAT & FLASH_CMD_ERR_MASK) != 0U)
        {
            Stat = COMMON_ERR;
        }
        else
        {
            /* Do nothing */
        }
    }

    return Stat;
}

/**
 * @brief      Execute verify and erase all command and wait for the completion.
 *
 * @param[in]  Cmd: The command to be executed.
 * @param[in]  CallBack: It points to the callback function that will be called while waiting for
                         completing the command.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash command execution is ongoing.
 *
 */
static Common_ResultStatusType Flash_ExecuteVerifyCommand(const Pflash_CmdType Cmd,
                                                          const Pflash_CbType  CallBack)
{
    Common_ResultStatusType  Stat;
    Reg_Pflash_BfType *const FlashRegPtr  = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;
    Reg_Pflash_WType  *const FlashRegWPtr = (Reg_Pflash_WType *)PFLASH_BASE_ADDR;

    if (0U == (uint32)(FlashRegPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        /* disable command complete interrupt */
        FlashRegPtr->PFLASH_FCNFG.CCIE = 0U;
        FlashRegPtr->PFLASH_FCMD.CMDCODE = (uint32)Cmd;

        FlashRegPtr->PFLASH_FCTRL.ABTREQ = 0U;

        /* clear ACCERR, CMDABT, PREABT if any is set */
        FlashRegWPtr->PFLASH_FSTAT = FLASH_PRECLEAR_ERR_MASK;

        /* clear CCIF to start Cmd */
        FlashRegWPtr->PFLASH_FSTAT = FLASH_INT_CCIF_MASK;

        if (PFLASH_CMD_ERSALL == Cmd)
        {
            Stat = Flash_WaitEraseAllComplete(CallBack);
        }
        else
        {
            Stat = Flash_WaitCmdComplete(CallBack);
        }

        if ((FlashRegWPtr->PFLASH_FSTAT & FLASH_ALL_CMD_ERR_MASK) != 0U)
        {
            Stat = COMMON_ERR;
        }
        else
        {
            /* Do nothing */
        }
    }

    return Stat;
}

/**
 * @brief      Execute command and use interrupt to inform when the command is completed.
 *
 * @param[in]  Cmd: The command to be executed.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully started.
 * @retval     COMMON_BUSY: Flash command execution is ongoing.
 *
 */
static Common_ResultStatusType Flash_ExecuteCommandInt(const Pflash_CmdType Cmd)
{
    Common_ResultStatusType  Stat;
    Reg_Pflash_BfType *const PflashRegPtr  = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;
    Reg_Pflash_WType  *const PflashRegWPtr = (Reg_Pflash_WType *)PFLASH_BASE_ADDR;
    if (0U == (uint32)(PflashRegPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        PflashRegPtr->PFLASH_FCMD.CMDCODE = (uint32)Cmd;

        PflashRegPtr->PFLASH_FCTRL.ABTREQ = 0;

        /* clear ACCERR, CMDABT, PREABT if any is set */
        PflashRegWPtr->PFLASH_FSTAT = FLASH_PRECLEAR_ERR_MASK;

        /* clear CCIF to start Cmd */
        PflashRegWPtr->PFLASH_FSTAT = FLASH_INT_CCIF_MASK;

        /* enable command complete interrupt*/
        PflashRegPtr->PFLASH_FCNFG.CCIE = 1;
        Stat = COMMON_SUCC;
    }

    return Stat;
}

#if (1 == PFLASH_PROGRAM_VERIFICATION_ENABLED)
/**
 * @brief      Compare data in Flash main array with the expected value.
 *
 * @param[in]  SrcAddr: Start address where to read in the Flash memory.
 * @param[in]  CompareBuff: Points to the start address where the expected values are stored.
 * @param[in]  Length: The length of data in byte.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: All the values are the same.
 * @retval     COMMON_ERR: Parameters invalid, or values are different.
 *
 */
static Common_ResultStatusType Flash_Compare(const uint32 SrcAddr, const uint8 *const CompareBuff,
                                             const uint32 Length)
{
    Common_ResultStatusType Stat = COMMON_SUCC;
    uint32                  LenCount;

    if ((NULL_PTR == CompareBuff) || (0U == Length))
    {
        Stat = COMMON_ERR;
    }
    else
    {
        for (LenCount = 0U; LenCount < Length; LenCount++)
        {
            if (*(volatile uint8 *)(SrcAddr + LenCount) != CompareBuff[LenCount])
            {
                Stat = COMMON_ERR;
                break;
            }
            else
            {
                /* do nothing */
            }
        }
    }
    return Stat;
}
#endif

#if (1 == PFLASH_ERASE_VERIFICATION_ENABLED)
/**
 * @brief      Check blank of a specific sector.
 *
 * @param[in]  SrcAddr: Start address of a sector where to check in the Flash memory.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: The sector is blank.
 * @retval     COMMON_ERR: Parameters invalid, or sector is not blank.
 *
 */
static Common_ResultStatusType Flash_SectorBlankCheck(const uint32 SrcAddr)
{
    Common_ResultStatusType Stat = COMMON_SUCC;
    uint32                  LenCount;

    if (0U != (SrcAddr % FLASH_SECTOR_SIZE))
    {
        Stat = COMMON_ERR;
    }
    else
    {
        for (LenCount = 0U; LenCount < FLASH_SECTOR_SIZE; LenCount += FLASH_8BIT_IN_32BIT_LENGTH)
        {
            if (*(volatile uint32 *)(SrcAddr + LenCount) != FLASH_32BIT_MAX_VALUE)
            {
                Stat = COMMON_ERR;
                break;
            }
            else
            {
                /* do nothing */
            }
        }
    }
    return Stat;
}
#endif
/**
 * @brief      Unlock PFLASH_ECC_IN_ADDR and PFLASH_ECC_IN_CTRL register.
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: Original status is unlocked.
 * @retval     COMMON_SET: Original status is locked.
 *
 */
static Common_FlagStatusType Flash_UnlockEccInjectReg(void)
{
    Common_FlagStatusType RegLockFlag = COMMON_RESET;
    if (1U == (uint32)(Pflash_RegBfPtr->PFLASH_ECC_IN_CTRL.LOCK))
    {
        /* unlock */
        Pflash_RegWPtr->PFLASH_ECC_IN_CTRL = FLASH_UNLOCK_KEY;
        RegLockFlag = COMMON_SET;
    }
    else
    {
        /* do nothing */
    }

    return RegLockFlag;
}

/**
 * @brief      Lock PFLASH_ECC_IN_ADDR and PFLASH_ECC_IN_CTRL register.
 *
 * @param[in]  RegLockFlag: Original register lock/unlock status.
 *
 * @return     None
 *
 */
static void Flash_LockEccInjectReg(const Common_FlagStatusType RegLockFlag)
{
    if (COMMON_SET == RegLockFlag)
    {
        Pflash_RegBfPtr->PFLASH_ECC_IN_CTRL.LOCK = 1U;
    }
    else
    {
        /* do nothing */
    }
}
/**
 * @brief      PFLASH command complete IRQHandler
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       This function will disable command complete interrupt.
 *             Since clearing the CCIF flag will execute a new flash command,
 *             instead of just clearing the register CCIF flag, this interrupt
 *             will be disabled to prevent Irq handler from being triggered again.
 *             User must take care of this and re-enable interrupt when executing
 *             the next command if interrupt needed.
 *
 */
void Pflash_CmdComplete_DriverIrqHandler(void)
{
    /* Since clearing the CCIF flag will execute a new flash command,
        instead of just clearing the register CCIF flag, this interrupt
        will be disabled to prevent Irq handler from being triggered again. */
    Pflash_RegBfPtr->PFLASH_FCNFG.CCIE = 0;

    if (PFlash_IsrCbFunc[PFLASH_INT_CCIF] != NULL_PTR)
    {
        PFlash_IsrCbFunc[PFLASH_INT_CCIF]();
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
 * @brief      PFLASH ECC IRQHandler
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_Ecc_DriverIrqHandler(void)
{
    uint32 Status = Pflash_RegWPtr->PFLASH_FSTAT & FLASH_ECC_MASK;

    Status &= Pflash_RegWPtr->PFLASH_FCNFG;

    /* clear int Status */
    Pflash_RegWPtr->PFLASH_FSTAT = Status;

    /* multi-bit ECC interrupt */
    if ((Status & FLASH_INT_DFDIF_MASK) != 0U)
    {
        if (PFlash_IsrCbFunc[PFLASH_INT_DFDIF] != NULL_PTR)
        {
            PFlash_IsrCbFunc[PFLASH_INT_DFDIF]();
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

    /* single-bit ECC interrupt */
    if ((Status & FLASH_INT_SFDIF_MASK) != 0U)
    {
        if (PFlash_IsrCbFunc[PFLASH_INT_SFDIF] != NULL_PTR)
        {
            PFlash_IsrCbFunc[PFLASH_INT_SFDIF]();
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
/** @} end of group Pflash_Private_FunctionDefinition */

/** @defgroup Pflash_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Configure a range of PFlash to not generate bus error when
 *             multi-bit ECC error happens.
 *
 * @param[in]  StartAddr: The start address of flash to ignore bus error. It
 *                        should be 16-byte aligned, the lowest 4 bits of
 *                        StartAddr shall always be 0.
 * @param[in]  EndAddr: The end address of flash to ignore bus error. It
 *                        should be 16-byte aligned, the lowest 4 bits of
 *                        EndAddr shall always be 0.
 *
 * @return     None
 *
 */
void Pflash_IgnoreBusErrorConfig(const uint32 StartAddr[PFLASH_IGNORE_ADDR_NUM],
                                 const uint32 EndAddr[PFLASH_IGNORE_ADDR_NUM])
{
    Pflash_RegBfPtr->PFLASH_BED_ADDR_STRT_RG0.BED_ADDR_STRT = StartAddr[0U] >> FLASH_ADDR_ALIGNED;
    Pflash_RegBfPtr->PFLASH_BED_ADDR_END_RG0.BED_ADDR_END = EndAddr[0U] >> FLASH_ADDR_ALIGNED;
    Pflash_RegBfPtr->PFLASH_BED_ADDR_STRT_RG1.BED_ADDR_STRT = StartAddr[1U] >> FLASH_ADDR_ALIGNED;
    Pflash_RegBfPtr->PFLASH_BED_ADDR_END_RG1.BED_ADDR_END = EndAddr[1U] >> FLASH_ADDR_ALIGNED;
}

/**
 * @brief      Verify all flash and IFR space are in the erased state
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyAll(const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1ALL, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1ALL);
        }
    }
    return Stat;
}

/**
 * @brief      Verify that a flash block is erased
 *
 * @param[in]  Addr: block start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyBlock(const uint32                      Addr,
                                           const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1BLK, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1BLK);
        }
    }

    return Stat;
}

/**
 * @brief      Verify that a flash sector is erased
 *
 * @param[in]  Addr: sector start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       if Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifySector(const uint32                      Addr,
                                            const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1SCR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1SCR);
        }
    }
    return Stat;
}

/**
 * @brief      Verify that a flash page is erased
 *
 * @param[in]  Addr: page start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyPage(const uint32                      Addr,
                                          const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1PG, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1PG);
        }
    }

    return Stat;
}

/**
 * @brief      Verify that a flash phrase is erased
 *
 * @param[in]  Addr: phrase start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyPhrase(const uint32                      Addr,
                                            const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;
        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1PHR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1PHR);
        }
    }

    return Stat;
}

/**
 * @brief      Generate MISR signature for flash pages
 *
 * @param[in]  StartAddr: page start address
 * @param[in]  EndAddr: Ending phrase address. It must be the last phrase in a page.
 * @param[in]  Seed: the pointer that points to the 4-word seed
 * @param[in]  Signature: the pointer that points the memory that the 128-bit
 *                        signature result that will be stored through this function.
 *                        it is only valid when Config->Act == PFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == PFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     PFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If PFLASH_CMD_ACT_INT is selected, the result
 *                     is not selected. user can get the result in the interrupt
 *                     call back function
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Pflash_PagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                  const uint32 Seed[PFLASH_FDATA_32BIT_LENGTH],
                                                  uint32 Signature[PFLASH_FDATA_32BIT_LENGTH],
                                                  const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = StartAddr;
        Pflash_RegWPtr->PFLASH_FADDR_END = EndAddr;

        Pflash_RegWPtr->PFLASH_FDATA0 = Seed[FLASH_IDX_0];
        Pflash_RegWPtr->PFLASH_FDATA1 = Seed[FLASH_IDX_1];
        Pflash_RegWPtr->PFLASH_FDATA2 = Seed[FLASH_IDX_2];
        Pflash_RegWPtr->PFLASH_FDATA3 = Seed[FLASH_IDX_3];

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RDMISR, Config->CallBack);

            if (COMMON_SUCC == Stat)
            {
                Signature[FLASH_IDX_0] = Pflash_RegWPtr->PFLASH_FDATA0;
                Signature[FLASH_IDX_1] = Pflash_RegWPtr->PFLASH_FDATA1;
                Signature[FLASH_IDX_2] = Pflash_RegWPtr->PFLASH_FDATA2;
                Signature[FLASH_IDX_3] = Pflash_RegWPtr->PFLASH_FDATA3;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RDMISR);
        }
    }

    return Stat;
}

/**
 * @brief      Verify that a flash IFR sector is erased
 *
 * @param[in]  Addr: sector start address.
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyIfrSector(const uint32                      Addr,
                                               const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1ISCR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1ISCR);
        }
    }
    return Stat;
}

/**
 * @brief      Verify that a flash IFR page is erased
 *
 * @param[in]  Addr: IFR page start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyIfrPage(const uint32                      Addr,
                                             const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1IPG, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1IPG);
        }
    }

    return Stat;
}

/**
 * @brief      Verify that a flash IFR phrase is erased
 *
 * @param[in]  Addr: IFR phrase start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Pflash_VerifyIfrPhrase(const uint32                      Addr,
                                               const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RD1IPHR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RD1IPHR);
        }
    }

    return Stat;
}

/**
 * @brief      Generate MISR signature for flash IFR pages
 *
 * @param[in]  StartAddr: page start address
 * @param[in]  EndAddr: Ending phrase address. It must be the last phrase in a page.
 * @param[in]  Seed: the pointer that points to the 4-word seed
 * @param[in]  Signature: the pointer that points the memory that the 128-bit
 *                        signature result that will be stored through this function.
 *                        it is only valid when Config->Act == PFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == PFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     PFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If PFLASH_CMD_ACT_INT is selected, the result
 *                     is not selected. user can get the result in the interrupt
 *                     call back function
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Pflash_IfrPagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                     const uint32 Seed[PFLASH_FDATA_32BIT_LENGTH],
                                                     uint32 Signature[PFLASH_FDATA_32BIT_LENGTH],
                                                     const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = StartAddr;
        Pflash_RegWPtr->PFLASH_FADDR_END = EndAddr;

        Pflash_RegWPtr->PFLASH_FDATA0 = Seed[FLASH_IDX_0];
        Pflash_RegWPtr->PFLASH_FDATA1 = Seed[FLASH_IDX_1];
        Pflash_RegWPtr->PFLASH_FDATA2 = Seed[FLASH_IDX_2];
        Pflash_RegWPtr->PFLASH_FDATA3 = Seed[FLASH_IDX_3];

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_RDIMISR, Config->CallBack);

            if (COMMON_SUCC == Stat)
            {
                Signature[FLASH_IDX_0] = Pflash_RegWPtr->PFLASH_FDATA0;
                Signature[FLASH_IDX_1] = Pflash_RegWPtr->PFLASH_FDATA1;
                Signature[FLASH_IDX_2] = Pflash_RegWPtr->PFLASH_FDATA2;
                Signature[FLASH_IDX_3] = Pflash_RegWPtr->PFLASH_FDATA3;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_RDIMISR);
        }
    }

    return Stat;
}

/**
 * @brief      Program a flash phrase
 *
 * @param[in]  FlashAddr: phrase start address to be programmed
 * @param[in]  DataPtr: points to data to be programmed into flash
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Pflash_ProgramPhrase(const uint32 FlashAddr, const uint8 *const DataPtr,
                                             const Pflash_CmdConfigType *const Config)
{
    volatile uint8 *const   FData = (volatile uint8 *)&(Pflash_RegWPtr->PFLASH_FDATA0);
    Common_ResultStatusType Stat;
    uint8                   Idx;
    COMMON_ASSERT(DataPtr != NULL_PTR);
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = FlashAddr;
        for (Idx = 0U; Idx < FLASH_PHRASE_SIZE; Idx++)
        {
            FData[Idx] = DataPtr[Idx];
        }

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteCommand(PFLASH_CMD_PGMPHR, Config->CallBack);
#if (1 == PFLASH_PROGRAM_VERIFICATION_ENABLED)
            if (Stat == COMMON_SUCC)
            {
                Stat = Flash_Compare(FlashAddr, DataPtr, FLASH_PHRASE_SIZE);
            }
            else
            {
                /* do nothing */
            }
#endif
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_PGMPHR);
        }
    }

    return Stat;
}

/**
 * @brief      Program flash memory
 *
 * @param[in] FlashAddr: start address of flash memory. It is the start address of
 *                   a phrase. This address should be aligned to 4 words(16 bytes)
 * @param[in] Len: length in byte to be programmed.
 *                 This length should be aligned to 4 words(16 bytes).
 * @param[in] DataPtr: points to the source buffer from which data is taken
 *                     for program operation.
 * @param[in] CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Pflash_Program(const uint32 FlashAddr, const uint32 Len,
                                       const uint8 *const DataPtr, const Pflash_CbType CallBack)
{
    uint32                  Cnt;
    uint32                  BufAddr;
    Common_ResultStatusType Stat;
    Pflash_CmdConfigType    Config;
    COMMON_ASSERT(DataPtr != NULL_PTR);

    Config.Act = PFLASH_CMD_ACT_WAIT;
    Config.CallBack = CallBack;

    if (((FlashAddr % FLASH_PHRASE_SIZE) != 0U) || (0U == Len) || ((Len % FLASH_PHRASE_SIZE) != 0U))
    {
        Stat = COMMON_ERR;
    }
    else
    {
        BufAddr = (uint32)DataPtr;
        for (Cnt = 0U; Cnt < Len; Cnt += FLASH_PHRASE_SIZE)
        {
            Stat = Pflash_ProgramPhrase((FlashAddr + Cnt), (uint8 *)(BufAddr + Cnt), &Config);
            if (COMMON_SUCC != Stat)
            {
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
    }

    return Stat;
}

/**
 * @brief      Erase all flash and IFR space
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Pflash_EraseAll(const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(PFLASH_CMD_ERSALL, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_ERSALL);
        }
    }
    return Stat;
}

/**
 * @brief      Erase a flash sector
 *
 * @param[in]  Addr: sector start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Pflash_EraseSector(const uint32                      Addr,
                                           const Pflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT(0U == (Addr % FLASH_SECTOR_SIZE));

    if (0U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FADDR = Addr;

        if (PFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteCommand(PFLASH_CMD_ERSSCR, Config->CallBack);
#if (1 == PFLASH_ERASE_VERIFICATION_ENABLED)
            if (Stat == COMMON_SUCC)
            {
                Stat = Flash_SectorBlankCheck(Addr);
            }
            else
            {
                /* do nothing */
            }
#endif
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(PFLASH_CMD_ERSSCR);
        }
    }
    return Stat;
}

/**
 * @brief      Config protection for flash write
 *
 * @param[in]  ProtCtrl: points to data to be programmed into flash
 * @param[in]  CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error, timeout or the address to be
 *                        programmed is not erased before.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       FLASH_PROTECT0_ADDR is at IFR0_MEM[512], SOC address 0x02202000,
 *             FLASH_PROTECT1_ADDR is at IFR0_MEM[513], SOC address 0x02202010.
 *             Before calling this function, user shall ensure that the above
 *             address, a total of 32 bytes, has been cleared already. Otherwise,
 *             this function will return with COMMON_ERR.
 *             Total 256bits above is for 2M pflash array protection control.
 *             One bit map to one sector in main array of pflash If user wants
 *             to protect the sector, just program the related bit from 1 to 0.
 *             After program, a read operation of both addresses is needed to
 *             make the protection valid.
 *             If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 */
Common_ResultStatusType Pflash_ConfigWriteProtection(const uint8 *const  ProtCtrl,
                                                     const Dflash_CbType CallBack)
{
    Common_ResultStatusType Ret;
    Dflash_CmdConfigType    Config;
    uint32                  Stat;
    volatile uint32         RdData = 0U;
    const uint8             AllErasedValue[FLASH_32_BYTE_SIZE] = {
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL};
    COMMON_ASSERT(ProtCtrl != NULL_PTR);

    Config.Act = DFLASH_CMD_ACT_WAIT;
    Config.CallBack = CallBack;

    /* check if the address to write has been erased before */
    Ret = Flash_Compare(FLASH_PROTECT0_ADDR, AllErasedValue, FLASH_32_BYTE_SIZE);
    if (COMMON_SUCC == Ret)
    {
        Stat = (uint32)Dflash_ProgramPhrase(FLASH_PROTECT0_ADDR, ProtCtrl, &Config);
        Stat +=
            (uint32)Dflash_ProgramPhrase(FLASH_PROTECT1_ADDR, &(ProtCtrl[FLASH_IDX_16]), &Config);
        if (0U == Stat)
        {
            /* Read operation */
            RdData = *(volatile uint32 *)(FLASH_PROTECT0_ADDR);
            RdData = *(volatile uint32 *)(FLASH_PROTECT1_ADDR);
            (void)RdData;
        }
        else
        {
            Ret = COMMON_ERR;
        }
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Config write protection key value
 *
 * @param[in]  Key: pointer to 16-bytes correct key value
 * @param[in]  CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             This function shall erase the sector where the FLASH_PROTECT_KEY_ADDR,
 *             SOC address 0x02202020 is located.
 *
 */
Common_ResultStatusType Pflash_ConfigWriteProtectionKeyValue(const uint8 Key[PFLASH_16_BYTE_SIZE],
                                                             const Dflash_CbType CallBack)
{
    Common_ResultStatusType Ret;
    Dflash_CmdConfigType    Config;

    Config.Act = DFLASH_CMD_ACT_WAIT;
    Config.CallBack = CallBack;

    /* erase write protect key value */
    Ret = Dflash_EraseSector(((FLASH_PROTECT_KEY_ADDR / FLASH_SECTOR_SIZE) * FLASH_SECTOR_SIZE),
                             &Config);
    if (COMMON_SUCC == Ret)
    {
        Ret = Dflash_ProgramPhrase(FLASH_PROTECT_KEY_ADDR, Key, &Config);
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Unlock write protection
 *
 * @param[in]  Key: pointer to the 128 bits key value
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 */
Common_ResultStatusType Pflash_UnlockWriteProtection(const uint32 Key[PFLASH_FDATA_32BIT_LENGTH])
{
    const Reg_Dflash_BfType *const Pflash_DflashRegBfPtr = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;
    Reg_Dflash_WType        *const Pflash_DflashRegWPtr  = (Reg_Dflash_WType *)DFLASH_BASE_ADDR;
    Common_ResultStatusType        Ret                   = COMMON_ERR;
    volatile uint32                RdData                = 0;
    uint32                         ProtValid;
    uint32                         Cnt;

    Pflash_DflashRegWPtr->DFLASH_FDATA0 = Key[FLASH_IDX_0];
    Pflash_DflashRegWPtr->DFLASH_FDATA1 = Key[FLASH_IDX_1];
    Pflash_DflashRegWPtr->DFLASH_FDATA2 = Key[FLASH_IDX_2];
    Pflash_DflashRegWPtr->DFLASH_FDATA3 = Key[FLASH_IDX_3];

    for (Cnt = 0; Cnt < PFLASH_FDATA_32BIT_LENGTH; Cnt += 1U)
    {
        RdData = *(uint32 *)(FLASH_PROTECT_KEY_ADDR + (Cnt * FLASH_ADDR_ALIGNED));
    }
    (void)RdData;

    ProtValid = (uint32)Pflash_DflashRegBfPtr->DFLASH_FSTAT.PROT_VLD;
    if (0U == ProtValid)
    {
        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Config otp protection
 *
 * @param[in]  OtpCtrl: points to 256-bit data to be programmed into flash
 * @param[in]  CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             FLASH_OTP0_CTRL_ADDR is at IFR0_MEM[1025], SOC address 0x02204010
 *             Total 128bits is to protect lower 1M flash space from
 *             0x00000000~0x000FFFFF, one bit map to one sector in main array
 *             of pflash.
 *             FLASH_OTP1_CTRL_ADDR is at IFR0_MEM[1026], SOC address 0x02204020
 *             Total 128bits is to protect higher 1M flash space from
 *             0x00100000~0x001FFFFF, one bit map to one sector in main array
 *             of pflash.
 *             If user wants to make the sector OTP(one time program), just
 *             program the related bit from 1 to 0.
 *             This function shall erase the sector where the FLASH_OTP0_CTRL_ADDR,
 *             SOC address 0x02202020 is located.
 *
 */
Common_ResultStatusType Pflash_ConfigOtpProtection(const uint8 *const  OtpCtrl,
                                                   const Dflash_CbType CallBack)
{
    Common_ResultStatusType Ret;
    Dflash_CmdConfigType    Config;
    uint32                  Stat;
    COMMON_ASSERT(OtpCtrl != NULL_PTR);

    Config.Act = DFLASH_CMD_ACT_WAIT;
    Config.CallBack = CallBack;

    /* erase otp prot ctrl setting */
    Ret = Dflash_EraseSector(((FLASH_OTP0_CTRL_ADDR / FLASH_SECTOR_SIZE) * FLASH_SECTOR_SIZE),
                             &Config);
    if (COMMON_SUCC == Ret)
    {
        Stat = (uint32)Dflash_ProgramPhrase(FLASH_OTP0_CTRL_ADDR, OtpCtrl, &Config);
        Stat +=
            (uint32)Dflash_ProgramPhrase(FLASH_OTP1_CTRL_ADDR, &(OtpCtrl[FLASH_IDX_16]), &Config);
        if (Stat != 0U)
        {
            Ret = COMMON_ERR;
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
 * @brief      Enable otp protection
 *
 * @param[in]  Config: config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error, timeout or the address to be
 *                        programmed is not erased before.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       FLASH_OTP_CODE_ADDR is at IFR0_MEM[1024], SOC address 0x02204000
 *             Before calling this function, user shall ensure that the above
 *             address, a total of 16 bytes, has been cleared already. Otherwise,
 *             this function will return with COMMON_ERR.
 *             When program with 0xC0DEC0DE, the OTP control bit will be valid.
 *             After 0xC0DEC0DE is programmed, the IFR0 sector2(stores pflash
 *             OTP control bits)is written protect, program or erase this sector
 *             will lead to an access error.
 *             if Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *
 */
Common_ResultStatusType Pflash_EnableOtpProtection(const Dflash_CmdConfigType *const Config)
{
    const uint8             Code[FLASH_PHRASE_SIZE] = {
        FLASH_OTP_ENABLE_CODE_0, FLASH_OTP_ENABLE_CODE_1, FLASH_OTP_ENABLE_CODE_0,
        FLASH_OTP_ENABLE_CODE_1, FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,      FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL};

    Common_ResultStatusType Stat;
    uint32                  RdData;
    COMMON_ASSERT(Config != NULL_PTR);

    RdData = *((uint32 *)(FLASH_OTP_CODE_ADDR));
    if (FLASH_OTP_CODE == RdData)
    {
        Stat = COMMON_SUCC;
    }
    else if (RdData != FLASH_32BIT_MAX_VALUE)
    {
        Stat = COMMON_ERR;
    }
    else
    {
        Stat = Dflash_ProgramPhrase(FLASH_OTP_CODE_ADDR, Code, Config);
    }

    return Stat;
}

/**
 * @brief      Set wait state. If the system clock frequency is higher than
 *             flash clock, some wait-states are required to be added to wait
 *             for flash data ready.
 *
 * @param[in]  Cycle: number of additional wait-state is added.
 *
 * @return     None
 *
 * @note       The range of Cycle is 0-15.
 *
 */
void Pflash_SetWaitState(const uint8 Cycle)
{
    COMMON_ASSERT((Cycle) <= ((uint8)FLASH_RWSC_MAX_VAL));
    Pflash_RegBfPtr->PFLASH_FCTRL.RWSC = Cycle;
}

/**
 * @brief      Get PFLASH single-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Pflash_GetSingleBitEccState(Pflash_EccStateType *const State)
{
    COMMON_ASSERT(State != NULL_PTR);
    State->EccFlag =
        (0U == (uint32)(Pflash_RegBfPtr->PFLASH_SBE_STATE.SBE_FLAG)) ? COMMON_RESET : COMMON_SET;
    State->Overrun =
        (0U == (uint32)(Pflash_RegBfPtr->PFLASH_SBE_STATE.SBE_OVERRUN)) ? COMMON_RESET : COMMON_SET;
    if (COMMON_SET == State->EccFlag)
    {
        State->Addr = (Pflash_RegWPtr->PFLASH_SBE_STATE) & FLASH_ADDR_MASK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Get PFLASH multi-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Pflash_GetMultiBitEccState(Pflash_EccStateType *const State)
{
    COMMON_ASSERT(State != NULL_PTR);
    State->EccFlag =
        (0U == (uint32)(Pflash_RegBfPtr->PFLASH_MBE_STATE.MBE_FLAG)) ? COMMON_RESET : COMMON_SET;
    State->Overrun =
        (0U == (uint32)(Pflash_RegBfPtr->PFLASH_MBE_STATE.MBE_OVERRUN)) ? COMMON_RESET : COMMON_SET;
    if (COMMON_SET == State->EccFlag)
    {
        State->Addr = (Pflash_RegWPtr->PFLASH_MBE_STATE) & FLASH_ADDR_MASK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Clear PFLASH single-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_ClearSingleBitEccState(void)
{
    Pflash_RegBfPtr->PFLASH_SBE_STATE.SBE_FLAG = 1U;
}

/**
 * @brief      Clear PFLASH multi-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_ClearMultiBitEccState(void)
{
    Pflash_RegBfPtr->PFLASH_MBE_STATE.MBE_FLAG = 1U;
}

/**
 * @brief      Inject ECC error into PFLASH
 *
 * @param[in]  Addr: the address at which Ecc will be injected. It should be
 *                   16-byte aligned.
 * @param[in]  EccBits: It indicates which bits in 9-bit Ecc part will be
 *                      injected error. Only bit 0-9 in EccBits is
 *                      valid. If one bit is 0, no error is injected into this
 *                      bit; if one bit is 1, this bit will be inverted on
 *                      reading.
 * @param[in]  DataBits: It indicates which bits in 128-bit data part will be
 *                       injected error. If one bit is 0, no error is injected
 *                       into this bit; if one bit is 1, this bit will be
 *                       inverted on reading. It points to an array with
 *                       4 elements, each element is 32-bit.
 *                       DataBits[0] : data bit 0 - data bit31
 *                       DataBits[1] : data bit 32 - data bit63
 *                       DataBits[2] : data bit 64 - data bit95
 *                       DataBits[3] : data bit 96 - data bit127
 *
 * @return     None
 *
 */
void Pflash_InjectEcc(const uint32 Addr, const uint32 EccBits,
                      const uint32 DataBits[PFLASH_FDATA_32BIT_LENGTH])
{
    Common_FlagStatusType RegLockStat;
    RegLockStat = Flash_UnlockEccInjectReg();

    Pflash_RegWPtr->PFLASH_FDATA0 = DataBits[FLASH_IDX_0];
    Pflash_RegWPtr->PFLASH_FDATA1 = DataBits[FLASH_IDX_1];
    Pflash_RegWPtr->PFLASH_FDATA2 = DataBits[FLASH_IDX_2];
    Pflash_RegWPtr->PFLASH_FDATA3 = DataBits[FLASH_IDX_3];
    Pflash_RegBfPtr->PFLASH_ECC_IN_CTRL.ECC_9BIT = EccBits;
    Pflash_RegBfPtr->PFLASH_ECC_IN_ADDR.ECC_IN_ADDR = Addr >> FLASH_ADDR_ALIGNED;
    Pflash_RegBfPtr->PFLASH_ECC_IN_CTRL.ECC_IN_EN = 1U;

    Flash_LockEccInjectReg(RegLockStat);
}

/**
 * @brief      Disable ECC error injection into PFLASH
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_DisableEccInjection(void)
{
    Common_FlagStatusType RegLockStat;
    RegLockStat = Flash_UnlockEccInjectReg();

    Pflash_RegBfPtr->PFLASH_ECC_IN_CTRL.ECC_IN_EN = 0U;

    Flash_LockEccInjectReg(RegLockStat);
}

/**
 * @brief      Get PFLASH controller status
 *
 * @param[in]  Stat: the status to be get
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: The status is not set.
 * @retval     COMMON_SET: The status is set.
 *
 */
Common_FlagStatusType Pflash_GetStatus(const Pflash_StatusType Stat)
{
    const Common_FlagStatusType Status =
        (0U == (uint32)((Pflash_RegWPtr->PFLASH_FSTAT) & (1UL << (uint32)Stat))) ? COMMON_RESET
                                                                                 : COMMON_SET;

    return Status;
}

/**
 * @brief      Request to abort a command write sequence
 *
 * @param[in]  None
 *
 * @return     Flash_AbortResultType
 * @retval     PFLASH_ABORT_OK: Abort flash command succeeded.
 * @retval     PFLASH_ABORT_FINISHED: Abort failed, but flash command has been finished.
 * @retval     PFLASH_ABORT_TIMEOUT: Abort flash command timeout.
 *
 */
Pflash_AbortResultType Pflash_AbortCommand(void)
{
    volatile uint32        LocalCnt = 0U;
    uint32                 CcifFlag;
    uint32                 CmdabtFlag;
    Pflash_AbortResultType Stat;

    /* No flash command is being executed */
    if (1U == (uint32)(Pflash_RegBfPtr->PFLASH_FSTAT.CCIF))
    {
        Stat = PFLASH_ABORT_FINISHED;
    }
    else
    {
        /* Abort executing flash command */
        Pflash_RegBfPtr->PFLASH_FCTRL.ABTREQ = 1U;
        Stat = PFLASH_ABORT_TIMEOUT;
        while (LocalCnt < FLASH_TIMEOUT_ABORT_WAIT_CNT)
        {
            CcifFlag = Pflash_RegBfPtr->PFLASH_FSTAT.CCIF;
            CmdabtFlag = Pflash_RegBfPtr->PFLASH_FSTAT.CMDABT;

            if ((1U == CcifFlag) && (1U == CmdabtFlag))
            {
                /* clear CMDABT flag */
                Pflash_RegWPtr->PFLASH_FSTAT = FLASH_CMDABT_MSK;
                Stat = PFLASH_ABORT_OK;
                LocalCnt = FLASH_TIMEOUT_ABORT_WAIT_CNT + 1U;
            }
            else if (1U == CcifFlag)
            {
                /* abort failed, but flash command has been finished */
                Stat = PFLASH_ABORT_FINISHED;
                break;
            }
            else
            {
                LocalCnt++;
            }
        }
    }
    return Stat;
}

/**
 * @brief      Write version value to 0x02000000~0x02007FFF
 *
 * @param[in]  OtpCtrl: points to data to be programmed into flash
 * @param[in]  CallBack: the callBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             The hardware will read out all the version data in pflash0 and
 *             pflash1(three AB switch address),and do tree vote check to get
 *             the final ABS version information. After that, the result of the
 *             version compare between pflash0 and pflash1 will decide which
 *             flash maps to the active bank: 0x0000_0000~0x000F_FFFF.
 *
 */
Common_ResultStatusType Pflash_WriteLowerVersionValue(const uint8 *const  OtpCtrl,
                                                      const Pflash_CbType CallBack)
{
    Common_ResultStatusType Ret;
    uint8                   Data[FLASH_PHRASE_SIZE];
    uint32                  Stat;
    Pflash_CmdConfigType    Config;
    COMMON_ASSERT(OtpCtrl != NULL_PTR);

    Config.Act = PFLASH_CMD_ACT_WAIT;
    Config.CallBack = CallBack;

    /* erase pflash0 ifr sector0  */
    Ret = Pflash_EraseSector(FLASH0_ABS0_ADDR, &Config);
    if (COMMON_SUCC == Ret)
    {
        Data[FLASH_IDX_0] = OtpCtrl[FLASH_IDX_0];
        Data[FLASH_IDX_1] = OtpCtrl[FLASH_IDX_1];
        Data[FLASH_IDX_2] = OtpCtrl[FLASH_IDX_2];
        Data[FLASH_IDX_3] = OtpCtrl[FLASH_IDX_3];
        Data[FLASH_IDX_4] = OtpCtrl[FLASH_IDX_4];
        Data[FLASH_IDX_5] = OtpCtrl[FLASH_IDX_5];
        Data[FLASH_IDX_6] = OtpCtrl[FLASH_IDX_6];
        Data[FLASH_IDX_7] = OtpCtrl[FLASH_IDX_7];
        Data[FLASH_IDX_8] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_9] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_10] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_11] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_12] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_13] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_14] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_15] = FLASH_ABS_VERION_VALID_CODE;

        Stat = (uint32)Pflash_ProgramPhrase(FLASH0_ABS0_ADDR, Data, &Config);
        Stat += (uint32)Pflash_ProgramPhrase(FLASH0_ABS1_ADDR, Data, &Config);
        Stat += (uint32)Pflash_ProgramPhrase(FLASH0_ABS2_ADDR, Data, &Config);
        if (Stat != 0U)
        {
            Ret = COMMON_ERR;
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
 * @brief      Write version value to 0x02008000~0x0200FFFF
 *
 * @param[in]  OtpCtrl: points to data to be programmed into flash
 * @param[in]  CallBack: the callBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             The hardware will read out all the version data in pflash0 and
 *             pflash1(three AB switch address),and do tree vote check to get
 *             the final ABS version information. After that, the result of the
 *             version compare between pflash0 and pflash1 will decide which
 *             flash maps to the active bank: 0x0000_0000~0x000F_FFFF.
 */
Common_ResultStatusType Pflash_WriteUpperVersionValue(const uint8 *const  OtpCtrl,
                                                      const Pflash_CbType CallBack)
{
    Common_ResultStatusType Ret;
    uint8                   Data[FLASH_PHRASE_SIZE];
    uint32                  Stat;
    Pflash_CmdConfigType    Config;
    COMMON_ASSERT(OtpCtrl != NULL_PTR);

    Config.Act = PFLASH_CMD_ACT_WAIT;
    Config.CallBack = CallBack;

    /* erase pflash1 ifr sector0  */
    Ret = Pflash_EraseSector(FLASH1_ABS0_ADDR, &Config);
    if (COMMON_SUCC == Ret)
    {
        Data[FLASH_IDX_0] = OtpCtrl[FLASH_IDX_0];
        Data[FLASH_IDX_1] = OtpCtrl[FLASH_IDX_1];
        Data[FLASH_IDX_2] = OtpCtrl[FLASH_IDX_2];
        Data[FLASH_IDX_3] = OtpCtrl[FLASH_IDX_3];
        Data[FLASH_IDX_4] = OtpCtrl[FLASH_IDX_4];
        Data[FLASH_IDX_5] = OtpCtrl[FLASH_IDX_5];
        Data[FLASH_IDX_6] = OtpCtrl[FLASH_IDX_6];
        Data[FLASH_IDX_7] = OtpCtrl[FLASH_IDX_7];
        Data[FLASH_IDX_8] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_9] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_10] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_11] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_12] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_13] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_14] = FLASH_ABS_VERION_VALID_CODE;
        Data[FLASH_IDX_15] = FLASH_ABS_VERION_VALID_CODE;

        Stat = (uint32)Pflash_ProgramPhrase(FLASH1_ABS0_ADDR, Data, &Config);
        Stat += (uint32)Pflash_ProgramPhrase(FLASH1_ABS1_ADDR, Data, &Config);
        Stat += (uint32)Pflash_ProgramPhrase(FLASH1_ABS2_ADDR, Data, &Config);
        if (Stat != 0U)
        {
            Ret = COMMON_ERR;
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
 * @brief      Get active bank indicator status
 *
 * @param[in]  None
 *
 * @return     Pflash_FlashType
 * @retval     PFLASH_0: pflash0 map to 0x0000_0000-0x000F_FFFF
 *                        pflash1 map to 0x0010_0000-0x001F_FFFF
 * @retval     PFLASH_1: pflash1 map to 0x0000_0000-0x000F_FFFF
 *                        pflash0 map to 0x0010_0000-0x001F_FFFF
 *
 * @note       This function will get the status of which bank is active bank
 *             when AB switch is used.
 *
 */
Pflash_FlashType Pflash_GetActBankStatus(void)
{
    uint32           Status;
    Pflash_FlashType Ret = PFLASH_0;

    Status = Pflash_RegBfPtr->PFLASH_FSTAT.ACT_BANK;
    if (0U == Status)
    {
        Ret = PFLASH_0;
    }
    else if (1U == Status)
    {
        Ret = PFLASH_1;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Get AB switch compare error status
 *
 * @param[in]  None
 *
 * @return     Pflash_AbsErrType:P-flash AB switch compare error type
 * @retval     PFLASH_ABS_OK: AB switch logic is ok
 * @retval     PFLASH_ABS_ERR: AB switch logic has error
 *
 * @note       This function will get the AB switch compare error when AB
 *             switch enable.
 *
 */
Pflash_AbsErrType Pflash_GetAbsErrStatus(void)
{
    uint32            Status;
    Pflash_AbsErrType Ret = PFLASH_ABS_OK;

    Status = Pflash_RegBfPtr->PFLASH_FSTAT.ABSERR;
    if (0U == Status)
    {
        Ret = PFLASH_ABS_OK;
    }
    else if (1U == Status)
    {
        Ret = PFLASH_ABS_ERR;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Mask/Unmask interrupt
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  IntMask: interrupt mask control
 *
 * @return     None
 *
 */
void Pflash_SetIntMask(const Pflash_IntType IntType, const Common_IntMaskType IntMask)
{
    if (COMMON_UNMASK == IntMask)
    {
        Pflash_RegWPtr->PFLASH_FCNFG |= PFlash_InterruptMaskTable[IntType];
    }
    else
    {
        Pflash_RegWPtr->PFLASH_FCNFG &= ~PFlash_InterruptMaskTable[IntType];
    }
}

/**
 * @brief      Clear interrupt flag
 *
 * @param[in]  IntType: select interrupt type
 *
 * @return     None
 *
 * @note       This function will disable command complete interrupt
 *             if user wants to clear the CCIF interrupt flag.
 *             Since clearing the CCIF flag will execute a new flash command,
 *             instead of just clearing the register CCIF flag, this interrupt
 *             will be disabled to prevent Irq handler from being triggered again.
 *             User must take care of this and re-enable interrupt when executing
 *             the next command if interrupt needed.
 *
 */
void Pflash_ClearIntFlag(const Pflash_IntType IntType)
{
    switch (IntType)
    {
        case PFLASH_INT_CCIF:
            /* Since clearing the CCIF flag will execute a new flash command,
            instead of just clearing the register CCIF flag, this interrupt
            will be disabled to prevent Irq handler from being triggered again. */
            Pflash_RegBfPtr->PFLASH_FCNFG.CCIE = 0;
            break;

        case PFLASH_INT_DFDIF:
        case PFLASH_INT_SFDIF:
            Pflash_RegWPtr->PFLASH_FSTAT = PFlash_InterruptMaskTable[IntType];
            break;

        case PFLASH_INT_ALL:
            Pflash_RegWPtr->PFLASH_FSTAT = FLASH_ECC_MASK;
            /* Since clearing the CCIF flag will execute a new flash command,
            instead of just clearing the register CCIF flag, this interrupt
            will be disabled to prevent Irq handler from being triggered again. */
            Pflash_RegBfPtr->PFLASH_FCNFG.CCIE = 0;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief      Install PFLASH callback function
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     None
 *
 * @note       The parameter IntType should not be passed with PFLASH_INT_ALL.
 *
 */
void Pflash_InstallCallBackFunc(const Pflash_IntType IntType, Isr_CbFuncType *const CbFun)
{
    if (IntType < PFLASH_INT_ALL)
    {
        PFlash_IsrCbFunc[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      PFlash initialize
 *
 * @param[in]  None
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Initialization succeeded.
 * @retval     COMMON_ERR: Initialization failed.
 *
 */
Common_ResultStatusType Pflash_Init(void)
{
    Common_ResultStatusType Stat     = COMMON_SUCC;
    const uint32            FailFlag = Pflash_RegBfPtr->PFLASH_FSTAT.FAIL;

    if (1U == FailFlag)
    {
        Stat = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    return Stat;
}

/** @} end of group Pflash_Public_FunctionDefinition */

/** @} end of group PFLASH */

/** @} end of group Z20K148MS_Peripheral_Driver */
