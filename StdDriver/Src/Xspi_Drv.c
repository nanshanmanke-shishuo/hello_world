/**************************************************************************************************/
/**
 * @file      : Xspi_Drv.c
 * @brief     : XSPI module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Xspi_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup XSPI
 *  @{
 */

/** @defgroup Xspi_Private_MacroDefinition
 *  @{
 */
#define XSPI_REMAP_BASE_ADDR ((uint32)0x60000000U)
#define XSPI_NO_CHIP_SEL     ((uint32)15U)
/** @} end of group Xspi_Private_MacroDefinition */

/** @defgroup Xspi_Private_TypeDefinition
 *  @{
 */

/** @} end of group Xspi_Private_TypeDefinition */

/** @defgroup Xspi_Global_VariableDefinition
 *  @{
 */

/** @} end of group Xspi_Global_VariableDefinition */

/** @defgroup Xspi_Private_VariableDefinition
 *  @{
 */
/**
 *  @brief XSPI ISR callback function array
 */
static Isr_CbFuncType *Xspi_IsrCbFunc[(uint32)XSPI_INT_ALL] = {
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};

/**
 *  @brief XSPI Register
 */
static Reg_Xspi_BfType *const Xspi_RegBfPtr = (Reg_Xspi_BfType *)XSPI_BASE_ADDR;
static Reg_Xspi_WType  *const Xspi_RegWPtr  = (Reg_Xspi_WType *)XSPI_BASE_ADDR;

/**
 *  @brief XSPI interrupt mask array
 */
static const uint32 Xspi_InterruptMaskTable[(uint32)XSPI_INT_ALL + 1U] = {
    0x00000001U, /*!< TX-FIFO write full interrupt */
    0x00000002U, /*!< TX-FIFO write not full interrupt*/
    0x00000004U, /*!< TX-FIFO write overflow interrupt*/
    0x00000008U, /*!< TX-FIFO read underflow interrupt */
    0x00000010U, /*!< TX-FIFO write full interrupt */
    0x00000020U, /*!< RX-FIFO read not empty interrupt */
    0x00000040U, /*!< RX-FIFO write overflow interrupt */
    0x00000080U, /*!< RX-FIFO read underflow interrupt */
    0x00000000U, /*!< Reserved */
    0x00000000U, /*!< Reserved */
    0x00000000U, /*!< Reserved */
    0x00000000U, /*!< Reserved */
    0x00001000U, /*!< Illegal AHB access error interrupt */
    0x00002000U, /*!< Write protected area hit interrupt */
    0x00004000U, /*!< Maximum programmed polls read cycles interrupt */
    0x00008000U, /*!< Register configuration error interrupt */
    0x0000F0FFU  /*!< All interrupts */
};
/** @} end of group Xspi_Private_VariableDefinition */

/** @defgroup Xspi_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE Common_ControlStateType Xspi_EnableRegWrite(void);
LOCAL_INLINE void                    Xspi_DisableRegWrite(const Common_ControlStateType RegWriteEn);
static void                    Xspi_ConfigStiacRead(const Xspi_StiacReadType *const ConfigPtr);
static void                    Xspi_ConfigStiacWrite(const Xspi_StiacWriteType *const ConfigPtr);
static Common_ResultStatusType Xspi_ExeStiacCmd(const Xspi_CbType CallBack);
static Common_ResultStatusType Xspi_TriggerStiacCmd(void);
void                           Xspi_DriverIrqHandler(void);
static void                    Xspi_IrqHandler(void);

/** @} end of group Xspi_Private_FunctionDeclaration */

/** @defgroup Xspi_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief     This function enable XSPI register write.
 *
 * @param[in] None
 *
 * @return    Common_ControlStateType
 * @retval    COMMON_DISABLE: Original state is write disable.
 * @retval    COMMON_ENABLE: Original state is write enable.
 *
 */
LOCAL_INLINE Common_ControlStateType Xspi_EnableRegWrite(void)
{
    Common_ControlStateType Ret = COMMON_ENABLE;

    if (0U == (uint32)Xspi_RegBfPtr->XSPI_REGWEN.WEN)
    {
        /* enable register write */
        Xspi_RegBfPtr->XSPI_REGWEN.WEN = 1U;
        Ret = COMMON_DISABLE;
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

/**
 * @brief     This function disable XSPI register write.
 *
 * @param[in] RegWriteEn: Original register write enable/disable state.
 *
 * @return    None
 *
 */
LOCAL_INLINE void Xspi_DisableRegWrite(const Common_ControlStateType RegWriteEn)
{
    if (COMMON_DISABLE == RegWriteEn)
    {
        /* disable register write */
        Xspi_RegBfPtr->XSPI_REGWEN.WEN = 0U;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Implements command configuration for read command execution in STIAC mode.
 *
 * @param[in]  ConfigPtr: Pointer to the flash read command type.
 *
 * @return     none
 *
 */
static void Xspi_ConfigStiacRead(const Xspi_StiacReadType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    uint32                  Opcode2BytesEnable;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    /* clear Stiac configuration register */
    Xspi_RegWPtr->XSPI_STIAC_CFG = 0U;

    /* set STIAC configuration */
    Xspi_RegBfPtr->XSPI_TRANS_CFG.CMD_TRANS_TYPE = (uint32)(ConfigPtr->CmdTransType);
    Xspi_RegBfPtr->XSPI_TRANS_CFG.DUMMY_TRANS_CFG = (uint32)(ConfigPtr->DummyDataInputEn);
    Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_DUMMY_BYTES_NUM = (uint32)(ConfigPtr->DummyBytes);
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.ADDI_DUMMY_CLOCK_EN = (uint32)(ConfigPtr->AddiDummyClockEn);
    Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_CMD_OPCODE = (uint32)(ConfigPtr->CmdOpCode[0U]);
    Opcode2BytesEnable = Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OPCODE_2BYTES_EN;
    if (1U == Opcode2BytesEnable)
    {
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.STIAC_CMD_OPCODE_UPPER =
            (uint32)(ConfigPtr->CmdOpCode[1U]);
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_ENABLE == ConfigPtr->CmdAddrEn)
    {
        Xspi_RegWPtr->XSPI_STIAC_ADDR = (uint32)(ConfigPtr->CmdAddr);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_ADDR_NUM = (uint32)(ConfigPtr->CmdAddrBytesNum);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_ADDR_EN = 1U;
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_ENABLE == ConfigPtr->ModeBitsEn)
    {
        Xspi_RegBfPtr->XSPI_TRANS_CFG.MODE_BITS = (uint32)(ConfigPtr->StiacModeBits);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_MODE_BITS_EN = 1U;
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_ENABLE == ConfigPtr->ReadDataEn)
    {
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_RD_DATA_NUM = (uint32)(ConfigPtr->ReadDataNum);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_RD_DATA_EN = 1U;
    }
    else
    {
        /* Do nothing */
    }

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements command configuration for write command execution in STIAC mode.
 *
 * @param[in]  ConfigPtr: Pointer to the flash write command type.
 *
 * @return     none
 *
 */
static void Xspi_ConfigStiacWrite(const Xspi_StiacWriteType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    uint32                  Opcode2BytesEnable;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    /* clear Stiac configuration register */
    Xspi_RegWPtr->XSPI_STIAC_CFG = 0U;

    /* set STIAC configuration */
    Xspi_RegBfPtr->XSPI_TRANS_CFG.CMD_TRANS_TYPE = (uint32)(ConfigPtr->CmdTransType);
    Xspi_RegBfPtr->XSPI_TRANS_CFG.DUMMY_TRANS_CFG = (uint32)(ConfigPtr->DummyDataInputEn);
    Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_DUMMY_BYTES_NUM = (uint32)(ConfigPtr->DummyBytes);
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.ADDI_DUMMY_CLOCK_EN = (uint32)(ConfigPtr->AddiDummyClockEn);
    Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_CMD_OPCODE = (uint32)(ConfigPtr->CmdOpCode[0U]);
    Opcode2BytesEnable = Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OPCODE_2BYTES_EN;
    if (1U == Opcode2BytesEnable)
    {
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.STIAC_CMD_OPCODE_UPPER =
            (uint32)(ConfigPtr->CmdOpCode[1U]);
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_ENABLE == ConfigPtr->CmdAddrEn)
    {
        Xspi_RegWPtr->XSPI_STIAC_ADDR = (uint32)(ConfigPtr->CmdAddr);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_ADDR_NUM = (uint32)(ConfigPtr->CmdAddrBytesNum);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_ADDR_EN = 1U;
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_ENABLE == ConfigPtr->ModeBitsEn)
    {
        Xspi_RegBfPtr->XSPI_TRANS_CFG.MODE_BITS = (uint32)(ConfigPtr->StiacModeBits);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_MODE_BITS_EN = 1U;
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_ENABLE == ConfigPtr->WriteDataEn)
    {
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_WR_DATA_NUM = (uint32)(ConfigPtr->WriteDataNum);
        Xspi_RegWPtr->XSPI_STIAC_WDATA_LOWER = (ConfigPtr->WriteDataLower);
        Xspi_RegWPtr->XSPI_STIAC_WDATA_UPPER = (ConfigPtr->WriteDataUpper);
        Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_WR_DATA_EN = 1U;
    }
    else
    {
        /* Do nothing */
    }

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Executes a flash command in STIAC mode.
 *
 * @param[in]  CallBack: Callback function during command execution
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
static Common_ResultStatusType Xspi_ExeStiacCmd(const Xspi_CbType CallBack)
{
    volatile uint32         LocalCnt = 0U;
    Common_ResultStatusType Ret = COMMON_ERR;
    Common_ControlStateType Stat;

    /* Trigger flash command */
    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_START_TRIG = 1U;
    Xspi_DisableRegWrite(Stat);

    while (LocalCnt < XSPI_TIMEOUT_WAIT_CNT)
    {
        if (1U == (uint32)(Xspi_RegBfPtr->XSPI_MODE_CFG.XSPI_IDLE_FLAG))
        {
            Ret = COMMON_SUCC;
            break;
        }
        else
        {
            if (CallBack != NULL_PTR)
            {
                CallBack();
            }
            else
            {
                /* Do nothing */
            }
        }
        LocalCnt++;
    }

    return Ret;
}

/**
 * @brief      Triggers a flash command in STIAC mode.
 *
 * @param[in]  None
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully triggered.
 *
 */
static Common_ResultStatusType Xspi_TriggerStiacCmd(void)
{
    Common_ControlStateType Stat;

    /* Trigger flash command */
    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_START_TRIG = 1U;
    Xspi_DisableRegWrite(Stat);

    return COMMON_SUCC;
}

/**
 * @brief      XSPI interrupt handler.
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
static void Xspi_IrqHandler(void)
{
    uint32 IntStatus;
    uint32 IntType;

    /* Read the interrupt status */
    IntStatus = Xspi_RegWPtr->XSPI_INT_RPT_FLAG;
    IntStatus &= Xspi_RegWPtr->XSPI_INT_EN;

    /* Clear all enabled interrupt flag */
    Xspi_RegWPtr->XSPI_INT_RPT_FLAG = IntStatus;

    for (IntType = 0U; IntType < (uint32)XSPI_INT_ALL; IntType++)
    {
        if (0U == Xspi_InterruptMaskTable[IntType])
        {
            continue;
        }
        else
        {
            /* Do nothing */
        }

        if ((IntStatus & Xspi_InterruptMaskTable[IntType]) != 0U)
        {
            if (Xspi_IsrCbFunc[IntType] != NULL_PTR)
            {
                Xspi_IsrCbFunc[IntType]();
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
}

/**
 * @brief      XSPI interrupt function.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Xspi_DriverIrqHandler(void)
{
    Xspi_IrqHandler();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
/** @} end of group Xspi_Private_FunctionDefinition */

/** @defgroup Xspi_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Initializes the XSPI module
 *
 * @param[in]  ConfigPtr:  Pointer to a XSPI configuration structure.
 *
 * @return     None
 *
 */
void Xspi_Init(const Xspi_ConfigType *const ConfigPtr)
{
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    (void)Xspi_EnableRegWrite();

    /* XSPI mode configuration  */
    Xspi_RegBfPtr->XSPI_MODE_CFG.COMMU_MODE_EN = (uint32)ConfigPtr->WorkMode;

    /* Hyper Ram configuration */
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OPCODE_2BYTES_EN = (uint32)ConfigPtr->Opcode2BytesEn;
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.SCLK_DIFF_OUT_EN = (uint32)ConfigPtr->ScklDiffOutEn;

    if (XSPI_OCTAL_CONTROL_MODE == ConfigPtr->SupportControlMode)
    {
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.HYPERBUS_MODE_EN = 0U;
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OSPI_MODE_EN = 1U;
    }
    else if (XSPI_HYPERBUS_CONTROL_MODE == ConfigPtr->SupportControlMode)
    {
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OSPI_MODE_EN = 0U;
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.HYPERBUS_MODE_EN = 1U;
    }
    else
    {
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OSPI_MODE_EN = 0U;
        Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.HYPERBUS_MODE_EN = 0U;
    }

    Xspi_DisableRegWrite(COMMON_DISABLE);
}

/**
 * @brief      Set XSPI controller enable or disable state
 *
 * @param[in]  NewStatus:  enable/disable XSPI controller
 *                          - COMMON_DISABLE: Disable xSPI controller
 *                          - COMMON_ENABLE : Enable xSPI controller
 *
 * @return     None
 *
 * @note       The XSPI_ENABLE_CFG register should be written after
 *             some basic config register already be configured.
 *             When xSPI is disabled, all xSPI input pins are input status.
 */
void Xspi_SetXspiEnable(const Common_ControlStateType NewStatus)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_ENABLE_CFG.XSPI_EN = (uint32)NewStatus;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Config XSPI work mode.
 *
 * @param[in]  WorkMode: XSPI work mode
 *              - XSPI_FLASH_CONTROL_MODE: XSPI work in flash controller mode
 *              - XSPI_COMMU_MODE: XSPI work in communication mode
 *
 * @return     None
 *
 */
void Xspi_ConfigWorkMode(const Xspi_ModeType WorkMode)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_MODE_CFG.COMMU_MODE_EN = (uint32)WorkMode;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Get XSPI work mode.
 *
 * @param[in]  None
 *
 * @return     Xspi_ModeType
 * @retval     XSPI_FLASH_CONTROL_MODE: XSPI work in flash controller mode
 * @retval     XSPI_COMMU_MODE: XSPI work in communication mode
 *
 */
Xspi_ModeType Xspi_GetWorkMode(void)
{
    return (((uint32)Xspi_RegBfPtr->XSPI_MODE_CFG.COMMU_MODE_EN == 0U) ? XSPI_FLASH_CONTROL_MODE
                                                                       : XSPI_COMMU_MODE);
}

/**
 * @brief      XSPI get controller idle flag status
 *
 * @param[in]  none
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET : XSPI controller is not idle.
 * @retval     COMMON_SET : XSPI controller is idle.
 *
 * @note       It is recommended to wait at least 4 cycles of
 *             function clock between getting the XSPI_IDLE_FLAG
 *             bit asserted and switching any configuration field.
 *
 */
Common_FlagStatusType Xspi_GetIdleFlagStatus(void)
{
    return (((uint32)(Xspi_RegBfPtr->XSPI_MODE_CFG.XSPI_IDLE_FLAG) == 0U) ? COMMON_RESET
                                                                          : COMMON_SET);
}

/**
 * @brief      Implements basic configuration for accessing flash device
 *
 * @param[in]  ConfigPtr:  pointer to store basic access configuration
 *
 * @return     None
 *
 * @note       When XSPI_BASE_CFG[BAUD_RATE] is set to 0, XSPI_RDATA_CAP_CFG[RDATA_CAP_DLY]
 *             should be set to 1.
 *             When loopback mode is enabled, XSPI clock polarity and phase should be set to 0.
 *             The XSPI clock phase should be set to 0 when xSPI controller works on DDR mode.
 *
 */
void Xspi_ConfigBasicAccess(const Xspi_BasicAccessConfigType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    Xspi_RegBfPtr->XSPI_BASE_CFG.BAUD_RATE = ConfigPtr->BaudRate;
    Xspi_RegBfPtr->XSPI_BASE_CFG.CLOCK_POLARITY = (uint32)(ConfigPtr->ClkPolarity);
    Xspi_RegBfPtr->XSPI_BASE_CFG.CLOCK_PHASE = (uint32)ConfigPtr->ClkPhase;

    Xspi_RegBfPtr->XSPI_RDATA_CAP_CFG.CLK_LOOPBACK_EN = (uint32)(ConfigPtr->ClkLoopbackEn);
    if (COMMON_ENABLE == ConfigPtr->ClkLoopbackEn)
    {
        Xspi_RegBfPtr->XSPI_RDATA_CAP_CFG.CLK_LOOPBACK_DLY = (uint32)ConfigPtr->ClkLoopbackDelay;
    }
    else
    {
        /* Do nothing */
    }
    Xspi_RegBfPtr->XSPI_RDATA_CAP_CFG.RDATA_CAP_DLY = (uint32)ConfigPtr->RxDataCaptureDelay;
    Xspi_RegBfPtr->XSPI_RDATA_CAP_CFG.TX_DATA_SEND_CYC_DLY = (uint32)ConfigPtr->TxDataSendDelay;

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements basic configuration for flash device transferring
 *
 * @param[in]  ConfigPtr:  pointer to store basic transfer configuration
 *
 * @return     none
 *
 * @note       Command transfer type cannot be set to XSPI_OCTAL_LINE
 *             when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled.
 *
 */
void Xspi_ConfigBasicTransfer(const Xspi_BasicTransConfigType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    Xspi_RegBfPtr->XSPI_TRANS_CFG.ALL_DDR_MODE_EN = (uint32)(ConfigPtr->AllDdrModeEn);
    Xspi_RegBfPtr->XSPI_TRANS_CFG.DTR_MODE_EN = (uint32)(ConfigPtr->DtrModeEn);
    Xspi_RegBfPtr->XSPI_TRANS_CFG.FLASH_PIN_WP_EN = (uint32)(ConfigPtr->FlashPinWriteProtectEn);

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Config all transfer signal delay
 *
 * @param[in]  SignalDelayPtr: all transfer signal delay
 *
 * @return     None
 *
 */
void Xspi_ConfigTransSignalDelay(const Xspi_TransSignalDelayType *const SignalDelayPtr)
{
    Common_ControlStateType Stat;
    COMMON_ASSERT(SignalDelayPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    Xspi_RegBfPtr->XSPI_SIGNAL_DELAY_CFG.TRANS_CS_START_DLY = SignalDelayPtr->CsStartDelay;
    Xspi_RegBfPtr->XSPI_SIGNAL_DELAY_CFG.TRANS_CS_END_DLY = SignalDelayPtr->CsEndDelay;
    Xspi_RegBfPtr->XSPI_SIGNAL_DELAY_CFG.SINGLE_CS_DLY = SignalDelayPtr->SingleCsDelay;
    Xspi_RegBfPtr->XSPI_SIGNAL_DELAY_CFG.DIFF_DEV_CS_DLY = SignalDelayPtr->DiffDevCsDelay;

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Config RWDS function control for oSPI or HyperBus case
 *
 * @param[in]  ConfigPtr: pointer to store RWDS function control configuration
 *
 * @return     None
 *
 */
void Xspi_ConfigRwds(const Xspi_RwdsType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.RWDS_CTRL_EN = (uint32)(ConfigPtr->RwdsDataCaptureEn);
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.RWDS_MASK_EN = (uint32)(ConfigPtr->RwdsDataMaskEn);
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.RWDS_MASK_POLARITY = (uint32)(ConfigPtr->RwdsDataMaskPolarity);

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Reset XSPI flash device chip select configuration
 *
 * @param[in]  none
 *
 * @return     None
 *
 */
void Xspi_ResetDevChipSelect(void)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_BASE_CFG.DEV_SS_SEL = XSPI_NO_CHIP_SEL;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Configure XSPI flash device chip select mode
 *
 * @param[in]  ChipMode: flash chip select mode
 *              - XSPI_ONE_CHIP_SEL: Only one chip select active at a time
 *              - XSPI_MULTI_CHIP_SEL: Device chip directly equal DEV_SS_SEL[3:0]
 *
 * @return     None
 *
 */
void Xspi_ConfigDevChipSelectMode(const Xspi_ChipModeType ChipMode)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_BASE_CFG.DEV_SS_MODE_SEL = (uint32)ChipMode;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Configure XSPI flash device chip select in one-chip mode
 *
 * @param[in]  ChipSel: flash device chip to configure
 *
 * @return     None
 *
 */
void Xspi_ConfigDevOneChipSelect(const Xspi_ChipSelectType ChipSel)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_BASE_CFG.DEV_SS_SEL = (uint32)ChipSel;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Configure XSPI flash device chip select in multi-chip mode
 *
 * @param[in]  ChipSelection: flash device chip to configure in multi-chip mode
 *                            range of 0 ~ 15
 *
 * @return     None
 *
 * @note       Specific chip is selected if corresponding bit is set to 0.
 *             For example, 12(1100b) means chip0 and chip1 are both selected.
 *
 */
void Xspi_ConfigDevMultiChipSelect(const uint8 ChipSelection)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_BASE_CFG.DEV_SS_SEL = (uint32)ChipSelection;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements chip select device size configuration
 *
 * @param[in]  CsDevice: chip select device to configure size
 * @param[in]  DevSize:  device size
 *
 * @return     Only used for AHB address decode
 *
 */
void Xspi_ConfigCsDevSize(const Xspi_ChipSelectDeviceType CsDevice,
                          const Xspi_CsDeviceSizeType     DevSize)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    switch (CsDevice)
    {
        case XSPI_CS0_DEV:
            Xspi_RegBfPtr->XSPI_FLASH_SIZE.CS0_DEV_SIZE = (uint32)DevSize;
            break;

        case XSPI_CS1_DEV:
            Xspi_RegBfPtr->XSPI_FLASH_SIZE.CS1_DEV_SIZE = (uint32)DevSize;
            break;

        case XSPI_CS2_DEV:
            Xspi_RegBfPtr->XSPI_FLASH_SIZE.CS2_DEV_SIZE = (uint32)DevSize;
            break;

        case XSPI_CS3_DEV:
            Xspi_RegBfPtr->XSPI_FLASH_SIZE.CS3_DEV_SIZE = (uint32)DevSize;
            break;

        default:
            /* Do nothing */
            break;
    }
    Xspi_DisableRegWrite(Stat);
}
/**
 * @brief      Set flash write across page boundary break enable/disable state
 *
 * @param[in]  NewStatus:  flash page boundary break enable When flash writes across page boundary
 *                  - COMMON_DISABLE: continue current sequential write
 *                  - COMMON_ENABLE: break current sequential write
 *
 * @return     None
 *
 */
void Xspi_SetPageBreakEnable(const Common_ControlStateType NewStatus)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_FLASH_SIZE.FLASH_PAGE_BRK_EN = (uint32)NewStatus;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements flash write protect configuration
 *
 * @param[in]  ConfigPtr: Pointer to store write protect configuration
 *
 * @return     None
 *
 */
void Xspi_ConfigWriteProtect(const Xspi_WriteProtectConfigType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    if (COMMON_ENABLE == ConfigPtr->WpEnable)
    {
        Xspi_RegBfPtr->XSPI_FLASH_PROT_CFG.FLASH_WR_PROT_EN = 0U;
        Xspi_RegBfPtr->XSPI_FLASH_SIZE.FLASH_BLOCK_BYTES = (uint32)(ConfigPtr->BlockBytes);
        Xspi_RegWPtr->XSPI_FLASH_PROT_LOW = (uint32)(ConfigPtr->WpLowerBlock);
        Xspi_RegWPtr->XSPI_FLASH_PROT_HIGH = (uint32)(ConfigPtr->WpUpperBlock);
        Xspi_RegBfPtr->XSPI_FLASH_PROT_CFG.FLASH_WR_PROT_INV = (uint32)(ConfigPtr->WpInversion);
        Xspi_RegBfPtr->XSPI_FLASH_PROT_CFG.FLASH_WR_PROT_EN = 1U;
    }
    else
    {
        Xspi_RegBfPtr->XSPI_FLASH_PROT_CFG.FLASH_WR_PROT_EN = 0U;
    }

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements configuration for direct write access
 *
 * @param[in]  ConfigPtr: Pointer to the DFAC write access configuration type.
 *
 * @return     Address and data transfer type cannot be set to XSPI_OCTAL_LINE
 *             when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled.
 *
 */
void Xspi_ConfigDfacWrite(const Xspi_DfacWriteAccessConfigType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    uint32                  Opcode2BytesEnable;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    /* Flash page size configuration */
    Xspi_RegBfPtr->XSPI_FLASH_SIZE.FLASH_PAGE_BYTES = (uint32)(ConfigPtr->PageSize);

    /* Address bytes number */
    Xspi_RegBfPtr->XSPI_TRANS_CFG.ADDR_BYTES_NUM = (uint32)(ConfigPtr->AddrBytesNum);

    Xspi_RegBfPtr->XSPI_TRANS_CFG.MODE_BITS_EN = (uint32)(ConfigPtr->ModeBitsEn);
    if (COMMON_ENABLE == ConfigPtr->ModeBitsEn)
    {
        Xspi_RegBfPtr->XSPI_TRANS_CFG.MODE_BITS = (uint32)(ConfigPtr->DfacModeBits);
    }
    else
    {
        /* Do nothing */
    }

    Xspi_RegBfPtr->XSPI_WR_CMD_CFG.WRITE_OPCODE = (uint32)(ConfigPtr->WriteOpcode[0U]);
    Opcode2BytesEnable = Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OPCODE_2BYTES_EN;
    if (1U == Opcode2BytesEnable)
    {
        Xspi_RegBfPtr->XSPI_WR_CMD_CFG.WRITE_OPCODE_UPPER = (uint32)(ConfigPtr->WriteOpcode[1U]);
    }
    else
    {
        /* Do nothing */
    }
    Xspi_RegBfPtr->XSPI_TRANS_CFG.CMD_TRANS_TYPE = (uint32)(ConfigPtr->CmdTransType);
    Xspi_RegBfPtr->XSPI_WR_CMD_CFG.WR_ADDR_TRANS_TYPE = (uint32)(ConfigPtr->AddrTransType);
    Xspi_RegBfPtr->XSPI_WR_CMD_CFG.WR_DATA_TRANS_TYPE = (uint32)(ConfigPtr->DataTransType);
    Xspi_RegBfPtr->XSPI_TRANS_CFG.DUMMY_TRANS_CFG = (uint32)(ConfigPtr->DummyDataInputEn);
    Xspi_RegBfPtr->XSPI_WR_CMD_CFG.WR_DUMM_CLKS_NUM = (uint32)(ConfigPtr->DummyClockCycles);
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.ADDI_DUMMY_CLOCK_EN = (uint32)(ConfigPtr->AddiDummyClockEn);

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Executes a flash write operation in DFAC mode
 *
 * @param[in]  FlashAddr: Flash address where data will be written to.
 * @param[in]  Len: Length of data to be written in bytes.
 * @param[in]  DataPtr: Pointer to the buffer where the write data are stored in.
 * @param[in]  CallBack: Callback function to execute during write access.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Direct write access executes successfully.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 */
Common_ResultStatusType Xspi_DfacWrite(const uint32 FlashAddr, const uint32 Len,
                                       const uint8 *const DataPtr, const Xspi_CbType CallBack)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  Loop;
    COMMON_ASSERT(DataPtr != NULL_PTR);
    COMMON_ASSERT(Len != 0U);

    /* Check xspi controller status */
    if (0U == (uint32)Xspi_RegBfPtr->XSPI_MODE_CFG.XSPI_IDLE_FLAG)
    {
        Ret = COMMON_BUSY;
    }
    else
    {
        for (Loop = 0U; Loop < Len; Loop++)
        {
            if (CallBack != NULL_PTR)
            {
                CallBack();
            }
            else
            {
                /* Do nothing */
            }

            *((uint8 *)((XSPI_REMAP_BASE_ADDR + FlashAddr) + Loop)) = DataPtr[Loop];
        }
    }

    return Ret;
}

/**
 * @brief      Implements configuration for direct read access
 *
 * @param[in]  ConfigPtr: Pointer to the DFAC read access configuration type.
 *
 * @return     Address and data transfer type cannot be set to XSPI_OCTAL_LINE
 *             when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled.
 *
 */
void Xspi_ConfigDfacRead(const Xspi_DfacReadAccessConfigType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    uint32                  Opcode2BytesEnable;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    /* Address bytes number */
    Xspi_RegBfPtr->XSPI_TRANS_CFG.ADDR_BYTES_NUM = (uint32)(ConfigPtr->AddrBytesNum);

    Xspi_RegBfPtr->XSPI_TRANS_CFG.MODE_BITS_EN = (uint32)(ConfigPtr->ModeBitsEn);
    if (COMMON_ENABLE == ConfigPtr->ModeBitsEn)
    {
        Xspi_RegBfPtr->XSPI_TRANS_CFG.MODE_BITS = (uint32)(ConfigPtr->DfacModeBits);
    }
    else
    {
        /* Do nothing */
    }

    Xspi_RegBfPtr->XSPI_RD_CMD_CFG.READ_OPCODE = (uint32)(ConfigPtr->ReadOpcode[0U]);
    Opcode2BytesEnable = Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OPCODE_2BYTES_EN;
    if (1U == Opcode2BytesEnable)
    {
        Xspi_RegBfPtr->XSPI_RD_CMD_CFG.READ_OPCODE_UPPER = (uint32)(ConfigPtr->ReadOpcode[1U]);
    }
    else
    {
        /* Do nothing */
    }
    Xspi_RegBfPtr->XSPI_TRANS_CFG.CMD_TRANS_TYPE = (uint32)(ConfigPtr->CmdTransType);
    Xspi_RegBfPtr->XSPI_RD_CMD_CFG.RD_ADDR_TRANS_TYPE = (uint32)(ConfigPtr->AddrTransType);
    Xspi_RegBfPtr->XSPI_RD_CMD_CFG.RD_DATA_TRANS_TYPE = (uint32)(ConfigPtr->DataTransType);
    Xspi_RegBfPtr->XSPI_TRANS_CFG.DUMMY_TRANS_CFG = (uint32)(ConfigPtr->DummyDataInputEn);
    Xspi_RegBfPtr->XSPI_RD_CMD_CFG.RD_DUMM_CLKS_NUM = (uint32)(ConfigPtr->DummyClockCycles);
    Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.ADDI_DUMMY_CLOCK_EN = (uint32)(ConfigPtr->AddiDummyClockEn);

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Executes a flash read operation in DFAC mode
 *
 * @param[in]  FlashAddr: Flash address where data will be read from.
 * @param[in]  Len: Length of data to be read in bytes.
 * @param[in]  DataPtr: Pointer to the buffer where the read data will be stored in.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Direct read access executes successfully.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 */
Common_ResultStatusType Xspi_DfacRead(const uint32 FlashAddr, const uint32 Len,
                                      uint8 *const DataPtr)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    uint32                  Loop;
    COMMON_ASSERT(DataPtr != NULL_PTR);
    COMMON_ASSERT(Len != 0U);

    /* Check xspi controller status */
    if (0U == (uint32)Xspi_RegBfPtr->XSPI_MODE_CFG.XSPI_IDLE_FLAG)
    {
        Ret = COMMON_BUSY;
    }
    else
    {
        for (Loop = 0U; Loop < Len; Loop++)
        {
            DataPtr[Loop] = *(uint8 *)((XSPI_REMAP_BASE_ADDR + FlashAddr) + Loop);
        }
    }

    return Ret;
}

/**
 * @brief      Set DFAC mode enable or disable state
 *
 * @param[in]  NewStatus:  Set DFAC mode enable/disable
 *                  - COMMON_DISABLE: Disable direct flash access control
 *                  - COMMON_ENABLE : Enable direct flash access control
 *
 * @return     None
 *
 */
void Xspi_SetDfacEnable(const Common_ControlStateType NewStatus)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_DFAC_CFG.DFAC_EN = (uint32)NewStatus;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements AHB remap enable state and address configuration in DFAC mode
 *
 * @param[in]  NewStatus: Disable/enable AHB address remap
 * @param[in]  RemapOffset: Address offset of AHB address remap
 *
 * @return     None
 *
 * @note       The AHB address is remapped to (address+RemapOffset). Config size
 *             can not bigger than XSPI memory map size.
 */
void Xspi_ConfigAhbRemap(const Common_ControlStateType NewStatus, const uint32 RemapOffset)
{
    Common_ControlStateType Stat;
    const uint32            XspiEn = Xspi_RegBfPtr->XSPI_ENABLE_CFG.XSPI_EN;

    Stat = Xspi_EnableRegWrite();
    /* Disable XSPI before */
    Xspi_RegBfPtr->XSPI_ENABLE_CFG.XSPI_EN = 0U;

    Xspi_RegBfPtr->XSPI_DFAC_CFG.AHB_REMAP_EN = (uint32)NewStatus;
    Xspi_RegWPtr->XSPI_REMAP_ADDR = RemapOffset;

    /* Restore XSPI enable status */
    Xspi_RegBfPtr->XSPI_ENABLE_CFG.XSPI_EN = XspiEn;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Set AHB decode enable or disable state in DFAC mode
 *
 * @param[in]  NewStatus:  AHB decode enable
 *                       - COMMON_DISABLE: chip select controlled by DEV_SS_SEL
 *                       - COMMON_ENABLE: chip select controlled by AHB address decode
 *
 * @return     None
 *
 */
void Xspi_SetAhbDecodeEnable(const Common_ControlStateType NewStatus)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_DFAC_CFG.AHB_DECODE_EN = (uint32)NewStatus;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements automatic write enable latch (WEL) and opcode configuration
 *
 * @param[in]  NewStatus: disable/enable WEL command
 *                  - COMMON_DISABLE: enable automatic WEL, controller will
 *                                    automatically send WEL command to flash
 *                                    before write flash operation (in DFAC mode).
 *                  - COMMON_ENABLE: disable automatic WEL
 * @param[in]  WelOpcode: WEL opcode array, refer to flash write enable opcode configuration
 *
 * @return     None
 *
 * @note       If XSPI_HYPERRAM_CFG[OPCODE_2BYTES_EN] is not set, WelOpcode[1] shall not be used.
 *
 */
void Xspi_ConfigAutoWriteEnableLatch(const Common_ControlStateType NewStatus,
                                     const uint8 WelOpcode[XSPI_MAX_OPCODE_LENGTH])
{
    Common_ControlStateType Stat;
    uint32                  Opcode2BytesEnable;

    Stat = Xspi_EnableRegWrite();

    Xspi_RegBfPtr->XSPI_BASE_CFG.AUTO_WEL_DIS = (uint32)NewStatus;
    if (COMMON_DISABLE == NewStatus)
    {
        Xspi_RegBfPtr->XSPI_BASE_CFG.WEL_OPCODE = WelOpcode[0U];
        Opcode2BytesEnable = Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.OPCODE_2BYTES_EN;

        if (1U == Opcode2BytesEnable)
        {
            Xspi_RegBfPtr->XSPI_HYPERRAM_CFG.WEL_OPCODE_UPPER = WelOpcode[1U];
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

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Set XIP mode enable or disable state
 *
 * @param[in]  NewStatus: XIP mode enable control
 *                      - COMMON_DISABLE: Disable XIP mode
 *                      - COMMON_ENABLE : Enable XIP mode, and enter XIP mode directly
 *
 * @return     None
 *
 */
void Xspi_SetXipModeEnable(const Common_ControlStateType NewStatus)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_DFAC_CFG.XIP_MODE_EN = (uint32)NewStatus;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements read command configuration and command execution in STIAC mode
 *
 * @param[in]  ConfigPtr: Pointer to the flash command configuration.
 *
 * @param[out] DataPtr: Pointer to store data to read only in XSPI_CMD_ACT_WAIT action.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed or triggered.
 * @retval     COMMON_ERR: Command execution timeout.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 * @note       For XSPI_CMD_ACT_TRIGGER action mode, user could get the read value through
 *             function Xspi_GetStiacReadData or directly accessing registers XSPI_STIAC_RDATA_LOWER
 *             and XSPI_STIAC_RDATA_UPPER after read command execution completes, which can be
 *             queried by calling function Xspi_GetStiacOngoingStatus.
 */
Common_ResultStatusType Xspi_StiacRead(const Xspi_StiacReadType *const ConfigPtr,
                                       uint32 DataPtr[XSPI_MAX_RDATA_LENGTH])
{
    Common_ResultStatusType Ret;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    /* Check xspi controller status */
    if (0U == (uint32)Xspi_RegBfPtr->XSPI_MODE_CFG.XSPI_IDLE_FLAG)
    {
        Ret = COMMON_BUSY;
    }
    else
    {
        Xspi_ConfigStiacRead(ConfigPtr);
        if (XSPI_CMD_ACT_WAIT == ConfigPtr->Act)
        {
            Ret = Xspi_ExeStiacCmd(ConfigPtr->CallBack);
            DataPtr[0U] = (uint32)Xspi_RegWPtr->XSPI_STIAC_RDATA_LOWER;
            DataPtr[1U] = (uint32)Xspi_RegWPtr->XSPI_STIAC_RDATA_UPPER;
        }
        else
        {
            Ret = Xspi_TriggerStiacCmd();
        }
    }

    return Ret;
}

/**
 * @brief      Implements write command configuration and command execution in STIAC mode
 *
 * @param[in]  ConfigPtr: Pointer to the flash write command configuration.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed or triggered.
 * @retval     COMMON_ERR: Command execution timeout.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 */
Common_ResultStatusType Xspi_StiacWrite(const Xspi_StiacWriteType *const ConfigPtr)
{
    Common_ResultStatusType Ret;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    /* Check xspi controller status */
    if (0U == (uint32)Xspi_RegBfPtr->XSPI_MODE_CFG.XSPI_IDLE_FLAG)
    {
        Ret = COMMON_BUSY;
    }
    else
    {
        Xspi_ConfigStiacWrite(ConfigPtr);
        if (XSPI_CMD_ACT_WAIT == ConfigPtr->Act)
        {
            Ret = Xspi_ExeStiacCmd(ConfigPtr->CallBack);
        }
        else
        {
            Ret = Xspi_TriggerStiacCmd();
        }
    }

    return Ret;
}

/**
 * @brief      Get data read from flash in STIAC mode
 *
 * @param[out]  DataPtr: Pointer to store data to read.
 *
 * @return     None
 *
 */
void Xspi_GetStiacReadData(uint32 DataPtr[XSPI_MAX_RDATA_LENGTH])
{
    DataPtr[0U] = (uint32)Xspi_RegWPtr->XSPI_STIAC_RDATA_LOWER;
    DataPtr[1U] = (uint32)Xspi_RegWPtr->XSPI_STIAC_RDATA_UPPER;
}

/**
 * @brief      Get STIAC on-going flag status
 *
 * @param[in]  none
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: not on-going
 * @retval     COMMON_SET: on-going
 *
 */
Common_FlagStatusType Xspi_GetStiacOngoingStatus(void)
{
    return (((uint32)(Xspi_RegBfPtr->XSPI_STIAC_CFG.STIAC_ONGOING_FLAG) == 0U) ? COMMON_RESET
                                                                               : COMMON_SET);
}

/**
 * @brief      Implements flash write command completion status polling configuration
 *
 * @param[in]  ConfigPtr: Pointer to store flash busy polling configuration
 *
 * @return     None
 *
 */
void Xspi_ConfigCmdCompletionStatusRead(const Xspi_CmdCompleteStatusReadConfigType *const ConfigPtr)
{
    Common_ControlStateType Stat;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);

    Stat = Xspi_EnableRegWrite();

    if (COMMON_DISABLE == ConfigPtr->StatReadDis)
    {
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_OPCODE =
            (uint32)(ConfigPtr->StatReadOpCode);
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_BIT_INDX =
            (uint32)(ConfigPtr->StatReadIndex);
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_POLARITY =
            (uint32)(ConfigPtr->StatReadPolarity);
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_TRUE_NUM =
            (uint32)(ConfigPtr->StatReadTrueNum);
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_CS_DELAY =
            (uint32)(ConfigPtr->StatReadCsDelay);
        Xspi_RegWPtr->XSPI_STATUS_READ_MAX_CYC = (uint32)(ConfigPtr->StatReadMaxCycle);
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_DIS = 0U;
    }
    else
    {
        Xspi_RegBfPtr->XSPI_FLASH_PROG_STATUS.STATUS_READ_DIS = 1U;
    }

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements DMA enable/disable configuration
 *
 * @param[in]  NewStatus: Enable/disable DMA request
 *                   - COMMON_DISABLE: Disable DMA request
 *                   - COMMON_ENABLE : Enable DMA request
 * @return     None
 *
 */
void Xspi_ConfigDma(const Common_ControlStateType NewStatus)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();
    Xspi_RegBfPtr->XSPI_BASE_CFG.DMA_EN = (uint32)NewStatus;
    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Implements FIFO threshold configuration
 *
 * @param[in]  TxFullThreshold: TXFIFO full threshold to generate a TXFIFO not full flag,
 *                              range of 0 ~ 31
 * @param[in]  RxEmptyThreshold: RXFIFO empty threshold to generate a RXFIFO not empty flag,
 *                              range of 0 ~ 31
 *
 * @return     None
 *
 * @note       This function is used to config FIFOs threshold in order to generate
 *             a not full flag and a not empty flag(used for interrupt or DMA request).
 *             This is only used for Communication mode.
 */
void Xspi_ConfigFIFOThreshold(const uint8 TxFullThreshold, const uint8 RxEmptyThreshold)
{
    Common_ControlStateType Stat;

    Stat = Xspi_EnableRegWrite();

    Xspi_RegBfPtr->XSPI_TXFIFO_FULL_THR.TXFIFO_FULL_THR = TxFullThreshold;
    Xspi_RegBfPtr->XSPI_RXFIFO_EMPTY_THR.RXFIFO_EMPTY_THR = RxEmptyThreshold;

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Get RX/TX-FIFO data fill level
 *
 * @param[in]  FifoType: FIFO type to get fill level
 *
 * @return     uint8
 * @retval     0: XSPI RX/TX-FIFO contains no data.
 * @retval     1: XSPI RX/TX-FIFO contains 1 byte data.
 * @retval     ***
 * @retval     32: XSPI RX/TX-FIFO contains 32 bytes data.
 *
 */
uint8 Xspi_GetFifoFillLevel(const Xspi_FifoType FifoType)
{
    uint8 DataFillLvl;

    if (XSPI_TXFIFO == FifoType)
    {
        DataFillLvl = (uint8)(Xspi_RegBfPtr->XSPI_TXFIFO_FULL_THR.TXFIFO_FILL_LVL);
    }
    else
    {
        DataFillLvl = (uint8)(Xspi_RegBfPtr->XSPI_RXFIFO_EMPTY_THR.RXFIFO_FILL_LVL);
    }

    return DataFillLvl;
}

/**
 * @brief      Mask/Unmask specific interrupt type
 *
 * @param[in]  IntType:  Specific interrupt type to mask/unmask
 * @param[in]  IntMask:  Interrupt mask/unmask control
 *
 * @return     None
 *
 */
void Xspi_SetIntMask(const Xspi_IntType IntType, const Common_IntMaskType IntMask)
{
    Common_ControlStateType Stat;
    Stat = Xspi_EnableRegWrite();

    if (COMMON_UNMASK == IntMask)
    {
        Xspi_RegWPtr->XSPI_INT_EN |= Xspi_InterruptMaskTable[IntType];
    }
    else
    {
        Xspi_RegWPtr->XSPI_INT_EN &= (~Xspi_InterruptMaskTable[IntType]);
    }

    Xspi_DisableRegWrite(Stat);
}

/**
 * @brief      Clear specific interrupt flag
 *
 * @param[in]  IntType:  Specific interrupt to clear flag
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Clear specific interrupt flag successfully.
 * @retval     COMMON_ERR : Some error, the selected interrupt flag are not W1C.
 *
 * @note       Some of the XSPI interrupts(XSPI_INT_TXFIFO_WR_FULL,XSPI_INT_TXFIFO_WR_NOT_FULL
 *             XSPI_INT_RXFIFO_WR_FULL,XSPI_INT_RXFIFO_RD_NOT_EMPTY) cannot be cleared by
 *             writing 1 to its flag filed.
 *             Those interrupt flags shall only be automatically cleared after
 *             the specific triggering conditions disappear.
 *
 */
Common_ResultStatusType Xspi_ClearIntFlag(const Xspi_IntType IntType)
{
    Common_ResultStatusType Ret = COMMON_SUCC;
    Common_ControlStateType Stat;
    Stat = Xspi_EnableRegWrite();

    switch (IntType)
    {
        /* The following interrupt flag types cannot not be cleared by writing 1. */
        case XSPI_INT_TXFIFO_WR_FULL:
        case XSPI_INT_TXFIFO_WR_NOT_FULL:
        case XSPI_INT_RXFIFO_WR_FULL:
        case XSPI_INT_RXFIFO_RD_NOT_EMPTY:
            Ret = COMMON_ERR;
            break;

        default:
            Xspi_RegWPtr->XSPI_INT_RPT_FLAG = Xspi_InterruptMaskTable[IntType];
            break;
    }

    Xspi_DisableRegWrite(Stat);
    return Ret;
}

/**
 * @brief      Get specific interrupt flag status
 *
 * @param[in]  IntType:  Specific interrupt type to get status.
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: Specific interrupt flag is not set.
 * @retval     COMMON_SET  : Specific interrupt flag is set.
 *
 * @note       If the parameter IntType is passed with XSPI_INT_ALL, when no
 *             interrupt flag is set, this function shall return with COMMON_RESET.
 *             If at least one interrupt flag is set, the function shall return
 *             with COMMON_SET.
 *
 */
Common_FlagStatusType Xspi_GetIntStatus(const Xspi_IntType IntType)
{
    return ((0U == ((uint32)Xspi_RegWPtr->XSPI_INT_RPT_FLAG & Xspi_InterruptMaskTable[IntType]))
                ? COMMON_RESET
                : COMMON_SET);
}

/**
 * @brief      Install interrupt call back function
 *
 * @param[in]  IntType: Select interrupt type.
 * @param[in]  CbFun:  Pointer to callback function.
 *
 * @return     None
 *
 * @note       The parameter IntType should not be passed with XSPI_INT_ALL.
 *
 */
void Xspi_InstallCallbackFunc(const Xspi_IntType IntType, Isr_CbFuncType *const CbFun)
{
    if (IntType < XSPI_INT_ALL)
    {
        Xspi_IsrCbFunc[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Xspi_Public_FunctionDefinition */

/** @} end of group XSPI */

/** @} end of group Z20K148MS_Peripheral_Driver */
