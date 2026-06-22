/**************************************************************************************************/
/**
 * @file      : Tim_Drv.c
 * @brief     : TIM module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Tim_Drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TIM
 *  @{
 */

/** @defgroup TIM_Private_Defines
 *  @{
 */
#define TIM_CH_INT_MASK         (0x00000020U)
#define TIM_RLDF_INT_MASK       (0x000002FFU)
#define TIM_TOF_INT_MASK        (0x000001FFU)
#define TIM_FAULT_INT_MASK      (0x0000000FU)
#define TIM_OUTSWCR_MASK        (0xFFFFFF00U)
#define TIM_OUTSWCROCV_MASK     (0x00FFU)
#define TIM_ALLCHANNEL_INT_MASK (0x000000FFU)
#define TIM_OUTSWCR_SHIFT       (0x8U)
#define TIM_SWCTRLVAL_MASK      (0x0000FF00U)
#define TIM_EDGEPWM_MASK        (0x8U)

#define TIM_GLBSR_WPDIS_MASK (0x7FFU)

#define TIM_CMCN_ELS_MASK   (0xFCU)
#define TIM_CMCN_CHF_MASK   (0x020U)
#define TIM_CMCN_CMS_MASK   (0xF3U)
#define TIM_CMCN_ICRST_MASK (0x7FU)
#define TIM_CMCN_DMA_MASK   (0xBFU)
#define TIM_CMCN_CHIE_MASK  (0xEFU)

#define TIM_CMCN_CMS_SHIFT   (0x2U)
#define TIM_CMCN_DMA_SHIFT   (0x6U)
#define TIM_CMCN_CHIE_SHIFT  (0x4U)
#define TIM_CMCN_ICRST_SHIFT (0x7U)

#define TIM_FLTSR_WPEN_MASK    (0x7FU)
#define TIM_FLTSR_FAULTF0_MASK (0x1EU)
#define TIM_FLTSR_FAULTF1_MASK (0x1DU)
#define TIM_FLTSR_FAULTF2_MASK (0x1BU)
#define TIM_FLTSR_FAULTF3_MASK (0x17U)

#define TIM_TRIG_ALLFLAG_MASK (0x70000U)
#define TIM_TRIGF_MASK        (0x60000U)
#define TIM_PWM0TRIGF_MASK    (0x50000U)
#define TIM_PWM1TRIGF_MASK    (0x30000U)
#define TIM_TRIGF_SHIFT       (0x10U)
#define TIM_PWM0TRIGF_SHIFT   (0x11U)
#define TIM_PWM1TRIGF_SHIFT   (0x12U)
#define TIM_PWM0PTRIGF_MASK   (0xFFEFFU)
#define TIM_PWM0PTRIGF_SHIFT  (0x8U)
#define TIM_PWM1PTRIGF_MASK   (0xFF7FFU)
#define TIM_PWM1PTRIGF_SHIFT  (0xBU)

#define TIM_PWM0NTRIGF_MASK  (0xFFDFFU)
#define TIM_PWM0NTRIGF_SHIFT (0x9U)
#define TIM_PWM1NTRIGF_MASK  (0xFEFFFU)
#define TIM_PWM1NTRIGF_SHIFT (0xCU)

#define TIM_PWM0CTRIGF_MASK  (0xFFBFFU)
#define TIM_PWM0CTRIGF_SHIFT (0xAU)
#define TIM_PWM1CTRIGF_MASK  (0xFDFFFU)
#define TIM_PWM1CTRIGF_SHIFT (0xDU)

#define TIM_INITRIGE_MASK  (0xFBFFFU)
#define TIM_INITRIGE_SHIFT (0xEU)

#define TIM_FAULT_FLAG (0x10U)

/*@} end of group TIM_Private_Defines */

/** @defgroup TIM_Private_Variables
 *  @{
 */

/**
 *  @brief TIM0, TIM1, TIM2, TIM3 address array
 */

static Reg_Tim_BfType *const Tim_RegBfPtr[TIM_INSTANCE_NUM] = {
#if (TIM_INSTANCE_NUM == 4U)
    (Reg_Tim_BfType *)TIM0_BASE_ADDR, 
    (Reg_Tim_BfType *)TIM1_BASE_ADDR,
    (Reg_Tim_BfType *)TIM2_BASE_ADDR,
    (Reg_Tim_BfType *)TIM3_BASE_ADDR
#else
    (Reg_Tim_BfType *)TIM0_BASE_ADDR, 
    (Reg_Tim_BfType *)TIM1_BASE_ADDR,
    (Reg_Tim_BfType *)TIM2_BASE_ADDR 
#endif
};

/**
 *  @brief TIM0, TIM1, TIM2, TIM3 address array
 */
static Reg_Tim_WType *const Tim_RegWPtr[TIM_INSTANCE_NUM] = {
#if (TIM_INSTANCE_NUM == 4U) 
    (Reg_Tim_WType *)TIM0_BASE_ADDR, 
    (Reg_Tim_WType *)TIM1_BASE_ADDR,
    (Reg_Tim_WType *)TIM2_BASE_ADDR,
    (Reg_Tim_WType *)TIM3_BASE_ADDR
#else
    (Reg_Tim_WType *)TIM0_BASE_ADDR, 
    (Reg_Tim_WType *)TIM1_BASE_ADDR,
    (Reg_Tim_WType *)TIM2_BASE_ADDR
#endif
};

static Isr_CbFuncType *TimIsrCbFunc[TIM_INSTANCE_NUM][TIM_INT_ALL] = {
#if (TIM_INSTANCE_NUM == 4U)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR}
#else
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR}
#endif
};

/*@} end of group TIM_Private_Variables */

/** @defgroup TIM_Global_Variables
 *  @{
 */

/*@} end of group TIM_Global_Variables */

/** @defgroup TIM_Private_FunctionDeclaration
 *  @{
 */

LOCAL_INLINE boolean Tim_UnlockRegAccess(const Tim_IdType TimId);
LOCAL_INLINE void    Tim_LockRegAccess(const Tim_IdType TimId, const boolean SavedUnlockResult);

static void Tim_ChIntHandler(const Tim_IdType TimId);
static void Tim_FaultIntHandler(const Tim_IdType TimId);
static void Tim_OverflowIntHandler(const Tim_IdType TimId);
static void Tim_RlflIntHandler(const Tim_IdType TimId);

void Tim0_Ch_DriverIrqHandler(void);
void Tim0_Fault_DriverIrqHandler(void);
void Tim0_Overflow_DriverIrqHandler(void);
void Tim0_Rlfl_DriverIrqHandler(void);
void Tim1_Ch_DriverIrqHandler(void);
void Tim1_Fault_DriverIrqHandler(void);
void Tim1_Overflow_DriverIrqHandler(void);
void Tim1_Rlfl_DriverIrqHandler(void);
void Tim2_Ch_DriverIrqHandler(void);
void Tim2_Fault_DriverIrqHandler(void);
void Tim2_Overflow_DriverIrqHandler(void);
void Tim2_Rlfl_DriverIrqHandler(void);
#if (TIM_INSTANCE_NUM == 4U)
void Tim3_Ch_DriverIrqHandler(void);
void Tim3_Fault_DriverIrqHandler(void);
void Tim3_Overflow_DriverIrqHandler(void);
void Tim3_Rlfl_DriverIrqHandler(void);
#endif

/*@} end of group TIM_Private_FunctionDeclaration */

/** @defgroup TIM_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      This function unlocks TIM registers if write access is not allowed.
 *
 * @param[in]  TimId:  Select the TIM ID
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Tim_UnlockRegAccess(const Tim_IdType TimId)
{
    boolean Ret;
    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);
    Ret = (boolean)(Tim_RegBfPtr[TimId]->TIM_FLTSR.WPEN);
    /* check if write access of TIM register is locked or not */
    if (TRUE == (uint32)Ret)
    {
        /* unlock write access */
        Tim_RegWPtr[TimId]->TIM_GLBSR = (uint32)TIM_GLBSR_WPDIS_MASK;
    }
    else
    {
        /* Do nothing*/
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of TIM registers.
 *
 *
 * @param[in]  TimId:  Select the TIM ID
 * @param[in]  SavedUnlockResult: Saved unlock result.
 *             TRUE: unlock is executed
 *             FALSE: unlock is not executed
 * @retval  none
 *
 */
LOCAL_INLINE void Tim_LockRegAccess(const Tim_IdType TimId, const boolean SavedUnlockResult)
{
    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);
    if (TRUE == (uint32)SavedUnlockResult)
    {
        /* lock write access */
        Tim_RegWPtr[TimId]->TIM_FLTSR = TIM_FLTSR_WPEN_MASK;
    }
    else
    {
        /* Do nothing*/
    }
}

/**
 * @brief      TIM channel interrupt handle
 *
 * @param[in]  TimId:  Select the TIM ID
 *
 *
 * @return none
 *
 */
static void Tim_ChIntHandler(const Tim_IdType TimId)
{
    uint32 TimChannel;
    uint32 IntStatus;
    uint32 TimIntStatus;
    const Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    /* Check the parameters */

    IntStatus = Timwx->TIM_GLBSR & TIM_ALLCHANNEL_INT_MASK;

    for (TimChannel = (uint32)TIM_INT_CH0; TimChannel <= (uint32)TIM_INT_CH7; TimChannel++)
    {
        if ((0U != (IntStatus & ((uint32)1U << TimChannel))) &&
            (1U == (uint32)(Timx->TIM_CMC[TimChannel].CHIE)))
        {
            /* get interrupt status */
            TimIntStatus = Timwx->TIM_CMC[TimChannel];
            /* only check enabled interrupts */
            TimIntStatus = TimIntStatus & (~(uint32)(TIM_CH_INT_MASK));
            /* clear interrupt status */
            Timwx->TIM_CMC[TimChannel] = TimIntStatus;
            if (TimIsrCbFunc[TimId][TimChannel] != NULL_PTR)
            {
                /* call the callback function */
                TimIsrCbFunc[TimId][TimChannel]();
            }
            else
            {
                /*Do nothing*/
            }
        }
        else
        {
            /*Do nothing*/
        }
    }
}

/**
 * @brief      TIM fault interrupt handle
 *
 * @param[in]  TimId:  Select the TIM ID
 *
 *
 * @return none
 *
 */
static void Tim_FaultIntHandler(const Tim_IdType TimId)
{
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    if ((Timwx->TIM_FLTSR & TIM_FAULT_FLAG) != 0U)
    {
        /* clear interrupt status */
        Timwx->TIM_FLTSR = TIM_FAULT_INT_MASK;
    }
    else
    {
        /* Do nothing */
    }
    /* Fault Control Interrupt */
    if (TimIsrCbFunc[TimId][TIM_INT_FAULT] != NULL_PTR)
    {
        /* call the callback function */
        TimIsrCbFunc[TimId][TIM_INT_FAULT]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      TIM overflow interrupt handle
 *
 * @param[in]  TimId:  Select the TIM ID
 *
 *
 * @return none
 *
 */
static void Tim_OverflowIntHandler(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
	
    if (0x1U == (uint32)Timx->TIM_GLBSR.TOF)
    {
        /* clear interrupt status */
        Timwx->TIM_GLBSR = (uint32)TIM_TOF_INT_MASK;
    }
    else
    {
        /* Do nothing */
    }
    /* Timer overflow Interrupt */
    if (TimIsrCbFunc[TimId][TIM_INT_TO] != NULL_PTR)
    {
        /* call the callback function */
        TimIsrCbFunc[TimId][TIM_INT_TO]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      TIM reload flag interrupt handle
 *
 * @param[in]  TimId:  Select the TIM ID
 *
 * @return none
 *
 */
static void Tim_RlflIntHandler(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
	
    if (0x1U == (uint32)Timx->TIM_GLBSR.RLDF)
    {
        /* clear interrupt status */
        Timwx->TIM_GLBSR = (uint32)(TIM_RLDF_INT_MASK);
    }
    else
    {
        /* Do nothing */
    }
    /* Reload Interrupt */
    if (TimIsrCbFunc[TimId][TIM_INT_RLD] != NULL_PTR)
    {
        /* call the callback function */
        TimIsrCbFunc[TimId][TIM_INT_RLD]();
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      TIM0 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim0_Ch_DriverIrqHandler(void)
{
    Tim_ChIntHandler(TIM0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM0 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim0_Fault_DriverIrqHandler(void)
{
    Tim_FaultIntHandler(TIM0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM0 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim0_Overflow_DriverIrqHandler(void)
{
    Tim_OverflowIntHandler(TIM0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM0 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim0_Rlfl_DriverIrqHandler(void)
{
    Tim_RlflIntHandler(TIM0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM1 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim1_Ch_DriverIrqHandler(void)
{
    Tim_ChIntHandler(TIM1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM1 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim1_Fault_DriverIrqHandler(void)
{
    Tim_FaultIntHandler(TIM1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM1 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim1_Overflow_DriverIrqHandler(void)
{
    Tim_OverflowIntHandler(TIM1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM1 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim1_Rlfl_DriverIrqHandler(void)
{
    Tim_RlflIntHandler(TIM1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM2 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim2_Ch_DriverIrqHandler(void)
{
    Tim_ChIntHandler(TIM2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM2 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim2_Fault_DriverIrqHandler(void)
{
    Tim_FaultIntHandler(TIM2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM2 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim2_Overflow_DriverIrqHandler(void)
{
    Tim_OverflowIntHandler(TIM2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM2 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim2_Rlfl_DriverIrqHandler(void)
{
    Tim_RlflIntHandler(TIM2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

#if (TIM_INSTANCE_NUM == 4U)
/**
 * @brief      TIM3 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim3_Ch_DriverIrqHandler(void)
{
    Tim_ChIntHandler(TIM3_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM3 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim3_Fault_DriverIrqHandler(void)
{
    Tim_FaultIntHandler(TIM3_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM3 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim3_Overflow_DriverIrqHandler(void)
{
    Tim_OverflowIntHandler(TIM3_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      TIM3 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Tim3_Rlfl_DriverIrqHandler(void)
{
    Tim_RlflIntHandler(TIM3_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif

/**
 * @brief       TIM Set Combine enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  PairId:       Select paired id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
static inline void Tim_SetCombineCmd(const Tim_IdType TimId, const Tim_PairIdType PairId,
                                     const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (PairId)
    {
        case TIM_PAIR_CHANNEL_0:
            Timx->TIM_PCR.COMB0 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_1:
            Timx->TIM_PCR.COMB1 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_2:
            Timx->TIM_PCR.COMB2 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_3:
            Timx->TIM_PCR.COMB3 = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Set deadtime function enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  PairId:       Select paired id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
static inline void Tim_SetDeadTimeCmd(const Tim_IdType TimId, const Tim_PairIdType PairId,
                                      const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (PairId)
    {
        case TIM_PAIR_CHANNEL_0:
            Timx->TIM_PCR.DTEN0 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_1:
            Timx->TIM_PCR.DTEN1 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_2:
            Timx->TIM_PCR.DTEN2 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_3:
            Timx->TIM_PCR.DTEN3 = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Set fault control enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  PairId:       Select paired id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
static inline void Tim_SetFaultCtrlCmd(const Tim_IdType TimId, const Tim_PairIdType PairId,
                                       const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (PairId)
    {
        case TIM_PAIR_CHANNEL_0:
            Timx->TIM_PCR.FCTLEN0 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_1:
            Timx->TIM_PCR.FCTLEN1 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_2:
            Timx->TIM_PCR.FCTLEN2 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_3:
            Timx->TIM_PCR.FCTLEN3 = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Set Sync CCV register enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  PairId:       Select paired id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
static inline void Tim_SetSyncPairCCVCmd(const Tim_IdType TimId, const Tim_PairIdType PairId,
                                         const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (PairId)
    {
        case TIM_PAIR_CHANNEL_0:
            Timx->TIM_PCR.SYNCEN0 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_1:
            Timx->TIM_PCR.SYNCEN1 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_2:
            Timx->TIM_PCR.SYNCEN2 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_3:
            Timx->TIM_PCR.SYNCEN3 = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM Set dual edge capture function enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  PairId:       Select paired id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
static inline void Tim_SetDualEdgeCaptureCmd(const Tim_IdType TimId, const Tim_PairIdType PairId,
                                             const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (PairId)
    {
        case TIM_PAIR_CHANNEL_0:
            Timx->TIM_PCR.DECAPEN0 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_1:
            Timx->TIM_PCR.DECAPEN1 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_2:
            Timx->TIM_PCR.DECAPEN2 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_3:
            Timx->TIM_PCR.DECAPEN3 = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Set dual edge decap enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  PairId:       Select paired id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
static inline void Tim_SetDualEdgeDecapCmd(const Tim_IdType TimId, const Tim_PairIdType PairId,
                                           const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (PairId)
    {
        case TIM_PAIR_CHANNEL_0:
            Timx->TIM_PCR.DECAP0 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_1:
            Timx->TIM_PCR.DECAP1 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_2:
            Timx->TIM_PCR.DECAP2 = (uint32)Cmd;
            break;

        case TIM_PAIR_CHANNEL_3:
            Timx->TIM_PCR.DECAP3 = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Set output polarity Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Polarity:     Polarity value.
 *
 * @return none
 *
 */
static inline void Tim_SetOutputPolarity(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                                         const Tim_PolarityType Polarity)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timx->TIM_OUTCR.POL0 = (uint32)Polarity;
            break;

        case TIM_CHANNEL_1:
            Timx->TIM_OUTCR.POL1 = (uint32)Polarity;
            break;

        case TIM_CHANNEL_2:
            Timx->TIM_OUTCR.POL2 = (uint32)Polarity;
            break;

        case TIM_CHANNEL_3:
            Timx->TIM_OUTCR.POL3 = (uint32)Polarity;
            break;
        case TIM_CHANNEL_4:
            Timx->TIM_OUTCR.POL4 = (uint32)Polarity;
            break;

        case TIM_CHANNEL_5:
            Timx->TIM_OUTCR.POL5 = (uint32)Polarity;
            break;

        case TIM_CHANNEL_6:
            Timx->TIM_OUTCR.POL6 = (uint32)Polarity;
            break;

        case TIM_CHANNEL_7:
            Timx->TIM_OUTCR.POL7 = (uint32)Polarity;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Set output init value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Val:          Level value.
 *
 * @return none
 *
 */
static inline void Tim_SetOutputInitValue(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                                          const Tim_OutputStatusType status)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timx->TIM_OUTCR.INIT0 = (uint32)status;
            break;

        case TIM_CHANNEL_1:
            Timx->TIM_OUTCR.INIT1 = (uint32)status;
            break;

        case TIM_CHANNEL_2:
            Timx->TIM_OUTCR.INIT2 = (uint32)status;
            break;

        case TIM_CHANNEL_3:
            Timx->TIM_OUTCR.INIT3 = (uint32)status;
            break;
        case TIM_CHANNEL_4:
            Timx->TIM_OUTCR.INIT4 = (uint32)status;
            break;

        case TIM_CHANNEL_5:
            Timx->TIM_OUTCR.INIT5 = (uint32)status;
            break;

        case TIM_CHANNEL_6:
            Timx->TIM_OUTCR.INIT6 = (uint32)status;
            break;

        case TIM_CHANNEL_7:
            Timx->TIM_OUTCR.INIT7 = (uint32)status;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM channel INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return none
 *
 */

static inline void Tim_ChIntFlagClear(const Tim_IdType TimId, const Tim_IntType IntType)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    if (0x1U == (uint32)Timx->TIM_CMC[IntType].CHF)
    {
        /* Clear channel interrupt flag */
        Timx->TIM_CMC[IntType].CHF = 0U;
    }
    else
    {
    }
}

/**
 * @brief       TIM reload INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */

static inline void Tim_RldIntFlagClear(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    if (0x1U == (uint32)Timx->TIM_GLBSR.RLDF)
    {
        /* clear reload interrupt flag */
        Timwx->TIM_GLBSR = (uint32)TIM_RLDF_INT_MASK;
    }
    else
    {
    }
}

/**
 * @brief       TIM overflow INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */

static inline void Tim_TofIntFlagClear(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    if (0x1U == (uint32)Timx->TIM_GLBSR.TOF)
    {
        /* clear overflow interrupt flag */
        Timwx->TIM_GLBSR = (uint32)TIM_TOF_INT_MASK;
    }
    else
    {
    }
}

/**
 * @brief       TIM fault INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */

static inline void Tim_FaultIntFlagClear(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    if (0x1U == (uint32)Timx->TIM_FLTSR.FAULTF)
    {
        /* clear fault interrupt flag */
        Timwx->TIM_FLTSR = (uint32)TIM_FAULT_INT_MASK;
    }
    else
    {
    }
}

/**
 * @brief       TIM all INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */

static inline void Tim_AllIntFlagClear(const Tim_IdType TimId)
{
    uint32                Index;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    for (Index = (uint32)TIM_CHANNEL_0; Index <= (uint32)TIM_CHANNEL_7; Index++)
    {
        if (0x1U == (uint32)Timx->TIM_CMC[Index].CHF)
        {
            /* clear channel interrupt flag */
            Timx->TIM_CMC[Index].CHF = 0U;
        }
        else
        {
        }
    }
    if (0x1U == (uint32)Timx->TIM_GLBSR.RLDF)
    {
        /* clear reload interrupt flag */
        Timwx->TIM_GLBSR = (uint32)TIM_RLDF_INT_MASK;
    }
    else
    {
    }
    if (0x1U == (uint32)Timx->TIM_GLBSR.TOF)
    {
        /* clear overflow interrupt flag */
        Timwx->TIM_GLBSR = (uint32)TIM_TOF_INT_MASK;
    }
    else
    {
    }
    if (0x1U == (uint32)Timx->TIM_FLTSR.FAULTF)
    {
        /* clear fault interrupt flag */
        Timwx->TIM_FLTSR = (uint32)TIM_FAULT_INT_MASK;
    }
    else
    {
    }
}

/*@} end of group TIM_Private_FunctionDefinition */

/** @defgroup TIM_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief       Init TIMER Counter with initial value and max value
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InitialVal:   Counter init value.
 * @param[in]  MaxVal:       Counter max value, also named mod value.
 *
 * @return none
 *
 */
void Tim_InitCounter(const Tim_IdType TimId, const uint16 InitialVal, const uint16 MaxVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    /* set counter initial value */
    Timx->TIM_CNTINIT.CNTINIT = InitialVal;
    /* set counter max value */
    Timx->TIM_MOD.MOD = MaxVal;
}

/**
 * @brief       TIM Start counter with clock configuration
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ClkSource:    Select TIM clock source:
 *                                  - TIM_CLK_SOURCE_CORE
 *                                  - TIM_CLK_SOURCE_FUNCTION
 *                                  - TIM_CLK_SOURCE_EXTERNAL
 * @param[in]  Divider:      Select TIM clock Divider.
 *
 * @return none
 *
 */
void Tim_StartCounter(const Tim_IdType TimId, const Tim_ClkSourceType ClkSource,
                      const Tim_ClkDivideType Divider)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    /* set clock divider */
    Timx->TIM_TIMEBASE.PSDIV = (uint32)Divider;
    /* set clock source */
    Timx->TIM_TIMEBASE.CKSRC = (uint32)ClkSource;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Stop counter
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_StopCounter(const Tim_IdType TimId)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    Timx->TIM_TIMEBASE.CKSRC = 0U;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Global Time Base Output Cmd
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_GlobalTimebaseOutputCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_TIMEBASE.GTBOUT = (uint32)Cmd;
}

/**
 * @brief       TIM Global Time Base Input Cmd
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_GlobalTimebaseInputCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_TIMEBASE.GTBIN = (uint32)Cmd;
}

/**
 * @brief       TIM Global load mechanism OK
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_GlobalLoadOutputCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_RELOAD.GLDOK = (uint32)Cmd;
}

/**
 * @brief       TIM Global load mechanism enable
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:          Enable/disable.
 * @param[in]  LoadMode:     Load mode.
 *
 * @return none
 *
 */
void Tim_GlobalLoadCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd,
                       const Tim_ChannelLoadModeType LoadMode)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_RELOAD.GLDEN = (uint32)Cmd;
    Timx->TIM_RELOAD.LOADMODE = (uint32)LoadMode;
}

/**
 * @brief       TIM enable channel signal posedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalPosedgeTrigEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_PWM0PTRIGF_MASK) |
                                        (uint32)((uint32)COMMON_ENABLE << TIM_PWM0PTRIGF_SHIFT)) |
                                       TIM_TRIG_ALLFLAG_MASK);
            break;

        case TIM_CHANNEL_1:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_PWM1PTRIGF_MASK) |
                                        (uint32)((uint32)COMMON_ENABLE << TIM_PWM1PTRIGF_SHIFT)) |
                                       TIM_TRIG_ALLFLAG_MASK);
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM disable channel signal posedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalPosedgeTrigDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG =
                (uint32)((RegVal & TIM_PWM0PTRIGF_MASK) | TIM_TRIG_ALLFLAG_MASK);
            break;

        case TIM_CHANNEL_1:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG =
                (uint32)((RegVal & TIM_PWM1PTRIGF_MASK) | TIM_TRIG_ALLFLAG_MASK);
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM enable channel signal negedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalNegedgeTrigEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    uint32         RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    RegVal = Timwx->TIM_TRIG;

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_PWM0NTRIGF_MASK) |
                                        (uint32)((uint32)COMMON_ENABLE << TIM_PWM0NTRIGF_SHIFT)) |
                                       TIM_TRIG_ALLFLAG_MASK);
            break;

        case TIM_CHANNEL_1:
            Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_PWM1NTRIGF_MASK) |
                                        (uint32)((uint32)COMMON_ENABLE << TIM_PWM1NTRIGF_SHIFT)) |
                                       TIM_TRIG_ALLFLAG_MASK);
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM disable channel signal negedge trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalNegedgeTrigDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    
    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG =
                (uint32)((RegVal & TIM_PWM0NTRIGF_MASK) | TIM_TRIG_ALLFLAG_MASK);
            break;

        case TIM_CHANNEL_1:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG =
                (uint32)((RegVal & TIM_PWM1NTRIGF_MASK) | TIM_TRIG_ALLFLAG_MASK);
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM enable channel signal center trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalCenterTrigEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_PWM0CTRIGF_MASK) |
                                        (uint32)((uint32)COMMON_ENABLE << TIM_PWM0CTRIGF_SHIFT)) |
                                       TIM_TRIG_ALLFLAG_MASK);
            break;

        case TIM_CHANNEL_1:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_PWM1CTRIGF_MASK) |
                                        (uint32)((uint32)COMMON_ENABLE << TIM_PWM1CTRIGF_SHIFT)) |
                                       TIM_TRIG_ALLFLAG_MASK);
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM disable channel signal center trigger Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelSignalCenterTrigDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG =
                (uint32)((RegVal & TIM_PWM0CTRIGF_MASK) | TIM_TRIG_ALLFLAG_MASK);
            break;

        case TIM_CHANNEL_1:
            RegVal = Timwx->TIM_TRIG;
            Timwx->TIM_TRIG =
                (uint32)((RegVal & TIM_PWM1CTRIGF_MASK) | TIM_TRIG_ALLFLAG_MASK);
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM Set Counter Init Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InitialVal:   Counter init value.
 *
 * @return none
 *
 */
void Tim_SetCounterInitialVal(const Tim_IdType TimId, const uint16 InitialVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_CNTINIT.CNTINIT = InitialVal;
}

/**
 * @brief       TIM Load Counter Init Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_LoadCounterInitialVal(const Tim_IdType TimId)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_CNT.CNT = (uint16)0x0U;
}
/**
 * @brief       TIM Get Counter Value Function
 *
 * @param[in]  TimId:  Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return counter value
 *
 */
uint16 Tim_GetCounterVal(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    return (uint16)Timx->TIM_CNT.CNT;
}

/**
 * @brief       TIM Get Counter Init Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Counter Init Value
 *
 */
uint16 Tim_GetCounterInitialVal(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    return (uint16)Timx->TIM_CNTINIT.CNTINIT;
}

/**
 * @brief     TIM Global debug mode config
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  DbgMode:      Debug mode.
 *
 * @return none
 *
 */
void Tim_DeBugModeControl(const Tim_IdType TimId, const Tim_ChannelDebugModeType DbgMode)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    /* Set debug mode */
    Timx->TIM_TIMEBASE.DBGM = (uint32)DbgMode;
}

/**
 * @brief       TIM Set Counter Mod Value Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ModVal:   Counter MOD value.
 *
 * @return none
 *
 */
void Tim_SetCounterModVal(const Tim_IdType TimId, const uint16 ModVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    /* Set counter mod value */
    Timx->TIM_MOD.MOD = ModVal;
}

/**
 * @brief       TIM Set Counter Mod Dither Value Function
 *
 * @param[in]  TimId:         Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ModDitherVal:  Counter MOD Dither value.
 *
 * @return none
 * @note The range of  ModDitherVal  is 0~ 0x1F
 */
void Tim_SetCounterModDitherVal(const Tim_IdType TimId, const uint16 ModDitherVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    /* Set counter mod dither value */
    Timx->TIM_MOD_DITHER.MOD_DITHER = ModDitherVal;
}

/**
 * @brief       TIM Get Counter MOD Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Counter MOD Value
 *
 */
uint16 Tim_GetCounterModVal(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    return (uint16)Timx->TIM_MOD.MOD;
}

/**
 * @brief       TIM Set  Capture and Compare Value Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select channel ID.
 * @param[in]  CCVal:     Capture and Compare Value.
 *
 * @return none
 *
 */
void Tim_SetCCVal(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId, const uint16 CCVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_CCV[ChannelId].CCV = CCVal;
}

/**
 * @brief       TIM Set Compare Dither Value Function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:   Select channel ID.
 * @param[in]  CcDitherVal: Compare Dither Value.
 *
 * @return none
 * @note The range of  CcDitherVal  is 0~ 0x1F
 */
void Tim_SetCVDitherVal(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                        const uint16 CcDitherVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_CV_DITHER[ChannelId].CV_DITHER = CcDitherVal;
}

/**
 * @brief       TIM Get Capture and Compare Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel ID.
 *
 * @return Capture and Compare Value
 *
 */
uint16 Tim_GetCCVal(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    return (uint16)Timx->TIM_CCV[ChannelId].CCV;
}

/**
 * @brief       TIM Set  Half Cycle Value Function
 *
 * @param[in]  TimId:   Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  HcVal:   Half Cycle value.
 *
 * @return none
 *
 */
void Tim_SetHCVal(const Tim_IdType TimId, const uint16 HcVal)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_HCV.HCV = HcVal;
}

/**
 * @brief       TIM Get Half Cycle Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Half Cycle Value
 *
 */
uint16 Tim_GetHCVal(const Tim_IdType TimId)
{
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    return (uint16)Timx->TIM_HCV.HCV;
}

/**
 * @brief       TIM Set  Output Software Control Register Function
 *
 * @param[in]  TimId:     Select the Tim ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  SwCtrlCmd: Output Software Control Cmd.
 *
 * @return none
 *
 */
void Tim_SetOutputSwControl(const Tim_IdType TimId, const uint8 SwCtrlCmd)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    RegVal = Timwx->TIM_OUTSWCR & TIM_OUTSWCR_MASK;

    RegVal |= (uint32)SwCtrlCmd;
    Timwx->TIM_OUTSWCR = RegVal;
}

/**
 * @brief       TIM Set  Output Software Control Value Register Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  SwCtrlVal: Output Software Control value.
 *
 * @return none
 *
 */
void Tim_SetOutputSwCtrlVal(const Tim_IdType TimId, const uint8 SwCtrlVal)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    RegVal = Timwx->TIM_OUTSWCR & TIM_OUTSWCROCV_MASK;

    RegVal |= ((uint32)SwCtrlVal) << TIM_OUTSWCR_SHIFT;
    Timwx->TIM_OUTSWCR = RegVal;
}

/**
 * @brief       TIM Get Output Software Control Register Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return     Output Software Control Cmd.
 *
 */
uint8 Tim_GetOutputSwControl(const Tim_IdType TimId)
{
    const Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    return (uint8)(Timwx->TIM_OUTSWCR & ~(TIM_OUTSWCR_MASK));
}

/**
 * @brief       TIM Get Output Software Control Register Value Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return     Output Software Control Value.
 *
 */
uint8 Tim_GetOutputSwCtrlVal(const Tim_IdType TimId)
{
    const Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    return (uint8)((Timwx->TIM_OUTSWCR & TIM_SWCTRLVAL_MASK) >> TIM_OUTSWCR_SHIFT);
}

/**
 * @brief       TIM output software control config Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select Channel Id.
 * @param[in]  Config:    Software Control Config.
 *
 * @return none
 *
 */
void Tim_OutputSWCtrlConfig(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                            const Tim_OutputSWCtrlConfigType *const Config)
{
    boolean              GlobalUnlockResult;
    uint32               Reg_value;
    uint32               RegVal;
    const uint32         Reg_low = (uint32)1U << (uint32)ChannelId;
    const uint32         Reg_high = (uint32)1U << ((uint32)ChannelId + (uint32)TIM_OUTSWCR_SHIFT);
    const uint8          PairChannelId = (uint8)ChannelId >> 0x1U;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    COMMON_ASSERT(NULL_PTR != Config);
    RegVal = Timwx->TIM_CMC[ChannelId];
    Timwx->TIM_CMC[ChannelId] =
        ((RegVal & TIM_CMCN_ELS_MASK) | (0x1U) | (TIM_CMCN_CHF_MASK));
    Tim_SetOutputPolarity(TimId, ChannelId, Config->Polarity);
    Tim_SetCombineCmd(TimId, (Tim_PairIdType)PairChannelId, Config->ComplementaryEnable);
    Tim_SetDualEdgeCaptureCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);

    Reg_value = Timwx->TIM_OUTSWCR;

    if ((COMMON_ENABLE == Config->OutputSWCtrlEnable) &&
        (COMMON_LEVEL_HIGH == Config->OutputSWCtrlVal))
    {
        Reg_value = (Reg_low) | (Reg_high) | (Reg_value);
    }
    else if ((COMMON_DISABLE == Config->OutputSWCtrlEnable) &&
             (COMMON_LEVEL_HIGH == Config->OutputSWCtrlVal))
    {
        Reg_value = (Reg_high) | (Reg_value);
        Reg_value &= (~Reg_low);
    }

    else if ((COMMON_ENABLE == Config->OutputSWCtrlEnable) &&
             (COMMON_LEVEL_LOW == Config->OutputSWCtrlVal))
    {
        Reg_value = (Reg_low) | (Reg_value);
        Reg_value &= (~Reg_high);
    }
    else
    {
        Reg_value &= (~(Reg_low | Reg_high));
    }

    Timwx->TIM_OUTSWCR = Reg_value;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM 16-bit Counter Counting Mode Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  CntMode:  Counting Mode Param.
 *
 * @return none
 *
 */
void Tim_CountingModeConfig(const Tim_IdType TimId, const Tim_CountingModeType CntMode)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    Timx->TIM_GLBCR.CNTMODE = (uint32)CntMode;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Initialize the channels output Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_InitChannelsOutput(const Tim_IdType TimId)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_GLBCR.INIT = 0x1U;
}

/**
 * @brief       TIM Set input filter Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Filter:       Filter value.
 *
 * @return none
 *
 */
void Tim_SetInputFilter(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                        const Tim_FilterType Filter)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timx->TIM_FILTER.FILVAL0 = (uint32)Filter;
            break;

        case TIM_CHANNEL_1:
            Timx->TIM_FILTER.FILVAL1 = (uint32)Filter;
            break;

        case TIM_CHANNEL_2:
            Timx->TIM_FILTER.FILVAL2 = (uint32)Filter;
            break;

        case TIM_CHANNEL_3:
            Timx->TIM_FILTER.FILVAL3 = (uint32)Filter;
            break;

        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM initialise input capture mode config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Input Capture Config.
 *
 * @return none
 *
 */
void Tim_InputCaptureInit(const Tim_IdType TimId, const Tim_InputCaptureConfigType *const Config)
{
    uint32                i;
    Tim_ChannelIdType     SingleChannelId;
    uint8                 PairChannelId;
    uint32                RegVal;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    (void)Tim_UnlockRegAccess(TimId);
    COMMON_ASSERT(NULL_PTR != Config);
    Timx->TIM_GLBCR.CNTMODE = 0U;

    Timx->TIM_MOD.MOD = Config->MaxCounterVal;

    for (i = 0U; i < Config->NumChannels; i++)
    {
        SingleChannelId = Config->InputChConfig[i].ChannelId;
        PairChannelId = (uint8)SingleChannelId >> 0x1U;

        Tim_SetCombineCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        Tim_SetDualEdgeCaptureCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] =
            ((((RegVal & TIM_CMCN_CMS_MASK) & TIM_CMCN_ELS_MASK) |
              ((uint32)Config->InputChConfig[i].EdgeConfig)) |
             TIM_CMCN_CHF_MASK);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] =
            ((RegVal & TIM_CMCN_ICRST_MASK) |
             (uint32)((uint32)(Config->InputChConfig[i].ResetEnable) << TIM_CMCN_ICRST_SHIFT) |
             TIM_CMCN_CHF_MASK);
    }
    Tim_LockRegAccess(TimId, TRUE);
}

/**
 * @brief       TIM initialise dual edge capture mode config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Dual Edge Capture Config.
 *
 * @return none
 *
 */
void Tim_DualEdgeCaptureInit(const Tim_IdType                           TimId,
                             const Tim_DualEdgeCaptureConfigType *const Config)
{
    uint32                i;
    uint8                 MainChannelId;
    uint8                 SecondChannelId;
    Tim_PairIdType        PairChannelId;
    uint32                RegVal;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    COMMON_ASSERT(NULL_PTR != Config);
    (void)Tim_UnlockRegAccess(TimId);
    Timx->TIM_GLBCR.CNTMODE = 0U;
    Timx->TIM_MOD.MOD = Config->MaxCounterVal;

    for (i = 0U; i < Config->NumPairs; i++)
    {
        PairChannelId = Config->Config[i].PairId;
        MainChannelId = (uint8)PairChannelId << 0x1U;

        SecondChannelId = MainChannelId + (uint8)1U;

        Tim_SetCombineCmd(TimId, PairChannelId, COMMON_DISABLE);
        Tim_SetDualEdgeCaptureCmd(TimId, PairChannelId, COMMON_ENABLE);
        Tim_SetDualEdgeDecapCmd(TimId, PairChannelId, COMMON_ENABLE);
        RegVal = Timwx->TIM_CMC[MainChannelId];
        Timwx->TIM_CMC[MainChannelId] =
            (((RegVal & TIM_CMCN_CMS_MASK) |
              (uint32)(((uint32)Config->Config[i].CaptureMode) << TIM_CMCN_CMS_SHIFT)) |
             TIM_CMCN_CHF_MASK);
        RegVal = Timwx->TIM_CMC[MainChannelId];
        Timwx->TIM_CMC[MainChannelId] = (((RegVal & TIM_CMCN_ELS_MASK) |
                                          (uint32)Config->Config[i].MainEdgeConfig) |
                                         TIM_CMCN_CHF_MASK);
        RegVal = Timwx->TIM_CMC[SecondChannelId];
        Timwx->TIM_CMC[SecondChannelId] =
            (((RegVal & TIM_CMCN_ELS_MASK) |
              (uint32)Config->Config[i].SecondEdgeConfig | TIM_CMCN_CHF_MASK));
    }
    Tim_LockRegAccess(TimId, TRUE);
}

/**
 * @brief       TIM initialise output compare mode config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Output Compare Config.
 *
 * @return none
 *
 */
void Tim_OutputCompareInit(const Tim_IdType TimId, const Tim_OutputCompareConfigType *const Config)
{
    uint8                 i;
    Tim_ChannelIdType     SingleChannelId;
    uint8                 PairChannelId;
    uint32                RegVal;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    COMMON_ASSERT(NULL_PTR != Config);
    (void)Tim_UnlockRegAccess(TimId);
    Timx->TIM_GLBCR.CNTMODE = 0U;
    Timx->TIM_MOD.MOD = Config->MaxCounterVal;
    RegVal = Timwx->TIM_TRIG;
    Timwx->TIM_TRIG =
        (uint32)(((RegVal & TIM_INITRIGE_MASK) |
                  (uint32)((uint32)(uint32)Config->InitTriggerEnable << TIM_INITRIGE_SHIFT)) |
                 TIM_TRIG_ALLFLAG_MASK);

    for (i = 0U; i < Config->NumChannels; i++)
    {
        SingleChannelId = Config->OutputConfig[i].ChannelId;
        PairChannelId = (uint8)SingleChannelId >> 0x1U;

        Tim_SetCombineCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        Tim_SetDualEdgeCaptureCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] =
            ((RegVal & TIM_CMCN_CMS_MASK) |
             (uint32)((uint32)0x1U << TIM_CMCN_CMS_SHIFT) | TIM_CMCN_CHF_MASK);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] =
            ((RegVal & TIM_CMCN_ELS_MASK) |
             (uint32)Config->OutputConfig[i].OutputMode | TIM_CMCN_CHF_MASK);
        Tim_SetOutputPolarity(TimId, SingleChannelId, Config->OutputConfig[i].Polarity);
        Tim_SetOutputInitValue(TimId, SingleChannelId, Config->OutputConfig[i].InitStatus);
        Timx->TIM_CCV[SingleChannelId].CCV = Config->OutputConfig[i].CompareValue;
        Tim_SetFaultCtrlCmd(TimId, (Tim_PairIdType)PairChannelId, Config->FaultCtrlChannelEnable);
    }
    Tim_LockRegAccess(TimId, TRUE);
}

/**
 * @brief       TIM enable channel output Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelOutputEnable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timx->TIM_GLBCR.CHOE0 = (uint32)COMMON_ENABLE;
            break;

        case TIM_CHANNEL_1:
            Timx->TIM_GLBCR.CHOE1 = (uint32)COMMON_ENABLE;
            break;

        case TIM_CHANNEL_2:
            Timx->TIM_GLBCR.CHOE2 = (uint32)COMMON_ENABLE;
            break;

        case TIM_CHANNEL_3:
            Timx->TIM_GLBCR.CHOE3 = (uint32)COMMON_ENABLE;
            break;
        case TIM_CHANNEL_4:
            Timx->TIM_GLBCR.CHOE4 = (uint32)COMMON_ENABLE;
            break;

        case TIM_CHANNEL_5:
            Timx->TIM_GLBCR.CHOE5 = (uint32)COMMON_ENABLE;
            break;

        case TIM_CHANNEL_6:
            Timx->TIM_GLBCR.CHOE6 = (uint32)COMMON_ENABLE;
            break;

        case TIM_CHANNEL_7:
            Timx->TIM_GLBCR.CHOE7 = (uint32)COMMON_ENABLE;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM disable channel output Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId: Select Channel Id.
 *
 * @return none
 *
 */
void Tim_ChannelOutputDisable(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timx->TIM_GLBCR.CHOE0 = (uint32)COMMON_DISABLE;
            break;

        case TIM_CHANNEL_1:
            Timx->TIM_GLBCR.CHOE1 = (uint32)COMMON_DISABLE;
            break;

        case TIM_CHANNEL_2:
            Timx->TIM_GLBCR.CHOE2 = (uint32)COMMON_DISABLE;
            break;

        case TIM_CHANNEL_3:
            Timx->TIM_GLBCR.CHOE3 = (uint32)COMMON_DISABLE;
            break;
        case TIM_CHANNEL_4:
            Timx->TIM_GLBCR.CHOE4 = (uint32)COMMON_DISABLE;
            break;

        case TIM_CHANNEL_5:
            Timx->TIM_GLBCR.CHOE5 = (uint32)COMMON_DISABLE;
            break;

        case TIM_CHANNEL_6:
            Timx->TIM_GLBCR.CHOE6 = (uint32)COMMON_DISABLE;
            break;

        case TIM_CHANNEL_7:
            Timx->TIM_GLBCR.CHOE7 = (uint32)COMMON_DISABLE;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM Set match trigger Cmd enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_ChannelMatchTriggerCmd(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                                const Common_ControlStateType Cmd)
{
    uint32         RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    RegVal = Timwx->TIM_TRIG;

    Timwx->TIM_TRIG =
        (uint32)(((RegVal & (uint32) ~((uint32)0x1U << (uint32)(ChannelId))) |
                  (uint32)((uint32)((uint32)Cmd) << (uint32)(ChannelId))) |
                 TIM_TRIG_ALLFLAG_MASK);
}

/**
 * @brief       TIM Set init trigger Cmd enable/disable Function
 *
 * @param[in]  TimId:   Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:     Enable/disable.
 *
 * @return none
 *
 */
void Tim_InitTriggerCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    RegVal = Timwx->TIM_TRIG;
    Timwx->TIM_TRIG = (uint32)(((RegVal & TIM_INITRIGE_MASK) |
                                ((uint32)((uint32)Cmd << TIM_INITRIGE_SHIFT))) |
                               TIM_TRIG_ALLFLAG_MASK);
}

/**
 * @brief       TIM get match trigger flag Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return flag status
 *
 */
Common_FlagStatusType Tim_GetMatchTriggerFlag(const Tim_IdType TimId)
{
    Common_FlagStatusType       Ret;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    if ((uint32)Timx->TIM_TRIG.TRIGF == 0x1U)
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
 * @brief       TIM get channel0 pwm trigger flag Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return flag status
 *
 */
Common_FlagStatusType Tim_GetChannel0PWMTriggerFlag(const Tim_IdType TimId)
{
    Common_FlagStatusType       Ret;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    if ((uint32)Timx->TIM_TRIG.PWM0TRIGF == 0x1U)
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
 * @brief       TIM get channel1 pwm trigger flag Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return flag status
 *
 */
Common_FlagStatusType Tim_GetChannel1PWMTriggerFlag(const Tim_IdType TimId)
{
    Common_FlagStatusType       Ret;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    if ((uint32)Timx->TIM_TRIG.PWM1TRIGF == 0x1U)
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
 * @brief       TIM initialise center-aligned PWM output config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Center-aligned PWM Output Config.
 *
 * @return none
 *
 */
void Tim_OutputCenterAlignedPwmConfig(const Tim_IdType TimId, const Tim_PwmConfigType *const Config)
{
    uint8                 i;
    Tim_ChannelIdType     SingleChannelId;
    uint8                 PairChannelId;
    boolean               GlobalUnlockResult;
    uint32                RegVal;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    COMMON_ASSERT(NULL_PTR != Config);
    Timx->TIM_GLBCR.CNTMODE = 0x1U;
    Timx->TIM_MOD.MOD = Config->MaxCounterVal;
    Timx->TIM_CNTINIT.CNTINIT = Config->MinCounterVal;

    for (i = 0U; i < Config->NumChannels; i++)
    {
        SingleChannelId = Config->PwmChConfig[i].ChannelId;
        PairChannelId = (uint8)SingleChannelId >> 0x1U;

        Tim_SetCombineCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        Tim_SetDualEdgeCaptureCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] =
            ((RegVal & TIM_CMCN_ELS_MASK) |
             (uint32)Config->PwmChConfig[i].PwmModeConfig | TIM_CMCN_CHF_MASK);
        Tim_SetOutputPolarity(TimId, SingleChannelId, Config->PwmChConfig[i].Polarity);
        Timx->TIM_CCV[SingleChannelId].CCV = Config->PwmChConfig[i].CompareValue;
        Tim_SetFaultCtrlCmd(TimId, (Tim_PairIdType)PairChannelId,
                            Config->PwmChConfig[i].FaultCtrlChannelEnable);
        Tim_SetSyncPairCCVCmd(TimId, (Tim_PairIdType)PairChannelId,
                              Config->PwmChConfig[i].CcvUpdateEnable);
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM initialise edge-aligned PWM output config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Edge-aligned PWM Output Config.
 *
 * @return none
 *
 */
void Tim_OutputEdgeAlignedPwmConfig(const Tim_IdType TimId, const Tim_PwmConfigType *const Config)
{
    uint8                 i;
    Tim_ChannelIdType     SingleChannelId;
    uint8                 PairChannelId;
    uint32                RegVal;
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    COMMON_ASSERT(NULL_PTR != Config);
    Timx->TIM_GLBCR.CNTMODE = 0U;
    Timx->TIM_MOD.MOD = Config->MaxCounterVal;
    Timx->TIM_CNTINIT.CNTINIT = Config->MinCounterVal;

    for (i = 0U; i < Config->NumChannels; i++)
    {
        SingleChannelId = Config->PwmChConfig[i].ChannelId;
        PairChannelId = (uint8)SingleChannelId >> 0x1U;

        Tim_SetCombineCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        Tim_SetDualEdgeCaptureCmd(TimId, (Tim_PairIdType)PairChannelId, COMMON_DISABLE);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] = ((RegVal & TIM_CMCN_CMS_MASK) |
                                           (uint32)TIM_EDGEPWM_MASK | TIM_CMCN_CHF_MASK);
        RegVal = Timwx->TIM_CMC[SingleChannelId];
        Timwx->TIM_CMC[SingleChannelId] =
            ((RegVal & TIM_CMCN_ELS_MASK) |
             (uint32)Config->PwmChConfig[i].PwmModeConfig | TIM_CMCN_CHF_MASK);
        Tim_SetOutputPolarity(TimId, SingleChannelId, Config->PwmChConfig[i].Polarity);
        Timx->TIM_CCV[SingleChannelId].CCV = Config->PwmChConfig[i].CompareValue;
        Tim_SetFaultCtrlCmd(TimId, (Tim_PairIdType)PairChannelId,
                            Config->PwmChConfig[i].FaultCtrlChannelEnable);
        Tim_SetSyncPairCCVCmd(TimId, (Tim_PairIdType)PairChannelId,
                              Config->PwmChConfig[i].CcvUpdateEnable);
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM initialise complementary PWM output config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Complementary PWM Output Config.
 *
 * @return none
 *
 */
void Tim_OutputComplementaryPwmConfig(const Tim_IdType                   TimId,
                                      const Tim_CompPwmConfigType *const Config)
{
    uint8                 i;
    uint8                 MainChannelId;
    uint8                 SecondChannelId;
    Tim_PairIdType        PairChannelId;
    boolean               GlobalUnlockResult;
    uint32                RegVal;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    COMMON_ASSERT(NULL_PTR != Config);
    Timx->TIM_GLBCR.CNTMODE = 0U;
    Timx->TIM_MOD.MOD = Config->MaxCounterVal;
    Timx->TIM_CNTINIT.CNTINIT = Config->MinCounterVal;
    /*dead time Config*/
    Timx->TIM_FILTER.DTPS = (uint32)Config->DeadTimePrescaler;
    Timx->TIM_FILTER.DTVAL = Config->DeadTimeVal;

    for (i = 0U; i < Config->NumPairs; i++)
    {
        PairChannelId = Config->CPwmChConfig[i].PairId;
        MainChannelId = (uint8)PairChannelId << 0x1U;
        SecondChannelId = MainChannelId + (uint8)1U;

        Tim_SetCombineCmd(TimId, PairChannelId, COMMON_ENABLE);
        Tim_SetDualEdgeCaptureCmd(TimId, PairChannelId, COMMON_DISABLE);

        RegVal = Timwx->TIM_CMC[MainChannelId];
        Timwx->TIM_CMC[MainChannelId] =
            ((RegVal & TIM_CMCN_ELS_MASK) |
             (uint32)Config->CPwmChConfig[i].PwmModeConfig | TIM_CMCN_CHF_MASK);
        RegVal = Timwx->TIM_CMC[SecondChannelId];
        Timwx->TIM_CMC[SecondChannelId] =
            ((RegVal & TIM_CMCN_ELS_MASK) |
             (uint32)Config->CPwmChConfig[i].PwmModeConfig | TIM_CMCN_CHF_MASK);
        Tim_SetOutputPolarity(TimId, (Tim_ChannelIdType)MainChannelId,
                              Config->CPwmChConfig[i].Polarity);
        Tim_SetOutputPolarity(TimId, (Tim_ChannelIdType)SecondChannelId,
                              Config->CPwmChConfig[i].Polarity);
        Timx->TIM_CCV[MainChannelId].CCV = Config->CPwmChConfig[i].MainCompareValue;
        Timx->TIM_CCV[SecondChannelId].CCV = Config->CPwmChConfig[i].SecondCompareValue;

        Tim_SetDeadTimeCmd(TimId, PairChannelId, Config->CPwmChConfig[i].DeadtimeEnable);
        Tim_SetFaultCtrlCmd(TimId, PairChannelId, Config->CPwmChConfig[i].FaultCtrlChannelEnable);
        Tim_SetSyncPairCCVCmd(TimId, PairChannelId, Config->CPwmChConfig[i].CcvUpdateEnable);
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM set fault input filter enable/disable for selected input channel
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Tim_FaultFilterCmd(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId,
                        const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (InputId)
    {
        case TIM_FAULT_CHANNEL_0:
            Timx->TIM_FLTCR.FIFEN0 = (uint32)Cmd;
            break;

        case TIM_FAULT_CHANNEL_1:
            Timx->TIM_FLTCR.FIFEN1 = (uint32)Cmd;
            break;
        case TIM_FAULT_CHANNEL_2:
            Timx->TIM_FLTCR.FIFEN2 = (uint32)Cmd;
            break;
        case TIM_FAULT_CHANNEL_3:
            Timx->TIM_FLTCR.FIFEN3 = (uint32)Cmd;
            break;
        case TIM_FAULT_CHANNEL_ALL:
            Timx->TIM_FLTCR.FIFEN0 = (uint32)Cmd;
            Timx->TIM_FLTCR.FIFEN1 = (uint32)Cmd;
            Timx->TIM_FLTCR.FIFEN2 = (uint32)Cmd;
            Timx->TIM_FLTCR.FIFEN3 = (uint32)Cmd;
            break;
        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM set fault input channel polarity for selected input channel
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Pol:       Fault input channel polarity.
 *
 * @return none
 *
 */
void Tim_SetFaultInputPolarity(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId,
                               const Tim_PolarityType Pol)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (InputId)
    {
        case TIM_FAULT_CHANNEL_0:
            Timx->TIM_FLTCR.FLTPOL0 = (uint32)Pol;
            break;

        case TIM_FAULT_CHANNEL_1:
            Timx->TIM_FLTCR.FLTPOL1 = (uint32)Pol;
            break;
        case TIM_FAULT_CHANNEL_2:
            Timx->TIM_FLTCR.FLTPOL2 = (uint32)Pol;
            break;
        case TIM_FAULT_CHANNEL_3:
            Timx->TIM_FLTCR.FLTPOL3 = (uint32)Pol;
            break;
        case TIM_FAULT_CHANNEL_ALL:
            Timx->TIM_FLTCR.FLTPOL0 = (uint32)Pol;
            Timx->TIM_FLTCR.FLTPOL1 = (uint32)Pol;
            Timx->TIM_FLTCR.FLTPOL2 = (uint32)Pol;
            Timx->TIM_FLTCR.FLTPOL3 = (uint32)Pol;
            break;
        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM set fault input enable/disable for selected input channel
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Tim_FaultInputCmd(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId,
                       const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    switch (InputId)
    {
        case TIM_FAULT_CHANNEL_0:
            Timx->TIM_FLTCR.FAULTEN0 = (uint32)Cmd;
            break;

        case TIM_FAULT_CHANNEL_1:
            Timx->TIM_FLTCR.FAULTEN1 = (uint32)Cmd;
            break;
        case TIM_FAULT_CHANNEL_2:
            Timx->TIM_FLTCR.FAULTEN2 = (uint32)Cmd;
            break;
        case TIM_FAULT_CHANNEL_3:
            Timx->TIM_FLTCR.FAULTEN3 = (uint32)Cmd;
            break;
        case TIM_FAULT_CHANNEL_ALL:
            Timx->TIM_FLTCR.FAULTEN0 = (uint32)Cmd;
            Timx->TIM_FLTCR.FAULTEN1 = (uint32)Cmd;
            Timx->TIM_FLTCR.FAULTEN2 = (uint32)Cmd;
            Timx->TIM_FLTCR.FAULTEN3 = (uint32)Cmd;
            break;
        default:
            /* Do nothing */
            break;
    }
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM initialise fault control Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Config:   Fault Control Config.
 *
 * @return none
 *
 */
void Tim_FaultControlConfig(const Tim_IdType TimId, const Tim_PwmFaultCtrlConfigType *const Config)
{
    uint8                 i;
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    COMMON_ASSERT(NULL_PTR != Config);
    /*fault control Config*/
    for (i = 0U; i < Config->NumFaultInputChannels; i++)
    {
        Tim_FaultFilterCmd(TimId, Config->FaultChannelConfig[i].InputChannel,
                           Config->FaultChannelConfig[i].FaultInputFilterEnable);
        Tim_SetFaultInputPolarity(TimId, Config->FaultChannelConfig[i].InputChannel,
                                  Config->FaultChannelConfig[i].FaultInputPolarity);
        Tim_FaultInputCmd(TimId, Config->FaultChannelConfig[i].InputChannel,
                          Config->FaultChannelConfig[i].FaultInputChannelEnable);
    }

    Timx->TIM_FLTCR.FIFVAL = (uint32)Config->FaultFilterValue;
    Timx->TIM_FLTCR.FSTATE = (uint32)Config->Status;
    Timx->TIM_FLTCR.FLTCM = (uint32)Config->FaultClearMode;
    Timx->TIM_FLTCR.FLTCEN = (uint32)Config->FaultCtrlEnable;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM config fault control Cmd Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/Disable.
 *
 * @return none
 *
 */
void Tim_FaultControlCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    Timx->TIM_FLTCR.FLTCEN = (uint32)Cmd;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Software Trigger Sync Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/Disable.
 *
 * @return none
 *
 */
void Tim_SWTriggerSyncCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    if (Cmd == COMMON_ENABLE)
    {
        Timx->TIM_SYNC.SWWRBUF = 0x1U;
        Timx->TIM_SYNC.SWRSTCNT = 0x1U;
    }
    else
    {
        Timx->TIM_SYNC.SWWRBUF = 0U;
        Timx->TIM_SYNC.SWRSTCNT = 0U;
    }
}

/**
 * @brief       TIM Reload Sync Config Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/Disable.
 *
 * @return none
 *
 */
void Tim_ReloadSyncCmd(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    if (Cmd == COMMON_ENABLE)
    {
        Timx->TIM_RELOAD.LOADEN = 0x1U;
    }
    else
    {
        Timx->TIM_RELOAD.LOADEN = 0U;
    }
}

/**
 * @brief       TIM PWM synchronization software trigger Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_SyncSoftwareTrigger(const Tim_IdType TimId)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_SYNC.SWTRIG = 0x1U;
}

/**
 * @brief       TIM CNTINIT update mode select Function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  UpdateMode:  Update mode.
 *
 * @return none
 *
 */
void Tim_CNTINITUpdateModeSelect(const Tim_IdType TimId, const Tim_RegUpdateModeType UpdateMode)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_SYNC.SYNCINIT = (uint32)UpdateMode;
}

/**
 * @brief       TIM Output Software Control Register update mode select Function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  UpdateMode:  Update mode.
 *
 * @return none
 *
 */
void Tim_OSWCUpdateModeSelect(const Tim_IdType TimId, const Tim_RegUpdateModeType UpdateMode)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_SYNC.SYNCOSWC = (uint32)UpdateMode;
}

/**
 * @brief       Enable/Disable TIM CCV register update function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_CCVUpdateCmd(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                      const Common_ControlStateType Cmd)
{
    const uint8 PairChannelId = (uint8)ChannelId >> 0x1U;
    Tim_SetSyncPairCCVCmd(TimId, (Tim_PairIdType)PairChannelId, Cmd);
}

/**
 * @brief       Set TIM half Reload type
 *
 * @param[in]  TimId:            Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:              Enable/disable.
 * @param[in]  HalfReloadValue:  Half Cycle Reload Value.
 *
 * @return none
 *
 */
void Tim_SetHalfReload(const Tim_IdType TimId, const Common_ControlStateType Cmd,
                       const uint16 HalfReloadValue)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timx->TIM_RELOAD.HCSEL = (uint32)Cmd;
    Timx->TIM_HCV.HCV = (uint32)HalfReloadValue;
}

/**
 * @brief       TIM Reload Param Config Function
 *
 * @param[in]  TimId:         Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ReloadConfig:  Reload param.
 *
 * @return none
 *
 */
void Tim_ReloadParamConfig(const Tim_IdType TimId, const Tim_ReloadConfigType *const ReloadConfig)
{
    uint8                 i;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    COMMON_ASSERT(NULL_PTR != ReloadConfig);
    switch (ReloadConfig->ReloadMode)
    {
        case TIM_RELOAD_FULL_CYCLE:
            Timx->TIM_RELOAD.HCSEL = 0U;
            Timx->TIM_RELOAD.CH0SEL = 0U;
            Timx->TIM_RELOAD.CH1SEL = 0U;
            Timx->TIM_RELOAD.CH2SEL = 0U;
            Timx->TIM_RELOAD.CH3SEL = 0U;
            Timx->TIM_RELOAD.CH4SEL = 0U;
            Timx->TIM_RELOAD.CH5SEL = 0U;
            Timx->TIM_RELOAD.CH6SEL = 0U;
            Timx->TIM_RELOAD.CH7SEL = 0U;
            break;

        case TIM_RELOAD_HALF_CYCLE:
            Timx->TIM_RELOAD.HCSEL = 0x1U;
            Timx->TIM_RELOAD.CH0SEL = 0U;
            Timx->TIM_RELOAD.CH1SEL = 0U;
            Timx->TIM_RELOAD.CH2SEL = 0U;
            Timx->TIM_RELOAD.CH3SEL = 0U;
            Timx->TIM_RELOAD.CH4SEL = 0U;
            Timx->TIM_RELOAD.CH5SEL = 0U;
            Timx->TIM_RELOAD.CH6SEL = 0U;
            Timx->TIM_RELOAD.CH7SEL = 0U;
            Timx->TIM_HCV.HCV = (uint32)ReloadConfig->HalfReloadValue;
            break;

        case TIM_RELOAD_CHANNEL_MATCH:
            Timx->TIM_RELOAD.HCSEL = 0U;
            break;

        default:
            /* Do nothing */
            break;
    }

    Timx->TIM_RELOAD.LDFREQ = ReloadConfig->LoadFrequency;

    for (i = 0U; i < ReloadConfig->NumChannels; i++)
    {
        Tim_ChannleMatchReloadCmd(TimId, ReloadConfig->ChannelMatchConfig[i].ChannelId,
                                  ReloadConfig->ChannelMatchConfig[i].ChannelMatchEnable);
    }
}

/**
 * @brief       TIM Set channel match reload Cmd enable/disable Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * @return none
 *
 */
void Tim_ChannleMatchReloadCmd(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                               const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (ChannelId)
    {
        case TIM_CHANNEL_0:
            Timx->TIM_RELOAD.CH0SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_1:
            Timx->TIM_RELOAD.CH1SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_2:
            Timx->TIM_RELOAD.CH2SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_3:
            Timx->TIM_RELOAD.CH3SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_4:
            Timx->TIM_RELOAD.CH4SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_5:
            Timx->TIM_RELOAD.CH5SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_6:
            Timx->TIM_RELOAD.CH6SEL = (uint32)Cmd;
            break;

        case TIM_CHANNEL_7:
            Timx->TIM_RELOAD.CH7SEL = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM PWM Sync Configure Function
 *
 * @param[in]  TimId:        Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  SyncConfig:   Pointer to sync configure struct.
 *
 * @return none
 *
 */
void Tim_SyncConfig(const Tim_IdType TimId, const Tim_PwmSyncConfigType *const SyncConfig)
{
    COMMON_ASSERT(NULL_PTR != SyncConfig);
    Tim_CNTINITUpdateModeSelect(TimId, SyncConfig->CntinitSync);

    Tim_OSWCUpdateModeSelect(TimId, SyncConfig->OutswcSync);

    Tim_SWTriggerSyncCmd(TimId, SyncConfig->SyncSWTriggerEnable);

    if (COMMON_ENABLE == SyncConfig->SyncReloadEnable)
    {
        Tim_ReloadParamConfig(TimId, SyncConfig->ReloadConfig);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief       TIM Quadrature Ctrl Configure Function
 *
 * @param[in]  TimId:            Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  QuadratureConfig: Pointer to quadrature configure struct.
 *
 * @return none
 *
 */
void Tim_QuadratureCtrlConfig(const Tim_IdType                          TimId,
                              const Tim_QuadratureCtrlConfigType *const QuadratureConfig)
{
    COMMON_ASSERT(NULL_PTR != QuadratureConfig);
    Tim_SetQuadratureDecodeMode(TimId, QuadratureConfig->Mode);

    Tim_SetPhaseAPolarity(TimId, QuadratureConfig->PolarityA);

    Tim_SetPhaseBPolarity(TimId, QuadratureConfig->PolarityB);

    Tim_PhaseAInputFilterCtrl(TimId, QuadratureConfig->PhaseAInputFilterEnable);

    Tim_SetInputFilter(TimId, TIM_CHANNEL_0, QuadratureConfig->FilterA);

    Tim_PhaseBInputFilterCtrl(TimId, QuadratureConfig->PhaseBInputFilterEnable);

    Tim_SetInputFilter(TimId, TIM_CHANNEL_1, QuadratureConfig->FilterB);
}

/**
 * @brief       TIM INT DMA enable/disable Function
 *
 * @param[in]  TimId:      Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  Cmd:        Enable/disable.
 *
 * @return none
 *
 */
void Tim_DMACtrl(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                 const Common_ControlStateType Cmd)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    RegVal = Timwx->TIM_CMC[ChannelId];
    Timwx->TIM_CMC[ChannelId] =
        (uint32)((RegVal & TIM_CMCN_DMA_MASK) |
                 (uint32)((uint32)Cmd << TIM_CMCN_DMA_SHIFT) | TIM_CMCN_CHF_MASK);
}

/**
 * @brief       TIM Quadrature Decode Mode Select Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Mode:     Quadrature decode
 *
 * @return none
 *
 */
void Tim_SetQuadratureDecodeMode(const Tim_IdType TimId, const Tim_QuadratureDModeType Mode)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_QDCTRL.QDMODE = (uint32)Mode;
}

/**
 * @brief       TIM Set Phase A input polarity Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Polarity:  Polarity:   TIM_NORMAL_POLARITY, TIM_INVERTED_POLARITY.
 *
 * @return none
 *
 */
void Tim_SetPhaseAPolarity(const Tim_IdType TimId, const Tim_PhasePolarityType Polarity)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_QDCTRL.PHAPOL = (uint32)Polarity;
}

/**
 * @brief       TIM Set Phase B input polarity Function
 *
 * @param[in]  TimId:     Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Polarity:  Polarity:   TIM_NORMAL_POLARITY, TIM_INVERTED_POLARITY.
 *
 * @return none
 *
 */
void Tim_SetPhaseBPolarity(const Tim_IdType TimId, const Tim_PhasePolarityType Polarity)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_QDCTRL.PHBPOL = (uint32)Polarity;
}

/**
 * @brief       TIM quadrature enable/disable Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/disable.
 *
 * @return none
 *
 */
void Tim_QuadRatureCtrl(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    boolean               GlobalUnlockResult;
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    GlobalUnlockResult = Tim_UnlockRegAccess(TimId);
    Timx->TIM_QDCTRL.QDEN = (uint32)Cmd;
    Tim_LockRegAccess(TimId, GlobalUnlockResult);
}

/**
 * @brief       TIM Phase A input filter enable/disable Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/disable.
 *
 * @return none
 *
 */
void Tim_PhaseAInputFilterCtrl(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_QDCTRL.PHAFLTREN = (uint32)Cmd;
}

/**
 * @brief       TIM Phase B input filter enable/disable Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  Cmd:      Enable/disable.
 *
 * @return none
 *
 */
void Tim_PhaseBInputFilterCtrl(const Tim_IdType TimId, const Common_ControlStateType Cmd)
{
    Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    Timx->TIM_QDCTRL.PHBFLTREN = (uint32)Cmd;
}

/**
 * @brief       TIM get channel input/output status function
 *
 * @param[in]  TimId:       Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  ChannelId:   Select channel ID.
 * @param[in]  ChannelMode: Channel input/output mode .
 * @return tim pin input/output status
 *
 */
Tim_PinStatusType Tim_GetChannelPinStatus(const Tim_IdType TimId, const Tim_ChannelIdType ChannelId,
                                          const Tim_ChannelModeType ChannelMode)
{
    Tim_PinStatusType           PinStatus = TIM_LOW;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (ChannelMode)
    {
        case TIM_INPUT:
            PinStatus = (Tim_PinStatusType)(Timx->TIM_CMC[ChannelId].CHIS);
            break;

        case TIM_OUTPUT:
            PinStatus = (Tim_PinStatusType)(Timx->TIM_CMC[ChannelId].CHOS);
            break;

        default:
            /* Do nothing */
            break;
    }

    return PinStatus;
}

/**
 * @brief       TIM INT mask/unmask Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  IntMask:  Mask/unmask .
 *
 * @return none
 *
 */
void Tim_IntMask(const Tim_IdType TimId, const Tim_IntType IntType,
                 const Common_IntMaskType IntMask)
{
    Common_ControlStateType Cmd = COMMON_DISABLE;
    uint32                  RegVal;
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    if (IntMask == COMMON_UNMASK)
    {
        Cmd = COMMON_ENABLE;
    }
    else
    {
        /* Do nothing */
    }

    switch (IntType)
    {
        case TIM_INT_CH0:
        case TIM_INT_CH1:
        case TIM_INT_CH2:
        case TIM_INT_CH3:
        case TIM_INT_CH4:
        case TIM_INT_CH5:
        case TIM_INT_CH6:
        case TIM_INT_CH7:
            RegVal = Timwx->TIM_CMC[IntType];
            Timwx->TIM_CMC[IntType] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            break;

        case TIM_INT_RLD:
            Timx->TIM_GLBCR.RLDIE = (uint32)Cmd;
            break;

        case TIM_INT_TO:
            Timx->TIM_GLBCR.TOIE = (uint32)Cmd;
            break;

        case TIM_INT_FAULT:
            Timx->TIM_FLTCR.FLTIE = (uint32)Cmd;
            break;

        case TIM_INT_ALL:
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_0];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_0] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_1];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_1] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_2];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_2] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_3];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_3] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_4];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_4] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_5];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_5] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_6];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_6] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            RegVal = Timwx->TIM_CMC[(uint32)TIM_CHANNEL_7];
            Timwx->TIM_CMC[(uint32)TIM_CHANNEL_7] =
                (uint32)((RegVal & TIM_CMCN_CHIE_MASK) |
                         (uint32)((uint32)Cmd << TIM_CMCN_CHIE_SHIFT) | TIM_CMCN_CHF_MASK);
            Timx->TIM_GLBCR.RLDIE = (uint32)Cmd;
            Timx->TIM_GLBCR.TOIE = (uint32)Cmd;
            Timx->TIM_FLTCR.FLTIE = (uint32)Cmd;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM INT status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return none
 *
 */
void Tim_IntClear(const Tim_IdType TimId, const Tim_IntType IntType)
{

    if (IntType <= TIM_INT_CH7)
    {
        Tim_ChIntFlagClear(TimId, IntType);
    }
    else if (TIM_INT_RLD == IntType)
    {
        Tim_RldIntFlagClear(TimId);
    }
    else if (TIM_INT_TO == IntType)
    {
        Tim_TofIntFlagClear(TimId);
    }
    else if (TIM_INT_FAULT == IntType)
    {
        Tim_FaultIntFlagClear(TimId);
    }
    else if (TIM_INT_ALL == IntType)
    {
        Tim_AllIntFlagClear(TimId);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief       TIM Get INT status Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return intstatus
 * @note   TIM_INT_ALL is  invalid as input .
 */
Common_IntStatusType Tim_GetIntStatus(const Tim_IdType TimId, const Tim_IntType IntType)
{
    Common_IntStatusType        IntStatus = COMMON_RESET;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (IntType)
    {
        case TIM_INT_CH0:
        case TIM_INT_CH1:
        case TIM_INT_CH2:
        case TIM_INT_CH3:
        case TIM_INT_CH4:
        case TIM_INT_CH5:
        case TIM_INT_CH6:
        case TIM_INT_CH7:
            IntStatus = (Common_IntStatusType)Timx->TIM_CMC[IntType].CHF;
            break;

        case TIM_INT_RLD:
            IntStatus = (Common_IntStatusType)Timx->TIM_GLBSR.RLDF;
            break;

        case TIM_INT_TO:
            IntStatus = (Common_IntStatusType)Timx->TIM_GLBSR.TOF;
            break;

        case TIM_INT_FAULT:
            IntStatus = (Common_IntStatusType)Timx->TIM_FLTSR.FAULTF;
            break;

        default:
            /* Do nothing */
            break;
    }

    return IntStatus;
}

/**
 * @brief       TIM Get Counter Overflow Status in Quadrature Decode Mode Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Counter Overflow Status
 *
 */
Tim_QuadTOFSetModeType Tim_GetCounterOverflowStatus(const Tim_IdType TimId)
{
    Tim_QuadTOFSetModeType      Ret;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    if ((uint32)Timx->TIM_QDCTRL.TOFDIR == 0x1U)
    {
        Ret = TIM_QDTOF_MODSET;
    }
    else
    {
        Ret = TIM_QDTOF_CNTINITSET;
    }
    return Ret;
}

/**
 * @brief       TIM Get Counter Direction In Quadrature Decode Mode Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return Direction In Quadrature Decode Mode
 *
 */
Tim_QuadCounterModeType Tim_GetCounterDirectionStatus(const Tim_IdType TimId)
{
    Tim_QuadCounterModeType     Ret;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    if ((uint32)Timx->TIM_QDCTRL.QDDIR == 0x1U)
    {
        Ret = TIM_QUADCOUNTING_UP;
    }
    else
    {
        Ret = TIM_QUADCOUNTING_DOWN;
    }

    return Ret;
}

/**
 * @brief       TIM Get Fault detection flag status of fault channel  Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InputId:  Select fault input channel Id.
 *
 * @return intstatus
 *
 */
Common_IntStatusType Tim_GetFaultStatus(const Tim_IdType             TimId,
                                        const Tim_FaultChannelIdType InputId)
{
    Common_IntStatusType        IntStatus = COMMON_RESET;
    const Reg_Tim_BfType *Timx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);

    switch (InputId)
    {
        case TIM_FAULT_CHANNEL_0:
            IntStatus = (Common_IntStatusType)Timx->TIM_FLTSR.FAULTF0;
            break;

        case TIM_FAULT_CHANNEL_1:
            IntStatus = (Common_IntStatusType)Timx->TIM_FLTSR.FAULTF1;
            break;
        case TIM_FAULT_CHANNEL_2:
            IntStatus = (Common_IntStatusType)Timx->TIM_FLTSR.FAULTF2;
            break;
        case TIM_FAULT_CHANNEL_3:
            IntStatus = (Common_IntStatusType)Timx->TIM_FLTSR.FAULTF3;
            break;
        case TIM_FAULT_CHANNEL_ALL:
            IntStatus = (Common_IntStatusType)Timx->TIM_FLTSR.FAULTF;
            break;

        default:
            /* Do nothing */
            break;
    }

    return IntStatus;
}

/**
 * @brief       TIM fault status clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  InputId:  Select fault input channel Id.
 *
 * @return none
 *
 */
void Tim_FaultStatusClear(const Tim_IdType TimId, const Tim_FaultChannelIdType InputId)
{
    Reg_Tim_BfType *Timx;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timx = (Reg_Tim_BfType *)(Tim_RegBfPtr[TimId]);
    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    switch (InputId)
    {
        case TIM_FAULT_CHANNEL_0:
            Timwx->TIM_FLTSR = TIM_FLTSR_FAULTF0_MASK;
            break;

        case TIM_FAULT_CHANNEL_1:
            Timwx->TIM_FLTSR = TIM_FLTSR_FAULTF1_MASK;
            break;
        case TIM_FAULT_CHANNEL_2:
            Timwx->TIM_FLTSR = TIM_FLTSR_FAULTF2_MASK;
            break;
        case TIM_FAULT_CHANNEL_3:
            Timwx->TIM_FLTSR = TIM_FLTSR_FAULTF3_MASK;
            break;
        case TIM_FAULT_CHANNEL_ALL:
            Timx->TIM_FLTSR.FAULTF0 = 0U;
            Timx->TIM_FLTSR.FAULTF1 = 0U;
            Timx->TIM_FLTSR.FAULTF2 = 0U;
            Timx->TIM_FLTSR.FAULTF3 = 0U;
            Timx->TIM_FLTSR.FAULTF = 0U;
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       TIM match trigger clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_MatchTriggerClear(const Tim_IdType TimId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    RegVal = Timwx->TIM_TRIG;
    Timwx->TIM_TRIG =
        ((RegVal & (uint32) ~((uint32)0x1U << TIM_TRIGF_SHIFT)) | (TIM_TRIGF_MASK));
}

/**
 * @brief       TIM channel0 pwm trigger clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_Channel0PWMTriggerClear(const Tim_IdType TimId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);

    RegVal = Timwx->TIM_TRIG;
    Timwx->TIM_TRIG = ((RegVal & (uint32) ~((uint32)0x1U << TIM_PWM0TRIGF_SHIFT)) |
                       (TIM_PWM0TRIGF_MASK));
}

/**
 * @brief       TIM channel1 pwm trigger clear Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 *
 * @return none
 *
 */
void Tim_Channel1PWMTriggerClear(const Tim_IdType TimId)
{
    uint32               RegVal;
    Reg_Tim_WType *Timwx;

    COMMON_ASSERT((uint32)TimId < TIM_INSTANCE_NUM);

    Timwx = (Reg_Tim_WType *)(Tim_RegWPtr[TimId]);
    
    RegVal = Timwx->TIM_TRIG;
    Timwx->TIM_TRIG = ((RegVal & (uint32) ~((uint32)0x1U << TIM_PWM1TRIGF_SHIFT)) |
                       (TIM_PWM1TRIGF_MASK));
}

/**
 * @brief       TIM Install Call Back Function
 *
 * @param[in]  TimId:    Select the TIM ID: TIM0_ID, TIM1_ID, ... .
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  CbFun:    Callback function .
 *
 * @return none
 * @note   TIM_INT_ALL is  invalid as input .
 */
void Tim_InstallCallBackFunc(const Tim_IdType TimId, const Tim_IntType IntType,
                             Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT(NULL_PTR != CbFun);
    if (IntType < TIM_INT_ALL)
    {
        TimIsrCbFunc[TimId][IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group TIM_Public_FunctionDefinition*/

/** @} end of group TIM */

/** @} end of group Z20K148MS_Peripheral_Driver */
