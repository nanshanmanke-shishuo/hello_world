/**************************************************************************************************/
/**
 * @file      : Scm_Drv.c
 * @brief     : SCM module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Scm_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SCM
 *  @{
 */

/** @defgroup Scm_Private_MacroDefinition
 *  @{
 */

#define SCM_UNLOCK_VALUE     (0x5b000000U)
#define SCM_LOCK_VALUE       (0x3c000000U)
#define SCM_INT_NUM          (0x9U)
#define SCM_PFLASH_SIZE_512K (0x2U)

/** @} end of group Scm_Private_MacroDefinition*/

/** @defgroup Scm_Private_TypeDefinition
 *  @{
 */

/** @} end of group Scm_Private_TypeDefinition */

/** @defgroup Scm_Global_VariableDefinition
 *  @{
 */

/** @} end of group Scm_Global_VariableDefinition */

/** @defgroup Scm_Private_VariableDefinition
 *  @{
 */
static Reg_Scm_BfType *const Scm_RegBfPtr = (Reg_Scm_BfType *)SCM_BASE_ADDR; /*!< SCM Register */
static Reg_Scm_WType *const  Scm_RegWPtr = (Reg_Scm_WType *)SCM_BASE_ADDR; /*!< SCM Word Register */

static const uint32 Scm_IntStatusTable[SCM_INT_NUM] = {
    0x00008000U, /*!< CACHE_WBE_INT enable mask*/
    0x00010000U, /*!< CACHE_BE_INT status mask*/
    0x01000000U, /*!< FPU_INEXACT_INT status mask*/
    0x02000000U, /*!< FPU_OVERFLOW_INT status mask*/
    0x04000000U, /*!< FPU_UNDERFLOW_INT status mask*/
    0x08000000U, /*!< FPU_INVALIDOP_INT status mask*/
    0x10000000U, /*!< FPU_DIVZERO_INT status mask*/
    0x20000000U, /*!< FPU_DENORMALIN_INT status mask*/
    0x3F018000U  /*!< SCM All INT status mask*/
};

static uint32 Scm_IntMaskStatus = 0x0U;

static Isr_CbFuncType *Scm_IsrCbFunc[SCM_INT_ALL] = {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
                                                     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR};
/** @} end of group Scm_Private_VariableDefinition */

/** @defgroup Scm_Private_FunctionDeclaration
 *  @{
 */
void                 Scm_FpuErr_DriverIrqHandler(void);
void                 Scm_CacheErr_DriverIrqHandler(void);
LOCAL_INLINE boolean Scm_UnlockSramInitTrig(void);
LOCAL_INLINE void    Scm_LockSramInitTrig(const boolean SavedLockResult);
LOCAL_INLINE boolean Scm_UnlockMiscCtrl3Reg(void);
LOCAL_INLINE void    Scm_LockMiscCtrl3Reg(const boolean SavedLockResult);
LOCAL_INLINE void    Scm_WaitSramInitDoneClear(void);
static void          Scm_IntHandler(void);
/** @} end of group Scm_Private_FunctionDeclaration */

/** @defgroup Scm_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      Unlock SRAM init trigger
 *
 * @param[in]  none
 *
 * @return boolean: SRAM init trigger lock status
 *
 */
LOCAL_INLINE boolean Scm_UnlockSramInitTrig(void)
{
    boolean Ret = FALSE;

    if (0x1U == (uint32)(Scm_RegBfPtr->SCM_RAM_INIT.LOCK))
    {
        /*unlock register*/
        Scm_RegWPtr->SCM_RAM_INIT = SCM_UNLOCK_VALUE;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Lock SRAM init trigger
 *
 * @param[in]  SavedLockResult: The saved SRAM init trigger lock status
 *
 * @return none
 *
 */
LOCAL_INLINE void Scm_LockSramInitTrig(const boolean SavedLockResult)
{
    if ((uint32)SavedLockResult == TRUE)
    {
        /*lock register*/
        Scm_RegWPtr->SCM_RAM_INIT = SCM_LOCK_VALUE;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Unlock MISCCTRL3 register
 *
 * @param[in]  none
 *
 * @return boolean: MISCCTRL3 register lock status
 *
 */
LOCAL_INLINE boolean Scm_UnlockMiscCtrl3Reg(void)
{
    boolean Ret = FALSE;

    if (0x1U == (uint32)(Scm_RegBfPtr->SCM_MISCCTL3.LOCK))
    {
        /*unlock register*/
        Scm_RegWPtr->SCM_MISCCTL3 = SCM_UNLOCK_VALUE;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Lock MISCCTRL3 register
 *
 * @param[in]  SavedLockResult: The saved MISCCTRL3 lock status
 *
 * @return none
 *
 */
LOCAL_INLINE void Scm_LockMiscCtrl3Reg(const boolean SavedLockResult)
{
    if ((uint32)SavedLockResult == TRUE)
    {
        /*lock register*/
        Scm_RegWPtr->SCM_MISCCTL3 = SCM_LOCK_VALUE;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Wait for previous SRAM init done flag to be cleared
 *
 * @param[in]  None
 *
 * @return none
 *
 */
LOCAL_INLINE void Scm_WaitSramInitDoneClear(void)
{
    uint32 Idx;

    for (Idx = 0U; Idx < SCM_SRAM_INIT_DONE_CLEARED_WAIT_CNT; Idx++)
    {
        (void)Scm_RegBfPtr->SCM_RAM_INIT;
    }

    Common_Isb();
}

/**
 * @brief      SCM FPU Error interrupt handler
 *
 * @param[in]  none
 *
 * @return none
 *
 * @note       Users should clear the FPU exception flags manually in their callback functions,
 *             if not, FPU exception will happen again until user clear the FPU exception flags.
 *             The method to clear FPU exception flags is to clear the exception status bits in FPU
 *             register FPSCR, as well as the stacked FPSCR before exception return.
 *             For more information, please refer Arm v7-M Architecture Reference Manual.
 */
static void Scm_IntHandler(void)
{
    uint32 IntStatus;

    /* get interrupt status */
    IntStatus = Scm_RegWPtr->SCM_MISCSTAT1;
    /* only check enabled interrupts */
    IntStatus = IntStatus & Scm_IntMaskStatus;
    /* Only clear cache bit error and Write buffer error flag, the FPU exception
    flags(FPU_INEXACT_FLAG,FPU_OVERFLOW_FLAG, FPU_UNDERFLOW_FLAG, FPU_INVALIDOP_FLAG,
    FPU_DIVZERO_FLAG,FPU_DENORMALIN_FLAG) in register SCM_MISCSTAT1 will not be cleared */
    Scm_RegWPtr->SCM_MISCSTAT1 = IntStatus;

    /* Inexact Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_FPU_INEXACT_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_FPU_INEXACT_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_FPU_INEXACT_INT]();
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

    /* Overflow Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_FPU_OVERFLOW_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_FPU_OVERFLOW_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_FPU_OVERFLOW_INT]();
        }
        else
        {
        }
    }
    else
    {
        /* Do nothing */
    }

    /* Underflow Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_FPU_UNDERFLOW_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_FPU_UNDERFLOW_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_FPU_UNDERFLOW_INT]();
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

    /* Invalidop Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_FPU_INVALIDOP_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_FPU_INVALIDOP_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_FPU_INVALIDOP_INT]();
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

    /* Divzero Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_FPU_DIVZERO_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_FPU_DIVZERO_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_FPU_DIVZERO_INT]();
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

    /* DENORMALIN Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_FPU_DENORMALIN_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_FPU_DENORMALIN_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_FPU_DENORMALIN_INT]();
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

    /* Bit error Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_CACHE_BE_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_CACHE_BE_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_CACHE_BE_INT]();
        }
        else
        {
        }
    }
    else
    {
        /* Do nothing */
    }

    /* Write buffer error Interrupt */
    if ((IntStatus & Scm_IntStatusTable[SCM_CACHE_WBE_INT]) != 0U)
    {
        if (Scm_IsrCbFunc[SCM_CACHE_WBE_INT] != NULL_PTR)
        {
            /* call the callback function */
            Scm_IsrCbFunc[SCM_CACHE_WBE_INT]();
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

    Common_Dsb();
}

/**
 * @brief      SERU Parity Error Interrupt Handler.
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Scm_FpuErr_DriverIrqHandler(void)
{
    Scm_IntHandler();
}

/**
 * @brief      SERU channel error interrupt handler.
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Scm_CacheErr_DriverIrqHandler(void)
{
    Scm_IntHandler();
}

/** @} end of group Scm_Private_FunctionDefinition */

/** @defgroup Scm_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Mask/Unmask specified interrupt type.
 *
 * @param[in]  IntType:  Specified interrupt type.
 *             - SCM_CACHE_WBE_INT
 *             - SCM_CACHE_BE_INT
 *             - SCM_FPU_INEXACT_INT
 *             - SCM_FPU_OVERFLOW_INT
 *             - SCM_FPU_UNDERFLOW_INT
 *             - SCM_FPU_INVALIDOP_INT
 *             - SCM_FPU_DIVZERO_INT
 *             - SCM_FPU_DENORMALIN_INT
 *             - SCM_INT_ALL
 * @param[in]  IntMask:  Interrupt mask/unmask type.
 *             - COMMON_MASK: 1
 *             - COMMON_UNMASK: 0
 *
 * @return none.
 *
 */
void Scm_IntMask(const Scm_IntType IntType, const Common_IntMaskType IntMask)
{
    const uint32 Scm_IntMaskTable[SCM_INT_NUM] = {
        0x00008000U, /*!< CACHE_WBE_INT enable mask*/
        0x00010000U, /*!< CACHE_BE_INT enable mask*/
        0x01000000U, /*!< FPU_INEXACT_INT enable mask*/
        0x02000000U, /*!< FPU_OVERFLOW_INT enable mask*/
        0x04000000U, /*!< FPU_UNDERFLOW_INT enable mask*/
        0x08000000U, /*!< FPU_INVALIDOP_INT enable mask*/
        0x10000000U, /*!< FPU_DIVZERO_INT enable mask*/
        0x20000000U, /*!< FPU_DENORMALIN_INT enable mask*/
        0x3F018000U  /*!< SCM All INT enable mask*/
    };

    COMMON_ASSERT((uint32)IntType < SCM_INT_NUM);

    if (COMMON_MASK == IntMask)
    {
        Scm_RegWPtr->SCM_MISCCTL1 &= (~Scm_IntMaskTable[IntType]);
        Scm_IntMaskStatus &= (~Scm_IntStatusTable[IntType]);
    }
    else
    {
        Scm_IntMaskStatus |= Scm_IntStatusTable[IntType];
        Scm_RegWPtr->SCM_MISCCTL1 |= Scm_IntMaskTable[IntType];
    }
}

/**
 * @brief      Install interrupt callback function
 *
 * @param[in]  IntType: select interrupt type. SCM_INT_ALL is invalid.
 *             - SCM_CACHE_WBE_INT
 *             - SCM_CACHE_BE_INT
 *             - SCM_FPU_INEXACT_INT
 *             - SCM_FPU_OVERFLOW_INT
 *             - SCM_FPU_UNDERFLOW_INT
 *             - SCM_FPU_INVALIDOP_INT
 *             - SCM_FPU_DIVZERO_INT
 *             - SCM_FPU_DENORMALIN_INT
 * @param[in]  CbFunPtr  : callback function pointer
 *
 * @return     None
 *
 */
void Scm_InstallCallBackFunc(const Scm_IntType IntType, Isr_CbFuncType *const CbFunPtr)
{
    COMMON_ASSERT(NULL_PTR != CbFunPtr);

    if (SCM_INT_ALL > IntType)
    {
        Scm_IsrCbFunc[IntType] = CbFunPtr;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Software trigger To TMU
 *
 * @param[in]  SwTrigType: software trigger type
                        - SCM_SWTRIG0
                        - SCM_SWTRIG1
                        - SCM_SWTRIG2
                        - SCM_SWTRIG3
 *
 * @return     None
 *
 */
void Scm_SwTrig(const Scm_SwTrigType SwTrigType)
{
    switch (SwTrigType)
    {
        case SCM_SWTRIG0:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG0 = 0x1U;
            break;
        case SCM_SWTRIG1:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG1 = 0x1U;
            break;
        case SCM_SWTRIG2:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG2 = 0x1U;
            break;
        case SCM_SWTRIG3:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG3 = 0x1U;
            break;
        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief      Clear software trigger to TMU
 *
 * @param[in]  SwTrigType: software trigger type
                        - SCM_SWTRIG0
                        - SCM_SWTRIG1
                        - SCM_SWTRIG2
                        - SCM_SWTRIG3
 *
 * @return     None
 *
 */
void Scm_ClearSwTrig(const Scm_SwTrigType SwTrigType)
{
    switch (SwTrigType)
    {
        case SCM_SWTRIG0:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG0 = 0U;
            break;
        case SCM_SWTRIG1:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG1 = 0U;
            break;
        case SCM_SWTRIG2:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG2 = 0U;
            break;
        case SCM_SWTRIG3:
            Scm_RegBfPtr->SCM_MISCCTL1.SWTRIG3 = 0U;
            break;
        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief      Set Xbar master priority
 *
 * @param[in]  PriorityType: Xbar master priority type
 *                  - COMMON_ENABLE  round robin, the master last has the lowest priority.
 *                  - COMMON_DISABLE fixed priority, DMA>CPU.
 *
 * @return     None
 *
 */
void Scm_SetXbarMasterPriority(const Common_ControlStateType PriorityType)
{
    Scm_RegBfPtr->SCM_MISCCTL1.XBAR_ROUND_ROBIN = (uint32)PriorityType;
}

/**
 * @brief      Cache Enablement
 *
 * @param[in]  CacheCtrl: Disable or enable cache
 *                     - COMMON_DISABLE
 *                     - COMMON_ENABLE
 *
 * @return     None
 * @note       If cache is enabled, cache parity miss will be enabled.
 *             If cache is disabled, cache parity miss will be disabled.
 *             It is recommended to clear cache SRAM before enabling cache.
 *
 *
 */
void Scm_EnableCache(const Common_ControlStateType CacheCtrl)
{
    uint32 CacheDisable;

    if (COMMON_DISABLE == CacheCtrl)
    {
        CacheDisable = 0x1U;
        Scm_RegBfPtr->SCM_MISCCTL1.CCACHE_PARITY_MISS_EN = (uint32)COMMON_DISABLE;
    }
    else
    {
        CacheDisable = 0U;
        Scm_RegBfPtr->SCM_MISCCTL1.CCACHE_PARITY_MISS_EN = (uint32)COMMON_ENABLE;
    }

    Scm_RegBfPtr->SCM_MISCCTL1.CACHE_DIS = CacheDisable;
}

/**
 * @brief      Cache Parity Fault Enablement
 *
 * @param[in]  ParityFaultCtrl: Disable or enable parity fault
 *                     - COMMON_DISABLE
 *                     - COMMON_ENABLE
 *
 * @return     None
 *
 */
void Scm_EnableParityFault(const Common_ControlStateType ParityFaultCtrl)
{
    Scm_RegBfPtr->SCM_MISCCTL1.CCACHE_PARITY_FAULT_EN = (uint32)ParityFaultCtrl;
}

/**
 * @brief      Cache Parity Miss Enablement
 *
 * @param[in]  parityMissCtrl: Disable or enable parity miss
 *                     - COMMON_DISABLE
 *                     - COMMON_ENABLE
 *
 * @return     None
 *
 */
void Scm_EnableParityMiss(const Common_ControlStateType ParityMissCtrl)
{
    Scm_RegBfPtr->SCM_MISCCTL1.CCACHE_PARITY_MISS_EN = (uint32)ParityMissCtrl;
}

/**
 * @brief      Cache Clear
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Scm_ClearCache(void)
{
    uint32 Primask;

    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing*/
    }

    /* Perform Cache clear */
    Scm_RegBfPtr->SCM_MISCCTL1.CCACHE_CLR = 0x1U;
    /* Perform Cache clear disable*/
    Scm_RegBfPtr->SCM_MISCCTL1.CCACHE_CLR = 0U;

    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing*/
    }
}

/**
 * @brief      Set TIM2 channel1 input source selection
 *
 * @param[in]  SelectionType: TIM2 channel1 input source selection type
 *                     - COMMON_DISABLE TIM2_CH1 is default.
 *                     - COMMON_ENABLE  TIM2_CH1 is from XOR (TIM2 CH0, TIM2 CH1, TIM1 CH1).
 *
 * @return     None
 *
 */
void Scm_SetTim2Ch1Selection(const Common_ControlStateType SelectionType)
{
    Scm_RegBfPtr->SCM_MISCCTL2.SIM_TIM2_CH1SEL = (uint32)SelectionType;
}
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
/**
 * @brief      ADC channel mux selection
 *
 * @param[in]  ChMuxType: Channel select mux type
 *                     - SCM_ADC1_CH14_MUX_PTB0_TYPE
 *                     - SCM_ADC1_CH14_MUX_PTB15_TYPE
 *                     - SCM_ADC1_CH15_MUX_PTB1_TYPE
 *                     - SCM_ADC1_CH15_MUX_PTB16_TYPE
 *
 * @return     None
 *
 */
void Scm_SelectAdcChannelMux(const Scm_AdcChannelMuxType ChMuxType)
{
    switch (ChMuxType)
    {
        case SCM_ADC1_CH14_MUX_PTB0_TYPE:
            Scm_RegBfPtr->SCM_MISCCTL2.ADC1_CH14_SEL = (uint32)COMMON_DISABLE;
            break;
        case SCM_ADC1_CH14_MUX_PTB15_TYPE:
            Scm_RegBfPtr->SCM_MISCCTL2.ADC1_CH14_SEL = (uint32)COMMON_ENABLE;
            break;
        case SCM_ADC1_CH15_MUX_PTB1_TYPE:
            Scm_RegBfPtr->SCM_MISCCTL2.ADC1_CH15_SEL = (uint32)COMMON_DISABLE;
            break;
        case SCM_ADC1_CH15_MUX_PTB16_TYPE:
            Scm_RegBfPtr->SCM_MISCCTL2.ADC1_CH15_SEL = (uint32)COMMON_ENABLE;
            break;
        default:
            /* Do nothing */
            break;
    }
}
#endif
/**
 * @brief      SRAM init enable control function
 *
 * @param[in]  Cmd:  SRAM init enable
 *                   - COMMON_ENABLE
 *                   - COMMON_DISABLE
 *
 * @return     None
 *
 */
void Scm_EnableSramInit(const Common_ControlStateType Cmd)
{
    Scm_RegBfPtr->SCM_MISCCTL2.RAM_INIT_EN = (uint32)Cmd;
}

/**
 * @brief      SRAM Init Trig Function
 *
 * @param[in]  SramType:  SRAM type
 *                   - SCM_SRAML_TYPE
 *                   - SCM_SRAMU_TYPE
 *                   - SCM_SRAMR_TYPE
 *                   - SCM_SRAMC_TYPE
 *
 * @return     status
 *                   - COMMON_ERR - some error.
 *                   - COMMON_SUCC - successful
 * @note       It is recommended to disable cache before triggering SRAM initialization of cache
 SRAM, or hard fault will happen.
 */
Common_ResultStatusType Scm_TrigSramInit(const Scm_SramType SramType)
{
    volatile uint32         LocalCnt = 0x0U;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    boolean                 LockStatus;

    LockStatus = Scm_UnlockSramInitTrig();

    if (SCM_SRAML_TYPE == SramType)
    {
        Scm_RegBfPtr->SCM_RAM_INIT.SRAML_INIT_TRIG = 0x1U;
        /*After trigger SRAM initialization, it shall wait for SRAML_INIT_DONE for 7
        bus clock at least*/
        Scm_WaitSramInitDoneClear();
        while (0x1U != (uint32)Scm_RegBfPtr->SCM_RAM_INIT.SRAML_INIT_DONE)
        {
            if (LocalCnt > (uint32)SCM_SRAM_INIT_TIMEOUT_WAIT_CNT)
            {
                RetVal = COMMON_ERR;
                break;
            }
            else
            {
                LocalCnt++;
            }
        }
        Scm_RegBfPtr->SCM_RAM_INIT.SRAML_INIT_TRIG = 0U;
    }
    else if (SCM_SRAMU_TYPE == SramType)
    {
        Scm_RegBfPtr->SCM_RAM_INIT.SRAMU_INIT_TRIG = 0x1U;
        /*After trigger SRAM initialization, it shall wait for SRAMU_INIT_DONE for 7
        bus clock at least*/
        Scm_WaitSramInitDoneClear();
        while (0x1U != (uint32)Scm_RegBfPtr->SCM_RAM_INIT.SRAMU_INIT_DONE)
        {
            if (LocalCnt > SCM_SRAM_INIT_TIMEOUT_WAIT_CNT)
            {
                RetVal = COMMON_ERR;
                break;
            }
            else
            {
                LocalCnt++;
            }
        }
        Scm_RegBfPtr->SCM_RAM_INIT.SRAMU_INIT_TRIG = 0U;
    }
    else if (SCM_SRAMR_TYPE == SramType)
    {
        Scm_RegBfPtr->SCM_RAM_INIT.SRAM_RET_INIT_TRIG = 0x1U;
        /*After trigger SRAM initialization, it shall wait for SRAM_RET_INIT_DONE for 7
        bus clock at least*/
        Scm_WaitSramInitDoneClear();
        while (0x1U != (uint32)Scm_RegBfPtr->SCM_RAM_INIT.SRAM_RET_INIT_DONE)
        {
            if (LocalCnt > SCM_SRAM_INIT_TIMEOUT_WAIT_CNT)
            {
                RetVal = COMMON_ERR;
                break;
            }
            else
            {
                LocalCnt++;
            }
        }
        Scm_RegBfPtr->SCM_RAM_INIT.SRAM_RET_INIT_TRIG = 0U;
    }
    else if (SCM_SRAMC_TYPE == SramType)
    {
        Scm_RegBfPtr->SCM_RAM_INIT.CACHE_SRAM_INIT_TRIG = 0x1U;
        /*After trigger SRAM initialization, it shall wait for CACHE_SRAM_INIT_DONE for 7
        bus clock at least*/
        Scm_WaitSramInitDoneClear();
        while (0x1U != (uint32)Scm_RegBfPtr->SCM_RAM_INIT.CACHE_SRAM_INIT_DONE)
        {
            if (LocalCnt > SCM_SRAM_INIT_TIMEOUT_WAIT_CNT)
            {
                RetVal = COMMON_ERR;
                break;
            }
            else
            {
                LocalCnt++;
            }
        }
        Scm_RegBfPtr->SCM_RAM_INIT.CACHE_SRAM_INIT_TRIG = (uint32)0U;
    }
    else
    {
        /* Do nothing */
    }

    Scm_LockSramInitTrig(LockStatus);

    return RetVal;
}
/**
 * @brief      Get cache bit error information when bit error happens.
 *
 * @param[in]  BeInfo: Pointer to cache bit error information.
 *
 * @return none
 *
 */
void Scm_GetCacheBeInfo(Scm_CacheBeInfoType *const BeInfo)
{
    if (BeInfo != NULL_PTR)
    {
        BeInfo->AccessSize = (Scm_AccessSizeType)Scm_RegBfPtr->SCM_MISCSTAT1.CACHE_BE_HSIZE;
        BeInfo->CpuMode = (Scm_CpuModeType)Scm_RegBfPtr->SCM_MISCSTAT1.CACHE_BE_SUPV;
        BeInfo->Master = (Scm_MasterType)Scm_RegBfPtr->SCM_MISCSTAT1.CACHE_BE_HMAST;
    }
    else
    {
        /* Do nothing */
    }
}
/**
 * @brief      Get cache availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: Cache is not available
 *                   COMMON_SET: Cache is available
 *
 */
Common_FlagStatusType Scm_GetCacheAvailability(void)
{
    Common_FlagStatusType Status;

    if (0U != (uint32)Scm_RegBfPtr->SCM_CHIPOPT.CCACHE_AVAILABLE)
    {
        Status = COMMON_RESET;
    }
    else
    {
        Status = COMMON_SET;
    }

    return Status;
}

/**
 * @brief      Get FPU availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: FPU is not available
 *                   COMMON_SET: FPU is available
 *
 */
Common_FlagStatusType Scm_GetFpuAvailability(void)
{
    Common_FlagStatusType Status;

    if (0U != (uint32)Scm_RegBfPtr->SCM_CHIPOPT.FPU_AVAILABLE)
    {
        Status = COMMON_RESET;
    }
    else
    {
        Status = COMMON_SET;
    }

    return Status;
}

/**
 * @brief      Get MPU availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: MPU is not available
 *                   COMMON_SET: MPU is available
 *
 */
Common_FlagStatusType Scm_GetMpuAvailability(void)
{
    Common_FlagStatusType Status;

    if (0U != (uint32)Scm_RegBfPtr->SCM_CHIPOPT.MPU_AVAILABLE)
    {
        Status = COMMON_RESET;
    }
    else
    {
        Status = COMMON_SET;
    }

    return Status;
}

/**
 * @brief      Get Program Flash Size
 *
 * @param[in]  None
 *
 * @return     Program Flash Size
 *
 */
Scm_ProgramFlashSizeType Scm_GetProgramFlashSize(void)
{
    Scm_ProgramFlashSizeType PflashSize;

    if ((uint32)Scm_RegBfPtr->SCM_FLSCFG.PFSIZE == SCM_PFLASH_SIZE_512K)
    {
        PflashSize = SCM_PFSIZE512K_TYPE;
    }
    else
    {
        PflashSize = SCM_PFSIZE1M_TYPE;
    }

    return PflashSize;
}

/**
 * @brief      Get SRAM size
 *
 * @param[in]  None
 *
 * @return     SRAM size
 *
 */
Scm_SramSizeType Scm_GetSramSize(void)
{
    return (Scm_SramSizeType)Scm_RegBfPtr->SCM_RAMCFG.RAMSIZE;
}

/**
 * @brief      Get Cache Size
 *
 * @param[in]  None
 *
 * @return     Cache Size
 *
 */
Scm_CacheSizeType Scm_GetCacheSize(void)
{
    return (Scm_CacheSizeType)Scm_RegBfPtr->SCM_RAMCFG.CACHESIZE;
}

/**
 * @brief      Get Device ID
 *
 * @param[in]  none
 *
 * @return     Device ID
 *
 */
Scm_DeviceIdType Scm_GetDeviceId(void)
{
    Scm_DeviceIdType DevId;

    DevId.PackageId = (uint8)(Scm_RegBfPtr->SCM_DEVID.PACKAGE_ID);
    DevId.FeatureId = (uint8)(Scm_RegBfPtr->SCM_DEVID.FEATURE_ID);
    DevId.RevisionId = (uint8)(Scm_RegBfPtr->SCM_DEVID.REV_ID);
    DevId.FamilyId = (uint8)(Scm_RegBfPtr->SCM_DEVID.FAMILY_ID);
    DevId.SubFamilyId = (uint8)(Scm_RegBfPtr->SCM_DEVID.SUBFAMILY_ID);
    DevId.SeriesId = (uint8)(Scm_RegBfPtr->SCM_DEVID.SERIES_ID);
    DevId.MemSizeId = (uint8)(Scm_RegBfPtr->SCM_DEVID.MEMSIZE_ID);

    return DevId;
}

/**
 * @brief      Get Unique Identification 0
 *
 * @param[in]  IdType : Unique ID type
 *                   - SCM_UNIQUE0_TYPE
 *                   - SCM_UNIQUE1_TYPE
 *                   - SCM_UNIQUE2_TYPE
 *                   - SCM_UNIQUE3_TYPE
 *
 * @return     Unique IDx
 *
 */
uint32 Scm_GetUniqueId(const Scm_UniqueIdType IdType)
{
    uint32 UniqueID;

    COMMON_ASSERT((uint32)IdType <= (uint32)SCM_UNIQUE3_TYPE);
    UniqueID = Scm_RegWPtr->SCM_UNIQUEn[IdType];

    return UniqueID;
}

/**
 * @brief      Set boot from SRAMU enable/disable
 *
 * @param[in]  ControlState: Disable or enable boot from SRAMU
 *                  - COMMON_ENABLE  boot from SRAMU
 *                  - COMMON_DISABLE  boot from flash
 *
 * @return     None
 *
 */
void Scm_SetBootFromSramu(const Common_ControlStateType ControlState)
{
    boolean LockStatus;

    LockStatus = Scm_UnlockMiscCtrl3Reg();

    Scm_RegBfPtr->SCM_MISCCTL3.BOOT_FROM_SRAMU = (uint32)ControlState;

    Scm_LockMiscCtrl3Reg(LockStatus);
}

/**
 * @brief      Get ZHXKey availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: ZHXKey is not available
 *                   COMMON_SET: ZHXKey is available
 *
 */
Common_FlagStatusType Scm_GetZHXKeyAvailability(void)
{
    return (Common_FlagStatusType)Scm_RegBfPtr->SCM_MISCCTL3.ZHX_KEY_ENABLE;
}

/**
 * @brief      Get Sram ECC state.
 *
 * @param[in]  SramType: select which SRAM to config:
 *                    - SCM_SRAML_TYPE
 *                    - SCM_SRAMU_TYPE
 *
 * @return     Sram ECC status :
 *                 - COMMON_ENABLE: Sram ECC enable
 *                 - COMMON_DISABLE: Sram ECC disable
 *
 */
Common_ControlStateType Scm_GetSramEccState(const Scm_SramType SramType)
{
    Common_ControlStateType State = COMMON_DISABLE;

    if (SCM_SRAML_TYPE == SramType)
    {
        State = (Common_ControlStateType)Scm_RegBfPtr->SCM_ECCOPT.SRAM0_ECC_EN;
    }
    else if (SCM_SRAMU_TYPE == SramType)
    {
        State = (Common_ControlStateType)Scm_RegBfPtr->SCM_ECCOPT.SRAM1_ECC_EN;
    }
    else
    {
        /* Do nothing */
    }

    return State;
}

/** @} end of group Scm_Public_FunctionDefinition */

/** @} end of group SCM */

/** @} end of group Z20K148MS_Peripheral_Driver */
