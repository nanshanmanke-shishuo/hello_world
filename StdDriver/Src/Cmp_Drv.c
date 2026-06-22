/**************************************************************************************************/
/**
 * @file      : Cmp_Drv.c
 * @brief     : CMP module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Cmp_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CMP
 *  @{
 */

/** @defgroup Cmp_Private_MacroDefinition
 *  @{
 */

/** @} end of Cmp_Private_MacroDefinition */

/** @defgroup Cmp_Private_TypeDefinition
 *  @{
 */

/** @} end of group Cmp_Private_TypeDefinition */

/** @defgroup Cmp_Global_VariableDefinition
 *  @{
 */

/** @} end of group Cmp_Global_VariableDefinition */

/** @defgroup Cmp_Private_VariableDefinition
 *  @{
 */
static Reg_Cmp_BfType *const Cmp_RegBfPtr = (Reg_Cmp_BfType *)CMP0_BASE_ADDR;

static Reg_Cmp_WType *const Cmp_RegWPtr = (Reg_Cmp_WType *)CMP0_BASE_ADDR;

static Isr_CbFuncType *Cmp_IsrCbFunc[CMP_INT_ALL] = 
{
    NULL_PTR, NULL_PTR
};

static const uint32 Cmp_InterruptMaskTable[(uint32)CMP_INT_ALL + 0x1U] = 
{
    0x00000001U, /* CMP_INT_RAISE */
    0x00000002U, /* CMP_INT_FALL */
    0x00000003U  /* CMP_INT_ALL */
};
/** @} end of group Cmp_Private_VariableDefinition */

/** @defgroup Cmp_Private_FunctionDeclaration
 *  @{
 */
void Cmp0_DriverIrqHandler(void);
/** @} end of group Cmp_Private_FunctionDeclaration */

/** @defgroup Cmp_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      CMP IRQHandler
 *
 * @param[in]  None
 *
 *
 * @return     None
 *
 */
void Cmp0_DriverIrqHandler(void)
{
    uint32 Status;
    uint32 IntType;

    /* get status */
    Status = Cmp_RegWPtr->CMP_CSR;
    Status &= Cmp_RegWPtr->CMP_IER;
    /* clear int status */
    Cmp_RegWPtr->CMP_CSR = Status;
    (void)Cmp_RegWPtr->CMP_CSR;

    for (IntType = (uint32)CMP_INT_RAISE; IntType < (uint32)CMP_INT_ALL; IntType++)
    {
        if ((Status & ((uint32)0x00000001U << IntType)) != 0U)
        {
            if (Cmp_IsrCbFunc[IntType] != NULL_PTR)
            {
                Cmp_IsrCbFunc[IntType]();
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

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Cmp_Private_FunctionDefinition */

/** @defgroup Cmp_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Initialize CMP
 *
 * @param[in]  ConfigPtr: the configuration parameters.
 *                  if ConfigPtr->Mode == CMP_MODE_WINDOW or CMP_MODE_WINDOW_FILTER,
 *                  Cmp_WindowConfig() need to be called to ConfigPtr window para.
 *                  if ConfigPtr->Mode == CMP_MODE_FILTER or CMP_MODE_WINDOW_FILTER,
 *                  Cmp_FilterConfig() need to be called to ConfigPtr filter para.
 *
 * @return     None
 *
 */
void Cmp_Init(const Cmp_ConfigType *const ConfigPtr)
{
    COMMON_ASSERT(NULL_PTR != ConfigPtr);
    Cmp_RegBfPtr->CMP_CCR0.CMP_SEL = (uint32)(ConfigPtr->Speed);
    if (CMP_SPEED_LOW == ConfigPtr->Speed)
    {
        Cmp_RegBfPtr->CMP_CCR2.LS_HSTCTR = (uint32)(ConfigPtr->Hysteresis.LowSpeedHyst);
        Cmp_RegBfPtr->CMP_CCR2.LS_PSEL = (uint32)(ConfigPtr->PositiveInput);
        Cmp_RegBfPtr->CMP_CCR2.LS_MSEL = (uint32)(ConfigPtr->NegativeInput);
    }
    else
    {
        Cmp_RegBfPtr->CMP_CCR2.HS_HSTCTR = (uint32)(ConfigPtr->Hysteresis.HighSpeedHyst);
        Cmp_RegBfPtr->CMP_CCR2.HS_PSEL = (uint32)(ConfigPtr->PositiveInput);
        Cmp_RegBfPtr->CMP_CCR2.HS_MSEL = (uint32)(ConfigPtr->NegativeInput);
    }

    /* config working mode */
    switch (ConfigPtr->Mode)
    {
        case CMP_MODE_BASIC:
            Cmp_RegBfPtr->CMP_CCR1.WINDOW_EN = (uint32)COMMON_DISABLE;
            Cmp_RegBfPtr->CMP_CCR1.SAMPLE_EN = (uint32)COMMON_DISABLE;
            break;

        case CMP_MODE_WINDOW:
            Cmp_RegBfPtr->CMP_CCR1.WINDOW_EN = (uint32)COMMON_ENABLE;
            Cmp_RegBfPtr->CMP_CCR1.SAMPLE_EN = (uint32)COMMON_DISABLE;
            Cmp_RegBfPtr->CMP_CCR1.FILT_CNT = (uint32)CMP_FILTER_BYPASSED;
            Cmp_RegBfPtr->CMP_CCR1.FILT_PER = 0U;
            break;

        case CMP_MODE_FILTER:
            Cmp_RegBfPtr->CMP_CCR1.WINDOW_EN = (uint32)COMMON_DISABLE;
            Cmp_RegBfPtr->CMP_CCR1.SAMPLE_EN = (uint32)COMMON_DISABLE;
            break;

        case CMP_MODE_SAMPLE:
            Cmp_RegBfPtr->CMP_CCR1.WINDOW_EN = (uint32)COMMON_DISABLE;
            Cmp_RegBfPtr->CMP_CCR1.SAMPLE_EN = (uint32)COMMON_ENABLE;
            Cmp_RegBfPtr->CMP_CCR1.FILT_CNT = (uint32)CMP_FILTER_1_CONSECUTIVE_SAMPLE;
            Cmp_RegBfPtr->CMP_CCR1.FILT_PER = 0U;
            break;

        case CMP_MODE_WINDOW_FILTER:
            Cmp_RegBfPtr->CMP_CCR1.WINDOW_EN = (uint32)COMMON_ENABLE;
            Cmp_RegBfPtr->CMP_CCR1.SAMPLE_EN = (uint32)COMMON_DISABLE;
            break;

        default:
            /* Intentionally Empty */
            break;
    }

    /* default cout after filter */
    Cmp_RegBfPtr->CMP_CCR1.COUT_SEL = 0U;

    Cmp_RegBfPtr->CMP_CCR0.STOP_EN = (uint32)(ConfigPtr->StopReqEn);
    /* select DMA / interrupt request */
    Cmp_RegBfPtr->CMP_CCR1.DMA_EN = (uint32)(ConfigPtr->Request);
    /* invert output or not */
    Cmp_RegBfPtr->CMP_CCR1.COUT_INV = (uint32)(ConfigPtr->InvertEn);
    /* output to pad or not */
    Cmp_RegBfPtr->CMP_CCR1.COUT_PEN = (uint32)(ConfigPtr->OutToPad);
}

/**
 * @brief      select the output
 *
 * @param[in]  Output: select the output position
 *                    - CMP_OUT_FILTER_SAMPLE
 *                    - CMP_OUT_WINDOW
 *
 * @return     None
 *
 */
void Cmp_SelectOutput(const Cmp_OutputSelectionType Output)
{
    Cmp_RegBfPtr->CMP_CCR1.COUT_SEL = (uint32)Output;
}

/**
 * @brief      Config filter parameters
 *
 * @param[in]  Count: the consecutive sample count number that agree the output
 *                  value to be changed. The range is 1 - 7. If it is 0, the
 *                  filter is bypassed.
 * @param[in]  Period: the sampling period in bus clock of the output filter.
 *                     The range is 1-0xff. If it is 0, filter is bypassed
 *
 * @return     None
 *
 */
void Cmp_FilterConfig(const Cmp_FilterSampleCountType Count, const uint8 Period)
{
    Cmp_RegBfPtr->CMP_CCR1.FILT_PER = Period;
    Cmp_RegBfPtr->CMP_CCR1.FILT_CNT = (uint32)Count;
}

/**
 * @brief      Config window mode parameter
 *
 * @param[in]  ClosedLevel: Select the output level when window is closed
 *
 * @return     None
 *
 */
void Cmp_WindowConfig(const Cmp_WinOutputLevelType ClosedLevel)
{
    if (CMP_WIN_OUT_LVL_LAST == ClosedLevel)
    {
        Cmp_RegBfPtr->CMP_CCR1.COUT_OWE = 0U;
    }
    else
    {
        Cmp_RegBfPtr->CMP_CCR1.COUT_OWE = 0x1U;
        Cmp_RegBfPtr->CMP_CCR1.COUT_OW = ((uint32)ClosedLevel) >> 0x1U;
    }
}

/**
 * @brief      Initialize DAC
 *
 * @param[in]  RefVoltage: Select the reference voltage
 *                     - CMP_DAC_VREF_VDDA
 *                     - CMP_DAC_VREF_VREFH
 *
 * @return     None
 *
 */
void Cmp_DacSetRefVoltage(const Cmp_DacRefVoltageType RefVoltage)
{
    Cmp_RegBfPtr->CMP_DCR.VREF_SEL = (uint32)RefVoltage;
}

/**
 * @brief      Control the DAC output.
 *
 * @param[in]  Cmd: COMMON_ENABLE or COMMON_DISABLE
 *
 * @return     None
 *
 * @note       In the DAC enable case, if COMMON_ENABLE is set, the DAC output will be output via
 *             PTD5. In this case, the user should set PTD5 as a DAC output pin and should not
 *             configure it as a GPIO or other PINMUX function. Otherwise, the output level of PTD5
 *             may have an unintended impact on the circuits connected to it.
 */
void Cmp_DacBufferControl(const Common_ControlStateType Cmd)
{
    Cmp_RegBfPtr->CMP_DCR.DAC_BUFF_EN = (uint32)Cmd;
}

/**
 * @brief      Enable DAC
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Cmp_DacEnable(void)
{
    Cmp_RegBfPtr->CMP_DCR.DAC_EN = 0x1U;
}

/**
 * @brief      Disable DAC
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Cmp_DacDisable(void)
{
    Cmp_RegBfPtr->CMP_DCR.DAC_EN = 0U;
}

/**
 * @brief      set DAC output value
 *
 * @param[in]  Data: the data to be converted. The range is 0 - 0xFF.
 *
 * @return     None
 *
 */
void Cmp_DacSetValue(const uint8 Data)
{
    Cmp_RegBfPtr->CMP_DCR.DAC_SEL = Data;
}

/**
 * @brief      Trigger CMP
 *
 * @param[in]  Type: Select CMP Trigger Type
 *                     - CMP_SW_TRIGGER
 *                     - CMP_HW_TRIGGER
 *
 * @return     none
 *
 */
void Cmp_Trigger(const Cmp_TriggerType Type)
{
    if (CMP_SW_TRIGGER == Type)
    {
        Cmp_RegBfPtr->CMP_CCR0.CMP_EN = 0x1U;
        Cmp_RegBfPtr->CMP_CCR0.SOC_TRG_EN = 0U;
    }
    else
    {
        Cmp_RegBfPtr->CMP_CCR0.CMP_EN = 0U;
        Cmp_RegBfPtr->CMP_CCR0.SOC_TRG_EN = 0x1U;
    }
}

/**
 * @brief      Clear CMP trigger
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Cmp_TriggerClear(void)
{
    Cmp_RegBfPtr->CMP_CCR0.CMP_EN = 0U;
    Cmp_RegBfPtr->CMP_CCR0.SOC_TRG_EN = 0U;
}

/**
 * @brief      Get CMP output value
 *
 * @param[in]  none
 *
 * @return     CMP Out Voltage Level
 *             0: - low level
 *             1: - high level
 *
 */
Common_LevelType Cmp_GetOutput(void)
{
    Common_LevelType Ret;
    if ((uint32)Cmp_RegBfPtr->CMP_CSR.COUT == 0x1U)
    {
        Ret = COMMON_LEVEL_HIGH;
    }
    else
    {
        Ret = COMMON_LEVEL_LOW;
    }
    return Ret;
}

/**
 * @brief      Install callback function
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     none
 * @note      CMP_INT_ALL is invalid as input .
 */
void Cmp_InstallCallBackFunc(const Cmp_IntType IntType, Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT(NULL_PTR != CbFun);
    if (IntType < CMP_INT_ALL)
    {
        Cmp_IsrCbFunc[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Mask/Unmask interrupt
 *
 * @param[in]  IntType: select interrupt type
 *                        - CMP_INT_RAISE
 *                        - CMP_INT_FALL
 *                        - CMP_INT_ALL
 * @param[in]  IntMask:
 *                        - COMMON_MASK
 *                        - COMMON_UNMASK
 *
 * @return    None
 *
 */
void Cmp_IntMask(const Cmp_IntType IntType, const Common_IntMaskType IntMask)
{
    if (COMMON_UNMASK == IntMask)
    {
        Cmp_RegWPtr->CMP_IER |= Cmp_InterruptMaskTable[IntType];
    }
    else
    {
        Cmp_RegWPtr->CMP_IER &= ~Cmp_InterruptMaskTable[IntType];
    }
}

/**
 * @brief      Clear interrupt
 *
 * @param[in]  IntType: select interrupt type
 *                        - CMP_INT_RAISE
 *                        - CMP_INT_FALL
 *                        - CMP_INT_ALL
 *
 * @return    None
 */
void Cmp_IntClear(const Cmp_IntType IntType)
{
    Cmp_RegWPtr->CMP_CSR = Cmp_InterruptMaskTable[IntType];
    (void)Cmp_RegWPtr->CMP_CSR;
}

/** @} end of group Cmp_Public_FunctionDefinition */

/** @} end of group CMP */

/** @} end of group Z20K148MS_Peripheral_Driver */
