/*************************************************************************************************/
/**
 * @file      : Tdg_Drv.c
 * @brief     : TDG module driver source code
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Tdg_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TDG
 *  @{
 */

/** @defgroup Tdg_Private_MacroDefinition
 *  @{
 */

/**
 *  @brief Number of TDG instance
 */
#define TDG_NUM                    (TDG_INSTANCE_NUM)
#define TDG_CHANNEL_NUM            (7U)
#define TDG_DELAY_OUTPUT_POINT_NUM (8U)

/**
 * @brief Defines register write access unlock key
 */
#define TDG_WRITELOCK_UNLOCK_KEY (0x5B000000U)

/**
 * @brief Defines register write access unlock value
 */
#define TDG_DRV_REG_WRITE_ACCESS_UNLOCK (0U)

/**
 * @brief Defines register write access lock value
 */
#define TDG_DRV_REG_WRITE_ACCESS_LOCK (1U)

/**
 * @brief Defines TDG interrupt number
 */
#define TDG_INT_NUM (9U)

/**
 * @brief Defines interrupt max delay value
 */
#define TDG_MAX_INT_DELAY_VAL ((uint32)0x3FFU)

/**
 * @brief Defines CHCTRL register lower reserved bits
 */
#define TDG_REG_CHCTRL_LOW_RSVR_BITS ((uint32)0x8U)

/**
 *  @brief TDG interrupt mask definition
 */
#define TDG_INT_MASK_TCO (0x7FU)

/**
 *  @brief TDG channel enable offset definition
 */
#define TDG_CHANNEL_ENABLE_OFFSET (16U)

/** @} end of group Tdg_Private_MacroDefinition */

/** @defgroup Tdg_Private_TypeDefinition
 *  @{
 */

/** @} end of group Tdg_Private_TypeDefinition */

/** @defgroup Tdg_Global_VariableDefinition
 *  @{
 */

/** @} end of group Tdg_Global_VariableDefinition */

/** @defgroup Tdg_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief TDG IRQHandler callback function pointer array
 */
static Isr_CbFuncType *Tdg_IsrCbFunc[TDG_NUM][TDG_INT_ALL] = {
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#if (TDG_INSTANCE_NUM > 1U)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
#endif
};

/**
 *  @brief TDG register pointer bit field operation array
 */
static Reg_Tdg_BfType *const Tdg_RegBfPtr[TDG_NUM] = {
    (Reg_Tdg_BfType *)TDG0_BASE_ADDR, /* TDG instance 0 register base address */
#if (TDG_INSTANCE_NUM > 1U)
    (Reg_Tdg_BfType *)TDG1_BASE_ADDR, /* TDG instance 1 register base address */
    (Reg_Tdg_BfType *)TDG2_BASE_ADDR  /* TDG instance 2 register base address */
#endif
};

/**
 *  @brief TDG register pointer word operation array
 */
static Reg_Tdg_WType *const Tdg_RegWPtr[TDG_NUM] = {
    (Reg_Tdg_WType *)TDG0_BASE_ADDR, /* TDG instance 0 register base address */
#if (TDG_INSTANCE_NUM > 1U)
    (Reg_Tdg_WType *)TDG1_BASE_ADDR, /* TDG instance 1 register base address */
    (Reg_Tdg_WType *)TDG2_BASE_ADDR  /* TDG instance 2 register base address */
#endif
};

/**
 * @brief TDG interrupt mask table
 */
static const uint32 Tdg_IntMaskTable[TDG_INT_NUM] = {
    0x00000001U, /*!< Channel 0 complete delay output interrupt */
    0x00000002U, /*!< Channel 1 complete delay output interrupt*/
    0x00000004U, /*!< Channel 2 complete delay output interrupt*/
    0x00000008U, /*!< Channel 3 complete delay output interrupt*/
    0x00000010U, /*!< Channel 4 complete delay output interrupt*/
    0x00000020U, /*!< Channel 5 complete delay output interrupt*/
    0x00000040U, /*!< Channel 6 complete delay output interrupt*/
    0x00000100U, /*!< Error interrupt */
    0x0000017FU  /*!< TDG_INT_ALL */
};

/** @} end of group Tdg_Private_VariableDefinition */

/** @defgroup Tdg_Private_FunctionDeclaration
 *  @{
 */
static void Tdg_TcoIntHandler(const Tdg_IdType TdgId);
static void Tdg_ErrIntHandler(const Tdg_IdType TdgId);
void        Tdg0_Tco_DriverIrqHandler(void);
void        Tdg0_Err_DriverIrqHandler(void);
#if (TDG_INSTANCE_NUM > 1U)
void Tdg1_Tco_DriverIrqHandler(void);
void Tdg1_Err_DriverIrqHandler(void);
void Tdg2_Tco_DriverIrqHandler(void);
void Tdg2_Err_DriverIrqHandler(void);
#endif
LOCAL_INLINE boolean Tdg_UnlockRegAccessCtrl1(const Tdg_IdType TdgId);
LOCAL_INLINE void Tdg_LockRegAccessCtrl1(const Tdg_IdType TdgId, const boolean SavedUnlockResult);
LOCAL_INLINE boolean Tdg_UnlockRegAccessCtrl2(const Tdg_IdType TdgId);
LOCAL_INLINE void Tdg_LockRegAccessCtrl2(const Tdg_IdType TdgId, const boolean SavedUnlockResult);
LOCAL_INLINE boolean Tdg_UnlockRegAccessChannelCtrl(const Tdg_IdType        TdgId,
                                                    const Tdg_ChannelIdType ChannelId);
LOCAL_INLINE void    Tdg_LockRegAccessChannelCtrl(const Tdg_IdType        TdgId,
                                                  const Tdg_ChannelIdType ChannelId,
                                                  const boolean           SavedUnlockResult);

/** @} end of group Tdg_Private_FunctionDeclaration */

/** @defgroup Tdg_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      TDG TCO interrupt handler function
 *
 * @param[in]  TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return None
 *
 */
static void Tdg_TcoIntHandler(const Tdg_IdType TdgId)
{
    Reg_Tdg_WType *const TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    uint32               IntStatus;
    uint32               LocalCount;

    /* Get interrupt status */
    IntStatus = (TdgRegWPtr->TDG_STAT & TDG_INT_MASK_TCO);
    /* Only check enabled interrupts */
    IntStatus &= TdgRegWPtr->TDG_CTRL2;
    /* Clear interrupt status */
    TdgRegWPtr->TDG_STAT = IntStatus;

    /* Channel 0 - 6 Interrupt */
    for (LocalCount = (uint32)TDG_INT_CH0; LocalCount <= (uint32)TDG_INT_CH6; LocalCount++)
    {
        if (0U != (IntStatus & Tdg_IntMaskTable[LocalCount]))
        {
            if (NULL_PTR != Tdg_IsrCbFunc[TdgId][LocalCount])
            {
                /* Call the callback function */
                Tdg_IsrCbFunc[TdgId][LocalCount]();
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
 * @brief       TDG error interrupt handler function
 *
 * @param[in]  TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      None
 *
 */
static void Tdg_ErrIntHandler(const Tdg_IdType TdgId)
{
    Reg_Tdg_WType *const TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    uint32               IntStatus;

    /* Get interrupt status */
    IntStatus = TdgRegWPtr->TDG_STAT & Tdg_IntMaskTable[TDG_INT_ERR];
    /* Only check enabled interrupts */
    IntStatus &= TdgRegWPtr->TDG_CTRL2;
    /* Clear interrupt status */
    TdgRegWPtr->TDG_STAT = IntStatus;

    /* COMMON_ERR Interrupt */
    if (0U != (IntStatus & Tdg_IntMaskTable[TDG_INT_ERR]))
    {
        if (NULL_PTR != Tdg_IsrCbFunc[TdgId][TDG_INT_ERR])
        {
            /* Call the callback function */
            Tdg_IsrCbFunc[TdgId][TDG_INT_ERR]();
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
 * @brief      TDG0 TCO IRQHandler function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Tdg0_Tco_DriverIrqHandler(void)
{
    Tdg_TcoIntHandler(TDG0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TDG0 Error IRQHandler function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Tdg0_Err_DriverIrqHandler(void)
{
    Tdg_ErrIntHandler(TDG0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

#if (TDG_INSTANCE_NUM > 1U)
/**
 * @brief      TDG1 TCO IRQHandler
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Tdg1_Tco_DriverIrqHandler(void)
{
    Tdg_TcoIntHandler(TDG1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TDG1 Error IRQHandler function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Tdg1_Err_DriverIrqHandler(void)
{
    Tdg_ErrIntHandler(TDG1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TDG2 TCO IRQHandler function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Tdg2_Tco_DriverIrqHandler(void)
{
    Tdg_TcoIntHandler(TDG2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TDG2 Error IRQHandler function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Tdg2_Err_DriverIrqHandler(void)
{
    Tdg_ErrIntHandler(TDG2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif

/**
 * @brief     This function unlocks TDG_CTRL1 register if write access is not allowed.
 *
 * @param[in] TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Tdg_UnlockRegAccessCtrl1(const Tdg_IdType TdgId)
{
    const Reg_Tdg_BfType *const TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);
    Reg_Tdg_WType *const        TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    boolean                     Ret = FALSE;

    /* check if write access of register is locked or not */
    if ((uint32)TDG_DRV_REG_WRITE_ACCESS_UNLOCK != (uint32)(TdgRegBfPtr->TDG_CTRL1.LOCK))
    {
        /* Unlock write access */
        TdgRegWPtr->TDG_CTRL1 = TDG_WRITELOCK_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of TDG_CTRL1 register.
 *
 * @param[in] TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Tdg_LockRegAccessCtrl1(const Tdg_IdType TdgId, const boolean SavedUnlockResult)
{
    Reg_Tdg_BfType *const TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* Lock write access */
        TdgRegBfPtr->TDG_CTRL1.LOCK = TDG_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief     This function unlocks TDG_CTRL2 register if write access is not allowed.
 *
 * @param[in] TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Tdg_UnlockRegAccessCtrl2(const Tdg_IdType TdgId)
{
    const Reg_Tdg_BfType *const TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);
    Reg_Tdg_WType *const        TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    boolean                     Ret = FALSE;

    /* check if write access of register is locked or not */
    if ((uint32)TDG_DRV_REG_WRITE_ACCESS_UNLOCK != (uint32)(TdgRegBfPtr->TDG_CTRL2.LOCK))
    {
        /* Unlock write access */
        TdgRegWPtr->TDG_CTRL2 = TDG_WRITELOCK_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of TDG_CTRL2 register.
 *
 * @param[in] TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Tdg_LockRegAccessCtrl2(const Tdg_IdType TdgId, const boolean SavedUnlockResult)
{
    Reg_Tdg_BfType *const TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* Lock write access */
        TdgRegBfPtr->TDG_CTRL2.LOCK = TDG_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief     This function unlocks channel configuration register if write access is not allowed.
 *
 * @param[in] TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in] ChannelId: Select the channel ID: TDG_CHANNEL_0, ...
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Tdg_UnlockRegAccessChannelCtrl(const Tdg_IdType        TdgId,
                                                    const Tdg_ChannelIdType ChannelId)
{
    const Reg_Tdg_BfType *const TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);
    Reg_Tdg_WType *const        TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    boolean                     Ret = FALSE;

    /* check if write access of register is locked or not */
    if ((uint32)TDG_DRV_REG_WRITE_ACCESS_UNLOCK !=
        (uint32)(TdgRegBfPtr->TDG_CHCFG[ChannelId].TDG_CHnCTRL.LOCK))
    {
        /* unlock write access */
        TdgRegWPtr->TDG_CHCFG[ChannelId].TDG_CHnCTRL = TDG_WRITELOCK_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of channel configuration register.
 *
 * @param[in] TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in] ChannelId: Select the channel ID: TDG_CHANNEL_0, ...
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Tdg_LockRegAccessChannelCtrl(const Tdg_IdType        TdgId,
                                               const Tdg_ChannelIdType ChannelId,
                                               const boolean           SavedUnlockResult)
{
    Reg_Tdg_BfType *const TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        TdgRegBfPtr->TDG_CHCFG[ChannelId].TDG_CHnCTRL.LOCK = TDG_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Tdg_Private_FunctionDefinition */

/** @defgroup Tdg_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief       TDG enable/disable function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Cmd: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return      None
 *
 */
void Tdg_Enable(const Tdg_IdType TdgId, const Common_ControlStateType Cmd)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Enable TDG */
    TdgRegBfPtr->TDG_CTRL1.TDGEN = (uint32)Cmd;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG initialize configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Config: Init config
 *
 * @return      None
 *
 */
void Tdg_InitConfig(const Tdg_IdType TdgId, const Tdg_InitConfigType *const Config)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT((Config != NULL_PTR));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Modulate value */
    TdgRegBfPtr->TDG_MOD.MOD = Config->ModVal;
    /* Count mode */
    TdgRegBfPtr->TDG_CTRL1.CNTMD = (uint32)Config->CountMode;
    /* Prescaler value */
    TdgRegBfPtr->TDG_CTRL1.PRES = (uint32)Config->ClkDivide;
    /* Trigger source */
    TdgRegBfPtr->TDG_CTRL1.TRIGS = (uint32)Config->TrigSource;
    /* Update mode select */
    TdgRegBfPtr->TDG_CTRL1.UPMD = (uint32)Config->UpdateMode;
    /* Clear counter mode */
    TdgRegBfPtr->TDG_CTRL1.CLRMD = (uint32)Config->ClearMode;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG configure update mode function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   UpdateMode:
 *                       -TDG_UPDATE_IMMEDIATELY
 *                       -TDG_UPDATE_MODULATOR
 *                       -TDG_UPDATE_DELAY
 *
 * @return None
 *
 */
void Tdg_SetUpdateMode(const Tdg_IdType TdgId, const Tdg_UpdateModeType UpdateMode)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Update mode */
    TdgRegBfPtr->TDG_CTRL1.UPMD = (uint32)UpdateMode;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG select counter clear mode function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ClearMode:
 *                       -TDG_ClEAR_MODULATOR
 *                       -TDG_CLEAR_DELAY
 *
 * @return      None
 *
 */
void Tdg_SetCounterClearMode(const Tdg_IdType TdgId, const Tdg_CountClearModeType ClearMode)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers  */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Clear mode */
    TdgRegBfPtr->TDG_CTRL1.CLRMD = (uint32)ClearMode;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG set count mode function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   CountMode:
 *                       -TDG_COUNT_SINGLE
 *                       -TDG_COUNT_INFINITY
 *
 * @return      None
 *
 */
void Tdg_SetCountMode(const Tdg_IdType TdgId, const Tdg_CountModeType CountMode)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers  */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Count mode */
    TdgRegBfPtr->TDG_CTRL1.CNTMD = (uint32)CountMode;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG set trigger source function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Trig:
 *                       -TDG_TRIG_EXTERNAL
 *                       -TDG_TRIG_SW
 *
 * @return      None
 *
 */
void Tdg_SetTrigMode(const Tdg_IdType TdgId, const Tdg_TrigSourceType Trig)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers  */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Trigger mode */
    TdgRegBfPtr->TDG_CTRL1.TRIGS = (uint32)Trig;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG load channel configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Common_ResultStatusType
 *                       - COMMON_SUCC: Load complete
 *                       - COMMON_ERR: Load fail
 *
 */
Common_ResultStatusType Tdg_LoadCmd(const Tdg_IdType TdgId)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    volatile uint32         LocalCnt = 0U;
    Reg_Tdg_BfType         *TdgRegBfPtr;
    boolean                 GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers  */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Enable load */
    TdgRegBfPtr->TDG_CTRL1.CFGUP = 1U;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);

    /* Check if loading completed */
    while (LocalCnt < (uint32)TDG_TIMEOUT_WAIT_CNT)
    {
        if ((uint32)COMMON_RESET == (uint32)(TdgRegBfPtr->TDG_CTRL1.CFGUP))
        {
            Ret = COMMON_SUCC;
            break;
        }
        else
        {
            /* Do nothing */
        }

        LocalCnt++;
    }

    return Ret;
}

/**
 * @brief       TDG software trigger function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      None
 *
 */
void Tdg_SoftwareTrig(const Tdg_IdType TdgId)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers  */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Trigger */
    TdgRegBfPtr->TDG_CTRL1.SWTRG = 1U;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG mod value configuration
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ModValue: Modulator value
 *
 * @return      None
 *
 */
void Tdg_SetModVal(const Tdg_IdType TdgId, const uint16 ModValue)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Mod value */
    TdgRegBfPtr->TDG_MOD.MOD = ModValue;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG get mod value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Mod value
 *
 */
uint16 Tdg_GetModVal(const Tdg_IdType TdgId)
{
    const Reg_Tdg_BfType *TdgRegBfPtr;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    return (uint16)(TdgRegBfPtr->TDG_MOD.MOD);
}

/**
 * @brief       TDG get counter value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Counter value
 *
 */
uint16 Tdg_GetCounterVal(const Tdg_IdType TdgId)
{
    const Reg_Tdg_BfType *TdgRegBfPtr;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    return (uint16)(TdgRegBfPtr->TDG_CNT.CNT);
}

/**
 * @brief       TDG pre-scale the count clock source function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Divide:
 *                            -TDG_CLK_DIVIDE_1
 *                            -TDG_CLK_DIVIDE_2
 *                            -TDG_CLK_DIVIDE_4
 *                            -TDG_CLK_DIVIDE_8
 *                            -TDG_CLK_DIVIDE_16
 *                            -TDG_CLK_DIVIDE_32
 *                            -TDG_CLK_DIVIDE_64
 *                            -TDG_CLK_DIVIDE_128
 *
 * @return      None
 *
 */
void Tdg_DivideClk(const Tdg_IdType TdgId, const Tdg_ClkDivideType Divide)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl1(TdgId);

    /* Prescaler */
    TdgRegBfPtr->TDG_CTRL1.PRES = (uint32)Divide;

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl1(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG channel enable/disable function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 * @param[in]   Cmd: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return      None
 *
 */
void Tdg_ChannelEnable(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                       const Common_ControlStateType Cmd)
{
    Reg_Tdg_WType *TdgRegWPtr;
    const uint32   EnableOffset = (uint32)ChannelId + (uint32)TDG_CHANNEL_ENABLE_OFFSET;
    boolean        GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));

    TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);

    /* Unlock registers  */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl2(TdgId);

    if (COMMON_ENABLE == Cmd)
    {
        TdgRegWPtr->TDG_CTRL2 |= ((uint32)0x1U << (EnableOffset));
    }
    else
    {
        TdgRegWPtr->TDG_CTRL2 &= (~((uint32)0x1U << (EnableOffset)));
    }

    /* Lock write-lock */
    Tdg_LockRegAccessCtrl2(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG INT mask/unmask function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 * @param[in]   IntMask: COMMON_MASK/COMMON_UNMASK.
 *
 * @return      None
 *
 * @note        According to the RM document, when the counter is in single loop mode, if a new
 *              trigger arrives before the end of the current counting period, it generates an
 *              error interrupt.
 *
 */
void Tdg_SetIntMask(const Tdg_IdType TdgId, const Tdg_IntType IntType,
                    const Common_IntMaskType IntMask)
{
    uint32         SetVal;
    Reg_Tdg_WType *TdgRegWPtr;
    uint32         IntMaskVal;
    boolean        GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)IntType < TDG_INT_NUM));

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessCtrl2(TdgId);
    /* Value to write */
    SetVal = (IntMask == COMMON_UNMASK) ? (Tdg_IntMaskTable[IntType]) : (0U);
    /* Get TDG register */
    TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    /* Mask value */
    IntMaskVal = (TdgRegWPtr->TDG_CTRL2);
    /* Clear interrupt mask */
    IntMaskVal &= (~(Tdg_IntMaskTable[IntType]));
    /* Set interrupt mask */
    IntMaskVal |= SetVal;
    /* Mask or unmask the interrupt */
    TdgRegWPtr->TDG_CTRL2 = IntMaskVal;
    /* Lock write-lock */
    Tdg_LockRegAccessCtrl2(TdgId, GlobalUnlockResult);
}

/**
 * @brief       TDG clear INT status function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 *
 * @return      None
 *
 */
void Tdg_ClearInt(const Tdg_IdType TdgId, const Tdg_IntType IntType)
{
    Reg_Tdg_WType *TdgRegWPtr;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);

    switch (IntType)
    {
        case TDG_INT_CH0:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH0];
            break;

        case TDG_INT_CH1:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH1];
            break;

        case TDG_INT_CH2:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH2];
            break;

        case TDG_INT_CH3:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH3];
            break;

        case TDG_INT_CH4:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH4];
            break;

        case TDG_INT_CH5:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH5];
            break;

        case TDG_INT_CH6:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_CH6];
            break;

        case TDG_INT_ERR:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_ERR];
            break;

        case TDG_INT_ALL:
            TdgRegWPtr->TDG_STAT = Tdg_IntMaskTable[TDG_INT_ALL];
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TDG get INT status function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 *
 * @return      IntStatus
 *
 * @note        IntType: TDG_INT_ALL is invalid for this function.
 *
 */
Common_IntStatusType Tdg_GetIntStatus(const Tdg_IdType TdgId, const Tdg_IntType IntType)
{
    const Reg_Tdg_BfType *TdgRegBfPtr;
    Common_IntStatusType  IntStatus;
    uint32                IntFlag = 0U;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)(IntType) < (uint32)(TDG_INT_ALL)));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    switch (IntType)
    {
        case TDG_INT_CH0:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO0IF;
            break;

        case TDG_INT_CH1:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO1IF;
            break;

        case TDG_INT_CH2:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO2IF;
            break;

        case TDG_INT_CH3:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO3IF;
            break;

        case TDG_INT_CH4:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO4IF;
            break;

        case TDG_INT_CH5:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO5IF;
            break;

        case TDG_INT_CH6:
            IntFlag = TdgRegBfPtr->TDG_STAT.CDO6IF;
            break;

        case TDG_INT_ERR:
            IntFlag = TdgRegBfPtr->TDG_STAT.ERRIF;
            break;

        default:
            /* Do nothing */
            break;
    }

    IntStatus = (1U == IntFlag) ? COMMON_SET : COMMON_RESET;

    return IntStatus;
}

/**
 * @brief       TDG set INT delay for channel delay output complete interrupt function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 * @param[in]   DelayVal: Delay output complete interrupt delay
 *
 * @return      None
 *
 */
void Tdg_SetIntDelayVal(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                        const uint16 DelayVal)
{
    Reg_Tdg_BfType *TdgRegBfPtr;
    boolean         GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessChannelCtrl(TdgId, ChannelId);

    /* Set delay value */
    TdgRegBfPtr->TDG_CHCFG[ChannelId].TDG_CHnCDOINTDLY.CDOINTDLY =
        ((uint32)DelayVal & TDG_MAX_INT_DELAY_VAL);

    /* Unlock registers */
    Tdg_LockRegAccessChannelCtrl(TdgId, ChannelId, GlobalUnlockResult);
}

/**
 * @brief       TDG get delay output complete interrupt delay value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 *
 * @return      Delay value
 *
 */
uint16 Tdg_GetChannelIntDelayVal(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId)
{
    const Reg_Tdg_BfType *TdgRegBfPtr;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);

    return (uint16)((TdgRegBfPtr->TDG_CHCFG[ChannelId].TDG_CHnCDOINTDLY.CDOINTDLY));
}

/**
 * @brief       TDG delay output configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 * @param[in]   DoConfig: Config delay output
 *
 * @return      None
 *
 * @note        Please ensure that the cumulative delay output offset does not exceed the overflow
 *              limit. Please refer to the Reference Manual for more details.
 *
 */
void Tdg_DelayOuputConfig(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                          const Tdg_DelayOutputConfigType *const DoConfig)
{
    Reg_Tdg_WType *TdgRegWPtr;
    uint32         CurDoId;
    uint32         DoEnableOffset;
    uint32         DoEnable;
    boolean        GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));
    COMMON_ASSERT((DoConfig != NULL_PTR));
    COMMON_ASSERT(((uint32)(DoConfig->DoId) < TDG_DELAY_OUTPUT_POINT_NUM));

    TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);
    CurDoId = (uint32)(DoConfig->DoId);
    DoEnableOffset = (uint32)TDG_REG_CHCTRL_LOW_RSVR_BITS + (uint32)(DoConfig->DoId);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessChannelCtrl(TdgId, ChannelId);
    /* Need get value after unlock */
    DoEnable = TdgRegWPtr->TDG_CHCFG[ChannelId].TDG_CHnCTRL;

    if (COMMON_ENABLE == DoConfig->Cmd)
    {
        TdgRegWPtr->TDG_CHCFG[ChannelId].TDG_CHnCTRL =
            DoEnable | (((uint32)DoConfig->Cmd) << (DoEnableOffset));
    }
    else
    {
        TdgRegWPtr->TDG_CHCFG[ChannelId].TDG_CHnCTRL =
            DoEnable & (~(((uint32)1U) << (DoEnableOffset)));
    }
    TdgRegWPtr->TDG_CHCFG[ChannelId].TDG_CHnDOOFS[CurDoId] = (uint32)DoConfig->Offset;

    /* Lock write-lock */
    Tdg_LockRegAccessChannelCtrl(TdgId, ChannelId, GlobalUnlockResult);
}

/**
 * @brief       TDG get delay output offset value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel id
 * @param[in]   DoId: Select delay output id
 *
 * @return      Delay value
 *
 */
uint16 Tdg_GetChannelOffsetVal(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                               const Tdg_DelayOutputIdType DoId)
{
    const Reg_Tdg_BfType *TdgRegBfPtr;
    uint32                OffsetVal;
    const uint32          CurDoId = (uint32)DoId;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));
    COMMON_ASSERT((CurDoId < TDG_DELAY_OUTPUT_POINT_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);
    OffsetVal = (TdgRegBfPtr->TDG_CHCFG[ChannelId].TDG_CHnDOOFS[CurDoId].DOOFS);

    return (uint16)OffsetVal;
}

/**
 * @brief       Clear TDG channel delay output function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 *
 * @return      None
 *
 */
void Tdg_ClearChannelDelayOutput(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId)
{
    Reg_Tdg_WType *TdgRegWPtr;
    uint8          Iter;
    boolean        GlobalUnlockResult;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));

    TdgRegWPtr = (Reg_Tdg_WType *)(Tdg_RegWPtr[TdgId]);

    /* Clear TDG Delay Output  Complete Interrupt Delay */
    Tdg_SetIntDelayVal(TdgId, ChannelId, 0U);

    /* Unlock registers */
    GlobalUnlockResult = Tdg_UnlockRegAccessChannelCtrl(TdgId, ChannelId);

    /* Clear channel offset */
    for (Iter = 0U; Iter < (uint8)TDG_DELAY_OUTPUT_POINT_NUM; Iter++)
    {
        TdgRegWPtr->TDG_CHCFG[ChannelId].TDG_CHnDOOFS[Iter] = 0U;
    }

    /* Lock write-lock */
    Tdg_LockRegAccessChannelCtrl(TdgId, ChannelId, GlobalUnlockResult);
}

/**
 * @brief       TDG channel delay output configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Config: Pointer to channel configure struct
 * @param[in]   Cmd: Channel COMMON_ENABLE/COMMON_DISABLE
 *
 * @return      None
 *
 */
void Tdg_ChannelDelayOutputConfig(const Tdg_IdType TdgId, const Tdg_ChannelConfigType *const Config,
                                  const Common_ControlStateType Cmd)
{
    uint8  Iter;
    uint16 DelayValue;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT((Config != NULL_PTR));
    COMMON_ASSERT(((uint32)(Config->DoNum) <= TDG_DELAY_OUTPUT_POINT_NUM));

    DelayValue = Config->IntDelayVal;
    Tdg_SetIntDelayVal(TdgId, Config->ChannelId, DelayValue);

    for (Iter = 0U; Iter < (uint32)(Config->DoNum); Iter++)
    {
        Tdg_DelayOuputConfig(TdgId, Config->ChannelId, &(Config->DoConfig[Iter]));
    }

    Tdg_ChannelEnable(TdgId, Config->ChannelId, Cmd);
}

/**
 * @brief       TDG get interrupt delay configuration load complete status function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel type.
 *
 * @return      IntStatus
 *
 */
Common_IntStatusType Tdg_GetDelayStatus(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId)
{
    const Reg_Tdg_BfType *TdgRegBfPtr;
    Common_IntStatusType  IntStatus;
    uint32                IntFlag;

    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));
    COMMON_ASSERT(((uint32)ChannelId < TDG_CHANNEL_NUM));

    TdgRegBfPtr = (Reg_Tdg_BfType *)(Tdg_RegBfPtr[TdgId]);
    IntFlag = TdgRegBfPtr->TDG_CHCFG[ChannelId].TDG_CHnCDOINTDLY.LDCO;

    if (1U == IntFlag)
    {
        IntStatus = COMMON_SET;
    }
    else
    {
        IntStatus = COMMON_RESET;
    }

    return IntStatus;
}

/**
 * @brief       TDG get channel number function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Channel number
 *
 */
uint8 Tdg_GetChannelNum(const Tdg_IdType TdgId)
{
    (void)TdgId;

    return ((uint8)TDG_CHANNEL_NUM);
}

/**
 * @brief       TDG get delay output point function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Delay output point
 *
 */
uint8 Tdg_GetDelayOutputNum(const Tdg_IdType TdgId)
{
    (void)TdgId;

    return ((uint8)TDG_DELAY_OUTPUT_POINT_NUM);
}

/**
 * @brief       TDG install INT callback function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 * @param[in]   CbFun: callback function.
 *
 * @return      None
 *
 * @note        IntType: TDG_INT_ALL is invalid for this function.
 *
 */
void Tdg_InstallCallBackFunc(const Tdg_IdType TdgId, const Tdg_IntType IntType,
                             Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT(((uint32)TdgId < TDG_NUM));

    if (IntType < TDG_INT_ALL)
    {
        Tdg_IsrCbFunc[TdgId][IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Tdg_Public_FunctionDefinition */

/** @} end of group TDG */

/** @} end of group Z20K148MS_Peripheral_Driver */
