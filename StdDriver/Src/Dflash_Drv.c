/**************************************************************************************************/
/**
 * @file      : Dflash_Drv.c
 * @brief     : DFLASH module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Dflash_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup DFLASH
 *  @{
 */

/** @defgroup Dflash_Private_MacroDefinition
 *  @{
 */
/* Flash size */
#define FLASH_PHRASE_SIZE ((uint32)16U)
#define FLASH_SECTOR_SIZE ((uint32)0x2000U)

/* Flash address */
#define FLASH_SECURE_ADDR          ((uint32)0x02200000U)
#define FLASH_PROTECT0_ADDR        ((uint32)0x02202000U)
#define FLASH_PROTECT1_ADDR        ((uint32)0x02202010U)
#define FLASH_PROTECT_KEY_ADDR     ((uint32)0x02202020U)
#define FLASH_KMU_OTP_ADDR         ((uint32)0x02206000U)
#define FLASH_ADDR_ALIGNED         ((uint32)4U)
#define FLASH_DEBUG_ERASE_ALL_ADDR ((uint32)0x02205FF0U)

/* Flash num & length */
#define FLASH_INT_NUM      ((uint32)4U)
#define FLASH_RWSC_MAX_VAL ((uint32)15U)

/* flash mask/shift/length/max value */
#define FLASH_8BIT_IN_32BIT_LENGTH (4U)
#define FLASH_8BIT_MAX_VAL         ((uint8)0xFFU)
#define FLASH_32BIT_MAX_VALUE      (0xFFFFFFFFU)

/* Flash index define*/
#define FLASH_IDX_0  ((uint32)0U)
#define FLASH_IDX_1  ((uint32)1U)
#define FLASH_IDX_2  ((uint32)2U)
#define FLASH_IDX_3  ((uint32)3U)
#define FLASH_IDX_4  ((uint32)4U)
#define FLASH_IDX_8  ((uint32)8U)
#define FLASH_IDX_12 ((uint32)12U)

/* Flash code & key */
#define FLASH_UNLOCK_KEY              ((uint32)0x5C000000U)
#define FLASH_SECURE_CODE_0           ((uint8)0xECU)
#define FLASH_SECURE_CODE_1           ((uint8)0xF5U)
#define FLASH_OTP_CODE                ((uint32)0xC0DEC0DEU)
#define FLASH_DIS_DBG_ERASEALL_CODE_0 ((uint8)0xE2U)
#define FLASH_DIS_DBG_ERASEALL_CODE_1 ((uint8)0x3EU)
#define FLASH_OTP_ENABLE_CODE_0       ((uint8)0xDEU)
#define FLASH_OTP_ENABLE_CODE_1       ((uint8)0xC0U)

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

#define FLASH_INT_CCIF_MASK     ((uint32)0x00000080U)
#define FLASH_INT_DFDIF_MASK    ((uint32)0x00010000U)
#define FLASH_INT_SFDIF_MASK    ((uint32)0x00020000U)
#define FLASH_INT_ALL_MASK      (FLASH_INT_CCIF_MASK | FLASH_INT_DFDIF_MASK | FLASH_INT_SFDIF_MASK)
#define FLASH_ECC_MASK          (FLASH_INT_DFDIF_MASK | FLASH_INT_SFDIF_MASK)
#define FLASH_ADDR_MASK         ((uint32)0xFFFFFFF0U)
#define FLASH_PHRASE_ALIGH_MASK ((uint32)0xFFFFFFF0U)

/** @} end of group Dflash_Private_MacroDefinition */

/** @defgroup Dflash_Private_TypeDefinition
 *  @{
 */
/**
 *  @brief DFLASH command type definition
 */
typedef enum
{
    DFLASH_CMD_RD1ALL = 0x0U,    /*!< Verify that all flash and IFR space is
                                    erased*/
    DFLASH_CMD_RD1BLK = 0x1U,    /*!< Verify that a flash block is erased */
    DFLASH_CMD_RD1SCR = 0x2U,    /*!< Verify that a flash sector is erased */
    DFLASH_CMD_RD1PG = 0x3U,     /*!< Verify that a flash page is erased */
    DFLASH_CMD_RD1PHR = 0x4U,    /*!< Verify that a flash phrase is erased */
    DFLASH_CMD_RDMISR = 0x5U,    /*!< Generate MISR signature for range of flash
                                     pages */
    DFLASH_CMD_RD1ISCR = 0x12U,  /*!< Verify that an IFR sector is erased */
    DFLASH_CMD_RD1IPG = 0x13U,   /*!< Verify that an IFR page is erased */
    DFLASH_CMD_RD1IPHR = 0x14U,  /*!< Verify that an IFR phrase is erased */
    DFLASH_CMD_RDIMISR = 0x15U,  /*!< Generate MISR signature for range of IFR
                                     pages */
    DFLASH_CMD_PGMPHR = 0x24U,   /*!< Program data to a flash or IFR phrase */
    DFLASH_CMD_ERSALL = 0x40U,   /*!< Erase all flash and IFR space */
    DFLASH_CMD_ERSSCR = 0x42U    /*!< Erase a flash sector */
}Dflash_CmdType;

/** @} end of group Dflash_Private_TypeDefinition */

/** @defgroup Dflash_Global_VariableDefinition
 *  @{
 */

/** @} end of group Dflash_Global_VariableDefinition */

/** @defgroup Dflash_Private_VariableDefinition
 *  @{
 */
static Reg_Dflash_BfType *const Dflash_RegBfPtr = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;
static Reg_Dflash_WType *const  Dflash_RegWPtr = (Reg_Dflash_WType *)DFLASH_BASE_ADDR;

/**
 *  @brief Flash ISR callback function array
 */
static Isr_CbFuncType *DFlash_IsrCbFunc[DFLASH_INT_ALL] = {NULL_PTR, NULL_PTR, NULL_PTR};

/**
 *  @brief Flash interrupt mask array
 */
static const uint32 DFlash_InterruptMaskTable[FLASH_INT_NUM] = {
    FLASH_INT_CCIF_MASK,  /* FLASH_INT_CCIF */
    FLASH_INT_DFDIF_MASK, /* FLASH_INT_DFDIF */
    FLASH_INT_SFDIF_MASK, /* FLASH_INT_SFDIF */
    FLASH_INT_ALL_MASK    /* FLASH_INT_ALL */
};

/** @} end of group Dflash_Private_VariableDefinition */

/** @defgroup Dflash_Private_FunctionDeclaration
 *  @{
 */
void Dflash_CmdComplete_DriverIrqHandler(void);
void Dflash_Ecc_DriverIrqHandler(void);

#if (FLASH_CMD_FUNC_IN_RAM == 1U)

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_WaitCmdComplete(const Dflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_WaitEraseAllComplete(const Dflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_ExecuteCommand(const Dflash_CmdType Cmd, 
                                                            const Dflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_ExecuteVerifyCommand(const Dflash_CmdType Cmd,
                                                            const Dflash_CbType CallBack)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
static Common_ResultStatusType Flash_ExecuteCommandInt(const Dflash_CmdType Cmd)
END_FUNCTION_DECLARATION_RAMSECTION

#else
static Common_ResultStatusType Flash_WaitCmdComplete(const Dflash_CbType CallBack);
static Common_ResultStatusType Flash_WaitEraseAllComplete(const Dflash_CbType CallBack);
static Common_ResultStatusType Flash_ExecuteCommand(const Dflash_CmdType Cmd,
                                                    const Dflash_CbType  CallBack);
static Common_ResultStatusType Flash_ExecuteVerifyCommand(const Dflash_CmdType Cmd,
                                                          const Dflash_CbType  CallBack);
static Common_ResultStatusType Flash_ExecuteCommandInt(const Dflash_CmdType Cmd);
#endif

#if (1 == DFLASH_PROGRAM_VERIFICATION_ENABLED)
static Common_ResultStatusType Flash_Compare(const uint32 SrcAddr, const uint8 *const CompareBuff,
                                             const uint32 Length);
#endif

#if (1 == DFLASH_ERASE_VERIFICATION_ENABLED)
static Common_ResultStatusType Flash_SectorBlankCheck(const uint32 SrcAddr);
#endif

static Common_FlagStatusType Flash_UnlockEccInjectReg(void);
static void                  Flash_LockEccInjectReg(const Common_FlagStatusType RegLockFlag);
/** @} end of group Dflash_Private_FunctionDeclaration */

/** @defgroup Dflash_Private_FunctionDefinition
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
static Common_ResultStatusType Flash_WaitCmdComplete(const Dflash_CbType CallBack)
{
    volatile uint32                LocalCnt     = 0U;
    Common_ResultStatusType        Stat         = COMMON_ERR;
    const Reg_Dflash_BfType *const DflashRegPtr = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;

    while (LocalCnt < FLASH_TIMEOUT_WAIT_CNT)
    {
        if ((uint32)(DflashRegPtr->DFLASH_FSTAT.CCIF) != 0U)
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
static Common_ResultStatusType Flash_WaitEraseAllComplete(const Dflash_CbType CallBack)
{
    volatile uint32                LocalCnt     = 0U;
    Common_ResultStatusType        Stat         = COMMON_ERR;
    const Reg_Dflash_BfType *const DflashRegPtr = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;

    while (LocalCnt < FLASH_TIMEOUT_WAIT_CNT_ERASE_ALL)
    {
        if ((uint32)(DflashRegPtr->DFLASH_FSTAT.CCIF) != 0U)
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
static Common_ResultStatusType Flash_ExecuteCommand(const Dflash_CmdType Cmd,
                                                    const Dflash_CbType  CallBack)
{
    Common_ResultStatusType  Stat;
    Reg_Dflash_BfType *const DflashRegPtr  = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;
    Reg_Dflash_WType  *const DflashRegWPtr = (Reg_Dflash_WType *)DFLASH_BASE_ADDR;
    if (0U == (uint32)(DflashRegPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        /* disable command complete interrupt */
        DflashRegPtr->DFLASH_FCNFG.CCIE = 0U;
        DflashRegPtr->DFLASH_FCMD.CMDCODE = (uint32)Cmd;

        DflashRegPtr->DFLASH_FCTRL.ABTREQ = 0U;

        /* clear ACCERR, CMDABT, PREABT if any is set */
        DflashRegWPtr->DFLASH_FSTAT = FLASH_PRECLEAR_ERR_MASK;

        /* clear CCIF to start Cmd */
        DflashRegWPtr->DFLASH_FSTAT = FLASH_INT_CCIF_MASK;

        if (DFLASH_CMD_ERSALL == Cmd)
        {
            Stat = Flash_WaitEraseAllComplete(CallBack);
        }
        else
        {
            Stat = Flash_WaitCmdComplete(CallBack);
        }

        if ((DflashRegWPtr->DFLASH_FSTAT & FLASH_CMD_ERR_MASK) != 0U)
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
static Common_ResultStatusType Flash_ExecuteVerifyCommand(const Dflash_CmdType Cmd,
                                                          const Dflash_CbType  CallBack)
{
    Common_ResultStatusType  Stat;
    Reg_Dflash_BfType *const FlashRegPtr  = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;
    Reg_Dflash_WType  *const FlashRegWPtr = (Reg_Dflash_WType *)DFLASH_BASE_ADDR;

    if (0U == (uint32)(FlashRegPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        /* disable command complete interrupt */
        FlashRegPtr->DFLASH_FCNFG.CCIE = 0U;
        FlashRegPtr->DFLASH_FCMD.CMDCODE = (uint32)Cmd;

        FlashRegPtr->DFLASH_FCTRL.ABTREQ = 0U;

        /* clear ACCERR, CMDABT, PREABT if any is set */
        FlashRegWPtr->DFLASH_FSTAT = FLASH_PRECLEAR_ERR_MASK;

        /* clear CCIF to start Cmd */
        FlashRegWPtr->DFLASH_FSTAT = FLASH_INT_CCIF_MASK;

        if (DFLASH_CMD_ERSALL == Cmd)
        {
            Stat = Flash_WaitEraseAllComplete(CallBack);
        }
        else
        {
            Stat = Flash_WaitCmdComplete(CallBack);
        }

        if ((FlashRegWPtr->DFLASH_FSTAT & FLASH_ALL_CMD_ERR_MASK) != 0U)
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
static Common_ResultStatusType Flash_ExecuteCommandInt(const Dflash_CmdType Cmd)
{
    Common_ResultStatusType  Stat;
    Reg_Dflash_BfType *const DflashRegPtr  = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;
    Reg_Dflash_WType  *const DflashRegWPtr = (Reg_Dflash_WType *)DFLASH_BASE_ADDR;
    if (0U == (uint32)(DflashRegPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        DflashRegPtr->DFLASH_FCMD.CMDCODE = (uint32)Cmd;

        DflashRegPtr->DFLASH_FCTRL.ABTREQ = 0x0U;

        /* clear ACCERR, CMDABT, PREABT if any is set */
        DflashRegWPtr->DFLASH_FSTAT = FLASH_PRECLEAR_ERR_MASK;

        /* clear CCIF to start Cmd */
        DflashRegWPtr->DFLASH_FSTAT = FLASH_INT_CCIF_MASK;

        /* enable command complete interrupt*/
        DflashRegPtr->DFLASH_FCNFG.CCIE = 0x1U;
        Stat = COMMON_SUCC;
    }

    return Stat;
}

#if (1 == DFLASH_PROGRAM_VERIFICATION_ENABLED)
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
    Common_ResultStatusType Stat     = COMMON_SUCC;
    uint32                  LenCount = 0U;
    uint8                   ReadData;

    if ((NULL_PTR == CompareBuff) || (0U == Length))
    {
        Stat = COMMON_ERR;
    }
    else
    {
        while (LenCount < Length)
        {
            if (FLASH_PROTECT_KEY_ADDR == ((SrcAddr + LenCount) & FLASH_PHRASE_ALIGH_MASK))
            {
                /* Clear multi-bit ecc error flag */
                Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_FLAG = 1U;

                ReadData = *(volatile uint8 *)(SrcAddr + LenCount);
                (void)ReadData;
                if (1U == (uint32)(Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_FLAG))
                {
                    Stat = COMMON_ERR;
                    LenCount = Length + 1U;
                }
                else
                {
                    /* do nothing */
                }
            }
            else if ((FLASH_PROTECT0_ADDR == SrcAddr) || (FLASH_PROTECT1_ADDR == SrcAddr))
            {
                Stat =
                    (1U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.FAIL)) ? COMMON_ERR : COMMON_SUCC;
                LenCount = Length + 1U;
            }
            else if ((uint32)(*(volatile uint8 *)(SrcAddr + LenCount)) !=
                     (uint32)CompareBuff[LenCount])
            {
                Stat = COMMON_ERR;
                break;
            }
            else
            {
                /* do nothing */
            }
            LenCount += 1U;
        }
    }
    return Stat;
}
#endif

#if (1 == DFLASH_ERASE_VERIFICATION_ENABLED)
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
    Common_ResultStatusType Stat     = COMMON_SUCC;
    uint32                  LenCount = 0U;
    uint32                  ReadData;

    if (0U != (SrcAddr % FLASH_SECTOR_SIZE))
    {
        Stat = COMMON_ERR;
    }
    else
    {
        while (LenCount < FLASH_SECTOR_SIZE)
        {
            if (FLASH_PROTECT_KEY_ADDR == ((SrcAddr + LenCount) & FLASH_PHRASE_ALIGH_MASK))
            {
                /* Clear multi-bit ecc error flag */
                Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_FLAG = 1U;

                ReadData = *(volatile uint32 *)(SrcAddr + LenCount);
                (void)ReadData;
                if (1U == (uint32)(Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_FLAG))
                {
                    Stat = COMMON_ERR;
                    LenCount = FLASH_SECTOR_SIZE + 1U;
                }
                else
                {
                    /* do nothing */
                }
            }
            else if (*(volatile uint32 *)(SrcAddr + LenCount) != FLASH_32BIT_MAX_VALUE)
            {
                Stat = COMMON_ERR;
                break;
            }
            else
            {
                /* do nothing */
            }
            LenCount += FLASH_8BIT_IN_32BIT_LENGTH;
        }
    }
    return Stat;
}
#endif
/**
 * @brief      Unlock DFLASH_ECC_IN_ADDR and DFLASH_ECC_IN_CTRL register.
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
    if (1U == (uint32)(Dflash_RegBfPtr->DFLASH_ECC_IN_CTRL.LOCK))
    {
        /* unlock */
        Dflash_RegWPtr->DFLASH_ECC_IN_CTRL = FLASH_UNLOCK_KEY;
        RegLockFlag = COMMON_SET;
    }
    else
    {
        /* do nothing */
    }

    return RegLockFlag;
}

/**
 * @brief      Lock DFLASH_ECC_IN_ADDR and DFLASH_ECC_IN_CTRL register.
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
        Dflash_RegBfPtr->DFLASH_ECC_IN_CTRL.LOCK = 1U;
    }
    else
    {
        /* do nothing */
    }
}
/**
 * @brief      DFLASH command complete IRQHandler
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
void Dflash_CmdComplete_DriverIrqHandler(void)
{
    /* Since clearing the CCIF flag will execute a new flash command,
        instead of just clearing the register CCIF flag, this interrupt
        will be disabled to prevent Irq handler from being triggered again. */
    Dflash_RegBfPtr->DFLASH_FCNFG.CCIE = 0x0U;

    if (DFlash_IsrCbFunc[DFLASH_INT_CCIF] != NULL_PTR)
    {
        DFlash_IsrCbFunc[DFLASH_INT_CCIF]();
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
 * @brief      DFLASH ECC IRQHandler
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_Ecc_DriverIrqHandler(void)
{
    uint32 Status = Dflash_RegWPtr->DFLASH_FSTAT & FLASH_ECC_MASK;

    Status &= Dflash_RegWPtr->DFLASH_FCNFG;

    /* clear int Status */
    Dflash_RegWPtr->DFLASH_FSTAT = Status;

    /* multi-bit ECC interrupt */
    if ((Status & FLASH_INT_DFDIF_MASK) != 0U)
    {
        if (DFlash_IsrCbFunc[DFLASH_INT_DFDIF] != NULL_PTR)
        {
            DFlash_IsrCbFunc[DFLASH_INT_DFDIF]();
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
        if (DFlash_IsrCbFunc[DFLASH_INT_SFDIF] != NULL_PTR)
        {
            DFlash_IsrCbFunc[DFLASH_INT_SFDIF]();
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
/** @} end of group Dflash_Private_FunctionDefinition */

/** @defgroup Dflash_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Configure a range of DFlash to not generate bus error when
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
void Dflash_IgnoreBusErrorConfig(const uint32 StartAddr[DFLASH_IGNORE_ADDR_NUM],
                                 const uint32 EndAddr[DFLASH_IGNORE_ADDR_NUM])
{
    Dflash_RegBfPtr->DFLASH_BED_ADDR_STRT_RG0.BED_ADDR_STRT = StartAddr[0U] >> FLASH_ADDR_ALIGNED;
    Dflash_RegBfPtr->DFLASH_BED_ADDR_END_RG0.BED_ADDR_END = EndAddr[0U] >> FLASH_ADDR_ALIGNED;
    Dflash_RegBfPtr->DFLASH_BED_ADDR_STRT_RG1.BED_ADDR_STRT = StartAddr[1U] >> FLASH_ADDR_ALIGNED;
    Dflash_RegBfPtr->DFLASH_BED_ADDR_END_RG1.BED_ADDR_END = EndAddr[1U] >> FLASH_ADDR_ALIGNED;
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
Common_ResultStatusType Dflash_VerifyAll(const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1ALL, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1ALL);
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
Common_ResultStatusType Dflash_VerifyBlock(const uint32                      Addr,
                                           const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1BLK, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1BLK);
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
Common_ResultStatusType Dflash_VerifySector(const uint32                      Addr,
                                            const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1SCR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1SCR);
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
Common_ResultStatusType Dflash_VerifyPage(const uint32                      Addr,
                                          const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1PG, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1PG);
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
Common_ResultStatusType Dflash_VerifyPhrase(const uint32                      Addr,
                                            const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;
        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1PHR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1PHR);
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
 *                        it is only valid when Config->Act == DFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == DFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     DFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If DFLASH_CMD_ACT_INT is selected, the result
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
Common_ResultStatusType Dflash_PagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                  const uint32 Seed[DFLASH_FDATA_32BIT_LENGTH],
                                                  uint32 Signature[DFLASH_FDATA_32BIT_LENGTH],
                                                  const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = StartAddr;
        Dflash_RegWPtr->DFLASH_FADDR_END = EndAddr;

        Dflash_RegWPtr->DFLASH_FDATA0 = Seed[FLASH_IDX_0];
        Dflash_RegWPtr->DFLASH_FDATA1 = Seed[FLASH_IDX_1];
        Dflash_RegWPtr->DFLASH_FDATA2 = Seed[FLASH_IDX_2];
        Dflash_RegWPtr->DFLASH_FDATA3 = Seed[FLASH_IDX_3];

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RDMISR, Config->CallBack);

            if (COMMON_SUCC == Stat)
            {
                Signature[FLASH_IDX_0] = Dflash_RegWPtr->DFLASH_FDATA0;
                Signature[FLASH_IDX_1] = Dflash_RegWPtr->DFLASH_FDATA1;
                Signature[FLASH_IDX_2] = Dflash_RegWPtr->DFLASH_FDATA2;
                Signature[FLASH_IDX_3] = Dflash_RegWPtr->DFLASH_FDATA3;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RDMISR);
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
Common_ResultStatusType Dflash_VerifyIfrSector(const uint32                      Addr,
                                               const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1ISCR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1ISCR);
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
Common_ResultStatusType Dflash_VerifyIfrPage(const uint32                      Addr,
                                             const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1IPG, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1IPG);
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
Common_ResultStatusType Dflash_VerifyIfrPhrase(const uint32                      Addr,
                                               const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RD1IPHR, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RD1IPHR);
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
 *                        it is only valid when Config->Act == DFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == DFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     DFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If DFLASH_CMD_ACT_INT is selected, the result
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
Common_ResultStatusType Dflash_IfrPagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                     const uint32 Seed[DFLASH_FDATA_32BIT_LENGTH],
                                                     uint32 Signature[DFLASH_FDATA_32BIT_LENGTH],
                                                     const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = StartAddr;
        Dflash_RegWPtr->DFLASH_FADDR_END = EndAddr;

        Dflash_RegWPtr->DFLASH_FDATA0 = Seed[FLASH_IDX_0];
        Dflash_RegWPtr->DFLASH_FDATA1 = Seed[FLASH_IDX_1];
        Dflash_RegWPtr->DFLASH_FDATA2 = Seed[FLASH_IDX_2];
        Dflash_RegWPtr->DFLASH_FDATA3 = Seed[FLASH_IDX_3];

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_RDIMISR, Config->CallBack);

            if (COMMON_SUCC == Stat)
            {
                Signature[FLASH_IDX_0] = Dflash_RegWPtr->DFLASH_FDATA0;
                Signature[FLASH_IDX_1] = Dflash_RegWPtr->DFLASH_FDATA1;
                Signature[FLASH_IDX_2] = Dflash_RegWPtr->DFLASH_FDATA2;
                Signature[FLASH_IDX_3] = Dflash_RegWPtr->DFLASH_FDATA3;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_RDIMISR);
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
Common_ResultStatusType Dflash_ProgramPhrase(const uint32 FlashAddr, const uint8 *const DataPtr,
                                             const Dflash_CmdConfigType *const Config)
{
    volatile uint8 *const   FData = (volatile uint8 *)&(Dflash_RegWPtr->DFLASH_FDATA0);
    Common_ResultStatusType Stat;
    uint32                  Idx;
    COMMON_ASSERT(DataPtr != NULL_PTR);
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = FlashAddr;
        for (Idx = 0U; Idx < FLASH_PHRASE_SIZE; Idx++)
        {
            FData[Idx] = DataPtr[Idx];
        }

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteCommand(DFLASH_CMD_PGMPHR, Config->CallBack);

#if (1 == DFLASH_PROGRAM_VERIFICATION_ENABLED)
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
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_PGMPHR);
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
Common_ResultStatusType Dflash_Program(const uint32 FlashAddr, const uint32 Len,
                                       const uint8 *const DataPtr, const Dflash_CbType CallBack)
{
    uint32                  Cnt;
    uint32                  BufAddr;
    Common_ResultStatusType Stat;
    Dflash_CmdConfigType    Config;
    COMMON_ASSERT(DataPtr != NULL_PTR);

    Config.Act = DFLASH_CMD_ACT_WAIT;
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
            Stat = Dflash_ProgramPhrase((FlashAddr + Cnt), (uint8 *)(BufAddr + Cnt), &Config);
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
Common_ResultStatusType Dflash_EraseAll(const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteVerifyCommand(DFLASH_CMD_ERSALL, Config->CallBack);
        }
        else
        {
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_ERSALL);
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
Common_ResultStatusType Dflash_EraseSector(const uint32                      Addr,
                                           const Dflash_CmdConfigType *const Config)
{
    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT(0U == (Addr % FLASH_SECTOR_SIZE));

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FADDR = Addr;

        if (DFLASH_CMD_ACT_WAIT == Config->Act)
        {
            Stat = Flash_ExecuteCommand(DFLASH_CMD_ERSSCR, Config->CallBack);
#if (1 == DFLASH_ERASE_VERIFICATION_ENABLED)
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
            Stat = Flash_ExecuteCommandInt(DFLASH_CMD_ERSSCR);
        }
    }
    return Stat;
}

/**
 * @brief      Flash enters security mode. In this mode, debug Port is prevented
 *             to read any AHB-AP memory-map addresses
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
 *
 */
Common_ResultStatusType Dflash_EnterSecurityMode(const Dflash_CmdConfigType *const Config)
{
    const uint8             Data[FLASH_PHRASE_SIZE] = {
        FLASH_SECURE_CODE_0, FLASH_SECURE_CODE_1, FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL,  FLASH_8BIT_MAX_VAL,  FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL,  FLASH_8BIT_MAX_VAL,  FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL,
        FLASH_8BIT_MAX_VAL,  FLASH_8BIT_MAX_VAL,  FLASH_8BIT_MAX_VAL, FLASH_8BIT_MAX_VAL};

    Common_ResultStatusType Stat;
    COMMON_ASSERT(Config != NULL_PTR);

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Stat = Dflash_ProgramPhrase(FLASH_SECURE_ADDR, Data, Config);
    }

    return Stat;
}

/**
 * @brief      Disable debug erase all request to erase all flash memory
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
 *
 */
Common_ResultStatusType Dflash_SetDebugEraseAllDisable(const Dflash_CmdConfigType *const Config)
{
    const uint8             Data[FLASH_PHRASE_SIZE] = {FLASH_DIS_DBG_ERASEALL_CODE_0,
                                                  FLASH_DIS_DBG_ERASEALL_CODE_1,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL,
                                                  FLASH_8BIT_MAX_VAL};

    Common_ResultStatusType Stat;

    if (0U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = COMMON_BUSY;
    }
    else
    {
        Stat = Dflash_ProgramPhrase(FLASH_DEBUG_ERASE_ALL_ADDR, Data, Config);
    }

    return Stat;
}

/**
 * @brief      Query if the key entered is correct. If it is correct, exit
 *             secure mode
 *
 * @param[in]  Key: it points to the 128-bit key to be entered.
 *
 * @return     None
 *
 */
void Dflash_QueryKey(const uint8 Key[DFLASH_FDATA_8BIT_LENGTH])
{
    Dflash_RegWPtr->DFLASH_FDATA0 = Common_ConvertBytesToWord(Key);
    Dflash_RegWPtr->DFLASH_FDATA1 = Common_ConvertBytesToWord(&Key[FLASH_IDX_4]);
    Dflash_RegWPtr->DFLASH_FDATA2 = Common_ConvertBytesToWord(&Key[FLASH_IDX_8]);
    Dflash_RegWPtr->DFLASH_FDATA3 = Common_ConvertBytesToWord(&Key[FLASH_IDX_12]);

    Dflash_RegBfPtr->DFLASH_FCNFG.BK_QUERY = 1U;
}

/**
 * @brief      Enable OTP protection for KMU reserved sectors
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Operation successfully executed.
 * @retval     COMMON_ERR: Some error, program operation failed.
 * @retval     COMMON_BUSY: Other flash command execution is ongoing.
 *
 * @note       if Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *
 */
Common_ResultStatusType Dflash_EnableKmuOtpProtection(const Dflash_CmdConfigType *const Config)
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

    RdData = *((uint32 *)(FLASH_KMU_OTP_ADDR));
    if (FLASH_OTP_CODE == RdData)
    {
        Stat = COMMON_SUCC;
    }
    else
    {
        Stat = Dflash_ProgramPhrase(FLASH_KMU_OTP_ADDR, Code, Config);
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
void Dflash_SetWaitState(const uint8 Cycle)
{
    COMMON_ASSERT((Cycle) <= (FLASH_RWSC_MAX_VAL));
    Dflash_RegBfPtr->DFLASH_FCTRL.RWSC = Cycle;
}

/**
 * @brief      Get DFLASH single-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Dflash_GetSingleBitEccState(Dflash_EccStateType *const State)
{
    COMMON_ASSERT(State != NULL_PTR);
    State->EccFlag =
        (0U == (uint32)(Dflash_RegBfPtr->DFLASH_SBE_STATE.SBE_FLAG)) ? COMMON_RESET : COMMON_SET;
    State->Overrun =
        (0U == (uint32)(Dflash_RegBfPtr->DFLASH_SBE_STATE.SBE_OVERRUN)) ? COMMON_RESET : COMMON_SET;
    if (COMMON_SET == State->EccFlag)
    {
        State->Addr = (Dflash_RegWPtr->DFLASH_SBE_STATE) & FLASH_ADDR_MASK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Get DFLASH multi-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Dflash_GetMultiBitEccState(Dflash_EccStateType *const State)
{
    COMMON_ASSERT(State != NULL_PTR);
    State->EccFlag =
        (0U == (uint32)(Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_FLAG)) ? COMMON_RESET : COMMON_SET;
    State->Overrun =
        (0U == (uint32)(Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_OVERRUN)) ? COMMON_RESET : COMMON_SET;
    if (COMMON_SET == State->EccFlag)
    {
        State->Addr = (Dflash_RegWPtr->DFLASH_MBE_STATE) & FLASH_ADDR_MASK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Clear DFLASH single-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_ClearSingleBitEccState(void)
{
    Dflash_RegBfPtr->DFLASH_SBE_STATE.SBE_FLAG = 1U;
}

/**
 * @brief      Clear DFLASH multi-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_ClearMultiBitEccState(void)
{
    Dflash_RegBfPtr->DFLASH_MBE_STATE.MBE_FLAG = 1U;
}

/**
 * @brief      Inject ECC error into DFLASH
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
void Dflash_InjectEcc(const uint32 Addr, const uint32 EccBits,
                      const uint32 DataBits[DFLASH_FDATA_32BIT_LENGTH])
{
    Common_FlagStatusType RegLockStat;
    RegLockStat = Flash_UnlockEccInjectReg();

    Dflash_RegWPtr->DFLASH_FDATA0 = DataBits[FLASH_IDX_0];
    Dflash_RegWPtr->DFLASH_FDATA1 = DataBits[FLASH_IDX_1];
    Dflash_RegWPtr->DFLASH_FDATA2 = DataBits[FLASH_IDX_2];
    Dflash_RegWPtr->DFLASH_FDATA3 = DataBits[FLASH_IDX_3];
    Dflash_RegBfPtr->DFLASH_ECC_IN_CTRL.ECC_9BIT = EccBits;
    Dflash_RegBfPtr->DFLASH_ECC_IN_ADDR.ECC_IN_ADDR = Addr >> FLASH_ADDR_ALIGNED;
    Dflash_RegBfPtr->DFLASH_ECC_IN_CTRL.ECC_IN_EN = 1U;

    Flash_LockEccInjectReg(RegLockStat);
}

/**
 * @brief      Disable ECC error injection into DFLASH
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_DisableEccInjection(void)
{
    Common_FlagStatusType RegLockStat;
    RegLockStat = Flash_UnlockEccInjectReg();

    Dflash_RegBfPtr->DFLASH_ECC_IN_CTRL.ECC_IN_EN = 0U;

    Flash_LockEccInjectReg(RegLockStat);
}

/**
 * @brief      Get DFLASH controller status
 *
 * @param[in]  Stat: the status to be get
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: The status is not set.
 * @retval     COMMON_SET: The status is set.
 *
 */
Common_FlagStatusType Dflash_GetStatus(const Dflash_StatusType Stat)
{
    const Common_FlagStatusType Status =
        (0U == (uint32)((Dflash_RegWPtr->DFLASH_FSTAT) & (1UL << (uint32)Stat))) ? COMMON_RESET
                                                                                 : COMMON_SET;

    return Status;
}

/**
 * @brief      Request to abort a command write sequence
 *
 * @param[in]  None
 *
 * @return     Flash_AbortResultType
 * @retval     DFLASH_ABORT_OK: Abort flash command succeeded.
 * @retval     DFLASH_ABORT_FINISHED: Abort failed, but flash command has been finished.
 * @retval     DFLASH_ABORT_TIMEOUT: Abort flash command timeout.
 *
 */
Dflash_AbortResultType Dflash_AbortCommand(void)
{
    volatile uint32        LocalCnt = 0U;
    uint32                 CcifFlag;
    uint32                 CmdabtFlag;
    Dflash_AbortResultType Stat;

    /* No flash command is being executed */
    if (1U == (uint32)(Dflash_RegBfPtr->DFLASH_FSTAT.CCIF))
    {
        Stat = DFLASH_ABORT_FINISHED;
    }
    else
    {
        /* Abort executing flash command */
        Dflash_RegBfPtr->DFLASH_FCTRL.ABTREQ = 1U;
        Stat = DFLASH_ABORT_TIMEOUT;
        while (LocalCnt < FLASH_TIMEOUT_ABORT_WAIT_CNT)
        {
            CcifFlag = Dflash_RegBfPtr->DFLASH_FSTAT.CCIF;
            CmdabtFlag = Dflash_RegBfPtr->DFLASH_FSTAT.CMDABT;

            if ((1U == CcifFlag) && (1U == CmdabtFlag))
            {
                /* clear CMDABT flag */
                Dflash_RegWPtr->DFLASH_FSTAT = FLASH_CMDABT_MSK;
                Stat = DFLASH_ABORT_OK;
                LocalCnt = FLASH_TIMEOUT_ABORT_WAIT_CNT + 1U;
            }
            else if (1U == CcifFlag)
            {
                /* abort failed, but flash command has been finished */
                Stat = DFLASH_ABORT_FINISHED;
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
 * @brief      Mask/Unmask interrupt
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  IntMask: interrupt mask control
 *
 * @return     None
 *
 */
void Dflash_SetIntMask(const Dflash_IntType IntType, const Common_IntMaskType IntMask)
{
    if (COMMON_UNMASK == IntMask)
    {
        Dflash_RegWPtr->DFLASH_FCNFG |= DFlash_InterruptMaskTable[IntType];
    }
    else
    {
        Dflash_RegWPtr->DFLASH_FCNFG &= ~DFlash_InterruptMaskTable[IntType];
    }
}

/**
 * @brief      Clear interrupt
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
void Dflash_ClearIntFlag(const Dflash_IntType IntType)
{
    switch (IntType)
    {
        case DFLASH_INT_CCIF:
            /* Since clearing the CCIF flag will execute a new flash command,
            instead of just clearing the register CCIF flag, this interrupt
            will be disabled to prevent Irq handler from being triggered again. */
            Dflash_RegBfPtr->DFLASH_FCNFG.CCIE = 0x0U;
            break;

        case DFLASH_INT_DFDIF:
        case DFLASH_INT_SFDIF:
            Dflash_RegWPtr->DFLASH_FSTAT = DFlash_InterruptMaskTable[IntType];
            break;

        case DFLASH_INT_ALL:
            Dflash_RegWPtr->DFLASH_FSTAT = FLASH_ECC_MASK;
            /* Since clearing the CCIF flag will execute a new flash command,
            instead of just clearing the register CCIF flag, this interrupt
            will be disabled to prevent Irq handler from being triggered again. */
            Dflash_RegBfPtr->DFLASH_FCNFG.CCIE = 0x0U;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief      Install DFLASH callback function
 *
 * @param[in]  IntType: select interrrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     None
 *
 * @note       The parameter IntType should not be passed with DFLASH_INT_ALL.
 *
 */
void Dflash_InstallCallBackFunc(const Dflash_IntType IntType, Isr_CbFuncType *const CbFun)
{
    if (IntType < DFLASH_INT_ALL)
    {
        DFlash_IsrCbFunc[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      DFlash initialize
 *
 * @param[in]  None
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Initialization succeeded.
 * @retval     COMMON_ERR: Initialization failed.
 *
 */
Common_ResultStatusType Dflash_Init(void)
{
    Common_ResultStatusType Stat     = COMMON_SUCC;
    const uint32            FailFlag = Dflash_RegBfPtr->DFLASH_FSTAT.FAIL;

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

/** @} end of group Dflash_Public_FunctionDefinition */

/** @} end of group DFLASH */

/** @} end of group Z20K148MS_Peripheral_Driver */
