/*************************************************************************************************/
/**
 * @file      : Adc_Drv.c
 * @brief     : ADC module driver source code
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Adc_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ADC
 *  @{
 */

/** @defgroup Adc_Private_MacroDefinition
 *  @{
 */

/**
 *  @brief Number of the ADC instance
 */
#define ADC_DRV_NUM_INSTANCE (ADC_INSTANCE_NUM)

/**
 *  @brief Number of the ADC FIFO
 */
#define ADC_DRV_NUM_FIFO ((uint32)0x02U)

/**
 *  @brief ADC all groups command complete int status
 */
#define ADC_DRV_CCOM_INT_STATUS ((uint32)0x0007E000U)

/**
 *  @brief ADC all groups sequence complete int status
 */
#define ADC_DRV_SCOM_INT_STATUS ((uint32)0x00001F80U)

/**
 * @brief ADC sampling time value mask
 */
#define ADC_DRV_SMP_TIME_MASK0 ((uint32)0x000000FFU)
#define ADC_DRV_SMP_TIME_MASK1 ((uint32)0x000000FFU)
#define ADC_DRV_SMP_TIME_MASK2 ((uint32)0x0000003FU)
#define ADC_DRV_SMP_TIME_MASK3 ((uint32)0x000003FFU)
#define ADC_DRV_SMP_TIME_MASK4 ((uint32)0x000000FFU)
#define ADC_DRV_SMP_TIME_MASK5 ((uint32)0x0000003FU)
#define ADC_DRV_SMP_TIME_MASK6 ((uint32)0x0000003FU)
#define ADC_DRV_SMP_TIME_MASK7 ((uint32)0x00000FFFU)

/**
 * @brief ADC calibration register lock/unlock key
 */
#define ADC_DRV_CAL_LOCK_KEY   ((uint32)0xC3000000U)
#define ADC_DRV_CAL_UNLOCK_KEY ((uint32)0x5B000000U)

/**
 * @brief ADC INT mask FWM0 and FWM1
 */
#define ADC_DRV_INT_MASK_FWM ((uint32)0x00000005U)

/**
 * @brief ADC INT number definition
 */
#define ADC_DRV_NUM_INT ((uint32)24U)

/**
 * @brief ADC status number definition
 */
#define ADC_DRV_NUM_STATUS ((uint32)29U)

/**
 * @brief ADC command status mask
 */
#define ADC_DRV_MASK_CMD_STATUS_16 ((uint32)0x0000FFFFU)
#define ADC_DRV_MASK_CMD_STATUS_32 ((uint32)0xFFFFFFFFU)

/**
 * @brief ADC analog watchdog group number definition
 */
#define ADC_DRV_NUM_AWDG_GROUP ((uint32)0x08U)

/**
 * @brief ADC analog watchdog group status mask
 */
#define ADC_DRV_MASK_AWDG_GROUP ((uint32)0x000000FFU)

/**
 * @brief ADC FIFO depth definition
 */
#define ADC_DRV_FIFO0_DEPTH ((uint32)32U)
#define ADC_DRV_FIFO1_DEPTH ((uint32)8U)

/**
 * @brief ADC software trigger group 0 mask
 */
#define ADC_DRV_MASK_SW_TRIGGER_GROUP0 ((uint32)0x00000100U)

/**
 * @brief ADC channel mask
 * @note  Channel 0-31 for a register, channel 32-47 for another register
 */
#define ADC_DRV_MASK_CHANNEL_0_31 ((uint32)0x0000001FU)

/**
 * @brief ADC sample time operation definition
 * @note  A register has 10 select fields, each field has 3 bits
 */
#define ADC_DRV_NUM_SMP_TIME_REG        ((uint32)0x0AU)
#define ADC_DRV_NUM_BIT_SMP_TIME_FIELD  ((uint32)0x03U)
#define ADC_DRV_MASK_BIT_SMP_TIME_FIELD ((uint32)0x07U)

/**
 * @brief ADC group channel number definition
 */
#define ADC_DRV_NUM_CHANNEL_GRP5     ((uint32)32U)
#define ADC_DRV_NUM_CHANNEL_NON_GRP5 ((uint32)16U)

/**
 * @brief Definition of the maximum sample time select index
 */
#define ADC_DRV_CH_SMP_TIME_SEL_MAX_IDX ((uint32)0x04U)

/** @} end of group Adc_Private_MacroDefinition */

/** @defgroup Adc_Private_TypeDefinition
 *  @{
 */

/** @} end of group Adc_Private_TypeDefinition */

/** @defgroup Adc_Global_VariableDefinition
 *  @{
 */

/** @} end of group Adc_Global_VariableDefinition */

/** @defgroup Adc_Private_VariableDefinition
 *  @{
 */

/**
 * @brief     ADC register address.
 */
static Reg_Adc_BfType *const Adc_RegPtr[ADC_DRV_NUM_INSTANCE] = {
    (Reg_Adc_BfType *)ADC0_BASE_ADDR, /* ADC0 registers */
#if (ADC_INSTANCE_NUM > 1U)
    (Reg_Adc_BfType *)ADC1_BASE_ADDR, /* ADC1 registers */
    (Reg_Adc_BfType *)ADC2_BASE_ADDR  /* ADC2 registers */
#endif
};

static Reg_Adc_WType *const Adc_RegWPtr[ADC_DRV_NUM_INSTANCE] = {
    (Reg_Adc_WType *)ADC0_BASE_ADDR, /* ADC0 registers */
#if (ADC_INSTANCE_NUM > 1U)
    (Reg_Adc_WType *)ADC1_BASE_ADDR, /* ADC1 registers */
    (Reg_Adc_WType *)ADC2_BASE_ADDR  /* ADC2 registers */
#endif
};

/**
 *  @brief ADC interrupt mask table definition
 */
static const uint32 Adc_IntMaskTable[ADC_DRV_NUM_INT] = {
    0x00000001U, /*!< ADC_FWM0_INT */
    0x00000004U, /*!< ADC_FWM1_INT */
    0x00000002U, /*!< ADC_FOF0_INT */
    0x00000008U, /*!< ADC_FOF1_INT */
    0x00000040U, /*!< ADC_AWDG_INT */
    0x00000800U, /*!< ADC_NORM_ABORT_INT */
    0x00001000U, /*!< ADC_INJT_ABORT_INT */
    0x00004000U, /*!< ADC_SELFT_S_COM_INT */
    0x00008000U, /*!< ADC_TC_ERR_INT */
    0x00000200U, /*!< ADC_SCOM0_INT */
    0x00000200U, /*!< ADC_SCOM1_INT */
    0x00000200U, /*!< ADC_SCOM2_INT */
    0x00000200U, /*!< ADC_SCOM3_INT */
    0x00000200U, /*!< ADC_SCOM4_INT */
    0x00000200U, /*!< ADC_SCOM5_INT */
    0x00000400U, /*!< ADC_SCOM_INJT_INT */
    0x00000080U, /*!< ADC_CCOMP0_INT */
    0x00000080U, /*!< ADC_CCOMP1_INT */
    0x00000080U, /*!< ADC_CCOMP2_INT */
    0x00000080U, /*!< ADC_CCOMP3_INT */
    0x00000080U, /*!< ADC_CCOMP4_INT */
    0x00000080U, /*!< ADC_CCOMP5_INT */
    0x00000100U, /*!< ADC_CCOM_INJT_INT */
    0x0000DFCFU  /*!< ADC_INT_ALL */
};

/**
 *  @brief ADC interrupt mask status definition
 */
static const uint32 Adc_IntStatusTable[ADC_DRV_NUM_INT] = {
    0x00000001U, /*!< ADC_FWM0_INT */
    0x00000004U, /*!< ADC_FWM1_INT */
    0x00000002U, /*!< ADC_FOF0_INT */
    0x00000008U, /*!< ADC_FOF1_INT */
    0x00000040U, /*!< ADC_AWDG_INT */
    0x00200000U, /*!< ADC_NORM_ABORT_INT */
    0x00400000U, /*!< ADC_INJT_ABORT_INT */
    0x01000000U, /*!< ADC_SELFT_S_COM_INT */
    0x02000000U, /*!< ADC_TC_ERR_INT */
    0x00000080U, /*!< ADC_SCOM0_INT */
    0x00000100U, /*!< ADC_SCOM1_INT */
    0x00000200U, /*!< ADC_SCOM2_INT */
    0x00000400U, /*!< ADC_SCOM3_INT */
    0x00000800U, /*!< ADC_SCOM4_INT */
    0x00001000U, /*!< ADC_SCOM5_INT */
    0x00002000U, /*!< ADC_SCOM_INJT_INT */
    0x00004000U, /*!< ADC_CCOMP0_INT */
    0x00008000U, /*!< ADC_CCOMP1_INT */
    0x00010000U, /*!< ADC_CCOMP2_INT */
    0x00020000U, /*!< ADC_CCOMP3_INT */
    0x00040000U, /*!< ADC_CCOMP4_INT */
    0x00080000U, /*!< ADC_CCOMP5_INT */
    0x00100000U, /*!< ADC_CCOM_INJT_INT */
    0x037FFFCFU  /*!< ADC_INT_ALL */
};

/**
 *  @brief ADC status table definition
 */
static const uint32 Adc_StatusTable[ADC_DRV_NUM_STATUS] = {
    0x00000001U, /*!< ADC_STATUS_FWM0_INT */
    0x00000004U, /*!< ADC_STATUS_FWM1_INT */
    0x00000002U, /*!< ADC_STATUS_FOF0_INT */
    0x00000008U, /*!< ADC_STATUS_FOF1_INT */
    0x00000010U, /*!< ADC_STATUS_DMA0_REQ */
    0x00000020U, /*!< ADC_STATUS_DMA1_REQ */
    0x00000040U, /*!< ADC_STATUS_AWDG_INT */
    0x00200000U, /*!< ADC_STATUS_NORMAL_ABORT */
    0x00400000U, /*!< ADC_STATUS_INJT_ABORT */
    0x01000000U, /*!< ADC_STATUS_SELFTEST_S_COM */
    0x02000000U, /*!< ADC_STATUS_TC_ERR_INT */
    0x00000080U, /*!< ADC_STATUS_SCOM0_INT */
    0x00000100U, /*!< ADC_STATUS_SCOM1_INT */
    0x00000200U, /*!< ADC_STATUS_SCOM2_INT */
    0x00000400U, /*!< ADC_STATUS_SCOM3_INT */
    0x00000800U, /*!< ADC_STATUS_SCOM4_INT */
    0x00001000U, /*!< ADC_STATUS_SCOM5_INT */
    0x00002000U, /*!< ADC_STATUS_SCOM_INJT_INT */
    0x00004000U, /*!< ADC_STATUS_CCOM0_INT */
    0x00008000U, /*!< ADC_STATUS_CCOM1_INT */
    0x00010000U, /*!< ADC_STATUS_CCOM2_INT */
    0x00020000U, /*!< ADC_STATUS_CCOM3_INT */
    0x00040000U, /*!< ADC_STATUS_CCOM4_INT */
    0x00080000U, /*!< ADC_STATUS_CCOM5_INT */
    0x00100000U, /*!< ADC_STATUS_CCOM_INJT_INT */
    0x10000000U, /*!< ADC_STATUS_INJT_BUSY */
    0x20000000U, /*!< ADC_STATUS_NORMAL_BUSY */
    0x40000000U, /*!< ADC_STATUS_CLK_AUTO_ON */
    0x80000000U  /*!< ADC_STATUS_ANALOG_PWON */
};

/**
 *  @brief ADC interrupt mask status definition
 */
static uint32 Adc_IntMaskStatus[ADC_DRV_NUM_INSTANCE] = {
    0U, /* Stashes interrupt status of ADC0 */
#if (ADC_INSTANCE_NUM > 1U)
    0U, /* Stashes interrupt status of ADC1 */
    0U  /* Stashes interrupt status of ADC2 */
#endif
};

/**
 *  @brief ADC IRQHandler callback function pointer array
 */
static Isr_CbFuncType *Adc_IsrCbFunc[ADC_DRV_NUM_INSTANCE][ADC_INT_ALL] = {
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#if (ADC_INSTANCE_NUM > 1U)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
#endif
};

/** @} end of group Adc_Private_VariableDefinition */

/** @defgroup Adc_Private_FunctionDeclaration
 *  @{
 */
static void Adc_IntHandler(const Adc_IdType AdcId);
void        Adc0_DriverIrqHandler(void);
#if (ADC_INSTANCE_NUM > 1U)
void Adc1_DriverIrqHandler(void);
void Adc2_DriverIrqHandler(void);
#endif
/** @} end of group Adc_Private_FunctionDeclaration */

/** @defgroup Adc_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      ADC Interrupt Handler Function
 *
 * @param[in]  AdcId: Selected ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 */
static void Adc_IntHandler(const Adc_IdType AdcId)
{
    uint32               IntStatus;
    uint32               LocalCount;
    Reg_Adc_WType *const AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    IntStatus = AdcRegWPtr->ADC_STAT & Adc_IntStatusTable[ADC_INT_ALL];
    /* Only check enabled interrupts */
    IntStatus = IntStatus & Adc_IntMaskStatus[AdcId];
    /* Clear interrupt status, excluding FIFO Watermark Interrupt*/
    AdcRegWPtr->ADC_STAT = IntStatus & ~((uint32)ADC_DRV_INT_MASK_FWM);

    /* FIFO0 & FIFO1 Watermark Interrupt */
    for (LocalCount = (uint32)ADC_FWM0_INT; LocalCount <= (uint32)ADC_FWM1_INT; LocalCount++)
    {
        if (0U != (IntStatus & Adc_IntStatusTable[LocalCount]))
        {
            if (NULL_PTR != Adc_IsrCbFunc[AdcId][LocalCount])
            {
                /* Call the callback function */
                Adc_IsrCbFunc[AdcId][LocalCount]();
            }
            /* Disable the interrupt if callback function is not setup */
            else
            {
                /* Do nothing */
            }

            /*FWM int status clear*/
            AdcRegWPtr->ADC_STAT = (Adc_IntStatusTable[LocalCount]);
        }
        else
        {
            /* Do nothing */
        }
    }

    /* Adc FIFO0 overflow, FIFO1 overflow, analog watchdog, normal abort, injection abort,
        self-test s, and trigger conflict error Interrupt */
    for (LocalCount = (uint32)ADC_FOF0_INT; LocalCount <= (uint32)ADC_TC_ERR_INT; LocalCount++)
    {
        if (0U != (IntStatus & Adc_IntStatusTable[LocalCount]))
        {
            if (NULL_PTR != Adc_IsrCbFunc[AdcId][LocalCount])
            {
                /* call the callback function */
                Adc_IsrCbFunc[AdcId][LocalCount]();
            }
            /* Disable the interrupt if callback function is not setup */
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

    /*Normal group 0-5, and injection group conversion complete & sequence conversion complete
        Interrupt */
    for (LocalCount = (uint32)ADC_SCOM0_INT; LocalCount <= (uint32)ADC_CCOM_INJT_INT; LocalCount++)
    {
        if (0U != (IntStatus & Adc_IntStatusTable[LocalCount]))
        {
            if (NULL_PTR != Adc_IsrCbFunc[AdcId][LocalCount])
            {
                /* Call the callback function */
                Adc_IsrCbFunc[AdcId][LocalCount]();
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
 * @brief      ADC0 Interrupt Handler
 *
 * @param[in]  None
 *
 * @return     none
 *
 */
void Adc0_DriverIrqHandler(void)
{
    Adc_IntHandler(ADC0_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

#if (ADC_INSTANCE_NUM > 1U)
/**
 * @brief      ADC1 Interrupt Handler
 *
 * @param[in]  None
 *
 * @return     none
 *
 */
void Adc1_DriverIrqHandler(void)
{
    Adc_IntHandler(ADC1_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      ADC2 Interrupt Handler
 *
 * @param[in]  None
 *
 * @return     none
 *
 */
void Adc2_DriverIrqHandler(void)
{
    Adc_IntHandler(ADC2_ID);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif

/** @} end of group Adc_Private_FunctionDefinition */

/** @defgroup Adc_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      ADC Initialize Function
 *
 * @param[in]  AdcId:         Select the ADC ID:
 *                               - ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ConfigPtr:  Pointer to a ADC configuration structure.
 *
 * @return     none
 *
 * @note       The ADC configuration not fully applicable to self-test mode, eg., hardware
 *              averaging, interval time and resolution, refer to the RM for more details.
 *
 */
void Adc_Init(const Adc_IdType AdcId, const Adc_ConfigType *const ConfigPtr)
{

    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT((NULL_PTR != ConfigPtr));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_CFG.REF_SEL = (uint32)ConfigPtr->VrefSource;
    AdcRegBfPtr->ADC_CFG.RES = (uint32)ConfigPtr->Resolution;
    AdcRegBfPtr->ADC_CFG.AVGS = (uint32)ConfigPtr->AvgsSelect;
    AdcRegBfPtr->ADC_CFG.AUTO_OFF = (uint32)ConfigPtr->AnalogAutoOffEnable;
    AdcRegBfPtr->ADC_CFG.WAIT_EN = (uint32)ConfigPtr->WaitFifoEnable;
    AdcRegBfPtr->ADC_CFG.STOP_PWON = (uint32)ConfigPtr->AnalogPwrOnInStopEnable;
    AdcRegBfPtr->ADC_CFG.HS_MODE = (uint32)ConfigPtr->AnalogSpeed;
    AdcRegBfPtr->ADC_CFG.CLK_AUTO_OFF = (uint32)ConfigPtr->ClockAutoOffEnable;
    AdcRegBfPtr->ADC_TCFG.ITS = (uint32)ConfigPtr->IntervalTime;
    AdcRegBfPtr->ADC_TCFG.STABLE_T = (uint32)ConfigPtr->SampleStableTime;
}

/**
 * @brief      Adc Enable Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 */
void Adc_Enable(const Adc_IdType AdcId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CTRL.ADC_EN = 1U;
}

/**
 * @brief      Adc Disable Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 */
void Adc_Disable(const Adc_IdType AdcId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CTRL.ADC_EN = 0U;
}

/**
 * @brief      Adc Calibration Control Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Cmd:        Command: COMMON_ENABLE, COMMON_DISABLE
 *
 * @return     none
 *
 */
void Adc_CalibrationControl(const Adc_IdType AdcId, const Common_ControlStateType Cmd)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CFG.ADC_CAL_EN = (uint32)Cmd;
}

/**
 * @brief      Adc Temperature Sensor Calibration Control Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Cmd:        Command: COMMON_ENABLE, COMMON_DISABLE
 *
 * @return     none
 *
 */
void Adc_TSCalibrationControl(const Adc_IdType AdcId, const Common_ControlStateType Cmd)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CFG.TS_CAL_EN = (uint32)Cmd;
}

/**
 * @brief       Adc Group Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 * @param[in]  GroupConfigPtr:     Pointer to a ADC Group configuration structure.
 *
 * @return none
 *
 */
void Adc_GroupConfig(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                     const Adc_GroupConfigType *const GroupConfigPtr)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    Reg_Adc_WType  *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT((NULL_PTR != GroupConfigPtr));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (ADC_GROUP_INJT == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_INJT_CFG.LOOP_DEPTH = GroupConfigPtr->GrpDepth;
        AdcRegBfPtr->ADC_CMD_INJT_CFG.LOOP_CYCLE = GroupConfigPtr->GrpLoopCycleNum;
        AdcRegBfPtr->ADC_CMD_INJT_CFG.LOOP_FINISH_INT_EN =
            (uint32)GroupConfigPtr->GrpFinishInterruptEn;
        AdcRegBfPtr->ADC_CMD_INJT_CFG.TRIG_EDG = (uint32)GroupConfigPtr->TrigEdge;
        AdcRegBfPtr->ADC_CMD_INJT_CFG.TRIG_SOURCE_TMU = (uint32)GroupConfigPtr->GrpTmuTrigEn;
        AdcRegBfPtr->ADC_CMD_INJT_CFG.TRIG_SOURCE_TDG = (uint32)GroupConfigPtr->GrpTdgTrigEn;
        AdcRegBfPtr->ADC_GROUP_TRIG_DLY_CFG3.GPR_INJT_DLY = (uint32)GroupConfigPtr->GrpTrigDelay;
    }
    else if (ADC_GROUP5 == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.LOOP_DEPTH = GroupConfigPtr->GrpDepth;
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.LOOP_CYCLE = GroupConfigPtr->GrpLoopCycleNum;
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.LOOP_FINISH_INT_EN =
            (uint32)GroupConfigPtr->GrpFinishInterruptEn;
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.TRIG_EDG = (uint32)GroupConfigPtr->TrigEdge;
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.TRIG_SOURCE_TMU = (uint32)GroupConfigPtr->GrpTmuTrigEn;
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.TRIG_SOURCE_TDG = (uint32)GroupConfigPtr->GrpTdgTrigEn;
        AdcRegBfPtr->ADC_GROUP_TRIG_DLY_CFG[ADC_GROUP5].GPR_DLY =
            (uint32)GroupConfigPtr->GrpTrigDelay;
    }
    else
    {
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].LOOP_DEPTH = GroupConfigPtr->GrpDepth;
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].LOOP_CYCLE = GroupConfigPtr->GrpLoopCycleNum;
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].LOOP_FINISH_INT_EN =
            (uint32)GroupConfigPtr->GrpFinishInterruptEn;
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].TRIG_EDG = (uint32)GroupConfigPtr->TrigEdge;
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].TRIG_SOURCE_TMU =
            (uint32)GroupConfigPtr->GrpTmuTrigEn;
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].TRIG_SOURCE_TDG =
            (uint32)GroupConfigPtr->GrpTdgTrigEn;
        AdcRegBfPtr->ADC_GROUP_TRIG_DLY_CFG[GroupId].GPR_DLY = (uint32)GroupConfigPtr->GrpTrigDelay;
    }

    /* Set the ADC FIFO selection for the selected group */
    if (1U == (uint32)GroupConfigPtr->GrpFifoId)
    {
        AdcRegWPtr->ADC_FIFO_SEL |= ((uint32)0x1U << (uint32)GroupId);
    }
    else
    {
        AdcRegWPtr->ADC_FIFO_SEL &= ~((uint32)0x1U << (uint32)GroupId);
    }
}

/**
 * @brief       Adc Configure Group Enable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return none
 *
 */
void Adc_GroupEnable(const Adc_IdType AdcId, const Adc_GroupIdType GroupId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if (ADC_GROUP_INJT == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_INJT_CFG.GRP_EN = 0x1U;
    }
    else if (ADC_GROUP5 == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.GRP_EN = 0x1U;
    }
    else
    {
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].GRP_EN = 0x1U;
    }
}

/**
 * @brief       Adc Configure Group Disable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return none
 *
 */
void Adc_GroupDisable(const Adc_IdType AdcId, const Adc_GroupIdType GroupId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if (ADC_GROUP_INJT == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_INJT_CFG.GRP_EN = 0x0U;
    }
    else if (ADC_GROUP5 == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_GROUP5_CFG.GRP_EN = 0x0U;
    }
    else
    {
        AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].GRP_EN = 0x0U;
    }
}

/**
 * @brief       Adc Group multiple cmds configure
 *
 * @param[in]  AdcId        : Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId      : Select the group ID.
 * @param[in]  TotalCmdNum  : Total number of Cmds which need to configure, the number of group 5 is
 *                            32, others are 16.
 * @param[in]  CmdConfigPtr : cmd config array.
 *
 * @return none
 *
 */
void Adc_SetGroupMultiCmds(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                           const uint32 TotalCmdNum, const Adc_CmdConfigType *const CmdConfigPtr)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    uint32          Iter = 0U;

#ifdef DEV_ERROR_DETECT
    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));
    COMMON_ASSERT((NULL_PTR != CmdConfigPtr));
    if (ADC_GROUP5 == GroupId)
    {
        COMMON_ASSERT((ADC_DRV_NUM_CHANNEL_GRP5 >= TotalCmdNum));
    }
    else
    {
        COMMON_ASSERT((ADC_DRV_NUM_CHANNEL_NON_GRP5 >= TotalCmdNum));
    }
#endif

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    for (; Iter < TotalCmdNum; Iter++)
    {
        if (ADC_GROUP5 == GroupId)
        {
            AdcRegBfPtr->ADC_CMD_GROUP5_BUFF.BUFF[Iter].CMD = (uint32)CmdConfigPtr[Iter].CmdChannel;
            AdcRegBfPtr->ADC_CMD_GROUP5_BUFF.BUFF[Iter].CMD_INT_EN =
                (uint32)(CmdConfigPtr[Iter].CmdInterruptEn);
        }
        else if (ADC_GROUP_INJT == GroupId)
        {
            AdcRegBfPtr->ADC_CMD_INJT_BUFF.BUFF[Iter].CMD = (uint32)CmdConfigPtr[Iter].CmdChannel;
            AdcRegBfPtr->ADC_CMD_INJT_BUFF.BUFF[Iter].CMD_INT_EN =
                (uint32)(CmdConfigPtr[Iter].CmdInterruptEn);
        }
        else
        {
            AdcRegBfPtr->ADC_CMD_GROUP_BUFF[GroupId].BUFF[Iter].CMD =
                (uint32)CmdConfigPtr[Iter].CmdChannel;
            AdcRegBfPtr->ADC_CMD_GROUP_BUFF[GroupId].BUFF[Iter].CMD_INT_EN =
                (uint32)(CmdConfigPtr[Iter].CmdInterruptEn);
        }
    }
}

/**
 * @brief       ADC group specific cmd configure
 *
 * @param[in]  AdcId        : Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId      : Select the group ID.
 * @param[in]  CmdId        : CMD id, the number of group 5 is 32, others are 16.
 * @param[in]  CmdConfigPtr : pointer to cmd config.
 *
 * @return none
 *
 */
void Adc_SetGroupCmd(const Adc_IdType AdcId, const Adc_GroupIdType GroupId, const uint32 CmdId,
                     const Adc_CmdConfigType *const CmdConfigPtr)
{
    Reg_Adc_BfType *AdcRegBfPtr;

#ifdef DEV_ERROR_DETECT
    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));
    COMMON_ASSERT((NULL_PTR != CmdConfigPtr));
    if (ADC_GROUP5 == GroupId)
    {
        COMMON_ASSERT((ADC_DRV_NUM_CHANNEL_GRP5 > CmdId));
    }
    else
    {
        COMMON_ASSERT((ADC_DRV_NUM_CHANNEL_NON_GRP5 > CmdId));
    }
#endif

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if (ADC_GROUP5 == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_GROUP5_BUFF.BUFF[CmdId].CMD = (uint32)CmdConfigPtr->CmdChannel;
        AdcRegBfPtr->ADC_CMD_GROUP5_BUFF.BUFF[CmdId].CMD_INT_EN =
            (uint32)(CmdConfigPtr->CmdInterruptEn);
    }
    else if (ADC_GROUP_INJT == GroupId)
    {
        AdcRegBfPtr->ADC_CMD_INJT_BUFF.BUFF[CmdId].CMD = (uint32)CmdConfigPtr->CmdChannel;
        AdcRegBfPtr->ADC_CMD_INJT_BUFF.BUFF[CmdId].CMD_INT_EN =
            (uint32)(CmdConfigPtr->CmdInterruptEn);
    }
    else
    {
        AdcRegBfPtr->ADC_CMD_GROUP_BUFF[GroupId].BUFF[CmdId].CMD = (uint32)CmdConfigPtr->CmdChannel;
        AdcRegBfPtr->ADC_CMD_GROUP_BUFF[GroupId].BUFF[CmdId].CMD_INT_EN =
            (uint32)(CmdConfigPtr->CmdInterruptEn);
    }
}

/**
 * @brief       ADC get group specific CMD status
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 * @param[in]  CmdId:      Command ID
 *
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetGroupCmdStatus(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                                            const uint32 CmdId)
{
    const Reg_Adc_WType   *AdcRegWPtr;
    volatile const uint32 *BuffAddr;
    Common_FlagStatusType  BitStatus = COMMON_RESET;

#ifdef DEV_ERROR_DETECT
    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));
    if (ADC_GROUP5 == GroupId)
    {
        COMMON_ASSERT((ADC_DRV_NUM_CHANNEL_GRP5 > CmdId));
    }
    else
    {
        COMMON_ASSERT((ADC_DRV_NUM_CHANNEL_NON_GRP5 > CmdId));
    }
#endif

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    /* Obtain the address of a specific register */
    BuffAddr = &(AdcRegWPtr->ADC_CMD_GROUP_STAT[0]) + (uint32)(GroupId);

    if (0U != ((*BuffAddr >> CmdId) & 1U))
    {
        BitStatus = COMMON_SET;
    }
    else
    {
        /* Do nothing */
    }

    return BitStatus;
}

/**
 * @brief       ADC Get Group All Cmds Status
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return     All CMD's status of group
 *
 */
uint32 Adc_GetGroupAllCmdsStatus(const Adc_IdType AdcId, const Adc_GroupIdType GroupId)
{
    const Reg_Adc_WType   *AdcRegWPtr;
    uint32                 GroupStatusMask = ADC_DRV_MASK_CMD_STATUS_16;
    volatile const uint32 *BuffAddr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);
    /* Obtain the address of a specific register */
    BuffAddr = &(AdcRegWPtr->ADC_CMD_GROUP_STAT[0]) + (uint32)(GroupId);

    if (ADC_GROUP5 == GroupId)
    {
        GroupStatusMask = ADC_DRV_MASK_CMD_STATUS_32;
    }
    else
    {
        /* Do nothing */
    }

    return (*BuffAddr & GroupStatusMask);
}

/**
 * @brief       ADC Analog Watchdog Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  CfgId:      Select the analog watchdog configure ID: ADC_AWDG_CFG0, ...
 * @param[in]  AWdgConfig: Pointer to a ADC awdog configuration structure.
 *                          Compare Mode:
 *                                        - ADC_AWDG_MODE_LESS_CVL
 *                                        - ADC_AWDG_MODE_GREATER_CVH
 *                                        - ADC_AWDG_MODE_WITHIN_CVL_CVH
 *                                        - ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH
 *                          Compare Channel Selection:
 *                                        - ADC_CH0, ..., ADC_CH42
 *                          Compare Value Low, which is used in below modes:
 *                                        - ADC_AWDG_MODE_LESS_CVL
 *                                        - ADC_AWDG_MODE_WITHIN_CVL_CVH
 *                                        - ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH
 *                          Compare Value High, which is used in below modes:
 *                                        - ADC_AWDG_MODE_GREATER_CVH
 *                                        - ADC_AWDG_MODE_WITHIN_CVL_CVH
 *                                        - ADC_AWDG_MODE_OUT_OF_RANGE_CVL_CVH
 *
 * @return none
 *
 */
void Adc_AWdgConfig(const Adc_IdType AdcId, const Adc_AWdgCfgType CfgId,
                    const Adc_AWdgConfigType *const AWdgConfig)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT((NULL_PTR != AWdgConfig));
    COMMON_ASSERT(((uint32)CfgId <= (uint32)ADC_AWDG_CFG7));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_AWDG_CFG_THLD[CfgId].ADC_AWDG_CFG.MODE = (uint32)AWdgConfig->AWdogMode;
    AdcRegBfPtr->ADC_AWDG_CFG_THLD[CfgId].ADC_AWDG_CFG.CH_SEL = (uint32)AWdgConfig->AWdogChannel;
    AdcRegBfPtr->ADC_AWDG_CFG_THLD[CfgId].ADC_AWDG_THLD.THL = AWdgConfig->Cvl;
    AdcRegBfPtr->ADC_AWDG_CFG_THLD[CfgId].ADC_AWDG_THLD.THH = AWdgConfig->Cvh;
}

/**
 * @brief       Adc AWdog Enable Specific Group
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  AWdgGroupId:  Select the analog group ID, ADC_AWDG_CFG0, ...
 *
 * @return none
 *
 */
void Adc_AWdgGroupEnable(const Adc_IdType AdcId, const Adc_AWdgCfgType AWdgGroupId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)AWdgGroupId <= (uint32)ADC_AWDG_CFG7));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_AWDG_CFG_THLD[AWdgGroupId].ADC_AWDG_CFG.EN = 0x1U;
}

/**
 * @brief       ADC Analog Watchdog Disable Specific Group
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  AWdgGroupId:  Select the analog group ID, ADC_AWDG_CFG0, ...
 *
 * @return none
 *
 */
void Adc_AWdgGroupDisable(const Adc_IdType AdcId, const Adc_AWdgCfgType AWdgGroupId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)AWdgGroupId <= (uint32)ADC_AWDG_CFG7));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_AWDG_CFG_THLD[AWdgGroupId].ADC_AWDG_CFG.EN = 0x0U;
}

/**
 * @brief       ADC Analog Watchdog Enable Multiple Groups
 *
 * @param[in]  AdcId:          Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  MultiGroups:   Multiple groups' mask.
 *                                  - 0x01<->group 0 selected
 *                                  - 0x02<->group 1 selected
 *                                  - 0x03<->group 0 & 1 selected
 *                                  - 0xFF<->group 0 - 7 selected
 *
 * @return none
 *
 */
void Adc_AWdgMultiGroupsEnable(const Adc_IdType AdcId, const uint8 MultiGroups)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    uint32          LocalCount;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    for (LocalCount = 0U; LocalCount < ADC_DRV_NUM_AWDG_GROUP; LocalCount++)
    {
        if (0x01U == (((uint32)MultiGroups >> LocalCount) & 0x01U))
        {
            AdcRegBfPtr->ADC_AWDG_CFG_THLD[LocalCount].ADC_AWDG_CFG.EN = 0x1U;
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief       ADC Analog Watchdog Disable Multiple Groups
 *
 * @param[in]  AdcId:          Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  MultiGroups:   Multiple groups' mask.
 *                                  - 0x01<->group 0 selected
 *                                  - 0x02<->group 1 selected
 *                                  - 0x03<->group 0 & 1 selected
 *                                  - 0xFF<->group 0 - 7 selected
 *
 * @return none
 *
 */
void Adc_AWdgMultiGroupsDisable(const Adc_IdType AdcId, const uint8 MultiGroups)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    uint32          LocalCount;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    for (LocalCount = 0U; LocalCount < ADC_DRV_NUM_AWDG_GROUP; LocalCount++)
    {
        if (0x01U == (((uint32)MultiGroups >> LocalCount) & 0x01U))
        {
            AdcRegBfPtr->ADC_AWDG_CFG_THLD[LocalCount].ADC_AWDG_CFG.EN = 0x0U;
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      Adc Doze Control Function
 *
 * @param[in]  AdcId:    Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Cmd:      Doze EnablementDOZE
 *                         - COMMON_ENABLE
 *                         - COMMON_DISABLE
 *
 * @return     none
 *
 */
void Adc_DozeControl(const Adc_IdType AdcId, const Common_ControlStateType Cmd)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_CTRL.DOZEN = (uint32)Cmd;
}

/**
 * @brief      Adc Normal Group Abortion Function
 *
 * @param[in]  AdcId:    Select the ADC ID:
 *                         - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       According to the RM, if a user tries to abort a conversion sequence, the operation
 *             may not affect the channel's ongoing process.
 *
 */
void Adc_NormalAbort(const Adc_IdType AdcId)
{
    volatile uint32 LocalCount = 0U;
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CTRL.NORM_ABORT = 1U;

    while (LocalCount < ADC_TIMEOUT_GROUP_ABORT)
    {
        LocalCount++;
        if (0U == (uint32)AdcRegBfPtr->ADC_STAT.NORMAL_BUSY)
        {
            break;
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      Adc Injection Group Abortion Function
 *
 * @param[in]  AdcId:    Select the ADC ID:
 *                         - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       According to the RM, if a user tries to abort a conversion sequence, the operation
 *             may not affect the channel's ongoing process.
 *
 */
void Adc_InjectAbort(const Adc_IdType AdcId)
{
    volatile uint32 LocalCount = 0U;
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CTRL.INJT_ABORT = 1U;

    while (LocalCount < ADC_TIMEOUT_GROUP_ABORT)
    {
        LocalCount++;
        if (0U == (uint32)AdcRegBfPtr->ADC_STAT.INJT_BUSY)
        {
            break;
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      Adc All Group (Injection & Normal) Abortion Function
 *
 * @param[in]  AdcId:    Select the ADC ID:
 *                         - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       According to the RM, if a user tries to abort a conversion sequence, the operation
 *             may not affect the channel's ongoing process.
 *
 */
void Adc_AllAbort(const Adc_IdType AdcId)
{
    volatile uint32 LocalCount = 0U;
    Reg_Adc_BfType *AdcRegBfPtr;
    uint32          NormalAbortState;
    uint32          InjectAbortState;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_CTRL.ALL_ABORT = 0x1U;

    while (LocalCount < (uint32)ADC_TIMEOUT_GROUP_ABORT)
    {
        LocalCount++;
        NormalAbortState = (uint32)AdcRegBfPtr->ADC_STAT.NORMAL_BUSY;
        InjectAbortState = (uint32)AdcRegBfPtr->ADC_STAT.INJT_BUSY;
        if ((0U == NormalAbortState) && (0U == InjectAbortState))
        {
            break;
        }
        else
        {
            /* Do nothing */
        }
    }
}

/**
 * @brief      Adc Software Reset Function
 *
 * @param[in]  AdcId:      Select the ADC ID:
 *                           - ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     none
 *
 * @note       The registers related to calibrations (including temperature sensor calibrations)
 *              can not reset by this function.
 *
 */
void Adc_SoftwareReset(const Adc_IdType AdcId)
{
    volatile uint32 LocalCount = 0U;
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_CTRL.RST = 1U;

    while (LocalCount < ADC_TIMEOUT_WAIT_CNT_SWRST)
    {
        LocalCount++;
    }
}

/**
 * @brief       ADC Get Analog Watchdog Configure Group Status
 *
 * @param[in]  AdcId:  Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  CfgId:  Select the AWdg configure group ID, ADC_AWDG_CFG0, ...
 *
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetAWdgCfgGroupStatus(const Adc_IdType AdcId, const Adc_AWdgCfgType CfgId)
{
    const Reg_Adc_WType  *AdcRegWPtr;
    Common_FlagStatusType BitStatus = COMMON_RESET;
    const uint32          CfgIdTemp = (uint32)CfgId & 0x00000007U;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (0U != (AdcRegWPtr->ADC_AWDG_CH_STAT & ((uint32)0x1U << CfgIdTemp)))
    {
        BitStatus = COMMON_SET;
    }
    else
    {
        /* Do nothing */
    }

    return BitStatus;
}

/**
 * @brief      ADC Get Analog Watchdog All Configure Group Status
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     All configure group status of AWdog
 *
 */
uint32 Adc_GetAWdgAllCfgGroupStatus(const Adc_IdType AdcId)
{
    const Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    return ((uint32)(AdcRegWPtr->ADC_AWDG_CH_STAT) & ADC_DRV_MASK_AWDG_GROUP);
}

/**
 * @brief       ADC FIFO Depth Redefine Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 * @param[in]  FifoDepth:      FIFO depth Configuration.
 *
 * @return none
 *
 */
void Adc_FifoDepthRedefine(const Adc_IdType AdcId, const Adc_FifoIdType FifoId,
                           const uint8 FifoDepth)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    uint32          TempFifoDepth = (uint32)FifoDepth;
    const uint32    FifoDepthLut[ADC_DRV_NUM_FIFO] = {ADC_DRV_FIFO0_DEPTH, ADC_DRV_FIFO1_DEPTH};

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)FifoId <= (uint32)ADC_FIFO1_ID));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if ((uint32)FifoDepth > FifoDepthLut[(uint32)FifoId])
    {
        TempFifoDepth = FifoDepthLut[(uint32)FifoId];
    }
    else
    {
        /* Do nothing */
    }

    if (0U == (uint32)FifoId)
    {
        AdcRegBfPtr->ADC_FCTRL0.FDRD = TempFifoDepth;
    }
    else
    {
        AdcRegBfPtr->ADC_FCTRL1.FDRD = TempFifoDepth;
    }
}

/**
 * @brief       ADC FIFO Watermark Configure Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 * @param[in]  FWMark:         FIFO watermark configuration.
 *
 * @return none
 *
 */
void Adc_FifoWatermarkConfig(const Adc_IdType AdcId, const Adc_FifoIdType FifoId,
                             const uint8 FWMark)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    uint32          TempWatermark = (uint32)FWMark;
    const uint32    FifoWatermarkLut[ADC_DRV_NUM_FIFO] = {ADC_DRV_FIFO0_DEPTH, ADC_DRV_FIFO1_DEPTH};

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)FifoId <= (uint32)ADC_FIFO1_ID));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    if ((uint32)FWMark >= FifoWatermarkLut[(uint32)FifoId])
    {
        TempWatermark = FifoWatermarkLut[(uint32)FifoId] - 0x01U;
    }
    else
    {
        /* Do nothing */
    }

    if (0U == (uint32)FifoId)
    {
        AdcRegBfPtr->ADC_FCTRL0.FWMARK = TempWatermark;
    }
    else
    {
        AdcRegBfPtr->ADC_FCTRL1.FWMARK = TempWatermark;
    }
}

/**
 * @brief       ADC Get Data Size In FIFO Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return     Data size in FIFO.
 *
 */
uint32 Adc_GetNumOfFifoData(const Adc_IdType AdcId, const Adc_FifoIdType FifoId)
{
    const Reg_Adc_BfType *AdcRegBfPtr;
    uint32                NumData;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)FifoId <= (uint32)ADC_FIFO1_ID));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if (ADC_FIFO0_ID == FifoId)
    {
        NumData = (uint32)AdcRegBfPtr->ADC_FCTRL0.FCOUNT;
    }
    else
    {
        NumData = (uint32)AdcRegBfPtr->ADC_FCTRL1.FCOUNT;
    }

    return NumData;
}

/**
 * @brief       ADC DMA Request Command Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 * @param[in]  Cmd:    COMMON_ENABLE / COMMON_DISABLE.
 *
 * @return none
 *
 */
void Adc_DmaRequestCmd(const Adc_IdType AdcId, const Adc_FifoIdType FifoId,
                       const Common_ControlStateType Cmd)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if (0U == (uint32)FifoId)
    {
        AdcRegBfPtr->ADC_IE.FWM0DE = (uint32)Cmd;
    }
    else
    {
        AdcRegBfPtr->ADC_IE.FWM1DE = (uint32)Cmd;
    }
}

/**
 * @brief       ADC Sampling Time Configure Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  SampleTimeSelect: Select the sampling time configuration, ADC_SMP0, ...
 * @param[in]  SampleTimeValue: value for sampling time
 *
 * @return none
 *
 */
void Adc_SmpTimeConfig(const Adc_IdType AdcId, const Adc_SampleTimeType SampleTimeSelect,
                       const uint16 SampleTimeValue)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    switch (SampleTimeSelect)
    {
        case ADC_SMP0:
            AdcRegBfPtr->ADC_SMPT0.SMP_S0 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK0);
            break;
        case ADC_SMP1:
            AdcRegBfPtr->ADC_SMPT0.SMP_S1 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK1);
            break;
        case ADC_SMP2:
            AdcRegBfPtr->ADC_SMPT0.SMP_S2 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK2);
            break;
        case ADC_SMP3:
            AdcRegBfPtr->ADC_SMPT0.SMP_S3 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK3);
            break;
        case ADC_SMP4:
            AdcRegBfPtr->ADC_SMPT1.SMP_S4 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK4);
            break;
        case ADC_SMP5:
            AdcRegBfPtr->ADC_SMPT1.SMP_S5 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK5);
            break;
        case ADC_SMP6:
            AdcRegBfPtr->ADC_SMPT1.SMP_S6 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK6);
            break;
        case ADC_SMP7:
            AdcRegBfPtr->ADC_SMPT1.SMP_S7 =
                (uint32)((uint32)SampleTimeValue & ADC_DRV_SMP_TIME_MASK7);
            break;
        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       ADC Channel Sampling Time Configure Function
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ChannelId:  Select the ADC channel, ADC_CH0, ...
 * @param[in]  SampleTimeSelect: Select the sampling time configuration, ADC_SMP0, ...
 *
 * @return none
 *
 */
void Adc_ChannelSmpTimeSelect(const Adc_IdType AdcId, const Adc_ChannelType ChannelId,
                              const Adc_SampleTimeType SampleTimeSelect)
{
    Reg_Adc_WType *AdcRegWPtr;
    const uint32   Divisor = (uint32)((uint32)ChannelId / ADC_DRV_NUM_SMP_TIME_REG);
    const uint32   Remainder = (uint32)((uint32)ChannelId % ADC_DRV_NUM_SMP_TIME_REG);
    const uint32   Mask = ((uint32)ADC_DRV_MASK_BIT_SMP_TIME_FIELD
                           << (uint32)(Remainder * ADC_DRV_NUM_BIT_SMP_TIME_FIELD));
    const uint32 SmpTimeSel = (uint32)(((uint32)SampleTimeSelect & ADC_DRV_MASK_BIT_SMP_TIME_FIELD)
                                       << (uint32)(Remainder * ADC_DRV_NUM_BIT_SMP_TIME_FIELD));

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (ADC_DRV_CH_SMP_TIME_SEL_MAX_IDX > Divisor)
    {
        AdcRegWPtr->ADC_SMP_SEL[Divisor] &= ~(Mask);
        AdcRegWPtr->ADC_SMP_SEL[Divisor] |= (SmpTimeSel);
    }
    else
    {
        AdcRegWPtr->ADC_SMP_SEL4 &= ~(Mask);
        AdcRegWPtr->ADC_SMP_SEL4 |= (SmpTimeSel);
    }
}

/**
 * @brief       ADC FIFO Selection Function for ADC Group
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:  Select the ADC Group, ADC_GROUP0, ..., ADC_GROUP5, ADC_GROUP_INJT.
 * @param[in]  FifoId: Select the FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return none
 *
 */
void Adc_GroupFifoSelect(const Adc_IdType AdcId, const Adc_GroupIdType GroupId,
                         const Adc_FifoIdType FifoId)
{
    Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (1U == (uint32)FifoId)
    {
        AdcRegWPtr->ADC_FIFO_SEL |= ((uint32)0x1U << (uint32)GroupId);
    }
    else
    {
        AdcRegWPtr->ADC_FIFO_SEL &= ~((uint32)0x1U << (uint32)GroupId);
    }
}

/**
 * @brief       ADC FIFO Selection Function for Self-test S Algorithm
 *
 * @param[in]  AdcId:  Select the ADC ID, ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  FifoId: Select the FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return none
 *
 */
void Adc_SelfTestSFifoSelect(const Adc_IdType AdcId, const Adc_FifoIdType FifoId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    AdcRegBfPtr->ADC_FIFO_SEL.SELFT_S = (uint32)FifoId;
}

/**
 * @brief       ADC Software Trigger Control Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId:    Select the group ID.
 *
 * @return none
 *
 */
void Adc_SoftwareTrigger(const Adc_IdType AdcId, const Adc_GroupIdType GroupId)
{
    Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    AdcRegWPtr->ADC_CTRL |= (((uint32)ADC_DRV_MASK_SW_TRIGGER_GROUP0) << (uint32)GroupId);
}

/**
 * @brief       ADC Calibration Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GainValue:  Gain value, CAL_GAIN is 13bit fixed point unsigned value,
 *                         The CAL_GAIN is expressed in the GAIN_INT.GAIN_FRAC binary format.
 *                         The integer part of the CAL_GAIN(GAIN_INT = GCC[12]) contains a
 *                         single binary digit while its fractional part (GAIN_FRAC = GCC[0:11])
 *                         contains 12 bits.  Gain is in[0~1.99975](1+2^(-1)+2^(-2)+...+2^(-12)).
 * @param[in]  OffsetValue:offset value, 12bit signed value(OCC[12] is sign bit, 0 means positive
 *                         1 means negative;and OCC[11:0] is value.
 *
 * @return none
 *
 */
void Adc_CalibrationParamConfig(const Adc_IdType AdcId, const uint32 GainValue,
                                const uint32 OffsetValue)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    Reg_Adc_WType  *AdcRegWPtr;
    boolean         LockStatus;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);
    if (0U != (uint32)AdcRegBfPtr->ADC_CAL_VAL.ADC_CAL_LOCK)
    {
        /*Unlock, more informations refer to RM */
        AdcRegWPtr->ADC_CAL_VAL = ADC_DRV_CAL_UNLOCK_KEY;
        LockStatus = TRUE;
    }
    else
    {
        LockStatus = FALSE;
    }

    AdcRegBfPtr->ADC_CAL_VAL.ADC_CAL_OFFSET = OffsetValue;
    AdcRegBfPtr->ADC_CAL_VAL.ADC_CAL_GAIN = GainValue;

    if ((boolean)TRUE == LockStatus)
    {
        /*Lock, more informations refer to RM */
        AdcRegWPtr->ADC_CAL_VAL = ADC_DRV_CAL_LOCK_KEY;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief       ADC Temperature Sensor (TS) Calibration Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GainValue:  Gain value, CAL_GAIN is 13bit fixed point unsigned value,
 *                         The CAL_GAIN is expressed in the GAIN_INT.GAIN_FRAC binary format.
 *                         The integer part of the CAL_GAIN(GAIN_INT = GCC[12]) contains a
 *                         single binary digit while its fractional part (GAIN_FRAC = GCC[0:11])
 *                         contains 12 bits.  Gain is in[0~1.99975](1+2^(-1)+2^(-2)+...+2^(-12)).
 * @param[in]  OffsetValue:offset value, 12bit signed value(OCC[12] is sign bit, 0 means positive
 *                         1 means negative;and OCC[11:0] is value.
 *
 * @return none
 *
 */
void Adc_TSCalibrationParamConfig(const Adc_IdType AdcId, const uint32 GainValue,
                                  const uint32 OffsetValue)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    Reg_Adc_WType  *AdcRegWPtr;
    boolean         LockStatus;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (0U != (uint32)AdcRegBfPtr->ADC_TS_CAL.TS_CAL_LOCK)
    {
        /*Unlock, more informations refer to RM */
        AdcRegWPtr->ADC_TS_CAL = ADC_DRV_CAL_UNLOCK_KEY;
        LockStatus = TRUE;
    }
    else
    {
        LockStatus = FALSE;
    }

    AdcRegBfPtr->ADC_TS_CAL.TS_CAL_OFFSET = OffsetValue;
    AdcRegBfPtr->ADC_TS_CAL.TS_CAL_GAIN = GainValue;

    if ((boolean)TRUE == LockStatus)
    {
        /*Lock, more informations refer to RM */
        AdcRegWPtr->ADC_TS_CAL = ADC_DRV_CAL_LOCK_KEY;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Adc Get Calibration Parameter Function
 *
 * @param[in]  AdcId: Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     Calibration Result Value:
 *                           - bit[12:0] is ADC calibration Offset Value;
 *                           - bit[28:16] is ADC calibration Gain Value.
 *
 */
uint32 Adc_GetCalibrationParam(const Adc_IdType AdcId)
{
    const Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    return AdcRegWPtr->ADC_CAL_VAL;
}

/**
 * @brief      Adc Get Temperature Sensor (TS) Calibration Parameter Function
 *
 * @param[in]  AdcId: Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return     Calibration Result Value:
 *                           - bit[12:0] is ADC calibration Offset Value;
 *                           - bit[28:16] is ADC calibration Gain Value.
 *
 */
uint32 Adc_GetTSCalibrationParam(const Adc_IdType AdcId)
{
    const Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    return AdcRegWPtr->ADC_TS_CAL;
}

/**
 * @brief       ADC Get Conversion Result Function
 *
 * @param[in]  AdcId:  Select the ADC ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return     Conversion Result:
 *                           - bit[12:0] is conversion data;
 *                           - bit[18:13] is conversion channel.
 *                           - bit[21:19] is conversion group.
 *                           - bit[31:22] is conversion timestamp.
 *
 */
uint32 Adc_GetConversionResult(const Adc_IdType AdcId, const Adc_FifoIdType FifoId)
{
    const Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)FifoId <= (uint32)ADC_FIFO1_ID));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    return (uint32)AdcRegWPtr->ADC_DATA_RD[FifoId];
}

/**
 * @brief       ADC Get Conversion Result Function
 *
 * @param[in]  AdcId:  Select the ADC ID
 * @param[in]  FifoId:  Select the ADC FIFO ID, ADC_FIFO0_ID, ...
 *
 * @return     Conversion Result(Type: struct ADC_ResultType).
 *
 */
Adc_ResultType Adc_GetConversionResultStruct(const Adc_IdType AdcId, const Adc_FifoIdType FifoId)
{
    const Reg_Adc_WType *AdcRegWPtr;
    Adc_ResultType       ConversionResult;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)FifoId <= (uint32)ADC_FIFO1_ID));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);
    ConversionResult.Result = AdcRegWPtr->ADC_DATA_RD[FifoId];

    return ConversionResult;
}

/**
 * @brief       ADC Get Status Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:       Status Type :
 *                                      - ADC_STATUS_FWM0_INT = 0U,
 *                                      - ADC_STATUS_FWM1_INT,
 *                                      - ADC_STATUS_FOF0_INT,
 *                                      - ADC_STATUS_FOF1_INT,
 *                                      - ADC_STATUS_DMA0_REQ,
 *                                      - ADC_STATUS_DMA1_REQ,
 *                                      - ADC_STATUS_AWDG_INT,
 *                                      - ADC_STATUS_SCOM0_INT,
 *                                      - ADC_STATUS_SCOM1_INT,
 *                                      - ADC_STATUS_SCOM2_INT,
 *                                      - ADC_STATUS_SCOM3_INT,
 *                                      - ADC_STATUS_SCOM4_INT,
 *                                      - ADC_STATUS_SCOM5_INT,
 *                                      - ADC_STATUS_SCOM_INJT_INT,
 *                                      - ADC_STATUS_CCOM0_INT,
 *                                      - ADC_STATUS_CCOM1_INT,
 *                                      - ADC_STATUS_CCOM2_INT,
 *                                      - ADC_STATUS_CCOM3_INT,
 *                                      - ADC_STATUS_CCOM4_INT,
 *                                      - ADC_STATUS_CCOM5_INT,
 *                                      - ADC_STATUS_CCOM_INJT_INT,
 *                                      - ADC_STATUS_NORMAL_ABORT,
 *                                      - ADC_STATUS_INJT_ABORT,
 *                                      - ADC_STATUS_SELFTEST_S_COM,
 *                                      - ADC_STATUS_TC_ERR_INT,
 *                                      - ADC_STATUS_INJT_BUSY,
 *                                      - ADC_STATUS_NORMAL_BUSY,
 *                                      - ADC_STATUS_CLK_AUTO_ON,
 *                                      - ADC_STATUS_ANALOG_PWON
 *
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetStatus(const Adc_IdType AdcId, const Adc_StatusType Type)
{
    const Reg_Adc_WType  *AdcRegWPtr;
    Common_FlagStatusType BitStatus = COMMON_RESET;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)Type < ADC_DRV_NUM_STATUS));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (0U != (AdcRegWPtr->ADC_STAT & Adc_StatusTable[Type]))
    {
        BitStatus = COMMON_SET;
    }
    else
    {
        /* Do nothing */
    }

    return BitStatus;
}

/**
 * @brief       ADC Set Interrupt Mask Function
 *
 * @param[in]  AdcId:       Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:        Interrupt Type :
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 *                                      - ADC_INT_ALL
 * @param[in]  Mask:        Mask Type :    COMMON_UNMASK, COMMON_MASK.
 *
 * @return     none.
 *
 * @note       For ADC_SCOM0_INT ~ ADC_SCOM5_INT and ADC_CCOM0_INT ~ ADC_CCOM5_INT, the mask only
 *             takes effect when all groups have completed.
 */
void Adc_SetIntMask(const Adc_IdType AdcId, const Adc_IntType Type, const Common_IntMaskType Mask)
{
    Reg_Adc_WType *AdcRegWPtr;
    uint32         StatusMask;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)Type < ADC_DRV_NUM_INT));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);
    if (COMMON_UNMASK == Mask)
    {
        Adc_IntMaskStatus[AdcId] |= Adc_IntStatusTable[Type];
        AdcRegWPtr->ADC_IE |= Adc_IntMaskTable[Type];
    }
    else
    {
        switch (Type)
        {
            case ADC_SCOM0_INT:
            case ADC_SCOM1_INT:
            case ADC_SCOM2_INT:
            case ADC_SCOM3_INT:
            case ADC_SCOM4_INT:
            case ADC_SCOM5_INT:
                StatusMask = ADC_DRV_SCOM_INT_STATUS & (~Adc_IntStatusTable[Type]);
                if (0U == (Adc_IntMaskStatus[AdcId] & StatusMask))
                {
                    AdcRegWPtr->ADC_IE &= (~Adc_IntMaskTable[Type]);
                }
                else
                {
                    /* Do nothing */
                }
                break;

            case ADC_CCOM0_INT:
            case ADC_CCOM1_INT:
            case ADC_CCOM2_INT:
            case ADC_CCOM3_INT:
            case ADC_CCOM4_INT:
            case ADC_CCOM5_INT:
                StatusMask = ADC_DRV_CCOM_INT_STATUS & (~Adc_IntStatusTable[Type]);
                if (0U == (Adc_IntMaskStatus[AdcId] & StatusMask))
                {
                    AdcRegWPtr->ADC_IE &= (~Adc_IntMaskTable[Type]);
                }
                else
                {
                    /* Do nothing */
                }
                break;

            default:
                AdcRegWPtr->ADC_IE &= (~Adc_IntMaskTable[Type]);
                break;
        }
        Adc_IntMaskStatus[AdcId] = Adc_IntMaskStatus[AdcId] & (~Adc_IntStatusTable[Type]);
    }
}

/**
 * @brief       Adc Clear Interrupt Status Function
 *
 * @param[in]  AdcId:       Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:        Interrupt Type :
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 *                                      - ADC_INT_ALL
 * @return     none.
 *
 */
void Adc_ClearIntStatus(const Adc_IdType AdcId, const Adc_IntType Type)
{
    Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)Type < ADC_DRV_NUM_INT));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);
    AdcRegWPtr->ADC_STAT = Adc_IntStatusTable[Type];
}

/**
 * @brief       ADC Get Interrupt Status Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:     Interrupt Type :
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 *                                      - ADC_INT_ALL
 * @return     status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetIntStatus(const Adc_IdType AdcId, const Adc_IntType Type)
{
    const Reg_Adc_WType  *AdcRegWPtr;
    Common_FlagStatusType BitStatus = COMMON_RESET;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)Type < ADC_DRV_NUM_INT));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (0U != (AdcRegWPtr->ADC_STAT & Adc_IntStatusTable[Type]))
    {
        BitStatus = COMMON_SET;
    }
    else
    {
        /* Do nothing */
    }

    return BitStatus;
}

/**
 * @brief      Install Callback Function
 *
 * @param[in]  AdcId:   Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  Type:    select the interrupt
 *                                      - ADC_FWM0_INT
 *                                      - ADC_FWM1_INT
 *                                      - ADC_FOF0_INT
 *                                      - ADC_FOF1_INT
 *                                      - ADC_AWDG_INT
 *                                      - ADC_NORM_ABORT_INT
 *                                      - ADC_INJT_ABORT_INT
 *                                      - ADC_SELFT_S_COM_INT
 *                                      - ADC_TC_ERR_INT
 *                                      - ADC_SCOM0_INT
 *                                      - ADC_SCOM1_INT
 *                                      - ADC_SCOM2_INT
 *                                      - ADC_SCOM3_INT
 *                                      - ADC_SCOM4_INT
 *                                      - ADC_SCOM5_INT
 *                                      - ADC_SCOM_INJT_INT
 *                                      - ADC_CCOM0_INT
 *                                      - ADC_CCOM1_INT
 *                                      - ADC_CCOM2_INT
 *                                      - ADC_CCOM3_INT
 *                                      - ADC_CCOM4_INT
 *                                      - ADC_CCOM5_INT
 *                                      - ADC_CCOM_INJT_INT
 * @param[in]  CbFun:   Pointer to callback function
 *
 * @return none
 *
 */
void Adc_InstallCallBackFunc(const Adc_IdType AdcId, const Adc_IntType Type,
                             Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT((ADC_INT_ALL > Type));
    COMMON_ASSERT((NULL_PTR != CbFun));

    Adc_IsrCbFunc[AdcId][Type] = CbFun;
}

/**
 * @brief      ADC Get Group Busy Status
 *
 * @param[in]  AdcId: Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GroupId: Select the group ID.
 *
 * @return     Status: COMMON_RESET, COMMON_SET
 *
 */
Common_FlagStatusType Adc_GetGroupStatus(const Adc_IdType AdcId, const Adc_GroupIdType GroupId)
{
    const Reg_Adc_BfType *AdcRegBfPtr;
    Common_FlagStatusType BitStatus;
    uint32                BitValue;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));
    COMMON_ASSERT(((uint32)GroupId <= (uint32)ADC_GROUP_INJT));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);

    if (ADC_GROUP_INJT == GroupId)
    {
        BitValue = AdcRegBfPtr->ADC_CMD_INJT_CFG.GRP_BUSY;
    }
    else if (ADC_GROUP5 == GroupId)
    {
        BitValue = AdcRegBfPtr->ADC_CMD_GROUP5_CFG.GRP_BUSY;
    }
    else
    {
        BitValue = AdcRegBfPtr->ADC_CMD_GROUP_CFG[GroupId].GRP_BUSY;
    }

    if (0U == BitValue)
    {
        BitStatus = COMMON_RESET;
    }
    else
    {
        BitStatus = COMMON_SET;
    }

    return BitStatus;
}

/**
 * @brief       ADC Pre-sampling Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  VRefSel:    Voltage reference selection, ADC_PRE_SMP_VREFL, ADC_PRE_SMP_VREFH.
 * @param[in]  PreConvertSel:  Pre-conversion selection, ADC_NORMAL_CONV, ADC_PRE_SMP_CONV.
 *
 * @return none
 *
 */
void Adc_PreSampleConfig(const Adc_IdType AdcId, const Adc_PreSampVRefType VRefSel,
                         const Adc_PreSampConvType PreConvertSel)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_PRE_SAMP_CFG.PRESEL = (uint32)VRefSel;
    AdcRegBfPtr->ADC_PRE_SAMP_CFG.PRECONV = (uint32)PreConvertSel;
}

/**
 * @brief       ADC Pre-sampling Channel Enable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ChannelId:  Select the ADC channel, ADC_CH0, ...
 *
 * @return none
 *
 */
void Adc_PreSampleEnable(const Adc_IdType AdcId, const Adc_ChannelType ChannelId)
{
    Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (ADC_CH31 < ChannelId)
    {
        AdcRegWPtr->ADC_PRE_SAMP_CH_EN1 |= (1UL << ((uint32)ChannelId & ADC_DRV_MASK_CHANNEL_0_31));
    }
    else
    {
        AdcRegWPtr->ADC_PRE_SAMP_CH_EN0 |= (1UL << ((uint32)ChannelId & ADC_DRV_MASK_CHANNEL_0_31));
    }
}

/**
 * @brief       ADC Pre-sampling Channel Disable Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  ChannelId:  Select the ADC channel, ADC_CH0, ...
 *
 * @return none
 *
 */
void Adc_PreSampleDisable(const Adc_IdType AdcId, const Adc_ChannelType ChannelId)
{
    Reg_Adc_WType *AdcRegWPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (ADC_CH31 < ChannelId)
    {
        AdcRegWPtr->ADC_PRE_SAMP_CH_EN1 &=
            (~(1UL << ((uint32)ChannelId & ADC_DRV_MASK_CHANNEL_0_31)));
    }
    else
    {
        AdcRegWPtr->ADC_PRE_SAMP_CH_EN0 &=
            (~(1UL << ((uint32)ChannelId & ADC_DRV_MASK_CHANNEL_0_31)));
    }
}

/**
 * @brief       ADC Self-test Software Trigger Function by Self-test S Algorithm,
 *              the module will automatically check bandgap / VrefH, bandgap / VrefL,
 *              and VrefH / VrefL supply.
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 *
 * @return none
 *
 */
void Adc_SoftwareTriggerSelfTestS(const Adc_IdType AdcId)
{
    Reg_Adc_BfType *AdcRegBfPtr;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegBfPtr->ADC_SELF_TESTS_CFG.ST_S_TRIG = 1U;
}

/**
 * @brief       ADC Temperature Sensor (TS) Calibration Calculation Parameters Configure Function
 *
 * @param[in]  AdcId:      Select the ADC ID: ADC0_ID, ADC1_ID, ADC2_ID
 * @param[in]  GainValue:  Gain value, CAL_GAIN is 13bit fixed point unsigned value,
 *                         The CAL_GAIN is expressed in the GAIN_INT.GAIN_FRAC binary format.
 *                         The integer part of the CAL_GAIN(GAIN_INT = GCC[12]) contains a
 *                         single binary digit while its fractional part (GAIN_FRAC = GCC[0:11])
 *                         contains 12 bits.  Gain is in[0~1.99975](1+2^(-1)+2^(-2)+...+2^(-12)).
 * @param[in]  OffsetValue:offset value, 12bit signed value(OCC[12] is sign bit, 0 means positive
 *                         1 means negative;and OCC[11:0] is value.
 *
 * @return none
 *
 * @note       1. The temperature sensor calibration calculation parameters are used to calculate
 *             the temperature value from the ADC output. The temperature value is calculated
 *             by the following formula:
 *             TEMP = (ADC_OUT * GainValue) + OffsetValue
 *             2. To make a distinction between Adc_TSCalibrationCalcParamConfig() and
 *             Adc_TSCalibrationParamConfig(), the former is directly used to calculate the
 *             temperature value, while the latter is used for further calculations.
 */
void Adc_TSCalibrationCalcParamConfig(const Adc_IdType AdcId, const uint32 GainValue,
                                      const uint32 OffsetValue)
{
    Reg_Adc_BfType *AdcRegBfPtr;
    Reg_Adc_WType  *AdcRegWPtr;
    boolean         LockStatus;

    COMMON_ASSERT(((uint32)AdcId < ADC_DRV_NUM_INSTANCE));

    AdcRegBfPtr = (Reg_Adc_BfType *)(Adc_RegPtr[AdcId]);
    AdcRegWPtr = (Reg_Adc_WType *)(Adc_RegWPtr[AdcId]);

    if (0U != (uint32)AdcRegBfPtr->ADC_TS_CAL_CALU.TS_CAL_LOCK)
    {
        /*Unlock, more informations refer to RM */
        AdcRegWPtr->ADC_TS_CAL_CALU = ADC_DRV_CAL_UNLOCK_KEY;
        LockStatus = TRUE;
    }
    else
    {
        LockStatus = FALSE;
    }

    AdcRegBfPtr->ADC_TS_CAL_CALU.TS_CAL_OFFSET = OffsetValue;
    AdcRegBfPtr->ADC_TS_CAL_CALU.TS_CAL_GAIN = GainValue;

    if ((boolean)TRUE == LockStatus)
    {
        /*Lock, more informations refer to RM */
        AdcRegWPtr->ADC_TS_CAL_CALU = ADC_DRV_CAL_LOCK_KEY;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Adc_Public_FunctionDefinition */

/** @} end of group ADC */

/** @} end of group Z20K148MS_Peripheral_Driver */
