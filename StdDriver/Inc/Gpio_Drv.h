/**************************************************************************************************/
/**
 * @file      : Gpio_Drv.h
 * @brief     : GPIO module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef GPIO_DRV_H
#define GPIO_DRV_H

#include "Common_Drv.h"
/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup  GPIO
 *  @{
 */

/** @defgroup Gpio_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief PORT ID type definition
 */
typedef enum
{
    PORT_A = 0U, /*!< PORT_A  */
    PORT_B,      /*!< PORT_B  */
    PORT_C,      /*!< PORT_C  */
    PORT_D,      /*!< PORT_D  */
    PORT_E       /*!< PORT_E  */
} Port_IdType;

/**
 *  @brief PORT GPIO Number type definition
 */
typedef enum
{
    GPIO_0 = 0U, /*!< GPIO0 Pin */
    GPIO_1,      /*!< GPIO1 Pin */
    GPIO_2,      /*!< GPIO2 Pin */
    GPIO_3,      /*!< GPIO3 Pin */
    GPIO_4,      /*!< GPIO4 Pin */
    GPIO_5,      /*!< GPIO5 Pin */
    GPIO_6,      /*!< GPIO6 Pin */
    GPIO_7,      /*!< GPIO7 Pin */
    GPIO_8,      /*!< GPIO8 Pin */
    GPIO_9,      /*!< GPIO9 Pin */
    GPIO_10,     /*!< GPIO10 Pin */
    GPIO_11,     /*!< GPIO11 Pin */
    GPIO_12,     /*!< GPIO12 Pin */
    GPIO_13,     /*!< GPIO13 Pin */
    GPIO_14,     /*!< GPIO14 Pin */
    GPIO_15,     /*!< GPIO15 Pin */
    GPIO_16,     /*!< GPIO16 Pin */
    GPIO_17,     /*!< GPIO17 Pin */
    GPIO_18,     /*!< GPIO18 Pin */
    GPIO_19,     /*!< GPIO19 Pin */
    GPIO_20,     /*!< GPIO20 Pin */
    GPIO_21,     /*!< GPIO21 Pin */
    GPIO_22,     /*!< GPIO22 Pin */
    GPIO_23,     /*!< GPIO23 Pin */
    GPIO_24,     /*!< GPIO24 Pin */
    GPIO_25,     /*!< GPIO25 Pin */
    GPIO_26,     /*!< GPIO26 Pin */
    GPIO_27,     /*!< GPIO27 Pin */
    GPIO_28,     /*!< GPIO28 Pin */
    GPIO_29,     /*!< GPIO29 Pin */
    GPIO_30,     /*!< GPIO30 Pin */
    GPIO_31      /*!< GPIO31 Pin */
} Port_GpioNumType;

/**
 *  @brief PORT pull type definition
 */
typedef enum
{
    PORT_PULL_DISABLED = 0U, /*!< PORT pull none */
    PORT_PULL_DOWN = 2U,     /*!< PORT pull down */
    PORT_PULL_UP = 3U        /*!< PORT pull up   */
} Port_PullConfigType;

/**
 *  @brief PORT slew rate type definition
 */
typedef enum
{
    PORT_FAST_RATE = 0U, /*!< PORT fast rate */
    PORT_SLOW_RATE       /*!< PORT slow rate */
} Port_SlewRateType;

/**
 *  @brief PORT interrupt configuration type definition
 */
typedef enum
{
    PORT_ISF_DISABLED = 0U,          /*!< PORT isf disabled          */
    PORT_ISF_DMA_RISING_EDGE = 1U,   /*!< PORT isf dma rising        */
    PORT_ISF_DMA_FALLING_EDGE = 2U,  /*!< PORT isf dma falling       */
    PORT_ISF_DMA_BOTH_EDGE = 3U,     /*!< PORT isf dma both          */
    PORT_ISF_INT_LOGIC_0 = 8U,       /*!< PORT isf interrupt logic 0 */
    PORT_ISF_INT_RISING_EDGE = 9U,   /*!< PORT isf interrupt rising  */
    PORT_ISF_INT_FALLING_EDGE = 10U, /*!< PORT isf interrupt falling */
    PORT_ISF_INT_BOTH_EDGE = 11U,    /*!< PORT isf interrupt both    */
    PORT_ISF_INT_LOGIC_1 = 12U       /*!< PORT isf interrupt logic 1 */
} Port_IntConfigType;

/**
 *  @brief PORT pin configuration struct definition
 */
typedef struct
{
    Port_PullConfigType PullConfig;              /*!< Configure pull type:
                                                      - PORT_PULL_DISABLE(0)
                                                      - PORT_PULL_DOWN(2)
                                                      - PORT_PULL_UP(3)
                                                  */
    Port_SlewRateType SlewRateConfig;            /*!< Configure slew rate type:
                                                     - PORT_FAST_RATE(0)
                                                     - PORT_SLOW_RATE(1)
                                                  */
    Common_ControlStateType PassiveFilterConfig; /*!< Configure the enable of the passive filter,
                                                    - COMMON_DISABLE
                                                    - COMMON_ENABLE
                                                  */
    Common_ControlStateType OpenDrainConfig;     /*!< Configure the enable of the open drain,
                                                      - COMMON_DISABLE
                                                      - COMMON_ENABLE
                                                 */
    Common_ControlStateType FilterEnable;        /*!< Configure the enable of the filter,
                                                     - COMMON_DISABLE
                                                     - COMMON_ENABLE
                                                 */
    Common_ControlStateType StopFilterEnable;    /*!< Configure the enable of the stop mode filter,
                                                 - COMMON_DISABLE
                                                 - COMMON_ENABLE
                                             */
    uint8 FilterConfig;                          /*!< Configure filter:0x0-0x1F */
} Port_PinConfigType;

/**
 *  @brief GPIO data direction type definition
 */
typedef enum
{
    GPIO_INPUT = 0U, /*!< Set GPIO port data direction as input  */
    GPIO_OUTPUT      /*!< Set GPIO port data direction as output */
} Gpio_DirType;

/**
 *  @brief GPIO data Input/Output type definition
 */
typedef enum
{
    GPIO_LOW = 0U, /*!< Input/Output low level(0) */
    GPIO_HIGH      /*!< Input/Output low level(1) */
} Gpio_LevelType;

/** @} end of group Gpio_Public_TypeDefinition */

/** @defgroup Gpio_Public_MacroDefinition
 *  @{
 */

/**
 *  @brief PORT Pinmux function type definition
 */
typedef enum
{
    PINMUX_FUNCTION_0 = 0U, /*!< PORT pin mux function 0 define */
    PINMUX_FUNCTION_1,      /*!< PORT pin mux function 1 define */
    PINMUX_FUNCTION_2,      /*!< PORT pin mux function 2 define */
    PINMUX_FUNCTION_3,      /*!< PORT pin mux function 3 define */
    PINMUX_FUNCTION_4,      /*!< PORT pin mux function 4 define */
    PINMUX_FUNCTION_5,      /*!< PORT pin mux function 5 define */
    PINMUX_FUNCTION_6,      /*!< PORT pin mux function 6 define */
    PINMUX_FUNCTION_7,      /*!< PORT pin mux function 7 define */
    PINMUX_FUNCTION_8,      /*!< PORT pin mux function 8 define */
    PINMUX_FUNCTION_9,      /*!< PORT pin mux function 9 define */
    PINMUX_FUNCTION_10      /*!< PORT pin mux function 10 define */
} Port_PinMuxFuncType;

#if (defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS))
/* PTA0 pinmux function definition */
#define PTA0_ADC0_CH0   (PINMUX_FUNCTION_0)
#define PTA0_CMP0_IN0   (PINMUX_FUNCTION_0)
#define PTA0_GPIO       (PINMUX_FUNCTION_1)
#define PTA0_TIM2_CH7   (PINMUX_FUNCTION_2)
#define PTA0_I2C0_SCL   (PINMUX_FUNCTION_3)
#define PTA0_MCPWM0_CH1 (PINMUX_FUNCTION_4)
#define PTA0_I2C1_SCL   (PINMUX_FUNCTION_5)
#define PTA0_UART0_CTS  (PINMUX_FUNCTION_6)
#define PTA0_TMU_OUT3   (PINMUX_FUNCTION_7)
#define PTA0_SENT0_RX1  (PINMUX_FUNCTION_8)
#define PTA0_UART2_RX   (PINMUX_FUNCTION_9)
#define PTA0_SPI5_SCK   (PINMUX_FUNCTION_10)

/* PTA1 pinmux function definition */
#define PTA1_ADC0_CH1   (PINMUX_FUNCTION_0)
#define PTA1_CMP0_IN1   (PINMUX_FUNCTION_0)
#define PTA1_GPIO       (PINMUX_FUNCTION_1)
#define PTA1_TIM1_CH1   (PINMUX_FUNCTION_2)
#define PTA1_I2C0_SDA   (PINMUX_FUNCTION_3)
#define PTA1_MCPWM0_CH0 (PINMUX_FUNCTION_4)
#define PTA1_I2C1_SDA   (PINMUX_FUNCTION_5)
#define PTA1_UART0_RTS  (PINMUX_FUNCTION_6)
#define PTA1_TMU_OUT0   (PINMUX_FUNCTION_7)
#define PTA1_SENT0_RX0  (PINMUX_FUNCTION_8)
#define PTA1_UART2_TX   (PINMUX_FUNCTION_9)
#define PTA1_SPI5_SIN   (PINMUX_FUNCTION_10)

/* PTA2 pinmux function definition */
#define PTA2_ADC1_CH0    (PINMUX_FUNCTION_0)
#define PTA2_GPIO        (PINMUX_FUNCTION_1)
#define PTA2_TIM3_CH0    (PINMUX_FUNCTION_2)
#define PTA2_I2C0_SDA    (PINMUX_FUNCTION_3)
#define PTA2_EWDT_OUT_b  (PINMUX_FUNCTION_4)
#define PTA2_MCPWM0_FLT2 (PINMUX_FUNCTION_5)
#define PTA2_UART0_RX    (PINMUX_FUNCTION_6)
#define PTA2_SPI1_SCK    (PINMUX_FUNCTION_7)
#define PTA2_TIM0_CH0    (PINMUX_FUNCTION_8)
#define PTA2_I2C3_SDA    (PINMUX_FUNCTION_9)
#define PTA2_CTIM0_CH0   (PINMUX_FUNCTION_10)

/* PTA3 pinmux function definition */
#define PTA3_ADC1_CH1    (PINMUX_FUNCTION_0)
#define PTA3_GPIO        (PINMUX_FUNCTION_1)
#define PTA3_TIM3_CH1    (PINMUX_FUNCTION_2)
#define PTA3_I2C0_SCL    (PINMUX_FUNCTION_3)
#define PTA3_EWDT_IN     (PINMUX_FUNCTION_4)
#define PTA3_MCPWM0_FLT3 (PINMUX_FUNCTION_5)
#define PTA3_UART0_TX    (PINMUX_FUNCTION_6)
#define PTA3_SPI1_SIN    (PINMUX_FUNCTION_7)
#define PTA3_TIM0_CH1    (PINMUX_FUNCTION_8)
#define PTA3_I2C3_SCL    (PINMUX_FUNCTION_9)
#define PTA3_CTIM0_CH1   (PINMUX_FUNCTION_10)

/* PTA4 pinmux function definition */
#define PTA4_GPIO       (PINMUX_FUNCTION_1)
#define PTA4_CAN0_RX    (PINMUX_FUNCTION_3)
#define PTA4_CMP0_OUT   (PINMUX_FUNCTION_4)
#define PTA4_EWDT_OUT_b (PINMUX_FUNCTION_5)
#define PTA4_JTAG_TMS   (PINMUX_FUNCTION_7)
#define PTA4_SWD_DIO    (PINMUX_FUNCTION_7)

/* PTA5 pinmux function definition */
#define PTA5_GPIO    (PINMUX_FUNCTION_1)
#define PTA5_TCLK1   (PINMUX_FUNCTION_3)
#define PTA5_RESET_b (PINMUX_FUNCTION_7)

/* PTA6 pinmux function definition */
#define PTA6_ADC0_CH2   (PINMUX_FUNCTION_0)
#define PTA6_GPIO       (PINMUX_FUNCTION_1)
#define PTA6_TIM0_FLT1  (PINMUX_FUNCTION_2)
#define PTA6_SPI1_PCS1  (PINMUX_FUNCTION_3)
#define PTA6_CAN5_TX    (PINMUX_FUNCTION_5)
#define PTA6_UART1_CTS  (PINMUX_FUNCTION_6)
#define PTA6_UART3_RX   (PINMUX_FUNCTION_7)
#define PTA6_SENT1_RX0  (PINMUX_FUNCTION_8)
#define PTA6_SPI5_SIN   (PINMUX_FUNCTION_9)
#define PTA6_MCPWM1_CH5 (PINMUX_FUNCTION_10)

/* PTA7 pinmux function definition */
#define PTA7_ADC0_CH3   (PINMUX_FUNCTION_0)
#define PTA7_GPIO       (PINMUX_FUNCTION_1)
#define PTA7_TIM0_CH7   (PINMUX_FUNCTION_2)
#define PTA7_SPI0_PCS1  (PINMUX_FUNCTION_3)
#define PTA7_MCPWM0_CH3 (PINMUX_FUNCTION_4)
#define PTA7_CAN5_RX    (PINMUX_FUNCTION_5)
#define PTA7_UART1_RTS  (PINMUX_FUNCTION_6)
#define PTA7_UART3_TX   (PINMUX_FUNCTION_7)
#define PTA7_RTC_CLKIN  (PINMUX_FUNCTION_8)
#define PTA7_SENT1_RX1  (PINMUX_FUNCTION_9)

/* PTA8 pinmux function definition */
#define PTA8_GPIO      (PINMUX_FUNCTION_1)
#define PTA8_UART2_RX  (PINMUX_FUNCTION_2)
#define PTA8_SPI2_SOUT (PINMUX_FUNCTION_3)
#define PTA8_CAN5_RX   (PINMUX_FUNCTION_4)
#define PTA8_I2C2_SDA  (PINMUX_FUNCTION_5)
#define PTA8_SENT1_RX3 (PINMUX_FUNCTION_8)
#define PTA8_CAN1_RX   (PINMUX_FUNCTION_9)

/* PTA9 pinmux function definition */
#define PTA9_GPIO      (PINMUX_FUNCTION_1)
#define PTA9_UART2_TX  (PINMUX_FUNCTION_2)
#define PTA9_SPI2_PCS0 (PINMUX_FUNCTION_3)
#define PTA9_CAN5_TX   (PINMUX_FUNCTION_4)
#define PTA9_I2C2_SCL  (PINMUX_FUNCTION_5)
#define PTA9_SENT1_RX2 (PINMUX_FUNCTION_8)
#define PTA9_CAN1_TX   (PINMUX_FUNCTION_9)

/* PTA10 pinmux function definition */
#define PTA10_XTAL32     (PINMUX_FUNCTION_0)
#define PTA10_GPIO       (PINMUX_FUNCTION_1)
#define PTA10_TIM1_CH4   (PINMUX_FUNCTION_2)
#define PTA10_CAN0_RX    (PINMUX_FUNCTION_3)
#define PTA10_MCPWM0_CH5 (PINMUX_FUNCTION_4)
#define PTA10_UART0_RX   (PINMUX_FUNCTION_5)
#define PTA10_SPI1_SCK   (PINMUX_FUNCTION_6)
#define PTA10_CAN5_RX    (PINMUX_FUNCTION_7)
#define PTA10_UART3_RX   (PINMUX_FUNCTION_8)

/* PTA11 pinmux function definition */
#define PTA11_EXTAL32    (PINMUX_FUNCTION_0)
#define PTA11_GPIO       (PINMUX_FUNCTION_1)
#define PTA11_TIM1_CH5   (PINMUX_FUNCTION_2)
#define PTA11_CAN0_TX    (PINMUX_FUNCTION_3)
#define PTA11_MCPWM0_CH4 (PINMUX_FUNCTION_4)
#define PTA11_UART0_TX   (PINMUX_FUNCTION_5)
#define PTA11_STIM_ALT1  (PINMUX_FUNCTION_6)
#define PTA11_CAN5_TX    (PINMUX_FUNCTION_7)
#define PTA11_UART3_TX   (PINMUX_FUNCTION_8)
#define PTA11_RTC_CLKIN  (PINMUX_FUNCTION_9)

/* PTA12 pinmux function definition */
#define PTA12_GPIO       (PINMUX_FUNCTION_1)
#define PTA12_TIM1_CH6   (PINMUX_FUNCTION_2)
#define PTA12_CAN1_RX    (PINMUX_FUNCTION_3)
#define PTA12_MCPWM0_CH3 (PINMUX_FUNCTION_4)
#define PTA12_UART0_RX   (PINMUX_FUNCTION_5)
#define PTA12_TIM2_CH2   (PINMUX_FUNCTION_6)
#define PTA12_TRACE_D2   (PINMUX_FUNCTION_8)
#define PTA12_TRACE_SWO  (PINMUX_FUNCTION_8)
#define PTA12_CAN2_TX    (PINMUX_FUNCTION_10)

/* PTA13 pinmux function definition */
#define PTA13_GPIO       (PINMUX_FUNCTION_1)
#define PTA13_TIM1_CH7   (PINMUX_FUNCTION_2)
#define PTA13_CAN1_TX    (PINMUX_FUNCTION_3)
#define PTA13_MCPWM0_CH2 (PINMUX_FUNCTION_4)
#define PTA13_UART0_TX   (PINMUX_FUNCTION_5)
#define PTA13_TIM2_CH3   (PINMUX_FUNCTION_6)
#define PTA13_TRACE_D1   (PINMUX_FUNCTION_7)
#define PTA13_SPI1_PCS3  (PINMUX_FUNCTION_8)
#define PTA13_UART0_RX   (PINMUX_FUNCTION_9)
#define PTA13_CAN2_RX    (PINMUX_FUNCTION_10)

/* PTA14 pinmux function definition */
#define PTA14_GPIO      (PINMUX_FUNCTION_1)
#define PTA14_TIM0_FLT0 (PINMUX_FUNCTION_2)
#define PTA14_TIM3_FLT1 (PINMUX_FUNCTION_3)
#define PTA14_EWDT_IN   (PINMUX_FUNCTION_4)
#define PTA14_TIM1_FLT0 (PINMUX_FUNCTION_6)
#define PTA14_CAN3_TX   (PINMUX_FUNCTION_10)

/* PTA15 pinmux function definition */
#define PTA15_ADC1_CH12   (PINMUX_FUNCTION_0)
#define PTA15_GPIO        (PINMUX_FUNCTION_1)
#define PTA15_TIM1_CH2    (PINMUX_FUNCTION_2)
#define PTA15_TIM1_QD_PHB (PINMUX_FUNCTION_3)
#define PTA15_SPI2_PCS0   (PINMUX_FUNCTION_4)
#define PTA15_SPI3_PCS0   (PINMUX_FUNCTION_5)
#define PTA15_I2S0_SCLK   (PINMUX_FUNCTION_7)
#define PTA15_SPI5_PCS0   (PINMUX_FUNCTION_9)

/* PTA16 pinmux function definition */
#define PTA16_ADC1_CH13   (PINMUX_FUNCTION_0)
#define PTA16_GPIO        (PINMUX_FUNCTION_1)
#define PTA16_TIM1_CH3    (PINMUX_FUNCTION_2)
#define PTA16_TIM1_QD_PHA (PINMUX_FUNCTION_3)
#define PTA16_SPI1_PCS1   (PINMUX_FUNCTION_4)
#define PTA16_SPI3_SOUT   (PINMUX_FUNCTION_5)
#define PTA16_I2S0_WS     (PINMUX_FUNCTION_7)
#define PTA16_SPI5_PCS1   (PINMUX_FUNCTION_9)

/* PTA17 pinmux function definition */
#define PTA17_GPIO        (PINMUX_FUNCTION_1)
#define PTA17_TIM0_CH6    (PINMUX_FUNCTION_2)
#define PTA17_TIM3_FLT0   (PINMUX_FUNCTION_3)
#define PTA17_EWDT_OUT_b  (PINMUX_FUNCTION_4)
#define PTA17_MCPWM1_FLT0 (PINMUX_FUNCTION_5)
#define PTA17_I2S1_SD3    (PINMUX_FUNCTION_7)
#define PTA17_CTIM0_CH1   (PINMUX_FUNCTION_8)

/* PTA25 pinmux function definition */
#define PTA25_GPIO     (PINMUX_FUNCTION_1)
#define PTA25_TIM3_CH0 (PINMUX_FUNCTION_5)
#define PTA25_CAN6_RX  (PINMUX_FUNCTION_6)

/* PTA26 pinmux function definition */
#define PTA26_GPIO      (PINMUX_FUNCTION_1)
#define PTA26_SPI1_PCS0 (PINMUX_FUNCTION_3)
#define PTA26_SPI0_PCS0 (PINMUX_FUNCTION_4)

/* PTA27 pinmux function definition */
#define PTA27_GPIO      (PINMUX_FUNCTION_1)
#define PTA27_SPI1_SOUT (PINMUX_FUNCTION_3)
#define PTA27_UART0_TX  (PINMUX_FUNCTION_4)
#define PTA27_CAN0_TX   (PINMUX_FUNCTION_5)

/* PTA28 pinmux function definition */
#define PTA28_GPIO     (PINMUX_FUNCTION_1)
#define PTA28_SPI1_SCK (PINMUX_FUNCTION_3)
#define PTA28_UART0_RX (PINMUX_FUNCTION_4)
#define PTA28_CAN0_RX  (PINMUX_FUNCTION_5)

/* PTA29 pinmux function definition */
#define PTA29_ADC2_CH13 (PINMUX_FUNCTION_0)
#define PTA29_GPIO      (PINMUX_FUNCTION_1)
#define PTA29_CAN6_TX   (PINMUX_FUNCTION_2)
#define PTA29_UART2_TX  (PINMUX_FUNCTION_4)
#define PTA29_SPI1_SIN  (PINMUX_FUNCTION_5)

/* PTA30 pinmux function definition */
#define PTA30_ADC2_CH14 (PINMUX_FUNCTION_0)
#define PTA30_GPIO      (PINMUX_FUNCTION_1)
#define PTA30_CAN6_RX   (PINMUX_FUNCTION_2)
#define PTA30_UART2_RX  (PINMUX_FUNCTION_3)
#define PTA30_SPI0_SOUT (PINMUX_FUNCTION_4)

/* PTA31 pinmux function definition */
#define PTA31_ADC2_CH15 (PINMUX_FUNCTION_0)
#define PTA31_GPIO      (PINMUX_FUNCTION_1)
#define PTA31_SPI0_PCS1 (PINMUX_FUNCTION_4)

/* PTB0 pinmux function definition */
#define PTB0_ADC0_CH4   (PINMUX_FUNCTION_0)
#define PTB0_ADC1_CH14  (PINMUX_FUNCTION_0)
#define PTB0_GPIO       (PINMUX_FUNCTION_1)
#define PTB0_UART0_RX   (PINMUX_FUNCTION_2)
#define PTB0_SPI0_PCS0  (PINMUX_FUNCTION_3)
#define PTB0_STIM_ALT3  (PINMUX_FUNCTION_4)
#define PTB0_CAN0_RX    (PINMUX_FUNCTION_5)
#define PTB0_MCPWM0_CH4 (PINMUX_FUNCTION_6)
#define PTB0_CAN1_RX    (PINMUX_FUNCTION_7)
#define PTB0_RTC_CLKIN  (PINMUX_FUNCTION_8)
#define PTB0_SPI5_SCK   (PINMUX_FUNCTION_9)

/* PTB1 pinmux function definition */
#define PTB1_ADC0_CH5   (PINMUX_FUNCTION_0)
#define PTB1_ADC1_CH15  (PINMUX_FUNCTION_0)
#define PTB1_GPIO       (PINMUX_FUNCTION_1)
#define PTB1_UART0_TX   (PINMUX_FUNCTION_2)
#define PTB1_SPI0_SOUT  (PINMUX_FUNCTION_3)
#define PTB1_TCLK0      (PINMUX_FUNCTION_4)
#define PTB1_CAN0_TX    (PINMUX_FUNCTION_5)
#define PTB1_MCPWM0_CH2 (PINMUX_FUNCTION_6)
#define PTB1_CAN1_TX    (PINMUX_FUNCTION_7)
#define PTB1_TIM2_CH2   (PINMUX_FUNCTION_8)
#define PTB1_SPI5_SOUT  (PINMUX_FUNCTION_9)
#define PTB1_UART3_TX   (PINMUX_FUNCTION_10)

/* PTB2 pinmux function definition */
#define PTB2_ADC0_CH6    (PINMUX_FUNCTION_0)
#define PTB2_GPIO        (PINMUX_FUNCTION_1)
#define PTB2_TIM1_CH0    (PINMUX_FUNCTION_2)
#define PTB2_SPI0_SCK    (PINMUX_FUNCTION_3)
#define PTB2_CAN2_RX     (PINMUX_FUNCTION_4)
#define PTB2_MCPWM1_FLT3 (PINMUX_FUNCTION_5)
#define PTB2_TMU_IN3     (PINMUX_FUNCTION_6)
#define PTB2_MCPWM0_CH5  (PINMUX_FUNCTION_7)
#define PTB2_TIM1_QD_PHB (PINMUX_FUNCTION_8)
#define PTB2_SENT0_RX3   (PINMUX_FUNCTION_9)
#define PTB2_MCPWM2_FLT0 (PINMUX_FUNCTION_10)

/* PTB3 pinmux function definition */
#define PTB3_ADC0_CH7    (PINMUX_FUNCTION_0)
#define PTB3_GPIO        (PINMUX_FUNCTION_1)
#define PTB3_TIM1_CH1    (PINMUX_FUNCTION_2)
#define PTB3_SPI0_SIN    (PINMUX_FUNCTION_3)
#define PTB3_CAN2_TX     (PINMUX_FUNCTION_4)
#define PTB3_MCPWM1_FLT2 (PINMUX_FUNCTION_5)
#define PTB3_TMU_IN2     (PINMUX_FUNCTION_6)
#define PTB3_MCPWM0_CH4  (PINMUX_FUNCTION_7)
#define PTB3_TIM1_QD_PHA (PINMUX_FUNCTION_8)
#define PTB3_SENT0_RX2   (PINMUX_FUNCTION_9)

/* PTB4 pinmux function definition */
#define PTB4_ADC0_CH19  (PINMUX_FUNCTION_0)
#define PTB4_GPIO       (PINMUX_FUNCTION_1)
#define PTB4_TIM0_CH4   (PINMUX_FUNCTION_2)
#define PTB4_SPI0_SOUT  (PINMUX_FUNCTION_3)
#define PTB4_MCPWM1_CH2 (PINMUX_FUNCTION_5)
#define PTB4_TMU_IN1    (PINMUX_FUNCTION_6)
#define PTB4_CLKOUT     (PINMUX_FUNCTION_7)

/* PTB5 pinmux function definition */
#define PTB5_ADC0_CH18  (PINMUX_FUNCTION_0)
#define PTB5_GPIO       (PINMUX_FUNCTION_1)
#define PTB5_TIM0_CH5   (PINMUX_FUNCTION_2)
#define PTB5_SPI0_PCS1  (PINMUX_FUNCTION_3)
#define PTB5_SPI0_PCS0  (PINMUX_FUNCTION_4)
#define PTB5_MCPWM1_CH1 (PINMUX_FUNCTION_5)
#define PTB5_TMU_IN0    (PINMUX_FUNCTION_6)
#define PTB5_EWDT_OUT_b (PINMUX_FUNCTION_7)
#define PTB5_CLKOUT     (PINMUX_FUNCTION_8)
#define PTB5_UART1_RX   (PINMUX_FUNCTION_9)
#define PTB5_CTIM0_CH2  (PINMUX_FUNCTION_10)

/* PTB6 pinmux function definition */
#define PTB6_XTAL     (PINMUX_FUNCTION_0)
#define PTB6_GPIO     (PINMUX_FUNCTION_1)
#define PTB6_I2C0_SDA (PINMUX_FUNCTION_2)
#define PTB6_UART5_RX (PINMUX_FUNCTION_3)

/* PTB7 pinmux function definition */
#define PTB7_EXTAL    (PINMUX_FUNCTION_0)
#define PTB7_GPIO     (PINMUX_FUNCTION_1)
#define PTB7_I2C0_SCL (PINMUX_FUNCTION_2)
#define PTB7_UART5_TX (PINMUX_FUNCTION_3)

/* PTB8 pinmux function definition */
#define PTB8_GPIO        (PINMUX_FUNCTION_1)
#define PTB8_TIM3_CH0    (PINMUX_FUNCTION_2)
#define PTB8_SPI3_SCK    (PINMUX_FUNCTION_5)
#define PTB8_MCPWM2_FLT0 (PINMUX_FUNCTION_6)
#define PTB8_I2S0_SD3    (PINMUX_FUNCTION_7)
#define PTB8_SENT0_RX1   (PINMUX_FUNCTION_8)
#define PTB8_CTIM0_CH2   (PINMUX_FUNCTION_10)

/* PTB9 pinmux function definition */
#define PTB9_GPIO        (PINMUX_FUNCTION_1)
#define PTB9_TIM3_CH1    (PINMUX_FUNCTION_2)
#define PTB9_I2C0_SCL    (PINMUX_FUNCTION_3)
#define PTB9_SPI3_SIN    (PINMUX_FUNCTION_5)
#define PTB9_MCPWM2_FLT1 (PINMUX_FUNCTION_6)
#define PTB9_I2S0_SD2    (PINMUX_FUNCTION_7)
#define PTB9_SENT0_RX0   (PINMUX_FUNCTION_8)
#define PTB9_CTIM0_CH3   (PINMUX_FUNCTION_10)

/* PTB10 pinmux function definition */
#define PTB10_GPIO        (PINMUX_FUNCTION_1)
#define PTB10_TIM3_CH2    (PINMUX_FUNCTION_2)
#define PTB10_I2C0_SDA    (PINMUX_FUNCTION_3)
#define PTB10_CAN6_TX     (PINMUX_FUNCTION_4)
#define PTB10_SPI3_SOUT   (PINMUX_FUNCTION_5)
#define PTB10_MCPWM2_FLT2 (PINMUX_FUNCTION_6)
#define PTB10_I2S0_SD1    (PINMUX_FUNCTION_7)
#define PTB10_SENT1_RX1   (PINMUX_FUNCTION_8)

/* PTB11 pinmux function definition */
#define PTB11_GPIO        (PINMUX_FUNCTION_1)
#define PTB11_TIM3_CH3    (PINMUX_FUNCTION_2)
#define PTB11_SPI4_PCS1   (PINMUX_FUNCTION_3)
#define PTB11_CAN6_RX     (PINMUX_FUNCTION_4)
#define PTB11_SPI3_PCS0   (PINMUX_FUNCTION_5)
#define PTB11_MCPWM2_FLT3 (PINMUX_FUNCTION_6)
#define PTB11_I2S0_SD0    (PINMUX_FUNCTION_7)
#define PTB11_SENT1_RX0   (PINMUX_FUNCTION_8)

/* PTB12 pinmux function definition */
#define PTB12_ADC1_CH7   (PINMUX_FUNCTION_0)
#define PTB12_GPIO       (PINMUX_FUNCTION_1)
#define PTB12_TIM0_CH0   (PINMUX_FUNCTION_2)
#define PTB12_TIM3_FLT1  (PINMUX_FUNCTION_3)
#define PTB12_CAN5_TX    (PINMUX_FUNCTION_4)
#define PTB12_I2C1_SCL   (PINMUX_FUNCTION_5)
#define PTB12_UART5_RX   (PINMUX_FUNCTION_6)
#define PTB12_SPI1_PCS2  (PINMUX_FUNCTION_7)
#define PTB12_SENT0_RX0  (PINMUX_FUNCTION_8)
#define PTB12_MCPWM2_CH4 (PINMUX_FUNCTION_9)

/* PTB13 pinmux function definition */
#define PTB13_ADC1_CH8   (PINMUX_FUNCTION_0)
#define PTB13_ADC0_CH20  (PINMUX_FUNCTION_0)
#define PTB13_GPIO       (PINMUX_FUNCTION_1)
#define PTB13_TIM0_CH1   (PINMUX_FUNCTION_2)
#define PTB13_TIM0_FLT1  (PINMUX_FUNCTION_3)
#define PTB13_CAN1_TX    (PINMUX_FUNCTION_4)
#define PTB13_I2C1_SDA   (PINMUX_FUNCTION_5)
#define PTB13_CAN2_TX    (PINMUX_FUNCTION_6)
#define PTB13_SPI1_PCS3  (PINMUX_FUNCTION_7)
#define PTB13_MCPWM2_CH5 (PINMUX_FUNCTION_9)

/* PTB14 pinmux function definition */
#define PTB14_ADC1_CH9   (PINMUX_FUNCTION_0)
#define PTB14_ADC0_CH21  (PINMUX_FUNCTION_0)
#define PTB14_GPIO       (PINMUX_FUNCTION_1)
#define PTB14_TIM0_CH2   (PINMUX_FUNCTION_2)
#define PTB14_SPI1_SCK   (PINMUX_FUNCTION_3)
#define PTB14_UART5_TX   (PINMUX_FUNCTION_6)
#define PTB14_I2S1_SCLK  (PINMUX_FUNCTION_7)
#define PTB14_MCPWM2_CH2 (PINMUX_FUNCTION_9)

/* PTB15 pinmux function definition */
#define PTB15_ADC1_CH14  (PINMUX_FUNCTION_0)
#define PTB15_GPIO       (PINMUX_FUNCTION_1)
#define PTB15_TIM0_CH3   (PINMUX_FUNCTION_2)
#define PTB15_SPI1_SIN   (PINMUX_FUNCTION_3)
#define PTB15_CAN3_TX    (PINMUX_FUNCTION_4)
#define PTB15_UART5_RX   (PINMUX_FUNCTION_6)
#define PTB15_I2S1_SD0   (PINMUX_FUNCTION_7)
#define PTB15_UART2_RX   (PINMUX_FUNCTION_8)
#define PTB15_MCPWM2_CH3 (PINMUX_FUNCTION_9)

/* PTB16 pinmux function definition */
#define PTB16_ADC1_CH15  (PINMUX_FUNCTION_0)
#define PTB16_GPIO       (PINMUX_FUNCTION_1)
#define PTB16_TIM0_CH4   (PINMUX_FUNCTION_2)
#define PTB16_SPI1_SOUT  (PINMUX_FUNCTION_3)
#define PTB16_CAN3_RX    (PINMUX_FUNCTION_4)
#define PTB16_UART4_TX   (PINMUX_FUNCTION_5)
#define PTB16_I2S1_SD1   (PINMUX_FUNCTION_7)
#define PTB16_UART2_TX   (PINMUX_FUNCTION_8)
#define PTB16_MCPWM2_CH0 (PINMUX_FUNCTION_9)

/* PTB17 pinmux function definition */
#define PTB17_GPIO        (PINMUX_FUNCTION_1)
#define PTB17_TIM0_CH5    (PINMUX_FUNCTION_2)
#define PTB17_SPI1_PCS0   (PINMUX_FUNCTION_3)
#define PTB17_MCPWM1_FLT1 (PINMUX_FUNCTION_4)
#define PTB17_UART4_RX    (PINMUX_FUNCTION_5)
#define PTB17_I2S1_SD2    (PINMUX_FUNCTION_7)
#define PTB17_CTIM0_CH0   (PINMUX_FUNCTION_8)
#define PTB17_MCPWM2_CH1  (PINMUX_FUNCTION_9)

/* PTB18 pinmux function definition */
#define PTB18_ADC0_CH24 (PINMUX_FUNCTION_0)
#define PTB18_GPIO      (PINMUX_FUNCTION_1)
#define PTB18_SPI1_PCS1 (PINMUX_FUNCTION_4)
#define PTB18_SPI3_PCS0 (PINMUX_FUNCTION_5)
#define PTB18_TIM2_FLT1 (PINMUX_FUNCTION_6)

/* PTB20 pinmux function definition */
#define PTB20_ADC0_CH25 (PINMUX_FUNCTION_0)
#define PTB20_GPIO      (PINMUX_FUNCTION_1)
#define PTB20_UART4_TX  (PINMUX_FUNCTION_2)
#define PTB20_SPI3_SOUT (PINMUX_FUNCTION_5)
#define PTB20_TIM2_CH2  (PINMUX_FUNCTION_6)

/* PTB21 pinmux function definition */
#define PTB21_ADC0_CH22 (PINMUX_FUNCTION_0)
#define PTB21_GPIO      (PINMUX_FUNCTION_1)
#define PTB21_UART4_RX  (PINMUX_FUNCTION_2)
#define PTB21_SPI3_SIN  (PINMUX_FUNCTION_5)
#define PTB21_TIM2_CH3  (PINMUX_FUNCTION_6)

/* PTB22 pinmux function definition */
#define PTB22_ADC0_CH23 (PINMUX_FUNCTION_0)
#define PTB22_GPIO      (PINMUX_FUNCTION_1)
#define PTB22_XSPI_CSn2 (PINMUX_FUNCTION_4)
#define PTB22_UART1_TX  (PINMUX_FUNCTION_5)

/* PTB23 pinmux function definition */
#define PTB23_ADC0_CH26 (PINMUX_FUNCTION_0)
#define PTB23_GPIO      (PINMUX_FUNCTION_1)
#define PTB23_UART1_RX  (PINMUX_FUNCTION_3)
#define PTB23_XSPI_RWDS (PINMUX_FUNCTION_4)

/* PTB25 pinmux function definition */
#define PTB25_ADC0_CH27 (PINMUX_FUNCTION_0)
#define PTB25_GPIO      (PINMUX_FUNCTION_1)
#define PTB25_SPI4_PCS1 (PINMUX_FUNCTION_3)
#define PTB25_XSPI_D4   (PINMUX_FUNCTION_4)
#define PTB25_SPI2_PCS0 (PINMUX_FUNCTION_5)

/* PTB27 pinmux function definition */
#define PTB27_ADC0_CH28 (PINMUX_FUNCTION_0)
#define PTB27_GPIO      (PINMUX_FUNCTION_1)
#define PTB27_CAN7_RX   (PINMUX_FUNCTION_3)
#define PTB27_XSPI_D5   (PINMUX_FUNCTION_4)
#define PTB27_SPI2_SOUT (PINMUX_FUNCTION_5)

/* PTB28 pinmux function definition */
#define PTB28_ADC0_CH29 (PINMUX_FUNCTION_0)
#define PTB28_GPIO      (PINMUX_FUNCTION_1)
#define PTB28_CAN7_TX   (PINMUX_FUNCTION_3)
#define PTB28_XSPI_D6   (PINMUX_FUNCTION_4)
#define PTB28_SPI2_SIN  (PINMUX_FUNCTION_5)

/* PTB29 pinmux function definition */
#define PTB29_ADC0_CH30 (PINMUX_FUNCTION_0)
#define PTB29_GPIO      (PINMUX_FUNCTION_1)
#define PTB29_XSPI_D7   (PINMUX_FUNCTION_4)
#define PTB29_SPI2_SCK  (PINMUX_FUNCTION_5)

/* PTC0 pinmux function definition */
#define PTC0_ADC0_CH8    (PINMUX_FUNCTION_0)
#define PTC0_GPIO        (PINMUX_FUNCTION_1)
#define PTC0_TIM0_CH0    (PINMUX_FUNCTION_2)
#define PTC0_SPI2_SIN    (PINMUX_FUNCTION_3)
#define PTC0_CAN4_RX     (PINMUX_FUNCTION_4)
#define PTC0_UART2_RX    (PINMUX_FUNCTION_5)
#define PTC0_TIM1_CH6    (PINMUX_FUNCTION_6)
#define PTC0_MCPWM2_CH0  (PINMUX_FUNCTION_7)
#define PTC0_TIM1_QD_PHB (PINMUX_FUNCTION_8)
#define PTC0_I2S0_SD1    (PINMUX_FUNCTION_9)

/* PTC1 pinmux function definition */
#define PTC1_ADC0_CH9    (PINMUX_FUNCTION_0)
#define PTC1_GPIO        (PINMUX_FUNCTION_1)
#define PTC1_TIM0_CH1    (PINMUX_FUNCTION_2)
#define PTC1_SPI2_SOUT   (PINMUX_FUNCTION_3)
#define PTC1_CAN4_TX     (PINMUX_FUNCTION_4)
#define PTC1_UART2_TX    (PINMUX_FUNCTION_5)
#define PTC1_TIM1_CH7    (PINMUX_FUNCTION_6)
#define PTC1_MCPWM2_CH1  (PINMUX_FUNCTION_7)
#define PTC1_TIM1_QD_PHA (PINMUX_FUNCTION_8)
#define PTC1_I2S0_SD0    (PINMUX_FUNCTION_9)

/* PTC2 pinmux function definition */
#define PTC2_ADC0_CH10  (PINMUX_FUNCTION_0)
#define PTC2_CMP0_IN5   (PINMUX_FUNCTION_0)
#define PTC2_GPIO       (PINMUX_FUNCTION_1)
#define PTC2_TIM0_CH2   (PINMUX_FUNCTION_2)
#define PTC2_CAN0_RX    (PINMUX_FUNCTION_3)
#define PTC2_UART0_RX   (PINMUX_FUNCTION_4)
#define PTC2_SPI1_PCS2  (PINMUX_FUNCTION_5)
#define PTC2_SPI2_PCS1  (PINMUX_FUNCTION_6)
#define PTC2_MCPWM2_CH2 (PINMUX_FUNCTION_9)

/* PTC3 pinmux function definition */
#define PTC3_ADC0_CH11  (PINMUX_FUNCTION_0)
#define PTC3_CMP0_IN4   (PINMUX_FUNCTION_0)
#define PTC3_GPIO       (PINMUX_FUNCTION_1)
#define PTC3_TIM0_CH3   (PINMUX_FUNCTION_2)
#define PTC3_CAN0_TX    (PINMUX_FUNCTION_3)
#define PTC3_UART0_TX   (PINMUX_FUNCTION_4)
#define PTC3_MCPWM1_CH3 (PINMUX_FUNCTION_5)
#define PTC3_SPI1_PCS3  (PINMUX_FUNCTION_6)

/* PTC4 pinmux function definition */
#define PTC4_CMP0_IN2   (PINMUX_FUNCTION_0)
#define PTC4_GPIO       (PINMUX_FUNCTION_1)
#define PTC4_TIM1_CH0   (PINMUX_FUNCTION_2)
#define PTC4_RTC_CLKOUT (PINMUX_FUNCTION_3)
#define PTC4_EWDT_IN    (PINMUX_FUNCTION_5)
#define PTC4_JTAG_TCLK  (PINMUX_FUNCTION_7)
#define PTC4_SWD_CLK    (PINMUX_FUNCTION_7)

/* PTC5 pinmux function definition */
#define PTC5_GPIO       (PINMUX_FUNCTION_1)
#define PTC5_TIM2_CH0   (PINMUX_FUNCTION_2)
#define PTC5_RTC_CLKOUT (PINMUX_FUNCTION_3)
#define PTC5_SPI1_SIN   (PINMUX_FUNCTION_5)
#define PTC5_JTAG_TDI   (PINMUX_FUNCTION_7)
#define PTC5_NMI_b      (PINMUX_FUNCTION_8)

/* PTC6 pinmux function definition */
#define PTC6_ADC1_CH4   (PINMUX_FUNCTION_0)
#define PTC6_GPIO       (PINMUX_FUNCTION_1)
#define PTC6_UART1_RX   (PINMUX_FUNCTION_2)
#define PTC6_CAN1_RX    (PINMUX_FUNCTION_3)
#define PTC6_TIM0_CH2   (PINMUX_FUNCTION_4)
#define PTC6_MCPWM0_CH7 (PINMUX_FUNCTION_5)
#define PTC6_TIM3_CH2   (PINMUX_FUNCTION_6)
#define PTC6_I2C2_SDA   (PINMUX_FUNCTION_7)
#define PTC6_SENT0_RX3  (PINMUX_FUNCTION_8)

/* PTC7 pinmux function definition */
#define PTC7_ADC1_CH5   (PINMUX_FUNCTION_0)
#define PTC7_GPIO       (PINMUX_FUNCTION_1)
#define PTC7_UART1_TX   (PINMUX_FUNCTION_2)
#define PTC7_CAN1_TX    (PINMUX_FUNCTION_3)
#define PTC7_TIM0_CH3   (PINMUX_FUNCTION_4)
#define PTC7_MCPWM0_CH6 (PINMUX_FUNCTION_5)
#define PTC7_TIM3_CH3   (PINMUX_FUNCTION_6)
#define PTC7_I2C2_SCL   (PINMUX_FUNCTION_7)
#define PTC7_SENT0_RX2  (PINMUX_FUNCTION_8)

/* PTC8 pinmux function definition */
#define PTC8_ADC2_CH0   (PINMUX_FUNCTION_0)
#define PTC8_GPIO       (PINMUX_FUNCTION_1)
#define PTC8_UART1_RX   (PINMUX_FUNCTION_2)
#define PTC8_TIM1_FLT0  (PINMUX_FUNCTION_3)
#define PTC8_MCPWM1_CH6 (PINMUX_FUNCTION_4)
#define PTC8_CAN1_RX    (PINMUX_FUNCTION_5)
#define PTC8_UART0_CTS  (PINMUX_FUNCTION_6)
#define PTC8_CAN4_RX    (PINMUX_FUNCTION_7)
#define PTC8_CTIM0_CH2  (PINMUX_FUNCTION_8)
#define PTC8_SPI5_PCS0  (PINMUX_FUNCTION_9)
#define PTC8_SPI0_PCS2  (PINMUX_FUNCTION_10)

/* PTC9 pinmux function definition */
#define PTC9_ADC2_CH1   (PINMUX_FUNCTION_0)
#define PTC9_GPIO       (PINMUX_FUNCTION_1)
#define PTC9_UART1_TX   (PINMUX_FUNCTION_2)
#define PTC9_TIM1_FLT1  (PINMUX_FUNCTION_3)
#define PTC9_MCPWM1_CH7 (PINMUX_FUNCTION_4)
#define PTC9_CAN1_TX    (PINMUX_FUNCTION_5)
#define PTC9_UART0_RTS  (PINMUX_FUNCTION_6)
#define PTC9_CAN4_TX    (PINMUX_FUNCTION_7)
#define PTC9_CTIM0_CH3  (PINMUX_FUNCTION_8)
#define PTC9_SPI5_PCS1  (PINMUX_FUNCTION_9)
#define PTC9_SPI0_PCS3  (PINMUX_FUNCTION_10)

/* PTC10 pinmux function definition */
#define PTC10_GPIO        (PINMUX_FUNCTION_1)
#define PTC10_TIM3_CH4    (PINMUX_FUNCTION_2)
#define PTC10_SPI4_PCS0   (PINMUX_FUNCTION_3)
#define PTC10_MCPWM1_FLT2 (PINMUX_FUNCTION_4)
#define PTC10_CAN7_RX     (PINMUX_FUNCTION_5)
#define PTC10_TMU_IN11    (PINMUX_FUNCTION_6)

/* PTC11 pinmux function definition */
#define PTC11_GPIO        (PINMUX_FUNCTION_1)
#define PTC11_TIM3_CH5    (PINMUX_FUNCTION_2)
#define PTC11_SPI4_SOUT   (PINMUX_FUNCTION_3)
#define PTC11_MCPWM1_FLT3 (PINMUX_FUNCTION_4)
#define PTC11_CAN7_TX     (PINMUX_FUNCTION_5)
#define PTC11_TMU_IN10    (PINMUX_FUNCTION_6)

/* PTC12 pinmux function definition */
#define PTC12_ADC2_CH8    (PINMUX_FUNCTION_0)
#define PTC12_GPIO        (PINMUX_FUNCTION_1)
#define PTC12_TIM3_CH6    (PINMUX_FUNCTION_2)
#define PTC12_TIM2_CH6    (PINMUX_FUNCTION_3)
#define PTC12_UART2_CTS   (PINMUX_FUNCTION_4)
#define PTC12_SPI4_SIN    (PINMUX_FUNCTION_5)
#define PTC12_TIM2_QD_PHB (PINMUX_FUNCTION_8)
#define PTC12_MCPWM2_FLT1 (PINMUX_FUNCTION_9)

/* PTC13 pinmux function definition */
#define PTC13_ADC2_CH9    (PINMUX_FUNCTION_0)
#define PTC13_GPIO        (PINMUX_FUNCTION_1)
#define PTC13_TIM3_CH7    (PINMUX_FUNCTION_2)
#define PTC13_TIM2_CH7    (PINMUX_FUNCTION_3)
#define PTC13_UART2_RTS   (PINMUX_FUNCTION_4)
#define PTC13_SPI4_SCK    (PINMUX_FUNCTION_5)
#define PTC13_TIM2_QD_PHA (PINMUX_FUNCTION_8)
#define PTC13_MCPWM2_FLT2 (PINMUX_FUNCTION_9)

/* PTC14 pinmux function definition */
#define PTC14_ADC0_CH12   (PINMUX_FUNCTION_0)
#define PTC14_ADC2_CH2    (PINMUX_FUNCTION_0)
#define PTC14_GPIO        (PINMUX_FUNCTION_1)
#define PTC14_TIM1_CH2    (PINMUX_FUNCTION_2)
#define PTC14_SPI2_PCS0   (PINMUX_FUNCTION_3)
#define PTC14_UART3_RX    (PINMUX_FUNCTION_4)
#define PTC14_SPI0_PCS0   (PINMUX_FUNCTION_5)
#define PTC14_TMU_IN9     (PINMUX_FUNCTION_6)
#define PTC14_MCPWM1_FLT1 (PINMUX_FUNCTION_7)
#define PTC14_TIM2_CH4    (PINMUX_FUNCTION_8)
#define PTC14_I2S0_SCLK   (PINMUX_FUNCTION_9)

/* PTC15 pinmux function definition */
#define PTC15_ADC0_CH13   (PINMUX_FUNCTION_0)
#define PTC15_ADC2_CH3    (PINMUX_FUNCTION_0)
#define PTC15_GPIO        (PINMUX_FUNCTION_1)
#define PTC15_TIM1_CH3    (PINMUX_FUNCTION_2)
#define PTC15_SPI2_SCK    (PINMUX_FUNCTION_3)
#define PTC15_UART3_TX    (PINMUX_FUNCTION_4)
#define PTC15_SPI0_SOUT   (PINMUX_FUNCTION_5)
#define PTC15_TMU_IN8     (PINMUX_FUNCTION_6)
#define PTC15_MCPWM1_FLT0 (PINMUX_FUNCTION_7)
#define PTC15_I2S0_WS     (PINMUX_FUNCTION_9)

/* PTC16 pinmux function definition */
#define PTC16_ADC0_CH14  (PINMUX_FUNCTION_0)
#define PTC16_GPIO       (PINMUX_FUNCTION_1)
#define PTC16_TIM1_CH4   (PINMUX_FUNCTION_2)
#define PTC16_CAN0_RX    (PINMUX_FUNCTION_3)
#define PTC16_SPI0_SCK   (PINMUX_FUNCTION_4)
#define PTC16_TIM0_CH0   (PINMUX_FUNCTION_5)
#define PTC16_MCPWM0_CH3 (PINMUX_FUNCTION_6)
#define PTC16_MCPWM1_CH7 (PINMUX_FUNCTION_7)
#define PTC16_I2C3_SDA   (PINMUX_FUNCTION_8)
#define PTC16_I2S0_SD3   (PINMUX_FUNCTION_9)

/* PTC17 pinmux function definition */
#define PTC17_ADC0_CH15  (PINMUX_FUNCTION_0)
#define PTC17_GPIO       (PINMUX_FUNCTION_1)
#define PTC17_TIM1_CH5   (PINMUX_FUNCTION_2)
#define PTC17_CAN0_TX    (PINMUX_FUNCTION_3)
#define PTC17_SPI0_SIN   (PINMUX_FUNCTION_4)
#define PTC17_TIM0_CH1   (PINMUX_FUNCTION_5)
#define PTC17_SPI2_SIN   (PINMUX_FUNCTION_6)
#define PTC17_MCPWM1_CH6 (PINMUX_FUNCTION_7)
#define PTC17_I2C3_SCL   (PINMUX_FUNCTION_8)
#define PTC17_I2S0_SD2   (PINMUX_FUNCTION_9)

/* PTC19 pinmux function definition */
#define PTC19_ADC0_CH31 (PINMUX_FUNCTION_0)
#define PTC19_GPIO      (PINMUX_FUNCTION_1)
#define PTC19_CAN7_RX   (PINMUX_FUNCTION_4)
#define PTC19_XSPI_CSn0 (PINMUX_FUNCTION_5)
#define PTC19_SPI2_PCS1 (PINMUX_FUNCTION_6)

/* PTC23 pinmux function definition */
#define PTC23_GPIO     (PINMUX_FUNCTION_1)
#define PTC23_SPI0_SCK (PINMUX_FUNCTION_2)
#define PTC23_XSPI_D3  (PINMUX_FUNCTION_5)

/* PTC27 pinmux function definition */
#define PTC27_GPIO     (PINMUX_FUNCTION_1)
#define PTC27_I2C2_SCL (PINMUX_FUNCTION_3)
#define PTC27_XSPI_D2  (PINMUX_FUNCTION_5)

/* PTC28 pinmux function definition */
#define PTC28_GPIO     (PINMUX_FUNCTION_1)
#define PTC28_I2C2_SDA (PINMUX_FUNCTION_3)
#define PTC28_XSPI_D1  (PINMUX_FUNCTION_5)

/* PTC29 pinmux function definition */
#define PTC29_GPIO     (PINMUX_FUNCTION_1)
#define PTC29_I2C0_SCL (PINMUX_FUNCTION_4)
#define PTC29_XSPI_D0  (PINMUX_FUNCTION_5)

/* PTC30 pinmux function definition */
#define PTC30_GPIO       (PINMUX_FUNCTION_1)
#define PTC30_MCPWM1_CH3 (PINMUX_FUNCTION_4)
#define PTC30_XSPI_CLK   (PINMUX_FUNCTION_5)

/* PTC31 pinmux function definition */
#define PTC31_ADC1_CH17  (PINMUX_FUNCTION_0)
#define PTC31_GPIO       (PINMUX_FUNCTION_1)
#define PTC31_I2C0_SDA   (PINMUX_FUNCTION_4)
#define PTC31_XSPI_CSn3  (PINMUX_FUNCTION_5)
#define PTC31_XSPI_CLK_N (PINMUX_FUNCTION_6)

/* PTD0 pinmux function definition */
#define PTD0_CMP0_IN11   (PINMUX_FUNCTION_0)
#define PTD0_GPIO        (PINMUX_FUNCTION_1)
#define PTD0_TIM0_CH2    (PINMUX_FUNCTION_2)
#define PTD0_SPI1_SCK    (PINMUX_FUNCTION_3)
#define PTD0_TIM2_CH5    (PINMUX_FUNCTION_4)
#define PTD0_MCPWM0_FLT1 (PINMUX_FUNCTION_5)
#define PTD0_TMU_OUT1    (PINMUX_FUNCTION_6)
#define PTD0_SERU_EOUT0  (PINMUX_FUNCTION_7)
#define PTD0_CAN3_RX     (PINMUX_FUNCTION_8)
#define PTD0_CAN0_RX     (PINMUX_FUNCTION_9)

/* PTD1 pinmux function definition */
#define PTD1_CMP0_IN10   (PINMUX_FUNCTION_0)
#define PTD1_GPIO        (PINMUX_FUNCTION_1)
#define PTD1_TIM0_CH3    (PINMUX_FUNCTION_2)
#define PTD1_SPI1_SIN    (PINMUX_FUNCTION_3)
#define PTD1_TIM2_CH1    (PINMUX_FUNCTION_4)
#define PTD1_MCPWM0_FLT0 (PINMUX_FUNCTION_5)
#define PTD1_CAN0_TX     (PINMUX_FUNCTION_6)
#define PTD1_TMU_OUT2    (PINMUX_FUNCTION_7)
#define PTD1_CAN3_TX     (PINMUX_FUNCTION_8)
#define PTD1_CAN1_RX     (PINMUX_FUNCTION_9)

/* PTD2 pinmux function definition */
#define PTD2_ADC1_CH2   (PINMUX_FUNCTION_0)
#define PTD2_GPIO       (PINMUX_FUNCTION_1)
#define PTD2_TIM3_CH4   (PINMUX_FUNCTION_2)
#define PTD2_SPI1_SOUT  (PINMUX_FUNCTION_3)
#define PTD2_CAN5_RX    (PINMUX_FUNCTION_4)
#define PTD2_UART1_RX   (PINMUX_FUNCTION_5)
#define PTD2_TMU_IN5    (PINMUX_FUNCTION_6)
#define PTD2_TIM1_CH4   (PINMUX_FUNCTION_8)
#define PTD2_MCPWM2_CH6 (PINMUX_FUNCTION_9)

/* PTD3 pinmux function definition */
#define PTD3_ADC1_CH3  (PINMUX_FUNCTION_0)
#define PTD3_GPIO      (PINMUX_FUNCTION_1)
#define PTD3_TIM3_CH5  (PINMUX_FUNCTION_2)
#define PTD3_SPI1_PCS0 (PINMUX_FUNCTION_3)
#define PTD3_CAN1_RX   (PINMUX_FUNCTION_4)
#define PTD3_UART1_TX  (PINMUX_FUNCTION_5)
#define PTD3_TMU_IN4   (PINMUX_FUNCTION_6)
#define PTD3_NMI_b     (PINMUX_FUNCTION_7)
#define PTD3_TIM1_CH5  (PINMUX_FUNCTION_8)

/* PTD4 pinmux function definition */
#define PTD4_ADC1_CH6   (PINMUX_FUNCTION_0)
#define PTD4_GPIO       (PINMUX_FUNCTION_1)
#define PTD4_TIM0_CH2   (PINMUX_FUNCTION_2)
#define PTD4_TIM1_CH0   (PINMUX_FUNCTION_3)
#define PTD4_TIM2_FLT1  (PINMUX_FUNCTION_4)
#define PTD4_UART5_TX   (PINMUX_FUNCTION_5)
#define PTD4_CAN2_RX    (PINMUX_FUNCTION_6)
#define PTD4_I2S1_WS    (PINMUX_FUNCTION_7)
#define PTD4_SENT0_RX1  (PINMUX_FUNCTION_8)
#define PTD4_MCPWM2_CH7 (PINMUX_FUNCTION_9)

/* PTD5 pinmux function definition */
#define PTD5_CMP0_DAC_OUT (PINMUX_FUNCTION_0)
#define PTD5_GPIO         (PINMUX_FUNCTION_1)
#define PTD5_TIM2_CH3     (PINMUX_FUNCTION_2)
#define PTD5_STIM_ALT2    (PINMUX_FUNCTION_3)
#define PTD5_TIM2_FLT1    (PINMUX_FUNCTION_4)
#define PTD5_UART2_RX     (PINMUX_FUNCTION_5)
#define PTD5_TMU_IN7      (PINMUX_FUNCTION_6)
#define PTD5_SPI1_SOUT    (PINMUX_FUNCTION_7)
#define PTD5_TIM0_CH7     (PINMUX_FUNCTION_8)
#define PTD5_MCPWM2_CH3   (PINMUX_FUNCTION_9)
#define PTD5_MCPWM0_CH3   (PINMUX_FUNCTION_10)

/* PTD6 pinmux function definition */
#define PTD6_CMP0_IN7   (PINMUX_FUNCTION_0)
#define PTD6_GPIO       (PINMUX_FUNCTION_1)
#define PTD6_UART2_RX   (PINMUX_FUNCTION_2)
#define PTD6_CAN3_RX    (PINMUX_FUNCTION_3)
#define PTD6_RTC_CLKOUT (PINMUX_FUNCTION_4)
#define PTD6_TIM0_CH6   (PINMUX_FUNCTION_5)
#define PTD6_SPI0_PCS2  (PINMUX_FUNCTION_6)
#define PTD6_MCPWM1_CH5 (PINMUX_FUNCTION_7)
#define PTD6_CTIM0_CH0  (PINMUX_FUNCTION_8)

/* PTD7 pinmux function definition */
#define PTD7_CMP0_IN6   (PINMUX_FUNCTION_0)
#define PTD7_GPIO       (PINMUX_FUNCTION_1)
#define PTD7_UART2_TX   (PINMUX_FUNCTION_2)
#define PTD7_CAN3_TX    (PINMUX_FUNCTION_3)
#define PTD7_TIM0_CH7   (PINMUX_FUNCTION_5)
#define PTD7_SPI0_PCS3  (PINMUX_FUNCTION_6)
#define PTD7_MCPWM1_CH4 (PINMUX_FUNCTION_7)
#define PTD7_CTIM0_CH1  (PINMUX_FUNCTION_8)

/* PTD8 pinmux function definition */
#define PTD8_GPIO        (PINMUX_FUNCTION_1)
#define PTD8_CAN6_RX     (PINMUX_FUNCTION_3)
#define PTD8_SPI3_PCS1   (PINMUX_FUNCTION_5)
#define PTD8_TIM1_CH4    (PINMUX_FUNCTION_6)
#define PTD8_TIM1_QD_PHB (PINMUX_FUNCTION_8)
#define PTD8_MCPWM2_FLT3 (PINMUX_FUNCTION_9)
#define PTD8_XSPI_D0     (PINMUX_FUNCTION_10)

/* PTD9 pinmux function definition */
#define PTD9_GPIO        (PINMUX_FUNCTION_1)
#define PTD9_CAN6_TX     (PINMUX_FUNCTION_3)
#define PTD9_I2S0_SD3    (PINMUX_FUNCTION_4)
#define PTD9_SPI3_SCK    (PINMUX_FUNCTION_5)
#define PTD9_TIM1_CH5    (PINMUX_FUNCTION_6)
#define PTD9_TIM1_QD_PHA (PINMUX_FUNCTION_8)
#define PTD9_MCPWM2_CH4  (PINMUX_FUNCTION_9)
#define PTD9_XSPI_D1     (PINMUX_FUNCTION_10)

/* PTD10 pinmux function definition */
#define PTD10_ADC2_CH10  (PINMUX_FUNCTION_0)
#define PTD10_GPIO       (PINMUX_FUNCTION_1)
#define PTD10_TIM2_CH0   (PINMUX_FUNCTION_2)
#define PTD10_I2S0_SD2   (PINMUX_FUNCTION_4)
#define PTD10_SPI3_SIN   (PINMUX_FUNCTION_5)
#define PTD10_CLKOUT     (PINMUX_FUNCTION_6)
#define PTD10_TIM1_CH6   (PINMUX_FUNCTION_8)
#define PTD10_MCPWM2_CH5 (PINMUX_FUNCTION_9)
#define PTD10_XSPI_D2    (PINMUX_FUNCTION_10)

/* PTD11 pinmux function definition */
#define PTD11_CMP0_IN12  (PINMUX_FUNCTION_0)
#define PTD11_GPIO       (PINMUX_FUNCTION_1)
#define PTD11_TIM2_CH1   (PINMUX_FUNCTION_2)
#define PTD11_CAN5_RX    (PINMUX_FUNCTION_3)
#define PTD11_I2S0_SD1   (PINMUX_FUNCTION_4)
#define PTD11_SPI3_SOUT  (PINMUX_FUNCTION_5)
#define PTD11_UART2_CTS  (PINMUX_FUNCTION_6)
#define PTD11_UART2_RX   (PINMUX_FUNCTION_8)
#define PTD11_MCPWM2_CH6 (PINMUX_FUNCTION_9)
#define PTD11_XSPI_D3    (PINMUX_FUNCTION_10)

/* PTD12 pinmux function definition */
#define PTD12_ADC2_CH11  (PINMUX_FUNCTION_0)
#define PTD12_GPIO       (PINMUX_FUNCTION_1)
#define PTD12_TIM2_CH2   (PINMUX_FUNCTION_2)
#define PTD12_CAN5_TX    (PINMUX_FUNCTION_3)
#define PTD12_I2S0_SD0   (PINMUX_FUNCTION_4)
#define PTD12_SPI3_PCS0  (PINMUX_FUNCTION_5)
#define PTD12_UART2_RTS  (PINMUX_FUNCTION_6)
#define PTD12_MCPWM2_CH7 (PINMUX_FUNCTION_9)
#define PTD12_XSPI_CLK   (PINMUX_FUNCTION_10)

/* PTD13 pinmux function definition */
#define PTD13_GPIO        (PINMUX_FUNCTION_1)
#define PTD13_TIM2_CH4    (PINMUX_FUNCTION_2)
#define PTD13_UART1_RX    (PINMUX_FUNCTION_3)
#define PTD13_I2S0_SCLK   (PINMUX_FUNCTION_4)
#define PTD13_SPI3_SCK    (PINMUX_FUNCTION_5)
#define PTD13_RTC_CLKOUT  (PINMUX_FUNCTION_7)
#define PTD13_TIM2_QD_PHB (PINMUX_FUNCTION_8)
#define PTD13_XSPI_CSn3   (PINMUX_FUNCTION_9)

/* PTD14 pinmux function definition */
#define PTD14_GPIO        (PINMUX_FUNCTION_1)
#define PTD14_TIM2_CH5    (PINMUX_FUNCTION_2)
#define PTD14_UART1_TX    (PINMUX_FUNCTION_3)
#define PTD14_I2S0_WS     (PINMUX_FUNCTION_4)
#define PTD14_SPI0_PCS3   (PINMUX_FUNCTION_5)
#define PTD14_CLKOUT      (PINMUX_FUNCTION_7)
#define PTD14_TIM2_QD_PHA (PINMUX_FUNCTION_8)
#define PTD14_XSPI_CSn2   (PINMUX_FUNCTION_9)

/* PTD15 pinmux function definition */
#define PTD15_ADC2_CH4  (PINMUX_FUNCTION_0)
#define PTD15_GPIO      (PINMUX_FUNCTION_1)
#define PTD15_TIM0_CH0  (PINMUX_FUNCTION_2)
#define PTD15_TCLK2     (PINMUX_FUNCTION_3)
#define PTD15_SPI0_SCK  (PINMUX_FUNCTION_4)
#define PTD15_CAN3_RX   (PINMUX_FUNCTION_5)
#define PTD15_TIM2_CH3  (PINMUX_FUNCTION_6)
#define PTD15_TMU_OUT1  (PINMUX_FUNCTION_7)
#define PTD15_SENT1_RX1 (PINMUX_FUNCTION_8)
#define PTD15_UART0_RX  (PINMUX_FUNCTION_9)
#define PTD15_SPI2_SCK  (PINMUX_FUNCTION_10)

/* PTD16 pinmux function definition */
#define PTD16_ADC2_CH5  (PINMUX_FUNCTION_0)
#define PTD16_GPIO      (PINMUX_FUNCTION_1)
#define PTD16_TIM0_CH1  (PINMUX_FUNCTION_2)
#define PTD16_CLKOUT    (PINMUX_FUNCTION_3)
#define PTD16_SPI0_SIN  (PINMUX_FUNCTION_4)
#define PTD16_CAN3_TX   (PINMUX_FUNCTION_5)
#define PTD16_TIM2_CH0  (PINMUX_FUNCTION_6)
#define PTD16_EWDT_IN   (PINMUX_FUNCTION_7)
#define PTD16_SENT1_RX0 (PINMUX_FUNCTION_8)
#define PTD16_UART0_TX  (PINMUX_FUNCTION_9)
#define PTD16_SPI2_SIN  (PINMUX_FUNCTION_10)

/* PTD17 pinmux function definition */
#define PTD17_ADC0_CH17   (PINMUX_FUNCTION_0)
#define PTD17_GPIO        (PINMUX_FUNCTION_1)
#define PTD17_SPI2_SCK    (PINMUX_FUNCTION_2)
#define PTD17_UART2_RX    (PINMUX_FUNCTION_3)
#define PTD17_MCPWM1_FLT2 (PINMUX_FUNCTION_4)
#define PTD17_CAN4_RX     (PINMUX_FUNCTION_5)
#define PTD17_I2C3_SDA    (PINMUX_FUNCTION_7)
#define PTD17_XSPI_CSn1   (PINMUX_FUNCTION_9)

/* PTD18 pinmux function definition */
#define PTD18_ADC1_CH16 (PINMUX_FUNCTION_0)
#define PTD18_GPIO      (PINMUX_FUNCTION_1)
#define PTD18_CAN7_TX   (PINMUX_FUNCTION_4)
#define PTD18_XSPI_CSn1 (PINMUX_FUNCTION_5)

/* PTD22 pinmux function definition */
#define PTD22_ADC1_CH18 (PINMUX_FUNCTION_0)
#define PTD22_GPIO      (PINMUX_FUNCTION_1)
#define PTD22_CAN5_RX   (PINMUX_FUNCTION_4)
#define PTD22_XSPI_RWDS (PINMUX_FUNCTION_5)
#define PTD22_XSPI_CSn3 (PINMUX_FUNCTION_6)

/* PTD23 pinmux function definition */
#define PTD23_ADC1_CH19 (PINMUX_FUNCTION_0)
#define PTD23_GPIO      (PINMUX_FUNCTION_1)
#define PTD23_CAN5_TX   (PINMUX_FUNCTION_4)
#define PTD23_I2C1_SDA  (PINMUX_FUNCTION_5)
#define PTD23_XSPI_D3   (PINMUX_FUNCTION_6)

/* PTD24 pinmux function definition */
#define PTD24_ADC1_CH20 (PINMUX_FUNCTION_0)
#define PTD24_GPIO      (PINMUX_FUNCTION_1)
#define PTD24_I2C1_SCL  (PINMUX_FUNCTION_5)
#define PTD24_XSPI_D2   (PINMUX_FUNCTION_6)

/* PTD27 pinmux function definition */
#define PTD27_ADC1_CH21 (PINMUX_FUNCTION_0)
#define PTD27_GPIO      (PINMUX_FUNCTION_1)
#define PTD27_SPI4_PCS0 (PINMUX_FUNCTION_3)
#define PTD27_CAN3_TX   (PINMUX_FUNCTION_4)
#define PTD27_XSPI_D1   (PINMUX_FUNCTION_6)

/* PTD28 pinmux function definition */
#define PTD28_ADC1_CH22 (PINMUX_FUNCTION_0)
#define PTD28_GPIO      (PINMUX_FUNCTION_1)
#define PTD28_SPI4_SOUT (PINMUX_FUNCTION_3)
#define PTD28_CAN3_RX   (PINMUX_FUNCTION_4)
#define PTD28_XSPI_D0   (PINMUX_FUNCTION_6)

/* PTD29 pinmux function definition */
#define PTD29_ADC1_CH23 (PINMUX_FUNCTION_0)
#define PTD29_GPIO      (PINMUX_FUNCTION_1)
#define PTD29_SPI4_SIN  (PINMUX_FUNCTION_3)
#define PTD29_CAN2_TX   (PINMUX_FUNCTION_4)
#define PTD29_XSPI_CLK  (PINMUX_FUNCTION_6)
#define PTD29_SPI1_PCS2 (PINMUX_FUNCTION_8)

/* PTD30 pinmux function definition */
#define PTD30_ADC1_CH24  (PINMUX_FUNCTION_0)
#define PTD30_GPIO       (PINMUX_FUNCTION_1)
#define PTD30_SPI4_SCK   (PINMUX_FUNCTION_3)
#define PTD30_CAN2_RX    (PINMUX_FUNCTION_4)
#define PTD30_XSPI_CLK_N (PINMUX_FUNCTION_5)
#define PTD30_XSPI_CSn0  (PINMUX_FUNCTION_6)

/* PTE0 pinmux function definition */
#define PTE0_GPIO      (PINMUX_FUNCTION_1)
#define PTE0_SPI0_SCK  (PINMUX_FUNCTION_2)
#define PTE0_TCLK1     (PINMUX_FUNCTION_3)
#define PTE0_UART3_RX  (PINMUX_FUNCTION_4)
#define PTE0_SPI1_SOUT (PINMUX_FUNCTION_5)
#define PTE0_CAN1_RX   (PINMUX_FUNCTION_6)
#define PTE0_JTAG_TDO  (PINMUX_FUNCTION_7)
#define PTE0_TRACE_SWO (PINMUX_FUNCTION_7)
#define PTE0_CAN2_TX   (PINMUX_FUNCTION_9)

/* PTE1 pinmux function definition */
#define PTE1_GPIO      (PINMUX_FUNCTION_1)
#define PTE1_SPI0_SIN  (PINMUX_FUNCTION_2)
#define PTE1_UART3_TX  (PINMUX_FUNCTION_4)
#define PTE1_SPI1_PCS0 (PINMUX_FUNCTION_5)
#define PTE1_TIM1_FLT1 (PINMUX_FUNCTION_6)
#define PTE1_TRACE_D3  (PINMUX_FUNCTION_7)
#define PTE1_CAN2_RX   (PINMUX_FUNCTION_9)
#define PTE1_CAN3_RX   (PINMUX_FUNCTION_10)

/* PTE2 pinmux function definition */
#define PTE2_ADC1_CH10  (PINMUX_FUNCTION_0)
#define PTE2_GPIO       (PINMUX_FUNCTION_1)
#define PTE2_SPI0_SOUT  (PINMUX_FUNCTION_2)
#define PTE2_MCPWM0_CH1 (PINMUX_FUNCTION_3)
#define PTE2_TIM3_CH6   (PINMUX_FUNCTION_4)
#define PTE2_UART4_TX   (PINMUX_FUNCTION_5)
#define PTE2_UART1_CTS  (PINMUX_FUNCTION_6)
#define PTE2_TRACE_D0   (PINMUX_FUNCTION_7)
#define PTE2_TIM2_CH6   (PINMUX_FUNCTION_8)
#define PTE2_UART1_RX   (PINMUX_FUNCTION_9)
#define PTE2_STIM_ALT3  (PINMUX_FUNCTION_10)

/* PTE3 pinmux function definition */
#define PTE3_ADC2_CH7  (PINMUX_FUNCTION_0)
#define PTE3_GPIO      (PINMUX_FUNCTION_1)
#define PTE3_TIM0_FLT0 (PINMUX_FUNCTION_2)
#define PTE3_UART2_RTS (PINMUX_FUNCTION_3)
#define PTE3_TIM2_FLT0 (PINMUX_FUNCTION_4)
#define PTE3_SPI2_SOUT (PINMUX_FUNCTION_5)
#define PTE3_TMU_IN6   (PINMUX_FUNCTION_6)
#define PTE3_CMP0_OUT  (PINMUX_FUNCTION_7)

/* PTE4 pinmux function definition */
#define PTE4_GPIO (PINMUX_FUNCTION_1)

/* PTE6 pinmux function definition */
#define PTE6_ADC1_CH11    (PINMUX_FUNCTION_0)
#define PTE6_GPIO         (PINMUX_FUNCTION_1)
#define PTE6_SPI0_PCS0    (PINMUX_FUNCTION_2)
#define PTE6_MCPWM0_CH0   (PINMUX_FUNCTION_3)
#define PTE6_TIM3_CH7     (PINMUX_FUNCTION_4)
#define PTE6_UART4_RX     (PINMUX_FUNCTION_5)
#define PTE6_UART1_RTS    (PINMUX_FUNCTION_6)
#define PTE6_TRACE_CLKOUT (PINMUX_FUNCTION_7)
#define PTE6_TIM2_CH7     (PINMUX_FUNCTION_8)
#define PTE6_UART1_TX     (PINMUX_FUNCTION_9)
#define PTE6_SPI5_SOUT    (PINMUX_FUNCTION_10)

/* PTE7 pinmux function definition */
#define PTE7_GPIO       (PINMUX_FUNCTION_1)
#define PTE7_TIM0_CH7   (PINMUX_FUNCTION_2)
#define PTE7_TIM0_FLT0  (PINMUX_FUNCTION_3)
#define PTE7_MCPWM1_CH5 (PINMUX_FUNCTION_4)
#define PTE7_TIM3_FLT0  (PINMUX_FUNCTION_5)
#define PTE7_UART5_TX   (PINMUX_FUNCTION_6)
#define PTE7_SENT1_RX1  (PINMUX_FUNCTION_8)
#define PTE7_SPI5_SIN   (PINMUX_FUNCTION_9)

/* PTE8 pinmux function definition */
#define PTE8_CMP0_IN3   (PINMUX_FUNCTION_0)
#define PTE8_GPIO       (PINMUX_FUNCTION_1)
#define PTE8_TIM0_CH6   (PINMUX_FUNCTION_2)
#define PTE8_TIM1_CH6   (PINMUX_FUNCTION_3)
#define PTE8_MCPWM1_CH0 (PINMUX_FUNCTION_4)
#define PTE8_TCLK2      (PINMUX_FUNCTION_5)
#define PTE8_SPI2_SCK   (PINMUX_FUNCTION_6)
#define PTE8_EWDT_IN    (PINMUX_FUNCTION_7)
#define PTE8_UART1_TX   (PINMUX_FUNCTION_9)
#define PTE8_CTIM0_CH3  (PINMUX_FUNCTION_10)

/* PTE9 pinmux function definition */
#define PTE9_ADC2_CH6  (PINMUX_FUNCTION_0)
#define PTE9_GPIO      (PINMUX_FUNCTION_1)
#define PTE9_TIM0_CH7  (PINMUX_FUNCTION_2)
#define PTE9_UART2_CTS (PINMUX_FUNCTION_3)
#define PTE9_TIM2_FLT0 (PINMUX_FUNCTION_4)
#define PTE9_SPI2_PCS1 (PINMUX_FUNCTION_5)
#define PTE9_TIM2_CH2  (PINMUX_FUNCTION_6)
#define PTE9_TMU_OUT4  (PINMUX_FUNCTION_7)

/* PTE11 pinmux function definition */
#define PTE11_GPIO       (PINMUX_FUNCTION_1)
#define PTE11_SPI2_PCS0  (PINMUX_FUNCTION_2)
#define PTE11_TMU_OUT5   (PINMUX_FUNCTION_3)
#define PTE11_TIM2_CH4   (PINMUX_FUNCTION_4)
#define PTE11_MCPWM0_CH5 (PINMUX_FUNCTION_5)
#define PTE11_CAN0_RX    (PINMUX_FUNCTION_6)
#define PTE11_SERU_EOUT1 (PINMUX_FUNCTION_7)
#define PTE11_STIM_ALT1  (PINMUX_FUNCTION_8)
#define PTE11_SPI1_SCK   (PINMUX_FUNCTION_9)
#define PTE11_CAN3_RX    (PINMUX_FUNCTION_10)

/* PTE12 pinmux function definition */
#define PTE12_ADC0_CH16   (PINMUX_FUNCTION_0)
#define PTE12_GPIO        (PINMUX_FUNCTION_1)
#define PTE12_SPI2_SIN    (PINMUX_FUNCTION_2)
#define PTE12_UART2_TX    (PINMUX_FUNCTION_3)
#define PTE12_MCPWM1_FLT3 (PINMUX_FUNCTION_4)
#define PTE12_CAN4_TX     (PINMUX_FUNCTION_5)
#define PTE12_I2C3_SCL    (PINMUX_FUNCTION_7)
#define PTE12_XSPI_CSn0   (PINMUX_FUNCTION_9)

/* PTE13 pinmux function definition */
#define PTE13_CMP0_IN13 (PINMUX_FUNCTION_0)
#define PTE13_GPIO      (PINMUX_FUNCTION_1)
#define PTE13_CLKOUT    (PINMUX_FUNCTION_2)
#define PTE13_SPI2_PCS1 (PINMUX_FUNCTION_3)
#define PTE13_TIM2_FLT0 (PINMUX_FUNCTION_4)
#define PTE13_TIM3_CH1  (PINMUX_FUNCTION_5)
#define PTE13_CAN6_TX   (PINMUX_FUNCTION_6)
#define PTE13_TMU_OUT4  (PINMUX_FUNCTION_7)
#define PTE13_TIM2_CH0  (PINMUX_FUNCTION_8)
#define PTE13_TIM0_CH2  (PINMUX_FUNCTION_9)
#define PTE13_CAN2_RX   (PINMUX_FUNCTION_10)

/* PTE14 pinmux function definition */
#define PTE14_ADC2_CH12 (PINMUX_FUNCTION_0)
#define PTE14_GPIO      (PINMUX_FUNCTION_1)
#define PTE14_TIM0_FLT1 (PINMUX_FUNCTION_2)
#define PTE14_TIM2_FLT1 (PINMUX_FUNCTION_4)
#define PTE14_SPI0_PCS2 (PINMUX_FUNCTION_5)

/* PTE15 pinmux function definition */
#define PTE15_CMP0_IN9    (PINMUX_FUNCTION_0)
#define PTE15_GPIO        (PINMUX_FUNCTION_1)
#define PTE15_UART1_CTS   (PINMUX_FUNCTION_2)
#define PTE15_SPI2_SCK    (PINMUX_FUNCTION_3)
#define PTE15_TIM2_CH6    (PINMUX_FUNCTION_4)
#define PTE15_UART4_RX    (PINMUX_FUNCTION_5)
#define PTE15_CAN4_RX     (PINMUX_FUNCTION_6)
#define PTE15_TMU_OUT6    (PINMUX_FUNCTION_7)
#define PTE15_TIM2_QD_PHB (PINMUX_FUNCTION_8)

/* PTE16 pinmux function definition */
#define PTE16_CMP0_IN8    (PINMUX_FUNCTION_0)
#define PTE16_GPIO        (PINMUX_FUNCTION_1)
#define PTE16_UART1_RTS   (PINMUX_FUNCTION_2)
#define PTE16_SPI2_SIN    (PINMUX_FUNCTION_3)
#define PTE16_TIM2_CH7    (PINMUX_FUNCTION_4)
#define PTE16_UART4_TX    (PINMUX_FUNCTION_5)
#define PTE16_CAN4_TX     (PINMUX_FUNCTION_6)
#define PTE16_TMU_OUT7    (PINMUX_FUNCTION_7)
#define PTE16_TIM2_QD_PHA (PINMUX_FUNCTION_8)

/* PTE19 pinmux function definition */
#define PTE19_ADC1_CH25 (PINMUX_FUNCTION_0)
#define PTE19_GPIO      (PINMUX_FUNCTION_1)
#define PTE19_CAN4_TX   (PINMUX_FUNCTION_3)
#define PTE19_UART5_TX  (PINMUX_FUNCTION_4)
#define PTE19_XSPI_D4   (PINMUX_FUNCTION_5)
#define PTE19_XSPI_CSn1 (PINMUX_FUNCTION_6)
#define PTE19_I2S1_SD0  (PINMUX_FUNCTION_7)

/* PTE20 pinmux function definition */
#define PTE20_ADC1_CH26 (PINMUX_FUNCTION_0)
#define PTE20_GPIO      (PINMUX_FUNCTION_1)
#define PTE20_CAN4_RX   (PINMUX_FUNCTION_3)
#define PTE20_UART5_RX  (PINMUX_FUNCTION_4)
#define PTE20_XSPI_D5   (PINMUX_FUNCTION_5)
#define PTE20_XSPI_CSn2 (PINMUX_FUNCTION_6)
#define PTE20_I2S1_SD1  (PINMUX_FUNCTION_7)

/* PTE21 pinmux function definition */
#define PTE21_ADC1_CH27 (PINMUX_FUNCTION_0)
#define PTE21_GPIO      (PINMUX_FUNCTION_1)
#define PTE21_CAN7_TX   (PINMUX_FUNCTION_3)
#define PTE21_XSPI_D6   (PINMUX_FUNCTION_5)
#define PTE21_XSPI_CSn3 (PINMUX_FUNCTION_6)
#define PTE21_I2S1_SD2  (PINMUX_FUNCTION_7)
#define PTE21_SENT0_RX2 (PINMUX_FUNCTION_8)

/* PTE22 pinmux function definition */
#define PTE22_ADC1_CH28 (PINMUX_FUNCTION_0)
#define PTE22_GPIO      (PINMUX_FUNCTION_1)
#define PTE22_CAN7_RX   (PINMUX_FUNCTION_3)
#define PTE22_XSPI_D7   (PINMUX_FUNCTION_5)
#define PTE22_TIM0_CH7  (PINMUX_FUNCTION_6)
#define PTE22_I2S1_SD3  (PINMUX_FUNCTION_7)
#define PTE22_SENT0_RX3 (PINMUX_FUNCTION_8)

/* PTE23 pinmux function definition */
#define PTE23_ADC1_CH29 (PINMUX_FUNCTION_0)
#define PTE23_GPIO      (PINMUX_FUNCTION_1)
#define PTE23_XSPI_CSn1 (PINMUX_FUNCTION_5)
#define PTE23_TIM0_CH6  (PINMUX_FUNCTION_6)
#define PTE23_I2S1_SCLK (PINMUX_FUNCTION_7)

/* PTE24 pinmux function definition */
#define PTE24_ADC1_CH30 (PINMUX_FUNCTION_0)
#define PTE24_GPIO      (PINMUX_FUNCTION_1)
#define PTE24_CAN2_TX   (PINMUX_FUNCTION_3)
#define PTE24_UART3_TX  (PINMUX_FUNCTION_4)
#define PTE24_TIM0_CH5  (PINMUX_FUNCTION_6)
#define PTE24_I2S1_WS   (PINMUX_FUNCTION_7)
#define PTE24_SENT1_RX2 (PINMUX_FUNCTION_8)

/* PTE25 pinmux function definition */
#define PTE25_ADC1_CH31 (PINMUX_FUNCTION_0)
#define PTE25_GPIO      (PINMUX_FUNCTION_1)
#define PTE25_CAN2_RX   (PINMUX_FUNCTION_3)
#define PTE25_UART3_RX  (PINMUX_FUNCTION_4)
#define PTE25_TIM0_CH4  (PINMUX_FUNCTION_6)
#define PTE25_SENT1_RX3 (PINMUX_FUNCTION_8)

#elif (defined(DEV_Z20K148MB) || defined(DEV_Z20K146MB))
/* PTA0 pinmux function definition */
#define PTA0_ADC0_CH0    (PINMUX_FUNCTION_0)
#define PTA0_GPIO        (PINMUX_FUNCTION_1)
#define PTA0_TIM2_CH7    (PINMUX_FUNCTION_2)
#define PTA0_I2C0_SCL    (PINMUX_FUNCTION_3)
#define PTA0_UART0_CTS   (PINMUX_FUNCTION_6)
#define PTA0_TMU_OUT3    (PINMUX_FUNCTION_7)

/* PTA1 pinmux function definition */
#define PTA1_ADC0_CH1    (PINMUX_FUNCTION_0)
#define PTA1_GPIO        (PINMUX_FUNCTION_1)
#define PTA1_TIM1_CH1    (PINMUX_FUNCTION_2)
#define PTA1_I2C0_SDA    (PINMUX_FUNCTION_3)
#define PTA1_UART0_RTS   (PINMUX_FUNCTION_6)
#define PTA1_TMU_OUT0    (PINMUX_FUNCTION_7)

/* PTA2 pinmux function definition */
#define PTA2_GPIO        (PINMUX_FUNCTION_1)
#define PTA2_I2C0_SDA    (PINMUX_FUNCTION_3)
#define PTA2_UART0_RX    (PINMUX_FUNCTION_6)
#define PTA2_SPI1_SCK    (PINMUX_FUNCTION_7)
#define PTA2_TIM0_CH0    (PINMUX_FUNCTION_8)
#define PTA2_CTIM0_CH0   (PINMUX_FUNCTION_10)

/* PTA3 pinmux function definition */
#define PTA3_GPIO        (PINMUX_FUNCTION_1)
#define PTA3_I2C0_SCL    (PINMUX_FUNCTION_3)
#define PTA3_UART0_TX    (PINMUX_FUNCTION_6)
#define PTA3_SPI1_SIN    (PINMUX_FUNCTION_7)
#define PTA3_TIM0_CH1    (PINMUX_FUNCTION_8)
#define PTA3_CTIM0_CH1   (PINMUX_FUNCTION_10)

/* PTA4 pinmux function definition */
#define PTA4_GPIO        (PINMUX_FUNCTION_1)
#define PTA4_CAN0_RX     (PINMUX_FUNCTION_3)
#define PTA4_JTAG_TMS    (PINMUX_FUNCTION_7)
#define PTA4_SWD_DIO     (PINMUX_FUNCTION_7)

/* PTA5 pinmux function definition */
#define PTA5_GPIO        (PINMUX_FUNCTION_1)
#define PTA5_TCLK1       (PINMUX_FUNCTION_3)
#define PTA5_RESET_b     (PINMUX_FUNCTION_7)

/* PTA6 pinmux function definition */
#define PTA6_ADC0_CH2    (PINMUX_FUNCTION_0)
#define PTA6_GPIO        (PINMUX_FUNCTION_1)
#define PTA6_TIM0_FLT1   (PINMUX_FUNCTION_2)
#define PTA6_SPI1_PCS1   (PINMUX_FUNCTION_3)
#define PTA6_UART1_CTS   (PINMUX_FUNCTION_6)

/* PTA7 pinmux function definition */
#define PTA7_ADC0_CH3    (PINMUX_FUNCTION_0)
#define PTA7_GPIO        (PINMUX_FUNCTION_1)
#define PTA7_TIM0_CH7    (PINMUX_FUNCTION_2)
#define PTA7_SPI0_PCS1   (PINMUX_FUNCTION_3)
#define PTA7_UART1_RTS   (PINMUX_FUNCTION_6)
#define PTA7_RTC_CLKIN   (PINMUX_FUNCTION_8)

/* PTA8 pinmux function definition */
#define PTA8_GPIO        (PINMUX_FUNCTION_1)
#define PTA8_CAN1_RX     (PINMUX_FUNCTION_9)

/* PTA9 pinmux function definition */
#define PTA9_GPIO        (PINMUX_FUNCTION_1)
#define PTA9_CAN1_TX     (PINMUX_FUNCTION_9)

/* PTA10 pinmux function definition */
#define PTA10_GPIO       (PINMUX_FUNCTION_1)
#define PTA10_TIM1_CH4   (PINMUX_FUNCTION_2)
#define PTA10_CAN0_RX    (PINMUX_FUNCTION_3)
#define PTA10_UART0_RX   (PINMUX_FUNCTION_5)
#define PTA10_SPI1_SCK   (PINMUX_FUNCTION_6)

/* PTA11 pinmux function definition */
#define PTA11_GPIO       (PINMUX_FUNCTION_1)
#define PTA11_TIM1_CH5   (PINMUX_FUNCTION_2)
#define PTA11_CAN0_TX    (PINMUX_FUNCTION_3)
#define PTA11_UART0_TX   (PINMUX_FUNCTION_5)
#define PTA11_STIM_ALT1  (PINMUX_FUNCTION_6)
#define PTA11_RTC_CLKIN  (PINMUX_FUNCTION_9)

/* PTA12 pinmux function definition */
#define PTA12_GPIO       (PINMUX_FUNCTION_1)
#define PTA12_TIM1_CH6   (PINMUX_FUNCTION_2)
#define PTA12_CAN1_RX    (PINMUX_FUNCTION_3)
#define PTA12_UART0_RX   (PINMUX_FUNCTION_5)
#define PTA12_TIM2_CH2   (PINMUX_FUNCTION_6)
#define PTA12_TRACE_D2   (PINMUX_FUNCTION_8)
#define PTA12_TRACE_SWO  (PINMUX_FUNCTION_8)

/* PTA13 pinmux function definition */
#define PTA13_GPIO       (PINMUX_FUNCTION_1)
#define PTA13_TIM1_CH7   (PINMUX_FUNCTION_2)
#define PTA13_CAN1_TX    (PINMUX_FUNCTION_3)
#define PTA13_UART0_TX   (PINMUX_FUNCTION_5)
#define PTA13_TIM2_CH3   (PINMUX_FUNCTION_6)
#define PTA13_TRACE_D1   (PINMUX_FUNCTION_7)
#define PTA13_SPI1_PCS3  (PINMUX_FUNCTION_8)
#define PTA13_UART0_RX   (PINMUX_FUNCTION_9)

/* PTA14 pinmux function definition */
#define PTA14_GPIO       (PINMUX_FUNCTION_1)
#define PTA14_TIM0_FLT0  (PINMUX_FUNCTION_2)
#define PTA14_TIM1_FLT0  (PINMUX_FUNCTION_6)

/* PTA15 pinmux function definition */
#define PTA15_GPIO       (PINMUX_FUNCTION_1)
#define PTA15_TIM1_CH2   (PINMUX_FUNCTION_2)
#define PTA15_TIM1_QD_PHB (PINMUX_FUNCTION_3)

/* PTA16 pinmux function definition */
#define PTA16_GPIO       (PINMUX_FUNCTION_1)
#define PTA16_TIM1_CH3   (PINMUX_FUNCTION_2)
#define PTA16_TIM1_QD_PHA (PINMUX_FUNCTION_3)
#define PTA16_SPI1_PCS1  (PINMUX_FUNCTION_4)

/* PTA17 pinmux function definition */
#define PTA17_GPIO       (PINMUX_FUNCTION_1)
#define PTA17_TIM0_CH6   (PINMUX_FUNCTION_2)
#define PTA17_CTIM0_CH1  (PINMUX_FUNCTION_8)

/* PTB0 pinmux function definition */
#define PTB0_ADC0_CH4    (PINMUX_FUNCTION_0)
#define PTB0_GPIO        (PINMUX_FUNCTION_1)
#define PTB0_UART0_RX    (PINMUX_FUNCTION_2)
#define PTB0_SPI0_PCS0   (PINMUX_FUNCTION_3)
#define PTB0_STIM_ALT3   (PINMUX_FUNCTION_4)
#define PTB0_CAN0_RX     (PINMUX_FUNCTION_5)
#define PTB0_CAN1_RX     (PINMUX_FUNCTION_7)
#define PTB0_RTC_CLKIN   (PINMUX_FUNCTION_8)

/* PTB1 pinmux function definition */
#define PTB1_ADC0_CH5    (PINMUX_FUNCTION_0)
#define PTB1_GPIO        (PINMUX_FUNCTION_1)
#define PTB1_UART0_TX    (PINMUX_FUNCTION_2)
#define PTB1_SPI0_SOUT   (PINMUX_FUNCTION_3)
#define PTB1_TCLK0       (PINMUX_FUNCTION_4)
#define PTB1_CAN0_TX     (PINMUX_FUNCTION_5)
#define PTB1_CAN1_TX     (PINMUX_FUNCTION_7)
#define PTB1_TIM2_CH2    (PINMUX_FUNCTION_8)

/* PTB2 pinmux function definition */
#define PTB2_ADC0_CH6    (PINMUX_FUNCTION_0)
#define PTB2_GPIO        (PINMUX_FUNCTION_1)
#define PTB2_TIM1_CH0    (PINMUX_FUNCTION_2)
#define PTB2_SPI0_SCK    (PINMUX_FUNCTION_3)
#define PTB2_TMU_IN3     (PINMUX_FUNCTION_6)
#define PTB2_TIM1_QD_PHB (PINMUX_FUNCTION_8)

/* PTB3 pinmux function definition */
#define PTB3_ADC0_CH7    (PINMUX_FUNCTION_0)
#define PTB3_GPIO        (PINMUX_FUNCTION_1)
#define PTB3_TIM1_CH1    (PINMUX_FUNCTION_2)
#define PTB3_SPI0_SIN    (PINMUX_FUNCTION_3)
#define PTB3_TMU_IN2     (PINMUX_FUNCTION_6)
#define PTB3_TIM1_QD_PHA (PINMUX_FUNCTION_8)

/* PTB4 pinmux function definition */
#define PTB4_ADC0_CH19   (PINMUX_FUNCTION_0)
#define PTB4_GPIO        (PINMUX_FUNCTION_1)
#define PTB4_TIM0_CH4    (PINMUX_FUNCTION_2)
#define PTB4_SPI0_SOUT   (PINMUX_FUNCTION_3)
#define PTB4_TMU_IN1     (PINMUX_FUNCTION_6)
#define PTB4_CLKOUT      (PINMUX_FUNCTION_7)

/* PTB5 pinmux function definition */
#define PTB5_ADC0_CH18   (PINMUX_FUNCTION_0)
#define PTB5_GPIO        (PINMUX_FUNCTION_1)
#define PTB5_TIM0_CH5    (PINMUX_FUNCTION_2)
#define PTB5_SPI0_PCS1   (PINMUX_FUNCTION_3)
#define PTB5_SPI0_PCS0   (PINMUX_FUNCTION_4)
#define PTB5_TMU_IN0     (PINMUX_FUNCTION_6)
#define PTB5_CLKOUT      (PINMUX_FUNCTION_8)
#define PTB5_UART1_RX    (PINMUX_FUNCTION_9)
#define PTB5_CTIM0_CH2   (PINMUX_FUNCTION_10)

/* PTB6 pinmux function definition */
#define PTB6_XTAL        (PINMUX_FUNCTION_0)
#define PTB6_GPIO        (PINMUX_FUNCTION_1)
#define PTB6_I2C0_SDA    (PINMUX_FUNCTION_2)

/* PTB7 pinmux function definition */
#define PTB7_EXTAL       (PINMUX_FUNCTION_0)
#define PTB7_GPIO        (PINMUX_FUNCTION_1)
#define PTB7_I2C0_SCL    (PINMUX_FUNCTION_2)

/* PTB8 pinmux function definition */
#define PTB8_GPIO        (PINMUX_FUNCTION_1)
#define PTB8_CTIM0_CH2   (PINMUX_FUNCTION_10)

/* PTB9 pinmux function definition */
#define PTB9_GPIO        (PINMUX_FUNCTION_1)
#define PTB9_I2C0_SCL    (PINMUX_FUNCTION_3)
#define PTB9_CTIM0_CH3   (PINMUX_FUNCTION_10)

/* PTB10 pinmux function definition */
#define PTB10_GPIO       (PINMUX_FUNCTION_1)
#define PTB10_I2C0_SDA   (PINMUX_FUNCTION_3)

/* PTB11 pinmux function definition */
#define PTB11_GPIO       (PINMUX_FUNCTION_1)

/* PTB12 pinmux function definition */
#define PTB12_GPIO       (PINMUX_FUNCTION_1)
#define PTB12_TIM0_CH0   (PINMUX_FUNCTION_2)
#define PTB12_SPI1_PCS2  (PINMUX_FUNCTION_7)

/* PTB13 pinmux function definition */
#define PTB13_ADC0_CH20  (PINMUX_FUNCTION_0)
#define PTB13_GPIO       (PINMUX_FUNCTION_1)
#define PTB13_TIM0_CH1   (PINMUX_FUNCTION_2)
#define PTB13_TIM0_FLT1  (PINMUX_FUNCTION_3)
#define PTB13_CAN1_TX    (PINMUX_FUNCTION_4)
#define PTB13_SPI1_PCS3  (PINMUX_FUNCTION_7)

/* PTB14 pinmux function definition */
#define PTB14_ADC0_CH21  (PINMUX_FUNCTION_0)
#define PTB14_GPIO       (PINMUX_FUNCTION_1)
#define PTB14_TIM0_CH2   (PINMUX_FUNCTION_2)
#define PTB14_SPI1_SCK   (PINMUX_FUNCTION_3)

/* PTB15 pinmux function definition */
#define PTB15_GPIO       (PINMUX_FUNCTION_1)
#define PTB15_TIM0_CH3   (PINMUX_FUNCTION_2)
#define PTB15_SPI1_SIN   (PINMUX_FUNCTION_3)

/* PTB16 pinmux function definition */
#define PTB16_GPIO       (PINMUX_FUNCTION_1)
#define PTB16_TIM0_CH4   (PINMUX_FUNCTION_2)
#define PTB16_SPI1_SOUT  (PINMUX_FUNCTION_3)

/* PTB17 pinmux function definition */
#define PTB17_GPIO       (PINMUX_FUNCTION_1)
#define PTB17_TIM0_CH5   (PINMUX_FUNCTION_2)
#define PTB17_SPI1_PCS0  (PINMUX_FUNCTION_3)
#define PTB17_CTIM0_CH0  (PINMUX_FUNCTION_8)

/* PTB18 pinmux function definition */
#define PTB18_ADC0_CH24  (PINMUX_FUNCTION_0)
#define PTB18_GPIO       (PINMUX_FUNCTION_1)
#define PTB18_SPI1_PCS1  (PINMUX_FUNCTION_4)
#define PTB18_TIM2_FLT1  (PINMUX_FUNCTION_6)

/* PTB22 pinmux function definition */
#define PTB22_ADC0_CH23  (PINMUX_FUNCTION_0)
#define PTB22_GPIO       (PINMUX_FUNCTION_1)
#define PTB22_UART1_TX   (PINMUX_FUNCTION_5)

/* PTB23 pinmux function definition */
#define PTB23_ADC0_CH26  (PINMUX_FUNCTION_0)
#define PTB23_GPIO       (PINMUX_FUNCTION_1)
#define PTB23_UART1_RX   (PINMUX_FUNCTION_3)

/* PTB27 pinmux function definition */
#define PTB27_ADC0_CH28  (PINMUX_FUNCTION_0)
#define PTB27_GPIO       (PINMUX_FUNCTION_1)

/* PTB28 pinmux function definition */
#define PTB28_ADC0_CH29  (PINMUX_FUNCTION_0)
#define PTB28_GPIO       (PINMUX_FUNCTION_1)

/* PTC0 pinmux function definition */
#define PTC0_ADC0_CH8    (PINMUX_FUNCTION_0)
#define PTC0_GPIO        (PINMUX_FUNCTION_1)
#define PTC0_TIM0_CH0    (PINMUX_FUNCTION_2)
#define PTC0_TIM1_CH6    (PINMUX_FUNCTION_6)
#define PTC0_TIM1_QD_PHB (PINMUX_FUNCTION_8)

/* PTC1 pinmux function definition */
#define PTC1_ADC0_CH9    (PINMUX_FUNCTION_0)
#define PTC1_GPIO        (PINMUX_FUNCTION_1)
#define PTC1_TIM0_CH1    (PINMUX_FUNCTION_2)
#define PTC1_TIM1_CH7    (PINMUX_FUNCTION_6)
#define PTC1_TIM1_QD_PHA (PINMUX_FUNCTION_8)

/* PTC2 pinmux function definition */
#define PTC2_ADC0_CH10   (PINMUX_FUNCTION_0)
#define PTC2_GPIO        (PINMUX_FUNCTION_1)
#define PTC2_TIM0_CH2    (PINMUX_FUNCTION_2)
#define PTC2_CAN0_RX     (PINMUX_FUNCTION_3)
#define PTC2_UART0_RX    (PINMUX_FUNCTION_4)
#define PTC2_SPI1_PCS2   (PINMUX_FUNCTION_5)

/* PTC3 pinmux function definition */
#define PTC3_ADC0_CH11   (PINMUX_FUNCTION_0)
#define PTC3_GPIO        (PINMUX_FUNCTION_1)
#define PTC3_TIM0_CH3    (PINMUX_FUNCTION_2)
#define PTC3_CAN0_TX     (PINMUX_FUNCTION_3)
#define PTC3_UART0_TX    (PINMUX_FUNCTION_4)
#define PTC3_SPI1_PCS3   (PINMUX_FUNCTION_6)

/* PTC4 pinmux function definition */
#define PTC4_GPIO        (PINMUX_FUNCTION_1)
#define PTC4_TIM1_CH0    (PINMUX_FUNCTION_2)
#define PTC4_RTC_CLKOUT  (PINMUX_FUNCTION_3)
#define PTC4_JTAG_TCLK   (PINMUX_FUNCTION_7)
#define PTC4_SWD_CLK     (PINMUX_FUNCTION_7)

/* PTC5 pinmux function definition */
#define PTC5_GPIO        (PINMUX_FUNCTION_1)
#define PTC5_TIM2_CH0    (PINMUX_FUNCTION_2)
#define PTC5_RTC_CLKOUT  (PINMUX_FUNCTION_3)
#define PTC5_SPI1_SIN    (PINMUX_FUNCTION_5)
#define PTC5_JTAG_TDI    (PINMUX_FUNCTION_7)
#define PTC5_NMI_b       (PINMUX_FUNCTION_8)

/* PTC6 pinmux function definition */
#define PTC6_GPIO        (PINMUX_FUNCTION_1)
#define PTC6_UART1_RX    (PINMUX_FUNCTION_2)
#define PTC6_CAN1_RX     (PINMUX_FUNCTION_3)
#define PTC6_TIM0_CH2    (PINMUX_FUNCTION_4)

/* PTC7 pinmux function definition */
#define PTC7_GPIO        (PINMUX_FUNCTION_1)
#define PTC7_UART1_TX    (PINMUX_FUNCTION_2)
#define PTC7_CAN1_TX     (PINMUX_FUNCTION_3)
#define PTC7_TIM0_CH3    (PINMUX_FUNCTION_4)

/* PTC8 pinmux function definition */
#define PTC8_GPIO        (PINMUX_FUNCTION_1)
#define PTC8_UART1_RX    (PINMUX_FUNCTION_2)
#define PTC8_TIM1_FLT0   (PINMUX_FUNCTION_3)
#define PTC8_CAN1_RX     (PINMUX_FUNCTION_5)
#define PTC8_UART0_CTS   (PINMUX_FUNCTION_6)
#define PTC8_CTIM0_CH2   (PINMUX_FUNCTION_8)
#define PTC8_SPI0_PCS2   (PINMUX_FUNCTION_10)

/* PTC9 pinmux function definition */
#define PTC9_GPIO        (PINMUX_FUNCTION_1)
#define PTC9_UART1_TX    (PINMUX_FUNCTION_2)
#define PTC9_TIM1_FLT1   (PINMUX_FUNCTION_3)
#define PTC9_CAN1_TX     (PINMUX_FUNCTION_5)
#define PTC9_UART0_RTS   (PINMUX_FUNCTION_6)
#define PTC9_CTIM0_CH3   (PINMUX_FUNCTION_8)
#define PTC9_SPI0_PCS3   (PINMUX_FUNCTION_10)

/* PTC10 pinmux function definition */
#define PTC10_GPIO       (PINMUX_FUNCTION_1)
#define PTC10_TMU_IN11   (PINMUX_FUNCTION_6)

/* PTC14 pinmux function definition */
#define PTC14_ADC0_CH12  (PINMUX_FUNCTION_0)
#define PTC14_GPIO       (PINMUX_FUNCTION_1)
#define PTC14_TIM1_CH2   (PINMUX_FUNCTION_2)
#define PTC14_SPI0_PCS0  (PINMUX_FUNCTION_5)
#define PTC14_TMU_IN9    (PINMUX_FUNCTION_6)
#define PTC14_TIM2_CH4   (PINMUX_FUNCTION_8)

/* PTC15 pinmux function definition */
#define PTC15_ADC0_CH13  (PINMUX_FUNCTION_0)
#define PTC15_GPIO       (PINMUX_FUNCTION_1)
#define PTC15_TIM1_CH3   (PINMUX_FUNCTION_2)
#define PTC15_SPI0_SOUT  (PINMUX_FUNCTION_5)
#define PTC15_TMU_IN8    (PINMUX_FUNCTION_6)

/* PTC16 pinmux function definition */
#define PTC16_ADC0_CH14  (PINMUX_FUNCTION_0)
#define PTC16_GPIO       (PINMUX_FUNCTION_1)
#define PTC16_TIM1_CH4   (PINMUX_FUNCTION_2)
#define PTC16_CAN0_RX    (PINMUX_FUNCTION_3)
#define PTC16_SPI0_SCK   (PINMUX_FUNCTION_4)
#define PTC16_TIM0_CH0   (PINMUX_FUNCTION_5)

/* PTC17 pinmux function definition */
#define PTC17_ADC0_CH15  (PINMUX_FUNCTION_0)
#define PTC17_GPIO       (PINMUX_FUNCTION_1)
#define PTC17_TIM1_CH5   (PINMUX_FUNCTION_2)
#define PTC17_CAN0_TX    (PINMUX_FUNCTION_3)
#define PTC17_SPI0_SIN   (PINMUX_FUNCTION_4)
#define PTC17_TIM0_CH1   (PINMUX_FUNCTION_5)

/* PTC19 pinmux function definition */
#define PTC19_ADC0_CH31  (PINMUX_FUNCTION_0)
#define PTC19_GPIO       (PINMUX_FUNCTION_1)

/* PTD0 pinmux function definition */
#define PTD0_GPIO        (PINMUX_FUNCTION_1)
#define PTD0_TIM0_CH2    (PINMUX_FUNCTION_2)
#define PTD0_SPI1_SCK    (PINMUX_FUNCTION_3)
#define PTD0_TIM2_CH5    (PINMUX_FUNCTION_4)
#define PTD0_TMU_OUT1    (PINMUX_FUNCTION_6)
#define PTD0_SERU_EOUT0  (PINMUX_FUNCTION_7)
#define PTD0_CAN0_RX     (PINMUX_FUNCTION_9)

/* PTD1 pinmux function definition */
#define PTD1_GPIO        (PINMUX_FUNCTION_1)
#define PTD1_TIM0_CH3    (PINMUX_FUNCTION_2)
#define PTD1_SPI1_SIN    (PINMUX_FUNCTION_3)
#define PTD1_TIM2_CH1    (PINMUX_FUNCTION_4)
#define PTD1_CAN0_TX     (PINMUX_FUNCTION_6)
#define PTD1_TMU_OUT2    (PINMUX_FUNCTION_7)
#define PTD1_CAN1_RX     (PINMUX_FUNCTION_9)

/* PTD2 pinmux function definition */
#define PTD2_GPIO        (PINMUX_FUNCTION_1)
#define PTD2_SPI1_SOUT   (PINMUX_FUNCTION_3)
#define PTD2_UART1_RX    (PINMUX_FUNCTION_5)
#define PTD2_TMU_IN5     (PINMUX_FUNCTION_6)
#define PTD2_TIM1_CH4    (PINMUX_FUNCTION_8)

/* PTD3 pinmux function definition */
#define PTD3_GPIO        (PINMUX_FUNCTION_1)
#define PTD3_SPI1_PCS0   (PINMUX_FUNCTION_3)
#define PTD3_CAN1_RX     (PINMUX_FUNCTION_4)
#define PTD3_UART1_TX    (PINMUX_FUNCTION_5)
#define PTD3_TMU_IN4     (PINMUX_FUNCTION_6)
#define PTD3_NMI_b       (PINMUX_FUNCTION_7)
#define PTD3_TIM1_CH5    (PINMUX_FUNCTION_8)

/* PTD4 pinmux function definition */
#define PTD4_GPIO        (PINMUX_FUNCTION_1)
#define PTD4_TIM0_CH2    (PINMUX_FUNCTION_2)
#define PTD4_TIM1_CH0    (PINMUX_FUNCTION_3)
#define PTD4_TIM2_FLT1   (PINMUX_FUNCTION_4)

/* PTD5 pinmux function definition */
#define PTD5_GPIO        (PINMUX_FUNCTION_1)
#define PTD5_TIM2_CH3    (PINMUX_FUNCTION_2)
#define PTD5_STIM_ALT2   (PINMUX_FUNCTION_3)
#define PTD5_TIM2_FLT1   (PINMUX_FUNCTION_4)
#define PTD5_TMU_IN7     (PINMUX_FUNCTION_6)
#define PTD5_SPI1_SOUT   (PINMUX_FUNCTION_7)
#define PTD5_TIM0_CH7    (PINMUX_FUNCTION_8)

/* PTD6 pinmux function definition */
#define PTD6_GPIO        (PINMUX_FUNCTION_1)
#define PTD6_RTC_CLKOUT  (PINMUX_FUNCTION_4)
#define PTD6_TIM0_CH6    (PINMUX_FUNCTION_5)
#define PTD6_SPI0_PCS2   (PINMUX_FUNCTION_6)
#define PTD6_CTIM0_CH0   (PINMUX_FUNCTION_8)

/* PTD7 pinmux function definition */
#define PTD7_GPIO        (PINMUX_FUNCTION_1)
#define PTD7_TIM0_CH7    (PINMUX_FUNCTION_5)
#define PTD7_SPI0_PCS3   (PINMUX_FUNCTION_6)
#define PTD7_CTIM0_CH1   (PINMUX_FUNCTION_8)

/* PTD10 pinmux function definition */
#define PTD10_GPIO       (PINMUX_FUNCTION_1)
#define PTD10_TIM2_CH0   (PINMUX_FUNCTION_2)
#define PTD10_CLKOUT     (PINMUX_FUNCTION_6)
#define PTD10_TIM1_CH6   (PINMUX_FUNCTION_8)

/* PTD11 pinmux function definition */
#define PTD11_GPIO       (PINMUX_FUNCTION_1)
#define PTD11_TIM2_CH1   (PINMUX_FUNCTION_2)

/* PTD12 pinmux function definition */
#define PTD12_GPIO       (PINMUX_FUNCTION_1)
#define PTD12_TIM2_CH2   (PINMUX_FUNCTION_2)

/* PTD13 pinmux function definition */
#define PTD13_GPIO       (PINMUX_FUNCTION_1)
#define PTD13_TIM2_CH4   (PINMUX_FUNCTION_2)
#define PTD13_UART1_RX   (PINMUX_FUNCTION_3)
#define PTD13_RTC_CLKOUT (PINMUX_FUNCTION_7)
#define PTD13_TIM2_QD_PHB (PINMUX_FUNCTION_8)

/* PTD15 pinmux function definition */
#define PTD15_GPIO       (PINMUX_FUNCTION_1)
#define PTD15_TIM0_CH0   (PINMUX_FUNCTION_2)
#define PTD15_TCLK2      (PINMUX_FUNCTION_3)
#define PTD15_SPI0_SCK   (PINMUX_FUNCTION_4)
#define PTD15_TIM2_CH3   (PINMUX_FUNCTION_6)
#define PTD15_TMU_OUT1   (PINMUX_FUNCTION_7)
#define PTD15_UART0_RX   (PINMUX_FUNCTION_9)

/* PTD16 pinmux function definition */
#define PTD16_GPIO       (PINMUX_FUNCTION_1)
#define PTD16_TIM0_CH1   (PINMUX_FUNCTION_2)
#define PTD16_CLKOUT     (PINMUX_FUNCTION_3)
#define PTD16_SPI0_SIN   (PINMUX_FUNCTION_4)
#define PTD16_TIM2_CH0   (PINMUX_FUNCTION_6)
#define PTD16_UART0_TX   (PINMUX_FUNCTION_9)

/* PTD17 pinmux function definition */
#define PTD17_ADC0_CH17  (PINMUX_FUNCTION_0)
#define PTD17_GPIO       (PINMUX_FUNCTION_1)

/* PTE0 pinmux function definition */
#define PTE0_GPIO        (PINMUX_FUNCTION_1)
#define PTE0_SPI0_SCK    (PINMUX_FUNCTION_2)
#define PTE0_TCLK1       (PINMUX_FUNCTION_3)
#define PTE0_SPI1_SOUT   (PINMUX_FUNCTION_5)
#define PTE0_CAN1_RX     (PINMUX_FUNCTION_6)
#define PTE0_JTAG_TDO    (PINMUX_FUNCTION_7)
#define PTE0_TRACE_SWO   (PINMUX_FUNCTION_7)

/* PTE1 pinmux function definition */
#define PTE1_GPIO        (PINMUX_FUNCTION_1)
#define PTE1_SPI0_SIN    (PINMUX_FUNCTION_2)
#define PTE1_SPI1_PCS0   (PINMUX_FUNCTION_5)
#define PTE1_TIM1_FLT1   (PINMUX_FUNCTION_6)
#define PTE1_TRACE_D3    (PINMUX_FUNCTION_7)

/* PTE2 pinmux function definition */
#define PTE2_GPIO        (PINMUX_FUNCTION_1)
#define PTE2_SPI0_SOUT   (PINMUX_FUNCTION_2)
#define PTE2_UART1_CTS   (PINMUX_FUNCTION_6)
#define PTE2_TRACE_D0    (PINMUX_FUNCTION_7)
#define PTE2_TIM2_CH6    (PINMUX_FUNCTION_8)
#define PTE2_UART1_RX    (PINMUX_FUNCTION_9)
#define PTE2_STIM_ALT3   (PINMUX_FUNCTION_10)

/* PTE3 pinmux function definition */
#define PTE3_GPIO        (PINMUX_FUNCTION_1)
#define PTE3_TIM0_FLT0   (PINMUX_FUNCTION_2)
#define PTE3_TIM2_FLT0   (PINMUX_FUNCTION_4)
#define PTE3_TMU_IN6     (PINMUX_FUNCTION_6)

/* PTE4 pinmux function definition */
#define PTE4_GPIO        (PINMUX_FUNCTION_1)

/* PTE6 pinmux function definition */
#define PTE6_GPIO        (PINMUX_FUNCTION_1)
#define PTE6_SPI0_PCS0   (PINMUX_FUNCTION_2)
#define PTE6_UART1_RTS   (PINMUX_FUNCTION_6)
#define PTE6_TRACE_CLKOUT (PINMUX_FUNCTION_7)
#define PTE6_TIM2_CH7    (PINMUX_FUNCTION_8)
#define PTE6_UART1_TX    (PINMUX_FUNCTION_9)

/* PTE8 pinmux function definition */
#define PTE8_GPIO        (PINMUX_FUNCTION_1)
#define PTE8_TIM0_CH6    (PINMUX_FUNCTION_2)
#define PTE8_TIM1_CH6    (PINMUX_FUNCTION_3)
#define PTE8_TCLK2       (PINMUX_FUNCTION_5)
#define PTE8_UART1_TX    (PINMUX_FUNCTION_9)
#define PTE8_CTIM0_CH3   (PINMUX_FUNCTION_10)

/* PTE9 pinmux function definition */
#define PTE9_GPIO        (PINMUX_FUNCTION_1)
#define PTE9_TIM0_CH7    (PINMUX_FUNCTION_2)
#define PTE9_TIM2_FLT0   (PINMUX_FUNCTION_4)
#define PTE9_TIM2_CH2    (PINMUX_FUNCTION_6)
#define PTE9_TMU_OUT4    (PINMUX_FUNCTION_7)

/* PTE11 pinmux function definition */
#define PTE11_GPIO       (PINMUX_FUNCTION_1)
#define PTE11_TMU_OUT5   (PINMUX_FUNCTION_3)
#define PTE11_TIM2_CH4   (PINMUX_FUNCTION_4)
#define PTE11_CAN0_RX    (PINMUX_FUNCTION_6)
#define PTE11_SERU_EOUT1 (PINMUX_FUNCTION_7)
#define PTE11_STIM_ALT1  (PINMUX_FUNCTION_8)
#define PTE11_SPI1_SCK   (PINMUX_FUNCTION_9)

/* PTE12 pinmux function definition */
#define PTE12_ADC0_CH16  (PINMUX_FUNCTION_0)
#define PTE12_GPIO       (PINMUX_FUNCTION_1)

/* PTE13 pinmux function definition */
#define PTE13_GPIO       (PINMUX_FUNCTION_1)
#define PTE13_CLKOUT     (PINMUX_FUNCTION_2)
#define PTE13_TIM2_FLT0  (PINMUX_FUNCTION_4)
#define PTE13_TMU_OUT4   (PINMUX_FUNCTION_7)
#define PTE13_TIM2_CH0   (PINMUX_FUNCTION_8)
#define PTE13_TIM0_CH2   (PINMUX_FUNCTION_9)

/* PTE14 pinmux function definition */
#define PTE14_GPIO       (PINMUX_FUNCTION_1)
#define PTE14_TIM0_FLT1  (PINMUX_FUNCTION_2)
#define PTE14_TIM2_FLT1  (PINMUX_FUNCTION_4)
#define PTE14_SPI0_PCS2  (PINMUX_FUNCTION_5)

/* PTE15 pinmux function definition */
#define PTE15_GPIO       (PINMUX_FUNCTION_1)
#define PTE15_UART1_CTS  (PINMUX_FUNCTION_2)
#define PTE15_TIM2_CH6   (PINMUX_FUNCTION_4)
#define PTE15_TMU_OUT6   (PINMUX_FUNCTION_7)
#define PTE15_TIM2_QD_PHB (PINMUX_FUNCTION_8)

/* PTE16 pinmux function definition */
#define PTE16_GPIO       (PINMUX_FUNCTION_1)
#define PTE16_UART1_RTS  (PINMUX_FUNCTION_2)
#define PTE16_TIM2_CH7   (PINMUX_FUNCTION_4)
#define PTE16_TMU_OUT7   (PINMUX_FUNCTION_7)
#define PTE16_TIM2_QD_PHA (PINMUX_FUNCTION_8)
#else
    #error "No valid device defined!"
#endif

/** @} end of group Gpio_Public_MacroDefinition */

/** @defgroup Gpio_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Gpio_Global_VariableDeclaration */

/** @defgroup Gpio_Public_FunctionDeclaration
 *  @brief PORT and GPIO functions declaration
 *  @{
 */
/**
 *  @brief port a-e,gpio 0-31 callback function type
 */
typedef void(Port_CbType)(Port_IdType PortId, Port_GpioNumType GpioNum);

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
void Port_ConfigGlobalPins(const Port_IdType PortId, const uint32 Pins, const uint32 Value);

/**
 * @brief       Initialize seleted pin with the given configuration structure.
 *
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
                  const Port_PinConfigType *const PinConfig);

/**
 * @brief       Configure the pin mux function.
 *
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  PinMuxFunc:  Pin mux function.
 *
 * @return none.
 *
 */
void Port_ConfigPinmux(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const Port_PinMuxFuncType PinMuxFunc);

/**
 * @brief       Configure the pin interrupt configuration.
 *
 *
 * @param[in]  PortId:     Select the PORT id,such as PORT_A,PORT_B,PORT_C,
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
 */
void Port_ConfigPinInt(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const Port_IntConfigType IntConfig);

/**
 * @brief       Configure the pin pull configuration.
 *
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
                     const Port_PullConfigType PullConfig);

/**
 * @brief       Configure the pin slew rate configuration.
 *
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
                         const Port_SlewRateType SlewRateConfig);

/**
 * @brief       Configure the pin passive filter configuration.
 *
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
                              const Common_ControlStateType PassiveFilterConfig);

/**
 * @brief       Configure the pin open drain configuration.
 *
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
                          const Common_ControlStateType OpenDrainConfig);

/**
 * @brief       Enable/Disable the pin filter .
 *
 * This function enables/disables the pin filter.
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]  FilterEnable:  Filter configuration, should be
 *                          DISABLE and ENABLE.
 *
 * @return none.
 *
 */
void Port_EnableFilter(const Port_IdType PortId, const Port_GpioNumType GpioNum,
                       const Common_ControlStateType FilterEnable);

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
                           const Common_ControlStateType StopFilterConfig);

/**
 * @brief       Configure the pin filter configuration.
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
                       const uint8 FilterConfig);

/**
 * @brief      Port install call back function
 *
 * @param[in]  CbFun: pointer to callback function.
 *
 * @return none
 *
 */
void Port_InstallCallbackFunc(Port_CbType *const CbFun);

/**
 * @brief       Get pin interrupt status function
 *
 *
 * @param[in]  PortId:      Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                          PORT_D,PORT_E.
 * @param[in]  GpioNum:      Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return     Interrupt status of a pin.
 *
 */
Common_FlagStatusType Port_GetIntStatus(const Port_IdType PortId, const Port_GpioNumType GpioNum);

/**
 * @brief       Get all pins interrupt status of a Port.
 *
 *
 * @param[in]  PortId:     Select the PORT id,such as PORT_A,PORT_B,PORT_C,
 *                         PORT_D,PORT_E.
 *
 * @return     All Pins interrupt status of a Port.
 *
 */
uint32 Port_GetIntStatusAll(const Port_IdType PortId);

/**
 * @brief       Clear the pin interrupt status function.
 *
 *
 * @param[in]  PortId:     Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]  GpioNum:     Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return     none.
 *
 */
void Port_ClearPinInt(const Port_IdType PortId, const Port_GpioNumType GpioNum);

/**
 * @brief       Clear all pins interrupt status function.
 *
 *
 * @param[in]  PortId:     Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]  ClrPins:    Select pins no, a bit is a pin, bit0-gpio0,...
 *
 * @return     none.
 *
 */
void Port_ClearPinsInt(const Port_IdType PortId, const uint32 ClrPins);

/**
 *  @brief GPIO functions
 */

/**
 * @brief       Set the pin direction configuration.
 *
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 * @param[in]     Dir:   Select  I/O direction of a pin.
 *                       - 0: corresponding pin is set to input
 *                       - 1: corresponding pin is set to output
 *
 * @return none.
 *
 */
void Gpio_SetPinDir(const Port_IdType Port, const Port_GpioNumType GpioNum, const Gpio_DirType Dir);

/**
 * @brief       Set the direction configuration for all pins.
 *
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
void Gpio_SetPinsDir(const Port_IdType Port, const uint32 DataDir);

/**
 * @brief        Write a pin with a given value.
 *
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
                         const Gpio_LevelType Val);

/**
 * @brief        Write  pins  with the given value.
 *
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
void Gpio_WritePinsOutput(const Port_IdType Port, const uint32 Val);

/**
 * @brief        Write a pin to 'Clear' value.
 *
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return none.
 *
 */
void Gpio_ClearPinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum);

/**
 * @brief        Write pins to 'Clear' value
 *
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]    Pins:   Clean the GPIO pins.
 *
 * @return none.
 *
 */
void Gpio_ClearPinsOutput(const Port_IdType Port, const uint32 Pins);

/**
 * @brief        Write a pin with 'Set' value.
 *
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]  GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return none.
 *
 */
void Gpio_SetPinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum);

/**
 * @brief        Write  pins with 'Set' value.
 *
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]    Pins:   Set the GPIO pins.
 *
 * @return none.
 *
 */
void Gpio_SetPinsOutput(const Port_IdType Port, const uint32 Pins);

/**
 * @brief        Toggle a pin value.
 *
 *
 * @param[in]      Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]    GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return none.
 *
 */
void Gpio_TogglePinOutput(const Port_IdType Port, const Port_GpioNumType GpioNum);

/**
 * @brief        Toggle pins value.
 *
 *
 * @param[in]    Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                       PORT_D, PORT_E.
 * @param[in]    Pins:   Toggle the GPIO pins.
 *
 * @return none.
 *
 */
void Gpio_TogglePinsOutput(const Port_IdType Port, const uint32 Pins);

/**
 * @brief        Read a pin value.
 *
 *
 * @param[in]      Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 * @param[in]    GpioNum:   Select the GPIO pin,such as GPIO_0~GPIO_31.
 *
 * @return       GPIO_HIGH or GPIO_LOW.
 *
 */
Gpio_LevelType Gpio_ReadPinLevel(const Port_IdType Port, const Port_GpioNumType GpioNum);

/**
 * @brief        Read  pins value.
 *
 *
 * @param[in]      Port:   Select pin PORT ID: PORT_A, PORT_B, PORT_C,
 *                         PORT_D, PORT_E.
 *
 * @return        Pins value.
 *
 */
uint32 Gpio_ReadPinsLevel(const Port_IdType Port);

/** @} end of group Gpio_Public_FunctionDeclaration */

/** @} end of group GPIO */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* GPIO_DRV_H */
