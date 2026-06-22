/**************************************************************************************************/
/**
 * @file      : Pmu_Drv.c
 * @brief     : Pmu module driver file.
 *              - Platform: Z20M148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Pmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PMU
 *  @{
 */

/** @defgroup Pmu_Private_MacroDefinition
 *  @{
 */

#define PMU_UNLOCK                  (0x94730000U) /*!< PMU Unlock Key */
#define PMU_INT_COUNT               (0x2U)
#define PMU_INT_NUM                 (0x3U)
#define PMU_REG_WRITE_ACCESS_UNLOCK (0x0U)
#define PMU_REG_WRITE_ACCESS_LOCK   (0x1U)
/**
 * @brief PMU_CSR
 */
#define PMU_CSR_LVWF_VDD_SHIFT        ((uint32)0x06U)
#define PMU_CSR_LVWF_VDD_MASK         ((uint32)0x1U << PMU_CSR_LVWF_VDD_SHIFT)
#define PMU_CSR_LVDF_VDD_SHIFT        ((uint32)0x07U)
#define PMU_CSR_LVDF_VDD_MASK         ((uint32)0x1U << PMU_CSR_LVDF_VDD_SHIFT)
#define PMU_CSR_LVD_LVW_FLAG_MASK     (PMU_CSR_LVWF_VDD_MASK | PMU_CSR_LVDF_VDD_MASK)
#define PMU_CSR_BODF_VDD_SHIFT        ((uint32)0x08U)
#define PMU_CSR_BODF_VDD_MASK         ((uint32)0x1U << PMU_CSR_BODF_VDD_SHIFT)
#define PMU_CSR_STANDBY_TO_FLAG_SHIFT ((uint32)0x11U)
#define PMU_CSR_STANDBY_TO_FLAG_MASK  ((uint32)0x1U << PMU_CSR_STANDBY_TO_FLAG_SHIFT)
#define PMU_CSR_TMR_ALARM_FLAG_SHIFT  ((uint32)0x14U)
#define PMU_CSR_TMR_ALARM_FLAG_MASK   ((uint32)0x1U << PMU_CSR_TMR_ALARM_FLAG_SHIFT)
#define PMU_CSR_W1C_MASK                                                                           \
    (0xFFFFFFFFU & ~(PMU_CSR_LVWF_VDD_MASK | PMU_CSR_LVDF_VDD_MASK | PMU_CSR_BODF_VDD_MASK |       \
                     PMU_CSR_STANDBY_TO_FLAG_MASK | PMU_CSR_TMR_ALARM_FLAG_MASK))
/** @} end of Pmu_Private_MacroDefinition */

/** @defgroup Pmu_Private_TypeDefinition
 *  @{
 */

/** @} end of group Pmu_Private_TypeDefinition*/

/** @defgroup Pmu_Global_VariableDefinition
 *  @{
 */

/** @} end of group Pmu_Global_VariableDefinition */

/** @defgroup Pmu_Private_VariableDefinition
 *  @{
 */
static Reg_Pmu_BfType *const Pmu_RegBfPtr = (Reg_Pmu_BfType *)PMU_BASE_ADDR; /*!< PMU Register */
static Reg_Pmu_WType *const  Pmu_RegWPtr = (Reg_Pmu_WType *)PMU_BASE_ADDR; /*!< PMU word Register */

static Isr_CbFuncType *Pmu_IsrCallback[PMU_INT_COUNT] = {NULL_PTR, NULL_PTR};

static const uint32 Pmu_IntStatusTable[PMU_INT_NUM] = {
    PMU_CSR_LVWF_VDD_MASK,    /*PMU_VDD_LVW_INT status mask*/
    PMU_CSR_LVDF_VDD_MASK,    /*PMU_VDD_LVD_INT status mask*/
    PMU_CSR_LVD_LVW_FLAG_MASK /*PMU_INT_ALL status mask*/
};

/* The bit6/bit7/bit8/bit17/bit20 are for LVW/LVD int status with w1c attributes*/
static uint32 PmuIntMaskStatus = PMU_CSR_W1C_MASK;

/** @} end of group Pmu_Private_VariableDefinition */

/** @defgroup Pmu_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean Pmu_UnlockRegAccess(void);

LOCAL_INLINE void Pmu_LockRegAccess(const boolean SavedUnlockResult);

void Pmu_DriverIrqHandler(void);
/*@} end of group Pmu_Private_FunctionDeclaration */

/** @defgroup Pmu_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief     This function unlocks PMU registers if write access is not allowed.
 *
 * @param[in] None
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Pmu_UnlockRegAccess(void)
{
    /* Define return value as FALSE initially */
    boolean Ret = FALSE;

    /* Get PMU lock status */
    const uint32 Tmp = (uint32)Pmu_RegBfPtr->PMU_LOCK.LOCK;

    /* Check if write access of PMU register is locked or not */
    if (PMU_REG_WRITE_ACCESS_UNLOCK != Tmp)
    {
        /* Unlock write access and set return value as TRUE */
        Pmu_RegWPtr->PMU_LOCK = PMU_UNLOCK;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing. */
    }

    /* Return value */
    return Ret;
}

/**
 * @brief     This function locks the write access of PMU registers.
 *
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Pmu_LockRegAccess(const boolean SavedUnlockResult)
{
    /* Check unlock result */
    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        Pmu_RegBfPtr->PMU_LOCK.LOCK = PMU_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing. */
    }
}

/**
 * @brief      PMU IRQHandler
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Pmu_DriverIrqHandler(void)
{
    /* Declare Local variables */
    uint32  IntStatus;
    boolean Tmp;
    boolean GlobalUnlockResult;

    /* get interrupt status */
    IntStatus = Pmu_RegWPtr->PMU_CSR;
    /* only check enabled interrupts */
    IntStatus = IntStatus & PmuIntMaskStatus;
    /* clear interrupt status */
    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();
    Pmu_RegWPtr->PMU_CSR = IntStatus;
    Tmp = GlobalUnlockResult;

    /* Lock PMU registers if successful unlock */
    Pmu_LockRegAccess(Tmp);

    /* Check whether VDD 5V LVW detect Interrupt is happened or not */
    if ((IntStatus & Pmu_IntStatusTable[PMU_VDD_LVW_INT]) != 0U)
    {
        /* Check whether callback function for LVW interrupt is installed or not */
        if (Pmu_IsrCallback[PMU_VDD_LVW_INT] != NULL_PTR)
        {
            /* call the callback function */
            Pmu_IsrCallback[PMU_VDD_LVW_INT]();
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

    /* Check whether VDD 5V LVD detect Interrupt is happened or not */
    if ((IntStatus & Pmu_IntStatusTable[PMU_VDD_LVD_INT]) != 0U)
    {
        /* Check whether callback function for LVD interrupt is installed or not */
        if (Pmu_IsrCallback[PMU_VDD_LVD_INT] != NULL_PTR)
        {
            /* call the callback function */
            Pmu_IsrCallback[PMU_VDD_LVD_INT]();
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
/*@} end of group Pmu_Private_FunctionDefinition */

/** @defgroup Pmu_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Initializing the PMU module means locking the global lock corresponding to the PMU
 *             module.
 *
 * @param[in]  None
 *
 * @return     None
 *
 * @note       The init function is used to prevent other resets (except POR and LVD) from failing
 *             to reset the PMU lock state. For safety reasons, the init function should be placed
 *             at the front of all PMU configurations.
 *
 */
void Pmu_Init(void)
{
    /* Lock PMU registers*/
    Pmu_LockRegAccess(TRUE);
}

/**
 * @brief      Get LPO Clock Ready Status.
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: LPO clock is not ready.
 * @retval     COMMON_SET: LPO clock is ready.
 *
 */
Common_FlagStatusType Pmu_GetLpoClockReadyStatus(void)
{
    /* Delcare Local variable to store the status */
    Common_FlagStatusType Status;

    /* Get LPO clock ready status */
    Status = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_LPO_32K_CFG.LPO_CLK_READY;

    /* Return the status */
    return Status;
}

/**
 * @brief      Clear Isolation status
 *
 * @param[in]  none
 *
 * @return     none
 *
 * @note       If there are some pin retention requirements,
 *             the IO must be reconfigured before clearing this bit.
 *
 */
void Pmu_ClearIsoStatus(void)
{
    /* Declare variable */
    boolean Tmp;
    boolean GlobalUnlockResult;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Clear isolation status */
    Pmu_RegBfPtr->PMU_ISO_CLR.ISO_CLR = 0x1U;
    Tmp = GlobalUnlockResult;

    /* Lock PMU registers if successful unlock */
    Pmu_LockRegAccess(Tmp);
}

/**
 * @brief      Enable/Disable PMU Relevant Voltage's Function
 *
 * @param[in]  CtrlType: Select the PMU Control type defined in Pmu_CtrlType
 * @param[in]  Cmd:      Enable or Disable
 *
 * @return     none
 *
 * @note       If enabling VDD5V LVD detect under low power mode, PMU_CSR.VDD_LVD_ACT_EN must be set
 *             to 1.
 *
 */
void Pmu_Ctrl(const Pmu_CtrlType CtrlType, const Common_ControlStateType Cmd)
{
    /* Define local temp variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;

    /* Get PMU_CSR register value and mask W1C bits */
    const uint32 Tmp1 = Pmu_RegWPtr->PMU_CSR;
    uint32       PmuStatusTmp = Tmp1 & PMU_CSR_W1C_MASK;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Check if the Cmd is Enable */
    if (COMMON_ENABLE == Cmd)
    {
        /* Enable the target function in temporary variable */
        PmuStatusTmp |= (1UL << (uint32)CtrlType);
    }
    else
    {
        /* Disable the target function in temporary variable */
        PmuStatusTmp &= (~(1UL << (uint32)CtrlType));
    }

    /* Write the temporary variable to PMU_CSR register */
    Pmu_RegWPtr->PMU_CSR = PmuStatusTmp;
    Tmp0 = GlobalUnlockResult;

    /* Lock PMU registers if successful unlock */
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Get abnormal event status
 *
 * @param[in]  Pmu_AbnormalEventType: Select abnormal event type defined in Pmu_AbnormalEventType
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: flag bit is reset.
 * @retval     COMMON_SET: flag bit is set.
 *
 */
Common_FlagStatusType Pmu_GetAbnormalEventStatus(const Pmu_AbnormalEventType AbnormalEvent)
{
    /* Define Local Variable as COMMON_RESET */
    Common_FlagStatusType Status = COMMON_RESET;

    /* Switch abnormal event type*/
    switch (AbnormalEvent)
    {
        /* Abnormal event type is BODF_VDD */
        case PMU_BODF_VDD:
            Status = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_CSR.BODF_VDD;
            break;

        /* Abnormal event type is STANDBY_TO_FLAG */
        case PMU_STANDBY_TO_FLAG:
            Status = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_CSR.STANDBY_TO_FLAG;
            break;

        /* Abnormal event type is TMR_ALARM_FLAG */
        case PMU_TMR_ALARM_FLAG:
            Status = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_CSR.TMR_ALARM_FLAG;
            break;

        /* Abnormal event type is not valid */
        default:
            /* Do nothing */
            break;
    }

    /* Return abnormal event status */
    return Status;
}

/**
 * @brief      Clear abnormal event flag
 *
 * @param[in]  Pmu_AbnormalEventType: Select abnormal event type defined in Pmu_AbnormalEventType
 *
 * @return     None
 *
 */
void Pmu_ClearAbnormalEventFlag(const Pmu_AbnormalEventType AbnormalEvent)
{
    /* Define local variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;

    /* Get PMU_CSR register value */
    uint32  Tmp1 = Pmu_RegWPtr->PMU_CSR;

    /* Set the target bit of W1C bits as 1 in temp variable */
    Tmp1 &= (((uint32)1U << (uint32)AbnormalEvent) | PMU_CSR_W1C_MASK);

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Write the temp variable to PMU_CSR register */
    Pmu_RegWPtr->PMU_CSR = Tmp1;

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Pmu get interrupt status
 *
 * @param[in]  IntType: Select the interrupt type
 *                      PMU_INT_ALL as a parameter input in the API have no effect.
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: flag bit is reset.
 * @retval     COMMON_SET: flag bit is set.
 *
 */
Common_FlagStatusType Pmu_GetIntStatus(const Pmu_IntType IntType)
{
    /* Define return value */
    Common_FlagStatusType BitStatus;

    /* Get PMU_CSR register value */
    uint32                Tmp = Pmu_RegWPtr->PMU_CSR;

    /* Get target interrupt status */
    Tmp &= Pmu_IntStatusTable[IntType];
    if (Tmp != 0U)
    {
        /*  Set return value as COMMON_SET */
        BitStatus = COMMON_SET;
    }
    else
    {
        /*  Set return value as COMMON_RESET */
        BitStatus = COMMON_RESET;
    }

    /* Return interrupt status */
    return BitStatus;
}

/**
 * @brief      Clear the Relevant Interrupt Status
 *
 * @param[in]  IntType: Select the interrupt type
 *
 * @return     none
 *
 * @note       Select PMU_INT_ALL to clear all interrupt status.
 *
 */
void Pmu_ClearInt(const Pmu_IntType IntType)
{
    /* Define local variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;

    /* Get PMU_CSR register value */
    uint32       Tmp1 = Pmu_RegWPtr->PMU_CSR;

    /* Set the target bit of interrupt flag bits as 1 in IntStatus variable */
    const uint32 IntStatus = Pmu_IntStatusTable[IntType] | PMU_CSR_W1C_MASK;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Clear the target interrupt flag bits in PMU_CSR register */
    Tmp1 &= IntStatus;
    Pmu_RegWPtr->PMU_CSR = Tmp1;

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Enable/Disable PMU LDO low drive strength Function under stop mode
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLowDriveStrengthEnCtrlInStopMode(const Pmu_LdoType             LdoType,
                                             const Common_ControlStateType Cmd)
{
    /* Define local variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;

    /* Get PMU_LDO_CFG.LDO_LOCK status */
    const uint32 Tmp1 = (uint32)Pmu_RegBfPtr->PMU_LDO_CFG.LDO_LOCK;
    boolean      LocalUnlockResult = FALSE;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Check the PMU_LDO_CFG.LDO_LOCK status, if locked, unlock it */
    if (0x01U == Tmp1)
    {
        Pmu_RegBfPtr->PMU_LDO_CFG.LDO_LOCK = 0U;
        LocalUnlockResult = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    /* Switch LDO type */
    switch (LdoType)
    {
        /* LdoType is PMU_LDO_CORE */
        case PMU_LDO_CORE:
            /* Control LDO_CORE low driver strength function in low power mode */
            Pmu_RegBfPtr->PMU_LDO_CFG.LDO_CORE_LPEN_LP = (uint32)Cmd;
            break;

        /* LdoType is PMU_LDO_ANA */
        case PMU_LDO_ANA:
            /* Control LDO_ANA low driver strength function in low power mode */
            Pmu_RegBfPtr->PMU_LDO_CFG.LDO_ANA_LPEN_LP = (uint32)Cmd;
            break;
        
        /* LdoType is invalid */
        default:
            /*do nothing*/
            break;
    }

    /* Check if PMU_LDO_CFG unlock succeeds */
    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* Lock PMU_LDO_CFG register */
        Pmu_RegBfPtr->PMU_LDO_CFG.LDO_LOCK = 0x01U;
    }
    else
    {
        /* Do nothing */
    }

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Get PMU LDO related LVD status
 *
 * @param[in]  LdoType: Select the LDO type
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: flag bit is reset.
 * @retval     COMMON_SET: flag bit is set.
 *
 */
Common_FlagStatusType Pmu_GetLdoLvdStatus(const Pmu_LdoType LdoType)
{
    /* Define return value as COMMON_RESET */
    Common_FlagStatusType BitStatus = COMMON_RESET;

    /* Check the parameters */
    switch (LdoType)
    {
        /* LdoType is PMU_LDO_CORE */
        case PMU_LDO_CORE:
            /* Get LDO_CORE LVD status */
            BitStatus = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_LDO_LVD_STATUS.LVD_CORE_FLAG;
            break;

        /* LdoType is PMU_LDO_ANA */
        case PMU_LDO_ANA:
            /* Get LDO_ANA LVD status */
            BitStatus = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_LDO_LVD_STATUS.LVD_ANA_FLAG;
            break;

        /* LdoType is PMU_LDO_AOA */
        case PMU_LDO_AOA:
            /* Get LDO_AOA LVD status */
            BitStatus = (Common_FlagStatusType)Pmu_RegBfPtr->PMU_LDO_LVD_STATUS.LVD_AOA_FLAG;
            break;

        /* LdoType is invalid */
        default:
            /* Do nothing */
            break;
    }

    return BitStatus;
}

/**
 * @brief      Clear PMU LDO related LVD status
 *
 * @param[in]  LdoType: Select the LDO type
 *
 * @return     none
 *
 */
void Pmu_ClearLdoLvd(const Pmu_LdoType LdoType)
{
    /* Define local variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;

    /* Get register PMU_LDO_LVD_STATUS value */
    uint32  Tmp1 = Pmu_RegWPtr->PMU_LDO_LVD_STATUS;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Clear target flag */
    Tmp1 &= ((uint32)0x01U << (uint32)LdoType);
    Pmu_RegWPtr->PMU_LDO_LVD_STATUS = Tmp1;

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Enable/Disable PMU Reset when LDO LVD detected Function
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLvdResetEnCtrl(const Pmu_LdoType LdoType, const Common_ControlStateType Cmd)
{
    /* Define local variable */
    boolean Tmp0;
    uint32  Tmp1;
    boolean GlobalUnlockResult;

    /* Define variable to store the result of unlocking PMU_LDO_LVD_CFG register */
    boolean LocalUnlockResult = FALSE;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Get register PMU_LDO_LVD_CFG lock status */
    Tmp1 = (uint32)Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK;
    if (0x01U == Tmp1)
    {
        /* Unlock PMU_LDO_LVD_CFG register */
        Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK = 0U;

        /* Set unlock result to TRUE */
        LocalUnlockResult = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    /* LdoType check */
    switch (LdoType)
    {
        /* LdoType is PMU_LDO_CORE */
        case PMU_LDO_CORE:
            /* Control LDO_CORE LVD reset function */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_CORE_RE = (uint32)Cmd;
            break;

        /* LdoType is PMU_LDO_ANA */
        case PMU_LDO_ANA:
            /* Control LDO_ANA LVD reset function */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_ANA_RE = (uint32)Cmd;
            break;

        /* LdoType is PMU_LDO_AOA */
        case PMU_LDO_AOA:
            /* Control LDO_AOA LVD reset function */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_AOA_RE = (uint32)Cmd;
            break;

        /* LdoType is invalid */
        default:
            /* Do Nothing */
            break;
    }

    /* Check if successfully unlock */
    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* Lock PMU_LDO_LVD_CFG registers */
        Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK = 0x01U;
    }
    else
    {
        /* Do nothing */
    }

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Enable/Disable PMU LDO LVD under active mode
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLvdEnCtrlInActive(const Pmu_LdoType LdoType, const Common_ControlStateType Cmd)
{
    /* Define variable to store the result of unlocking PMU_LDO_LVD_CFG register */
    boolean LocalUnlockResult = FALSE;

    /* Define local variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;
    uint32  Tmp1;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Get register PMU_LDO_LVD_CFG lock status */
    Tmp1 = (uint32)Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK;
    if (0x01U == Tmp1)
    {
        /* Unlock PMU_LDO_LVD_CFG register */
        Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK = 0U;

        /* Set unlock result to TRUE */
        LocalUnlockResult = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    /* LdoType check */
    switch (LdoType)
    {
        /* LdoType is PMU_LDO_CORE */
        case PMU_LDO_CORE:
            /* Control LDO_CORE LVD function */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.ACT_CORE_LVDE = (uint32)Cmd;
            break;
        
        /* LdoType is PMU_LDO_ANA */
        case PMU_LDO_ANA:
            /* Control LDO_ANA LVD function */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.ACT_ANA_LVDE = (uint32)Cmd;
            break;

        /* LdoType is PMU_LDO_AOA */
        case PMU_LDO_AOA:
            /* Control LDO_AOA LVD function */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.ACT_AOA_LVDE = (uint32)Cmd;
            break;

        /* LdoType is invalid */
        default:
            /*do nothing*/
            break;
    }

    /* Check if successfully unlock */
    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* Lock PMU_LDO_LVD_CFG registers */
        Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK = 0x01U;
    }
    else
    {
        /* Do nothing */
    }

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Enable/Disable PMU LDO LVD under Low Power mode
 *
 * @param[in]  LdoType: Select the LDO type
 * @param[in]  Cmd:     Enable or Disable
 *
 * @return     none
 *
 */
void Pmu_LdoLvdEnCtrlInLowPower(const Pmu_LdoType LdoType, const Common_ControlStateType Cmd)
{
    /* Define variable to store the result of unlocking PMU_LDO_LVD_CFG register */
    boolean LocalUnlockResult = FALSE;

    /* Define local variable */
    boolean Tmp0;
    boolean GlobalUnlockResult;
    uint32  Tmp1;

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Get register PMU_LDO_LVD_CFG lock status */
    Tmp1 = (uint32)Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK;
    if (0x01U == Tmp1)
    {
        /* Unlock PMU_LDO_LVD_CFG register */
        Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK = 0U;

        /* Set unlock result to TRUE */
        LocalUnlockResult = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    /* LdoType check */
    switch (LdoType)
    {
        /* LdoType is PMU_LDO_CORE */
        case PMU_LDO_CORE:
            /* Control LDO_CORE LVD function in low power mode */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LP_CORE_LVDE = (uint32)Cmd;
            break;
        case PMU_LDO_ANA:
            /* Control LDO_ANA LVD function in low power mode */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LP_ANA_LVDE = (uint32)Cmd;
            break;
        case PMU_LDO_AOA:
            /* Control LDO_AOA LVD function in low power mode */
            Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LP_AOA_LVDE = (uint32)Cmd;
            break;
        default:
            /*do nothing*/
            break;
    }

    /* Check if successfully unlock */
    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* Lock PMU_LDO_LVD_CFG registers */
        Pmu_RegBfPtr->PMU_LDO_LVD_CFG.LVD_LOCK = 0x01U;
    }
    else
    {
        /* Do nothing */
    }
    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Configure standby timeout value
 *
 * @param[in]  TimeoutValue: Standby timeout value
 *
 * @return     none
 *
 * @note       1.The reference of STANDBY timeout counter is LPO64K.
 *             2.If TimeoutValue is 0, the function will not perform any operations.
 *
 */
void Pmu_ConfigStandbyTimeoutValue(const uint32 TimeoutValue)
{
    boolean Tmp;
    boolean GlobalUnlockResult;

    if (TimeoutValue > 0x0U)
    {
        /* Unlock PMU registers and get the unlock result */
        GlobalUnlockResult = Pmu_UnlockRegAccess();
        Pmu_RegWPtr->PMU_TIMEOUT_VALUE = TimeoutValue;

        /* Lock PMU registers if successful unlock */
        Tmp = GlobalUnlockResult;
        Pmu_LockRegAccess(Tmp);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Mask/Unmask the Relevant Interrupt Function
 *
 * @param[in]  IntType: Select the interrupt type
 * @param[in]  IntMask: UNMASK or MASK
 *
 * @return     none
 *
 * @note       Select PMU_INT_ALL to unmask or mask all interrupt status.
 *
 */
void Pmu_IntMask(const Pmu_IntType IntType, const Common_IntMaskType IntMask)
{
    /* Define local variable */
    uint32              IntStatus;
    boolean             Tmp0;
    boolean             GlobalUnlockResult;
    static const uint32 Pmu_IntMaskTable[PMU_INT_NUM] = {
        0x00000020U, /*PMU_VDD_LVW_INT enable mask*/
        0x00000004U, /*PMU_VDD_LVD_INT enable mask*/
        0x00000024U  /*PMU_INT_ALL enable mask*/
    };

    /* Unlock PMU registers and get the unlock result */
    GlobalUnlockResult = Pmu_UnlockRegAccess();

    /* Get PMU_CSR register by variable IntStatus */
    IntStatus = Pmu_RegWPtr->PMU_CSR;

    /* Get interrupt flag by variable IntStatus */
    IntStatus &= PMU_CSR_W1C_MASK;

    /* Check whether IntMask is COMMON_UNMASK */
    if (COMMON_UNMASK == IntMask)
    {
        /* Clear interrupt flag and enable interrupt */
        PmuIntMaskStatus = PmuIntMaskStatus | Pmu_IntStatusTable[IntType];
        Pmu_RegWPtr->PMU_CSR = IntStatus | Pmu_IntMaskTable[IntType];
    }
    else
    {
        /* Disable interrupt */
        Pmu_RegWPtr->PMU_CSR = IntStatus & (~Pmu_IntMaskTable[IntType]);
        PmuIntMaskStatus = PmuIntMaskStatus & (~Pmu_IntStatusTable[IntType]);
    }

    /* Lock PMU registers if successful unlock */
    Tmp0 = GlobalUnlockResult;
    Pmu_LockRegAccess(Tmp0);
}

/**
 * @brief      Install call back function
 *
 * @param[in]  IntType: select the interrupt type
 * @param[in]  CallbackFun:   pointer to callback function
 *
 * @return     none
 *
 * @note       PMU_INT_ALL as a parameter input in the API have no effect.
 *
 */
void Pmu_InstallCallBackFunc(const Pmu_IntType IntType, Isr_CbFuncType *const CallbackFun)
{
    /* Assert whether CallbackFun is NULL_PTR */
    COMMON_ASSERT(CallbackFun != NULL_PTR);

    /* Install Callback function */
    Pmu_IsrCallback[IntType] = CallbackFun;
}

/** @} end of group Pmu_Public_FunctionDefinition */

/** @} end of group PMU */

/** @} end of group Z20K148MS_Peripheral_Driver */
