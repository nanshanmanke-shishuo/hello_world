/**************************************************************************************************/
/**
 * @file      : Sent_Drv.c
 * @brief     : SENT module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "Sent_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SENT
 *  @{
 */

/** @defgroup Sent_Private_MacroDefinition
 *  @{
 */

/**
 *  @brief SENT array limit declaration marco
 */
#define SENT_VALUE_SIXTEEN            (16U)
#define SENT_VALUE_MASK_VALID_BIT     (0x00007FFFU)
#define SENT_VALUE_INT_STATUS_VALID   (0x7FFF0000U)
#define SENT_VALUE_LOW_SIXTEEN_BIT    (0xFFFFU)
#define SENT_VALUE_LOW_FOUR_BIT_VALID (0xFU)
#define SENT_VALUE_TWO                (2U)
#define SENT_VALUE_THREE              (3U)
#define SENT_FAST_NIBBLE_DATA_MAX_NUM (6U)
/**
 * @brief Defines register write access unlock value
 */
#define SENT_DRV_REG_WRITE_ACCESS_UNLOCK (0x2U)

/**
 * @brief Defines register write access lock value
 */
#define SENT_DRV_REG_WRITE_ACCESS_LOCK (0xBC0156D9U)
#define SENT_UNLOCK_KEY                (0x5FDC9E18U) /*!< SENT Unlock Key */

#define SENT_CHANNEL_NUM (4U)

/** @} end of group Sent_Private_MacroDefinition*/

/** @defgroup Sent_Private_TypeDefinition
 * @{
 */

/** @} end of group Sent_Private_TypeDefinition */

/** @defgroup Sent_Private_VariableDefinition
 *  @{
 */

static Reg_Sent_BfType *const Sent_RegBfPtr[SENT_INSTANCE_NUM] = {
    (Reg_Sent_BfType *)SENT0_BASE_ADDR, /*!< SENT 0 base address */
    (Reg_Sent_BfType *)SENT1_BASE_ADDR  /*!< SENT 1 base address */
};

static Reg_Sent_WType *const Sent_RegWPtr[SENT_INSTANCE_NUM] = {
    (Reg_Sent_WType *)SENT0_BASE_ADDR, /*!< SENT 0 base address */
    (Reg_Sent_WType *)SENT1_BASE_ADDR  /*!< SENT 1 base address */
};

/**
 *  @brief SENT ISR callback function pointer array
 */
static Sent_CbFuncType *Sent_IsrCb[SENT_INT_ALL] = {
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};

/**
 * @brief SENT global time stamp counter overflow ISR callback function pointer
 */
static Sent_TscoCbFuncType *Sent_TscoIsrCb = NULL_PTR;

/** @} end of group Sent_Private_VariableDefinition */

/** @defgroup Sent_Global_VariableDefinition
 * @{
 */

/** @} end of group Sent_Global_VariableDefinition */

/** @defgroup Sent_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean Sent_UnlockRegAccess(const Sent_IdType SentId);
LOCAL_INLINE void    Sent_LockRegAccess(const Sent_IdType SentId, const boolean SavedUnlockResult);
static void          Sent_IntHandler(const Sent_IdType SentId, const Sent_ChannelType ChannelId);
static void          Sent_TscoIntHandler(const Sent_IdType SentId);
void                 Sent0_DriverIrqHandler(void);
void                 Sent1_DriverIrqHandler(void);

/** @} end of group Sent_Private_FunctionDeclaration */

/** @defgroup Sent_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     This function unlocks SENT registers if write access is not allowed.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Sent_UnlockRegAccess(const Sent_IdType SentId)
{
    boolean                Ret = FALSE;
    Reg_Sent_BfType *const SentBfPtr = Sent_RegBfPtr[SentId];

    /* check if write access of SENT register is locked or not */
    if (SENT_DRV_REG_WRITE_ACCESS_UNLOCK != (uint32)SentBfPtr->SENT_GLB_CTRL.REGLOCK)
    {
        /* unlock write access */
        SentBfPtr->SENT_LOCK_KEY.SKEY = SENT_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do Nothing */
    }
    return Ret;
}

/**
 * @brief     This function locks the write access of SENT registers.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Sent_LockRegAccess(const Sent_IdType SentId, const boolean SavedUnlockResult)
{
    Reg_Sent_BfType *const SentBfPtr = Sent_RegBfPtr[SentId];
    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        SentBfPtr->SENT_LOCK_KEY.SKEY = SENT_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do Nothing */
    }
}

/**
 * @brief      SENT channel interrupt handler.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     none.
 *
 */
static void Sent_IntHandler(const Sent_IdType SentId, const Sent_ChannelType ChannelId)
{
    uint32 IntStatus;
    uint32 IntMaskStatus;
    uint32 IntType;
    uint32 RegValue;

    Reg_Sent_WType *const SentWPtr = Sent_RegWPtr[SentId];

    /* Get interrupt register value */
    RegValue = SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH;
    /* Get the interrupt status, Only check enabled interrupts */
    IntStatus = RegValue & (RegValue >> SENT_VALUE_SIXTEEN);
    IntMaskStatus = RegValue & (RegValue << SENT_VALUE_SIXTEEN);
    /* Clear the interrupt */
    SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH =
        IntMaskStatus | (RegValue & SENT_VALUE_MASK_VALID_BIT);

    for (IntType = (uint32)SENT_INT_DRO; IntType < (uint32)SENT_INT_ALL; IntType++)
    {
        if (((IntStatus & ((uint32)0x1U << IntType))) != 0U)
        {
            if (Sent_IsrCb[IntType] != NULL_PTR)
            {
                Sent_IsrCb[IntType](SentId, ChannelId);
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
 * @brief      SENT time stamp counter overflow interrupt handler.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
static void Sent_TscoIntHandler(const Sent_IdType SentId)
{
    Reg_Sent_BfType *const SentBfPtr = Sent_RegBfPtr[SentId];

    if ((uint32)SentBfPtr->SENT_GLB_CTRL.TSCOF != 0U)
    {
        /* Clear the interrupt */
        SentBfPtr->SENT_GLB_CTRL.TSCOF = 1U;
        if (Sent_TscoIsrCb != NULL_PTR)
        {
            Sent_TscoIsrCb(SentId);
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
 * @brief  SENT0 IRQ handler.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void Sent0_DriverIrqHandler(void)
{
    uint32 ChannelId;
    for (ChannelId = (uint32)SENT_CHANNEL_0; ChannelId < (uint32)SENT_CHANNEL_NUM; ChannelId++)
    {
        Sent_IntHandler(SENT_ID_0, (Sent_ChannelType)ChannelId);
    }
    Sent_TscoIntHandler(SENT_ID_0);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SENT1 IRQ handler.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void Sent1_DriverIrqHandler(void)
{
    uint32 ChannelId;
    for (ChannelId = (uint32)SENT_CHANNEL_0; ChannelId < (uint32)SENT_CHANNEL_NUM; ChannelId++)
    {
        Sent_IntHandler(SENT_ID_1, (Sent_ChannelType)ChannelId);
    }
    Sent_TscoIntHandler(SENT_ID_1);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Sent_Private_FunctionDefinition */

/** @defgroup Sent_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Install channel callback function.
 *
 * @param[in]  IntType: select the interrupt. SENT_INT_ALL is invalid.
 * @param[in]  CbFun: pointer to callback function. callback function should have two parameters of
 *                    (Sent_IdType,Sent_ChannelType) type.
 *
 * @return     None.
 *
 */
void Sent_InstallCallBackFunc(const Sent_IntType IntType, Sent_CbFuncType *const CbFun)
{
    if (IntType < SENT_INT_ALL)
    {
        Sent_IsrCb[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Install time stamp counter overflow callback function.
 *
 * @param[in]  CbFun: pointer to callback function. callback function should have one parameter of
 *                    Sent_IdType type.
 *
 * @return     None.
 *
 */
void Sent_InstallTscoCallBackFunc(Sent_TscoCbFuncType *const CbFun)
{
    Sent_TscoIsrCb = CbFun;
}

/**
 * @brief      Initialize SENT channel.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  ChannelConfig: Pointer to a SENT channel configuration structure.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: initialized successfully.
 * @retval     COMMON_ERR: parameter ChannelConfig is null pointer.
 *
 */
Common_ResultStatusType Sent_InitChannel(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                         const Sent_ChannelConfigType *const ChannelConfig)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;
    Reg_Sent_BfType        *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));
    SentBfPtr = Sent_RegBfPtr[SentId];

    if (NULL_PTR != ChannelConfig)
    {
        /* Unlock write protection */
        (void)Sent_UnlockRegAccess(SentId);
        /* Enable or disable SPC output mode */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.SPCEN = (uint32)ChannelConfig->SpcModeCmd;
        /* Set Time Base Prescale Divider Updates Automatically Disabled */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.TBACD =
            (uint32)ChannelConfig->TimePreDivDisable;
        /* Set polarity */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.POLC = (uint32)ChannelConfig->Polarity;
        /* Set fast data nibbler number */
        if (((uint32)ChannelConfig->FdNibbleNumber >= 1U) &&
            ((uint32)ChannelConfig->FdNibbleNumber <= SENT_FAST_NIBBLE_DATA_MAX_NUM))
        {
            SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FDNB =
                (uint32)ChannelConfig->FdNibbleNumber;
        }
        else
        {
            RetVal = COMMON_ERR;
        }
        /* Set serial message mode */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.SMM = (uint32)ChannelConfig->SmMode;
        /* Enable or disable fast data CRC check */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FCRCC = 1U - (uint32)ChannelConfig->FdCrcCheck;
        /* Enable or disable serial message CRC check */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.SCRCC = 1U - (uint32)ChannelConfig->SmCrcCheck;
        /* Set Status and Communication Nibble of Fast data is included in CRC calculation or not */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FSCNE =
            (uint32)ChannelConfig->StatusNibbleCrcCmd;
        /* Set the mode Status and Communication Nibble of Fast data used in CRC calculation */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FSCRCMD =
            (uint32)ChannelConfig->StatusNibbleCrcMode;
        /* Set CRC check method */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.CRC4M = (uint32)ChannelConfig->CrcCheckMethod;
        /* Set frame check mode for successive calibration pulses */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FCM = (uint32)ChannelConfig->FrameCheckMode;
        /* Enable or disable pause pulse */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.PPE = (uint32)ChannelConfig->PausePulseEn;
        /* Enable or disable fixed tick length in a frame */
        SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FTLE = (uint32)ChannelConfig->FixedTickLenEn;
        /* Lock write protection */
        Sent_LockRegAccess(SentId, TRUE);
    }
    else
    {
        RetVal = COMMON_ERR;
    }
    return RetVal;
}

/**
 * @brief      Enable SENT channel.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     None.
 *
 */
void Sent_EnableChannel(const Sent_IdType SentId, const Sent_ChannelType ChannelId)
{
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);

    SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.CHEN = 1U;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Disable SENT channel.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     None.
 *
 */
void Sent_DisableChannel(const Sent_IdType SentId, const Sent_ChannelType ChannelId)
{
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);

    SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.CHEN = SENT_VALUE_TWO;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Enable SENT module.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
void Sent_Enable(const Sent_IdType SentId)
{
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SentBfPtr->SENT_GLB_CTRL.MOEN = 1U;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Disable SENT module.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
void Sent_Disable(const Sent_IdType SentId)
{
    /* Unlock write protection */
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SentBfPtr->SENT_GLB_CTRL.MOEN = SENT_VALUE_TWO;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Enable or disable the SENT DMA.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  SmDmaReqEn: Serial message DMA request enable.
 * @param[in]  FdDmaReqEn: Fast data DMA request enable.
 *
 * @return     None.
 */
void Sent_EnableDma(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                    const Common_ControlStateType SmDmaReqEn,
                    const Common_ControlStateType FdDmaReqEn)
{
    /* Unlock write protection */
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.SDMAREN = (uint32)SmDmaReqEn;
    SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FDMAREN = (uint32)FdDmaReqEn;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Config Clock Divider.
 *             SENT_TBPS divider is recommended to be DIV_PRO
 *             SENT_SPCK divider is recommended to generate 4MHz SPC clock
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  Clock: Clock type
 * @param[in]  Divider: Divider for target clock type
 *                      for SENT_TICK, valid range is [1, 128].
 *                      for SENT_SPCK, valid range is [1, 128].
 *                      for SENT_TBPS, valid range is [1, 256].
 *                      Do nothing if invalid value is given.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: config clock divider successfully.
 * @retval     COMMON_ERR: input parameter is invalid.
 *
 */
Common_ResultStatusType Sent_SetClockDivider(const Sent_IdType      SentId,
                                             const Sent_ChannelType ChannelId,
                                             const Sent_ClockType Clock, const uint32 Divider)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;
    Reg_Sent_BfType        *SentBfPtr;
    boolean                 GlobalUnlockResult;
    const uint32            DivMaxVal[SENT_VALUE_THREE] = {128U, 128U, 256U};
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    if ((uint32)Clock <= (uint32)SENT_TBPS)
    {
        if ((Divider >= 1U) && (Divider <= DivMaxVal[Clock]))
        {
            switch (Clock)
            {
                case SENT_TICK:
                    SentBfPtr->SENT_CFG0[ChannelId].SENT_CKDIV_CH.TICKDIV = Divider - 1U;
                    break;
                case SENT_SPCK:
                    SentBfPtr->SENT_CFG0[ChannelId].SENT_CKDIV_CH.SPCKDIV = Divider - 1U;
                    break;
                default: /* SENT_TBPS */
                    SentBfPtr->SENT_CFG0[ChannelId].SENT_CKDIV_CH.TBPSDIV = Divider - 1U;
                    break;
            }
        }
        else
        {
            RetVal = COMMON_ERR;
        }
    }
    else
    {
        RetVal = COMMON_ERR;
    }
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
    return RetVal;
}

/**
 * @brief      SENT SPC output software trigger.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     None.
 *
 */
void Sent_TriggerSpcSwOutput(const Sent_IdType SentId, const Sent_ChannelType ChannelId)
{
    /* Unlock write protection */
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.SPCTG = 1U;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Config SENT timeout count value.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  CountValue: Timeout count value.
 *                        - 0: timeout function is disabled.
 *                        - >0: when the valid edge of calibration pulse is detected, the time-limit
 *                              counter is reset to 0 and count up. If the time-limit counter counts
 *                              to CountValue when SENT module is enabled, the data receive overtime
 *                              flag is set.
 *
 * @return     None.
 *
 */
void Sent_ConfigTimeoutValue(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                             const uint32 CountValue)
{
    /* Unlock write protection */
    boolean          GlobalUnlockResult;
    Reg_Sent_BfType *SentBfPtr;

    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SentBfPtr->SENT_CFG0[ChannelId].SENT_TMOT_CNT_CH.TMOTMAX = CountValue;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}
/**
 * @brief      Get Timeout value
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     timeout value.
 *
 */
uint32 Sent_GetTimeoutValue(const Sent_IdType SentId, const Sent_ChannelType ChannelId)
{
    uint32                 CountValue;
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    CountValue = SentBfPtr->SENT_CFG0[ChannelId].SENT_TMOT_CNT_CH.TMOTMAX;
    return CountValue;
}

/**
 * @brief      Filter Count Number of Input Signal
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  Num: Max filter counter number.
 *                      000h: Not filter, only synchronize.
 *                      001h-1FFh: The signal is filtered using FLTNUM as
 *                                  the filter counter max number.
 *
 * @return     None.
 *
 */
void Sent_ConfigFilterNum(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                          const uint32 Num)
{
    Reg_Sent_BfType *SentBfPtr;
    /* Unlock write protection */
    boolean GlobalUnlockResult;

    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));
    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SentBfPtr->SENT_CFG0[ChannelId].SENT_FLT_NUM_CH.FLTNUM = Num;
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Config channel n SPC mode. Config channel n SPC mode.
 *             For more information please refer to reference manual.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  PulseLength: The whole output length
 * @param[in]  ValidLevelLength: The valid level output length
 * @param[in]  DelayLength: The delay counter counts using SPC divided clock, valid range is 0-2047.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: config clock divider successfully.
 * @retval     COMMON_ERR: input parameter is invalid.
 *
 */
Common_ResultStatusType Sent_ConfigSpcOutputLength(const Sent_IdType      SentId,
                                                   const Sent_ChannelType ChannelId,
                                                   const uint32           PulseLength,
                                                   const uint32           ValidLevelLength,
                                                   const uint32           DelayLength)
{
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_Sent_BfType        *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];

    if (PulseLength > ValidLevelLength)
    {
        /* Unlock write protection */
        const boolean GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
        SentBfPtr->SENT_CFG0[ChannelId].SENT_SPC_CFG_CH.SPCWL = PulseLength;
        SentBfPtr->SENT_CFG0[ChannelId].SENT_SPC_CFG_CH.VLOL = ValidLevelLength;
        SentBfPtr->SENT_CFG0[ChannelId].SENT_SPC_CFG_CH.TGDLY = DelayLength;
        ReturnValue = COMMON_SUCC;
        /* Lock write protection */
        Sent_LockRegAccess(SentId, GlobalUnlockResult);
    }
    else
    {
        /* Do Nothing*/
    }
    return ReturnValue;
}

/**
 * @brief      Mask/Unmask specified interrupt type.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  IntType:  Specified interrupt type.
 *                - SENT_INT_DRO
 *                - SENT_INT_FDO
 *                - SENT_INT_FDR
 *                - SENT_INT_FDNNE
 *                - SENT_INT_FCRCE
 *                - SENT_INT_NPE
 *                - SENT_INT_SMDR
 *                - SENT_INT_SMDO
 *                - SENT_INT_SCRCE
 *                - SENT_INT_SMDVE
 *                - SENT_INT_SCCR
 *                - SENT_INT_CPLVE
 *                - SENT_INT_CPLE
 *                - SENT_INT_CPLDG
 *                - SENT_INT_RVE
 *                - SENT_INT_ALL
 * @param[in]  IntMask:  Interrupt mask/unmask type.
 *                - COMMON_UNMASK: 0
 *                - COMMON_MASK: 1
 *
 * @return     None.
 *
 */
void Sent_MaskChannelInt(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                         const Sent_IntType IntType, const Common_IntMaskType IntMask)
{
    uint32          RegValue;
    Reg_Sent_WType *SentWPtr;
    /* Unlock write protection */
    boolean GlobalUnlockResult;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentWPtr = Sent_RegWPtr[SentId];
    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    if (SENT_INT_ALL == IntType)
    {
        if (COMMON_MASK == IntMask)
        {
            SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH = 0U;
        }
        else
        {
            SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH = SENT_VALUE_MASK_VALID_BIT;
        }
    }
    else
    {
        if (COMMON_MASK == IntMask)
        {
            SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH &=
                ((~((uint32)0x1U << (uint32)IntType)) & SENT_VALUE_LOW_SIXTEEN_BIT);
        }
        else
        {
            RegValue = SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH;
            RegValue |= ((uint32)0x1U << (uint32)IntType);
            RegValue &= SENT_VALUE_LOW_SIXTEEN_BIT;
            SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH = RegValue;
        }
    }
    /* Lock write protection */
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Clear Interrupt Flag
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  IntType:  Specified interrupt type.
 *                - SENT_INT_DRO
 *                - SENT_INT_FDO
 *                - SENT_INT_FDR
 *                - SENT_INT_FDNNE
 *                - SENT_INT_FCRCE
 *                - SENT_INT_NPE
 *                - SENT_INT_SMDR
 *                - SENT_INT_SMDO
 *                - SENT_INT_SCRCE
 *                - SENT_INT_SMDVE
 *                - SENT_INT_SCCR
 *                - SENT_INT_CPLVE
 *                - SENT_INT_CPLE
 *                - SENT_INT_CPLDG
 *                - SENT_INT_RVE
 *                - SENT_INT_ALL
 *
 * @return     None.
 *
 */
void Sent_ClearChannelInt(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                          const Sent_IntType IntType)
{
    uint32          RegValue;
    Reg_Sent_WType *SentWPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentWPtr = Sent_RegWPtr[SentId];
    RegValue = SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH;
    if (SENT_INT_ALL == IntType)
    {
        RegValue |= SENT_VALUE_INT_STATUS_VALID;
    }
    else
    {
        RegValue &=
            (((uint32)0x1U << ((uint32)IntType + SENT_VALUE_SIXTEEN)) | SENT_VALUE_LOW_SIXTEEN_BIT);
    }
    SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH = RegValue;
}

/**
 * @brief      Get Interrupt Flag
 *             Note that interrupt flag of SENT_INT_ALL is undefined and meaningless.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  IntType:  Specified interrupt type.
 *                - SENT_INT_DRO
 *                - SENT_INT_FDO
 *                - SENT_INT_FDR
 *                - SENT_INT_FDNNE
 *                - SENT_INT_FCRCE
 *                - SENT_INT_NPE
 *                - SENT_INT_SMDR
 *                - SENT_INT_SMDO
 *                - SENT_INT_SCRCE
 *                - SENT_INT_SMDVE
 *                - SENT_INT_SCCR
 *                - SENT_INT_CPLVE
 *                - SENT_INT_CPLE
 *                - SENT_INT_CPLDG
 *                - SENT_INT_RVE
 *
 * @return     Common_FlagStatusType: interrupt status.
 * @retval     COMMON_SET: specific interrupt status is set
 * @retval     COMMON_RESET: specific interrupt status is reset
 *
 */
Common_FlagStatusType Sent_GetChannelIntFlag(const Sent_IdType      SentId,
                                             const Sent_ChannelType ChannelId,
                                             const Sent_IntType     IntType)
{
    uint32                IntBitStatus;
    const Reg_Sent_WType *SentWPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));
    COMMON_ASSERT((uint32)(IntType) < (uint32)SENT_INT_ALL);

    SentWPtr = Sent_RegWPtr[SentId];

    IntBitStatus = ((SentWPtr->SENT_CFG0[ChannelId].SENT_INTCTRL_CH) &
                    (1UL << ((uint32)IntType + SENT_VALUE_SIXTEEN)));
    return ((0U == IntBitStatus) ? COMMON_RESET : COMMON_SET);
}

/**
 * @brief      Get Clock Divider Value
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  ValueType: value type
 *             - SENT_CURRENT_VALUE: get clock divide value if calibration pulse tick length of
 *                                   current fast data is not equal to 56
 *             - SENT_PREVIOUS_VALUE: get clock divide value if calibration pulse tick length of
 *                                   previous fast data is not equal to 56
 *
 * @return     Clock Divide Value.
 *
 */
uint32 Sent_GetChannelClkDivVal(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                const Sent_ClockDivideValueType ValueType)
{
    uint32                 RetVal;
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    if (SENT_CURRENT_VALUE == ValueType)
    {
        RetVal = SentBfPtr->SENT_CFG0[ChannelId].SENT_SAM_CH.CKDC;
    }
    else
    {
        RetVal = SentBfPtr->SENT_CFG0[ChannelId].SENT_SAM_CH.CKDP;
    }
    return RetVal;
}

/**
 * @brief      Get SPC Pulse Output Mode Flag
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     SPC Pulse Output Mode Flag.
 * @retval     COMMON_SET: the data pin is in output mode
 * @retval     COMMON_RESET: the data pin is not in output mode
 *
 */
Common_FlagStatusType Sent_GetChannelPulseOutputFlag(const Sent_IdType      SentId,
                                                     const Sent_ChannelType ChannelId)
{
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    return (Common_FlagStatusType)(SentBfPtr->SENT_CFG0[ChannelId].SENT_SAM_CH.POCF);
}

/**
 * @brief      Get Calibration Pulse Length or Fast Data Length. Software can calculate the ratio of
 *             calibration pulse to message length according to calibration pulse length and fast
 *             data length when fixed message length is used.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  LenType: length type
 *             - SENT_CALIBRA_PULSE_LENGTH: to get calibration pulse length
 *             - SENT_FAST_DATA_LENGTH: to get fast data length
 *
 * @return     Calibration Pulse Length or Fast Data Length.
 *
 * @note       Calibration Pulse Length or Fast Data Length is valid only in SENT mode.
 *             When working in SPC mode, this field is always 0.
 */
uint32 Sent_GetChannelFdOrCpLength(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                   const Sent_LengthType LenType)
{
    uint32                 RetVal;
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    if (SENT_CALIBRA_PULSE_LENGTH == LenType)
    {
        RetVal = SentBfPtr->SENT_CFG1[ChannelId].SENT_CPL_CH.CPL;
    }
    else
    {
        RetVal = (SentBfPtr->SENT_CFG1[ChannelId].SENT_FDL_CH.FDL);
    }
    return RetVal;
}
/**
 * @brief      Get Fast Message Data
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[out] FastDataMessage: pointer of structure to store fast data
 *
 * @return     None.
 *
 */
void Sent_GetChannelFastMessageData(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                    Sent_FastDataInfoType *const FastDataMessage)
{
    uint32                 DataNibbleIndex;
    uint32                 FastDataNum;
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));
    COMMON_ASSERT((FastDataMessage) != NULL_PTR);

    SentBfPtr = Sent_RegBfPtr[SentId];

    FastDataMessage->CrcData = SentBfPtr->SENT_CFG1[ChannelId].SENT_FD_CH.FCRC;
    FastDataNum = SentBfPtr->SENT_CFG0[ChannelId].SENT_CFG_CH.FDNB;
    for (DataNibbleIndex = 0U; DataNibbleIndex < FastDataNum; DataNibbleIndex++)
    {
        FastDataMessage->FastNibbleData[DataNibbleIndex] =
            ((uint32)SentBfPtr->SENT_CFG1[ChannelId].SENT_FD_CH.FND >>
             (DataNibbleIndex << SENT_VALUE_TWO)) &
            SENT_VALUE_LOW_FOUR_BIT_VALID;
    }
    FastDataMessage->StatusCommunicationData = SentBfPtr->SENT_CFG1[ChannelId].SENT_FD_CH.FSAC;
}

/**
 * @brief      Get Time Stamp. This records the time stamp counter captured number when the valid
 *             defined edge of fast data or serial message is happened.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  TimeStamp: Select time stamp type
 *             - SENT_FAST_DATA: to get fast data time stamp
 *             - SENT_SERIAL_MESSAGE: to get serial message time stamp
 *
 * @return     uint32: time stamp counter value.
 *
 */
uint32 Sent_GetChannelTimeStamp(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                const Sent_TimeStampType TimeStamp)
{
    uint32                 RetVal;
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];

    if (SENT_FAST_DATA == TimeStamp)
    {
        RetVal = SentBfPtr->SENT_CFG1[ChannelId].SENT_FTS_CH.FTS;
    }
    else
    {
        RetVal = SentBfPtr->SENT_CFG1[ChannelId].SENT_STS_CH.STS;
    }
    return RetVal;
}

/**
 * @brief      Get Serial Message Data
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[out] SerialDataMessage: pointer of structure to store serial message data
 *
 * @return     None.
 *
 */
void Sent_GetChannelSerialMessageData(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                      Sent_SerialMessageInfoType *const SerialDataMessage)
{
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));
    COMMON_ASSERT((SerialDataMessage) != NULL_PTR);
    SentBfPtr = Sent_RegBfPtr[SentId];

    SerialDataMessage->CrcNibbleData = SentBfPtr->SENT_CFG1[ChannelId].SENT_SD_CH.SCRC;
    SerialDataMessage->ConfigBit = SentBfPtr->SENT_CFG1[ChannelId].SENT_SD_CH.SMCB;
    SerialDataMessage->MessageIdAndData = SentBfPtr->SENT_CFG1[ChannelId].SENT_SD_CH.IDAD;
}

/**
 * @brief      Check the mirror register is same as target register or not.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  MirrorType: register and mirror register to be check
 *             - SENT_FAST_DATA_TIME_STAMP_M: check register SENT_FTS_CH
 *             - SENT_CALIBRATION_PULSE_LENGTH_M: check register SENT_CPL_CH
 *             - SENT_FAST_DATA_LENGTH_M: check register SENT_FDL_CH
 *             - SENT_FAST_MESSAGE_DATA_M: check register SENT_FD_CH
 *             - SENT_SERIAL_MESSAGE_TIME_STAMP_M: check register SENT_STS_CH
 *             - SENT_SERIAL_MESSAGE_DATA_M: check register SENT_SD_CH
 *             - SENT_MIRROR_TYPE_ALL: check all register above
 *
 * @return     Common_ResultStatusType: check result
 * @retval     COMMON_SUCC: the mirror register is same as target register.
 * @retval     COMMON_ERR: error occurred, the mirror register is not same as target register.
 *
 */
Common_ResultStatusType Sent_CheckMirrorFun(const Sent_IdType      SentId,
                                            const Sent_ChannelType ChannelId,
                                            const Sent_MirrorType  MirrorType)
{
    Common_ResultStatusType RetVal = COMMON_ERR;
    const Reg_Sent_WType   *SentWPtr;
    uint32                  RegValueTable[SENT_MIRROR_TYPE_ALL];
    uint32                  MirrorRegValueTable[SENT_MIRROR_TYPE_ALL];

    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentWPtr = Sent_RegWPtr[SentId];

    RegValueTable[SENT_FAST_DATA_TIME_STAMP_M] = SentWPtr->SENT_CFG1[ChannelId].SENT_FTS_CH;
    MirrorRegValueTable[SENT_FAST_DATA_TIME_STAMP_M] = SentWPtr->SENT_CFG2[ChannelId].SENT_FTSMR_CH;

    RegValueTable[SENT_CALIBRATION_PULSE_LENGTH_M] = SentWPtr->SENT_CFG1[ChannelId].SENT_CPL_CH;
    MirrorRegValueTable[SENT_CALIBRATION_PULSE_LENGTH_M] =
        SentWPtr->SENT_CFG2[ChannelId].SENT_CPLMR_CH;

    RegValueTable[SENT_FAST_DATA_LENGTH_M] = SentWPtr->SENT_CFG1[ChannelId].SENT_FDL_CH;
    MirrorRegValueTable[SENT_FAST_DATA_LENGTH_M] = SentWPtr->SENT_CFG2[ChannelId].SENT_FDLMR_CH;

    RegValueTable[SENT_FAST_MESSAGE_DATA_M] = SentWPtr->SENT_CFG1[ChannelId].SENT_FD_CH;
    MirrorRegValueTable[SENT_FAST_MESSAGE_DATA_M] = SentWPtr->SENT_CFG2[ChannelId].SENT_FDMR_CH;

    RegValueTable[SENT_SERIAL_MESSAGE_TIME_STAMP_M] = SentWPtr->SENT_CFG1[ChannelId].SENT_STS_CH;
    MirrorRegValueTable[SENT_SERIAL_MESSAGE_TIME_STAMP_M] =
        SentWPtr->SENT_CFG2[ChannelId].SENT_STSMR_CH;

    RegValueTable[SENT_SERIAL_MESSAGE_DATA_M] = SentWPtr->SENT_CFG1[ChannelId].SENT_SD_CH;
    MirrorRegValueTable[SENT_SERIAL_MESSAGE_DATA_M] = SentWPtr->SENT_CFG2[ChannelId].SENT_SDMR_CH;

    if (SENT_MIRROR_TYPE_ALL == MirrorType)
    {
        if ((RegValueTable[SENT_FAST_DATA_TIME_STAMP_M] ==
             MirrorRegValueTable[SENT_FAST_DATA_TIME_STAMP_M]) &&
            (RegValueTable[SENT_CALIBRATION_PULSE_LENGTH_M] ==
             MirrorRegValueTable[SENT_CALIBRATION_PULSE_LENGTH_M]) &&
            (RegValueTable[SENT_FAST_DATA_LENGTH_M] ==
             MirrorRegValueTable[SENT_FAST_DATA_LENGTH_M]) &&
            (RegValueTable[SENT_FAST_MESSAGE_DATA_M] ==
             MirrorRegValueTable[SENT_FAST_MESSAGE_DATA_M]) &&
            (RegValueTable[SENT_SERIAL_MESSAGE_TIME_STAMP_M] ==
             MirrorRegValueTable[SENT_SERIAL_MESSAGE_TIME_STAMP_M]) &&
            (RegValueTable[SENT_SERIAL_MESSAGE_DATA_M] ==
             MirrorRegValueTable[SENT_SERIAL_MESSAGE_DATA_M]))
        {
            RetVal = COMMON_SUCC;
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        if (RegValueTable[MirrorType] == MirrorRegValueTable[MirrorType])
        {
            RetVal = COMMON_SUCC;
        }
        else
        {
            /* Do nothing */
        }
    }
    return RetVal;
}

/**
 * @brief      Enable/Disable time stamp counter overflow interrupt
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  IntMask: Interrupt mask/unmask type.
 *                - COMMON_UNMASK: 0
 *                - COMMON_MASK: 1
 *
 * @return     None.
 *
 */
void Sent_MaskTscoInt(const Sent_IdType SentId, const Common_IntMaskType IntMask)
{
    Reg_Sent_BfType *SentBfPtr;
    boolean          GlobalUnlockResult;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    SentBfPtr->SENT_GLB_CTRL.TSCOIEN = (~(uint32)IntMask);
    Sent_LockRegAccess(SentId, GlobalUnlockResult);
}

/**
 * @brief      Get time stamp counter overflow interrupt flag
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     Common_FlagStatusType: time stamp counter overflow interrupt flag.
 * @retval     COMMON_SET: time stamp counter overflow interrupt flag is set
 * @retval     COMMON_RESET: time stamp counter overflow interrupt flag is reset
 *
 */
Common_FlagStatusType Sent_GetTscoIntFlag(const Sent_IdType SentId)
{
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));
    SentBfPtr = Sent_RegBfPtr[SentId];

    return (Common_FlagStatusType)(SentBfPtr->SENT_GLB_CTRL.TSCOF);
}

/**
 * @brief      Clear time stamp counter overflow interrupt flag
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
void Sent_ClearTscoIntFlag(const Sent_IdType SentId)
{
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    SentBfPtr->SENT_GLB_CTRL.TSCOF = 1U;
}

/**
 * @brief      Enable/Disable time stamp counter.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  Cmd: Enable/Disable time stamp counter.
 * @param[in]  Divider: Time stamp counter clock divider.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: initialized successfully.
 * @retval     COMMON_ERR: parameter ChannelConfig is null pointer.
 *
 */
Common_ResultStatusType Sent_ConfigTimeStampCounter(const Sent_IdType             SentId,
                                                    const Common_ControlStateType Cmd,
                                                    const uint32                  Divider)
{
    Common_ResultStatusType RetVal = COMMON_ERR;
    Reg_Sent_BfType        *SentBfPtr;
    boolean                 GlobalUnlockResult;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    GlobalUnlockResult = Sent_UnlockRegAccess(SentId);
    if (Divider >= 1U)
    {
        SentBfPtr->SENT_GLB_CTRL.TSCEN = (uint32)Cmd;
        SentBfPtr->SENT_GLB_CTRL.TSP = (uint32)Divider - 1U;
        RetVal = COMMON_SUCC;
    }
    else
    {
        /* Do Nothing*/
    }

    Sent_LockRegAccess(SentId, GlobalUnlockResult);
    return RetVal;
}

/**
 * @brief      Get lock status of config registers with lock function.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     Sent_LockStatusType: lock status.
 * @retval     SENT_LOCK: registers are locked and cannot be written.
 * @retval     SENT_UNLOCK: registers are unlocked and can be written.
 *
 */
Sent_LockStatusType Sent_GetLockStatus(const Sent_IdType SentId)
{
    const Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    /* note: not robust enough, REGLOCK might be illegal value 00b or 01b */
    return (Sent_LockStatusType)(SentBfPtr->SENT_GLB_CTRL.REGLOCK);
}

/**
 * @brief      Configure lock status of config registers with lock function.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  Cmd: SENT_LOCK/SENT_UNLOCK
 *
 * @return     None.
 *
 */
void Sent_ConfigLockStatus(const Sent_IdType SentId, const Sent_LockStatusType Cmd)
{
    Reg_Sent_BfType *SentBfPtr;
    COMMON_ASSERT(((uint32)SentId < SENT_INSTANCE_NUM));

    SentBfPtr = Sent_RegBfPtr[SentId];
    if (SENT_UNLOCK == Cmd)
    {
        SentBfPtr->SENT_LOCK_KEY.SKEY = SENT_UNLOCK_KEY;
    }
    else
    {
        SentBfPtr->SENT_LOCK_KEY.SKEY = SENT_DRV_REG_WRITE_ACCESS_LOCK;
    }
}

/** @} end of group Sent_Public_FunctionDefinition */

/** @} end of group SENT */

/** @} end of group Z20K148MS_Peripheral_Driver */
