/**************************************************************************************************/
/**
 * @file      : Gpio_Drv.c
 * @brief     : GPIO module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Gpio_Drv.h"

/** @addtogroup  Z20K148ms_Peripheral_Driver
 *  @{
 */
/** @addtogroup  GPIO
 *  @brief GPIO driver modules
 *  @{
 */

/** @defgroup Gpio_Private_MacroDefinition
 *  @{
 */
#define PORT_REG_WRITE_ACCESS_UNLOCK (0U)
#define PORT_UNLOCK_KEY              (0x5B000000U)
#define PORT_FILTER_CONFIG           (0x1FU)
#define PORT_TOTAL_NUM               (0x5U)
#define PINS_TOTAL_NUM               (0x20U)

/**
 * @brief The pos of slew rate in PCR registers
 */
#define PORT_SLEWRATE_SHIFT_BITS (0x3U)

/**
 * @brief The pos of passive filter in PCR registers
 */
#define PORT_PASSIVEFILTER_SHIFT_BITS (0x4U)

/**
 * @brief The pos of open drain in PCR registers
 */
#define PORT_OPENDRAIN_SHIFT_BITS (0x5U)

/**
 * @brief The pos of pin mux in PCR registers
 */
#define PORT_PINMUX_SHIFT_BITS (0x8U)

/**
 * @brief The pos of pin interrupt in PCR registers
 */
#define PORT_PININT_SHIFT_BITS (0x10U)

/**
 * @brief The pos of filter config in PCR registers
 */
#define PORT_FILTER_SHIFT_BITS (0x18U)

/**
 * @brief The pos of stop mode filter control in PCR registers
 */
#define PORT_STOP_FLTEN_SHIFT_BITS (0x1EU)

/**
 * @brief The pos of filter enable in PCR registers
 */
#define PORT_FILTER_ENABLE_SHIFT_BITS (0x1FU)

/**
 * @brief The mask of interrupt status flag in PCR registers
 */
#define PORT_ISF_MASK (0x00800000U)

/**
 * @brief The mask of pin mux in PCR registers
 */
#define PORT_PINMUX_MASK (0x00000F00U)

/**
 * @brief The mask of pin interrupt in PCR registers
 */
#define PORT_PININT_MASK (0x000F0000U)

/**
 * @brief The mask of pin pull in PCR registers
 */
#define PORT_PULL_MASK (0x00000003U)

/**
 * @brief The mask of pin slew rate in PCR registers
 */
#define PORT_SLEWRATE_MASK (0x00000008U)

/**
 * @brief The mask of pin passive filter in PCR registers
 */
#define PORT_PASSIVEFILTER_MASK (0x00000010U)

/**
 * @brief The mask of pin open drain in PCR registers
 */
#define PORT_OPENDRAIN_MASK (0x00000020U)

/**
 * @brief The mask of lock in PCR registers
 */
#define PORT_LOCK_MASK (0x00008000U)

/**
 * @brief The mask of pin filter in PCR registers
 */
#define PORT_FILTER_MASK (0x1F000000U)

/**
 * @brief The mask of pin filter in PCR registers
 */
#define PORT_STOPFLTEN_MASK (0x40000000U)

/**
 * @brief The mask of pin filter enable in PCR registers
 */
#define PORT_FILTER_ENABLE_MASK (0x80000000U)

/**
 *  @brief Defines PORT init clear target bits mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_TARGETBITS_MASK                                                                 \
    (~(PORT_PULL_MASK | PORT_SLEWRATE_MASK | PORT_OPENDRAIN_MASK | PORT_PASSIVEFILTER_MASK |       \
       PORT_FILTER_MASK | PORT_FILTER_ENABLE_MASK | PORT_STOPFLTEN_MASK | PORT_ISF_MASK))

#define PORT_PCR_ALL_MASK                                                                          \
    (PORT_PULL_MASK | PORT_SLEWRATE_MASK | PORT_OPENDRAIN_MASK | PORT_PASSIVEFILTER_MASK |         \
     PORT_FILTER_MASK | PORT_FILTER_ENABLE_MASK | PORT_STOPFLTEN_MASK | PORT_PINMUX_MASK |         \
     PORT_LOCK_MASK | PORT_PININT_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear pinmux bits mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_PINMUX_MASK (PORT_PINMUX_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear pinint bits mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_PININT_MASK (PORT_PININT_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear pull bits mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_PULL_MASK (PORT_PULL_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear slew rate bit mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_SLEWRATE_MASK (PORT_SLEWRATE_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear passive filter bit mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_PASSIVEFILTER_MASK (PORT_PASSIVEFILTER_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear open drain bit mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_OPENDRAIN_MASK (PORT_OPENDRAIN_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear filter config bits mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_FILTER_MASK (PORT_FILTER_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear stop mode filter config bits mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_STOPFILTER_MASK (PORT_STOPFLTEN_MASK | PORT_ISF_MASK)

/**
 *  @brief Defines PORT clear filter enable bit mask and mask ISF bit in PCR registers
 */
#define PORT_CLEAR_FILTER_ENABLE_MASK (PORT_FILTER_ENABLE_MASK | PORT_ISF_MASK)

#define GPIO_TOTAL_NUM  (0x5U)
#define GPIOA_BASE_ADDR (GPIO_BASE_ADDR + 0x00U)
#define GPIOB_BASE_ADDR (GPIO_BASE_ADDR + 0x40U)
#define GPIOC_BASE_ADDR (GPIO_BASE_ADDR + 0x80U)
#define GPIOD_BASE_ADDR (GPIO_BASE_ADDR + 0xC0U)
#define GPIOE_BASE_ADDR (GPIO_BASE_ADDR + 0x100U)

/** @} end of group Gpio_Private_MacroDefinition */

/** @defgroup Gpio_Private_TypeDefinition
 *  @{
 */

/** @} end of group Gpio_Private_TypeDefinition */

/** @defgroup Gpio_Global_VariableDefinition
 *  @{
 */

/** @} end of group Gpio_Global_VariableDefinition */

/** @defgroup Gpio_Private_VariableDefinition
 *  @{
 */
static Reg_Port_BfType *const Port_RegPtr[PORT_TOTAL_NUM] = 
{
    (Reg_Port_BfType *)PORTA_BASE_ADDR, /*!< Port A base address */
    (Reg_Port_BfType *)PORTB_BASE_ADDR, /*!< Port B base address */
    (Reg_Port_BfType *)PORTC_BASE_ADDR, /*!< Port C base address */
    (Reg_Port_BfType *)PORTD_BASE_ADDR, /*!< Port D base address */
    (Reg_Port_BfType *)PORTE_BASE_ADDR  /*!< Port E base address */
};

static Reg_Port_WType *const Port_RegWPtr[PORT_TOTAL_NUM] = 
{
    (Reg_Port_WType *)PORTA_BASE_ADDR, /*!< Port A base address */
    (Reg_Port_WType *)PORTB_BASE_ADDR, /*!< Port B base address */
    (Reg_Port_WType *)PORTC_BASE_ADDR, /*!< Port C base address */
    (Reg_Port_WType *)PORTD_BASE_ADDR, /*!< Port D base address */
    (Reg_Port_WType *)PORTE_BASE_ADDR  /*!< Port E base address */
};

/** @defgroup GPIO_Private_Variables
 *  @{
 */
/**
 *  @brief GPIOA GPIOB GPIOC GPIOD GPIOE address array
 */
static Reg_Gpio_BfType *const Gpio_RegPtr[GPIO_TOTAL_NUM] = 
{
    (Reg_Gpio_BfType *)GPIOA_BASE_ADDR, /*!< GPIO A base address */
    (Reg_Gpio_BfType *)GPIOB_BASE_ADDR, /*!< GPIO B base address */
    (Reg_Gpio_BfType *)GPIOC_BASE_ADDR, /*!< GPIO C base address */
    (Reg_Gpio_BfType *)GPIOD_BASE_ADDR, /*!< GPIO D base address */
    (Reg_Gpio_BfType *)GPIOE_BASE_ADDR  /*!< GPIO E base address */
};

static Reg_Gpio_WType *const Gpio_RegWPtr[GPIO_TOTAL_NUM] = 
{
    (Reg_Gpio_WType *)GPIOA_BASE_ADDR, /*!< GPIO A base address */
    (Reg_Gpio_WType *)GPIOB_BASE_ADDR, /*!< GPIO B base address */
    (Reg_Gpio_WType *)GPIOC_BASE_ADDR, /*!< GPIO C base address */
    (Reg_Gpio_WType *)GPIOD_BASE_ADDR, /*!< GPIO D base address */
    (Reg_Gpio_WType *)GPIOE_BASE_ADDR  /*!< GPIO E base address */
};
/** @} end of group GPIO_Private_Variables */

/**
 *  @brief PORT ISR callback function pointer array
 */
static Port_CbType *Port_IsrCbFun = NULL_PTR;

/** @} end of group Gpio_Private_VariableDefinition */

/** @defgroup Gpio_Private_FunctionDeclaration
 *  @{
 */
static void          Port_IntHandler(const Port_IdType PortId);
void                 PortA_DriverIrqHandler(void);
void                 PortB_DriverIrqHandler(void);
void                 PortC_DriverIrqHandler(void);
void                 PortD_DriverIrqHandler(void);
void                 PortE_DriverIrqHandler(void);
LOCAL_INLINE boolean Port_UnlockRegAccess(const Port_IdType PortId, const Port_GpioNumType GpioNum);
LOCAL_INLINE void    Port_LockRegAccess(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                                        const boolean SavedUnlockResult);

/** @} end of group Gpio_Private_FunctionDeclaration */

/** @defgroup Gpio_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     This function unlocks PORT PCR registers if write access is not allowed.
 *
 * @param[in]  PortId:        Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                            PORT_D,PORT_E.
 * @param[in]  GpioNum:       Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Port_UnlockRegAccess(const Port_IdType PortId, const Port_GpioNumType GpioNum)
{
    boolean                      Ret = FALSE;
    const Reg_Port_BfType *const PORTx = (Reg_Port_BfType *)(Port_RegPtr[PortId]);
    Reg_Port_WType *const        PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* check if write access of PORT PCR register is locked or not */
    if (PORT_REG_WRITE_ACCESS_UNLOCK != (uint32)PORTx->PORTx_PCR[GpioNum].LK)
    {
        /* unlock write access */
        PORTxw->PORTx_PCR[GpioNum] = PORT_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing. */
    }
    return Ret;
}

/**
 * @brief     This function locks the write access of PORT PCR registers.
 *
 * @param[in]  PortId:        Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                            PORT_D,PORT_E.
 * @param[in]  GpioNum:       Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Port_LockRegAccess(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                                     const boolean SavedUnlockResult)
{
    uint32                RegVal;
    Reg_Port_WType *const PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);
    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        RegVal = PORTxw->PORTx_PCR[GpioNum] & (~PORT_ISF_MASK);
        PORTxw->PORTx_PCR[GpioNum] = (RegVal | PORT_LOCK_MASK);
    }
    else
    {
        /* Do nothing. */
    }
}
/**
 * @brief      PORT interrupt handle.
 *
 * @param[in]  none.
 * @return     none.
 *
 */
static void Port_IntHandler(const Port_IdType PortId)
{
    uint32                 Status;
    uint32                 GpioIdx;
    Port_GpioNumType       GpioNum;
    Reg_Port_BfType *const PORTx = (Reg_Port_BfType *)(Port_RegPtr[PortId]);
    Status = PORTx->PORTx_IRQFLG.ISF;

    for (GpioIdx = (uint32)GPIO_0; GpioIdx <= (uint32)GPIO_31; GpioIdx++)
    {
        GpioNum = (Port_GpioNumType)GpioIdx;

        if ((Status & ((uint32)0x01U << GpioIdx)) != 0U)
        {
            if (Port_IsrCbFun != NULL_PTR)
            {
                Port_IsrCbFun(PortId, GpioNum);
            }
            else
            {
                /* Do nothing.*/
            }
        } 
        else 
        {
            /* Do nothing.*/
        }

        PORTx->PORTx_IRQFLG.ISF = Status & ((uint32)0x01U << GpioIdx);
    }

    Common_Dsb();
}

/**
 * @brief  PORTA interrupt function.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void PortA_DriverIrqHandler(void)
{
    Port_IntHandler(PORT_A);
}

/**
 * @brief  PORTB interrupt function.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void PortB_DriverIrqHandler(void)
{
    Port_IntHandler(PORT_B);
}

/**
 * @brief  PORTC interrupt function.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void PortC_DriverIrqHandler(void)
{
    Port_IntHandler(PORT_C);
}

/**
 * @brief  PORTD interrupt function.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void PortD_DriverIrqHandler(void)
{
    Port_IntHandler(PORT_D);
}

/**
 * @brief  PORTE interrupt function.
 *
 * @param  none.
 *
 * @return none.
 *
 */
void PortE_DriverIrqHandler(void)
{
    Port_IntHandler(PORT_E);
}
/** @} end of group Gpio_Private_FunctionDefinition */

/** @defgroup Gpio_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief       Configure pins with the same global configuration
 * If a pin is locked, global control will not work on it
 *
 * @param[in]  PortId:        Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                            PORT_D,PORT_E.
 * @param[in]   Pins:        Select the GPIO pins.
 * @param[in]  Value:        Set GPIO pin global value.
 *
 * @return none.
 *
 */
void Port_ConfigGlobalPins(const Port_IdType PortId, const uint32 Pins, const uint32 Value)
{
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    PORTxw->PORTx_GLBDAT = (Value & PORT_PCR_ALL_MASK);
    PORTxw->PORTx_GLBCTL = Pins;
}

/**
 * @brief       Initialize seleted pin with the given configuration structure.
 *
 * This function configures the pins with the options provided in the
 * provided structure.
 *
 * @param[in]  PortId:     Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                         PORT_D,PORT_E.
 * @param[in]  GpioNum:     Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  PinConfig:  Pin configuration struct.
 *
 * @return none.
 *
 */
void Port_InitPin(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                  const Port_PinConfigType *const PinConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT((NULL_PTR != PinConfig));
    COMMON_ASSERT((uint32)PinConfig->FilterConfig <= (uint32)PORT_FILTER_CONFIG);
    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);

    RegVal = (PORTxw->PORTx_PCR[GpioNum] & PORT_CLEAR_TARGETBITS_MASK);
    RegVal |= (uint32)(PinConfig->PullConfig);
    RegVal |= ((uint32)(PinConfig->SlewRateConfig) << PORT_SLEWRATE_SHIFT_BITS);
    RegVal |= ((uint32)(PinConfig->PassiveFilterConfig) << PORT_PASSIVEFILTER_SHIFT_BITS);
    RegVal |= ((uint32)(PinConfig->OpenDrainConfig) << PORT_OPENDRAIN_SHIFT_BITS);
    RegVal |= ((uint32)(PinConfig->FilterEnable) << PORT_FILTER_ENABLE_SHIFT_BITS);
    RegVal |= ((uint32)(PinConfig->StopFilterEnable) << PORT_STOP_FLTEN_SHIFT_BITS);
    RegVal |= ((uint32)(PinConfig->FilterConfig) << PORT_FILTER_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin mux function
 *
 * This function configures the pin muxing.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  PinMuxFunc:  Pin mux function.
 *
 * @return none.
 *
 */
void Port_ConfigPinmux(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const Port_PinMuxFuncType PinMuxFunc)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_PINMUX_MASK));
    /* Set pin mux */
    RegVal |= ((uint32)PinMuxFunc << PORT_PINMUX_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin interrupt configuration
 *
 * This function configures the pin interrupt.
 *
 * @param[in]  PortId:     Select the PORT id,such as PORT_A,PORT_B,PORT_C
 *                         PORT_D,PORT_E.
 * @param[in]  GpioNum:     Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  IntConfig:  Pin interrupt configuration.
 *                         - PORT_ISF_DISABLED(0)
 *                         - PORT_ISF_DMA_RISING_EDGE(1)
 *                         - PORT_ISF_DMA_FALLING_EDGE(2)
 *                         - PORT_ISF_DMA_BOTH_EDGE(3)
 *                         - PORT_ISF_INT_LOGIC_0(8)
 *                         - PORT_ISF_INT_RISING_EDGE(9)
 *                         - PORT_ISF_INT_FALLING_EDGE(10)
 *                         - PORT_ISF_INT_BOTH_EDGE(11)
 *                         - PORT_ISF_INT_LOGIC_1(12)
 *
 * @return none.
 *
 */
void Port_ConfigPinInt(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const Port_IntConfigType IntConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_PININT_MASK));
    /* Set pin interrupt */
    RegVal |= ((uint32)IntConfig << PORT_PININT_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin pull configuration.
 *
 * This function configures the pin interrupt.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  PullConfig:  Pin pull configuration, should be
 *                          PORT_PULL_NONE, PORT_PULL_DOWN and PORT_PULL_UP.
 *
 * @return none.
 *
 */
void Port_ConfigPull(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                     const Port_PullConfigType PullConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_PULL_MASK));
    /* Set pin pull */
    RegVal |= (uint32)PullConfig;
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin slew rate configuration.
 *
 * This function configures the pin slew rate.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  SlewRateConfig:  Pin slew rate configuration, should be
 *                          PORT_FAST_RATE and PORT_SLOW_RATE.
 *
 * @return none.
 *
 */
void Port_ConfigSlewRate(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                         const Port_SlewRateType SlewRateConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_SLEWRATE_MASK));
    /* Set pin slew rate */
    RegVal |= ((uint32)SlewRateConfig << PORT_SLEWRATE_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin passive filter configuration.
 *
 * This function configures the pin passive filter.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  PassiveFilterConfig:  Pin passive filter configuration, should be
 *                          DISABLE and ENABLE.
 *
 * @return none.
 *
 */
void Port_ConfigPassiveFilter(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                              const Common_ControlStateType PassiveFilterConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_PASSIVEFILTER_MASK));
    /* Set pin passive filter */
    RegVal |= ((uint32)PassiveFilterConfig << PORT_PASSIVEFILTER_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin open drain configuration.
 *
 * This function configures the pin open drain.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  OpenDrainConfig:  Pin open drain configuration, should be
 *                          DISABLE and ENABLE.
 *
 * @return none.
 *
 */
void Port_ConfigOpenDrain(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                          const Common_ControlStateType OpenDrainConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);
    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_OPENDRAIN_MASK));
    /* Set pin open drain */
    RegVal |= ((uint32)OpenDrainConfig << PORT_OPENDRAIN_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin filter configuration.
 *
 * This function configures the pin filter.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  FilterConfig:  pin filter configuration, the value is 0x0 - 0x1F.
 *
 * @return none.
 *
 */
void Port_ConfigFilter(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const uint8 FilterConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT((uint32)FilterConfig <= (uint32)PORT_FILTER_CONFIG);
    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);
    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_FILTER_MASK));
    RegVal |= ((uint32)FilterConfig << PORT_FILTER_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Configure the pin filter configuration.
 *
 * This function configures the pin filter.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  StopFilterConfig:  port filter in stop mode configuration, DISABLE and ENABLE.
 *
 * @return none.
 *
 */
void Port_ConfigStopFilter(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                           const Common_ControlStateType StopFilterConfig)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_STOPFILTER_MASK));
    RegVal |= ((uint32)StopFilterConfig << PORT_STOP_FLTEN_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Enable/Disable the pin filter .
 *
 * This function enables/disables the pin filter.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  FilterEnable:  pin filter configuration,
                             should be DISABLE or ENABLE.
 *
 * @return none.
 *
 */
void Port_EnableFilter(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const Common_ControlStateType FilterEnable)
{
    uint32          RegVal;
    boolean         GlobalUnlockResult;
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    /* Mask target bits */
    RegVal = (PORTxw->PORTx_PCR[GpioNum] & (~PORT_CLEAR_FILTER_ENABLE_MASK));
    /* Set pin filter enable*/
    RegVal |= ((uint32)FilterEnable << PORT_FILTER_ENABLE_SHIFT_BITS);
    PORTxw->PORTx_PCR[GpioNum] = RegVal;
    /* Lock */
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief       Get pin interrupt status function
 *
 * This function gets the pin interrupt status.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return     Interrupt status of a pin.
 *
 */
Common_FlagStatusType Port_GetIntStatus(const Port_IdType PortId, const Port_GpioNumType GpioNum)
{
    const Reg_Port_BfType *PORTx;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    PORTx = (Reg_Port_BfType *)(Port_RegPtr[PortId]);
    return ((uint32)PORTx->PORTx_PCR[GpioNum].ISF != 0U) ? COMMON_SET : COMMON_RESET;
}

/**
 * @brief       Get all pins interrupt status of a Port.
 *
 * This function gets all pins interrupt status.
 *
 * @param[in]  PortId:     Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                         PORT_D,PORT_E.
 *
 * @return     All Pins interrupt status of a Port.
 *
 */
uint32 Port_GetIntStatusAll(const Port_IdType PortId)
{
    const Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);
    return ((uint32)PORTxw->PORTx_IRQFLG);
}

/**
 * @brief       Clear the pin interrupt status function.
 *
 * This function clears interrupt status of a pin.
 *
 * @param[in]  PortId:     Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]  GpioNum:     Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return     none.
 *
 */
void Port_ClearPinInt(const Port_IdType PortId, const Port_GpioNumType GpioNum)
{
    boolean          GlobalUnlockResult;
    Reg_Port_BfType *PORTx;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    /* Unlock PORT PCR registers */
    GlobalUnlockResult = Port_UnlockRegAccess(PortId, GpioNum);
    PORTx = (Reg_Port_BfType *)(Port_RegPtr[PortId]);
    PORTx->PORTx_PCR[GpioNum].ISF = 0x01U;
    Port_LockRegAccess(PortId, GpioNum, GlobalUnlockResult);
}

/**
 * @brief     Clear  All Pins Interrupt  Status Function
 *
 * @param[in]  PortId:     Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]  clrPins:    Select pins no, a bit is a pin, bit0-gpio0,...
 *
 * @return     none.
 *
 */
void Port_ClearPinsInt(const Port_IdType PortId, const uint32 ClrPins)
{
    Reg_Port_WType *PORTxw;

    COMMON_ASSERT(((uint32)PortId < PORT_TOTAL_NUM));

    PORTxw = (Reg_Port_WType *)(Port_RegWPtr[PortId]);
    PORTxw->PORTx_IRQFLG = ClrPins;
}

/**
 * @brief      Port install call back function
 *
 * @param[in]  cbFun: pointer to callback function.
 *
 * @return none
 *
 */
void Port_InstallCallbackFunc(Port_CbType *const CbFun)
{
    COMMON_ASSERT((NULL_PTR != CbFun));
    Port_IsrCbFun = CbFun;
}

/**
 * @brief       Set the pin direction configuration.
 *
 * This function sets the pin direction.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]     dir:   Select  I/O direction of a pin.
 *                       - 0: corresponding pin is set to input
 *                       - 1: corresponding pin is set to output
 *
 * @return none.
 *
 */
void Gpio_SetPinDir(const Port_IdType Port, const Port_GpioNumType GpioNum, const Gpio_DirType Dir)
{
    Reg_Gpio_WType *GPIOxw;
    uint32          pinDir;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));
    COMMON_ASSERT(((uint32)GpioNum < PINS_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);

    pinDir = GPIOxw->GPIOx_PDDR;
    pinDir &= (uint32)(~((uint32)0x01U << (uint32)GpioNum));
    pinDir |= ((uint32)Dir << (uint32)GpioNum);
    GPIOxw->GPIOx_PDDR = pinDir;
}

/**
 * @brief       Set the direction configuration for all pins.
 *
 * This function sets the pin directions.
 *
 * @param[in]        Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                           PORT_D, PORT_E.
 * @param[in]     DataDir:   Select I/O directions.
 *                           - 0: corresponding pin is set to input
 *                           - 1: corresponding pin is set to output
 *
 * @return none.
 *
 */
void Gpio_SetPinsDir(const Port_IdType Port, const uint32 DataDir)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PDDR = DataDir;
}

/**
 * @brief        Write a pin with a given value.
 *
 * This function writes a pin with a given value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]     Val:   Pin value.
 *                    - 0: corresponding pin is set to LOW
 *                    - 1: corresponding pin is set to HIGH
 *
 * @return none.
 *
 */
void Gpio_WritePinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum,
                         const Gpio_LevelType Val)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);

    if (GPIO_LOW == Val)
    {
        GPIOxw->GPIOx_PCOR = ((uint32)0x01U << (uint32)GpioNum);
    }
    else
    {
        GPIOxw->GPIOx_PSOR = ((uint32)0x01U << (uint32)GpioNum);
    }
}

/**
 * @brief        Write  pins  with the given value.
 *
 * This function writes pins with the given value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]     Val:   Pin value.
 *                    - 0: corresponding pin is set to LOW
 *                    - 1: corresponding pin is set to HIGH
 *
 * @return none.
 *
 */
void Gpio_WritePinsOutput(const Port_IdType Port, const uint32 Val)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PDOR = Val;
}

/**
 * @brief        Write a pin to 'Clear' value.
 *
 * This function writes a pin to 'Clear' value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return none.
 *
 */
void Gpio_ClearPinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PCOR = ((uint32)0x01U << (uint32)GpioNum);
}

/**
 * @brief        Write pins to 'Clear' value
 *
 * This function writes pins to 'Clear' value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]    Pins:   Clean the GPIO pins.
 *
 * @return none.
 *
 */
void Gpio_ClearPinsOutput(const Port_IdType Port, const uint32 Pins)
{
    Reg_Gpio_BfType *GPIOx;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOx = (Reg_Gpio_BfType *)(Gpio_RegPtr[Port]);
    GPIOx->GPIOx_PCOR.PCO = Pins;
}

/**
 * @brief        Write a pin with 'Set' value.
 *
 * This function writes a pin with 'Set' value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return none.
 *
 */
void Gpio_SetPinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PSOR = ((uint32)0x01U << (uint32)GpioNum);
}

/**
 * @brief        Write  pins with 'Set' value.
 *
 * This function writes pins with 'Set' value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]    Pins:   Set the GPIO pins.
 *
 * @return none.
 *
 */
void Gpio_SetPinsOutput(const Port_IdType Port, const uint32 Pins)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PSOR = Pins;
}

/**
 * @brief        Toggle a pin value.
 *
 * This function toggles a pin with 'Set' value.
 *
 * @param[in]      Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]    GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return none.
 *
 */
void Gpio_TogglePinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PTOR = ((uint32)0x01U << (uint32)GpioNum);
}

/**
 * @brief        Toggle pins value.
 *
 * This function toggles pins with 'Set' value.
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]    Pins:   Toggle the GPIO pins.
 *
 * @return none.
 *
 */
void Gpio_TogglePinsOutput(const Port_IdType Port, const uint32 Pins)
{
    Reg_Gpio_WType *GPIOxw;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    GPIOxw->GPIOx_PTOR = Pins;
}

/**
 * @brief        Read a pin value.
 *
 * This function reads a pin value.
 *
 * @param[in]      Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]    GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return       GPIO_HIGH or GPIO_LOW.
 *
 */
Gpio_LevelType Gpio_ReadPinLevel(const Port_IdType Port, const Port_GpioNumType GpioNum)
{
    const Reg_Gpio_WType *GPIOxw;
    uint32                pinLevel;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOxw = (Reg_Gpio_WType *)(Gpio_RegWPtr[Port]);
    pinLevel = GPIOxw->GPIOx_PDIR;
    pinLevel &= (uint32)((uint32)0x01U << (uint32)GpioNum);
    return ((pinLevel != 0U) ? GPIO_HIGH : GPIO_LOW);
}

/**
 * @brief        Read  pins value.
 *
 * This function reads pins value.
 *
 * @param[in]      Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 *
 * @return        Pins value.
 *
 */
uint32 Gpio_ReadPinsLevel(const Port_IdType Port)
{
    const Reg_Gpio_BfType *GPIOx;

    COMMON_ASSERT(((uint32)Port < GPIO_TOTAL_NUM));

    GPIOx = (Reg_Gpio_BfType *)(Gpio_RegPtr[Port]);
    return GPIOx->GPIOx_PDIR.PDI;
}

/** @} end of group Gpio_Public_FunctionDefinition */

/** @} end of group GPIO  */

/** @} end of group Z20K148MS_Peripheral_Driver */
