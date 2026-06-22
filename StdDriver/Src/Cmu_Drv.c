/**************************************************************************************************/
/**
 * @file      : Cmu_Drv.c
 * @brief     : CMU module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Cmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CMU
 *  @{
 */

/** @defgroup Cmu_Private_MacroDefinition
 *  @{
 */

#define CMU_NUM             (4U)
#define CMU_NUM_INTMASK_ALL ((uint32)CMU_INT_ALL + 1U) /* CMU int mask number including INT_ALL */

#define CMU_KEY_UNLOCK_CMU (0x5B000000U)

#define CMU_MASK_MEASURE_START  (0x10U)
#define CMU_MASK_INT_BELOW_LOW  (0x20000U)
#define CMU_MASK_INT_ABOVE_HIGH (0x10000U)
#define CMU_MASK_INT_ALL                                                                           \
    (CMU_MASK_INT_BELOW_LOW | CMU_MASK_INT_ABOVE_HIGH) /* The CMU all interrupt mask */
#define CMU_MASK_UNLOCK_CTRL                                                                       \
    (0x00FFFFFFU)                /* The mask to protect bits not changed when unlocking CMU_CTRL*/
#define CMU_MASK_UNLOCK_REG (0U) /* The register lock status: unlocked */
#define CMU_MASK_LOCK_REG   (1U) /* The register lock status: locked */

#define CMU_CHECK_EMPTY_POINTER(TYPE)                                                              \
    ((TYPE) != NULL_PTR)         /*!< Checking whether an pointer type empty */

/** @} end of group Cmu_Private_MacroDefinition */

/** @defgroup Cmu_Private_TypeDefinition
 *  @{
 */

/** @} end of group Cmu_Private_TypeDefinition */

/** @defgroup Cmu_Global_VariableDefinition
 *  @{
 */

/** @} end of group Cmu_Global_VariableDefinition */

/** @defgroup Cmu_Private_VariableDefinition
 *  @{
 */

static Reg_Cmu_BfType * const Cmu_RegBfPtr[CMU_NUM] = {
    (Reg_Cmu_BfType *)CMU0_BASE_ADDR, (Reg_Cmu_BfType *)CMU1_BASE_ADDR,
    (Reg_Cmu_BfType *)CMU2_BASE_ADDR, (Reg_Cmu_BfType *)CMU3_BASE_ADDR};

static Reg_Cmu_WType * const Cmu_RegWPtr[CMU_NUM] = {
    (Reg_Cmu_WType *)CMU0_BASE_ADDR, (Reg_Cmu_WType *)CMU1_BASE_ADDR,
    (Reg_Cmu_WType *)CMU2_BASE_ADDR, (Reg_Cmu_WType *)CMU3_BASE_ADDR};

static Isr_CbFuncType * Cmu_IsrCbFunc[CMU_NUM][CMU_INT_ALL] = {
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR}
};

static const uint32 Cmu_IntMaskTable[CMU_NUM_INTMASK_ALL] = {
    CMU_MASK_INT_BELOW_LOW, CMU_MASK_INT_ABOVE_HIGH, CMU_MASK_INT_ALL};

/** @} end of group Cmu_Private_VariableDefinition */

/** @defgroup Cmu_Private_FunctionDeclaration
 *  @{
 */

static void Cmu_IntHandler(const Cmu_IdType CmuId);
void Cmu0_DriverIrqHandler(void);
void Cmu1_DriverIrqHandler(void);
void Cmu2_DriverIrqHandler(void);
void Cmu3_DriverIrqHandler(void);

/** @} end of group Cmu_Private_FunctionDeclaration */

/** @defgroup Cmu_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      CMU interrupt Handler.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
static void Cmu_IntHandler(const Cmu_IdType CmuId)
{
    Reg_Cmu_WType * const CmuxRegWPtr = Cmu_RegWPtr[CmuId];
    uint32 Status;

    Status  = (Cmu_IntMaskTable[CMU_INT_ALL]) & (CmuxRegWPtr->CMU_CTRL);
    Status &= (CmuxRegWPtr->CMU_STAT);
    /* Clear the interrupt flag status */
    CmuxRegWPtr->CMU_STAT = Status;

    /* Handle CMU below low threshold interrupt */
    if ((Status & Cmu_IntMaskTable[CMU_INT_LOW]) != 0U)
    {
        if (Cmu_IsrCbFunc[CmuId][CMU_INT_LOW] != NULL_PTR)
        {
            Cmu_IsrCbFunc[CmuId][CMU_INT_LOW]();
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

    /* Handle CMU above high threshold interrupt */
    if ((Status & Cmu_IntMaskTable[CMU_INT_HIGH]) != 0U)
    {
        if (Cmu_IsrCbFunc[CmuId][CMU_INT_HIGH] != NULL_PTR)
        {
            Cmu_IsrCbFunc[CmuId][CMU_INT_HIGH]();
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
 * @brief      CMU0 IRQHandler.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Cmu0_DriverIrqHandler(void)
{
    Cmu_IntHandler(CMU_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CMU1 IRQHandler.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Cmu1_DriverIrqHandler(void)
{
    Cmu_IntHandler(CMU_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CMU2 IRQHandler.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Cmu2_DriverIrqHandler(void)
{
    Cmu_IntHandler(CMU_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      CMU3 IRQHandler.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Cmu3_DriverIrqHandler(void)
{
    Cmu_IntHandler(CMU_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Cmu_Private_FunctionDefinition */

/** @defgroup Cmu_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Initializes the monitor mode of CMU peripheral.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  MonitorConfig: points to the monitorMode configuration struct.
 *
 * @return     none
 *
 */
void Cmu_InitMonitorMode(const Cmu_IdType CmuId,
                         const Cmu_MonitorModeConfigType * const MonitorConfig)
{
    Reg_Cmu_BfType * const CmuxRegBfPtr = Cmu_RegBfPtr[CmuId];
    Reg_Cmu_WType * const CmuxRegWPtr   = Cmu_RegWPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(MonitorConfig));
    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegBfPtr));
    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));
    /* Make sure monitor is disabled before configuration */
    Cmu_Disable(CmuId);

    CmuxRegBfPtr->CMU_CTRL.FBLTIE   = (uint32)MonitorConfig->BelowLowIntEn;
    CmuxRegBfPtr->CMU_CTRL.FAHTIE   = (uint32)MonitorConfig->AboveHighIntEn;
    CmuxRegBfPtr->CMU_CTRL.FBLTRSTE = (uint32)MonitorConfig->BelowLowResetEn;
    CmuxRegBfPtr->CMU_CTRL.FAHTRSTE = (uint32)MonitorConfig->AboveHighResetEn;

    CmuxRegWPtr->CMU_CUMLCT4INT = MonitorConfig->IntLowThreshold;
    CmuxRegWPtr->CMU_CUMHCT4INT = MonitorConfig->IntHighThreshold;
    CmuxRegWPtr->CMU_CUMLCT4RST = MonitorConfig->ResetLowThreshold;
    CmuxRegWPtr->CMU_CUMHCT4RST = MonitorConfig->ResetHighThreshold;
    CmuxRegWPtr->CMU_MONWIN     = MonitorConfig->MonitorWindow;

    /* Set CMU to monitor mode */
    CmuxRegBfPtr->CMU_CTRL.CMMD = 0U;
}

/**
 * @brief      Initializes the measure mode of CMU peripheral.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  MonitorWin: the monitor window value.
 *
 * @return     none
 *
 */
void Cmu_InitMeasureMode(const Cmu_IdType CmuId, const uint32 MonitorWin)
{
    Reg_Cmu_BfType * const CmuxRegBfPtr = Cmu_RegBfPtr[CmuId];
    Reg_Cmu_WType * const CmuxRegWPtr   = Cmu_RegWPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegBfPtr));
    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    /* Make sure monitor is disabled before configuration */
    Cmu_Disable(CmuId);

    CmuxRegWPtr->CMU_MONWIN = MonitorWin;

    /* Set CMU to measure mode */
    CmuxRegBfPtr->CMU_CTRL.CMMD = 1U;
}

/**
 * @brief      Enable the CMU.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     none
 *
 */
void Cmu_Enable(const Cmu_IdType CmuId)
{
    Reg_Cmu_BfType * const CmuxRegBfPtr = Cmu_RegBfPtr[CmuId];
    Reg_Cmu_WType * const CmuxRegWPtr   = Cmu_RegWPtr[CmuId];
    boolean LocalUnlockResult           = FALSE;
    uint32 CmuRegTemp;

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegBfPtr));
    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    if (CMU_MASK_UNLOCK_REG != ((uint32)CmuxRegBfPtr->CMU_CTRL.LOCK))
    {
        /* Unlock the register */
        CmuRegTemp            = CmuxRegWPtr->CMU_CTRL;
        CmuRegTemp            = (CMU_KEY_UNLOCK_CMU | (CmuRegTemp & CMU_MASK_UNLOCK_CTRL));
        CmuxRegWPtr->CMU_CTRL = CmuRegTemp;
        LocalUnlockResult     = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    CmuxRegBfPtr->CMU_CTRL.CME = 1U;

    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* Lock the register */
        CmuxRegBfPtr->CMU_CTRL.LOCK = CMU_MASK_LOCK_REG;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Disable the CMU.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     none
 *
 */
void Cmu_Disable(const Cmu_IdType CmuId)
{
    Reg_Cmu_BfType * const CmuxRegBfPtr = Cmu_RegBfPtr[CmuId];
    Reg_Cmu_WType * const CmuxRegWPtr   = Cmu_RegWPtr[CmuId];
    boolean LocalUnlockResult           = FALSE;
    uint32 CmuRegTemp;

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegBfPtr));
    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    if (CMU_MASK_UNLOCK_REG != ((uint32)CmuxRegBfPtr->CMU_CTRL.LOCK))
    {
        /* Unlock the register */
        CmuRegTemp            = CmuxRegWPtr->CMU_CTRL;
        CmuRegTemp            = (CMU_KEY_UNLOCK_CMU | (CmuRegTemp & CMU_MASK_UNLOCK_CTRL));
        CmuxRegWPtr->CMU_CTRL = CmuRegTemp;
        LocalUnlockResult     = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    CmuxRegBfPtr->CMU_CTRL.CME = 0U;

    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* Lock the register */
        CmuxRegBfPtr->CMU_CTRL.LOCK = CMU_MASK_LOCK_REG;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Start the measure mode.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     none
 *
 */
void Cmu_StartMeasure(const Cmu_IdType CmuId)
{
    Reg_Cmu_WType * const CmuxRegWPtr = Cmu_RegWPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    CmuxRegWPtr->CMU_STAT = CMU_MASK_MEASURE_START;
}

/**
 * @brief      Get the measure complete status.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     Cmu_MeasureCompleteType: measure status
 * @retval     CMU_MEASURE_COMPLETED: measure completed
 * @retval     CMU_MEASURE_UNCOMPLETED: measure uncompleted
 *
 */
Cmu_MeasureCompleteType Cmu_GetMeasureCompleteStatus(const Cmu_IdType CmuId)
{
    const Reg_Cmu_BfType * const CmuxRegBfPtr = Cmu_RegBfPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegBfPtr));

    return (Cmu_MeasureCompleteType)CmuxRegBfPtr->CMU_STAT.STARTMEA;
}

/**
 * @brief      Read measure result when CMU is working in measure mode. User
 *             needs to make sure the measure is completed before calling this
 *             function, otherwise, the return value is incorrect.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     uint32: measure result
 *
 */
uint32 Cmu_ReadMeasureResult(const Cmu_IdType CmuId)
{
    const Reg_Cmu_WType * const CmuxRegWPtr = Cmu_RegWPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    return (CmuxRegWPtr->CMU_CUMMEARSLT);
}

/**
 * @brief      Get the CMU state.
 *
 * @param[in]  CmuId: select the CMU ID.
 *
 * @return     Cmu_StateType: The CMU state
 * @retval     CMU_STATE_UPDATABLE: CMU configuration can be updated
 * @retval     CMU_STATE_LOCKED:    CMU configuration is locked
 * @retval     CMU_STATE_RUNNING:   CMU is running
 *
 */
Cmu_StateType Cmu_GetState(const Cmu_IdType CmuId)
{
    const Reg_Cmu_BfType * const CmuxRegBfPtr = Cmu_RegBfPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegBfPtr));

    return (Cmu_StateType)(CmuxRegBfPtr->CMU_STAT.MONST);
}

/**
 * @brief      Mask/Unmask interrupt.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL means select both interrupts.
 * @param[in]  IntMask: MASK/UNMASK.
 *
 * @return     none
 *
 */
void Cmu_SetIntMask(const Cmu_IdType CmuId, const Cmu_IntType IntType,
                    const Common_IntMaskType IntMask)
{
    Reg_Cmu_WType * const CmuxRegWPtr = Cmu_RegWPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    if (COMMON_UNMASK == IntMask)
    {
        CmuxRegWPtr->CMU_CTRL |= Cmu_IntMaskTable[IntType];
    }
    else
    {
        CmuxRegWPtr->CMU_CTRL &= ~Cmu_IntMaskTable[IntType];
    }
}

/**
 * @brief      Clear the interrupt flag.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL means clear both interrupt flags.
 *
 * @return     none
 *
 */
void Cmu_ClearIntFlag(const Cmu_IdType CmuId, const Cmu_IntType IntType)
{
    Reg_Cmu_WType * const CmuxRegWPtr = Cmu_RegWPtr[CmuId];

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    CmuxRegWPtr->CMU_STAT = Cmu_IntMaskTable[IntType];
}

/**
 * @brief      Get interrupt status.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL means checking whether either interrupt flag is SET.
 *
 * @return     Common_IntStatusType: Interrupt flag status
 * @retval     SET: The interrupt flag is set
 * @retval     RESET: The interrupt flag is clear
 *
 */
Common_IntStatusType Cmu_GetIntStatus(const Cmu_IdType CmuId, const Cmu_IntType IntType)
{
    const Reg_Cmu_WType * const CmuxRegWPtr = Cmu_RegWPtr[CmuId];
    Common_IntStatusType Status;

    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CmuxRegWPtr));

    Status = COMMON_RESET;
    if ((CmuxRegWPtr->CMU_STAT & Cmu_IntMaskTable[IntType]) != 0U)
    {
        Status = COMMON_SET;
    }
    else
    {
        /* Do nothing */
    }

    return Status;
}

/**
 * @brief      Install cmu interrupt callback function.
 *
 * @param[in]  CmuId: select the CMU ID.
 * @param[in]  IntType: select interrupt type.
 * @note       IntType = CMU_INT_ALL is invalid.
 * @param[in]  CallbackFunc: indicate callback function.
 *
 * @return     none
 *
 */
void Cmu_InstallCallBackFunc(const Cmu_IdType CmuId, const Cmu_IntType IntType,
                             Isr_CbFuncType * const CallbackFunc)
{
    COMMON_ASSERT(CMU_CHECK_EMPTY_POINTER(CallbackFunc));
    /* Make sure the interrupt type is valid */
    if (IntType < CMU_INT_ALL)
    {
        Cmu_IsrCbFunc[CmuId][IntType] = CallbackFunc;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Cmu_Public_FunctionDefinition */

/** @} end of group CMU */

/** @} end of group Z20K148MS_Peripheral_Driver */
