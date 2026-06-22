/**************************************************************************************************/
/**
 * @file      : Z20K148MS.h
 * @brief     : Z20K148MS device header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 * 
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef Z20K148MS_H
#define Z20K148MS_H

#include <Platform_Types.h>
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PLATFORM
 *  @{
 */

/** @defgroup Platform_Public_MacroDefinition
 *  @{
 */
/**
 * @brief Variant Peripheral Instance Information
 */
#define CAN_INSTANCE_NUM      (8U)
#define SPI_INSTANCE_NUM      (6U)
#define I2C_INSTANCE_NUM      (4U)
#define I2S_INSTANCE_NUM      (2U)
#define SENT_INSTANCE_NUM     (2U)
#define UART_INSTANCE_NUM     (6U)
#define MCPWM_INSTANCE_NUM    (3U)
#define ADC_INSTANCE_NUM      (3U)
#define TDG_INSTANCE_NUM      (3U)
#define TIM_INSTANCE_NUM      (4U)
#define CMP_INSTANCE_NUM      (1U)
#define DMA_CHANNEL_NUM       (16U)
#define SMPU_SLV_PORT_NUM     (6U)

/**
 * @brief Peripheral Base Address
 */
#define FLASH0_CODE_BASE_ADDR          ((uint32)0x00000000U)            /*!< program/Code0 flash base address */
#define FLASH0_CODE_END_ADDR           ((uint32)0x000FFFFFU)            /*!< program/Code0 flash end address */
#define FLASH1_CODE_BASE_ADDR          ((uint32)0x00100000U)            /*!< program/Code1 flash base address */
#define FLASH1_CODE_END_ADDR           ((uint32)0x001FFFFFU)            /*!< program/Code1 flash end address */
#define FLASH_DATA_BASE_ADDR           ((uint32)0x01000000U)            /*!< Data flash base address */
#define FLASH_DATA_END_ADDR            ((uint32)0x0101FFFFU)            /*!< Data flash end address */
#define FLASH0_IFR0_BASE_ADDR          ((uint32)0x02000000U)            /*!< flash0 IFR0 base address */
#define FLASH0_IFR0_END_ADDR           ((uint32)0x02007FFFU)            /*!< flash0 IFR0 end address */
#define FLASH1_IFR0_BASE_ADDR          ((uint32)0x02008000U)            /*!< flash1 IFR0 base address */
#define FLASH1_IFR0_END_ADDR           ((uint32)0x0200FFFFU)            /*!< flash1 IFR0 end address */
#define DFLASH_IFR0_BASE_ADDR          ((uint32)0x02200000U)            /*!< Data flash IFR0 base address */
#define DFLASH_IFR0_END_ADDR           ((uint32)0x02207FFFU)            /*!< Data flash IFR0 end address */
#define XSPI0_BASE_ADDR                ((uint32)0x10000000U)            /*!< XSPI0 base address */
#define XSPI0_END_ADDR                 ((uint32)0x17FFFFFFU)            /*!< XSPI0 end address */
#define SRAML_BASE_ADDR                ((uint32)0x1FFE0000U)            /*!< SRAML base address */
#define SRAML_END_ADDR                 ((uint32)0x1FFFFFFFU)            /*!< SRAML end address */
#define SRAMU_BASE_ADDR                ((uint32)0x20000000U)            /*!< SRAMU base address */
#define SRAMU_END_ADDR                 ((uint32)0x2001FFFFU)            /*!< SRAMU end address */
#define SRAM_RETENTION_BASE_ADDR       ((uint32)0x20020000U)            /*!< SRAM retention base address */
#define SRAM_RETENTION_END_ADDR        ((uint32)0x20021FFFU)            /*!< SRAM retention end address */
#define SRAMU_BITBAND_BASE_ADDR        ((uint32)0x22000000U)            /*!< SRAMU bit band base address */
#define SRAMU_BITBAND_END_ADDR         ((uint32)0x220FFFFFU)            /*!< SRAMU bit band end address */
#define XSPI1_BASE_ADDR                ((uint32)0x60000000U)            /*!< XSPI1 base address */
#define XSPI1_END_ADDR                 ((uint32)0x67FFFFFFU)            /*!< XSPI1 end address */
#define PERIPHERAL_BASE_ADDR           ((uint32)0x40000000U)            /*!< Peripheral area base address */
#define AIPS0_BASE_ADDR                ((uint32)0x40000000U)            /*!< AIPS0 base address */
#define FLASH_DFLASH_SIZE              ((uint32)0x00020000U)            /*!< Data flash size */
#define PRI_PERI_BUS_BASE_ADDR         ((uint32)0xE0000000U)            /*!< private Peripheral base address */

#define CTIM0_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x0000U)        /*!< Ctimer base address */
#define MCPWM2_BASE_ADDR           (PERIPHERAL_BASE_ADDR + 0x2000U)        /*!< Motor Control Pulse Width Modulation base address */
#define TDG2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x4000U)        /*!< Trigger Delay Generator base address */
#define AES_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x6000U)        /*!< AES base address */
#define HMAC_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x7000U)        /*!< HMAC base address */
#define DMA_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x8000U)        /*!< DMA controller base address */
#define DMAMUX_BASE_ADDR           (PERIPHERAL_BASE_ADDR + 0x9000U)        /*!< DMA channel Multiplexer base address */
#define SMPU_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0xA000U)        /*!< SMPU base address */
#define EIRU_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0xB000U)        /*!< EIRU base address */
#define TIM0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0xC000U)        /*!< TIM0 base address */
#define TIM1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0xD000U)        /*!< TIM1 base address */
#define MCPWM0_BASE_ADDR           (PERIPHERAL_BASE_ADDR + 0xE000U)        /*!< MCPWM0 base address */
#define TDG0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0xF000U)        /*!< TDG0 base address */
#define KMU_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x16000U)       /*!< KMU base address */
#define PKC_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x17000U)       /*!< PKC base address */
#define TIM2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x18000U)       /*!< TIM2 base address */
#define TIM3_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x19000U)       /*!< TIM3 base address */
#define MCPWM1_BASE_ADDR           (PERIPHERAL_BASE_ADDR + 0x1A000U)       /*!< MCPWM1 base address */
#define TDG1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x1B000U)       /*!< TDG1 base address */
#define PFLASH_BASE_ADDR           (PERIPHERAL_BASE_ADDR + 0x20000U)       /*!< P-flash controller base address */
#define DFLASH_BASE_ADDR           (PERIPHERAL_BASE_ADDR + 0x22000U)       /*!< D-flash controller base address */
#define ADC1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x27000U)       /*!< ADC1 base address */
#define CAN0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x28000U)       /*!< CAN0 base address */
#define SPI0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x2C000U)       /*!< SPI0 base address */
#define SPI1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x2D000U)       /*!< SPI1 base address */
#define TRNG_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x2E000U)       /*!< TRNG base address */
#define SENT0_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x2F000U)       /*!< SENT base address */
#define SPI2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x30000U)       /*!< SPI2 base address */
#define SPI3_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x31000U)       /*!< SPI3 base address */
#define CRC_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x32000U)       /*!< CRC base address */
#define EIRU_RET_BASE_ADDR         (PERIPHERAL_BASE_ADDR + 0x33000U)       /*!< EIRU retention base address */
#define CAN1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x34000U)       /*!< CAN1 base address */
#define CAN2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x38000U)       /*!< CAN2 base address */
#define CAN3_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x39000U)       /*!< CAN3 base address */ 
#define ADC0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x3B000U)       /*!< ADC0 base address */
#define CMU0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x3E000U)       /*!< CMU0 base address */
#define CMU3_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x3F000U)       /*!< CMU3 base address */
#define STIM_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x40000U)       /*!< STIM base address */
#define ADC2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x41000U)       /*!< ADC2 base address */
#define CMU1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x42000U)       /*!< CMU1 base address */
#define CMU2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x43000U)       /*!< CMU2 base address */
#define CAN4_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x44000U)       /*!< CAN4 base address */
#define CAN5_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x45000U)       /*!< CAN5 base address */
#define SENT1_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x47000U)       /*!< SENT1 base address */
#define SCM_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x48000U)       /*!< SCM base address */
#define PORTA_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x49000U)       /*!< PORTA multiplexing base address */
#define PORTB_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x4A000U)       /*!< PORTB multiplexing base address */
#define PORTC_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x4B000U)       /*!< PORTC multiplexing base address */
#define SPI4_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x4C000U)       /*!< SPI4 base address */
#define SPI5_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x4D000U)       /*!< SPI5 base address */
#define PORTD_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x50000U)       /*!< PORTD multiplexing base address */
#define PORTE_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x51000U)       /*!< PORTE multiplexing base address */
#define WDOG_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x52000U)       /*!< WDOG base address */
#define I2S0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x54000U)       /*!< I2S0 base address */
#define I2S1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x55000U)       /*!< I2C1 base address */
#define CAN6_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x56000U)       /*!< CAN6 base address */
#define CAN7_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x57000U)       /*!< CAN7 base address */
#define I2C1_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x58000U)       /*!< I2C0 base address */
#define I2C3_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x59000U)       /*!< I2C0 base address */
#define EWDT_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x61000U)       /*!< EWDT base address */
#define TMU_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x63000U)       /*!< TMU base address */
#define SCC_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x64000U)       /*!< SCC base address */
#define PARCC_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x65000U)       /*!< PARCC base address */
#define I2C0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x66000U)       /*!< I2C0 base address */
#define I2C2_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x67000U)       /*!< I2C0 base address */
#define UART0_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x6A000U)       /*!< UART0 base address */
#define UART1_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x6B000U)       /*!< UART1 base address */
#define UART2_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x6C000U)       /*!< UART2 base address */
#define UART3_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x70000U)       /*!< UART3 base address */
#define UART4_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x71000U)       /*!< UART4 base address */
#define UART5_BASE_ADDR            (PERIPHERAL_BASE_ADDR + 0x72000U)       /*!< UART5 base address */
#define CMP0_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x73000U)       /*!< CMP0 base address */
#define XSPI_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x76000U)       /*!< XSPI base address */
#define RTC_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x79000U)       /*!< RTC base address */ 
#define PMU_BASE_ADDR              (PERIPHERAL_BASE_ADDR + 0x7D000U)       /*!< PMU base address */
#define SRMC_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x7E000U)       /*!< SRMC base address */
#define SERU_BASE_ADDR             (PERIPHERAL_BASE_ADDR + 0x7F000U)       /*!< SERU base address */
#define GPIO_BASE_ADDR             ((uint32)0x400FF000U)                     /*!< GPIO base address */

#define HF_BITS_1    (1U)
#define HF_BITS_2    (2U)
#define HF_BITS_3    (3U)
#define HF_BITS_4    (4U)
#define HF_BITS_5    (5U)
#define HF_BITS_6    (6U)
#define HF_BITS_7    (7U)
#define HF_BITS_8    (8U)
#define HF_BITS_9    (9U)
#define HF_BITS_10   (10U)
#define HF_BITS_11   (11U)
#define HF_BITS_12   (12U)
#define HF_BITS_13   (13U)
#define HF_BITS_14   (14U)
#define HF_BITS_15   (15U)
#define HF_BITS_16   (16U)
#define HF_BITS_17   (17U)
#define HF_BITS_18   (18U)
#define HF_BITS_19   (19U)
#define HF_BITS_20   (20U)
#define HF_BITS_21   (21U)
#define HF_BITS_22   (22U)
#define HF_BITS_23   (23U)
#define HF_BITS_24   (24U)
#define HF_BITS_25   (25U)
#define HF_BITS_26   (26U)
#define HF_BITS_27   (27U)
#define HF_BITS_28   (28U)
#define HF_BITS_29   (29U)
#define HF_BITS_30   (30U)
#define HF_BITS_31   (31U)
#define HF_BITS_32   (32U)
#define HF_SIZE_1    (1U)
#define HF_SIZE_2    (2U)
#define HF_SIZE_4    (4U)
#define HF_SIZE_5    (5U)
#define HF_SIZE_6    (6U)
#define HF_SIZE_7    (7U)
#define HF_SIZE_8    (8U)
#define HF_SIZE_12   (12U)
#define HF_SIZE_16   (16U)
#define HF_SIZE_20   (20U)
#define HF_SIZE_22   (22U)
#define HF_SIZE_24   (24U)
#define HF_SIZE_32   (32U)
#define HF_SIZE_40   (40U)
#define HF_SIZE_48   (48U)
#define HF_SIZE_52   (52U)
#define HF_SIZE_56   (56U)
#define HF_SIZE_60   (60U)
#define HF_SIZE_65   (65U)
#define HF_SIZE_67   (67U)
#define HF_SIZE_68   (68U)
#define HF_SIZE_88   (88U)
#define HF_SIZE_96   (96U)
#define HF_SIZE_124  (124U)
#define HF_SIZE_128  (128U)
#define HF_SIZE_152  (152U)
#define HF_SIZE_188  (188U)
#define HF_SIZE_240  (240U)
#define HF_SIZE_456  (456U)
#define HF_SIZE_644  (644U)
#define HF_SIZE_9192 (9192U)

/** @} end of group Platform_Public_MacroDefinition */

/** @defgroup Platform_Public_TypeDefinition
 *  @{
 */
/**
 * @brief IRQ Number Definition
 */
typedef enum
{
    /******  Cortex-M4F Processor IRQ Numbers *******************************/
    NMI_IRQn             = -14,     /*!< 2 Non Maskable Interrupt */
    HardFault_IRQn      = -13, /*!< 3 Hardfault Interrupt */
    MemManageFault_IRQn  = -12,     /*!< 4 memory manage fault Interrupt */
    BusFault_IRQn        = -11,     /*!< 5 bus fault Interrupt */
    UsageFault_IRQn      = -10,     /*!< 6 usage fault Interrupt */
    SVCall_IRQn          = -5,      /*!< 11 SV Call Interrupt */
    DebugMonitor_IRQn    = -4,      /*!< 12 debug monitor Interrupt */
    PendSV_IRQn          = -2,      /*!< 14 Pend SV Interrupt  */
    SysTick_IRQn         = -1,      /*!< 15 System Tick Interrupt  */

    /******  specific IRQ Numbers *************************************/
    DMA_CH0_IRQn = 0,               /*!< DMA CHANNEL 0 TRANSFER COMPLETE INTERRUPT */
    DMA_CH1_IRQn = 1,               /*!< DMA CHANNEL 1 TRANSFER COMPLETE INTERRUPT */
    DMA_CH2_IRQn = 2,               /*!< DMA CHANNEL 2 TRANSFER COMPLETE INTERRUPT */
    DMA_CH3_IRQn = 3,               /*!< DMA CHANNEL 3 TRANSFER COMPLETE INTERRUPT */
    DMA_CH4_IRQn = 4,               /*!< DMA CHANNEL 4 TRANSFER COMPLETE INTERRUPT */
    DMA_CH5_IRQn = 5,               /*!< DMA CHANNEL 5 TRANSFER COMPLETE INTERRUPT */
    DMA_CH6_IRQn = 6,               /*!< DMA CHANNEL 6 TRANSFER COMPLETE INTERRUPT */
    DMA_CH7_IRQn = 7,               /*!< DMA CHANNEL 7 TRANSFER COMPLETE INTERRUPT */
    DMA_CH8_IRQn = 8,               /*!< DMA CHANNEL 8 TRANSFER COMPLETE INTERRUPT */
    DMA_CH9_IRQn = 9,               /*!< DMA CHANNEL 9 TRANSFER COMPLETE INTERRUPT */
    DMA_CH10_IRQn = 10,             /*!< DMA CHANNEL 10 TRANSFER COMPLETE INTERRUPT */
    DMA_CH11_IRQn = 11,             /*!< DMA CHANNEL 11 TRANSFER COMPLETE INTERRUPT */
    DMA_CH12_IRQn = 12,             /*!< DMA CHANNEL 12 TRANSFER COMPLETE INTERRUPT */
    DMA_CH13_IRQn = 13,             /*!< DMA CHANNEL 13 TRANSFER COMPLETE INTERRUPT */
    DMA_CH14_IRQn = 14,             /*!< DMA CHANNEL 14 TRANSFER COMPLETE INTERRUPT */
    DMA_CH15_IRQn = 15,             /*!< DMA CHANNEL 15 TRANSFER COMPLETE INTERRUPT */
    DMA_ERR_IRQn = 16,              /*!< DMA CHANNEL 0-15 ERROR INTERRUPT */
    DFLASH_CMDCOMPLETE_IRQn = 17,   /*!< DFLASH COMMAND COMPLETE INTERRUPT */
    DFLASH_ECC_IRQn = 18,           /*!< DFLASH DOUBLE-BIT ECC INTERRUPT */
    PMU_IRQn = 19,                  /*!< PMU LVD/LVW INTERRUPT */
    WDOG_IRQn = 20,                 /*!< WATCHDOG INTERRUPT */
    EWDT_IRQn = 21,                 /*!< EXTERNAL WATCHDOG MONITOR INTERRUPT */
    SRMC_IRQn = 22,                 /*!< SYSTEM RESET AND MODE CONTROL INTERRUPT */
    I2C0_IRQn = 23,                 /*!< I2C 0 INTERRUPT */
    I2C1_IRQn = 24,                 /*!< I2C 1 INTERRUPT */
    SPI0_TXAE_IRQn = 25,            /*!< SPI 0 TXAE INTERRUPT */
    SPI0_TXO_IRQn = 26,             /*!< SPI 0 TXO INTERRUPT */
    SPI0_RXAF_IRQn = 27,            /*!< SPI 0 RXAF INTERRUPT */
    SPI0_RXU_IRQn = 28,             /*!< SPI 0 RXU INTERRUPT */
    SPI0_EOJ_IRQn = 29,             /*!< SPI 0 EOJ INTERRUPT */
    SPI0_ERR_IRQn = 30,             /*!< SPI 0 ERR INTERRUPT */
    SPI1_TXAE_IRQn = 31,            /*!< SPI 1 TXAE INTERRUPT */
    SPI1_TXO_IRQn = 32,             /*!< SPI 1 TXO INTERRUPT */
    SPI1_RXAF_IRQn = 33,            /*!< SPI 1 RXAF INTERRUPT */
    SPI1_RXU_IRQn = 34,             /*!< SPI 1 RXU INTERRUPT */
    SPI1_EOJ_IRQn = 35,             /*!< SPI 1 EOJ INTERRUPT */
    SPI1_ERR_IRQn = 36,             /*!< SPI 1 ERR INTERRUPT */
    SPI2_TXAE_IRQn = 37,            /*!< SPI 2 TXAE INTERRUPT */
    SPI2_TXO_IRQn = 38,             /*!< SPI 2 TXO INTERRUPT */
    SPI2_RXAF_IRQn = 39,            /*!< SPI 2 RXAF INTERRUPT */
    SPI2_RXU_IRQn = 40,             /*!< SPI 2 RXU INTERRUPT */
    SPI2_EOJ_IRQn = 41,             /*!< SPI 2 EOJ INTERRUPT */
    SPI2_ERR_IRQn = 42,             /*!< SPI 2 ERR INTERRUPT */
    SPI3_TXAE_IRQn = 43,            /*!< SPI 3 TXAE INTERRUPT */
    SPI3_TXO_IRQn = 44,             /*!< SPI 3 TXO INTERRUPT */
    SPI3_RXAF_IRQn = 45,            /*!< SPI 3 RXAF INTERRUPT */
    SPI3_RXU_IRQn = 46,             /*!< SPI 3 RXU INTERRUPT */
    SPI3_EOJ_IRQn = 47,             /*!< SPI 3 EOJ INTERRUPT */
    SPI3_ERR_IRQn = 48,             /*!< SPI 3 ERR INTERRUPT */
    UART0_IRQn = 49,                /*!< UART 0 INTERRUPT */
    UART1_IRQn = 50,                /*!< UART 1 INTERRUPT */
    UART2_IRQn = 51,                /*!< UART 2 INTERRUPT */
    UART3_IRQn = 52,                /*!< UART 3 INTERRUPT */
    UART4_IRQn = 53,                /*!< UART 4 INTERRUPT */
    UART5_IRQn = 54,                /*!< UART 5 INTERRUPT */
    PFLASH_CMDCOMPLETE_IRQn = 55,   /*!< PFLASH COMMAND COMPLETE INTERRUPT */
    PFLASH_ECC_IRQn = 56,           /*!< PFLASH DOUBLE-BIT ECC INTERRUPT */
    CAN0_ERF_IRQn = 57,             /*!< CAN 0 ERF INTERRUPT */
    CAN0_BUSOFF_IRQn = 58,          /*!< CAN 0 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN0_ERR_IRQn = 59,             /*!< CAN 0 ERROR INTERRUPT */
    CAN0_PNWAKE_IRQn = 60,          /*!< CAN 0 WAKEUP INTERRUPT */
    CAN0_MB0_IRQn = 61,             /*!< CAN 0 MESSAGE BUFFER 0 INTERRUPT */
    CAN0_MB1_IRQn = 62,             /*!< CAN 0 MESSAGE BUFFER 1 INTERRUPT */
    CAN0_MB2TO3_IRQn = 63,          /*!< CAN 0 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN0_MB4TO7_IRQn = 64,          /*!< CAN 0 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN0_MB8TO15_IRQn = 65,         /*!< CAN 0 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN0_MB16TO31_IRQn = 66,        /*!< CAN 0 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN0_MB32TO47_IRQn = 67,        /*!< CAN 0 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN0_MB48TO63_IRQn = 68,        /*!< CAN 0 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN0_MB64TO95_IRQn = 69,        /*!< CAN 0 MESSAGE BUFFER 64-95 INTERRUPT */
    CAN0_MB96TO127_IRQn = 70,       /*!< CAN 0 MESSAGE BUFFER 96-127 INTERRUPT */
    CAN1_ERF_IRQn = 71,             /*!< CAN 1 ERFUFW INTERRUPT */
    CAN1_BUSOFF_IRQn = 72,          /*!< CAN 1 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN1_ERR_IRQn = 73,             /*!< CAN 1 ERROR INTERRUPT */
    CAN1_PNWAKE_IRQn = 74,          /*!< CAN 1 WAKEUP INTERRUPT */
    CAN1_MB0_IRQn = 75,             /*!< CAN 1 MESSAGE BUFFER 0 INTERRUPT */
    CAN1_MB1_IRQn = 76,             /*!< CAN 1 MESSAGE BUFFER 1 INTERRUPT */
    CAN1_MB2TO3_IRQn = 77,          /*!< CAN 1 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN1_MB4TO7_IRQn = 78,          /*!< CAN 1 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN1_MB8TO15_IRQn = 79,         /*!< CAN 1 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN1_MB16TO31_IRQn = 80,        /*!< CAN 1 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN1_MB32TO47_IRQn = 81,        /*!< CAN 1 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN1_MB48TO63_IRQn = 82,        /*!< CAN 1 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN1_MB64TO95_IRQn = 83,        /*!< CAN 1 MESSAGE BUFFER 64-95 INTERRUPT */
    CAN1_MB96TO127_IRQn = 84,       /*!< CAN 1 MESSAGE BUFFER 96-127 INTERRUPT */
    CAN2_BUSOFF_IRQn = 85,          /*!< CAN 2 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN2_ERR_IRQn = 86,             /*!< CAN 2 ERROR INTERRUPT */
    CAN2_PNWAKE_IRQn = 87,          /*!< CAN 2 WAKEUP INTERRUPT */
    CAN2_MB0_IRQn = 88,             /*!< CAN 2 MESSAGE BUFFER 0 INTERRUPT */
    CAN2_MB1_IRQn = 89,             /*!< CAN 2 MESSAGE BUFFER 1 INTERRUPT */
    CAN2_MB2TO3_IRQn = 90,          /*!< CAN 2 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN2_MB4TO7_IRQn = 91,          /*!< CAN 2 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN2_MB8TO15_IRQn = 92,         /*!< CAN 2 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN2_MB16TO31_IRQn = 93,        /*!< CAN 2 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN2_MB32TO47_IRQn = 94,        /*!< CAN 2 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN2_MB48TO63_IRQn = 95,        /*!< CAN 2 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN3_BUSOFF_IRQn = 96,          /*!< CAN 3 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN3_ERR_IRQn = 97,             /*!< CAN 3 ERROR INTERRUPT */
    CAN3_PNWAKE_IRQn = 98,          /*!< CAN 3 WAKEUP INTERRUPT */
    CAN3_MB0_IRQn = 99,             /*!< CAN 3 MESSAGE BUFFER 0 INTERRUPT */
    CAN3_MB1_IRQn = 100,            /*!< CAN 3 MESSAGE BUFFER 1 INTERRUPT */
    CAN3_MB2TO3_IRQn = 101,         /*!< CAN 3 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN3_MB4TO7_IRQn = 102,         /*!< CAN 3 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN3_MB8TO15_IRQn = 103,        /*!< CAN 3 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN3_MB16TO31_IRQn = 104,       /*!< CAN 3 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN3_MB32TO47_IRQn = 105,       /*!< CAN 3 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN3_MB48TO63_IRQn = 106,       /*!< CAN 3 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN4_BUSOFF_IRQn = 107,         /*!< CAN 4 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN4_ERR_IRQn = 108,            /*!< CAN 4 ERROR INTERRUPT */
    CAN4_PNWAKE_IRQn = 109,         /*!< CAN 4 WAKEUP INTERRUPT */
    CAN4_MB0_IRQn = 110,            /*!< CAN 4 MESSAGE BUFFER 0 INTERRUPT */
    CAN4_MB1_IRQn = 111,            /*!< CAN 4 MESSAGE BUFFER 1 INTERRUPT */
    CAN4_MB2TO3_IRQn = 112,         /*!< CAN 4 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN4_MB4TO7_IRQn = 113,         /*!< CAN 4 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN4_MB8TO15_IRQn = 114,        /*!< CAN 4 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN4_MB16TO31_IRQn = 115,       /*!< CAN 4 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN4_MB32TO47_IRQn = 116,       /*!< CAN 4 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN4_MB48TO63_IRQn = 117,       /*!< CAN 4 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN5_BUSOFF_IRQn = 118,         /*!< CAN 5 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN5_ERR_IRQn = 119,            /*!< CAN 5 ERROR INTERRUPT */
    CAN5_PNWAKE_IRQn = 120,         /*!< CAN 5 WAKEUP INTERRUPT */
    CAN5_MB0_IRQn = 121,            /*!< CAN 5 MESSAGE BUFFER 0 INTERRUPT */
    CAN5_MB1_IRQn = 122,            /*!< CAN 5 MESSAGE BUFFER 1 INTERRUPT */
    CAN5_MB2TO3_IRQn = 123,         /*!< CAN 5 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN5_MB4TO7_IRQn = 124,         /*!< CAN 5 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN5_MB8TO15_IRQn = 125,        /*!< CAN 5 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN5_MB16TO31_IRQn = 126,       /*!< CAN 5 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN5_MB32TO47_IRQn = 127,       /*!< CAN 5 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN5_MB48TO63_IRQn = 128,       /*!< CAN 5 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN6_BUSOFF_IRQn = 129,         /*!< CAN 6 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN6_ERR_IRQn = 130,            /*!< CAN 6 ERROR INTERRUPT */
    CAN6_PNWAKE_IRQn = 131,         /*!< CAN 6 WAKEUP INTERRUPT */
    CAN6_MB0_IRQn = 132,            /*!< CAN 6 MESSAGE BUFFER 0 INTERRUPT */
    CAN6_MB1_IRQn = 133,            /*!< CAN 6 MESSAGE BUFFER 1 INTERRUPT */
    CAN6_MB2TO3_IRQn = 134,         /*!< CAN 6 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN6_MB4TO7_IRQn = 135,         /*!< CAN 6 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN6_MB8TO15_IRQn = 136,        /*!< CAN 6 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN6_MB16TO31_IRQn = 137,       /*!< CAN 6 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN6_MB32TO47_IRQn = 138,       /*!< CAN 6 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN6_MB48TO63_IRQn = 139,       /*!< CAN 6 MESSAGE BUFFER 48-63 INTERRUPT */
    CAN7_BUSOFF_IRQn = 140,         /*!< CAN 7 BUS OFF/ BUS OFF DONE INTERRUPT */
    CAN7_ERR_IRQn = 141,            /*!< CAN 7 ERROR INTERRUPT */
    CAN7_PNWAKE_IRQn = 142,         /*!< CAN 7 WAKEUP INTERRUPT */
    CAN7_MB0_IRQn = 143,            /*!< CAN 7 MESSAGE BUFFER 0 INTERRUPT */
    CAN7_MB1_IRQn = 144,            /*!< CAN 7 MESSAGE BUFFER 1 INTERRUPT */
    CAN7_MB2TO3_IRQn = 145,         /*!< CAN 7 MESSAGE BUFFER 2-3 INTERRUPT */
    CAN7_MB4TO7_IRQn = 146,         /*!< CAN 7 MESSAGE BUFFER 4-7 INTERRUPT */
    CAN7_MB8TO15_IRQn = 147,        /*!< CAN 7 MESSAGE BUFFER 8-15 INTERRUPT */
    CAN7_MB16TO31_IRQn = 148,       /*!< CAN 7 MESSAGE BUFFER 16-31 INTERRUPT */
    CAN7_MB32TO47_IRQn = 149,       /*!< CAN 7 MESSAGE BUFFER 32-47 INTERRUPT */
    CAN7_MB48TO63_IRQn = 150,       /*!< CAN 7 MESSAGE BUFFER 48-63 INTERRUPT */
    XSPI_IRQn = 151,                /*!< XSPI INTERRUPT */
    KMU_IRQn = 152,                 /*!< KMU INTERRUPT */
    KMU_ECC_IRQn = 153,             /*!< KMU ECC INTERRUPT */
    TIM0_CH_IRQn = 154,             /*!< Tim0 tim_ch INTERRUPT */
    TIM0_FAULT_IRQn = 155,          /*!< Tim0 tim_fault INTERRUPT */
    TIM0_OVERFLOW_IRQn = 156,       /*!< Tim0 tim_ovfl INTERRUPT */
    TIM0_RLFL_IRQn = 157,           /*!< Tim0 tim_rlfl INTERRUPT */
    TIM1_CH_IRQn = 158,             /*!< Tim1 tim_ch INTERRUPT */
    TIM1_FAULT_IRQn = 159,          /*!< Tim1 tim_fault INTERRUPT */
    TIM1_OVERFLOW_IRQn = 160,       /*!< Tim1 tim_ovfl INTERRUPT */
    TIM1_RLFL_IRQn = 161,           /*!< Tim1 tim_rlfl INTERRUPT */
    TIM2_CH_IRQn = 162,             /*!< Tim2 tim_ch INTERRUPT */
    TIM2_FAULT_IRQn = 163,          /*!< Tim2 tim_fault INTERRUPT */
    TIM2_OVERFLOW_IRQn = 164,       /*!< Tim2 tim_ovfl INTERRUPT */
    TIM2_RLFL_IRQn = 165,           /*!< Tim2 tim_rlfl INTERRUPT */
    TIM3_CH_IRQn = 166,             /*!< Tim3 tim_ch INTERRUPT */
    TIM3_FAULT_IRQn = 167,          /*!< Tim3 tim_fault INTERRUPT */
    TIM3_OVERFLOW_IRQn = 168,       /*!< Tim3 tim_ovfl INTERRUPT */
    TIM3_RLFL_IRQn = 169,           /*!< Tim3 tim_rlfl INTERRUPT */
    TDG0_TCO_IRQn = 170,            /*!< TDG0 TCO INTERRUPT */
    TDG0_ERR_IRQn = 171,            /*!< TDG0 ERR INTERRUPT */
    TDG1_TCO_IRQn = 172,            /*!< TDG1 TCO INTERRUPT */
    TDG1_ERR_IRQn = 173,            /*!< TDG1 ERR INTERRUPT */
    I2S0_IRQn = 174,                /*!< I2S0 INTERRUPT */
    I2S1_IRQn = 175,                /*!< I2S1 INTERRUPT */
    PORTA_IRQn = 176,               /*!< PORT A INTERRUPT */
    PORTB_IRQn = 177,               /*!< PORT B INTERRUPT */
    PORTC_IRQn = 178,               /*!< PORT C INTERRUPT */
    PORTD_IRQn = 179,               /*!< PORT D INTERRUPT */
    PORTE_IRQn = 180,               /*!< PORT E INTERRUPT */
    STIM_CH0_IRQn = 181,            /*!< STIM CHANNEL0 INTERRUPT */
    RTC_ALARM_IRQn = 182,           /*!< RTC ALARM INTERRUPT */
    RTC_SECOND_IRQn = 183,          /*!< RTC SECOND INTERRUPT */
    AES_IRQn = 184,                 /*!< AES INTERRUPT */
    TRNG_IRQn = 185,                /*!< TRNG INTERRUPT */
    CMU0_IRQn = 186,                /*!< CMU0 INTERRUPT */
    CMU1_IRQn = 187,                /*!< CMU1 INTERRUPT */
    CMU2_IRQn = 188,                /*!< CMU2 INTERRUPT */
    SERU_PARITYERR_IRQn = 189,      /*!< SERU PARITY ERROR INTERRUPT */
    SERU_CHERR_IRQn = 190,          /*!< SERU CHANNEL ERROR INTERRUPT */
    SCC_IRQn = 191,                 /*!< SCC INTERRUPT */
    MCPWM0_CH_IRQn = 192,           /*!< MCPWM0 CH INTERRUPT */
    MCPWM0_FAULT_IRQn = 193,        /*!< MCPWM0 FAULT INTERRUPT */
    MCPWM0_OVERFLOW_IRQn = 194,     /*!< MCPWM0 OVERFLOW INTERRUPT */
    MCPWM0_RLFL_IRQn = 195,         /*!< MCPWM0 RLFL INTERRUPT */
    MCPWM1_CH_IRQn = 196,           /*!< MCPWM1 CH INTERRUPT */
    MCPWM1_FAULT_IRQn = 197,        /*!< MCPWM1 FAULT INTERRUPT */
    MCPWM1_OVERFLOW_IRQn = 198,     /*!< MCPWM1 OVERFLOW INTERRUPT */
    MCPWM1_RLFL_IRQn = 199,         /*!< MCPWM1 RLFL INTERRUPT */
    ADC0_IRQn = 200,                /*!< ADC0 INTERRUPT */
    ADC1_IRQn = 201,                /*!< ADC1 INTERRUPT */
    CMP0_IRQn = 202,                /*!< CMP0 INTERRUPT */
    FPU_ERR_IRQn = 203,             /*!< FPU ERROR INTERRUPT */
    CACHE_ERR_IRQn = 204,           /*!< CACHE ERROR INTERRUPT */
    HMAC_IRQn = 205,                /*!< HMAC INTERRUPT */
    SENT0_IRQn = 206,               /*!< SENT0 INTERRUPT */
    SENT1_IRQn = 207,               /*!< SENT1 INTERRUPT */
    TDG2_TCO_IRQn = 208,            /*!< TDG2 tco INTERRUPT */
    TDG2_ERR_IRQn = 209,            /*!< TDG2 err INTERRUPT */
    ADC2_IRQn = 210,                /*!< ADC2 INTERRUPT */
    CTIM_OVERFLOW_IRQn = 211,       /*!< CTIM overflow INTERRUPT */
    CTIM_RECF_IRQn = 212,           /*!< CTIM rising edge capture event INTERRUPT */
    CTIM_FECF_IRQn = 213,           /*!< CTIM falling edge capture event INTERRUPT */
    RESERVED214_IRQn = 214,         /*!< RESERVED126 INTERRUPT */
    PKC_IRQn = 215,                 /*!< PKC INTERRUPT */
    PKC_ECC_IRQn = 216,             /*!< PKC ECC INTERRUPT */
    STIM_CH1_IRQn = 217,            /*!< STIM CHANNEL1 INTERRUPT */
    STIM_CH2_IRQn = 218,            /*!< STIM CHANNEL2 INTERRUPT */
    STIM_CH3_IRQn = 219,            /*!< STIM CHANNEL3 INTERRUPT */
    CMU3_IRQn = 220,                /*!< CMU3 INTERRUPT */
    SPI4_TXAE_IRQn = 221,           /*!< SPI4 TXAE INTERRUPT */
    SPI4_TXO_IRQn = 222,            /*!< SPI4 TXO INTERRUPT */
    SPI4_RXAF_IRQn = 223,           /*!< SPI4 RXAF INTERRUPT */
    SPI4_RXU_IRQn = 224,            /*!< SPI4 RXU INTERRUPT */
    SPI4_EOJ_IRQn = 225,            /*!< SPI4 EOJ INTERRUPT */
    SPI4_ERR_IRQn = 226,            /*!< SPI4 ERR INTERRUPT */
    SPI5_TXAE_IRQn = 227,           /*!< SPI5 TXAE INTERRUPT */
    SPI5_TXO_IRQn = 228,            /*!< SPI5 TXO INTERRUPT */
    SPI5_RXAF_IRQn = 229,           /*!< SPI5 RXAF INTERRUPT */
    SPI5_RXU_IRQn = 230,            /*!< SPI5 RXU INTERRUPT */
    SPI5_EOJ_IRQn = 231,            /*!< SPI5 EOJ INTERRUPT */
    SPI5_ERR_IRQn = 232,            /*!< SPI5 ERR INTERRUPT */
    MCPWM2_CH_IRQn = 233,           /*!< MCPWM2 CH INTERRUPT */
    MCPWM2_FAULT_IRQn = 234,        /*!< MCPWM2 FAULT INTERRUPT */
    MCPWM2_OVERFLOW_IRQn = 235,     /*!< MCPWM2 OVERFLOW INTERRUPT */
    MCPWM2_RLFL_IRQn = 236,         /*!< MCPWM2 RLFL INTERRUPT */
    I2C2_IRQn = 237,                /*!< I2C2 INTERRUPT */
    I2C3_IRQn = 238,                /*!< I2C3 INTERRUPT */
    RESERVED239_IRQn = 239          /*!< RESERVED INTERRUPT */
} Z20_IrqNumType;

/**
  @brief  Structure type to access the System Control and ID Register not in the SCB.
 */
typedef struct
{
      uint32 RESERVED0[HF_SIZE_1];
  RO  uint32 ICTR;                   /*!< Offset: 0x004 (R/ )  Interrupt Controller Type Register */
  RW  uint32 ACTLR;                  /*!< Offset: 0x008 (R/W)  Auxiliary Control Register */
} Z20_SCnSCBType;

/**
 * @brief  Structure type to access the System Control Block (SCB).
 */
typedef struct
{
  RO uint32 CPUID;                  /*!< Offset: 0x000 (R/ )  CPUID Base Register */
  RW uint32 ICSR;                   /*!< Offset: 0x004 (R/W)  Interrupt Control and State Register */
  RW uint32 VTOR;                   /*!< Offset: 0x008 (R/W)  Vector Table Offset Register */
  RW uint32 AIRCR;                  /*!< Offset: 0x00C (R/W)  Application Interrupt and Reset Control Register */
  RW uint32 SCR;                    /*!< Offset: 0x010 (R/W)  System Control Register */
  RW uint32 CCR;                    /*!< Offset: 0x014 (R/W)  Configuration Control Register */
  RW uint8  SHP[HF_SIZE_12];               /*!< Offset: 0x018 (R/W)  System Handlers Priority Registers (4-7, 8-11, 12-15) */
  RW uint32 SHCSR;                  /*!< Offset: 0x024 (R/W)  System Handler Control and State Register */
  RW uint32 CFSR;                   /*!< Offset: 0x028 (R/W)  Configurable Fault Status Register */
  RW uint32 HFSR;                   /*!< Offset: 0x02C (R/W)  HardFault Status Register */
  RW uint32 DFSR;                   /*!< Offset: 0x030 (R/W)  Debug Fault Status Register */
  RW uint32 MMFAR;                  /*!< Offset: 0x034 (R/W)  MemManage Fault Address Register */
  RW uint32 BFAR;                   /*!< Offset: 0x038 (R/W)  BusFault Address Register */
  RW uint32 AFSR;                   /*!< Offset: 0x03C (R/W)  Auxiliary Fault Status Register */
  RO uint32 PFR[HF_SIZE_2];                /*!< Offset: 0x040 (R/ )  Processor Feature Register */
  RO uint32 DFR;                    /*!< Offset: 0x048 (R/ )  Debug Feature Register */
  RO uint32 ADR;                    /*!< Offset: 0x04C (R/ )  Auxiliary Feature Register */
  RO uint32 MMFR[HF_SIZE_4];               /*!< Offset: 0x050 (R/ )  Memory Model Feature Register */
  RO uint32 ISAR[HF_SIZE_5];               /*!< Offset: 0x060 (R/ )  Instruction Set Attributes Register */
     uint32 RESERVED0[HF_SIZE_5];
  RW uint32 CPACR;                  /*!< Offset: 0x088 (R/W)  Coprocessor Access Control Register */
} Z20_SCBType;

/**
  @brief  Structure type to access the System Timer (SysTick).
 */
typedef struct
{
  RW uint32 CTRL;                   /*!< Offset: 0x000 (R/W)  SysTick Control and Status Register */
  RW uint32 LOAD;                   /*!< Offset: 0x004 (R/W)  SysTick Reload Value Register */
  RW uint32 VAL;                    /*!< Offset: 0x008 (R/W)  SysTick Current Value Register */
  RO uint32 CALIB;                  /*!< Offset: 0x00C (R/ )  SysTick Calibration Register */
} Z20_SysTickType;

/**
 * @brief  Structure type to access the Nested Vectored Interrupt Controller (NVIC).
 */
typedef struct
{
  RW uint32 ISER[HF_SIZE_8];               /*!< Offset: 0x000 (R/W)  Interrupt Set Enable Register */
     uint32 RESERVED0[HF_SIZE_24];
  RW uint32 ICER[HF_SIZE_8];               /*!< Offset: 0x080 (R/W)  Interrupt Clear Enable Register */
     uint32 RSERVED1[HF_SIZE_24];
  RW uint32 ISPR[HF_SIZE_8];               /*!< Offset: 0x100 (R/W)  Interrupt Set Pending Register */
     uint32 RESERVED2[HF_SIZE_24];
  RW uint32 ICPR[HF_SIZE_8];               /*!< Offset: 0x180 (R/W)  Interrupt Clear Pending Register */
     uint32 RESERVED3[HF_SIZE_24];
  RW uint32 IABR[HF_SIZE_8];               /*!< Offset: 0x200 (R/W)  Interrupt Active bit Register */
     uint32 RESERVED4[HF_SIZE_56];
  RW uint8  IP[HF_SIZE_240];               /*!< Offset: 0x300 (R/W)  Interrupt Priority Register (8Bit wide) */
     uint32 RESERVED5[HF_SIZE_644];
  WO uint32 STIR;                   /*!< Offset: 0xE00 ( /W)  Software Trigger Interrupt Register */
}Z20_NVICType;

/**
 * @brief  Structure type to access the Memory Protection Unit (MPU).
 */
typedef struct
{
    RO uint32 TYPE;    /*!< Offset: 0x000 (R/ )  MPU Type Register */
    RW uint32 CTRL;    /*!< Offset: 0x004 (R/W)  MPU Control Register */
    RW uint32 RNR;     /*!< Offset: 0x008 (R/W)  MPU Region RNRber Register */
    RW uint32 RBAR;    /*!< Offset: 0x00C (R/W)  MPU Region Base Address Register */
    RW uint32 RASR;    /*!< Offset: 0x010 (R/W)  MPU Region Attribute and Size Register */
    RW uint32 RBAR_A1; /*!< Offset: 0x014 (R/W)  MPU another name of Region Base Address Register */
    RW uint32
        RASR_A1; /*!< Offset: 0x018 (R/W)  MPU another name of Region Attribute and Size Register */
    RW uint32 RBAR_A2; /*!< Offset: 0x01C (R/W)  MPU another name of Region Base Address Register */
    RW uint32 RASR_A2; /*!< Offset: 0x020 (R/W)  MMPU another name of Region Attribute and Size
                          Register */
    RW uint32 RBAR_A3; /*!< Offset: 0x024 (R/W)  MPU another name of Region Base Address Register */
    RW uint32
        RASR_A3; /*!< Offset: 0x028 (R/W)  MPU another name of Region Attribute and Size Register */
} Z20_MPUType;

/**
  @brief  Structure type to access the Data Watchpoint and Trace Register (DWT).
 */
typedef struct
{
  RW uint32 CTRL;                   /*!< Offset: 0x000 (R/W)  Control Register */
  RW uint32 CYCCNT;                 /*!< Offset: 0x004 (R/W)  Cycle Count Register */
  RW uint32 CPICNT;                 /*!< Offset: 0x008 (R/W)  CPI Count Register */
  RW uint32 EXCCNT;                 /*!< Offset: 0x00C (R/W)  Exception Overhead Count Register */
  RW uint32 SLEEPCNT;               /*!< Offset: 0x010 (R/W)  Sleep Count Register */
  RW uint32 LSUCNT;                 /*!< Offset: 0x014 (R/W)  LSU Count Register */
  RW uint32 FOLDCNT;                /*!< Offset: 0x018 (R/W)  Folded-instruction Count Register */
  RO uint32 PCSR;                   /*!< Offset: 0x01C (R/ )  Program Counter Sample Register */
  RW uint32 COMP0;                  /*!< Offset: 0x020 (R/W)  Comparator Register 0 */
  RW uint32 MASK0;                  /*!< Offset: 0x024 (R/W)  Mask Register 0 */
  RW uint32 FUNCTION0;              /*!< Offset: 0x028 (R/W)  Function Register 0 */
     uint32 RESERVED0[HF_SIZE_1];
  RW uint32 COMP1;                  /*!< Offset: 0x030 (R/W)  Comparator Register 1 */
  RW uint32 MASK1;                  /*!< Offset: 0x034 (R/W)  Mask Register 1 */
  RW uint32 FUNCTION1;              /*!< Offset: 0x038 (R/W)  Function Register 1 */
     uint32 RESERVED1[HF_SIZE_1];
  RW uint32 COMP2;                  /*!< Offset: 0x040 (R/W)  Comparator Register 2 */
  RW uint32 MASK2;                  /*!< Offset: 0x044 (R/W)  Mask Register 2 */
  RW uint32 FUNCTION2;              /*!< Offset: 0x048 (R/W)  Function Register 2 */
     uint32 RESERVED2[HF_SIZE_1];
  RW uint32 COMP3;                  /*!< Offset: 0x050 (R/W)  Comparator Register 3 */
  RW uint32 MASK3;                  /*!< Offset: 0x054 (R/W)  Mask Register 3 */
  RW uint32 FUNCTION3;              /*!< Offset: 0x058 (R/W)  Function Register 3 */
} Z20_DWTType;

/**
  @brief  Structure type to access the Core Debug Register (CoreDebug).
 */
typedef struct
{
  RW uint32 DHCSR;                  /*!< Offset: 0x000 (R/W)  Debug Halting Control and Status Register */
  WO uint32 DCRSR;                  /*!< Offset: 0x004 ( /W)  Debug Core Register Selector Register */
  RW uint32 DCRDR;                  /*!< Offset: 0x008 (R/W)  Debug Core Register Data Register */
  RW uint32 DEMCR;                  /*!< Offset: 0x00C (R/W)  Debug Exception and Monitor Control Register */
} Z20_CoreDebugType;

/**
  @brief  Structure type to access the Floating Point Unit (FPU).
 */
typedef struct
{
     uint32 RESERVED0[HF_SIZE_1];
  RW uint32 FPCCR;                  /*!< Offset: 0x004 (R/W)  Floating-Point Context Control Register */
  RW uint32 FPCAR;                  /*!< Offset: 0x008 (R/W)  Floating-Point Context Address Register */
  RW uint32 FPDSCR;                 /*!< Offset: 0x00C (R/W)  Floating-Point Default Status Control Register */
  RO uint32 MVFR0;                  /*!< Offset: 0x010 (R/ )  Media and FP Feature Register 0 */
  RO uint32 MVFR1;                  /*!< Offset: 0x014 (R/ )  Media and FP Feature Register 1 */
} Z20_FPUType;

/* Memory mapping of Core Hardware */
#define Z20_SCS_BASE            (0xE000E000U)                            /*!< System Control Space Base Address */
#define Z20_ITM_BASE            (0xE0000000U)                            /*!< ITM Base Address */
#define Z20_DWT_BASE            (0xE0001000U)                            /*!< DWT Base Address */
#define Z20_CORE_DEBUG_BASE     (0xE000EDF0U)                            /*!< Core Debug Base Address */
#define Z20_SYSTICK_BASE        (Z20_SCS_BASE +  0x0010U)                    /*!< SysTick Base Address */
#define Z20_NVIC_BASE           (Z20_SCS_BASE +  0x0100U)                    /*!< NVIC Base Address */
#define Z20_SCB_BASE            (Z20_SCS_BASE +  0x0D00U)                    /*!< System Control Block Base Address */

#define Z20_SCnSCB              ((Z20_SCnSCBType    *)     Z20_SCS_BASE      )   /*!< System control Register not in SCB */
#define Z20_SCB                 ((Z20_SCBType       *)     Z20_SCB_BASE      )   /*!< SCB configuration struct */
#define Z20_SYSTICK             ((Z20_SysTickType   *)     Z20_SYSTICK_BASE  )   /*!< SysTick configuration struct */
#define Z20_NVIC                ((Z20_NVICType      *)     Z20_NVIC_BASE     )   /*!< NVIC configuration struct */
#define Z20_DWT                 ((Z20_DWTType       *)     Z20_DWT_BASE      )   /*!< DWT configuration struct */
#define Z20_CORE_DEBUG          ((Z20_CoreDebugType *)    Z20_CORE_DEBUG_BASE)   /*!< Core Debug configuration struct */
#define Z20_FPU_BASE            (Z20_SCS_BASE +  0x0F30U)                       /*!< Floating Point Unit */
#define Z20_FPU                 ((Z20_FPUType       *)     Z20_FPU_BASE      )   /*!< Floating Point Unit */

#define Z20_MPU_BASE (Z20_SCS_BASE + 0x0D90U)
#define Z20_MPU      ((Z20_MPUType *)Z20_MPU_BASE)

/**
 * Peripheral Register Defination
 */
struct Reg_Adc_Bf {

    uint8 zReserved0x00[HF_SIZE_12];   /*pad 0x00 - 0B*/
	
    /* 0xc*/
    struct {
           uint32 ADC_EN                  : HF_BITS_1;  /* [0]            rw         */
           uint32 DOZEN                   : HF_BITS_1;  /* [1]            rw         */
           uint32 RSVD_2                  : HF_BITS_1;  /* [2]            ro         */
           uint32 RST                     : HF_BITS_1;  /* [3]            wo         */
           uint32 NORM_ABORT              : HF_BITS_1;  /* [4]            rw         */
           uint32 INJT_ABORT              : HF_BITS_1;  /* [5]            rw         */
           uint32 ALL_ABORT               : HF_BITS_1;  /* [6]            rw         */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 ADC_GROUP0_SWTRIG       : HF_BITS_1;  /* [8]            wo         */
           uint32 ADC_GROUP1_SWTRIG       : HF_BITS_1;  /* [9]            wo         */
           uint32 ADC_GROUP2_SWTRIG       : HF_BITS_1;  /* [10]           wo         */
           uint32 ADC_GROUP3_SWTRIG       : HF_BITS_1;  /* [11]           wo         */
           uint32 ADC_GROUP4_SWTRIG       : HF_BITS_1;  /* [12]           wo         */
           uint32 ADC_GROUP5_SWTRIG       : HF_BITS_1;  /* [13]           wo         */
           uint32 ADC_INJT_SWTRIG         : HF_BITS_1;  /* [14]           wo         */
           uint32 RSVD_31_15              :HF_BITS_17;  /* [31:15]        ro         */
    } ADC_CTRL;

    /* 0x10*/
    struct {
           uint32 FWM0                    : HF_BITS_1;  /* [0]            rw1c       */
           uint32 FOF0                    : HF_BITS_1;  /* [1]            rw1c       */
           uint32 FWM1                    : HF_BITS_1;  /* [2]            rw1c       */
           uint32 FOF1                    : HF_BITS_1;  /* [3]            rw1c       */
           uint32 DMA0_REQ                : HF_BITS_1;  /* [4]            ro         */
           uint32 DMA1_REQ                : HF_BITS_1;  /* [5]            ro         */
           uint32 AWDG_INT                : HF_BITS_1;  /* [6]            rw1c       */
           uint32 SCOM0_INT               : HF_BITS_1;  /* [7]            rw1c       */
           uint32 SCOM1_INT               : HF_BITS_1;  /* [8]            rw1c       */
           uint32 SCOM2_INT               : HF_BITS_1;  /* [9]            rw1c       */
           uint32 SCOM3_INT               : HF_BITS_1;  /* [10]           rw1c       */
           uint32 SCOM4_INT               : HF_BITS_1;  /* [11]           rw1c       */
           uint32 SCOM5_INT               : HF_BITS_1;  /* [12]           rw1c       */
           uint32 SCOM_INJT_INT           : HF_BITS_1;  /* [13]           rw1c       */
           uint32 CCOM0_INT               : HF_BITS_1;  /* [14]           rw1c       */
           uint32 CCOM1_INT               : HF_BITS_1;  /* [15]           rw1c       */
           uint32 CCOM2_INT               : HF_BITS_1;  /* [16]           rw1c       */
           uint32 CCOM3_INT               : HF_BITS_1;  /* [17]           rw1c       */
           uint32 CCOM4_INT               : HF_BITS_1;  /* [18]           rw1c       */
           uint32 CCOM5_INT               : HF_BITS_1;  /* [19]           rw1c       */
           uint32 CCOM_INJT_INT           : HF_BITS_1;  /* [20]           rw1c       */
           uint32 NORMAL_ABORT            : HF_BITS_1;  /* [21]           rw1c       */
           uint32 INJT_ABORT              : HF_BITS_1;  /* [22]           rw1c       */
           uint32 RSVD_23                 : HF_BITS_1;  /* [23]           ro         */
           uint32 SELFT_S_COM_FLAG        : HF_BITS_1;  /* [24]           rw1c       */
           uint32 TC_ERR                  : HF_BITS_1;  /* [25]           rw1c       */
           uint32 RSVD_27_26              : HF_BITS_2;  /* [27:26]        ro         */
           uint32 INJT_BUSY               : HF_BITS_1;  /* [28]           ro         */
           uint32 NORMAL_BUSY             : HF_BITS_1;  /* [29]           ro         */
           uint32 CLK_AUTO_ON             : HF_BITS_1;  /* [30]           ro         */
           uint32 ADC_PWON                : HF_BITS_1;  /* [31]           ro         */
    } ADC_STAT;

    /* 0x14*/
    struct {
           uint32 FWM0_IE                 : HF_BITS_1;  /* [0]            rw         */
           uint32 FOF0_IE                 : HF_BITS_1;  /* [1]            rw         */
           uint32 FWM1_IE                 : HF_BITS_1;  /* [2]            rw         */
           uint32 FOF1_IE                 : HF_BITS_1;  /* [3]            rw         */
           uint32 FWM0DE                  : HF_BITS_1;  /* [4]            rw         */
           uint32 FWM1DE                  : HF_BITS_1;  /* [5]            rw         */
           uint32 AWDG_INT_IE             : HF_BITS_1;  /* [6]            rw         */
           uint32 CCOM_IE                 : HF_BITS_1;  /* [7]            rw         */
           uint32 INJT_CCOM_IE            : HF_BITS_1;  /* [8]            rw         */
           uint32 SCOM_IE                 : HF_BITS_1;  /* [9]            rw         */
           uint32 INJT_SCOM_IE            : HF_BITS_1;  /* [10]           rw         */
           uint32 NORMAL_ABORT_IE         : HF_BITS_1;  /* [11]           rw         */
           uint32 INJT_ABORT_IE           : HF_BITS_1;  /* [12]           rw         */
           uint32 RSVD_13                 : HF_BITS_1;  /* [13]           ro         */
           uint32 SELFT_S_COM_IE          : HF_BITS_1;  /* [14]           rw         */
           uint32 ERR_INT_IE              : HF_BITS_1;  /* [15]           rw         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } ADC_IE;

    /* 0x18*/
    struct {
           uint32 RSVD_0                  : HF_BITS_1;  /* [0]            ro         */
           uint32 AUTO_OFF                : HF_BITS_1;  /* [1]            rw         */
           uint32 WAIT_EN                 : HF_BITS_1;  /* [2]            rw         */
           uint32 REF_SEL                 : HF_BITS_1;  /* [3]            rw         */
           uint32 STOP_PWON               : HF_BITS_1;  /* [4]            rw         */
           uint32 CLK_AUTO_OFF            : HF_BITS_1;  /* [5]            rw         */
           uint32 ADC_CAL_EN              : HF_BITS_1;  /* [6]            rw         */
           uint32 TS_CAL_EN               : HF_BITS_1;  /* [7]            rw         */
           uint32 HS_MODE                 : HF_BITS_1;  /* [8]            rw         */
           uint32 RSVD_15_9               : HF_BITS_7;  /* [15:9]         ro         */
           uint32 RES                     : HF_BITS_2;  /* [17:16]        rw         */
           uint32 RSVD_23_18              : HF_BITS_6;  /* [23:18]        ro         */
           uint32 AVGS                    : HF_BITS_3;  /* [26:24]        rw         */
           uint32 RSVD_31_27              : HF_BITS_5;  /* [31:27]        ro         */
    } ADC_CFG;

    uint8 zReserved0x01C[HF_SIZE_4];   /*pad 0x01C - 01F*/
	
    /* 0x20*/
    struct {
           uint32 STABLE_T                :HF_BITS_11;  /* [10:0]         rw         */
           uint32 RSVD_15_11              : HF_BITS_5;  /* [15:11]        ro         */
           uint32 ITS                     :HF_BITS_10;  /* [25:16]        rw         */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]        ro         */
    } ADC_TCFG;

    /* 0x24*/
    struct {
           uint32 SMP_S0                  : HF_BITS_8;  /* [7:0]          rw         */
           uint32 SMP_S1                  : HF_BITS_8;  /* [15:8]         rw         */
           uint32 SMP_S2                  : HF_BITS_6;  /* [21:16]        rw         */
           uint32 SMP_S3                  :HF_BITS_10;  /* [31:22]        rw         */
    } ADC_SMPT0;

    /* 0x28*/
    struct {
           uint32 SMP_S4                  : HF_BITS_8;  /* [7:0]          rw         */
           uint32 SMP_S5                  : HF_BITS_6;  /* [13:8]         rw         */
           uint32 SMP_S6                  : HF_BITS_6;  /* [19:14]        rw         */
           uint32 SMP_S7                  :HF_BITS_12;  /* [31:20]        rw         */
    } ADC_SMPT1;

    /* 0x2c*/
    struct {
           uint32 CH0_SMP                 : HF_BITS_3;  /* [2:0]          rw         */
           uint32 CH1_SMP                 : HF_BITS_3;  /* [5:3]          rw         */
           uint32 CH2_SMP                 : HF_BITS_3;  /* [8:6]          rw         */
           uint32 CH3_SMP                 : HF_BITS_3;  /* [11:9]         rw         */
           uint32 CH4_SMP                 : HF_BITS_3;  /* [14:12]        rw         */
           uint32 CH5_SMP                 : HF_BITS_3;  /* [17:15]        rw         */
           uint32 CH6_SMP                 : HF_BITS_3;  /* [20:18]        rw         */
           uint32 CH7_SMP                 : HF_BITS_3;  /* [23:21]        rw         */
           uint32 CH8_SMP                 : HF_BITS_3;  /* [26:24]        rw         */
           uint32 CH9_SMP                 : HF_BITS_3;  /* [29:27]        rw         */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]        ro         */
    } ADC_SMP_SEL[HF_SIZE_4];

    /* 0x3c*/
    struct {
           uint32 CH0_SMP                 : HF_BITS_3;  /* [2:0]          rw         */
           uint32 CH1_SMP                 : HF_BITS_3;  /* [5:3]          rw         */
           uint32 CH2_SMP                 : HF_BITS_3;  /* [8:6]          rw         */
           uint32 CH3_SMP                 : HF_BITS_3;  /* [11:9]         rw         */
           uint32 CH4_SMP                 : HF_BITS_3;  /* [14:12]        rw         */
           uint32 CH5_SMP                 : HF_BITS_3;  /* [17:15]        rw         */
           uint32 CH6_SMP                 : HF_BITS_3;  /* [20:18]        rw         */
           uint32 CH7_SMP                 : HF_BITS_3;  /* [23:21]        rw         */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } ADC_SMP_SEL4;

    /* 0x40*/
    struct {
           uint32 FCOUNT                  : HF_BITS_7;  /* [6:0]          ro         */
           uint32 RSVD_15_7               : HF_BITS_9;  /* [15:7]         ro         */
           uint32 FWMARK                  : HF_BITS_6;  /* [21:16]        rw         */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]        ro         */
           uint32 FDRD                    : HF_BITS_7;  /* [30:24]        rw         */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } ADC_FCTRL0;

    /* 0x44*/
    struct {
           uint32 FCOUNT                  : HF_BITS_7;  /* [6:0]          ro         */
           uint32 RSVD_15_7               : HF_BITS_9;  /* [15:7]         ro         */
           uint32 FWMARK                  : HF_BITS_6;  /* [21:16]        rw         */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]        ro         */
           uint32 FDRD                    : HF_BITS_7;  /* [30:24]        rw         */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } ADC_FCTRL1;

    /* 0x48*/
    struct {
           uint32 GRP0                    : HF_BITS_1;  /* [0]            rw         */
           uint32 GRP1                    : HF_BITS_1;  /* [1]            rw         */
           uint32 GRP2                    : HF_BITS_1;  /* [2]            rw         */
           uint32 GRP3                    : HF_BITS_1;  /* [3]            rw         */
           uint32 GRP4                    : HF_BITS_1;  /* [4]            rw         */
           uint32 GRP5                    : HF_BITS_1;  /* [5]            rw         */
           uint32 GRP_INJT                : HF_BITS_1;  /* [6]            rw         */
           uint32 SELFT_S                 : HF_BITS_1;  /* [7]            rw         */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         ro         */
    } ADC_FIFO_SEL;

    /* 0x4c*/
    struct {
           uint32 DATA                    :HF_BITS_13;  /* [12:0]         ro         */
           uint32 CHANNEL                 : HF_BITS_6;  /* [18:13]        ro         */
           uint32 GRPID                   : HF_BITS_3;  /* [21:19]        ro         */
           uint32 TIMESTAMP               :HF_BITS_10;  /* [31:22]        ro         */
    } ADC_DATA_RD[HF_SIZE_2];


    uint8 zReserved0x054[HF_SIZE_8];   /*pad 0x054 - 05B*/

    /* 0x5c*/
    struct {
           uint32 ADC_CAL_OFFSET          :HF_BITS_13;  /* [12:0]         rw         */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 ADC_CAL_GAIN            :HF_BITS_13;  /* [28:16]        rw         */
           uint32 RSVD_30_29              : HF_BITS_2;  /* [30:29]        ro         */
           uint32 ADC_CAL_LOCK            : HF_BITS_1;  /* [31]           rw         */
    } ADC_CAL_VAL;

    /* 0x60*/
    struct {
           uint32 TS_CAL_OFFSET           :HF_BITS_13;  /* [12:0]         rw         */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 TS_CAL_GAIN             :HF_BITS_13;  /* [28:16]        rw         */
           uint32 RSVD_30_29              : HF_BITS_2;  /* [30:29]        ro         */
           uint32 TS_CAL_LOCK             : HF_BITS_1;  /* [31]           rw         */
    } ADC_TS_CAL;

    /* 0x64*/
    struct {
           uint32 TS_CAL_OFFSET           :HF_BITS_13;  /* [12:0]         rw         */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 TS_CAL_GAIN             :HF_BITS_13;  /* [28:16]        rw         */
           uint32 RSVD_30_29              : HF_BITS_2;  /* [30:29]        ro         */
           uint32 TS_CAL_LOCK             : HF_BITS_1;  /* [31]           rw         */
    } ADC_TS_CAL_CALU;

    /* 0x68*/
    struct {
           uint32 AWDG_FLAG               : HF_BITS_8;  /* [7:0]          ro         */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         ro         */
    } ADC_AWDG_CH_STAT;

    /* 0x6c*/
	struct {
    struct {
           uint32 EN                      : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_3_1                : HF_BITS_3;  /* [3:1]          ro         */
           uint32 MODE                    : HF_BITS_2;  /* [5:4]          rw         */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 CH_SEL                  : HF_BITS_6;  /* [13:8]         rw         */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        ro         */
    } ADC_AWDG_CFG;

    /* 0x70*/
    struct {
           uint32 THL                     :HF_BITS_13;  /* [12:0]         rw         */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 THH                     :HF_BITS_13;  /* [28:16]        rw         */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } ADC_AWDG_THLD;
    } ADC_AWDG_CFG_THLD[HF_SIZE_8];


    uint8 zReserved0x0AC[HF_SIZE_20];   /*pad 0x0AC - 0BF*/

    /* 0xc0*/
    struct {
           uint32 GRP_EN                  : HF_BITS_1;  /* [0]            rw         */
           uint32 LOOP_DEPTH              : HF_BITS_5;  /* [5:1]          rw         */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 LOOP_CYCLE              : HF_BITS_8;  /* [15:8]         rw         */
           uint32 LOOP_FINISH_INT_EN      : HF_BITS_1;  /* [16]           rw         */
           uint32 GRP_BUSY                : HF_BITS_1;  /* [17]           ro         */
           uint32 RSVD_28_18              :HF_BITS_11;  /* [28:18]        ro         */
           uint32 TRIG_EDG                : HF_BITS_1;  /* [29]           rw         */
           uint32 TRIG_SOURCE_TMU         : HF_BITS_1;  /* [30]           rw         */
           uint32 TRIG_SOURCE_TDG         : HF_BITS_1;  /* [31]           rw         */
    } ADC_CMD_GROUP_CFG[HF_SIZE_5];


    /* 0xd4*/
    struct {
           uint32 GRP_EN                  : HF_BITS_1;  /* [0]            rw         */
           uint32 LOOP_DEPTH              : HF_BITS_6;  /* [6:1]          rw         */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 LOOP_CYCLE              : HF_BITS_8;  /* [15:8]         rw         */
           uint32 LOOP_FINISH_INT_EN      : HF_BITS_1;  /* [16]           rw         */
           uint32 GRP_BUSY                : HF_BITS_1;  /* [17]           ro         */
           uint32 RSVD_28_18              :HF_BITS_11;  /* [28:18]        ro         */
           uint32 TRIG_EDG                : HF_BITS_1;  /* [29]           rw         */
           uint32 TRIG_SOURCE_TMU         : HF_BITS_1;  /* [30]           rw         */
           uint32 TRIG_SOURCE_TDG         : HF_BITS_1;  /* [31]           rw         */
    } ADC_CMD_GROUP5_CFG;


    /* 0xd8*/
    struct {
           uint32 GRP_EN                  : HF_BITS_1;  /* [0]            rw         */
           uint32 LOOP_DEPTH              : HF_BITS_5;  /* [5:1]          rw         */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 LOOP_CYCLE              : HF_BITS_8;  /* [15:8]         rw         */
           uint32 LOOP_FINISH_INT_EN      : HF_BITS_1;  /* [16]           rw         */
           uint32 GRP_BUSY                : HF_BITS_1;  /* [17]           ro         */
           uint32 RSVD_28_18              :HF_BITS_11;  /* [28:18]        ro         */
           uint32 TRIG_EDG                : HF_BITS_1;  /* [29]           rw         */
           uint32 TRIG_SOURCE_TMU         : HF_BITS_1;  /* [30]           rw         */
           uint32 TRIG_SOURCE_TDG         : HF_BITS_1;  /* [31]           rw         */
    } ADC_CMD_INJT_CFG;


    /* 0xdc*/
    struct {
           uint16 GPR_DLY                 :HF_BITS_16;  /* [15:0]         rw         */
    } ADC_GROUP_TRIG_DLY_CFG[HF_SIZE_6];


    /* 0xe8*/
    struct {
           uint32 GPR_INJT_DLY            :HF_BITS_16;  /* [15:0]         rw         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } ADC_GROUP_TRIG_DLY_CFG3;


    /* 0xec*/
    struct {
           uint32 CM0_COMPLETE            : HF_BITS_1;  /* [0]            ro         */
           uint32 CM1_COMPLETE            : HF_BITS_1;  /* [1]            ro         */
           uint32 CM2_COMPLETE            : HF_BITS_1;  /* [2]            ro         */
           uint32 CM3_COMPLETE            : HF_BITS_1;  /* [3]            ro         */
           uint32 CM4_COMPLETE            : HF_BITS_1;  /* [4]            ro         */
           uint32 CM5_COMPLETE            : HF_BITS_1;  /* [5]            ro         */
           uint32 CM6_COMPLETE            : HF_BITS_1;  /* [6]            ro         */
           uint32 CM7_COMPLETE            : HF_BITS_1;  /* [7]            ro         */
           uint32 CM8_COMPLETE            : HF_BITS_1;  /* [8]            ro         */
           uint32 CM9_COMPLETE            : HF_BITS_1;  /* [9]            ro         */
           uint32 CM10_COMPLETE           : HF_BITS_1;  /* [10]           ro         */
           uint32 CM11_COMPLETE           : HF_BITS_1;  /* [11]           ro         */
           uint32 CM12_COMPLETE           : HF_BITS_1;  /* [12]           ro         */
           uint32 CM13_COMPLETE           : HF_BITS_1;  /* [13]           ro         */
           uint32 CM14_COMPLETE           : HF_BITS_1;  /* [14]           ro         */
           uint32 CM15_COMPLETE           : HF_BITS_1;  /* [15]           ro         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } ADC_CMD_GROUP_STAT[HF_SIZE_5];


    /* 0x100*/
    struct {
           uint32 CM0_COMPLETE            : HF_BITS_1;  /* [0]            ro         */
           uint32 CM1_COMPLETE            : HF_BITS_1;  /* [1]            ro         */
           uint32 CM2_COMPLETE            : HF_BITS_1;  /* [2]            ro         */
           uint32 CM3_COMPLETE            : HF_BITS_1;  /* [3]            ro         */
           uint32 CM4_COMPLETE            : HF_BITS_1;  /* [4]            ro         */
           uint32 CM5_COMPLETE            : HF_BITS_1;  /* [5]            ro         */
           uint32 CM6_COMPLETE            : HF_BITS_1;  /* [6]            ro         */
           uint32 CM7_COMPLETE            : HF_BITS_1;  /* [7]            ro         */
           uint32 CM8_COMPLETE            : HF_BITS_1;  /* [8]            ro         */
           uint32 CM9_COMPLETE            : HF_BITS_1;  /* [9]            ro         */
           uint32 CM10_COMPLETE           : HF_BITS_1;  /* [10]           ro         */
           uint32 CM11_COMPLETE           : HF_BITS_1;  /* [11]           ro         */
           uint32 CM12_COMPLETE           : HF_BITS_1;  /* [12]           ro         */
           uint32 CM13_COMPLETE           : HF_BITS_1;  /* [13]           ro         */
           uint32 CM14_COMPLETE           : HF_BITS_1;  /* [14]           ro         */
           uint32 CM15_COMPLETE           : HF_BITS_1;  /* [15]           ro         */
           uint32 CM16_COMPLETE           : HF_BITS_1;  /* [16]           ro         */
           uint32 CM17_COMPLETE           : HF_BITS_1;  /* [17]           ro         */
           uint32 CM18_COMPLETE           : HF_BITS_1;  /* [18]           ro         */
           uint32 CM19_COMPLETE           : HF_BITS_1;  /* [19]           ro         */
           uint32 CM20_COMPLETE           : HF_BITS_1;  /* [20]           ro         */
           uint32 CM21_COMPLETE           : HF_BITS_1;  /* [21]           ro         */
           uint32 CM22_COMPLETE           : HF_BITS_1;  /* [22]           ro         */
           uint32 CM23_COMPLETE           : HF_BITS_1;  /* [23]           ro         */
           uint32 CM24_COMPLETE           : HF_BITS_1;  /* [24]           ro         */
           uint32 CM25_COMPLETE           : HF_BITS_1;  /* [25]           ro         */
           uint32 CM26_COMPLETE           : HF_BITS_1;  /* [26]           ro         */
           uint32 CM27_COMPLETE           : HF_BITS_1;  /* [27]           ro         */
           uint32 CM28_COMPLETE           : HF_BITS_1;  /* [28]           ro         */
           uint32 CM29_COMPLETE           : HF_BITS_1;  /* [29]           ro         */
           uint32 CM30_COMPLETE           : HF_BITS_1;  /* [30]           ro         */
           uint32 CM31_COMPLETE           : HF_BITS_1;  /* [31]           ro         */
    } ADC_CMD_GROUP5_STAT;

    /* 0x104*/
    struct {
           uint32 CM0_COMPLETE            : HF_BITS_1;  /* [0]            ro         */
           uint32 CM1_COMPLETE            : HF_BITS_1;  /* [1]            ro         */
           uint32 CM2_COMPLETE            : HF_BITS_1;  /* [2]            ro         */
           uint32 CM3_COMPLETE            : HF_BITS_1;  /* [3]            ro         */
           uint32 CM4_COMPLETE            : HF_BITS_1;  /* [4]            ro         */
           uint32 CM5_COMPLETE            : HF_BITS_1;  /* [5]            ro         */
           uint32 CM6_COMPLETE            : HF_BITS_1;  /* [6]            ro         */
           uint32 CM7_COMPLETE            : HF_BITS_1;  /* [7]            ro         */
           uint32 CM8_COMPLETE            : HF_BITS_1;  /* [8]            ro         */
           uint32 CM9_COMPLETE            : HF_BITS_1;  /* [9]            ro         */
           uint32 CM10_COMPLETE           : HF_BITS_1;  /* [10]           ro         */
           uint32 CM11_COMPLETE           : HF_BITS_1;  /* [11]           ro         */
           uint32 CM12_COMPLETE           : HF_BITS_1;  /* [12]           ro         */
           uint32 CM13_COMPLETE           : HF_BITS_1;  /* [13]           ro         */
           uint32 CM14_COMPLETE           : HF_BITS_1;  /* [14]           ro         */
           uint32 CM15_COMPLETE           : HF_BITS_1;  /* [15]           ro         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } ADC_CMD_INJT_STAT;

    /* 0x108*/
    struct {
       struct {
           uint8 CMD                      : HF_BITS_6;  /* [5:0]          rw         */
           uint8 CMD_INT_EN               : HF_BITS_1;  /* [6]            rw         */
           uint8 RSVD_7                   : HF_BITS_1;  /* [7]            ro         */
       } BUFF[HF_SIZE_16];
    } ADC_CMD_GROUP_BUFF[HF_SIZE_5];



    /* 0x158*/
    struct {
       struct {
           uint8 CMD                      : HF_BITS_6;  /* [5:0]          rw         */
           uint8 CMD_INT_EN               : HF_BITS_1;  /* [6]            rw         */
           uint8 RSVD_7                   : HF_BITS_1;  /* [7]            ro         */
       } BUFF[HF_SIZE_32];
    } ADC_CMD_GROUP5_BUFF;



    /* 0x178*/
    struct {
       struct {
           uint8 CMD                      : HF_BITS_6;  /* [5:0]          rw         */
           uint8 CMD_INT_EN               : HF_BITS_1;  /* [6]            rw         */
           uint8 RSVD_7                   : HF_BITS_1;  /* [7]            ro         */
       } BUFF[HF_SIZE_16];
    } ADC_CMD_INJT_BUFF;



    uint8 zReserved0x0188[HF_SIZE_8];   /*pad 0x0188 - 018F*/

    /* 0x190*/
    struct {
           uint32 PRECONV                 : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          ro         */
           uint32 PRESEL                  : HF_BITS_1;  /* [8]            rw         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } ADC_PRE_SAMP_CFG;

    /* 0x194*/
    struct {
           uint32 PRE_EN_CH0              : HF_BITS_1;  /* [0]            rw         */
           uint32 PRE_EN_CH1              : HF_BITS_1;  /* [1]            rw         */
           uint32 PRE_EN_CH2              : HF_BITS_1;  /* [2]            rw         */
           uint32 PRE_EN_CH3              : HF_BITS_1;  /* [3]            rw         */
           uint32 PRE_EN_CH4              : HF_BITS_1;  /* [4]            rw         */
           uint32 PRE_EN_CH5              : HF_BITS_1;  /* [5]            rw         */
           uint32 PRE_EN_CH6              : HF_BITS_1;  /* [6]            rw         */
           uint32 PRE_EN_CH7              : HF_BITS_1;  /* [7]            rw         */
           uint32 PRE_EN_CH8              : HF_BITS_1;  /* [8]            rw         */
           uint32 PRE_EN_CH9              : HF_BITS_1;  /* [9]            rw         */
           uint32 PRE_EN_CH10             : HF_BITS_1;  /* [10]           rw         */
           uint32 PRE_EN_CH11             : HF_BITS_1;  /* [11]           rw         */
           uint32 PRE_EN_CH12             : HF_BITS_1;  /* [12]           rw         */
           uint32 PRE_EN_CH13             : HF_BITS_1;  /* [13]           rw         */
           uint32 PRE_EN_CH14             : HF_BITS_1;  /* [14]           rw         */
           uint32 PRE_EN_CH15             : HF_BITS_1;  /* [15]           rw         */
           uint32 PRE_EN_CH16             : HF_BITS_1;  /* [16]           rw         */
           uint32 PRE_EN_CH17             : HF_BITS_1;  /* [17]           rw         */
           uint32 PRE_EN_CH18             : HF_BITS_1;  /* [18]           rw         */
           uint32 PRE_EN_CH19             : HF_BITS_1;  /* [19]           rw         */
           uint32 PRE_EN_CH20             : HF_BITS_1;  /* [20]           rw         */
           uint32 PRE_EN_CH21             : HF_BITS_1;  /* [21]           rw         */
           uint32 PRE_EN_CH22             : HF_BITS_1;  /* [22]           rw         */
           uint32 PRE_EN_CH23             : HF_BITS_1;  /* [23]           rw         */
           uint32 PRE_EN_CH24             : HF_BITS_1;  /* [24]           rw         */
           uint32 PRE_EN_CH25             : HF_BITS_1;  /* [25]           rw         */
           uint32 PRE_EN_CH26             : HF_BITS_1;  /* [26]           rw         */
           uint32 PRE_EN_CH27             : HF_BITS_1;  /* [27]           rw         */
           uint32 PRE_EN_CH28             : HF_BITS_1;  /* [28]           rw         */
           uint32 PRE_EN_CH29             : HF_BITS_1;  /* [29]           rw         */
           uint32 PRE_EN_CH30             : HF_BITS_1;  /* [30]           rw         */
           uint32 PRE_EN_CH31             : HF_BITS_1;  /* [31]           rw         */
    } ADC_PRE_SAMP_CH_EN0;

    /* 0x198*/
    struct {
           uint32 PRE_EN_CH32             : HF_BITS_1;  /* [0]            rw         */
           uint32 PRE_EN_CH33             : HF_BITS_1;  /* [1]            rw         */
           uint32 PRE_EN_CH34             : HF_BITS_1;  /* [2]            rw         */
           uint32 PRE_EN_CH35             : HF_BITS_1;  /* [3]            rw         */
           uint32 PRE_EN_CH36             : HF_BITS_1;  /* [4]            rw         */
           uint32 PRE_EN_CH37             : HF_BITS_1;  /* [5]            rw         */
           uint32 PRE_EN_CH38             : HF_BITS_1;  /* [6]            rw         */
           uint32 PRE_EN_CH39             : HF_BITS_1;  /* [7]            rw         */
           uint32 PRE_EN_CH40             : HF_BITS_1;  /* [8]            rw         */
           uint32 PRE_EN_CH41             : HF_BITS_1;  /* [9]            rw         */
           uint32 PRE_EN_CH42             : HF_BITS_1;  /* [10]           rw         */
           uint32 PRE_EN_CH43             : HF_BITS_1;  /* [11]           rw         */
           uint32 PRE_EN_CH44             : HF_BITS_1;  /* [12]           rw         */
           uint32 PRE_EN_CH45             : HF_BITS_1;  /* [13]           rw         */
           uint32 PRE_EN_CH46             : HF_BITS_1;  /* [14]           rw         */
           uint32 PRE_EN_CH47             : HF_BITS_1;  /* [15]           rw         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } ADC_PRE_SAMP_CH_EN1;

    uint8 zReserved0x019C[HF_SIZE_4];   /*pad 0x019C - 019F*/

    /* 0x1a0*/
    struct {
           uint32 ST_S_TRIG               : HF_BITS_1;  /* [0]            wo         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } ADC_SELF_TESTS_CFG;
};    /*adc_reg*/

struct Reg_Adc_W {
    uint8 zReserved0x00[HF_SIZE_12];   /*pad 0x00 - 0B*/

    /* 0xc*/
    uint32 ADC_CTRL;
    /* 0x10*/
    uint32 ADC_STAT;
    /* 0x14*/
    uint32 ADC_IE;
    /* 0x18*/
    uint32 ADC_CFG;
    uint8 zReserved0x01C[HF_SIZE_4];   /*pad 0x01C - 01F*/

    /* 0x20*/
    uint32 ADC_TCFG;
    /* 0x24*/
    uint32 ADC_SMPT0;
    /* 0x28*/
    uint32 ADC_SMPT1;

    /* 0x2c*/
    uint32 ADC_SMP_SEL[HF_SIZE_4];

    /* 0x3c*/
    uint32 ADC_SMP_SEL4;
    /* 0x40*/
    uint32 ADC_FCTRL0;
    /* 0x44*/
    uint32 ADC_FCTRL1;
    /* 0x48*/
    uint32 ADC_FIFO_SEL;
    /* 0x4c*/
    uint32 ADC_DATA_RD[HF_SIZE_2];

    uint8 zReserved0x054[HF_SIZE_8];   /*pad 0x054 - 05B*/

    /* 0x5c*/
    uint32 ADC_CAL_VAL;
    /* 0x60*/
    uint32 ADC_TS_CAL;
    /* 0x64*/
    uint32 ADC_TS_CAL_CALU;
    /* 0x68*/
    uint32 ADC_AWDG_CH_STAT;
    /* 0x6c*/
    struct {
    uint32 ADC_AWDG_CFG;
    /* 0x70*/
    uint32 ADC_AWDG_THLD;
    } ADC_AWDG_CFG_THLD[HF_SIZE_8];
	
    uint8 zReserved0x0AC[HF_SIZE_20];   /*pad 0x0AC - 0BF*/

    /* 0xc0*/
    uint32 ADC_CMD_GROUP_CFG[HF_SIZE_5];

    /* 0xd4*/
    uint32 ADC_CMD_GROUP5_CFG;
    /* 0xd8*/
    uint32 ADC_CMD_INJT_CFG;
    /* 0xdc*/
    uint32 ADC_GROUP_TRIG_DLY_CFG[HF_SIZE_4];

    /* 0xec*/
    uint32 ADC_CMD_GROUP_STAT[HF_SIZE_5];

    /* 0x100*/
    uint32 ADC_CMD_GROUP5_STAT;
    /* 0x104*/
    uint32 ADC_CMD_INJT_STAT;
    /* 0x108*/
	struct {
    uint8 BUFF[HF_SIZE_16];
	} ADC_CMD_GROUP_BUFF[HF_SIZE_5];


    /* 0x158*/
	struct {
    uint8 BUFF[HF_SIZE_32];
    } ADC_CMD_GROUP5_BUFF;
    /* 0x178*/
	struct {
    uint8 BUFF[HF_SIZE_16];
    } ADC_CMD_INJT_BUFF;
    uint8 zReserved0x0188[HF_SIZE_8];   /*pad 0x0188 - 018F*/

    /* 0x190*/
    uint32 ADC_PRE_SAMP_CFG;
    /* 0x194*/
    uint32 ADC_PRE_SAMP_CH_EN0;
    /* 0x198*/
    uint32 ADC_PRE_SAMP_CH_EN1;
    uint8 zReserved0x019C[HF_SIZE_4];   /*pad 0x019C - 019F*/

    /* 0x1a0*/
    uint32 ADC_SELF_TESTS_CFG;
};    /*adc_reg*/

typedef volatile struct Reg_Adc_Bf Reg_Adc_BfType;
typedef volatile struct Reg_Adc_W Reg_Adc_WType;

struct Reg_Aes_Bf {
    /* 0x00*/
    struct {
           uint32 AES_START               : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } AES_CTRL;

    /* 0x04*/
    struct {
           uint32 DMA_EN                  : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } AES_DMA_CTRL;

    /* 0x08*/
    struct {
           uint32 CODE_SIZE               :HF_BITS_32;  /* [31:0]         RW         */
    } AES_CODE_SIZE;

    /* 0x0c*/
    struct {
           uint32 DIV_EN                  : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } AES_DIV_CTRL;

    /* 0x10*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INPUT_DATA0;

    /* 0x14*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INPUT_DATA1;

    /* 0x18*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INPUT_DATA2;

    /* 0x1c*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INPUT_DATA3;

    /* 0x20*/
    struct {
           uint32 INIT_VECTOR             :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INIT_VECTOR0;

    /* 0x24*/
    struct {
           uint32 INIT_VECTOR             :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INIT_VECTOR1;

    /* 0x28*/
    struct {
           uint32 INIT_VECTOR             :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INIT_VECTOR2;

    /* 0x2c*/
    struct {
           uint32 INIT_VECTOR             :HF_BITS_32;  /* [31:0]         RW         */
    } AES_INIT_VECTOR3;

    /* 0x30*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY0;

    /* 0x34*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY1;

    /* 0x38*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY2;

    /* 0x3c*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY3;

    /* 0x40*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY4;

    /* 0x44*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY5;

    /* 0x48*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY6;

    /* 0x4c*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         WO         */
    } AES_KEY7;

    /* 0x50*/
    struct {
           uint32 CIPHER_OPERATION        : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 ALG_MODE                : HF_BITS_2;  /* [9:8]          RW         */
           uint32 RSVD_15_10              : HF_BITS_6;  /* [15:10]        RO         */
           uint32 BIG_ENDIAN_IN           : HF_BITS_1;  /* [16]           RW         */
           uint32 BIG_ENDIAN_OUT          : HF_BITS_1;  /* [17]           RW         */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        RO         */
    } AES_CIPHER_CTRL;

    /* 0x54*/
    struct {
           uint32 CIPHER_MODE             : HF_BITS_8;  /* [7:0]          RW         */
           uint32 SIZE                    : HF_BITS_8;  /* [15:8]         RW         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        RO         */
    } AES_CIPHER_MODE;

    uint8 zReserved0x058[HF_SIZE_8];   /*pad 0x058 - 05F*/

    /* 0x60*/
    struct {
           uint32 INTR_STATUS             : HF_BITS_1;  /* [0]            RO         */
           uint32 ERROR_STATUS            : HF_BITS_1;  /* [1]            RO         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         RO         */
    } AES_INTERRUPT_STATUS;

    /* 0x64*/
    struct {
           uint32 INTR_ENABLE             : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } AES_INTERRUPT_ENABLE;

    uint8 zReserved0x068[HF_SIZE_4];   /*pad 0x068 - 06B*/

    /* 0x6c*/
    struct {
           uint32 INTR_CLEAR              : HF_BITS_1;  /* [0]            WO         */
           uint32 ERROR_CLEAR             : HF_BITS_1;  /* [1]            WO         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         RO         */
    } AES_INTERRUPT_CLEAR;

    /* 0x70*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } AES_OUTPUT_DATA0;

    /* 0x74*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } AES_OUTPUT_DATA1;

    /* 0x78*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } AES_OUTPUT_DATA2;

    /* 0x7c*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } AES_OUTPUT_DATA3;

};    /*aes_reg*/

struct Reg_Aes_W {
    /* 0x00*/
    uint32 AES_CTRL;
    /* 0x04*/
    uint32 AES_DMA_CTRL;
    /* 0x08*/
    uint32 AES_CODE_SIZE;
    /* 0x0c*/
    uint32 AES_DIV_CTRL;
    /* 0x10*/
    uint32 AES_INPUT_DATA0;
    /* 0x14*/
    uint32 AES_INPUT_DATA1;
    /* 0x18*/
    uint32 AES_INPUT_DATA2;
    /* 0x1c*/
    uint32 AES_INPUT_DATA3;
    /* 0x20*/
    uint32 AES_INIT_VECTOR0;
    /* 0x24*/
    uint32 AES_INIT_VECTOR1;
    /* 0x28*/
    uint32 AES_INIT_VECTOR2;
    /* 0x2c*/
    uint32 AES_INIT_VECTOR3;
    /* 0x30*/
    uint32 AES_KEY0;
    /* 0x34*/
    uint32 AES_KEY1;
    /* 0x38*/
    uint32 AES_KEY2;
    /* 0x3c*/
    uint32 AES_KEY3;
    /* 0x40*/
    uint32 AES_KEY4;
    /* 0x44*/
    uint32 AES_KEY5;
    /* 0x48*/
    uint32 AES_KEY6;
    /* 0x4c*/
    uint32 AES_KEY7;
    /* 0x50*/
    uint32 AES_CIPHER_CTRL;
    /* 0x54*/
    uint32 AES_CIPHER_MODE;
    uint8 zReserved0x058[HF_SIZE_8];   /*pad 0x058 - 05F*/

    /* 0x60*/
    uint32 AES_INTERRUPT_STATUS;
    /* 0x64*/
    uint32 AES_INTERRUPT_ENABLE;
    uint8 zReserved0x068[HF_SIZE_4];   /*pad 0x068 - 06B*/
    /* 0x6c*/
    uint32 AES_INTERRUPT_CLEAR;
    /* 0x70*/
    uint32 AES_OUTPUT_DATA0;
    /* 0x74*/
    uint32 AES_OUTPUT_DATA1;
    /* 0x78*/
    uint32 AES_OUTPUT_DATA2;
    /* 0x7c*/
    uint32 AES_OUTPUT_DATA3;
};    /*aes_reg*/

typedef volatile struct Reg_Aes_Bf Reg_Aes_BfType;
typedef volatile struct Reg_Aes_W Reg_Aes_WType;

struct Reg_Can_Bf {
    /* 0x00*/
    struct {
           uint32 MAXMB                   : HF_BITS_7;  /* [6:0]          r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            reserve    */
           uint32 IDAM                    : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 RSVD_10                 : HF_BITS_1;  /* [10]           ro         */
           uint32 FDEN                    : HF_BITS_1;  /* [11]           r/w        */
           uint32 AEN                     : HF_BITS_1;  /* [12]           r/w        */
           uint32 LPRIOEN                 : HF_BITS_1;  /* [13]           r/w        */
           uint32 PNET_EN                 : HF_BITS_1;  /* [14]           r/w        */
           uint32 DMAE                    : HF_BITS_1;  /* [15]           r/w        */
           uint32 IRMQ                    : HF_BITS_1;  /* [16]           r/w        */
           uint32 SRXDIS                  : HF_BITS_1;  /* [17]           r/w        */
           uint32 DOZE                    : HF_BITS_1;  /* [18]           r/w        */
           uint32 WAKSRC                  : HF_BITS_1;  /* [19]           r/w        */
           uint32 LPMACK                  : HF_BITS_1;  /* [20]           ro         */
           uint32 WRNEN                   : HF_BITS_1;  /* [21]           r/w        */
           uint32 SLFWAK                  : HF_BITS_1;  /* [22]           r/w        */
           uint32 SUPV                    : HF_BITS_1;  /* [23]           r/w        */
           uint32 FRZACK                  : HF_BITS_1;  /* [24]           ro         */
           uint32 SOFTRST                 : HF_BITS_1;  /* [25]           r/w        */
           uint32 WAKMSK                  : HF_BITS_1;  /* [26]           r/w        */
           uint32 NOTRDY                  : HF_BITS_1;  /* [27]           ro         */
           uint32 HALT                    : HF_BITS_1;  /* [28]           r/w        */
           uint32 RFEN                    : HF_BITS_1;  /* [29]           r/w        */
           uint32 FRZ                     : HF_BITS_1;  /* [30]           r/w        */
           uint32 MDIS                    : HF_BITS_1;  /* [31]           r/w        */
    } CAN_MCR;

    /* 0x04*/
    struct {
           uint32 PROPSEG                 : HF_BITS_3;  /* [2:0]          r/w        */
           uint32 LOM                     : HF_BITS_1;  /* [3]            r/w        */
           uint32 LBUF                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 TSYC                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 BOFFREC                 : HF_BITS_1;  /* [6]            r/w        */
           uint32 SMP                     : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_9_8                : HF_BITS_2;  /* [9:8]          ro         */
           uint32 RWRNMSK                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 TWRNMSK                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 LPB                     : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_13                 : HF_BITS_1;  /* [13]           reserve    */
           uint32 ERRMSK                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 BOFFMSK                 : HF_BITS_1;  /* [15]           r/w        */
           uint32 PSEG2                   : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 PSEG1                   : HF_BITS_3;  /* [21:19]        r/w        */
           uint32 RJW                     : HF_BITS_2;  /* [23:22]        r/w        */
           uint32 PRESDIV                 : HF_BITS_8;  /* [31:24]        r/w        */
    } CAN_CTRL1;

    /* 0x08*/
    struct {
           uint32 TIMER                   :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } CAN_TIMER;

    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    struct {
           uint32 MG                      :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_RXMGMSK;

    /* 0x14*/
    struct {
           uint32 RX14M                   :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_RX14MASK;

    /* 0x18*/
    struct {
           uint32 RX15M                   :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_RX15MASK;

    /* 0x1c*/
    struct {
           uint32 TXERRCNT                : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RXERRCNT                : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 TX_ERRCNT_FAST          : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 RX_ERRCNT_FAST          : HF_BITS_8;  /* [31:24]        r/w        */
    } CAN_ECR;

    /* 0x20*/
    struct {
           uint32 WAKINT                  : HF_BITS_1;  /* [0]            w1c        */
           uint32 ERRINT                  : HF_BITS_1;  /* [1]            w1c        */
           uint32 BOFFINT                 : HF_BITS_1;  /* [2]            w1c        */
           uint32 RX                      : HF_BITS_1;  /* [3]            ro         */
           uint32 FLTCONF                 : HF_BITS_2;  /* [5:4]          ro         */
           uint32 TX                      : HF_BITS_1;  /* [6]            ro         */
           uint32 IDLE                    : HF_BITS_1;  /* [7]            ro         */
           uint32 RXWRN                   : HF_BITS_1;  /* [8]            ro         */
           uint32 TXWRN                   : HF_BITS_1;  /* [9]            ro         */
           uint32 STFERR                  : HF_BITS_1;  /* [10]           ro         */
           uint32 FRAMERR                 : HF_BITS_1;  /* [11]           ro         */
           uint32 CRCERR                  : HF_BITS_1;  /* [12]           ro         */
           uint32 ACKERR                  : HF_BITS_1;  /* [13]           ro         */
           uint32 BIT0ERR                 : HF_BITS_1;  /* [14]           ro         */
           uint32 BIT1ERR                 : HF_BITS_1;  /* [15]           ro         */
           uint32 RWRNINT                 : HF_BITS_1;  /* [16]           w1c        */
           uint32 TWRNINT                 : HF_BITS_1;  /* [17]           w1c        */
           uint32 SYNCH                   : HF_BITS_1;  /* [18]           ro         */
           uint32 BUSOFFDONEINT           : HF_BITS_1;  /* [19]           w1c        */
           uint32 ERRINT_FAST             : HF_BITS_1;  /* [20]           w1c        */
           uint32 ERROVR                  : HF_BITS_1;  /* [21]           w1c        */
           uint32 RSVD_25_22              : HF_BITS_4;  /* [25:22]        ro         */
           uint32 STFERR_FAST             : HF_BITS_1;  /* [26]           ro         */
           uint32 FRAMERR_FAST            : HF_BITS_1;  /* [27]           ro         */
           uint32 CRCERR_FAST             : HF_BITS_1;  /* [28]           ro         */
           uint32 RSVD_29                 : HF_BITS_1;  /* [29]           ro         */
           uint32 BIT0ERR_FAST            : HF_BITS_1;  /* [30]           ro         */
           uint32 BIT1ERR_FAST            : HF_BITS_1;  /* [31]           ro         */
    } CAN_ESR1;

    /* 0x24*/
    struct {
           uint32 BUF63TO32M              :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_IMASK2;

    /* 0x28*/
    struct {
           uint32 BUF31TO0M               :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_IMASK1;

    /* 0x2c*/
    struct {
           uint32 BUF63TO32I              :HF_BITS_32;  /* [31:0]         w1c        */
    } CAN_IFLAG2;

    /* 0x30*/
    struct {
           uint32 BUF0I                   : HF_BITS_1;  /* [0]            w1c        */
           uint32 BUF4TO1I                : HF_BITS_4;  /* [4:1]          w1c        */
           uint32 BUF5I                   : HF_BITS_1;  /* [5]            w1c        */
           uint32 BUF6I                   : HF_BITS_1;  /* [6]            w1c        */
           uint32 BUF7I                   : HF_BITS_1;  /* [7]            w1c        */
           uint32 BUF31TO8I               :HF_BITS_24;  /* [31:8]         w1c        */
    } CAN_IFLAG1;

    /* 0x34*/
    struct {
           uint32 RSVD_10_0               :HF_BITS_11;  /* [10:0]         ro         */
           uint32 EDFLTDIS                : HF_BITS_1;  /* [11]           r/w        */
           uint32 ISOCANFDEN              : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_13                 : HF_BITS_1;  /* [13]           ro         */
           uint32 PREXCEN                 : HF_BITS_1;  /* [14]           r/w        */
           uint32 TIMER_SRC               : HF_BITS_1;  /* [15]           r/w        */
           uint32 EACEN                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 RRS                     : HF_BITS_1;  /* [17]           r/w        */
           uint32 MRP                     : HF_BITS_1;  /* [18]           r/w        */
           uint32 TASD                    : HF_BITS_5;  /* [23:19]        r/w        */
           uint32 RFFN                    : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 WRMFRZ                  : HF_BITS_1;  /* [28]           r/w        */
           uint32 ECRWRE                  : HF_BITS_1;  /* [29]           r/w        */
           uint32 BOFFDONEMSK             : HF_BITS_1;  /* [30]           r/w        */
           uint32 ERRMASK_FAST            : HF_BITS_1;  /* [31]           r/w        */
    } CAN_CTRL2;

    /* 0x38*/
    struct {
           uint32 RSVD_12_0               :HF_BITS_13;  /* [12:0]         ro         */
           uint32 IMB                     : HF_BITS_1;  /* [13]           ro         */
           uint32 VPS                     : HF_BITS_1;  /* [14]           ro         */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           ro         */
           uint32 LPTM                    : HF_BITS_7;  /* [22:16]        ro         */
           uint32 RSVD_31_23              : HF_BITS_9;  /* [31:23]        ro         */
    } CAN_ESR2;

    uint8 zReserved0x03C[HF_SIZE_8];   /*pad 0x03C - 043*/

    /* 0x44*/
    struct {
           uint32 TXCRC                   :HF_BITS_15;  /* [14:0]         ro         */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           ro         */
           uint32 MBCRC                   : HF_BITS_7;  /* [22:16]        ro         */
           uint32 RSVD_31_23              : HF_BITS_9;  /* [31:23]        ro         */
    } CAN_CRCR;

    /* 0x48*/
    struct {
           uint32 FGM                     :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_RXFGMASK;

    /* 0x4c*/
    struct {
           uint32 IDHIT                   : HF_BITS_9;  /* [8:0]          ro         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } CAN_RXFIR;

    /* 0x50*/
    struct {
           uint32 EPSEG2                  : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 EPSEG1                  : HF_BITS_5;  /* [9:5]          r/w        */
           uint32 EPROPSEG                : HF_BITS_6;  /* [15:10]        r/w        */
           uint32 ERJW                    : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 EPRESDIV                :HF_BITS_10;  /* [30:21]        r/w        */
           uint32 BTF                     : HF_BITS_1;  /* [31]           r/w        */
    } CAN_CBT;

    uint8 zReserved0x054[HF_SIZE_20];   /*pad 0x054 - 067*/

    /* 0x68*/
    struct {
           uint32 BUF127TO96M             :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_IMASK4;

    /* 0x6c*/
    struct {
           uint32 BUF95TO64M              :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_IMASK3;

    /* 0x70*/
    struct {
           uint32 BUF127TO96I             :HF_BITS_32;  /* [31:0]         w1c        */
    } CAN_IFLAG4;

    /* 0x74*/
    struct {
           uint32 BUF95TO64I              :HF_BITS_32;  /* [31:0]         w1c        */
    } CAN_IFLAG3;

    uint8 zReserved0x078[HF_SIZE_8];   /*pad 0x078 - 07F*/

    /* 0x80*/
    struct {
    struct {
           uint32 TIME_STAMP              :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 DLC                     : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RTR                     : HF_BITS_1;  /* [20]           r/w        */
           uint32 IDE                     : HF_BITS_1;  /* [21]           r/w        */
           uint32 SRR                     : HF_BITS_1;  /* [22]           r/w        */
           uint32 RSVD_23                 : HF_BITS_1;  /* [23]           ro         */
           uint32 CODE                    : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 RSVD_28                 : HF_BITS_1;  /* [28]           ro         */
           uint32 ESI                     : HF_BITS_1;  /* [29]           r/w        */
           uint32 BRS                     : HF_BITS_1;  /* [30]           r/w        */
           uint32 EDL                     : HF_BITS_1;  /* [31]           r/w        */
    } CS;

    /* 0x84*/
    struct {
           uint32 ID_EXT                  :HF_BITS_18;  /* [17:0]         r/w        */
           uint32 ID_STD_EXT              :HF_BITS_11;  /* [28:18]        r/w        */
           uint32 PRIO                    : HF_BITS_3;  /* [31:29]        r/w        */
    } ID;

    /* 0x88*/
    struct {
           uint32 DATA_BYTE03             :HF_BITS_32;  /* [31:0]         r/w        */
    } DATA03;

    /* 0x8c*/
    struct {
           uint32 DATA_BYTE47             :HF_BITS_32;  /* [31:0]         r/w        */
    } DATA47;
    } CAN_MB[HF_SIZE_128];

    /* 0x880*/
    struct {
           uint32 MI                      :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_RXIMR[HF_SIZE_128];

    uint8 zReserved0x0A80[HF_SIZE_96];   /*pad 0x0A80 - 0ADF*/

    /* 0xAE0*/
    struct {
           uint32 RSVD_6_0                : HF_BITS_7;  /* [6:0]          ro         */
           uint32 NCEFAFRZ                : HF_BITS_1;  /* [7]            r/w        */
           uint32 ECCDIS                  : HF_BITS_1;  /* [8]            r/w        */
           uint32 RERRDIS                 : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_13_10              : HF_BITS_4;  /* [13:10]        ro         */
           uint32 FAERRIE                 : HF_BITS_1;  /* [14]           r/w        */
           uint32 HAERRI                  : HF_BITS_1;  /* [15]           r/w        */
           uint32 CEI_MSK                 : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_17                 : HF_BITS_1;  /* [17]           ro         */
           uint32 FANCEI_MSK              : HF_BITS_1;  /* [18]           r/w        */
           uint32 HANCEI_MSK              : HF_BITS_1;  /* [19]           r/w        */
           uint32 RSVD_30_20              :HF_BITS_11;  /* [30:20]        ro         */
           uint32 ECRWRDIS                : HF_BITS_1;  /* [31]           r/w        */
    } CAN_MECR;

    /* 0xAE4*/
    struct {
           uint32 INJADDR_L               : HF_BITS_2;  /* [1:0]          ro         */
           uint32 INJADDR_H               :HF_BITS_12;  /* [13:2]         r/w        */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        reserve    */
    } CAN_ERRIAR;

    /* 0xAE8*/
    struct {
           uint32 DFLIP                   :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_ERRIDPR;

    /* 0xAEC*/
    struct {
           uint32 PFLIP0                  : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 PFLIP1                  : HF_BITS_5;  /* [12:8]         r/w        */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 PFLIP2                  : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 RSVD_23_21              : HF_BITS_3;  /* [23:21]        ro         */
           uint32 PFLIP3                  : HF_BITS_5;  /* [28:24]        r/w        */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } CAN_ERRIPPR;

    /* 0xAF0*/
    struct {
           uint32 ERRADDR                 :HF_BITS_14;  /* [13:0]         ro         */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]        ro         */
           uint32 SAID                    : HF_BITS_3;  /* [18:16]        ro         */
           uint32 RSVD_23_19              : HF_BITS_5;  /* [23:19]        ro         */
           uint32 NCE                     : HF_BITS_1;  /* [24]           ro         */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        ro         */
    } CAN_RERRAR;

    /* 0xAF4*/
    struct {
           uint32 RDATA                   :HF_BITS_32;  /* [31:0]         ro         */
    } CAN_RERRDR;

    /* 0xAF8*/
    struct {
           uint32 SYND0                   : HF_BITS_5;  /* [4:0]          ro         */
           uint32 RSVD_6_5                : HF_BITS_2;  /* [6:5]          ro         */
           uint32 BE0                     : HF_BITS_1;  /* [7]            ro         */
           uint32 SYND1                   : HF_BITS_5;  /* [12:8]         ro         */
           uint32 RSVD_14_13              : HF_BITS_2;  /* [14:13]        ro         */
           uint32 BE1                     : HF_BITS_1;  /* [15]           ro         */
           uint32 SYND2                   : HF_BITS_5;  /* [20:16]        ro         */
           uint32 RSVD_22_21              : HF_BITS_2;  /* [22:21]        ro         */
           uint32 BE2                     : HF_BITS_1;  /* [23]           ro         */
           uint32 SYND3                   : HF_BITS_5;  /* [28:24]        ro         */
           uint32 RSVD_30_29              : HF_BITS_2;  /* [30:29]        ro         */
           uint32 BE3                     : HF_BITS_1;  /* [31]           ro         */
    } CAN_RERRSYNR;

    /* 0xAFC*/
    struct {
           uint32 CEIOF                   : HF_BITS_1;  /* [0]            w1c        */
           uint32 RSVD_1                  : HF_BITS_1;  /* [1]            ro         */
           uint32 FANCEIOF                : HF_BITS_1;  /* [2]            w1c        */
           uint32 HANCEIOF                : HF_BITS_1;  /* [3]            w1c        */
           uint32 RSVD_15_4               :HF_BITS_12;  /* [15:4]         ro         */
           uint32 CEIF                    : HF_BITS_1;  /* [16]           w1c        */
           uint32 RSVD_17                 : HF_BITS_1;  /* [17]           ro         */
           uint32 FANCEIF                 : HF_BITS_1;  /* [18]           w1c        */
           uint32 HANCEIF                 : HF_BITS_1;  /* [19]           w1c        */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]        ro         */
    } CAN_ERRSR;

    /* 0xB00*/
    struct {
           uint32 FCS                     : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 IDFS                    : HF_BITS_2;  /* [3:2]          r/w        */
           uint32 PLFS                    : HF_BITS_2;  /* [5:4]          r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 NMATCH                  : HF_BITS_8;  /* [15:8 ]         r/w        */
           uint32 WUMF_MSK                : HF_BITS_1;  /* [16]           r/w        */
           uint32 WTOF_MSK                : HF_BITS_1;  /* [17]           r/w        */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        ro         */
    } CAN_CTRL1_PN;

    /* 0xB04*/
    struct {
           uint32 MATCHTO                 :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } CAN_CTRL2_PN;

    /* 0xB08*/
    struct {
           uint32 RSVD_7_0                : HF_BITS_8;  /* [7:0]          ro         */
           uint32 MCOUNTER                : HF_BITS_8;  /* [15:8]         ro         */
           uint32 WUMF                    : HF_BITS_1;  /* [16]           r/w1c      */
           uint32 WTOF                    : HF_BITS_1;  /* [17]           r/w1c      */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        ro         */
    } CAN_WU_MTC;

    /* 0xB0C*/
    struct {
           uint32 FLT_ID1                 :HF_BITS_29;  /* [28:0]         r/w        */
           uint32 FLT_RTR                 : HF_BITS_1;  /* [29]           r/w        */
           uint32 FLT_IDE                 : HF_BITS_1;  /* [30]           r/w        */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } CAN_FLT_ID1;

    /* 0xB10*/
    struct {
           uint32 FLT_DLC_HI              : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_15_4               :HF_BITS_12;  /* [15:4]         ro         */
           uint32 FLT_DLC_LO              : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]        ro         */
    } CAN_FLT_DLC;

    /* 0xB14*/
    struct {
           uint32 DATA_BYTE_3             : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 DATA_BYTE_2             : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 DATA_BYTE_1             : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 DATA_BYTE_0             : HF_BITS_8;  /* [31:24]        r/w        */
    } CAN_PL1_LO;

    /* 0xB18*/
    struct {
           uint32 DATA_BYTE_7             : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 DATA_BYTE_6             : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 DATA_BYTE_5             : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 DATA_BYTE_4             : HF_BITS_8;  /* [31:24]        r/w        */
    } CAN_PL1_HI;

    /* 0xB1C*/
    struct {
           uint32 FLT_ID2_IDMASK          :HF_BITS_29;  /* [28:0]         r/w        */
           uint32 RTR_MSK                 : HF_BITS_1;  /* [29]           r/w        */
           uint32 IDE_MSK                 : HF_BITS_1;  /* [30]           r/w        */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } CAN_FLT_ID2_IDMASK;

    /* 0xB20*/
    struct {
           uint32 DATA_BYTE_3             : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 DATA_BYTE_2             : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 DATA_BYTE_1             : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 DATA_BYTE_0             : HF_BITS_8;  /* [31:24]        r/w        */
    } CAN_PL2_PLMASK_LO;

    /* 0xB24*/
    struct {
           uint32 DATA_BYTE_7             : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 DATA_BYTE_6             : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 DATA_BYTE_5             : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 DATA_BYTE_4             : HF_BITS_8;  /* [31:24]        r/w        */
    } CAN_PL2_PLMASK_HI;

    uint8 zReserved0x0B28[HF_SIZE_24];   /*pad 0x0B28 - 0B3F*/

    /* 0xB40*/
    struct {
    struct {
           uint32 RSVD_15_0               :HF_BITS_16;  /* [15:0]         ro         */
           uint32 DLC                     : HF_BITS_4;  /* [19:16]        ro         */
           uint32 RTR                     : HF_BITS_1;  /* [20]           ro         */
           uint32 IDE                     : HF_BITS_1;  /* [21]           ro         */
           uint32 SRR                     : HF_BITS_1;  /* [22]           ro         */
           uint32 RSVD_31_23              : HF_BITS_9;  /* [31:23]        ro         */
    } CS;

    /* 0xB44*/
    struct {
           uint32 ID                      :HF_BITS_29;  /* [28:0]         ro         */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } ID;

    /* 0xB48*/
    struct {
           uint32 DATA_BYTE_3             : HF_BITS_8;  /* [7:0]          ro         */
           uint32 DATA_BYTE_2             : HF_BITS_8;  /* [15:8]         ro         */
           uint32 DATA_BYTE_1             : HF_BITS_8;  /* [23:16]        ro         */
           uint32 DATA_BYTE_0             : HF_BITS_8;  /* [31:24]        ro         */
    } D03;

    /* 0xB4C*/
    struct {
           uint32 DATA_BYTE_7             : HF_BITS_8;  /* [7:0]          ro         */
           uint32 DATA_BYTE_6             : HF_BITS_8;  /* [15:8]         ro         */
           uint32 DATA_BYTE_5             : HF_BITS_8;  /* [23:16]        ro         */
           uint32 DATA_BYTE_4             : HF_BITS_8;  /* [31:24]        ro         */
    } D47;
    } CAN_WMB[HF_SIZE_4];

    uint8 zReserved0x0B80[HF_SIZE_128];   /*pad 0x0B80 - 0BFF*/

    /* 0xC00*/
    struct {
           uint32 TDCVAL                  : HF_BITS_6;  /* [5:0]          ro         */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 TDCOFF                  : HF_BITS_5;  /* [12:8]         r/w        */
           uint32 RSVD_13                 : HF_BITS_1;  /* [13]           ro         */
           uint32 TDCFAIL                 : HF_BITS_1;  /* [14]           w1c        */
           uint32 TDCEN                   : HF_BITS_1;  /* [15]           r/w        */
           uint32 MBDSR0                  : HF_BITS_2;  /* [17:16]        r/w        */
           uint32 RSVD_18                 : HF_BITS_1;  /* [18]           ro         */
           uint32 MBDSR1                  : HF_BITS_2;  /* [20:19]        r/w        */
           uint32 RSVD_21                 : HF_BITS_1;  /* [21]           ro         */
           uint32 MBDSR2                  : HF_BITS_2;  /* [23:22]        r/w        */
           uint32 RSVD_24                 : HF_BITS_1;  /* [24]           ro         */
           uint32 MBDSR3                  : HF_BITS_2;  /* [26:25]        r/w        */
           uint32 RSVD_30_27              : HF_BITS_4;  /* [30:27]        ro         */
           uint32 FD_RATE                 : HF_BITS_1;  /* [31]           r/w        */
    } CAN_FDCTRL;

    /* 0xC04*/
    struct {
           uint32 FPSEG2                  : HF_BITS_3;  /* [2:0]          r/w        */
           uint32 RSVD_4_3                : HF_BITS_2;  /* [4:3]          ro         */
           uint32 FPSEG1                  : HF_BITS_3;  /* [7:5]          r/w        */
           uint32 RSVD_9_8                : HF_BITS_2;  /* [9:8]          ro         */
           uint32 FPROPSEG                : HF_BITS_5;  /* [14:10]        r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           ro         */
           uint32 FRJW                    : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 RSVD_19                 : HF_BITS_1;  /* [19]           ro         */
           uint32 FPRESDIV                :HF_BITS_10;  /* [29:20]        r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]        ro         */
    } CAN_FDCBT;

    /* 0xC08*/
    struct {
           uint32 FD_TXCRC                :HF_BITS_21;  /* [20:0]         ro         */
           uint32 RSVD_23_21              : HF_BITS_3;  /* [23:21]        ro         */
           uint32 FD_MBCRC                : HF_BITS_7;  /* [30:24]        ro         */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } CAN_FDCRC;

    /* 0xc0c*/
    struct {
           uint32 ERFWM                   : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 NFE                     : HF_BITS_6;  /* [13:8]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]        ro         */
           uint32 NEXIF                   : HF_BITS_7;  /* [22:16]        r/w        */
           uint32 RSVD_25_23              : HF_BITS_3;  /* [25:23]        ro         */
           uint32 DMALW                   : HF_BITS_5;  /* [30:26]        r/w        */
           uint32 ERFEN                   : HF_BITS_1;  /* [31]           r/w        */
    } CAN_ERFCR;

    /* 0xc10*/
    struct {
           uint32 RSVD_27_0               :HF_BITS_28;  /* [27:0]         ro         */
           uint32 ERFDAIE                 : HF_BITS_1;  /* [28]           r/w        */
           uint32 ERFWMIIE                : HF_BITS_1;  /* [29]           r/w        */
           uint32 ERFOVFIE                : HF_BITS_1;  /* [30]           r/w        */
           uint32 ERFUFWIE                : HF_BITS_1;  /* [31]           r/w        */
    } CAN_ERFIER;

    /* 0xc14*/
    struct {
           uint32 ERFEL                   : HF_BITS_6;  /* [5:0]          ro         */
           uint32 RSVD_15_6               :HF_BITS_10;  /* [15:6]         ro         */
           uint32 ERFF                    : HF_BITS_1;  /* [16]           ro         */
           uint32 ERFE                    : HF_BITS_1;  /* [17]           ro         */
           uint32 RSVD_26_18              : HF_BITS_9;  /* [26:18]        ro         */
           uint32 ERFCLR                  : HF_BITS_1;  /* [27]           wo         */
           uint32 ERFDA                   : HF_BITS_1;  /* [28]           w1c        */
           uint32 ERFWMI                  : HF_BITS_1;  /* [29]           w1c        */
           uint32 ERFOVF                  : HF_BITS_1;  /* [30]           w1c        */
           uint32 ERFUFW                  : HF_BITS_1;  /* [31]           w1c        */
    } CAN_ERFSR;

    uint8 zReserved0x0C18[HF_SIZE_9192];   /*pad 0x0C18 - 02FFF*/

    /* 0x3000*/
    struct {
           uint32 FEL                     :HF_BITS_32;  /* [31:0]         r/w        */
    } CAN_ERFFELn[HF_SIZE_128];

};    /*can_reg*/

struct Reg_Can_W {
    /* 0x00*/
    uint32 CAN_MCR;
    /* 0x04*/
    uint32 CAN_CTRL1;
    /* 0x08*/
    uint32 CAN_TIMER;
    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    uint32 CAN_RXMGMSK;
    /* 0x14*/
    uint32 CAN_RX14MASK;
    /* 0x18*/
    uint32 CAN_RX15MASK;
    /* 0x1c*/
    uint32 CAN_ECR;
    /* 0x20*/
    uint32 CAN_ESR1;
    /* 0x24*/
    uint32 CAN_IMASK2;
    /* 0x28*/
    uint32 CAN_IMASK1;
    /* 0x2c*/
    uint32 CAN_IFLAG2;
    /* 0x30*/
    uint32 CAN_IFLAG1;
    /* 0x34*/
    uint32 CAN_CTRL2;
    /* 0x38*/
    uint32 CAN_ESR2;
    uint8 zReserved0x03C[HF_SIZE_8];   /*pad 0x03C - 043*/

    /* 0x44*/
    uint32 CAN_CRCR;
    /* 0x48*/
    uint32 CAN_RXFGMASK;
    /* 0x4c*/
    uint32 CAN_RXFIR;
    /* 0x50*/
    uint32 CAN_CBT;
    uint8 zReserved0x054[HF_SIZE_20];   /*pad 0x054 - 067*/

    /* 0x68*/
    uint32 CAN_IMASK4;
    /* 0x6c*/
    uint32 CAN_IMASK3;
    /* 0x70*/
    uint32 CAN_IFLAG4;
    /* 0x74*/
    uint32 CAN_IFLAG3;
    uint8 zReserved0x078[HF_SIZE_8];   /*pad 0x078 - 07F*/

    /* 0x80*/
    struct {
    uint32 CS;
    /* 0x84*/
    uint32 ID;
    /* 0x88*/
    uint32 DATA03;
    /* 0x8c*/
    uint32 DATA47;
    } CAN_MB[HF_SIZE_128];
    /* 0x880*/
    uint32 CAN_RXIMR[HF_SIZE_128];
    uint8 zReserved0x0A80[HF_SIZE_96];   /*pad 0x0A80 - 0ADF*/

    /* 0xAE0*/
    uint32 CAN_MECR;
    /* 0xAE4*/
    uint32 CAN_ERRIAR;
    /* 0xAE8*/
    uint32 CAN_ERRIDPR;
    /* 0xAEC*/
    uint32 CAN_ERRIPPR;
    /* 0xAF0*/
    uint32 CAN_RERRAR;
    /* 0xAF4*/
    uint32 CAN_RERRDR;
    /* 0xAF8*/
    uint32 CAN_RERRSYNR;
    /* 0xAFC*/
    uint32 CAN_ERRSR;
    /* 0xB00*/
    uint32 CAN_CTRL1_PN;
    /* 0xB04*/
    uint32 CAN_CTRL2_PN;
    /* 0xB08*/
    uint32 CAN_WU_MTC;
    /* 0xB0C*/
    uint32 CAN_FLT_ID1;
    /* 0xB10*/
    uint32 CAN_FLT_DLC;
    /* 0xB14*/
    uint32 CAN_PL1_LO;
    /* 0xB18*/
    uint32 CAN_PL1_HI;
    /* 0xB1C*/
    uint32 CAN_FLT_ID2_IDMASK;
    /* 0xB20*/
    uint32 CAN_PL2_PLMASK_LO;
    /* 0xB24*/
    uint32 CAN_PL2_PLMASK_HI;
    uint8 zReserved0x0B28[HF_SIZE_24];   /*pad 0x0B28 - 0B3F*/

    /* 0xB40*/
    struct {
    uint32 CS;
    /* 0xB44*/
    uint32 ID;
    /* 0xB48*/
    uint32 D03;
    /* 0xB4C*/
    uint32 D47;
    } CAN_WMB[HF_SIZE_4];
    uint8 zReserved0x0B80[HF_SIZE_128];   /*pad 0x0B80 - 0BFF*/

    /* 0xC00*/
    uint32 CAN_FDCTRL;
    /* 0xC04*/
    uint32 CAN_FDCBT;
    /* 0xC08*/
    uint32 CAN_FDCRC;

    /* 0xc0c*/
    uint32 CAN_ERFCR;
    /* 0xc10*/
    uint32 CAN_ERFIER;
    /* 0xc14*/
    uint32 CAN_ERFSR;
    uint8 zReserved0x0C18[HF_SIZE_9192];   /*pad 0x0C18 - 02FFF*/

    /* 0x3000*/
    uint32 CAN_ERFFELn[HF_SIZE_128];

};    /*can_reg*/

typedef volatile struct Reg_Can_Bf Reg_Can_BfType;
typedef volatile struct Reg_Can_W Reg_Can_WType;

struct Reg_Cmp_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 CMP_SEL                 : HF_BITS_1;  /* [0]            r/w        */
           uint32 CMP_EN                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 SOC_TRG_EN              : HF_BITS_1;  /* [2]            r/w        */
           uint32 STOP_EN                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]                    */
    } CMP_CCR0;

    /* 0xC*/
    struct {
           uint32 WINDOW_EN               : HF_BITS_1;  /* [0]            r/w        */
           uint32 SAMPLE_EN               : HF_BITS_1;  /* [1]            r/w        */
           uint32 DMA_EN                  : HF_BITS_1;  /* [2]            r/w        */
           uint32 COUT_INV                : HF_BITS_1;  /* [3]            r/w        */
           uint32 COUT_SEL                : HF_BITS_1;  /* [4]            r/w        */
           uint32 COUT_PEN                : HF_BITS_1;  /* [5]            r/w        */
           uint32 COUT_OWE                : HF_BITS_1;  /* [6]            r/w        */
           uint32 COUT_OW                 : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_15_8               : HF_BITS_8;  /* [15:8]                    */
           uint32 FILT_CNT                : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 RSVD_23_19              : HF_BITS_5;  /* [23:19]                   */
           uint32 FILT_PER                : HF_BITS_8;  /* [31:24]        r/w        */
    } CMP_CCR1;

    /* 0x10*/
    struct {
           uint32 HS_HSTCTR               : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]                     */
           uint32 LS_HSTCTR               : HF_BITS_2;  /* [5:4]          r/w        */
           uint32 RSVD_15_6               :HF_BITS_10;  /* [15:6]                    */
           uint32 HS_PSEL                 : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 HS_MSEL                 : HF_BITS_4;  /* [23:20]        r/w        */
           uint32 LS_PSEL                 : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 LS_MSEL                 : HF_BITS_4;  /* [31:28]        r/w        */
    } CMP_CCR2;

    /* 0x14*/
    struct {
           uint32 DAC_EN                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 DAC_BUFF_EN             : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_7_2                : HF_BITS_6;  /* [7:2]                     */
           uint32 VREF_SEL                : HF_BITS_1;  /* [8]            r/w        */
           uint32 RSVD_15_9               : HF_BITS_7;  /* [15:9]                    */
           uint32 DAC_SEL                 : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]                   */
    } CMP_DCR;

    /* 0x18*/
    struct {
           uint32 CFR_IE                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 CFF_IE                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]                    */
    } CMP_IER;

    /* 0x1C*/
    struct {
           uint32 CFR                     : HF_BITS_1;  /* [0]            r/w1c      */
           uint32 CFF                     : HF_BITS_1;  /* [1]            r/w1c      */
           uint32 RSVD_7_2                : HF_BITS_6;  /* [7:2]                     */
           uint32 COUT                    : HF_BITS_1;  /* [8]            ro         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]                    */
    } CMP_CSR;

};    /*cmp_reg*/

struct Reg_Cmp_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 CMP_CCR0;
    /* 0xC*/
    uint32 CMP_CCR1;
    /* 0x10*/
    uint32 CMP_CCR2;
    /* 0x14*/
    uint32 CMP_DCR;
    /* 0x18*/
    uint32 CMP_IER;
    /* 0x1C*/
    uint32 CMP_CSR;
};    /*cmp_reg*/

typedef volatile struct Reg_Cmp_Bf Reg_Cmp_BfType;
typedef volatile struct Reg_Cmp_W Reg_Cmp_WType;

struct Reg_Cmu_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 CME                     : HF_BITS_1;  /* [0]            r/w        */
           uint32 RSVD_3_1                : HF_BITS_3;  /* [3:1]          ro         */
           uint32 CMMD                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 FAHTRSTE                : HF_BITS_1;  /* [8]            r/w        */
           uint32 FBLTRSTE                : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_15_10              : HF_BITS_6;  /* [15:10]        ro         */
           uint32 FAHTIE                  : HF_BITS_1;  /* [16]           r/w        */
           uint32 FBLTIE                  : HF_BITS_1;  /* [17]           r/w        */
           uint32 RSVD_30_18              :HF_BITS_13;  /* [30:18]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } CMU_CTRL;

    /* 0xC*/
    struct {
           uint32 MONST                   : HF_BITS_2;  /* [1:0]          ro         */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          ro         */
           uint32 STARTMEA                : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_15_5               :HF_BITS_11;  /* [15:5]         ro         */
           uint32 FAHTIF                  : HF_BITS_1;  /* [16]           w1c        */
           uint32 FBLTIF                  : HF_BITS_1;  /* [17]           w1c        */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        ro         */
    } CMU_STAT;

    /* 0x10*/
    struct {
           uint32 MONWIN                  :HF_BITS_32;  /* [31:0]         r/w        */
    } CMU_MONWIN;

    /* 0x14*/
    struct {
           uint32 HCT4INT                 :HF_BITS_32;  /* [31:0]         r/w        */
    } CMU_CUMHCT4INT;

    /* 0x18*/
    struct {
           uint32 LCT4INT                 :HF_BITS_32;  /* [31:0]         r/w        */
    } CMU_CUMLCT4INT;

    /* 0x1C*/
    struct {
           uint32 HCT4RST                 :HF_BITS_32;  /* [31:0]         r/w        */
    } CMU_CUMHCT4RST;

    /* 0x20*/
    struct {
           uint32 LCT4RST                 :HF_BITS_32;  /* [31:0]         r/w        */
    } CMU_CUMLCT4RST;

    /* 0x24*/
    struct {
           uint32 MEARSLT                 :HF_BITS_32;  /* [31:0]         ro         */
    } CMU_CUMMEARSLT;

};    /*cmu_reg*/

struct Reg_Cmu_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 CMU_CTRL;
    /* 0xC*/
    uint32 CMU_STAT;
    /* 0x10*/
    uint32 CMU_MONWIN;
    /* 0x14*/
    uint32 CMU_CUMHCT4INT;
    /* 0x18*/
    uint32 CMU_CUMLCT4INT;
    /* 0x1C*/
    uint32 CMU_CUMHCT4RST;
    /* 0x20*/
    uint32 CMU_CUMLCT4RST;
    /* 0x24*/
    uint32 CMU_CUMMEARSLT;
};    /*cmu_reg*/

typedef volatile struct Reg_Cmu_Bf Reg_Cmu_BfType;
typedef volatile struct Reg_Cmu_W Reg_Cmu_WType;

struct Reg_Crc_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 BYTE0                   : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 BYTE1                   : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 BYTE2                   : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 BYTE3                   : HF_BITS_8;  /* [31:24]        r/w        */
    } CRC_DATA;

    /* 0xC*/
    struct {
           uint32 LPHW                    :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 HPHW                    :HF_BITS_16;  /* [31:16]        r/w        */
    } CRC_POLY;

    /* 0x10*/
    struct {
           uint32 MODE                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 WS                      : HF_BITS_1;  /* [1]            r/w        */
           uint32 CR                      : HF_BITS_1;  /* [2]            r/w        */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]            ro         */
           uint32 RT                      : HF_BITS_2;  /* [5:4]          r/w        */
           uint32 WT                      : HF_BITS_2;  /* [7:6]          r/w        */
           uint32 RSVD_30_8               :HF_BITS_23;  /* [30:8]         ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } CRC_CTRL;

};    /*crc_reg*/

struct Reg_Crc_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 CRC_DATA;
    /* 0xC*/
    uint32 CRC_POLY;
    /* 0x10*/
    uint32 CRC_CTRL;
};    /*crc_reg*/

typedef volatile struct Reg_Crc_Bf Reg_Crc_BfType;
typedef volatile struct Reg_Crc_W Reg_Crc_WType;

struct Reg_Ctimer_Bf {
    /* 0x00*/
    struct {
           uint32 FECF_0                  : HF_BITS_1;  /* [0]            w1c        */
           uint32 FECF_1                  : HF_BITS_1;  /* [1]            w1c        */
           uint32 FECF_2                  : HF_BITS_1;  /* [2]            w1c        */
           uint32 FECF_3                  : HF_BITS_1;  /* [3]            w1c        */
           uint32 RECF_0                  : HF_BITS_1;  /* [4]            w1c        */
           uint32 RECF_1                  : HF_BITS_1;  /* [5]            w1c        */
           uint32 RECF_2                  : HF_BITS_1;  /* [6]            w1c        */
           uint32 RECF_3                  : HF_BITS_1;  /* [7]            w1c        */
           uint32 RSVD_9_8                : HF_BITS_2;  /* [9:8]          ro         */
           uint32 TOF                     : HF_BITS_1;  /* [10]           w1c        */
           uint32 RSVD_15_11              : HF_BITS_5;  /* [15:11]        ro         */
           uint32 CH_VAL_0                : HF_BITS_1;  /* [16]           ro         */
           uint32 CH_VAL_1                : HF_BITS_1;  /* [17]           ro         */
           uint32 CH_VAL_2                : HF_BITS_1;  /* [18]           ro         */
           uint32 CH_VAL_3                : HF_BITS_1;  /* [19]           ro         */ 
           uint32 RSVD_31_20              : HF_BITS_12; /* [31:20]        ro         */
    } CTIM_FLAG;

    /* 0x04*/
    struct {
           uint32 FECF_IEN_0              : HF_BITS_1;  /* [0]            rw         */
           uint32 FECF_IEN_1              : HF_BITS_1;  /* [1]            rw         */
           uint32 FECF_IEN_2              : HF_BITS_1;  /* [2]            rw         */
           uint32 FECF_IEN_3              : HF_BITS_1;  /* [3]            rw         */
           uint32 RECF_IEN_0              : HF_BITS_1;  /* [4]            rw         */
           uint32 RECF_IEN_1              : HF_BITS_1;  /* [5]            rw         */
           uint32 RECF_IEN_2              : HF_BITS_1;  /* [6]            rw         */
           uint32 RECF_IEN_3              : HF_BITS_1;  /* [7]            rw         */
           uint32 FECF_DEN_0              : HF_BITS_1;  /* [8]            rw         */
           uint32 FECF_DEN_1              : HF_BITS_1;  /* [9]            rw         */
           uint32 FECF_DEN_2              : HF_BITS_1;  /* [10]           rw         */
           uint32 FECF_DEN_3              : HF_BITS_1;  /* [11]           rw         */
           uint32 RECF_DEN_0              : HF_BITS_1;  /* [12]           rw         */
           uint32 RECF_DEN_1              : HF_BITS_1;  /* [13]           rw         */
           uint32 RECF_DEN_2              : HF_BITS_1;  /* [14]           rw         */
           uint32 RECF_DEN_3              : HF_BITS_1;  /* [15]           rw         */                                                                             
           uint32 TOF_IEN                 : HF_BITS_1;  /* [16]           rw         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } CTIM_IEN;

    /* 0x08*/
    struct {
           uint32 FILT0                    : HF_BITS_4;  /* [3:0]          rw         */
           uint32 FILT1                    : HF_BITS_4;  /* [7:4]          rw         */
           uint32 FILT2                    : HF_BITS_4;  /* [11:8]         rw         */
           uint32 FILT3                    : HF_BITS_4;  /* [15:12]        rw         */                                 
           uint32 CTIM_EN                  : HF_BITS_1;  /* [16]           rw         */
           uint32 DIV                      : HF_BITS_3;  /* [19:17]        rw         */
           uint32 RSVD_31_20               :HF_BITS_12;  /* [31:20]         ro         */
    } CTIM_CFG1;

    /* 0x0C*/
    struct {
           uint32 ELS0                    : HF_BITS_2;  /* [1:0]          rw         */
           uint32 ELS1                    : HF_BITS_2;  /* [3:2]          rw         */
           uint32 ELS2                    : HF_BITS_2;  /* [5:4]          rw         */
           uint32 ELS3                    : HF_BITS_2;  /* [7:6]          rw         */
           uint32 CR0                     : HF_BITS_2;  /* [9:8]          rw         */
           uint32 CR1                     : HF_BITS_2;  /* [11:10]        rw         */
           uint32 CR2                     : HF_BITS_2;  /* [13:12]        rw         */
           uint32 CR3                     : HF_BITS_2;  /* [15:14]        rw         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } CTIM_CFG2;

    /* 0x10*/
    struct {
           uint32 MOD                     :HF_BITS_32;  /* [31:0]         rw         */
    } CTIM_MOD;

    /* 0x14*/
    struct {
           uint32 CNT                     :HF_BITS_32;  /* [31:0]         rw         */
    } CTIM_CNT;

    /* 0x18*/
    struct {
           uint32 RCAP0                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_RCAP0;

    /* 0x1C*/
    struct {
           uint32 RCAP1                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_RCAP1;

    /* 0x20*/
    struct {
           uint32 RCAP2                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_RCAP2;

    /* 0x24*/
    struct {
           uint32 RCAP3                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_RCAP3;

    /* 0x28*/
    struct {
           uint32 FCAP0                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_FCAP0;

    /* 0x2C*/
    struct {
           uint32 FCAP1                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_FCAP1;

    /* 0x30*/
    struct {
           uint32 FCAP2                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_FCAP2;

    /* 0x34*/
    struct {
           uint32 FCAP3                   :HF_BITS_32;  /* [31:0]         ro         */
    } CTIM_FCAP3;

    uint8 zReserved0x038[HF_SIZE_8];   /*pad 0x038 - 03F*/

    /* 0x40*/
    struct {
           uint32 REGWEN                  : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } CTIM_REGWEN;

};    /*ctimer_reg*/

struct Reg_Ctimer_W {
    /* 0x00*/
    uint32 CTIM_FLAG;
    /* 0x04*/
    uint32 CTIM_IEN;
    /* 0x08*/
    uint32 CTIM_CFG1;
    /* 0x0C*/
    uint32 CTIM_CFG2;
    /* 0x10*/
    uint32 CTIM_MOD;
    /* 0x14*/
    uint32 CTIM_CNT;
    /* 0x18*/
    uint32 CTIM_RCAP0;
    /* 0x1C*/
    uint32 CTIM_RCAP1;
    /* 0x20*/
    uint32 CTIM_RCAP2;
    /* 0x24*/
    uint32 CTIM_RCAP3;
    /* 0x28*/
    uint32 CTIM_FCAP0;
    /* 0x2C*/
    uint32 CTIM_FCAP1;
    /* 0x30*/
    uint32 CTIM_FCAP2;
    /* 0x34*/
    uint32 CTIM_FCAP3;
    uint8 zReserved0x038[HF_SIZE_8];   /*pad 0x038 - 03F*/

    /* 0x40*/
    uint32 CTIM_REGWEN;
};    /*ctimer_reg*/

typedef volatile struct Reg_Ctimer_Bf Reg_Ctimer_BfType;
typedef volatile struct Reg_Ctimer_W Reg_Ctimer_WType;

struct Reg_Dflash_Bf {
    /* 0x0*/
    struct {
           uint32 FAIL                    : HF_BITS_1;  /* [0]            r          */
           uint32 RSVD_1                  : HF_BITS_1;  /* [1]            r          */
           uint32 CMDABT                  : HF_BITS_1;  /* [2]            r/w1c      */
           uint32 RSVD_4_3                : HF_BITS_2;  /* [4:3]          r          */
           uint32 ACCERR                  : HF_BITS_1;  /* [5]            r/w1c      */
           uint32 PREABT                  : HF_BITS_1;  /* [6]            r/w1c      */
           uint32 CCIF                    : HF_BITS_1;  /* [7]            r/w1c      */
           uint32 RSVD_15_8               : HF_BITS_8;  /* [15:8]         r          */
           uint32 DFDIF                   : HF_BITS_1;  /* [16]           r/w1c      */
           uint32 SFDIF                   : HF_BITS_1;  /* [17]           r/w1c      */
           uint32 PROT_VLD                : HF_BITS_1;  /* [18]           r          */
           uint32 RSVD_29_19              :HF_BITS_11;  /* [29:19]        r          */
           uint32 DBG_ERSALL_DIS          : HF_BITS_1;  /* [30]           r          */
           uint32 FSEC                    : HF_BITS_1;  /* [31]           r          */
    } DFLASH_FSTAT;

    /* 0x4*/
    struct {
           uint32 BK_QUERY                : HF_BITS_1;  /* [0]            wo         */
           uint32 DATA_BUFF_CLR_EN        : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_6_2                : HF_BITS_5;  /* [6:2]          r          */
           uint32 CCIE                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 DBG_ERS_FLG             : HF_BITS_1;  /* [8]            r          */
           uint32 RSVD_15_9               : HF_BITS_7;  /* [15:9]         r          */
           uint32 DFDIE                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 SFDIE                   : HF_BITS_1;  /* [17]           r/w        */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        r          */
    } DFLASH_FCNFG;

    /* 0x8*/
    struct {
           uint32 RWSC                    : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_15_4               :HF_BITS_12;  /* [15:4]         r          */
           uint32 FECCF                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_23_17              : HF_BITS_7;  /* [23:17]        r          */
           uint32 ABTREQ                  : HF_BITS_1;  /* [24]           r/w        */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        r          */
    } DFLASH_FCTRL;

    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    struct {
           uint32 CMDCODE                 : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         r          */
    } DFLASH_FCMD;

    uint8 zReserved0x14[HF_SIZE_4];   /*pad 0x14 - 17*/

    /* 0x18*/
    struct {
           uint32 CMDADDR                 :HF_BITS_32;  /* [31:0]         r/w        */
    } DFLASH_FADDR;

    /* 0x1C*/
    struct {
           uint32 CMDADDRE                :HF_BITS_32;  /* [31:0]         r/w        */
    } DFLASH_FADDR_END;

    /* 0x20*/
    struct {
           uint32 CMDDATA0                :HF_BITS_32;  /* [31:0]         r/w        */
    } DFLASH_FDATA0;

    /* 0x24*/
    struct {
           uint32 CMDDATA1                :HF_BITS_32;  /* [31:0]         r/w        */
    } DFLASH_FDATA1;

    /* 0x28*/
    struct {
           uint32 CMDDATA2                :HF_BITS_32;  /* [31:0]         r/w        */
    } DFLASH_FDATA2;

    /* 0x2C*/
    struct {
           uint32 CMDDATA3                :HF_BITS_32;  /* [31:0]         r/w        */
    } DFLASH_FDATA3;

    /* 0x30*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_STRT           :HF_BITS_28;  /* [31:4]         r/w        */
    } DFLASH_BED_ADDR_STRT_RG0;

    /* 0x34*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_END            :HF_BITS_28;  /* [31:4]         r/w        */
    } DFLASH_BED_ADDR_END_RG0;

    /* 0x38*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_STRT           :HF_BITS_28;  /* [31:4]         r/w        */
    } DFLASH_BED_ADDR_STRT_RG1;

    /* 0x3C*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_END            :HF_BITS_28;  /* [31:4]         r/w        */
    } DFLASH_BED_ADDR_END_RG1;

    /* 0x40*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 ECC_IN_ADDR             :HF_BITS_28;  /* [31:4]         r/w        */
    } DFLASH_ECC_IN_ADDR;

    /* 0x44*/
    struct {
           uint32 ECC_9BIT                : HF_BITS_9;  /* [8:0]          r/w        */
           uint32 ECC_IN_EN               : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_30_10              :HF_BITS_21;  /* [30:10]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } DFLASH_ECC_IN_CTRL;

    /* 0x48*/
    struct {
           uint32 MBE_FLAG                : HF_BITS_1;  /* [0]            r/w1c      */
           uint32 MBE_OVERRUN             : HF_BITS_1;  /* [1]            r/o        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 MBE_ADDR                :HF_BITS_28;  /* [31:4]         r/o        */
    } DFLASH_MBE_STATE;

    /* 0x4C*/
    struct {
           uint32 SBE_FLAG                : HF_BITS_1;  /* [0]            r/w1c      */
           uint32 SBE_OVERRUN             : HF_BITS_1;  /* [1]            r/o        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 SBE_ADDR                :HF_BITS_28;  /* [31:4]         r/o        */
    } DFLASH_SBE_STATE;

};    /*dflash_reg*/

struct Reg_Dflash_W {
    /* 0x0*/
    uint32 DFLASH_FSTAT;
    /* 0x4*/
    uint32 DFLASH_FCNFG;
    /* 0x8*/
    uint32 DFLASH_FCTRL;
    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    uint32 DFLASH_FCMD;
    uint8 zReserved0x14[HF_SIZE_4];   /*pad 0x14 - 17*/

    /* 0x18*/
    uint32 DFLASH_FADDR;
    /* 0x1C*/
    uint32 DFLASH_FADDR_END;
    /* 0x20*/
    uint32 DFLASH_FDATA0;
    /* 0x24*/
    uint32 DFLASH_FDATA1;
    /* 0x28*/
    uint32 DFLASH_FDATA2;
    /* 0x2C*/
    uint32 DFLASH_FDATA3;
    /* 0x30*/
    uint32 DFLASH_BED_ADDR_STRT_RG0;
    /* 0x34*/
    uint32 DFLASH_BED_ADDR_END_RG0;
    /* 0x38*/
    uint32 DFLASH_BED_ADDR_STRT_RG1;
    /* 0x3C*/
    uint32 DFLASH_BED_ADDR_END_RG1;
    /* 0x40*/
    uint32 DFLASH_ECC_IN_ADDR;
    /* 0x44*/
    uint32 DFLASH_ECC_IN_CTRL;
    /* 0x48*/
    uint32 DFLASH_MBE_STATE;
    /* 0x4C*/
    uint32 DFLASH_SBE_STATE;
};    /*dflash_reg*/

typedef volatile struct Reg_Dflash_Bf Reg_Dflash_BfType;
typedef volatile struct Reg_Dflash_W Reg_Dflash_WType;

struct Reg_Dmamux_Bf {
    /* 0x00*/
    struct {
           uint32 ENABLE                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 SRC_MUX                 : HF_BITS_8;  /* [8:1]          r/w        */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         reserve    */
    } DMA_MUX_CH_CFG[HF_SIZE_16];

};    /*dma_mux_reg*/

struct Reg_Dmamux_W {
    /* 0x00*/
    uint32 DMA_MUX_CH_CFG[HF_SIZE_16];
};    /*dma_mux_reg*/

typedef volatile struct Reg_Dmamux_Bf Reg_Dmamux_BfType;
typedef volatile struct Reg_Dmamux_W Reg_Dmamux_WType;

struct Reg_Dma_Bf {
    /* 0x00*/
    struct {
           uint32 HALT                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 HOEE                    : HF_BITS_1;  /* [1]            r/w        */
           uint32 RRCAE                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 DBGE                    : HF_BITS_1;  /* [3]            r/w        */
           uint32 CX                      : HF_BITS_1;  /* [4]            r/w        */
           uint32 CXEE                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 BUSY                    : HF_BITS_1;  /* [6]            r/o        */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]         r/o        */
    } DMA_CONF;

    /* 0x04*/
    struct {
           uint32 DMAE0                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 DMAE1                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 DMAE2                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 DMAE3                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 DMAE4                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 DMAE5                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 DMAE6                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 DMAE7                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 DMAE8                   : HF_BITS_1;  /* [8]            r/w        */
           uint32 DMAE9                   : HF_BITS_1;  /* [9]            r/w        */
           uint32 DMAE10                  : HF_BITS_1;  /* [10]           r/w        */
           uint32 DMAE11                  : HF_BITS_1;  /* [11]           r/w        */
           uint32 DMAE12                  : HF_BITS_1;  /* [12]           r/w        */
           uint32 DMAE13                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 DMAE14                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 DMAE15                  : HF_BITS_1;  /* [15]           r/w        */
           uint32 DMAE0BM                 : HF_BITS_1;  /* [16]           wo         */
           uint32 DMAE1BM                 : HF_BITS_1;  /* [17]           wo         */
           uint32 DMAE2BM                 : HF_BITS_1;  /* [18]           wo         */
           uint32 DMAE3BM                 : HF_BITS_1;  /* [19]           wo         */
           uint32 DMAE4BM                 : HF_BITS_1;  /* [20]           wo         */
           uint32 DMAE5BM                 : HF_BITS_1;  /* [21]           wo         */
           uint32 DMAE6BM                 : HF_BITS_1;  /* [22]           wo         */
           uint32 DMAE7BM                 : HF_BITS_1;  /* [23]           wo         */
           uint32 DMAE8BM                 : HF_BITS_1;  /* [24]           wo         */
           uint32 DMAE9BM                 : HF_BITS_1;  /* [25]           wo         */
           uint32 DMAE10BM                : HF_BITS_1;  /* [26]           wo         */
           uint32 DMAE11BM                : HF_BITS_1;  /* [27]           wo         */
           uint32 DMAE12BM                : HF_BITS_1;  /* [28]           wo         */
           uint32 DMAE13BM                : HF_BITS_1;  /* [29]           wo         */
           uint32 DMAE14BM                : HF_BITS_1;  /* [30]           wo         */
           uint32 DMAE15BM                : HF_BITS_1;  /* [31]           wo         */
    } DMA_DMAE;

    uint8 zReserved0x08[HF_SIZE_4];   /*pad 0x08 - 0B*/

    /* 0x0C*/
    struct {
           uint32 EIE0                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 EIE1                    : HF_BITS_1;  /* [1]            r/w        */
           uint32 EIE2                    : HF_BITS_1;  /* [2]            r/w        */
           uint32 EIE3                    : HF_BITS_1;  /* [3]            r/w        */
           uint32 EIE4                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 EIE5                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 EIE6                    : HF_BITS_1;  /* [6]            r/w        */
           uint32 EIE7                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 EIE8                    : HF_BITS_1;  /* [8]            r/w        */
           uint32 EIE9                    : HF_BITS_1;  /* [9]            r/w        */
           uint32 EIE10                   : HF_BITS_1;  /* [10]           r/w        */
           uint32 EIE11                   : HF_BITS_1;  /* [11]           r/w        */
           uint32 EIE12                   : HF_BITS_1;  /* [12]           r/w        */
           uint32 EIE13                   : HF_BITS_1;  /* [13]           r/w        */
           uint32 EIE14                   : HF_BITS_1;  /* [14]           r/w        */
           uint32 EIE15                   : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } DMA_EIE;

    uint8 zReserved0x010[HF_SIZE_4];   /*pad 0x010 - 013*/

    /* 0x14*/
    struct {
           uint32 CCDONE                  : HF_BITS_4;  /* [3:0]          w/o        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]                     */
           uint32 CACDONE                 : HF_BITS_1;  /* [6]            w/o        */
           uint32 WPEN0                   : HF_BITS_1;  /* [7]            w/o        */
           uint32 SCSTART                 : HF_BITS_4;  /* [11:8]         w/o        */
           uint32 RSVD_13_12              : HF_BITS_2;  /* [13:12]                   */
           uint32 SACSTART                : HF_BITS_1;  /* [14]           w/o        */
           uint32 WPEN1                   : HF_BITS_1;  /* [15]           w/o        */
           uint32 CCES                    : HF_BITS_4;  /* [19:16]        w/o        */
           uint32 RSVD_21_20              : HF_BITS_2;  /* [21:20]                   */
           uint32 CACES                   : HF_BITS_1;  /* [22]           w/o        */
           uint32 WPEN2                   : HF_BITS_1;  /* [23]           w/o        */
           uint32 CCIS                    : HF_BITS_4;  /* [27:24]        w/o        */
           uint32 RSVD_29_28              : HF_BITS_2;  /* [29:28]                   */
           uint32 CACIS                   : HF_BITS_1;  /* [30]           w/o        */
           uint32 WPEN3                   : HF_BITS_1;  /* [31]           w/o        */
    } DMA_GCC;

    /* 0x18*/
    struct {
           uint32 DBEF                    : HF_BITS_1;  /* [0]            r/o        */
           uint32 SBEF                    : HF_BITS_1;  /* [1]            r/o        */
           uint32 RSVD_2                  : HF_BITS_1;  /* [2]                       */
           uint32 NUMEF                   : HF_BITS_1;  /* [3]            r/o        */
           uint32 DOEF                    : HF_BITS_1;  /* [4]            r/o        */
           uint32 DAEF                    : HF_BITS_1;  /* [5]            r/o        */
           uint32 SOEF                    : HF_BITS_1;  /* [6]            r/o        */
           uint32 SAEF                    : HF_BITS_1;  /* [7]            r/o        */
           uint32 CHEF                    : HF_BITS_4;  /* [11:8]         r/o        */
           uint32 RSVD_12                 : HF_BITS_1;  /* [12]                      */
           uint32 PRIEF                   : HF_BITS_1;  /* [13]           r/o        */
           uint32 CXE                     : HF_BITS_1;  /* [14]                      */
           uint32 ERRF                    : HF_BITS_1;  /* [15]           r/o        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } DMA_ES;

    /* 0x1C*/
    struct {
           uint32 ERR0                    : HF_BITS_1;  /* [0]            w1c        */
           uint32 ERR1                    : HF_BITS_1;  /* [1]            w1c        */
           uint32 ERR2                    : HF_BITS_1;  /* [2]            w1c        */
           uint32 ERR3                    : HF_BITS_1;  /* [3]            w1c        */
           uint32 ERR4                    : HF_BITS_1;  /* [4]            w1c        */
           uint32 ERR5                    : HF_BITS_1;  /* [5]            w1c        */
           uint32 ERR6                    : HF_BITS_1;  /* [6]            w1c        */
           uint32 ERR7                    : HF_BITS_1;  /* [7]            w1c        */
           uint32 ERR8                    : HF_BITS_1;  /* [8]            w1c        */
           uint32 ERR9                    : HF_BITS_1;  /* [9]            w1c        */
           uint32 ERR10                   : HF_BITS_1;  /* [10]           w1c        */
           uint32 ERR11                   : HF_BITS_1;  /* [11]           w1c        */
           uint32 ERR12                   : HF_BITS_1;  /* [12]           w1c        */
           uint32 ERR13                   : HF_BITS_1;  /* [13]           w1c        */
           uint32 ERR14                   : HF_BITS_1;  /* [14]           w1c        */
           uint32 ERR15                   : HF_BITS_1;  /* [15]           w1c        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        r/o        */
    } DMA_CES;

    /* 0x20*/
    struct {
           uint32 INT0                    : HF_BITS_1;  /* [0]            w1c        */
           uint32 INT1                    : HF_BITS_1;  /* [1]            w1c        */
           uint32 INT2                    : HF_BITS_1;  /* [2]            w1c        */
           uint32 INT3                    : HF_BITS_1;  /* [3]            w1c        */
           uint32 INT4                    : HF_BITS_1;  /* [4]            w1c        */
           uint32 INT5                    : HF_BITS_1;  /* [5]            w1c        */
           uint32 INT6                    : HF_BITS_1;  /* [6]            w1c        */
           uint32 INT7                    : HF_BITS_1;  /* [7]            w1c        */
           uint32 INT8                    : HF_BITS_1;  /* [8]            w1c        */
           uint32 INT9                    : HF_BITS_1;  /* [9]            w1c        */
           uint32 INT10                   : HF_BITS_1;  /* [10]           w1c        */
           uint32 INT11                   : HF_BITS_1;  /* [11]           w1c        */
           uint32 INT12                   : HF_BITS_1;  /* [12]           w1c        */
           uint32 INT13                   : HF_BITS_1;  /* [13]           w1c        */
           uint32 INT14                   : HF_BITS_1;  /* [14]           w1c        */
           uint32 INT15                   : HF_BITS_1;  /* [15]           w1c        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        r/o        */
    } DMA_CIS;

    /* 0x24*/
    struct {
           uint32 HRS0                    : HF_BITS_1;  /* [0]            r/o        */
           uint32 HRS1                    : HF_BITS_1;  /* [1]            r/o        */
           uint32 HRS2                    : HF_BITS_1;  /* [2]            r/o        */
           uint32 HRS3                    : HF_BITS_1;  /* [3]            r/o        */
           uint32 HRS4                    : HF_BITS_1;  /* [4]            r/o        */
           uint32 HRS5                    : HF_BITS_1;  /* [5]            r/o        */
           uint32 HRS6                    : HF_BITS_1;  /* [6]            r/o        */
           uint32 HRS7                    : HF_BITS_1;  /* [7]            r/o        */
           uint32 HRS8                    : HF_BITS_1;  /* [8]            r/o        */
           uint32 HRS9                    : HF_BITS_1;  /* [9]            r/o        */
           uint32 HRS10                   : HF_BITS_1;  /* [10]           r/o        */
           uint32 HRS11                   : HF_BITS_1;  /* [11]           r/o        */
           uint32 HRS12                   : HF_BITS_1;  /* [12]           r/o        */
           uint32 HRS13                   : HF_BITS_1;  /* [13]           r/o        */
           uint32 HRS14                   : HF_BITS_1;  /* [14]           r/o        */
           uint32 HRS15                   : HF_BITS_1;  /* [15]           r/o        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        r/o        */
    } DMA_CHRS;

    /* 0x28*/
    struct {
           uint32 CPRI3                   : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]          r/o        */
           uint32 CPDIS3                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 CSE3                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 CPRI2                   : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_13_12              : HF_BITS_2;  /* [13:12]        r/o        */
           uint32 CPDIS2                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 CSE2                    : HF_BITS_1;  /* [15]           r/w        */
           uint32 CPRI1                   : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_21_20              : HF_BITS_2;  /* [21:20]        r/o        */
           uint32 CPDIS1                  : HF_BITS_1;  /* [22]           r/w        */
           uint32 CSE1                    : HF_BITS_1;  /* [23]           r/w        */
           uint32 CPRI0                   : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 RSVD_29_28              : HF_BITS_2;  /* [29:28]        r/o        */
           uint32 CPDIS0                  : HF_BITS_1;  /* [30]           r/w        */
           uint32 CSE0                    : HF_BITS_1;  /* [31]           r/w        */
    } DMA_CPRI0;

    /* 0x2C*/
    struct {
           uint32 CPRI7                   : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]                     */
           uint32 CPDIS7                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 CSE7                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 CPRI6                   : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_13_12              : HF_BITS_2;  /* [13:12]                   */
           uint32 CPDIS6                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 CSE6                    : HF_BITS_1;  /* [15]           r/w        */
           uint32 CPRI5                   : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_21_20              : HF_BITS_2;  /* [21:20]                   */
           uint32 CPDIS5                  : HF_BITS_1;  /* [22]           r/w        */
           uint32 CSE5                    : HF_BITS_1;  /* [23]           r/w        */
           uint32 CPRI4                   : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 RSVD_29_28              : HF_BITS_2;  /* [29:28]                   */
           uint32 CPDIS4                  : HF_BITS_1;  /* [30]           r/w        */
           uint32 CSE4                    : HF_BITS_1;  /* [31]           r/w        */
    } DMA_CPRI1;

    /* 0x30*/
    struct {
           uint32 CPRI11                  : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]                     */
           uint32 CPDIS11                 : HF_BITS_1;  /* [6]            r/w        */
           uint32 CSE11                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 CPRI10                  : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_13_12              : HF_BITS_2;  /* [13:12]                   */
           uint32 CPDIS10                 : HF_BITS_1;  /* [14]           r/w        */
           uint32 CSE10                   : HF_BITS_1;  /* [15]           r/w        */
           uint32 CPRI9                   : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_21_20              : HF_BITS_2;  /* [21:20]                   */
           uint32 CPDIS9                  : HF_BITS_1;  /* [22]           r/w        */
           uint32 CSE9                    : HF_BITS_1;  /* [23]           r/w        */
           uint32 CPRI8                   : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 RSVD_29_28              : HF_BITS_2;  /* [29:28]                   */
           uint32 CPDIS8                  : HF_BITS_1;  /* [30]           r/w        */
           uint32 CSE8                    : HF_BITS_1;  /* [31]           r/w        */
    } DMA_CPRI2;

    /* 0x34*/
    struct {
           uint32 CPRI15                  : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]                     */
           uint32 CPDIS15                 : HF_BITS_1;  /* [6]            r/w        */
           uint32 CSE15                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 CPRI14                  : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_13_12              : HF_BITS_2;  /* [13:12]                   */
           uint32 CPDIS14                 : HF_BITS_1;  /* [14]           r/w        */
           uint32 CSE14                   : HF_BITS_1;  /* [15]           r/w        */
           uint32 CPRI13                  : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_21_20              : HF_BITS_2;  /* [21:20]                   */
           uint32 CPDIS13                 : HF_BITS_1;  /* [22]           r/w        */
           uint32 CSE13                   : HF_BITS_1;  /* [23]           r/w        */
           uint32 CPRI12                  : HF_BITS_4;  /* [27:24]        r/w        */
           uint32 RSVD_29_28              : HF_BITS_2;  /* [29:28]                   */
           uint32 CPDIS12                 : HF_BITS_1;  /* [30]           r/w        */
           uint32 CSE12                   : HF_BITS_1;  /* [31]           r/w        */
    } DMA_CPRI3;

    uint8 zReserved0x038[HF_SIZE_456];   /*pad 0x038 - 01FF*/

    /* 0x200*/
    struct {
    struct {
           uint32 SADDR                   :HF_BITS_32;  /* [31:0]         r/w        */
    } DMA_SADDR;

    /* 0x204*/
    struct {
           uint32 DADDR                   :HF_BITS_32;  /* [31:0]         r/w        */
    } DMA_DADDR;

    /* 0x208*/
    struct {
           sint32 SAOFF                   :HF_BITS_16;  /* [15:0]         r/w        */
           sint32 DAOFF                   :HF_BITS_16;  /* [31:16]        r/w        */
    } DMA_AOFF;

    /* 0x20C*/
    struct {
           sint32 MLSAOFF                 :HF_BITS_16;  /* [15:0]         r/w        */
           sint32 MLDAOFF                 :HF_BITS_16;  /* [31:16]        r/w        */
    } DMA_MLAOFF;

    /* 0x210*/
    struct {
           uint32 NUM                     :HF_BITS_32;  /* [31:0]         r/w        */
    } DMA_NUM;

    /* 0x214*/
    struct {
           uint32 MLITER                  :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 MLSTA                   :HF_BITS_16;  /* [31:16]        r/o        */
    } DMA_ITER;

    /* 0x218*/
    struct {
           uint32 START                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 INTE                    : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_2                  : HF_BITS_1;  /* [2]                       */
           uint32 REQDIS                  : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]                     */
           uint32 BUSY                    : HF_BITS_1;  /* [6]            r/o        */
           uint32 DONE                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_13_8               : HF_BITS_6;  /* [13:8]                    */
           uint32 BWC                     : HF_BITS_2;  /* [15:14]        r/w        */
           uint32 DSIZE                   : HF_BITS_2;  /* [17:16]        r/w        */
           uint32 RSVD_23_18              : HF_BITS_6;  /* [23:18]                   */
           uint32 SSIZE                   : HF_BITS_2;  /* [25:24]        r/w        */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]                   */
    } DMA_CS;

    uint8 zReserved[HF_SIZE_4];
    } DMA_CH_CONFIG[HF_SIZE_16];

};    /*dma_reg*/

struct Reg_Dma_W {
    /* 0x00*/
    uint32 DMA_CONF;
    /* 0x04*/
    uint32 DMA_DMAE;
    uint8 zReserved0x08[HF_SIZE_4];   /*pad 0x08 - 0B*/

    /* 0x0C*/
    uint32 DMA_EIE;
    uint8 zReserved0x010[HF_SIZE_4];   /*pad 0x010 - 013*/

    /* 0x14*/
    uint32 DMA_GCC;
    /* 0x18*/
    uint32 DMA_ES;
    /* 0x1C*/
    uint32 DMA_CES;
    /* 0x20*/
    uint32 DMA_CIS;
    /* 0x24*/
    uint32 DMA_CHRS;
    /* 0x28*/
    uint32 DMA_CPRI0;
    /* 0x2C*/
    uint32 DMA_CPRI1;
    /* 0x30*/
    uint32 DMA_CPRI2;
    /* 0x34*/
    uint32 DMA_CPRI3;
    uint8 zReserved0x038[HF_SIZE_456];   /*pad 0x038 - 01FF*/

    /* 0x200*/
    struct {
    uint32 DMA_SADDR;
    /* 0x204*/
    uint32 DMA_DADDR;
    /* 0x208*/
    uint32 DMA_AOFF;
    /* 0x20C*/
    uint32 DMA_MLAOFF;
    /* 0x210*/
    uint32 DMA_NUM;
    /* 0x214*/
    uint32 DMA_ITER;
    /* 0x218*/
    uint32 DMA_CS;
    uint8 zReserved[HF_SIZE_4];
    } DMA_CH_CONFIG[HF_SIZE_16];
};    /*dma_reg*/

typedef volatile struct Reg_Dma_Bf Reg_Dma_BfType;
typedef volatile struct Reg_Dma_W Reg_Dma_WType;

struct Reg_Eiru_Bf {
    /* 0x00*/
    struct {
           uint32 SRAM0_ER_DIS            : HF_BITS_1;  /* [0]            r/w        */
           uint32 SRAM0_EW_DIS            : HF_BITS_1;  /* [1]            r/w        */
           uint32 SRAM0_ESB_DIS           : HF_BITS_1;  /* [2]            r/w        */
           uint32 SRAM0_EMB_DIS           : HF_BITS_1;  /* [3]            r/w        */
           uint32 SRAM0_EEI_EN            : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 SRAM1_ER_DIS            : HF_BITS_1;  /* [8]            r/w        */
           uint32 SRAM1_EW_DIS            : HF_BITS_1;  /* [9]            r/w        */
           uint32 SRAM1_ESB_DIS           : HF_BITS_1;  /* [10]           r/w        */
           uint32 SRAM1_EMB_DIS           : HF_BITS_1;  /* [11]           r/w        */
           uint32 SRAM1_EEI_EN            : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_16_13              : HF_BITS_4;  /* [16:13]        ro         */
           uint32 CACHE_ERR_EN            : HF_BITS_1;  /* [17]           r/w        */
           uint32 CACHE_DIS_EN            : HF_BITS_1;  /* [18]           r/w        */
           uint32 RSVD_30_19              :HF_BITS_12;  /* [30:19]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } EIRU_CR;

    /* 0x04*/
    struct {
           uint32 RSVD_1_0                : HF_BITS_2;  /* [1:0]          ro         */
           uint32 EEIADDR                 :HF_BITS_30;  /* [31:2]         r/w        */
    } EIRU_EEIADDR;

    uint8 zReserved0x08[HF_SIZE_8];   /*pad 0x08 - 0F*/

    /* 0x10*/
    struct {
           uint32 EFPROT                  : HF_BITS_4;  /* [3:0]          ro         */
           uint32 EFSIZE                  : HF_BITS_3;  /* [6:4]          ro         */
           uint32 EFW                     : HF_BITS_1;  /* [7]            ro         */
           uint32 EFMST                   : HF_BITS_8;  /* [15:8]         ro         */
           uint32 RSVD_28_16              :HF_BITS_13;  /* [28:16]        ro         */
           uint32 SBERR                   : HF_BITS_1;  /* [29]           rw1c       */
           uint32 MBERR                   : HF_BITS_1;  /* [30]           rw1c       */
           uint32 OVERRUN                 : HF_BITS_1;  /* [31]           ro         */
    } EIRU_SRAM0_EESR;

    /* 0x14*/
    struct {
           uint32 EFADDR                  :HF_BITS_32;  /* [31:0]         ro         */
    } EIRU_SRAM0_FADDR;

    /* 0x18*/
    struct {
           uint32 EFDATA                  :HF_BITS_32;  /* [31:0]         ro         */
    } EIRU_SRAM0_FDATA;

    /* 0x1C*/
    struct {
           uint32 ECCMASK                 : HF_BITS_7;  /* [6:0]          rw         */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]         ro         */
    } EIRU_SRAM0_ECCMASK;

    /* 0x20*/
    struct {
           uint32 DATAMASK                :HF_BITS_32;  /* [31:0]         rw         */
    } EIRU_SRAM0_DATAMASK;

    uint8 zReserved0x024[HF_SIZE_12];   /*pad 0x024 - 02F*/

    /* 0x30*/
    struct {
           uint32 EFPROT                  : HF_BITS_4;  /* [3:0]          ro         */
           uint32 EFSIZE                  : HF_BITS_3;  /* [6:4]          ro         */
           uint32 EFW                     : HF_BITS_1;  /* [7]            ro         */
           uint32 EFMST                   : HF_BITS_8;  /* [15:8]         ro         */
           uint32 RSVD_28_16              :HF_BITS_13;  /* [28:16]        ro         */
           uint32 SBERR                   : HF_BITS_1;  /* [29]           rw1c       */
           uint32 MBERR                   : HF_BITS_1;  /* [30]           rw1c       */
           uint32 OVERRUN                 : HF_BITS_1;  /* [31]           ro         */
    } EIRU_SRAM1_EESR;

    /* 0x34*/
    struct {
           uint32 EFADDR                  :HF_BITS_32;  /* [31:0]         ro         */
    } EIRU_SRAM1_FADDR;

    /* 0x38*/
    struct {
           uint32 EFDATA                  :HF_BITS_32;  /* [31:0]         ro         */
    } EIRU_SRAM1_FDATA;

    /* 0x3C*/
    struct {
           uint32 ECCMASK                 : HF_BITS_7;  /* [6:0]          rw         */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]         ro         */
    } EIRU_SRAM1_ECCMASK;

    /* 0x40*/
    struct {
           uint32 DATAMASK                :HF_BITS_32;  /* [31:0]         rw         */
    } EIRU_SRAM1_DATAMASK;

    uint8 zReserved0x44[HF_SIZE_8];   /*pad 0x44 - 4B*/

    /* 0x4c*/
    struct {
           uint32 FADR                    :HF_BITS_15;  /* [14:0]         ro         */
           uint32 RSVD_29_15              :HF_BITS_15;  /* [29:15]        ro         */
           uint32 PRTERR                  : HF_BITS_1;  /* [30]           rw1c       */
           uint32 PRTOVER                 : HF_BITS_1;  /* [31]           ro         */
    } EIRU_CACHE_FSR;

};    /*eiru_reg*/

struct Reg_Eiru_W {
    /* 0x00*/
    uint32 EIRU_CR;
    /* 0x04*/
    uint32 EIRU_EEIADDR;
    uint8 zReserved0x08[HF_SIZE_8];   /*pad 0x08 - 0F*/

    /* 0x10*/
    uint32 EIRU_SRAM0_EESR;
    /* 0x14*/
    uint32 EIRU_SRAM0_FADDR;
    /* 0x18*/
    uint32 EIRU_SRAM0_FDATA;
    /* 0x1C*/
    uint32 EIRU_SRAM0_ECCMASK;
    /* 0x20*/
    uint32 EIRU_SRAM0_DATAMASK;
    uint8 zReserved0x024[HF_SIZE_12];   /*pad 0x024 - 02F*/

    /* 0x30*/
    uint32 EIRU_SRAM1_EESR;
    /* 0x34*/
    uint32 EIRU_SRAM1_FADDR;
    /* 0x38*/
    uint32 EIRU_SRAM1_FDATA;
    /* 0x3C*/
    uint32 EIRU_SRAM1_ECCMASK;
    /* 0x40*/
    uint32 EIRU_SRAM1_DATAMASK;
    uint8 zReserved0x44[HF_SIZE_8];   /*pad 0x44 - 4B*/

    /* 0x4c*/
    uint32 EIRU_CACHE_FSR;
};    /*eiru_reg*/

typedef volatile struct Reg_Eiru_Bf Reg_Eiru_BfType;
typedef volatile struct Reg_Eiru_W Reg_Eiru_WType;

struct Reg_Ewdt_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 EWDTE                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 DEBUGE                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 WAITE                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]            ro         */
           uint32 INTE                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 INPE                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 INPP                    : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_11_7               : HF_BITS_5;  /* [11:7]         ro         */
           uint32 TICEN                   : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_23_13              :HF_BITS_11;  /* [23:13]        ro         */
           uint32 INTF                    : HF_BITS_1;  /* [24]           w1c        */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        ro         */
    } EWDT_CS;

    /* 0xC*/
    struct {
           uint32 COMPH                   :HF_BITS_32;  /* [31:0]         r/w        */
    } EWDT_COMPH;

    /* 0x10*/
    struct {
           uint32 COMPL                   :HF_BITS_32;  /* [31:0]         r/w        */
    } EWDT_COMPL;

    /* 0x14*/
    struct {
           uint32 CNT                     :HF_BITS_32;  /* [31:0]         r/w        */
    } EWDT_CNT;

};    /*ewdt_reg*/

struct Reg_Ewdt_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 EWDT_CS;
    /* 0xC*/
    uint32 EWDT_COMPH;
    /* 0x10*/
    uint32 EWDT_COMPL;
    /* 0x14*/
    uint32 EWDT_CNT;
};    /*ewdt_reg*/

typedef volatile struct Reg_Ewdt_Bf Reg_Ewdt_BfType;
typedef volatile struct Reg_Ewdt_W Reg_Ewdt_WType;



struct Reg_Gpio_Bf {
    /* 0x0*/
    struct {
           uint32 PDO                     :HF_BITS_32;  /* [31:0]         r/w        */
    } GPIOx_PDOR;

    /* 0x4*/
    struct {
           uint32 PSO                     :HF_BITS_32;  /* [31:0]         wo         */
    } GPIOx_PSOR;

    /* 0x8*/
    struct {
           uint32 PCO                     :HF_BITS_32;  /* [31:0]         wo         */
    } GPIOx_PCOR;

    /* 0xC*/
    struct {
           uint32 PTO                     :HF_BITS_32;  /* [31:0]         wo         */
    } GPIOx_PTOR;

    /* 0x10*/
    struct {
           uint32 PDI                     :HF_BITS_32;  /* [31:0]         ro         */
    } GPIOx_PDIR;

    /* 0x14*/
    struct {
           uint32 PDD                     :HF_BITS_32;  /* [31:0]         r/w        */
    } GPIOx_PDDR;

};    /*gpio_reg*/

struct Reg_Gpio_W {
    /* 0x0*/
    uint32 GPIOx_PDOR;
    /* 0x4*/
    uint32 GPIOx_PSOR;
    /* 0x8*/
    uint32 GPIOx_PCOR;
    /* 0xC*/
    uint32 GPIOx_PTOR;
    /* 0x10*/
    uint32 GPIOx_PDIR;
    /* 0x14*/
    uint32 GPIOx_PDDR;
};    /*gpio_reg*/

typedef volatile struct Reg_Gpio_Bf Reg_Gpio_BfType;
typedef volatile struct Reg_Gpio_W Reg_Gpio_WType;

struct Reg_Hmac_Bf {
    /* 0x00*/
    struct {
           uint32 HMAC_START              : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 HMAC_INIT               : HF_BITS_1;  /* [8]            WO         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         RO         */
    } HMAC_CTRL;

    /* 0x04*/
    struct {
           uint32 DMA_EN                  : HF_BITS_1;  /* [0]            RW         */
           uint32 HMAC_DMA_EN             : HF_BITS_1;  /* [1]            RW         */
           uint32 RSVD_7_2                : HF_BITS_6;  /* [7:2]          RO         */
           uint32 OP_MODE                 : HF_BITS_2;  /* [9:8]          RW         */
           uint32 RSVD_15_10              : HF_BITS_6;  /* [15:10]        RO         */
           uint32 ALG_MODE                : HF_BITS_2;  /* [17:16]        RW         */
           uint32 RSVD_23_18              : HF_BITS_6;  /* [23:18]        RO         */
           uint32 BIG_ENDIAN_IN           : HF_BITS_1;  /* [24]           RW         */
           uint32 BIG_ENDIAN_OUT          : HF_BITS_1;  /* [25]           RW         */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]        RO         */
    } HMAC_CONFIG;

    uint8 zReserved0x08[HF_SIZE_8];   /*pad 0x08 - 0F*/

    /* 0x10*/
    struct {
           uint32 INTR_STATUS             : HF_BITS_1;  /* [0]            RO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } HMAC_INTERRUPT_STATUS;

    /* 0x14*/
    struct {
           uint32 INTR_ENABLE             : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } HMAC_INTERRUPT_ENABLE;

    uint8 zReserved0x18[HF_SIZE_4];   /*pad 0x18 - 1B*/

    /* 0x1c*/
    struct {
           uint32 INTR_CLEAR              : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } HMAC_INTERRUPT_CLEAR;

    /* 0x20*/
    struct {
           uint32 CODE_SIZE_0             :HF_BITS_32;  /* [31:0]         RW         */
    } HMAC_CODE_SIZE_0;

    /* 0x24*/
    struct {
           uint32 CODE_SIZE_1             :HF_BITS_32;  /* [31:0]         RW         */
    } HMAC_CODE_SIZE_1;

    /* 0x28*/
    struct {
           uint32 CODE_SIZE_2             :HF_BITS_32;  /* [31:0]         RW         */
    } HMAC_CODE_SIZE_2;

    /* 0x2c*/
    struct {
           uint32 CODE_SIZE_3             :HF_BITS_22;  /* [21:0]         RW         */
           uint32 RSVD_31_22              :HF_BITS_10;  /* [31:22]        RO         */
    } HMAC_CODE_SIZE_3;

    /* 0x30*/
    struct {
           uint32 KEY_SIZE_0              :HF_BITS_32;  /* [31:0]         RW         */
    } HMAC_KEY_SIZE_0;

    /* 0x34*/
    struct {
           uint32 KEY_SIZE_1              :HF_BITS_32;  /* [31:0]         RW         */
    } HMAC_KEY_SIZE_1;

    /* 0x38*/
    struct {
           uint32 KEY_SIZE_2              :HF_BITS_32;  /* [31:0]         RW         */
    } HMAC_KEY_SIZE_2;

    /* 0x3c*/
    struct {
           uint32 KEY_SIZE_3              :HF_BITS_22;  /* [21:0]         RW         */
           uint32 RSVD_31_22              :HF_BITS_10;  /* [31:22]        RO         */
    } HMAC_KEY_SIZE_3;

    /* 0x40*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA0;

    /* 0x44*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA1;

    /* 0x48*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA2;

    /* 0x4c*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA3;

    /* 0x50*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA4;

    /* 0x54*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA5;

    /* 0x58*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA6;

    /* 0x5c*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA7;

    /* 0x60*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA8;

    /* 0x64*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA9;

    /* 0x68*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA10;

    /* 0x6c*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA11;

    /* 0x70*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA12;

    /* 0x74*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA13;

    /* 0x78*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA14;

    /* 0x7c*/
    struct {
           uint32 OUTPUT_DATA             :HF_BITS_32;  /* [31:0]         RO         */
    } HMAC_OUTPUT_DATA15;

    /* 0x80*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA0;

    /* 0x84*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA1;

    /* 0x88*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA2;

    /* 0x8c*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA3;

    /* 0x90*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA4;

    /* 0x94*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA5;

    /* 0x98*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA6;

    /* 0x9c*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA7;

    /* 0xa0*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA8;

    /* 0xa4*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA9;

    /* 0xa8*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA10;

    /* 0xac*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA11;

    /* 0xb0*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA12;

    /* 0xb4*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA13;

    /* 0xb8*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA14;

    /* 0xbc*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA15;

    /* 0xc0*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA16;

    /* 0xc4*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA17;

    /* 0xc8*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA18;

    /* 0xcc*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA19;

    /* 0xd0*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA20;

    /* 0xd4*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA21;

    /* 0xd8*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA22;

    /* 0xdc*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA23;

    /* 0xe0*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA24;

    /* 0xe4*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA25;

    /* 0xe8*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA26;

    /* 0xec*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA27;

    /* 0xf0*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA28;

    /* 0xf4*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA29;

    /* 0xf8*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA30;

    /* 0xfc*/
    struct {
           uint32 INPUT_DATA              :HF_BITS_32;  /* [31:0]         WO         */
    } HMAC_INPUT_DATA31;

};    /*hmac_reg*/

struct Reg_Hmac_W {
    /* 0x00*/
    uint32 HMAC_CTRL;
    /* 0x04*/
    uint32 HMAC_CONFIG;
    uint8 zReserved0x08[HF_SIZE_8];   /*pad 0x08 - 0F*/

    /* 0x10*/
    uint32 HMAC_INTERRUPT_STATUS;
    /* 0x14*/
    uint32 HMAC_INTERRUPT_ENABLE;
    uint8 zReserved0x18[HF_SIZE_4];   /*pad 0x18 - 1B*/

    /* 0x1c*/
    uint32 HMAC_INTERRUPT_CLEAR;
    /* 0x20*/
    uint32 HMAC_CODE_SIZE_0;
    /* 0x24*/
    uint32 HMAC_CODE_SIZE_1;
    /* 0x28*/
    uint32 HMAC_CODE_SIZE_2;
    /* 0x2c*/
    uint32 HMAC_CODE_SIZE_3;
    /* 0x30*/
    uint32 HMAC_KEY_SIZE_0;
    /* 0x34*/
    uint32 HMAC_KEY_SIZE_1;
    /* 0x38*/
    uint32 HMAC_KEY_SIZE_2;
    /* 0x3c*/
    uint32 HMAC_KEY_SIZE_3;
    /* 0x40*/
    uint32 HMAC_OUTPUT_DATA0;
    /* 0x44*/
    uint32 HMAC_OUTPUT_DATA1;
    /* 0x48*/
    uint32 HMAC_OUTPUT_DATA2;
    /* 0x4c*/
    uint32 HMAC_OUTPUT_DATA3;
    /* 0x50*/
    uint32 HMAC_OUTPUT_DATA4;
    /* 0x54*/
    uint32 HMAC_OUTPUT_DATA5;
    /* 0x58*/
    uint32 HMAC_OUTPUT_DATA6;
    /* 0x5c*/
    uint32 HMAC_OUTPUT_DATA7;
    /* 0x60*/
    uint32 HMAC_OUTPUT_DATA8;
    /* 0x64*/
    uint32 HMAC_OUTPUT_DATA9;
    /* 0x68*/
    uint32 HMAC_OUTPUT_DATA10;
    /* 0x6c*/
    uint32 HMAC_OUTPUT_DATA11;
    /* 0x70*/
    uint32 HMAC_OUTPUT_DATA12;
    /* 0x74*/
    uint32 HMAC_OUTPUT_DATA13;
    /* 0x78*/
    uint32 HMAC_OUTPUT_DATA14;
    /* 0x7c*/
    uint32 HMAC_OUTPUT_DATA15;
    /* 0x80*/
    uint32 HMAC_INPUT_DATA0;
    /* 0x84*/
    uint32 HMAC_INPUT_DATA1;
    /* 0x88*/
    uint32 HMAC_INPUT_DATA2;
    /* 0x8c*/
    uint32 HMAC_INPUT_DATA3;
    /* 0x90*/
    uint32 HMAC_INPUT_DATA4;
    /* 0x94*/
    uint32 HMAC_INPUT_DATA5;
    /* 0x98*/
    uint32 HMAC_INPUT_DATA6;
    /* 0x9c*/
    uint32 HMAC_INPUT_DATA7;
    /* 0xa0*/
    uint32 HMAC_INPUT_DATA8;
    /* 0xa4*/
    uint32 HMAC_INPUT_DATA9;
    /* 0xa8*/
    uint32 HMAC_INPUT_DATA10;
    /* 0xac*/
    uint32 HMAC_INPUT_DATA11;
    /* 0xb0*/
    uint32 HMAC_INPUT_DATA12;
    /* 0xb4*/
    uint32 HMAC_INPUT_DATA13;
    /* 0xb8*/
    uint32 HMAC_INPUT_DATA14;
    /* 0xbc*/
    uint32 HMAC_INPUT_DATA15;
    /* 0xc0*/
    uint32 HMAC_INPUT_DATA16;
    /* 0xc4*/
    uint32 HMAC_INPUT_DATA17;
    /* 0xc8*/
    uint32 HMAC_INPUT_DATA18;
    /* 0xcc*/
    uint32 HMAC_INPUT_DATA19;
    /* 0xd0*/
    uint32 HMAC_INPUT_DATA20;
    /* 0xd4*/
    uint32 HMAC_INPUT_DATA21;
    /* 0xd8*/
    uint32 HMAC_INPUT_DATA22;
    /* 0xdc*/
    uint32 HMAC_INPUT_DATA23;
    /* 0xe0*/
    uint32 HMAC_INPUT_DATA24;
    /* 0xe4*/
    uint32 HMAC_INPUT_DATA25;
    /* 0xe8*/
    uint32 HMAC_INPUT_DATA26;
    /* 0xec*/
    uint32 HMAC_INPUT_DATA27;
    /* 0xf0*/
    uint32 HMAC_INPUT_DATA28;
    /* 0xf4*/
    uint32 HMAC_INPUT_DATA29;
    /* 0xf8*/
    uint32 HMAC_INPUT_DATA30;
    /* 0xfc*/
    uint32 HMAC_INPUT_DATA31;
};    /*hmac_reg*/

typedef volatile struct Reg_Hmac_Bf Reg_Hmac_BfType;
typedef volatile struct Reg_Hmac_W Reg_Hmac_WType;

struct Reg_I2c_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x08*/
    struct {
           uint32 MODULE_EN               : HF_BITS_1;  /* [0]            r/w        */
           uint32 SLAVE_ACK_GENCALL       : HF_BITS_1;  /* [1]            r/w        */
           uint32 SLAVE_NACK              : HF_BITS_1;  /* [2]            r/w        */
           uint32 SDA_RECOVER_EN          : HF_BITS_1;  /* [3]            r/w        */
           uint32 MASTER_ABORT            : HF_BITS_1;  /* [4]            r/w        */
           uint32 BUS_RECOVER_EN          : HF_BITS_1;  /* [5]            r/w        */
           uint32 MASTER_BLK_TXFIFO       : HF_BITS_1;  /* [6]            r/w        */
           uint32 H_MCODE                 : HF_BITS_3;  /* [9:7]          r/w        */
           uint32 RXFIFO_RESET            : HF_BITS_1;  /* [10]           r/w        */
           uint32 TXFIFO_RESET            : HF_BITS_1;  /* [11]           r/w        */
           uint32 FIFO_GLOBAL_RESET       : HF_BITS_1;  /* [12]           r/w        */
           uint32 STOP_EN                 : HF_BITS_1;  /* [13]           r/w        */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        ro         */
    } I2C_CONFIG0;

    /* 0x0c*/
    struct {
           uint32 SLAVE_MODE_DIS          : HF_BITS_1;  /* [0]            r/w        */
           uint32 MASTER_MODE_EN          : HF_BITS_1;  /* [1]            r/w        */
           uint32 MASTER_RESTART_EN       : HF_BITS_1;  /* [2]            r/w        */
           uint32 SLAVE_STOP_DET_EN       : HF_BITS_1;  /* [3]            r/w        */
           uint32 MASTER_STOP_DET_EN      : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_5                  : HF_BITS_1;  /* [5]            r/o        */
           uint32 SPEED_SEL               : HF_BITS_2;  /* [7:6]          r/w        */
           uint32 HOLD_EN_RXFIFO_FULL     : HF_BITS_1;  /* [8]            r/w        */
           uint32 SLAVE_10BIT_ADDR_SEL    : HF_BITS_1;  /* [9]            r/w        */
           uint32 MASTER_10BIT_ADDR_SEL   : HF_BITS_1;  /* [10]           r/w        */
           uint32 M_BURST_RD_EN           : HF_BITS_1;  /* [11]           r/w        */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]        ro         */
    } I2C_CONFIG1;

    /* 0x10*/
    struct {
           uint32 SDA_SETUP_TIMING        : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         ro         */
    } I2C_SDA_SETUP_TIMING;

    /* 0x14*/
    struct {
           uint32 SDA_TX_HOLD_TIMING      :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 SDA_RX_HOLD_TIMING      : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } I2C_SDA_HOLD_TIMING;

    /* 0x18*/
    struct {
           uint32 RXFIFO_DMA_EN           : HF_BITS_1;  /* [0]            r/w        */
           uint32 TXFIFO_DMA_EN           : HF_BITS_1;  /* [1]            r/w        */
           uint32 DMA_TXFIFO_WATERMARK    : HF_BITS_2;  /* [3:2]          r/w        */
           uint32 DMA_RXFIFO_WATERMARK    : HF_BITS_2;  /* [5:4]          r/w        */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]         ro         */
    } I2C_DMA_CTRL;

    /* 0x1c*/
    struct {
           uint32 I2C_CALL_IE             : HF_BITS_1;  /* [0]            r/w        */
           uint32 I2C_TX_OVF_IE           : HF_BITS_1;  /* [1]            r/w        */
           uint32 I2C_ERROR_ABORT_IE      : HF_BITS_1;  /* [2]            r/w        */
           uint32 I2C_ACTIVITY_DET_IE     : HF_BITS_1;  /* [3]            r/w        */
           uint32 I2C_STOP_DET_IE         : HF_BITS_1;  /* [4]            r/w        */
           uint32 I2C_START_DET_IE        : HF_BITS_1;  /* [5]            r/w        */
           uint32 I2C_SLV_ADDR2_MATCH_IE  : HF_BITS_1;  /* [6]            r/w        */
           uint32 I2C_SLV_ADDR1_MATCH_IE  : HF_BITS_1;  /* [7]            r/w        */
           uint32 I2C_SLV_ADDR0_MATCH_IE  : HF_BITS_1;  /* [8]            r/w        */
           uint32 RSVD_21_9               :HF_BITS_13;  /* [21:9]         ro         */
           uint32 SLAVE_RD_REQ_IE         : HF_BITS_1;  /* [22]           r/w        */
           uint32 RX_DONE_IE              : HF_BITS_1;  /* [23]           r/w        */
           uint32 RX_UNDER_IE             : HF_BITS_1;  /* [24]           r/w        */
           uint32 RX_OVF_IE               : HF_BITS_1;  /* [25]           r/w        */
           uint32 RESTART_DET_IE          : HF_BITS_1;  /* [26]           r/w        */
           uint32 SCL_STUCK_AT_LOW_IE     : HF_BITS_1;  /* [27]           r/w        */
           uint32 SDA_STUCK_AT_LOW_IE     : HF_BITS_1;  /* [28]           r/w        */
           uint32 RSVD_29                 : HF_BITS_1;  /* [29]           ro         */
           uint32 RX_FULL_IE              : HF_BITS_1;  /* [30]           r/w        */
           uint32 TX_EMPTY_IE             : HF_BITS_1;  /* [31]           r/w        */
    } I2C_INT_ENABLE;

    /* 0x20*/
    struct {
           uint32 DATA                    : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 CMD_MASTER_DIRECTION    : HF_BITS_1;  /* [8]            wo         */
           uint32 CMD_STOP                : HF_BITS_1;  /* [9]            wo         */
           uint32 CMD_RESTART             : HF_BITS_1;  /* [10]           wo         */
           uint32 RSVD_31_11              :HF_BITS_21;  /* [31:11]        ro         */
    } I2C_COMMAND_DATA;

    /* 0x24*/
    struct {
           uint32 DEST_ADDR               :HF_BITS_10;  /* [9:0]          r/w        */
           uint32 MASTER_CMD_SEL          : HF_BITS_2;  /* [11:10]        r/w        */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]        ro         */
    } I2C_DEST_ADDR;

    /* 0x28*/
    struct {
           uint32 SLV_ADDR                :HF_BITS_10;  /* [9:0]          r/w        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        ro         */
    } I2C_SLAVE_ADDR;

    /* 0x2c*/
    struct {
           uint32 STD_SCL_HCNT            :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } I2C_STD_SCL_HCNT;

    /* 0x30*/
    struct {
           uint32 STD_SCL_LCNT            :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } I2C_STD_SCL_LCNT;

    /* 0x34*/
    struct {
           uint32 FST_SCL_HCNT            :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        reserve    */
    } I2C_FST_SCL_HCNT;

    /* 0x38*/
    struct {
           uint32 FST_SCL_LCNT            :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } I2C_FST_SCL_LCNT;

    /* 0x3c*/
    struct {
           uint32 HS_SCL_HCNT             :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } I2C_HS_SCL_HCNT;

    /* 0x40*/
    struct {
           uint32 HS_SCL_LCNT             :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } I2C_HS_SCL_LCNT;

    /* 0x44*/
    struct {
           uint32 RXFIFO_WATER_MARK       : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         ro         */
    } I2C_RXFIFO_WATER_MARK;

    /* 0x48*/
    struct {
           uint32 TXFIFO_WATER_MARK       : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         ro         */
    } I2C_TXFIFO_WATER_MARK;

    /* 0x4c*/
    struct {
           uint32 TX_FIFO_CNT             : HF_BITS_3;  /* [2:0]          ro         */
           uint32 RSVD_31_3               :HF_BITS_29;  /* [31:3]         ro         */
    } I2C_TX_FIFO_CNT;

    /* 0x50*/
    struct {
           uint32 RX_FIFO_CNT             : HF_BITS_3;  /* [2:0]          ro         */
           uint32 RSVD_31_3               :HF_BITS_29;  /* [31:3]         ro         */
    } I2C_RX_FIFO_CNT;

    /* 0x54*/
    struct {
           uint32 FSTD_SPKLEN             : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         ro         */
    } I2C_FSTD_SPKCNT;

    /* 0x58*/
    struct {
           uint32 HS_SPKLEN               : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         ro         */
    } I2C_HS_SPKCNT;

    /* 0x5c*/
    struct {
           uint32 GENERAL_CALL            : HF_BITS_1;  /* [0]            w1c        */
           uint32 TXFIFO_OVERUN           : HF_BITS_1;  /* [1]            w1c        */
           uint32 ERROR_ABORT             : HF_BITS_1;  /* [2]            w1c        */
           uint32 ACTIVITY                : HF_BITS_1;  /* [3]            w1c        */
           uint32 STOP_DETECT             : HF_BITS_1;  /* [4]            w1c        */
           uint32 START_DETECT            : HF_BITS_1;  /* [5]            w1c        */
           uint32 ADDR2_MATCH_FLG         : HF_BITS_1;  /* [6]            w1c        */
           uint32 ADDR1_MATCH_FLG         : HF_BITS_1;  /* [7]            w1c        */
           uint32 ADDR0_MATCH_FLG         : HF_BITS_1;  /* [8]            w1c        */
           uint32 RSVD_21_9               :HF_BITS_13;  /* [21:9]         ro         */
           uint32 SLAVE_READ_REQ          : HF_BITS_1;  /* [22]           w1c        */
           uint32 RXFIFO_DONE             : HF_BITS_1;  /* [23]           w1c        */
           uint32 RXFIFO_UNDERUN          : HF_BITS_1;  /* [24]           w1c        */
           uint32 RXFIFO_OVERUN           : HF_BITS_1;  /* [25]           w1c        */
           uint32 RESTART_DET             : HF_BITS_1;  /* [26]           w1c        */
           uint32 SCL_STUCK_AT_LOW        : HF_BITS_1;  /* [27]           w1c        */
           uint32 SDA_STUCK_AT_LOW        : HF_BITS_1;  /* [28]           w1c        */
           uint32 RSVD_29                 : HF_BITS_1;  /* [29]           ro         */
           uint32 RXFIFO_FULL             : HF_BITS_1;  /* [30]           ro         */
           uint32 TXFIFO_EMPTY            : HF_BITS_1;  /* [31]           ro         */
    } I2C_STATUS0;

    /* 0x60*/
    struct {
           uint32 MASTER_IS_ACTIVE        : HF_BITS_1;  /* [0]            ro         */
           uint32 SLAVE_IS_ACTIVE         : HF_BITS_1;  /* [1]            ro         */
           uint32 TXFIFO_EMPTY_MASTER_HOLD: HF_BITS_1;  /* [2]            ro         */
           uint32 TXFIFO_EMPTY_SLAVE_HOLD : HF_BITS_1;  /* [3]            ro         */
           uint32 RXFIFO_FULL_MASTER_HOLD : HF_BITS_1;  /* [4]            ro         */
           uint32 RXFIFO_FULL_SLAVE_HOLD  : HF_BITS_1;  /* [5]            ro         */
           uint32 TXFIFO_IS_NOT_FULL       : HF_BITS_1;  /* [6]            ro         */
           uint32 TXFIFO_IS_EMPTY         : HF_BITS_1;  /* [7]            ro         */
           uint32 RXFIFO_IS_NOT_EMPTY     : HF_BITS_1;  /* [8]            ro         */
           uint32 RXFIFO_IS_FULL           : HF_BITS_1;  /* [9]            ro         */
           uint32 SDA_ERR_RECOVER_STUCK_LOW: HF_BITS_1;  /* [10]           ro         */
           uint32 SLAVE_IS_DISABLED_UNDER_ACT: HF_BITS_1;  /* [11]           ro         */
           uint32 SLAVE_RX_DATA_DISCARD   : HF_BITS_1;  /* [12]           ro         */
           uint32 I2C_IS_ENABLE           : HF_BITS_1;  /* [13]           ro         */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        ro         */
    } I2C_STATUS1;

    /* 0x64*/
    struct {
           uint32 ERR_GEN_CALL_NO_ACK     : HF_BITS_1;  /* [0]            ro         */
           uint32 ERR_GEN_CALL_READ       : HF_BITS_1;  /* [1]            ro         */
           uint32 ERR_START_BYTE_ACK_DET  : HF_BITS_1;  /* [2]            ro         */
           uint32 ERR_SBYTE_NORSTRT       : HF_BITS_1;  /* [3]            ro         */
           uint32 ERR_H_NO_RSTRT          : HF_BITS_1;  /* [4]            ro         */
           uint32 ERR_H_MCODE_ACK_DET     : HF_BITS_1;  /* [5]            ro         */
           uint32 ERR_7BIT_ADDR_NO_ACK    : HF_BITS_1;  /* [6]            ro         */
           uint32 ERR_10BIT_ADDR1_NO_ACK  : HF_BITS_1;  /* [7]            ro         */
           uint32 ERR_10BIT_ADDR2_NO_ACK  : HF_BITS_1;  /* [8]            ro         */
           uint32 ERR_10BIT_READ_NO_RSTRT : HF_BITS_1;  /* [9]            ro         */
           uint32 ERR_DATA_NO_ACK         : HF_BITS_1;  /* [10]           ro         */
           uint32 ERR_MASTER_LOST         : HF_BITS_1;  /* [11]           ro         */
           uint32 ERR_MASTER_DIS          : HF_BITS_1;  /* [12]           ro         */
           uint32 ERR_SLAVE_ARBLOST       : HF_BITS_1;  /* [13]           ro         */
           uint32 ERR_MASTER_ABRT         : HF_BITS_1;  /* [14]           ro         */
           uint32 ERR_SLAVE_READ_REQ      : HF_BITS_1;  /* [15]           ro         */
           uint32 ERR_SLAVE_FLUSH_TXFIFO  : HF_BITS_1;  /* [16]           ro         */
           uint32 ERR_SDA_LOW_TIMEOUT     : HF_BITS_1;  /* [17]           ro         */
           uint32 ERR_TXFIFO_FLUSH_CNT    : HF_BITS_3;  /* [20:18]        ro         */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]        ro         */
    } I2C_ERROR_STATUS;

    /* 0x68*/
    struct {
           uint32 SCL_LOW_TIMEOUT         :HF_BITS_32;  /* [31:0]         r/w        */
    } I2C_SCL_LOW_TIMEOUT;

    /* 0x6c*/
    struct {
           uint32 SDA_LOW_TIMEOUT         :HF_BITS_32;  /* [31:0]         r/w        */
    } I2C_SDA_LOW_TIMEOUT;

    /* 0x70*/
    struct {
           uint32 CLR_ERR                 : HF_BITS_1;  /* [0]            ro         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } I2C_RD_CLR_ERR_STATUS;

    uint8 zReserved0x74[HF_SIZE_4];   /*pad 0x74 - 077*/

    /* 0x78*/
    struct {
           uint32 RSVD_30_0               :HF_BITS_31;  /* [30:0]         ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           w/r        */
    } I2C_LOCK_REG;

    /* 0x7c*/
    struct {
           uint32 SLAVE_ADDR1             :HF_BITS_10;  /* [9:0]          r/w        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        ro         */
    } I2C_SLAVE_ADDR1;

    /* 0x80*/
    struct {
           uint32 SLAVE_ADDR2             :HF_BITS_10;  /* [9:0]          r/w        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        ro         */
    } I2C_SLAVE_ADDR2;

};    /*i2c_reg*/

struct Reg_I2c_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x08*/
    uint32 I2C_CONFIG0;
    /* 0x0c*/
    uint32 I2C_CONFIG1;
    /* 0x10*/
    uint32 I2C_SDA_SETUP_TIMING;
    /* 0x14*/
    uint32 I2C_SDA_HOLD_TIMING;
    /* 0x18*/
    uint32 I2C_DMA_CTRL;
    /* 0x1c*/
    uint32 I2C_INT_ENABLE;
    /* 0x20*/
    uint32 I2C_COMMAND_DATA;
    /* 0x24*/
    uint32 I2C_DEST_ADDR;
    /* 0x28*/
    uint32 I2C_SLAVE_ADDR;
    /* 0x2c*/
    uint32 I2C_STD_SCL_HCNT;
    /* 0x30*/
    uint32 I2C_STD_SCL_LCNT;
    /* 0x34*/
    uint32 I2C_FST_SCL_HCNT;
    /* 0x38*/
    uint32 I2C_FST_SCL_LCNT;
    /* 0x3c*/
    uint32 I2C_HS_SCL_HCNT;
    /* 0x40*/
    uint32 I2C_HS_SCL_LCNT;
    /* 0x44*/
    uint32 I2C_RXFIFO_WATER_MARK;
    /* 0x48*/
    uint32 I2C_TXFIFO_WATER_MARK;
    /* 0x4c*/
    uint32 I2C_TX_FIFO_CNT;
    /* 0x50*/
    uint32 I2C_RX_FIFO_CNT;
    /* 0x54*/
    uint32 I2C_FSTD_SPKCNT;
    /* 0x58*/
    uint32 I2C_HS_SPKCNT;
    /* 0x5c*/
    uint32 I2C_STATUS0;
    /* 0x60*/
    uint32 I2C_STATUS1;
    /* 0x64*/
    uint32 I2C_ERROR_STATUS;
    /* 0x68*/
    uint32 I2C_SCL_LOW_TIMEOUT;
    /* 0x6c*/
    uint32 I2C_SDA_LOW_TIMEOUT;
    /* 0x70*/
    uint32 I2C_RD_CLR_ERR_STATUS;
    uint8 zReserved0x74[HF_SIZE_4];   /*pad 0x74 - 077*/

    /* 0x78*/
    uint32 I2C_LOCK_REG;
    /* 0x7c*/
    uint32 I2C_SLAVE_ADDR1;
    /* 0x80*/
    uint32 I2C_SLAVE_ADDR2;
};    /*i2c_reg*/

typedef volatile struct Reg_I2c_Bf Reg_I2c_BfType;
typedef volatile struct Reg_I2c_W Reg_I2c_WType;

struct Reg_I2s_Bf {
    /* 0x00*/
    struct {
           uint32 I2S_MODULE_EN           : HF_BITS_1;  /* [0]            r/w        */
           uint32 I2S_TX_EN               : HF_BITS_1;  /* [1]            r/w        */
           uint32 I2S_RX_EN               : HF_BITS_1;  /* [2]            r/w        */
           uint32 I2S_TXFIFO_RESET        : HF_BITS_1;  /* [3]            wo         */
           uint32 I2S_RXFIFO_RESET        : HF_BITS_1;  /* [4]            wo         */
           uint32 RSVD_5                  : HF_BITS_1;  /* [5]            ro         */
           uint32 LOOPBACK_TEST_EN        : HF_BITS_1;  /* [6]            r/w        */
           uint32 MODE_SEL                : HF_BITS_1;  /* [7]            r/w        */
           uint32 I2S_OUT_SCLK_INV        : HF_BITS_1;  /* [8]            r/w        */
           uint32 I2S_IN_SCLK_INV         : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        ro         */
    } I2S_CONTROL;

    /* 0x04*/
    struct {
           uint32 I2S_MASTER_EN           : HF_BITS_1;  /* [0]            r/w        */
           uint32 I2S_NUM_BCLK            : HF_BITS_2;  /* [2:1]          r/w        */
           uint32 RSVD_4_3                : HF_BITS_2;  /* [4:3]          ro         */
           uint32 I2S_NUM_BCLK_GATE       : HF_BITS_3;  /* [7:5]          r/w        */
           uint32 MCK_DIV                 : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 TDM_DELAY_1T            : HF_BITS_1;  /* [16]           r/w        */
           uint32 TDM_FSYNC_WIDTH         : HF_BITS_2;  /* [18:17]        r/w        */
           uint32 TDM_CH_NUM              : HF_BITS_2;  /* [20:19]        r/w        */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]        ro         */
    } I2S_MASTER_CFG;

    /* 0x08*/
    struct {
    struct {
           uint32 LEFT_DATA               :HF_BITS_32;  /* [31:0]         r/w        */
    } I2S_CHANNELn_LEFT_DATA;

    /* 0x0c*/
    struct {
           uint32 RIGHT_DATA              :HF_BITS_32;  /* [31:0]         r/w        */
    } I2S_CHANNELn_RIGHT_DATA;

    /* 0x10*/
    struct {
           uint32 TX_EN                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 RX_EN                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 TX_AUDIO_RESOLUTION     : HF_BITS_3;  /* [4:2]          r/w        */
           uint32 RX_AUDIO_RESOLUTION     : HF_BITS_3;  /* [7:5]          r/w        */
           uint32 DMA_EN                  : HF_BITS_1;  /* [8]*/
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } I2S_CHANNELn_CFG;

    /* 0x14*/
    struct {
           uint32 RXFIFO_AVAILABLE_IE     : HF_BITS_1;  /* [0]            r/w        */
           uint32 RXFIFO_ERR_IE           : HF_BITS_1;  /* [1]            w1c        */ 
           uint32 TXFIFO_EMPTY_IE         : HF_BITS_1;  /* [2]            r/w        */                  
           uint32 TXFIFO_ERR_IE           : HF_BITS_1;  /* [3]            w1c        */
           uint32 RXFIFO_DAF              : HF_BITS_1;  /* [4]            ro         */
           uint32 RXFIFO_ERRF             : HF_BITS_1;  /* [5]            w1c        */          
           uint32 TXFIFO_EMPTYF           : HF_BITS_1;  /* [6]            ro         */
           uint32 TXFIFO_ERRF             : HF_BITS_1;  /* [7]            w1c        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         ro         */
    } I2S_CHANNELn_INT_CFG;

    /* (0x18*/
    struct {
           uint32 RXFIFO_FULL_TRIG_LEV    : HF_BITS_3;  /* [2:0]          r/w        */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]            ro         */
           uint32 TXFIFO_EMPTY_TRIG_LEV   : HF_BITS_3;  /* [6:4]          r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 CH_TXFIFO_RESET         : HF_BITS_1;  /* [8]            wo         */
           uint32 CH_RXFIFO_RESET         : HF_BITS_1;  /* [9]            wo         */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        ro         */
    } I2S_CHANNELn_TRIGGER_LEVEL_CFG;
    } I2S_CHANNEL[HF_SIZE_4];

    /* 0x58*/
    struct {
           uint32 CYCLE_TX_DATA           :HF_BITS_32;  /* [31:0]         wo         */
    } I2S_CYCLE_TX_DATA;

    /* 0x5c*/
    struct {
           uint32 CYCLE_TX_RESET          : HF_BITS_1;  /* [0]            wo         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } I2S_CYCLE_TX_RESET;

    /* 0x60*/
    struct {
           uint32 CYCLE_RX_DATA           :HF_BITS_32;  /* [31:0]         ro         */
    } I2S_CYCLE_RX_DATA;

    /* 0x64*/
    struct {
           uint32 CYCLE_RX_RESET          : HF_BITS_1;  /* [0]            wo         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } I2S_CYCLE_RX_RESET;

    uint8 zReserved0x068[HF_SIZE_8];   /*pad 0x068 - 06F*/

    /* 0x70*/
    struct {
           uint32 RX_CHANNEL_RESOLUTION   : HF_BITS_3;  /* [2:0]          r/w        */
           uint32 TX_CHANNEL_RESOLUTION   : HF_BITS_3;  /* [5:3]          r/w        */
           uint32 TDM_DMA_EN              : HF_BITS_1;  /* [6]            r/w        */
           uint32 TDM_IE                  : HF_BITS_1;  /* [7]            r/w        */
           uint32 TDM_TXFIFO_EMPTYF       : HF_BITS_1;  /* [8]            ro         */
           uint32 TDM_RXFIFO_DAF          : HF_BITS_1;  /* [9]            ro         */
           uint32 TDM_TXFIFO_ERRF         : HF_BITS_1;  /* [10]           w1c        */
           uint32 TDM_RXFIFO_ERRF         : HF_BITS_1;  /* [11]           w1c        */
           uint32 TDM_TXFIFO_ERR_IE       : HF_BITS_1;  /* [12]           r/w        */
           uint32 TDM_RXFIFO_ERR_IE       : HF_BITS_1;  /* [13]           r/w        */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        ro         */
    } I2S_TDM_CONFIG;

    /* 0x74*/
    struct {
           uint32 TDM_CH_DATA             :HF_BITS_32;  /* [31:0]         r/w        */
    } I2S_TDM_DATA_CH[HF_SIZE_8];

    uint8 zReserved0x094[HF_SIZE_4];   /*pad 0x094 - 097*/

    /* 0x98*/
    struct {
           uint32 RSVD_30_0               :HF_BITS_31;  /* [30:0]         ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           w/r        */
    } I2S_LOCK_REG;

};    /*i2s_reg*/

struct Reg_I2s_W {
    /* 0x00*/
    uint32 I2S_CONTROL;
    /* 0x04*/
    uint32 I2S_MASTER_CFG;
    /* 0x08*/
    struct {
    uint32 I2S_CHANNELn_LEFT_DATA;
    /* 0x0c*/
    uint32 I2S_CHANNELn_RIGHT_DATA;
    /* 0x10*/
    uint32 I2S_CHANNELn_CFG;
    /* 0x14*/
    uint32 I2S_CHANNELn_INT_CFG;
    /* 0x18*/
    uint32 I2S_CHANNELn_TRIGGER_LEVEL_CFG;
    } I2S_CHANNEL[HF_SIZE_4];
    /* 0x58*/
    uint32 I2S_CYCLE_TX_DATA;
    /* 0x5c*/
    uint32 I2S_CYCLE_TX_RESET;
    /* 0x60*/
    uint32 I2S_CYCLE_RX_DATA;
    /* 0x64*/
    uint32 I2S_CYCLE_RX_RESET;
    uint8 zReserved0x068[HF_SIZE_8];   /*pad 0x068 - 06F*/

    /* 0x70*/
    uint32 I2S_TDM_CONFIG;
    /* 0x74*/
    uint32 I2S_TDM_DATA_CH[HF_SIZE_8];
    uint8 zReserved0x094[HF_SIZE_4];   /*pad 0x094 - 097*/

    /* 0x98*/
    uint32 I2S_LOCK_REG;
};    /*i2s_reg*/

typedef volatile struct Reg_I2s_Bf Reg_I2s_BfType;
typedef volatile struct Reg_I2s_W Reg_I2s_WType;

struct Reg_Kmu_Bf {
    /* 0x00*/
    struct {
           uint32 START                   : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } KMU_START;

    /* 0x04*/
    struct {
           uint32 OP_MODE                 : HF_BITS_4;  /* [3:0]          RW         */
           uint32 RSVD_7_4                : HF_BITS_4;  /* [7:4]          RO         */
           uint32 INIT_ERASE_EN           : HF_BITS_1;  /* [8]            RW         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         RO         */
    } KMU_GLB_CTRL;

    /* 0x08*/
    struct {
           uint32 USR_KEY_ID              : HF_BITS_4;  /* [3:0]          RW         */
           uint32 USR_KEY_BANK            : HF_BITS_3;  /* [6:4]          RW         */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]         RO         */
    } KMU_SHE_CTRL;

    /* 0x0c*/
    struct {
           uint32 KEY_ID                  : HF_BITS_5;  /* [4:0]          RW         */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          RO         */
           uint32 KEY_TYPE                : HF_BITS_3;  /* [10:8]         RW         */
           uint32 RSVD_31_11              :HF_BITS_21;  /* [31:11]        RO         */
    } KMU_ZHX_CTRL;

    /* 0x10*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M1_0;

    /* 0x14*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M1_1;

    /* 0x18*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M1_2;

    /* 0x1c*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M1_3;

    /* 0x20*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         HRW        */
    } KMU_M2_0;

    /* 0x24*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_1;

    /* 0x28*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_2;

    /* 0x2c*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_3;

    /* 0x30*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_4;

    /* 0x34*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_5;

    /* 0x38*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_6;

    /* 0x3c*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M2_7;

    /* 0x40*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M3_0;

    /* 0x44*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M3_1;

    /* 0x48*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M3_2;

    /* 0x4c*/
    struct {
           uint32 DATA                    :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_M3_3;

    /* 0x50*/
    struct {
           uint32 DONE_INTR_ENABLE        : HF_BITS_1;  /* [0]            RW         */
           uint32 ECC_ERR_INTR_ENABLE     : HF_BITS_1;  /* [1]            RW         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         RO         */
    } KMU_INTERRUPT_ENABLE;

    /* 0x54*/
    struct {
           uint32 DONE                    : HF_BITS_1;  /* [0]            RO         */
           uint32 ECC_ERROR               : HF_BITS_1;  /* [1]            RO         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         RO         */
    } KMU_INTERRUPT_STATUS;

    uint8 zReserved0x58[HF_SIZE_4];   /*pad 0x58 - 5B*/

    /* 0x5c*/
    struct {
           uint32 DONE_INTR_CLEAR         : HF_BITS_1;  /* [0]            WO         */
           uint32 ECC_ERR_CLEAR           : HF_BITS_1;  /* [1]            WO         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         RO         */
    } KMU_INTERRUPT_CLEAR;

    /* 0x60*/
    struct {
           uint32 IV_ADDR                 :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_ZHX_KEY_IV_ADDR;

    /* 0x64*/
    struct {
           uint32 AAD_ADDR                :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_ZHX_KEY_AAD_ADDR;

    /* 0x68*/
    struct {
           uint32 LENX_ADDR               :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_ZHX_KEY_LENX_ADDR;

    /* 0x6c*/
    struct {
           uint32 NEWK_ADDR               :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_ZHX_NEW_KEY_ADDR;

    /* 0x70*/
    struct {
           uint32 MAC_ADDR                :HF_BITS_32;  /* [31:0]         RW         */
    } KMU_ZHX_KEY_MAC_ADDR;

    /* 0x74*/
    struct {
           uint32 HMAC_LEN                :HF_BITS_10;  /* [9:0]          RW         */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        RO         */
    } KMU_ZHX_KEY_MAC_LEN;

    /* 0x78*/
    struct {
           uint32 BUSY                    : HF_BITS_1;  /* [0]            RO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } KMU_BUSY_STATUS;

    /* 0x7c*/
    struct {
           uint32 MAC_MATCH               : HF_BITS_1;  /* [0]            RO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } KMU_MAC_CHECK_STATUS;

    /* 0x80*/
    struct {
           uint32 SHE_SC0_ERR             : HF_BITS_1;  /* [0]            RO         */
           uint32 SHE_SC1_ERR             : HF_BITS_1;  /* [1]            RO         */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          RO         */
           uint32 ZHX_SC0_ERR             : HF_BITS_1;  /* [4]            RO         */
           uint32 ZHX_SC1_ERR             : HF_BITS_1;  /* [5]            RO         */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          RO         */
           uint32 SHE_SC0_EMPTY           : HF_BITS_1;  /* [8]            RO         */
           uint32 SHE_SC1_EMPTY           : HF_BITS_1;  /* [9]            RO         */
           uint32 RSVD_11_10              : HF_BITS_2;  /* [11:10]        RO         */
           uint32 ZHX_SC0_EMPTY           : HF_BITS_1;  /* [12]           RO         */
           uint32 ZHX_SC1_EMPTY           : HF_BITS_1;  /* [13]           RO         */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        RO         */
    } KMU_SECTOR_STATUS;

    /* 0x84*/
    struct {
           uint32 FLASH_PROGRAM_ERR       : HF_BITS_1;  /* [0]            RO         */
           uint32 FLASH_ERASE_ERR         : HF_BITS_1;  /* [1]            RO         */
           uint32 AHB_READ_ERR            : HF_BITS_1;  /* [2]            RO         */
           uint32 CONFIG_ERR              : HF_BITS_1;  /* [3]            RO         */
           uint32 KEY_WRITE_PROTECTION_ERR: HF_BITS_1;  /* [4]            RO         */
           uint32 KEY_UPDATE_ERR          : HF_BITS_1;  /* [5]            RO         */
           uint32 KEY_EMPTY_ERR           : HF_BITS_1;  /* [6]            RO         */
           uint32 KEY_INVALID_ERR         : HF_BITS_1;  /* [7]            RO         */
           uint32 KEY_ACC_ERR             : HF_BITS_1;  /* [8]            RO         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         RO         */
    } KMU_ERROR_STATUS;

    /* 0x88*/
    struct {
           uint32 ADDR                    :HF_BITS_32;  /* [31:0]         RO         */
    } KMU_FLASH_OP_ADDR;

    /* 0x8c*/
    struct {
           uint32 ADDR                    :HF_BITS_32;  /* [31:0]         RO         */
    } KMU_AHB_RD_ERR_ADDR;

};    /*kmu_reg*/

struct Reg_Kmu_W {
    /* 0x00*/
    uint32 KMU_START;
    /* 0x04*/
    uint32 KMU_GLB_CTRL;
    /* 0x08*/
    uint32 KMU_SHE_CTRL;
    /* 0x0c*/
    uint32 KMU_ZHX_CTRL;
    /* 0x10*/
    uint32 KMU_M1_0;
    /* 0x14*/
    uint32 KMU_M1_1;
    /* 0x18*/
    uint32 KMU_M1_2;
    /* 0x1c*/
    uint32 KMU_M1_3;
    /* 0x20*/
    uint32 KMU_M2_0;
    /* 0x24*/
    uint32 KMU_M2_1;
    /* 0x28*/
    uint32 KMU_M2_2;
    /* 0x2c*/
    uint32 KMU_M2_3;
    /* 0x30*/
    uint32 KMU_M2_4;
    /* 0x34*/
    uint32 KMU_M2_5;
    /* 0x38*/
    uint32 KMU_M2_6;
    /* 0x3c*/
    uint32 KMU_M2_7;
    /* 0x40*/
    uint32 KMU_M3_0;
    /* 0x44*/
    uint32 KMU_M3_1;
    /* 0x48*/
    uint32 KMU_M3_2;
    /* 0x4c*/
    uint32 KMU_M3_3;
    /* 0x50*/
    uint32 KMU_INTERRUPT_ENABLE;
    /* 0x54*/
    uint32 KMU_INTERRUPT_STATUS;
    uint8 zReserved0x58[HF_SIZE_4];   /*pad 0x58 - 5B*/

    /* 0x5c*/
    uint32 KMU_INTERRUPT_CLEAR;
    /* 0x60*/
    uint32 KMU_ZHX_KEY_IV_ADDR;
    /* 0x64*/
    uint32 KMU_ZHX_KEY_AAD_ADDR;
    /* 0x68*/
    uint32 KMU_ZHX_KEY_LENX_ADDR;
    /* 0x6c*/
    uint32 KMU_ZHX_NEW_KEY_ADDR;
    /* 0x70*/
    uint32 KMU_ZHX_KEY_MAC_ADDR;
    /* 0x74*/
    uint32 KMU_ZHX_KEY_MAC_LEN;
    /* 0x78*/
    uint32 KMU_BUSY_STATUS;
    /* 0x7c*/
    uint32 KMU_MAC_CHECK_STATUS;
    /* 0x80*/
    uint32 KMU_SECTOR_STATUS;
    /* 0x84*/
    uint32 KMU_ERROR_STATUS;
    /* 0x88*/
    uint32 KMU_FLASH_OP_ADDR;
    /* 0x8c*/
    uint32 KMU_AHB_RD_ERR_ADDR;
};    /*kmu_reg*/

typedef volatile struct Reg_Kmu_Bf Reg_Kmu_BfType;
typedef volatile struct Reg_Kmu_W Reg_Kmu_WType;

struct Reg_Mcpwm_Bf {
    /* 0x00*/
    struct {
           uint32 CKSRC                   : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 PSDIV                   : HF_BITS_3;  /* [4:2]          r/w        */
           uint32 DBGM                    : HF_BITS_2;  /* [6:5]          r/w        */
           uint32 PS_EN                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 GTBIN_EN                : HF_BITS_1;  /* [8]            r/w        */
           uint32 GTBOUT_EN               : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]                   */
    } MCPWM_TIMEBASE;

    /* 0x04*/
    struct {
           uint32 CNT                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } MCPWM_CNT[HF_SIZE_4];

    /* 0x14*/
    struct {
           uint32 MOD                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } MCPWM_MOD[HF_SIZE_4];

    /* 0x24*/
    struct {
           uint32 DTVAL                   :HF_BITS_12;  /* [11:0]         r/w        */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]                   */
    } MCPWM_DTVAL[HF_SIZE_4];

    /* 0x34*/
    struct {
           uint32 CHOE0                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 CHOE1                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 CHOE2                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 CHOE3                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 CHOE4                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 CHOE5                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 CHOE6                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 CHOE7                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 CNTM0                   : HF_BITS_1;  /* [8]            r/w        */
           uint32 CNTM1                   : HF_BITS_1;  /* [9]            r/w        */
           uint32 CNTM2                   : HF_BITS_1;  /* [10]           r/w        */
           uint32 CNTM3                   : HF_BITS_1;  /* [11]           r/w        */
           uint32 CNTEN0                  : HF_BITS_1;  /* [12]           r/w        */
           uint32 CNTEN1                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 CNTEN2                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 CNTEN3                  : HF_BITS_1;  /* [15]           r/w        */
           uint32 RLDIE0                  : HF_BITS_1;  /* [16]           r/w        */
           uint32 RLDIE1                  : HF_BITS_1;  /* [17]           r/w        */
           uint32 RLDIE2                  : HF_BITS_1;  /* [18]           r/w        */
           uint32 RLDIE3                  : HF_BITS_1;  /* [19]           r/w        */
           uint32 TOIE0                   : HF_BITS_1;  /* [20]           r/w        */
           uint32 TOIE1                   : HF_BITS_1;  /* [21]           r/w        */
           uint32 TOIE2                   : HF_BITS_1;  /* [22]           r/w        */
           uint32 TOIE3                   : HF_BITS_1;  /* [23]           r/w        */
           uint32 RSVD_29_24              : HF_BITS_6;  /* [29:24]                   */
           uint32 WPEN                    : HF_BITS_1;  /* [30]           r/w        */
           uint32 GLBCNTEN                : HF_BITS_1;  /* [31]           r/w        */
    } MCPWM_GLBCR;

    /* 0x38*/
    struct {
           uint32 CH0F                    : HF_BITS_1;  /* [0]            w0c        */
           uint32 CH1F                    : HF_BITS_1;  /* [1]            w0c        */
           uint32 CH2F                    : HF_BITS_1;  /* [2]            w0c        */
           uint32 CH3F                    : HF_BITS_1;  /* [3]            w0c        */
           uint32 CH4F                    : HF_BITS_1;  /* [4]            w0c        */
           uint32 CH5F                    : HF_BITS_1;  /* [5]            w0c        */
           uint32 CH6F                    : HF_BITS_1;  /* [6]            w0c        */
           uint32 CH7F                    : HF_BITS_1;  /* [7]            w0c        */
           uint32 RLDF0                   : HF_BITS_1;  /* [8]            w0c        */
           uint32 RLDF1                   : HF_BITS_1;  /* [9]            w0c        */
           uint32 RLDF2                   : HF_BITS_1;  /* [10]           w0c        */
           uint32 RLDF3                   : HF_BITS_1;  /* [11]           w0c        */
           uint32 TOF0                    : HF_BITS_1;  /* [12]           w0c        */
           uint32 TOF1                    : HF_BITS_1;  /* [13]           w0c        */
           uint32 TOF2                    : HF_BITS_1;  /* [14]           w0c        */
           uint32 TOF3                    : HF_BITS_1;  /* [15]           w0c        */
           uint32 WPDIS                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]                   */
    } MCPWM_GLBSR;

    /* 0x3C*/
    struct {
           uint32 CPP                     : HF_BITS_1;  /* [0]            r/w        */
           uint32 CV_MODE                 : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]                     */
           uint32 CHIE                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 CHF                     : HF_BITS_1;  /* [5]            w0c        */
           uint32 DMA                     : HF_BITS_1;  /* [6]            r/w        */
           uint32 CHOS                    : HF_BITS_1;  /* [7]            r/o        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } MCPWM_CFG[HF_SIZE_8];

    /* 0x5C*/
    struct {
           uint32 CV                      :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } MCPWM_CV[HF_SIZE_8];

    /* 0x7C*/
    struct {
           uint32 POL0                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 POL1                    : HF_BITS_1;  /* [1]            r/w        */
           uint32 POL2                    : HF_BITS_1;  /* [2]            r/w        */
           uint32 POL3                    : HF_BITS_1;  /* [3]            r/w        */
           uint32 POL4                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 POL5                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 POL6                    : HF_BITS_1;  /* [6]            r/w        */
           uint32 POL7                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 OFFVAL0                 : HF_BITS_1;  /* [8]            r/w        */
           uint32 OFFVAL1                 : HF_BITS_1;  /* [9]            r/w        */
           uint32 OFFVAL2                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 OFFVAL3                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 OFFVAL4                 : HF_BITS_1;  /* [12]           r/w        */
           uint32 OFFVAL5                 : HF_BITS_1;  /* [13]           r/w        */
           uint32 OFFVAL6                 : HF_BITS_1;  /* [14]           r/w        */
           uint32 OFFVAL7                 : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } MCPWM_OUTCR;

    /* 0x80*/
    struct {
           uint32 TRIGE0                  : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 TRIGE1                  : HF_BITS_2;  /* [3:2]          r/w        */
           uint32 TRIGE2                  : HF_BITS_2;  /* [5:4]          r/w        */
           uint32 TRIGE3                  : HF_BITS_2;  /* [7:6]          r/w        */
           uint32 TRIGE4                  : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 TRIGE5                  : HF_BITS_2;  /* [11:10]        r/w        */
           uint32 TRIGE6                  : HF_BITS_2;  /* [13:12]        r/w        */
           uint32 TRIGE7                  : HF_BITS_2;  /* [15:14]        r/w        */
           uint32 INITRIGE                : HF_BITS_1;  /* [16]           r/w        */
           uint32 ENDTRIGE                : HF_BITS_1;  /* [17]           r/w        */
           uint32 TRIGF                   : HF_BITS_1;  /* [18]           w0c        */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]                   */
    } MCPWM_OUTTRIG;

    /* 0x84*/
    struct {
           uint32 CH0OC                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 CH1OC                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 CH2OC                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 CH3OC                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 CH4OC                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 CH5OC                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 CH6OC                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 CH7OC                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 CH0OCV                  : HF_BITS_1;  /* [8]            r/w        */
           uint32 CH1OCV                  : HF_BITS_1;  /* [9]            r/w        */
           uint32 CH2OCV                  : HF_BITS_1;  /* [10]           r/w        */
           uint32 CH3OCV                  : HF_BITS_1;  /* [11]           r/w        */
           uint32 CH4OCV                  : HF_BITS_1;  /* [12]           r/w        */
           uint32 CH5OCV                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 CH6OCV                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 CH7OCV                  : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } MCPWM_OUTSWCR;

    /* 0x88*/
    struct {
           uint32 FCTLEN0                 : HF_BITS_1;  /* [0]            r/w        */
           uint32 DTEN0                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 SYNCEN0                 : HF_BITS_1;  /* [2]            r/w        */
           uint32 ASYMEN0                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 CVSEL0                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 PEC0                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 COMB0                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]                       */
           uint32 FCTLEN1                 : HF_BITS_1;  /* [8]            r/w        */
           uint32 DTEN1                   : HF_BITS_1;  /* [9]            r/w        */
           uint32 SYNCEN1                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 ASYMEN1                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 CVSEL1                  : HF_BITS_1;  /* [12]           r/w        */
           uint32 PEC1                    : HF_BITS_1;  /* [13]           r/w        */
           uint32 COMB1                   : HF_BITS_1;  /* [14]           r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]                      */
           uint32 FCTLEN2                 : HF_BITS_1;  /* [16]           r/w        */
           uint32 DTEN2                   : HF_BITS_1;  /* [17]           r/w        */
           uint32 SYNCEN2                 : HF_BITS_1;  /* [18]           r/w        */
           uint32 ASYMEN2                 : HF_BITS_1;  /* [19]           r/w        */
           uint32 CVSEL2                  : HF_BITS_1;  /* [20]           r/w        */
           uint32 PEC2                    : HF_BITS_1;  /* [21]           r/w        */
           uint32 COMB2                   : HF_BITS_1;  /* [22]           r/w        */
           uint32 RSVD_23                 : HF_BITS_1;  /* [23]                      */
           uint32 FCTLEN3                 : HF_BITS_1;  /* [24]           r/w        */
           uint32 DTEN3                   : HF_BITS_1;  /* [25]           r/w        */
           uint32 SYNCEN3                 : HF_BITS_1;  /* [26]           r/w        */
           uint32 ASYMEN3                 : HF_BITS_1;  /* [27]           r/w        */
           uint32 CVSEL3                  : HF_BITS_1;  /* [28]           r/w        */
           uint32 PEC3                    : HF_BITS_1;  /* [29]           r/w        */
           uint32 COMB3                   : HF_BITS_1;  /* [30]           r/w        */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]                      */
    } MCPWM_PCR;

    /* 0x8C*/
    struct {
           uint32 FIFEN0                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 FIFEN1                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 FIFEN2                  : HF_BITS_1;  /* [2]            r/w        */
           uint32 FIFEN3                  : HF_BITS_1;  /* [3]            r/w        */
           uint32 FLTEN0                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 FLTEN1                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 FLTEN2                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 FLTEN3                  : HF_BITS_1;  /* [7]            r/w        */
           uint32 FLTPOL0                 : HF_BITS_1;  /* [8]            r/w        */
           uint32 FLTPOL1                 : HF_BITS_1;  /* [9]            r/w        */
           uint32 FLTPOL2                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 FLTPOL3                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 FLTIE                   : HF_BITS_1;  /* [12]           r/w        */
           uint32 FLTCM                   : HF_BITS_1;  /* [13]           r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 FIFVAL                  : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 FSTATE                  : HF_BITS_1;  /* [20]           r/w        */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]                   */
    } MCPWM_FLTCR;

    /* 0x90*/
    struct {
           uint32 FAULTF0                 : HF_BITS_1;  /* [0]            w0c        */
           uint32 FAULTF1                 : HF_BITS_1;  /* [1]            w0c        */
           uint32 FAULTF2                 : HF_BITS_1;  /* [2]            w0c        */
           uint32 FAULTF3                 : HF_BITS_1;  /* [3]            w0c        */
           uint32 FAULTFA                 : HF_BITS_1;  /* [4]            w0c        */
           uint32 FAULTFB                 : HF_BITS_1;  /* [5]            w0c        */
           uint32 FAULTINA                : HF_BITS_1;  /* [6]            r/o        */
           uint32 FAULTINB                : HF_BITS_1;  /* [7]            r/o        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } MCPWM_FLTSR;

    /* 0x94*/
    struct {
           uint32 FLTASS0                 : HF_BITS_1;  /* [0]            r/w        */
           uint32 FLTASS1                 : HF_BITS_1;  /* [1]            r/w        */
           uint32 FLTASS2                 : HF_BITS_1;  /* [2]            r/w        */
           uint32 FLTASS3                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 FLTASS4                 : HF_BITS_1;  /* [4]            r/w        */
           uint32 FLTASS5                 : HF_BITS_1;  /* [5]            r/w        */
           uint32 FLTASS6                 : HF_BITS_1;  /* [6]            r/w        */
           uint32 FLTASS7                 : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } MCPWM_FLTASS;

    /* 0x98*/
    struct {
           uint32 FLTBSS0                 : HF_BITS_1;  /* [0]            r/w        */
           uint32 FLTBSS1                 : HF_BITS_1;  /* [1]            r/w        */
           uint32 FLTBSS2                 : HF_BITS_1;  /* [2]            r/w        */
           uint32 FLTBSS3                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 FLTBSS4                 : HF_BITS_1;  /* [4]            r/w        */
           uint32 FLTBSS5                 : HF_BITS_1;  /* [5]            r/w        */
           uint32 FLTBSS6                 : HF_BITS_1;  /* [6]            r/w        */
           uint32 FLTBSS7                 : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } MCPWM_FLTBSS;

    /* 0x9C*/
    struct {
           uint32 SWTRIG                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 SYNCOSWC                : HF_BITS_1;  /* [1]            r/w        */
           uint32 SWWRBUF                 : HF_BITS_1;  /* [2]            r/w        */
           uint32 SWRSTCNT                : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]                    */
    } MCPWM_SYNC;

    /* 0xA0*/
    struct {
           uint32 CPWMFCR0                : HF_BITS_1;  /* [0]            r/w        */
           uint32 CPWMFCR1                : HF_BITS_1;  /* [1]            r/w        */
           uint32 CPWMFCR2                : HF_BITS_1;  /* [2]            r/w        */
           uint32 CPWMFCR3                : HF_BITS_1;  /* [3]            r/w        */
           uint32 CPWMHCR0                : HF_BITS_1;  /* [4]            r/w        */
           uint32 CPWMHCR1                : HF_BITS_1;  /* [5]            r/w        */
           uint32 CPWMHCR2                : HF_BITS_1;  /* [6]            r/w        */
           uint32 CPWMHCR3                : HF_BITS_1;  /* [7]            r/w        */
           uint32 LOADEN0                 : HF_BITS_1;  /* [8]            r/w        */
           uint32 LOADEN1                 : HF_BITS_1;  /* [9]            r/w        */
           uint32 LOADEN2                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 LOADEN3                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 LOADMODE                : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_31_13              :HF_BITS_19;  /* [31:13]                   */
    } MCPWM_RELOAD;

    /* 0xA4*/
    struct {
           uint32 LDFREQ0                 : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]                     */
           uint32 LDFREQ1                 : HF_BITS_5;  /* [12:8]         r/w        */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]                   */
           uint32 LDFREQ2                 : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 RSVD_23_21              : HF_BITS_3;  /* [23:21]                   */
           uint32 LDFREQ3                 : HF_BITS_5;  /* [28:24]        r/w        */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]                   */
    } MCPWM_LDFREQ;

    uint8 zReserved0x0A8[HF_SIZE_88];   /*pad 0x0A8 - 0FF*/

    /* 0x100*/
    struct {
           uint32 MOD_DITHER              : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_31_5               :HF_BITS_27;  /* [31:5]                    */
    } MCPWM_MOD_DITHER[HF_SIZE_4];

    /* 0x110*/
    struct {
           uint32 CV_DITHER               : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_31_5               :HF_BITS_27;  /* [31:5]                    */
    } MCPWM_CV_DITHER[HF_SIZE_8];

};    /*mcpwm_reg*/

struct Reg_Mcpwm_W {
    /* 0x00*/
    uint32 MCPWM_TIMEBASE;
    /* 0x04*/
    uint32 MCPWM_CNT[HF_SIZE_4];
    /* 0x14*/
    uint32 MCPWM_MOD[HF_SIZE_4];
    /* 0x24*/
    uint32 MCPWM_DTVAL[HF_SIZE_4];
    /* 0x34*/
    uint32 MCPWM_GLBCR;
    /* 0x38*/
    uint32 MCPWM_GLBSR;
    /* 0x3C*/
    uint32 MCPWM_CFG[HF_SIZE_8];
    /* 0x5C*/
    uint32 MCPWM_CV[HF_SIZE_8];
    /* 0x7C*/
    uint32 MCPWM_OUTCR;
    /* 0x80*/
    uint32 MCPWM_OUTTRIG;
    /* 0x84*/
    uint32 MCPWM_OUTSWCR;
    /* 0x88*/
    uint32 MCPWM_PCR;
    /* 0x8C*/
    uint32 MCPWM_FLTCR;
    /* 0x90*/
    uint32 MCPWM_FLTSR;
    /* 0x94*/
    uint32 MCPWM_FLTASS;
    /* 0x98*/
    uint32 MCPWM_FLTBSS;
    /* 0x9C*/
    uint32 MCPWM_SYNC;
    /* 0xA0*/
    uint32 MCPWM_RELOAD;
    /* 0xA4*/
    uint32 MCPWM_LDFREQ;
    uint8 zReserved0x0A8[HF_SIZE_88];   /*pad 0x0A8 - 0FF*/

    /* 0x100*/
    uint32 MCPWM_MOD_DITHER[HF_SIZE_4];
    /* 0x110*/
    uint32 MCPWM_CV_DITHER[HF_SIZE_8];
};    /*mcpwm_reg*/

typedef volatile struct Reg_Mcpwm_Bf Reg_Mcpwm_BfType;
typedef volatile struct Reg_Mcpwm_W Reg_Mcpwm_WType;

struct Reg_Parcc_Bf {
    /* 0x0*/
    struct {
           uint32 PCKMD                   : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 CLKMUX                  : HF_BITS_3;  /* [6:4]          r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            r          */
           uint32 CLKDIV                  : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_15_12              : HF_BITS_4;  /* [15:12]        r          */
           uint32 PWLK                    : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_19_17              : HF_BITS_3;  /* [19:17]        r          */
           uint32 PSUPVACEN               : HF_BITS_1;  /* [20]           r/w        */
           uint32 PRSTB                   : HF_BITS_1;  /* [21]           r/w        */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]        r          */
           uint32 PPR                     : HF_BITS_1;  /* [24]           r/w        */
           uint32 PCLKMUXPR               : HF_BITS_1;  /* [25]           r          */
           uint32 PCLKDIVPR               : HF_BITS_1;  /* [26]           r          */
           uint32 PSUPVACPR               : HF_BITS_1;  /* [27]           r          */
           uint32 RSVD_30_28              : HF_BITS_3;  /* [30:28]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } PARCC_x[HF_SIZE_65];

};    /*parcc_reg*/

struct Reg_Parcc_W {
    /* 0x0*/
    uint32 PARCC_x[HF_SIZE_65];
};    /*parcc_reg*/

typedef volatile struct Reg_Parcc_Bf Reg_Parcc_BfType;
typedef volatile struct Reg_Parcc_W Reg_Parcc_WType;

struct Reg_Pflash_Bf {
    /* 0x0*/
    struct {
           uint32 FAIL                    : HF_BITS_1;  /* [0]            r          */
           uint32 ABSERR                  : HF_BITS_1;  /* [1]            r          */
           uint32 CMDABT                  : HF_BITS_1;  /* [2]            r/w1c      */
           uint32 ACT_BANK                : HF_BITS_1;  /* [3]            r          */
           uint32 RSVD_4                  : HF_BITS_1;  /* [4]            r          */
           uint32 ACCERR                  : HF_BITS_1;  /* [5]            r/w1c      */
           uint32 PREABT                  : HF_BITS_1;  /* [6]            r/w1c      */
           uint32 CCIF                    : HF_BITS_1;  /* [7]            r/w1c      */
           uint32 RSVD_10_8               : HF_BITS_3;  /* [10:8]         r          */
           uint32 CMDWRF                  : HF_BITS_1;  /* [11]           r          */
           uint32 RSVD_15_12              : HF_BITS_4;  /* [15:12]        r          */
           uint32 DFDIF                   : HF_BITS_1;  /* [16]           r/w1c      */
           uint32 SFDIF                   : HF_BITS_1;  /* [17]           r/w1c      */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        r          */
    } PFLASH_FSTAT;

    /* 0x4*/
    struct {
           uint32 RSVD_0                  : HF_BITS_1;  /* [0]            r          */
           uint32 DATA_BUFF_CLR_EN        : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_6_2                : HF_BITS_5;  /* [6:2]          r          */
           uint32 CCIE                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 DBG_ERS_FLG             : HF_BITS_1;  /* [8]            r          */
           uint32 RSVD_15_9               : HF_BITS_7;  /* [15:9]         r          */
           uint32 DFDIE                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 SFDIE                   : HF_BITS_1;  /* [17]           r/w        */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]        r          */
    } PFLASH_FCNFG;

    /* 0x8*/
    struct {
           uint32 RWSC                    : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_15_4               :HF_BITS_12;  /* [15:4]         r          */
           uint32 FECCF                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_23_17              : HF_BITS_7;  /* [23:17]        r          */
           uint32 ABTREQ                  : HF_BITS_1;  /* [24]           r/w        */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        r          */
    } PFLASH_FCTRL;

    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    struct {
           uint32 CMDCODE                 : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         r          */
    } PFLASH_FCMD;

    uint8 zReserved0x14[HF_SIZE_4];   /*pad 0x14 - 17*/

    /* 0x18*/
    struct {
           uint32 CMDADDR                 :HF_BITS_32;  /* [31:0]         r/w        */
    } PFLASH_FADDR;

    /* 0x1C*/
    struct {
           uint32 CMDADDRE                :HF_BITS_32;  /* [31:0]         r/w        */
    } PFLASH_FADDR_END;

    /* 0x20*/
    struct {
           uint32 CMDDATA0                :HF_BITS_32;  /* [31:0]         r/w        */
    } PFLASH_FDATA0;

    /* 0x24*/
    struct {
           uint32 CMDDATA1                :HF_BITS_32;  /* [31:0]         r/w        */
    } PFLASH_FDATA1;

    /* 0x28*/
    struct {
           uint32 CMDDATA2                :HF_BITS_32;  /* [31:0]         r/w        */
    } PFLASH_FDATA2;

    /* 0x2C*/
    struct {
           uint32 CMDDATA3                :HF_BITS_32;  /* [31:0]         r/w        */
    } PFLASH_FDATA3;

    /* 0x30*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_STRT           :HF_BITS_28;  /* [31:4]         r/w        */
    } PFLASH_BED_ADDR_STRT_RG0;

    /* 0x34*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_END            :HF_BITS_28;  /* [31:4]         r/w        */
    } PFLASH_BED_ADDR_END_RG0;

    /* 0x38*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_STRT           :HF_BITS_28;  /* [31:4]         r/w        */
    } PFLASH_BED_ADDR_STRT_RG1;

    /* 0x3C*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 BED_ADDR_END            :HF_BITS_28;  /* [31:4]         r/w        */
    } PFLASH_BED_ADDR_END_RG1;

    /* 0x40*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          r          */
           uint32 ECC_IN_ADDR             :HF_BITS_28;  /* [31:4]         r/w        */
    } PFLASH_ECC_IN_ADDR;

    /* 0x44*/
    struct {
           uint32 ECC_9BIT                : HF_BITS_9;  /* [8:0]          r/w        */
           uint32 ECC_IN_EN               : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_30_10              :HF_BITS_21;  /* [30:10]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } PFLASH_ECC_IN_CTRL;

    /* 0x48*/
    struct {
           uint32 MBE_FLAG                : HF_BITS_1;  /* [0]            r/w1c      */
           uint32 MBE_OVERRUN             : HF_BITS_1;  /* [1]            r/o        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 MBE_ADDR                :HF_BITS_28;  /* [31:4]         r/o        */
    } PFLASH_MBE_STATE;

    /* 0x4C*/
    struct {
           uint32 SBE_FLAG                : HF_BITS_1;  /* [0]            r/w1c      */
           uint32 SBE_OVERRUN             : HF_BITS_1;  /* [1]            r/o        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 SBE_ADDR                :HF_BITS_28;  /* [31:4]         r/o        */
    } PFLASH_SBE_STATE;

};    /*pflash_reg*/

struct Reg_Pflash_W {
    /* 0x0*/
    uint32 PFLASH_FSTAT;
    /* 0x4*/
    uint32 PFLASH_FCNFG;
    /* 0x8*/
    uint32 PFLASH_FCTRL;
    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    uint32 PFLASH_FCMD;
    uint8 zReserved0x14[HF_SIZE_4];   /*pad 0x14 - 17*/

    /* 0x18*/
    uint32 PFLASH_FADDR;
    /* 0x1C*/
    uint32 PFLASH_FADDR_END;
    /* 0x20*/
    uint32 PFLASH_FDATA0;
    /* 0x24*/
    uint32 PFLASH_FDATA1;
    /* 0x28*/
    uint32 PFLASH_FDATA2;
    /* 0x2C*/
    uint32 PFLASH_FDATA3;
    /* 0x30*/
    uint32 PFLASH_BED_ADDR_STRT_RG0;
    /* 0x34*/
    uint32 PFLASH_BED_ADDR_END_RG0;
    /* 0x38*/
    uint32 PFLASH_BED_ADDR_STRT_RG1;
    /* 0x3C*/
    uint32 PFLASH_BED_ADDR_END_RG1;
    /* 0x40*/
    uint32 PFLASH_ECC_IN_ADDR;
    /* 0x44*/
    uint32 PFLASH_ECC_IN_CTRL;
    /* 0x48*/
    uint32 PFLASH_MBE_STATE;
    /* 0x4C*/
    uint32 PFLASH_SBE_STATE;
};    /*pflash_reg*/

typedef volatile struct Reg_Pflash_Bf Reg_Pflash_BfType;
typedef volatile struct Reg_Pflash_W Reg_Pflash_WType;

struct Reg_Pkc_Bf {
    /* 0x00*/
    struct {
           uint32 PKC_START               : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } PKC_START;

    /* 0x04*/
    struct {
           uint32 CLK_EN                  : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 RSA_MODE                : HF_BITS_2;  /* [9:8]          RW         */
           uint32 RSVD_15_10              : HF_BITS_6;  /* [15:10]        RO         */
           uint32 MEM_ECC_EN              : HF_BITS_1;  /* [16]           RW         */
           uint32 RSVD_23_17              : HF_BITS_7;  /* [23:17]        RO         */
           uint32 ALG_MODE                : HF_BITS_2;  /* [25:24]        RW         */
           uint32 VER_EN                  : HF_BITS_1;  /* [26]           RW         */
           uint32 REUSE_PAR               : HF_BITS_1;  /* [27]           RW         */
           uint32 RSVD_31_28              : HF_BITS_4;  /* [31:28]        RO         */
    } PKC_CTRL;

    /* 0x08*/
    struct {
           uint32 EXP_SIZE                : HF_BITS_7;  /* [6:0]          RW         */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]         RO         */
    } PKC_EXP_SIZE;

    /* 0x0c*/
    struct {
           uint32 MEM_ACCESS_REC          : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } PKC_MEM_ACCESS_REC;

    /* 0x10*/
    struct {
           uint32 N_WR                    :HF_BITS_32;  /* [31:0]         WO         */
    } PKC_N_WR;

    /* 0x14*/
    struct {
           uint32 M_WR                    :HF_BITS_32;  /* [31:0]         WO         */
    } PKC_M_WR;

    /* 0x18*/
    struct {
           uint32 EXP_WR                  :HF_BITS_32;  /* [31:0]         WO         */
    } PKC_EXP_WR;

    /* 0x1c*/
    struct {
           uint32 D_WR                    :HF_BITS_32;  /* [31:0]         WO         */
    } PKC_D_WR;

    /* 0x20*/
    struct {
           uint32 OUTPUT_RD               :HF_BITS_32;  /* [31:0]         RO         */
    } PKC_OUTPUT_RD;

    uint8 zReserved0x024[HF_SIZE_12];   /*pad 0x024 - 02F*/

    /* 0x30*/
    struct {
           uint32 PKC_INIR_STATUS         : HF_BITS_1;  /* [0]            RO         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 MEM0_ECC_SINGLE_STATUS  : HF_BITS_1;  /* [8]            RO         */
           uint32 MEM0_ECC_DOUBLE_STATUS  : HF_BITS_1;  /* [9]            RO         */
           uint32 MEM1_ECC_SINGLE_STATUS  : HF_BITS_1;  /* [10]           RO         */
           uint32 MEM1_ECC_DOUBLE_STATUS  : HF_BITS_1;  /* [11]           RO         */
           uint32 MEM2_ECC_SINGLE_STATUS  : HF_BITS_1;  /* [12]           RO         */
           uint32 MEM2_ECC_DOUBLE_STATUS  : HF_BITS_1;  /* [13]           RO         */
           uint32 MEM3_ECC_SINGLE_STATUS  : HF_BITS_1;  /* [14]           RO         */
           uint32 MEM3_ECC_DOUBLE_STATUS  : HF_BITS_1;  /* [15]           RO         */
           uint32 MEM4_ECC_SINGLE_STATUS  : HF_BITS_1;  /* [16]           RO         */
           uint32 MEM4_ECC_DOUBLE_STATUS  : HF_BITS_1;  /* [17]           RO         */
           uint32 MEM5_ECC_SINGLE_STATUS  : HF_BITS_1;  /* [18]           RO         */
           uint32 MEM5_ECC_DOUBLE_STATUS  : HF_BITS_1;  /* [19]           RO         */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]        RO         */
    } PKC_INTERRUPT_STATUS;

    /* 0x34*/
    struct {
           uint32 PKC_INTR_ENABLE         : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 MEM0_ECC_SINGLE_ENABLE  : HF_BITS_1;  /* [8]            RW         */
           uint32 MEM0_ECC_DOUBLE_ENABLE  : HF_BITS_1;  /* [9]            RW         */
           uint32 MEM1_ECC_SINGLE_ENABLE  : HF_BITS_1;  /* [10]           RW         */
           uint32 MEM1_ECC_DOUBLE_ENABLE  : HF_BITS_1;  /* [11]           RW         */
           uint32 MEM2_ECC_SINGLE_ENABLE  : HF_BITS_1;  /* [12]           RW         */
           uint32 MEM2_ECC_DOUBLE_ENABLE  : HF_BITS_1;  /* [13]           RW         */
           uint32 MEM3_ECC_SINGLE_ENABLE  : HF_BITS_1;  /* [14]           RW         */
           uint32 MEM3_ECC_DOUBLE_ENABLE  : HF_BITS_1;  /* [15]           RW         */
           uint32 MEM4_ECC_SINGLE_ENABLE  : HF_BITS_1;  /* [16]           RW         */
           uint32 MEM4_ECC_DOUBLE_ENABLE  : HF_BITS_1;  /* [17]           RW         */
           uint32 MEM5_ECC_SINGLE_ENABLE  : HF_BITS_1;  /* [18]           RW         */
           uint32 MEM5_ECC_DOUBLE_ENABLE  : HF_BITS_1;  /* [19]           RW         */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]        RO         */
    } PKC_INTERRUPT_ENABLE;

    /*pad 0x38 - 0x3B*/
    uint8 zReserved0x038[HF_SIZE_4];

    /* 0x3c*/
    struct {
           uint32 PKC_INTR_CLEAR          : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 MEM0_ECC_SINGLE_INTR_CLEAR: HF_BITS_1;  /* [8]            WO         */
           uint32 MEM0_ECC_DOUBLE_INTR_CLEAR: HF_BITS_1;  /* [9]            WO         */
           uint32 MEM1_ECC_SINGLE_INTR_CLEAR: HF_BITS_1;  /* [10]           WO         */
           uint32 MEM1_ECC_DOUBLE_INTR_CLEAR: HF_BITS_1;  /* [11]           WO         */
           uint32 MEM2_ECC_SINGLE_INTR_CLEAR: HF_BITS_1;  /* [12]           WO         */
           uint32 MEM2_ECC_DOUBLE_INTR_CLEAR: HF_BITS_1;  /* [13]           WO         */
           uint32 MEM3_ECC_SINGLE_INTR_CLEAR: HF_BITS_1;  /* [14]           WO         */
           uint32 MEM3_ECC_DOUBLE_INTR_CLEAR: HF_BITS_1;  /* [15]           WO         */
           uint32 MEM4_ECC_SINGLE_INTR_CLEAR: HF_BITS_1;  /* [16]           WO         */
           uint32 MEM4_ECC_DOUBLE_INTR_CLEAR: HF_BITS_1;  /* [17]           WO         */
           uint32 MEM5_ECC_SINGLE_INTR_CLEAR: HF_BITS_1;  /* [18]           WO         */
           uint32 MEM5_ECC_DOUBLE_INTR_CLEAR: HF_BITS_1;  /* [19]           WO         */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]        RO         */
    } PKC_INTERRUPT_CLEAR;

};    /*pkc_reg*/

struct Reg_Pkc_W {
    /* 0x00*/
    uint32 PKC_START;
    /* 0x04*/
    uint32 PKC_CTRL;
    /* 0x08*/
    uint32 PKC_EXP_SIZE;
    /* 0x0c*/
    uint32 PKC_MEM_ACCESS_REC;
    /* 0x10*/
    uint32 PKC_N_WR;
    /* 0x14*/
    uint32 PKC_M_WR;
    /* 0x18*/
    uint32 PKC_EXP_WR;
    /* 0x1c*/
    uint32 PKC_D_WR;
    /* 0x20*/
    uint32 PKC_OUTPUT_RD;
    uint8 zReserved0x024[HF_SIZE_12];   /*pad 0x024 - 02F*/

    /* 0x30*/
    uint32 PKC_INTERRUPT_STATUS;
    /* 0x34*/
    uint32 PKC_INTERRUPT_ENABLE;
    /*pad 0x38 - 0x3B*/
    uint8 zReserved0x038[HF_SIZE_4];
    /* 0x3c*/
    uint32 PKC_INTERRUPT_CLEAR;
};    /*pkc_reg*/

typedef volatile struct Reg_Pkc_Bf Reg_Pkc_BfType;
typedef volatile struct Reg_Pkc_W Reg_Pkc_WType;

struct Reg_Pmu_Bf {
    /* 0x00*/
    struct {
           uint32 RSVD_30_0               :HF_BITS_31;  /* [30:0]         ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           w/r        */
    } PMU_LOCK;

    /* 0x04*/
    struct {
           uint32 RSVD_0                  : HF_BITS_1;  /* [0]            ro         */
           uint32 LPO_CLK_READY           : HF_BITS_1;  /* [1]            r          */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         ro         */
    } PMU_LPO_32K_CFG;

    uint8 zReserved0x08[HF_SIZE_4];   /*pad 0x08 - 0B*/

    /* 0x0c*/
    struct {
           uint32 ISO_CLR                 : HF_BITS_1;  /* [0]            w1c        */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } PMU_ISO_CLR;

    /* 0x10*/
    struct {
           uint32 VDD_LVD_LP_EN           : HF_BITS_1;  /* [0]            r/w        */
           uint32 VDD_LVD_ACT_EN          : HF_BITS_1;  /* [1]            r/w        */
           uint32 VDD_LVD_IE              : HF_BITS_1;  /* [2]            r/w        */
           uint32 VDD_LVD_RE              : HF_BITS_1;  /* [3]            r/w        */
           uint32 VDD_LVW_EN              : HF_BITS_1;  /* [4]            r/w        */
           uint32 VDD_LVW_IE              : HF_BITS_1;  /* [5]            r/w        */
           uint32 LVWF_VDD                : HF_BITS_1;  /* [6]            w1c        */
           uint32 LVDF_VDD                : HF_BITS_1;  /* [7]            w1c        */
           uint32 BODF_VDD                : HF_BITS_1;  /* [8]            w1c        */
           uint32 ADC_BUF1V_EN            : HF_BITS_1;  /* [9]            r/w        */
           uint32 TS_EN                   : HF_BITS_1;  /* [10]           r/w        */
           uint32 VDD_LVW_RE              : HF_BITS_1;  /* [11]           r/w        */
           uint32 RSVD_16_12              : HF_BITS_5;  /* [16:12]        ro         */
           uint32 STANDBY_TO_FLAG         : HF_BITS_1;  /* [17]           w1c         */
           uint32 STANDBY_WKUP_TO_EN      : HF_BITS_1;  /* [18]           r/w        */
           uint32 STANDBY_WDOG_TO_EN      : HF_BITS_1;  /* [19]           r/w        */
           uint32 TMR_ALARM_FLAG          : HF_BITS_1;  /* [20]           w1c        */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]        ro         */
    } PMU_CSR;

    /* 0x14*/
    struct {
           uint32 RSVD_5_0                : HF_BITS_6;  /* [5:0]          ro         */
           uint32 LDO_ANA_LPEN_LP         : HF_BITS_1;  /* [6]            r/w        */
           uint32 LDO_CORE_LPEN_LP        : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_30_8               :HF_BITS_23;  /* [30:8]         ro         */
           uint32 LDO_LOCK                : HF_BITS_1;  /* [31]           r/w        */
    } PMU_LDO_CFG;

    /* 0x18*/
    struct {
           uint32 LVD_CORE_FLAG           : HF_BITS_1;  /* [0]            w1c        */
           uint32 LVD_ANA_FLAG            : HF_BITS_1;  /* [1]            w1c        */
           uint32 LVD_AOA_FLAG            : HF_BITS_1;  /* [2]            w1c        */
           uint32 RSVD_31_3               :HF_BITS_29;  /* [31:3]         ro         */
    } PMU_LDO_LVD_STATUS;

    /* 0x1c*/
    struct {
           uint32 LVD_CORE_RE             : HF_BITS_1;  /* [0]            r/w        */
           uint32 LVD_ANA_RE              : HF_BITS_1;  /* [1]            r/w        */
           uint32 LVD_AOA_RE              : HF_BITS_1;  /* [2]            r/w        */
           uint32 ACT_CORE_LVDE           : HF_BITS_1;  /* [3]            r/w        */
           uint32 ACT_ANA_LVDE            : HF_BITS_1;  /* [4]            r/w        */
           uint32 ACT_AOA_LVDE            : HF_BITS_1;  /* [5]            r/w        */
           uint32 LP_CORE_LVDE            : HF_BITS_1;  /* [6]            r/w        */
           uint32 LP_ANA_LVDE             : HF_BITS_1;  /* [7]            r/w        */
           uint32 LP_AOA_LVDE             : HF_BITS_1;  /* [8]            r/w        */
           uint32 RSVD_30_9               :HF_BITS_22;  /* [30:9]         ro         */
           uint32 LVD_LOCK                : HF_BITS_1;  /* [31]           r/w        */
    } PMU_LDO_LVD_CFG;

    uint8 zReserved0x20[HF_SIZE_16];   /*pad 0x20 - 2F*/

    /* 0x30*/
    struct {
           uint32 TIMEOUT_VALUE         :HF_BITS_32;  /* [31:0]          r/w        */
    } PMU_TIMEOUT_VALUE;

};    /*pmu_reg*/

struct Reg_Pmu_W {
    /* 0x00*/
    uint32 PMU_LOCK;
    /* 0x04*/
    uint32 PMU_LPO_32K_CFG;
    uint8 zReserved0x08[HF_SIZE_4];   /*pad 0x08 - 0B*/

    /* 0x0c*/
    uint32 PMU_ISO_CLR;
    /* 0x10*/
    uint32 PMU_CSR;
    /* 0x14*/
    uint32 PMU_LDO_CFG;
    /* 0x18*/
    uint32 PMU_LDO_LVD_STATUS;
    /* 0x1c*/
    uint32 PMU_LDO_LVD_CFG;
    uint8 zReserved0x20[HF_SIZE_16];   /*pad 0x20 - 2F*/

    /* 0x30*/
    uint32 PMU_TIMEOUT_VALUE;
};    /*pmu_reg*/

typedef volatile struct Reg_Pmu_Bf Reg_Pmu_BfType;
typedef volatile struct Reg_Pmu_W Reg_Pmu_WType;

struct Reg_Port_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 GPWD                    :HF_BITS_32;  /* [31:0]         r/w        */
    } PORTx_GLBDAT;

    /* 0xC*/
    struct {
           uint32 GPWE                    :HF_BITS_32;  /* [31:0]         wo         */
    } PORTx_GLBCTL;

    /* 0x10*/
    struct {
           uint32 PS                      : HF_BITS_1;  /* [0]            r/w        */
           uint32 PE                      : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_2                  : HF_BITS_1;  /* [2]            ro         */
           uint32 SRE                     : HF_BITS_1;  /* [3]            r/w        */
           uint32 PFE                     : HF_BITS_1;  /* [4]            r/w        */
           uint32 ODE                     : HF_BITS_1;  /* [5]            r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 MUX                     : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_14_12              : HF_BITS_3;  /* [14:12]        ro         */
           uint32 LK                      : HF_BITS_1;  /* [15]           r/w        */
           uint32 IRQC                    : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_22_20              : HF_BITS_3;  /* [22:20]        ro         */
           uint32 ISF                     : HF_BITS_1;  /* [23]           w1c        */
           uint32 FLT                     : HF_BITS_5;  /* [28:24]        r/w        */
           uint32 RSVD_29                 : HF_BITS_1;  /* [29]           ro         */
           uint32 STOP_FLTEN              : HF_BITS_1;  /* [30]           r/w        */
           uint32 FLTEN                   : HF_BITS_1;  /* [31]           r/w        */
    } PORTx_PCR[HF_SIZE_32];

    /* 0x90*/
    struct {
           uint32 ISF                     :HF_BITS_32;  /* [31:0]         w1c        */
    } PORTx_IRQFLG;
};    /*port_reg*/

struct Reg_Port_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 PORTx_GLBDAT;
    /* 0xC*/
    uint32 PORTx_GLBCTL;
    /* 0x10*/
    uint32 PORTx_PCR[HF_SIZE_32];
    /* 0x90*/
    uint32 PORTx_IRQFLG;
};    /*port_reg*/

typedef volatile struct Reg_Port_Bf Reg_Port_BfType;
typedef volatile struct Reg_Port_W Reg_Port_WType;

struct Reg_Rtc_Bf {
    /* 0x00*/
    struct {
           uint32 CRYSTAL_EN              : HF_BITS_1;  /* [0]            r/w        */
           uint32 CNT_CLK_SEL             : HF_BITS_1;  /* [1]            r/w        */
           uint32 CLKOUT_SEL              : HF_BITS_1;  /* [2]            r/w        */
           uint32 CLKOUT_PIN_EN           : HF_BITS_1;  /* [3]            r/w        */
           uint32 SUP_EN                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 SW_RST                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 COUNT_EN                : HF_BITS_1;  /* [6]            r/w        */
           uint32 OVF                     : HF_BITS_1;  /* [7]            ro         */
           uint32 ALARM_MATCHF            : HF_BITS_1;  /* [8]            ro         */
           uint32 OSC_RDY                 : HF_BITS_1;  /* [9]            ro         */
           uint32 EXTAL_32K_EN            : HF_BITS_1;  /* [10]           r/w        */
           uint32 SECONDS_INT_FLAG        : HF_BITS_1;  /* [11]           w1c        */
           uint32 PERIODIC_CNT_EN         : HF_BITS_1;  /* [12]           r/w        */
           uint32 PERIODIC_MATCH_FLAG     : HF_BITS_1;  /* [13]           w1c        */
           uint32 RTC_CKIN_EN             : HF_BITS_1;  /* [14]           r/w        */
           uint32 NF_EN                   : HF_BITS_1;  /* [15]           r/w        */
           uint32 RTC_CLKIN_RDY           : HF_BITS_1;  /* [16]           ro         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } RTC_CSR;

    /* 0x04*/
    struct {
           uint32 SECOND_INT_MUX_SEL      : HF_BITS_3;  /* [2:0]          r/w        */
           uint32 OVFLOW_IE               : HF_BITS_1;  /* [3]            r/w        */
           uint32 ALARM_IE                : HF_BITS_1;  /* [4]            r/w        */
           uint32 SECONDS_IE              : HF_BITS_1;  /* [5]            r/w        */
           uint32 PERIODIC_IE             : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]         ro         */
    } RTC_IER;

    /* 0x08*/
    struct {
           uint32 ALARM_CNT               :HF_BITS_32;  /* [31:0]         ro         */
    } RTC_ALARM_CNTR;

    /* 0x0c*/
    struct {
           uint32 ONE_SECOND_CNT          :HF_BITS_16;  /* [15:0]         ro         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } RTC_ONE_SECOND_CNTR;

    /* 0x10*/
    struct {
           uint32 MATCH_CNT               :HF_BITS_32;  /* [31:0]         r/w        */
    } RTC_MATCH_CNTR;

    /* 0x14*/
    struct {
           uint32 COMP_CNT                : HF_BITS_7;  /* [6:0]          r/w        */
           uint32 COMP_DIRECTION          : HF_BITS_1;  /* [7]            r/w        */
           uint32 DLY                     : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 CCOMP_CNT               : HF_BITS_8;  /* [23:16]        ro         */
           uint32 CDLY                    : HF_BITS_8;  /* [31:24]        ro         */
    } RTC_COMPENSATIONR;

    /* 0x18*/
    struct {
           uint32 RSVD_30_0               :HF_BITS_31;  /* [30:0]         ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } RTC_LOCKR;

    uint8 zReserved0x1C[HF_SIZE_4];   /*pad 0x1C - 1F*/

    /* 0x20*/
    struct {
           uint32 PERIODIC_TMR_CNT        :HF_BITS_32;  /* [31:0]         ro         */
    } RTC_PERIODIC_TMR_CNT;

    /* 0x24*/
    struct {
           uint32 PERIODIC_MATCH_CNT      :HF_BITS_32;  /* [31:0]         r/w        */
    } RTC_PERIODIC_TMR_MATCH_CNT;

};    /*rtc_reg*/

struct Reg_Rtc_W {
    /* 0x00*/
    uint32 RTC_CSR;
    /* 0x04*/
    uint32 RTC_IER;
    /* 0x08*/
    uint32 RTC_ALARM_CNTR;
    /* 0x0c*/
    uint32 RTC_ONE_SECOND_CNTR;
    /* 0x10*/
    uint32 RTC_MATCH_CNTR;
    /* 0x14*/
    uint32 RTC_COMPENSATIONR;
    /* 0x18*/
    uint32 RTC_LOCKR;
    uint8 zReserved0x1C[HF_SIZE_4];   /*pad 0x1C - 1F*/

    /* 0x20*/
    uint32 RTC_PERIODIC_TMR_CNT;
    /* 0x24*/
    uint32 RTC_PERIODIC_TMR_MATCH_CNT;
};    /*rtc_reg*/

typedef volatile struct Reg_Rtc_Bf Reg_Rtc_BfType;
typedef volatile struct Reg_Rtc_W Reg_Rtc_WType;

struct Reg_Scc_Bf {

    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 DIVSLOW                 : HF_BITS_4;  /* [3:0]          r          */
           uint32 DIVBUS                  : HF_BITS_4;  /* [7:4]          r          */
           uint32 DIVCORE                 : HF_BITS_4;  /* [11:8]         r          */
           uint32 RSVD_15_12              : HF_BITS_4;  /* [15:12]        r          */
           uint32 SCS                     : HF_BITS_3;  /* [18:16]        r          */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]        r          */
    } SCC_CST;

    /* 0xC*/
    struct {
           uint32 DIVSLOW                 : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 DIVBUS                  : HF_BITS_4;  /* [7:4]          r/w        */
           uint32 DIVCORE                 : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 RSVD_15_12              : HF_BITS_4;  /* [15:12]        r          */
           uint32 SCS                     : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 RSVD_30_19              :HF_BITS_12;  /* [30:19]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_CFG;

    /* 0x10*/
    struct {
           uint32 RSVD_15_0               :HF_BITS_16;  /* [15:0]         r          */
           uint32 CLKOUTSEL               : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]                   */
    } SCC_CLKOUTCFG;

    /* 0x14*/
    struct {
           uint32 OOT_CNTVAL              : HF_BITS_16; /* [15:0]         r/w        */
           uint32 OOT_RESET_EN            : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_23_17              : HF_BITS_7;  /* [23:17]        RO         */
           uint32 SYSDIV_FAULT0           : HF_BITS_1;  /* [24]           W1C        */
           uint32 SYSDIV_FAULT1           : HF_BITS_1;  /* [25]           W1C        */
           uint32 RSVD_30_26              : HF_BITS_5;  /* [30:26]        RO         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_SM;
	
    uint8 zReserved0x018[HF_SIZE_40];   /*pad 0x018 - 03F*/

    /* 0x40*/
    struct {
           uint32 OSCEN                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 OSCSTOPEN               : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 OSCLOCINTEN             : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_8_5                : HF_BITS_4;  /* [8:5]          r          */
           uint32 OSCCME                  : HF_BITS_1;  /* [9]            r/w        */
           uint32 OSCCMRE                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 RSVD_15_11              : HF_BITS_5;  /* [15:11]        r          */
           uint32 OSCRDY                  : HF_BITS_1;  /* [16]           r          */
           uint32 OSCSELD                 : HF_BITS_1;  /* [17]           r          */
           uint32 OSCLOC                  : HF_BITS_1;  /* [18]           w1c        */
           uint32 RSVD_30_19              :HF_BITS_12;  /* [30:19]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_OSCCS;

    /* 0x44*/
    struct {
           uint32 EXCLKS                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 OLMEN                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 HFEN                    : HF_BITS_1;  /* [2]            r/w        */
           uint32 RSVD_7_3                : HF_BITS_5;  /* [7:3]          r          */
           uint32 ITRIM                   : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 RSVD_11_10              : HF_BITS_2;  /* [11:10]        r          */
           uint32 NFEN                    : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_30_13              :HF_BITS_18;  /* [30:13]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_OSCCFG;

    uint8 zReserved0x048[HF_SIZE_56];   /*pad 0x048 - 07F*/

    /* 0x80*/
    struct {
           uint32 FRO64MEN                : HF_BITS_1;  /* [0]            r/w        */
           uint32 FRO64MSTOPEN            : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 FRO64MLOCINTEN          : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_8_5                : HF_BITS_4;  /* [8:5]          r          */
           uint32 FRO64MCME               : HF_BITS_1;  /* [9]            r/w        */
           uint32 FRO64MCMRE              : HF_BITS_1;  /* [10]           r/w        */
           uint32 RSVD_15_11              : HF_BITS_5;  /* [15:11]        r          */
           uint32 FRO64MRDY               : HF_BITS_1;  /* [16]           r          */
           uint32 FRO64MSELD              : HF_BITS_1;  /* [17]           r          */
           uint32 FRO64MLOC               : HF_BITS_1;  /* [18]           w1c        */
           uint32 RSVD_30_19              :HF_BITS_12;  /* [30:19]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_FRO64MCS;

    uint8 zReserved0x084[HF_SIZE_60];   /*pad 0x084 - 0BF*/

    /* 0xC0*/
    struct {
           uint32 SPLLEN                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 SPLLSTOPEN              : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 LOLINTEN                : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_8_5                : HF_BITS_4;  /* [8:5]          r          */
           uint32 LOLDEN                  : HF_BITS_1;  /* [9]            r/w        */
           uint32 LOLRESTEN               : HF_BITS_1;  /* [10]           r/w        */
           uint32 RSVD_11                 : HF_BITS_1;  /* [11]           r          */
           uint32 LOCKWIN                 : HF_BITS_3;  /* [14:12]        r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           r          */
           uint32 SPLLRDY                 : HF_BITS_1;  /* [16]           r          */
           uint32 SPLLSELD                : HF_BITS_1;  /* [17]           r          */
           uint32 LOL                     : HF_BITS_1;  /* [18]           w1c        */
           uint32 RSVD_24_19              : HF_BITS_6;  /* [24:19]        r          */
           uint32 BYPASSLOCKRDY           : HF_BITS_1;  /* [25]           r/w        */
           uint32 RSVD_30_26              : HF_BITS_5;  /* [30:26]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_SPLLCS;

    /* 0xC4*/
    struct {
           uint32 PREDIV                  : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          r          */
           uint32 FBPRESEN                : HF_BITS_1;  /* [4]            r/w        */
           uint32 REFCKS                  : HF_BITS_2;  /* [6:5]          r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            r          */
           uint32 MULT                    : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 POSTDIV                 : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 RSVD_19                 : HF_BITS_1;  /* [19]           ro         */
           uint32 DITHER_BYPASS           : HF_BITS_1;  /* [20]           r/w        */
           uint32 DITHER                  : HF_BITS_3;  /* [23:21]        r/w        */
           uint32 RSVD_30_24              : HF_BITS_7;  /* [30:24]        r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_SPLLCFG1;

    uint8 zReserved0x0C8[HF_SIZE_12];   /*pad 0x0C8 - 0D3*/

    /* 0xD4*/
    struct {
           uint32 RSVD_15_0               :HF_BITS_16;  /* [15:0]          ro         */
           uint32 FILTER_BYPASS           : HF_BITS_1;  /* [16]            r/w        */
           uint32 RSVD_30_17              :HF_BITS_14;  /* [30:17]         r          */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCC_SPLLFILTER;

};    /*scc_reg*/

struct Reg_Scc_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 SCC_CST;
    /* 0xC*/
    uint32 SCC_CFG;
    /* 0x10*/
    uint32 SCC_CLKOUTCFG;
    /* 0x14*/
    uint32 SCC_SM;
    uint8 zReserved0x018[HF_SIZE_40];   /*pad 0x018 - 03F*/

    /* 0x40*/
    uint32 SCC_OSCCS;
    /* 0x44*/
    uint32 SCC_OSCCFG;
    uint8 zReserved0x048[HF_SIZE_56];   /*pad 0x048 - 07F*/

    /* 0x80*/
    uint32 SCC_FRO64MCS;
    uint8 zReserved0x084[HF_SIZE_60];   /*pad 0x084 - 0BF*/

    /* 0xC0*/
    uint32 SCC_SPLLCS;
    /* 0xC4*/
    uint32 SCC_SPLLCFG1;
    uint8 zReserved0x0C8[HF_SIZE_12];   /*pad 0x0C8 - 0D3*/

    /* 0xD4*/
    uint32 SCC_SPLLFILTER;
};    /*scc_reg*/

typedef volatile struct Reg_Scc_Bf Reg_Scc_BfType;
typedef volatile struct Reg_Scc_W Reg_Scc_WType;

struct Reg_Scm_Bf {
    /* 0x00*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]          ro         */
           uint32 CLKOUTSEL               : HF_BITS_2;  /* [5:4]          r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 CLKOUTDIV               : HF_BITS_3;  /* [10:8]         r/w        */
           uint32 CLKOUTEN                : HF_BITS_1;  /* [11]           r/w        */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]        ro         */
    } SCM_CHIPCTL;

    /* 0x04*/
    struct {
           uint32 SWTRIG0                 : HF_BITS_1;  /* [0]            r/w        */
           uint32 SWTRIG1                 : HF_BITS_1;  /* [1]            r/w        */
           uint32 SWTRIG2                 : HF_BITS_1;  /* [2]            r/w        */
           uint32 SWTRIG3                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]          ro         */
           uint32 XBAR_ROUND_ROBIN        : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_10_7               : HF_BITS_4 ; /* [10:7]         RO         */
           uint32 CCACHE_CLR              : HF_BITS_1;  /* [11]           r/w        */
           uint32 CCACHE_PARITY_MISS_EN   : HF_BITS_1;  /* [12]           r/w        */
           uint32 CCACHE_PARITY_FAULT_EN  : HF_BITS_1;  /* [13]           r/w        */
           uint32 CACHE_DIS               : HF_BITS_1;  /* [14]           r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           RO         */
           uint32 CCACHE_BE_INT_EN        : HF_BITS_1;  /* [16]           r/w        */
           uint32 TRACE_CLK_DIV           : HF_BITS_5;  /* [21:17]        r/w        */
           uint32 TRACE_CLK_EN            : HF_BITS_1;  /* [22]           r/w        */
           uint32 RSVD_23                 : HF_BITS_1;  /* [23]           ro         */
           uint32 FPU_INEXACT_INT_EN      : HF_BITS_1;  /* [24]           r/w        */
           uint32 FPU_OVERFLOW_INT_EN     : HF_BITS_1;  /* [25]           r/w        */
           uint32 FPU_UNDERFLOW_INT_EN    : HF_BITS_1;  /* [26]           r/w        */
           uint32 FPU_INVALIDOP_INT_EN    : HF_BITS_1;  /* [27]           r/w        */
           uint32 FPU_DIVZERO_INT_EN      : HF_BITS_1;  /* [28]           r/w        */
           uint32 FPU_DENORMALIN_INT_EN   : HF_BITS_1;  /* [29]           r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]        ro         */
    } SCM_MISCCTL1;

    uint8 zReserved0x08[HF_SIZE_4];   /*pad 0x08 - 0B*/

    /* 0x0C*/
    struct {
           uint32 SRAM0_ECC_EN            : HF_BITS_1;  /* [0]          ro         */
           uint32 SRAM1_ECC_EN            : HF_BITS_1;  /* [1]          ro         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]       ro         */
    } SCM_ECCOPT;

    uint8 zReserved0x10[HF_SIZE_24];   /*pad 0x10 - 27*/

    /* 0x28*/
    struct {
           uint32 RSVD_2_0                : HF_BITS_3;  /* [2:0]          ro         */
           uint32 RAM_INIT_EN             : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_7_4                : HF_BITS_4;  /* [7:4]          ro         */
           uint32 MCPWM0_TCLK_SEL         : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 MCPWM1_TCLK_SEL         : HF_BITS_2;  /* [11:10]        r/w        */
           uint32 TIM0_TCLK_SEL           : HF_BITS_2;  /* [13:12]        r/w        */
           uint32 TIM1_TCLK_SEL           : HF_BITS_2;  /* [15:14]        r/w        */
           uint32 TIM2_TCLK_SEL           : HF_BITS_2;  /* [17:16]        r/w        */
           uint32 TIM3_TCLK_SEL           : HF_BITS_2;  /* [19:18]        r/w        */
           uint32 RSVD_21_20              : HF_BITS_2;  /* [21:20]        ro         */
           uint32 SIM_TIM2_CH1SEL         : HF_BITS_1;  /* [22]           r/w        */
           uint32 ADC1_CH14_SEL           : HF_BITS_1;  /* [23]           r/w        */
           uint32 ADC1_CH15_SEL           : HF_BITS_1;  /* [24]           r/w        */
           uint32 RSVD_28_25              : HF_BITS_4;  /* [28:25]        ro         */
           uint32 MCPWM2_TCLK_SEL         : HF_BITS_2;  /* [30:29]        r/w        */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } SCM_MISCCTL2;

    /* 0x2C*/
    struct {
           uint32 SRAML_INIT_TRIG         : HF_BITS_1;  /* [0]            r/w        */
           uint32 SRAMU_INIT_TRIG         : HF_BITS_1;  /* [1]            r/w        */
           uint32 SRAM_RET_INIT_TRIG      : HF_BITS_1;  /* [2]            r/w        */
           uint32 CACHE_SRAM_INIT_TRIG    : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_15_4               : HF_BITS_12;  /* [15:4]         ro         */
           uint32 SRAML_INIT_DONE         : HF_BITS_1;  /* [16]           ro         */
           uint32 SRAMU_INIT_DONE         : HF_BITS_1;  /* [17]           ro         */
           uint32 SRAM_RET_INIT_DONE      : HF_BITS_1;  /* [18]           ro         */
           uint32 CACHE_SRAM_INIT_DONE    : HF_BITS_1;  /* [19]           ro         */
           uint32 RSVD_30_20              : HF_BITS_11;  /* [30:20]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } SCM_RAM_INIT;

    uint8 zReserved0x030[HF_SIZE_16];   /*pad 0x030 - 03F*/

    /* 0x40*/
    struct {
           uint32 RSVD_15_0               : HF_BITS_16;  /* [15:0]        ro         */
           uint32 CACHE_BE_FLAG           : HF_BITS_1;  /* [16]           w1c        */
           uint32 CACHE_BE_SUPV           : HF_BITS_1;  /* [17]           ro         */
           uint32 CACHE_BE_HSIZE          : HF_BITS_2;  /* [19:18]        ro         */
           uint32 CACHE_BE_HMAST          : HF_BITS_4;  /* [23:20]        ro         */
           uint32 FPU_INEXACT             : HF_BITS_1;  /* [24]           ro         */
           uint32 FPU_OVERFLOW            : HF_BITS_1;  /* [25]           ro         */
           uint32 FPU_UNDERFLOW           : HF_BITS_1;  /* [26]           ro         */
           uint32 FPU_INVALIDOP           : HF_BITS_1;  /* [27]           ro         */
           uint32 FPU_DIVZERO             : HF_BITS_1;  /* [28]           ro         */
           uint32 FPU_DENORMALIN          : HF_BITS_1;  /* [29]           ro         */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]        ro         */
    } SCM_MISCSTAT1;

    uint8 zReserved0x044[HF_SIZE_188];   /*pad 0x044 - 0FF*/

    /* 0x100*/
    struct {
           uint32 CCACHE_AVAILABLE        : HF_BITS_1;  /* [0]            ro         */
           uint32 FPU_AVAILABLE           : HF_BITS_1;  /* [1]            ro         */
           uint32 MPU_AVAILABLE           : HF_BITS_1;  /* [2]            ro         */
           uint32 RSVD_31_3               :HF_BITS_29;  /* [31:3]         ro         */
    } SCM_CHIPOPT;

    /* 0x104*/
    struct {
           uint32 RSVD_23_0               :HF_BITS_24;  /* [23:0]         ro         */
           uint32 PFSIZE                  : HF_BITS_2;  /* [25:24]        ro         */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]        ro         */
    } SCM_FLSCFG;

    /* 0x108*/
    struct {
           uint32 CACHESIZE               : HF_BITS_4;  /* [3:0]          ro         */
           uint32 RSVD_27_4               :HF_BITS_24;  /* [27:4]         ro         */
           uint32 RAMSIZE                 : HF_BITS_2;  /* [29:28]        ro         */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]        ro         */
    } SCM_RAMCFG;

    uint8 zReserved0x010C[HF_SIZE_16];   /*pad 0x010C - 011B*/

    /* 0x11C*/
    struct {
           uint32 MEMSIZE_ID              : HF_BITS_4;  /* [3:0]          ro         */
           uint32 SERIES_ID               : HF_BITS_3;  /* [6:4]          ro         */
           uint32 SUBFAMILY_ID            : HF_BITS_5;  /* [11:7]         ro         */
           uint32 FAMILY_ID               : HF_BITS_4;  /* [15:12]        ro         */
           uint32 REV_ID                  : HF_BITS_4;  /* [19:16]        ro         */
           uint32 FEATURE_ID              : HF_BITS_7;  /* [26:20]        ro         */
           uint32 PACKAGE_ID              : HF_BITS_5;  /* [31:27]        ro         */
    } SCM_DEVID;

    /* 0x120*/
    struct {
        uint32 UID                        : HF_BITS_32; /* [31:0]    RO      */
    } SCM_UNIQUEn[HF_SIZE_4];

    uint8 zReserved0x130[HF_SIZE_8];   /*pad 0x130 - 137*/
    /* 0x138*/
    struct {
           uint32 BOOT_FROM_SRAMU         : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_29_1               :HF_BITS_29;  /* [29:1]         ro         */
           uint32 ZHX_KEY_ENABLE          : HF_BITS_1;  /* [30]           ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           rw         */
    } SCM_MISCCTL3;

};    /*scm_reg*/

struct Reg_Scm_W {
    /* 0x00*/
    uint32 SCM_CHIPCTL;
    /* 0x04*/
    uint32 SCM_MISCCTL1;
    uint8 zReserved0x08[HF_SIZE_4];   /*pad 0x08 - 0B*/

    /* 0x0C*/
    uint32 SCM_ECCOPT;
    uint8 zReserved0x10[HF_SIZE_24];   /*pad 0x10 - 27*/

    /* 0x28*/
    uint32 SCM_MISCCTL2;
    /* 0x2C*/
    uint32 SCM_RAM_INIT;
    uint8 zReserved0x030[HF_SIZE_16];   /*pad 0x030 - 03F*/

    /* 0x40*/
    uint32 SCM_MISCSTAT1;
    uint8 zReserved0x044[HF_SIZE_188];   /*pad 0x044 - 0FF*/

    /* 0x100*/
    uint32 SCM_CHIPOPT;
    /* 0x104*/
    uint32 SCM_FLSCFG;
    /* 0x108*/
    uint32 SCM_RAMCFG;
    uint8 zReserved0x010C[HF_SIZE_16];   /*pad 0x010C - 011B*/

    /* 0x11C*/
    uint32 SCM_DEVID;
    /* 0x120*/
    uint32 SCM_UNIQUEn[HF_SIZE_4];

    uint8 zReserved0x130[HF_SIZE_8];   /*pad 0x130 - 137*/

    /* 0x138*/
    uint32 SCM_MISCCTL3;
};    /*scm_reg*/

typedef volatile struct Reg_Scm_Bf Reg_Scm_BfType;
typedef volatile struct Reg_Scm_W Reg_Scm_WType;

struct Reg_Sent_Bf {
    /* 0x00*/
    struct {
    struct {
           uint32 TBPSDIV                 : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 TICKDIV                 : HF_BITS_7;  /* [14:8]         r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           ro         */
           uint32 SPCKDIV                 : HF_BITS_7;  /* [22:16]        r/w        */
           uint32 RSVD_31_23              : HF_BITS_9;  /* [31:23]        ro         */
    } SENT_CKDIV_CH;

    /* 0x04*/
    struct {
           uint32 FTLE                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 PPE                     : HF_BITS_1;  /* [1]            r/w        */
           uint32 FCM                     : HF_BITS_1;  /* [2]            r/w        */
           uint32 CRC4M                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 FSCRCMD                 : HF_BITS_1;  /* [4]            r/w        */
           uint32 FSCNE                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 SCRCC                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 FCRCC                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 SMM                     : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 FDNB                    : HF_BITS_3;  /* [12:10]        r/w        */
           uint32 POLC                    : HF_BITS_1;  /* [13]           r/w        */
           uint32 TBACD                   : HF_BITS_1;  /* [14]           r/w        */
           uint32 FDMAREN                 : HF_BITS_1;  /* [15]           r/w        */
           uint32 SDMAREN                 : HF_BITS_1;  /* [16]           r/w        */
           uint32 CHEN                    : HF_BITS_2;  /* [18:17]        r/w        */
           uint32 SPCEN                   : HF_BITS_1;  /* [19]           r/w        */
           uint32 SPCTG                   : HF_BITS_1;  /* [20]           wo         */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]        ro         */
    } SENT_CFG_CH;

    /* 0x08*/
    struct {
           uint32 TMOTMAX                 :HF_BITS_26;  /* [25:0]         r/w        */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]        ro         */
    } SENT_TMOT_CNT_CH;

    /* 0x0C*/
    struct {
           uint32 FLTNUM                  : HF_BITS_9;  /* [8:0]          r/w        */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } SENT_FLT_NUM_CH;

    /* 0x10*/
    struct {
           uint32 TGDLY                   :HF_BITS_11;  /* [10:0]         r/w        */
           uint32 VLOL                    :HF_BITS_10;  /* [20:11]        r/w        */
           uint32 SPCWL                   :HF_BITS_11;  /* [31:21]        r/w        */
    } SENT_SPC_CFG_CH;

    /* 0x14*/
    struct {
           uint32 DROIEN                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 FDOIEN                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 FDRIEN                  : HF_BITS_1;  /* [2]            r/w        */
           uint32 FDNNEIEN                : HF_BITS_1;  /* [3]            r/w        */
           uint32 FCRCEIEN                : HF_BITS_1;  /* [4]            r/w        */
           uint32 NPEIEN                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 SMDRIEN                 : HF_BITS_1;  /* [6]            r/w        */
           uint32 SMDOIEN                 : HF_BITS_1;  /* [7]            r/w        */
           uint32 SCRCEIEN                : HF_BITS_1;  /* [8]            r/w        */
           uint32 SMDVEIEN                : HF_BITS_1;  /* [9]            r/w        */
           uint32 SCCRIEN                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 CPLVEIEN                : HF_BITS_1;  /* [11]           r/w        */
           uint32 CPLEIEN                 : HF_BITS_1;  /* [12]           r/w        */
           uint32 CPLDGIEN                : HF_BITS_1;  /* [13]           r/w        */
           uint32 RVEIEN                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           ro         */
           uint32 DROF                    : HF_BITS_1;  /* [16]           w1c        */
           uint32 FDOF                    : HF_BITS_1;  /* [17]           w1c        */
           uint32 FDRF                    : HF_BITS_1;  /* [18]           w1c        */
           uint32 FDNNEF                  : HF_BITS_1;  /* [19]           w1c        */
           uint32 FCRCEF                  : HF_BITS_1;  /* [20]           w1c        */
           uint32 NPEF                    : HF_BITS_1;  /* [21]           w1c        */
           uint32 SMDRF                   : HF_BITS_1;  /* [22]           w1c        */
           uint32 SMDOF                   : HF_BITS_1;  /* [23]           w1c        */
           uint32 SCRCEF                  : HF_BITS_1;  /* [24]           w1c        */
           uint32 SMDVEF                  : HF_BITS_1;  /* [25]           w1c        */
           uint32 SCCRF                   : HF_BITS_1;  /* [26]           w1c        */
           uint32 CPLVEF                  : HF_BITS_1;  /* [27]           w1c        */
           uint32 CPLEF                   : HF_BITS_1;  /* [28]           w1c        */
           uint32 CPLDGIF                 : HF_BITS_1;  /* [29]           w1c        */
           uint32 RVEF                    : HF_BITS_1;  /* [30]           w1c        */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } SENT_INTCTRL_CH;

    /* 0x18*/
    struct {
           uint32 POCF                    : HF_BITS_1;  /* [0]            ro         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          ro         */
           uint32 CKDC                    : HF_BITS_6;  /* [13:8]         ro         */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]        ro         */
           uint32 CKDP                    : HF_BITS_6;  /* [21:16]        ro         */
           uint32 RSVD_31_22              :HF_BITS_10;  /* [31:22]        ro         */
    } SENT_SAM_CH;

    /* 0x1c*/
    uint32 zReserved;
    } SENT_CFG0[HF_SIZE_4];

    uint32 zReserved0x80[HF_SIZE_96];
    /* 0x200*/
    struct {
    struct {
           uint32 FTS                     :HF_BITS_32;  /* [31:0]         ro         */
    } SENT_FTS_CH;

    /* 0x204*/
    struct {
           uint32 CPL                     :HF_BITS_19;  /* [18:0]         ro         */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]        ro         */
    } SENT_CPL_CH;

    /* 0x208*/
    struct {
           uint32 FDL                     :HF_BITS_24;  /* [23:0]         ro         */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } SENT_FDL_CH;

    /* 0x20C*/
    struct {
           uint32 FND                     :HF_BITS_24;  /* [23:0]         ro         */
           uint32 FCRC                    : HF_BITS_4;  /* [27:24]        ro         */
           uint32 FSAC                    : HF_BITS_4;  /* [31:28]        ro         */
    } SENT_FD_CH;

    /* 0x210*/
    struct {
           uint32 STS                     :HF_BITS_32;  /* [31:0]         ro         */
    } SENT_STS_CH;

    /* 0x214*/
    struct {
           uint32 IDAD                    :HF_BITS_20;  /* [19:0]         ro         */
           uint32 SMCB                    : HF_BITS_1;  /* [20]           ro         */
           uint32 SCRC                    : HF_BITS_6;  /* [26:21]        ro         */
           uint32 RSVD_31_27              : HF_BITS_5;  /* [31:27]        ro         */
    } SENT_SD_CH;

    /* 0x218-0x21c*/
    uint32 zReserved[HF_SIZE_2];
    } SENT_CFG1[HF_SIZE_4];

    uint32 zReserved0x280[HF_SIZE_96];

    /* 0x400*/
    struct {
    struct {
           uint32 FTSMR                   :HF_BITS_32;  /* [31:0]         ro         */
    } SENT_FTSMR_CH;

    /* 0x404*/
    struct {
           uint32 CPLMR                   :HF_BITS_19;  /* [18:0]         ro         */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]        ro         */
    } SENT_CPLMR_CH;

    /* 0x408*/
    struct {
           uint32 FDLMR                   :HF_BITS_24;  /* [23:0]         ro         */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } SENT_FDLMR_CH;

    /* 0x40C*/
    struct {
           uint32 FNDMR                   :HF_BITS_24;  /* [23:0]         ro         */
           uint32 FCRCMR                  : HF_BITS_4;  /* [27:24]        ro         */
           uint32 FSACMR                  : HF_BITS_4;  /* [31:28]        ro         */
    } SENT_FDMR_CH;

    /* 0x410*/
    struct {
           uint32 STSMR                   :HF_BITS_32;  /* [31:0]         ro         */
    } SENT_STSMR_CH;

    /* 0x414*/
    struct {
           uint32 IDADMR                  :HF_BITS_20;  /* [19:0]         ro         */
           uint32 SMCBMR                  : HF_BITS_1;  /* [20]           ro         */
           uint32 SCRCMR                  : HF_BITS_6;  /* [26:21]        ro         */
           uint32 RSVD_31_27              : HF_BITS_5;  /* [31:27]        ro         */
    } SENT_SDMR_CH;

    uint32 zReserved[HF_SIZE_2];

    } SENT_CFG2[HF_SIZE_4];

    uint32 zReserved0x480[HF_SIZE_96];

    /* 0x600*/
    struct {
           uint32 MOEN                    : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 TSCEN                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 TSCOIEN                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_7_4                : HF_BITS_4;  /* [7:4]          ro         */
           uint32 TSP                     : HF_BITS_7;  /* [14:8]         r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]           ro         */
           uint32 REGLOCK                 : HF_BITS_2;  /* [17:16]        ro         */
           uint32 TSCOF                   : HF_BITS_1;  /* [18]           w1c        */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]        ro         */
    } SENT_GLB_CTRL;

    /* 0x604*/
    struct {
           uint32 SKEY                    :HF_BITS_32;  /* [31:0]         worz       */
    } SENT_LOCK_KEY;

};    /*sent_reg*/

struct Reg_Sent_W {
    /* 0x00*/
    struct {
    uint32 SENT_CKDIV_CH;
    /* 0x04*/
    uint32 SENT_CFG_CH;
    /* 0x08*/
    uint32 SENT_TMOT_CNT_CH;
    /* 0x0C*/
    uint32 SENT_FLT_NUM_CH;
    /* 0x10*/
    uint32 SENT_SPC_CFG_CH;
    /* 0x14*/
    uint32 SENT_INTCTRL_CH;
    /* 0x18*/
    uint32 SENT_SAM_CH;
    /* 0x1C*/
    uint32 zReserved;
    } SENT_CFG0[HF_SIZE_4];

    uint32 zReserved0x80[HF_SIZE_96];

    struct {
    /* 0x200*/
    uint32 SENT_FTS_CH;
    /* 0x204*/
    uint32 SENT_CPL_CH;
    /* 0x208*/
    uint32 SENT_FDL_CH;
    /* 0x20C*/
    uint32 SENT_FD_CH;
    /* 0x210*/
    uint32 SENT_STS_CH;
    /* 0x214*/
    uint32 SENT_SD_CH;
    /* 0x218-0x21c*/
    uint32 zReserved[HF_SIZE_2];
    } SENT_CFG1[HF_SIZE_4];

    uint32 zReserved0x280[HF_SIZE_96];

    struct {
    /* 0x400*/
    uint32 SENT_FTSMR_CH;
    /* 0x404*/
    uint32 SENT_CPLMR_CH;
    /* 0x408*/
    uint32 SENT_FDLMR_CH;
    /* 0x40C*/
    uint32 SENT_FDMR_CH;
    /* 0x410*/
    uint32 SENT_STSMR_CH;
    /* 0x414*/
    uint32 SENT_SDMR_CH;
    /* 0x418-0x41c*/
    uint32 zReserved[HF_SIZE_2];
    } SENT_CFG2[HF_SIZE_4];

    uint32 zReserved0x480[HF_SIZE_96];
    /* 0x600*/
    uint32 SENT_GLB_CTRL;
    /* 0x604*/
    uint32 SENT_LOCK_KEY;
};    /*sent_reg*/

typedef volatile struct Reg_Sent_Bf Reg_Sent_BfType;
typedef volatile struct Reg_Sent_W Reg_Sent_WType;

struct Reg_Seru_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 CRPAR_INT_EN            : HF_BITS_1;  /* [0]            r/w        */
           uint32 RSVD_3_1                : HF_BITS_3;  /* [3:1]          ro         */
           uint32 EOUT_PS                 : HF_BITS_1;  /* [4]            r/w        */
           uint32 EOUT0_IO_EN             : HF_BITS_1;  /* [5]            r/w        */
           uint32 EOUT1_IO_EN             : HF_BITS_1;  /* [6]            r/w        */
           uint32 FFI_EN                  : HF_BITS_1;  /* [7]            r/w        */
           uint32 CFG_MODE                : HF_BITS_1;  /* [8]            r          */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         r          */
    } SERU_CSR;

    /* 0xC*/
    struct {
           uint32 S_CRPAR_ERR             : HF_BITS_1;  /* [0]            r/w1c      */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } SERU_INTF;

    /* 0x10*/
    struct {
           uint32 KEY                     :HF_BITS_32;  /* [31:0]         wo         */
    } SERU_CFG_KEY;

    /* 0x14*/
    struct {
           uint32 CH_FFI                  :HF_BITS_24;  /* [23:0]         r/w        */
           uint32 RSVD_31_24              :HF_BITS_8;   /* [31:24]        ro         */
    } SERU_CH_FFI;

    /* 0x18*/
    struct {
           uint32 SWERR_CH0               : HF_BITS_1;  /* [0]            r/w        */
           uint32 SWERR_CH1               : HF_BITS_1;  /* [1]            r/w        */
           uint32 SWERR_CH2               : HF_BITS_1;  /* [2]            r/w        */
           uint32 RSVD_31_3               :HF_BITS_29;  /* [31:3]         ro         */
    } SERU_SWERR_GNT;

    /* 0x1C*/
    struct {
           uint32 CH_FLAG                 :HF_BITS_24;  /* [23:0]         r/w1c      */
           uint32 RSVD_31_24              :HF_BITS_8;   /* [31:24]        ro         */
    } SERU_CH_FLAG;

    /* 0x20*/
    struct {
           uint32 CH_EN                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 CH_INT_CFG              : HF_BITS_1;  /* [1]            r/w        */
           uint32 CH_INT_TYP              : HF_BITS_1;  /* [2]            r/w        */
           uint32 CH_EOUT_CFG             : HF_BITS_1;  /* [3]            r/w        */
           uint32 CH_RESET_CFG            : HF_BITS_1;  /* [4]            r/w        */
           uint32 CH_RESET_TYP            : HF_BITS_1;  /* [5]            r/w        */
           uint32 CH_RESET_DLY            : HF_BITS_2;  /* [7:6]          r/w        */
           uint32 CH_FLAG                 : HF_BITS_1;  /* [8]            r/w1c      */
           uint32 RSVD_31_9               : HF_BITS_23; /* [31:9]         ro         */
    } SERU_CFG_CHn[HF_SIZE_24];

};    /*seru_reg*/

struct Reg_Seru_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 SERU_CSR;
    /* 0xC*/
    uint32 SERU_INTF;
    /* 0x10*/
    uint32 SERU_CFG_KEY;
    /* 0x14*/
    uint32 SERU_CH_FFI;
    /* 0x18*/
    uint32 SERU_SWERR_GNT;
    /* 0x1C*/
    uint32 SERU_CH_FLAG;
    /* 0x20*/
    uint32 SERU_CFG_CHn[HF_SIZE_24];
};    /*seru_reg*/

typedef volatile struct Reg_Seru_Bf Reg_Seru_BfType;
typedef volatile struct Reg_Seru_W Reg_Seru_WType;

struct Reg_Smpu_Bf {
    uint8 zReserved0x00[HF_SIZE_4];   /*pad 0x00 - 03*/

    /* 0x04*/
    struct {
           uint32 S0ERR                   : HF_BITS_1;  /* [0]            w1c        */
           uint32 S1ERR                   : HF_BITS_1;  /* [1]            w1c        */
           uint32 S2ERR                   : HF_BITS_1;  /* [2]            w1c        */
           uint32 S3ERR                   : HF_BITS_1;  /* [3]            w1c        */
           uint32 S4ERR                   : HF_BITS_1;  /* [4]            w1c        */
           uint32 S5ERR                   : HF_BITS_1;  /* [5]            w1c        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 GLBEN                   : HF_BITS_1;  /* [8]            rw         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]                    */
    } SMPU_CS;

    uint8 zReserved0x08[HF_SIZE_8];   /*pad 0x08 - 0F*/

    /* 0x10*/
    struct {
           uint32 EADDR                   :HF_BITS_32;  /* [31:0]         ro         */
    } SMPU_S_EA[HF_SIZE_6];

    uint8 zReserved0x28[HF_SIZE_8];   /*pad 0x28 - 2F*/

    /* 0x30*/
    struct {
           uint32 EMRC                    :HF_BITS_32;  /* [31:0]         ro         */
    } SMPU_S_EMRC[HF_SIZE_6];

    uint8 zReserved0x48[HF_SIZE_8];   /*pad 0x48 - 4F*/

    /* 0x50*/
    struct {
           uint32 RSVD_7_0                : HF_BITS_8;  /* [7:0]          ro         */
           uint32 EMN                     : HF_BITS_8;  /* [15:8]         ro         */
           uint32 EATTR                   : HF_BITS_1;  /* [16]           ro         */
           uint32 EUS                     : HF_BITS_1;  /* [17]           ro         */
           uint32 ERW                     : HF_BITS_1;  /* [18]           ro         */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]        ro         */
    } SMPU_S_ES[HF_SIZE_6];

    uint8 zReserved0x068[HF_SIZE_152];   /*pad 0x068 - 0FF*/

    /* 0x100*/
    struct {
    struct {
           uint32 RSVD_4_0                : HF_BITS_5;  /* [4:0]          rw         */
           uint32 SADDR                   :HF_BITS_27;  /* [31:5]         rw         */
    } W0;

    /* 0x104*/
    struct {
           uint32 RSVD_4_0                : HF_BITS_5;  /* [4:0]          rw         */
           uint32 EADDR                   :HF_BITS_27;  /* [31:5]         rw         */
    } W1;

    /* 0x108*/
    struct {
           uint32 M0UX                    : HF_BITS_1;  /* [0]            rw         */
           uint32 M0UW                    : HF_BITS_1;  /* [1]            rw         */
           uint32 M0UR                    : HF_BITS_1;  /* [2]            rw         */
           uint32 M0SM                    : HF_BITS_2;  /* [4:3]          rw         */
           uint32 RSVD_5                  : HF_BITS_1;  /* [5]            rw         */
           uint32 M1UX                    : HF_BITS_1;  /* [6]            rw         */
           uint32 M1UW                    : HF_BITS_1;  /* [7]            rw         */
           uint32 M1UR                    : HF_BITS_1;  /* [8]            rw         */
           uint32 M1SM                    : HF_BITS_2;  /* [10:9]         rw         */
           uint32 RSVD_11                 : HF_BITS_1;  /* [11]           rw         */
           uint32 M2UX                    : HF_BITS_1;  /* [12]           rw         */
           uint32 M2UW                    : HF_BITS_1;  /* [13]           rw         */
           uint32 M2UR                    : HF_BITS_1;  /* [14]           rw         */
           uint32 M2SM                    : HF_BITS_2;  /* [16:15]        rw         */
           uint32 RSVD_17                 : HF_BITS_1;  /* [17]           rw         */
           uint32 M3UX                    : HF_BITS_1;  /* [18]           rw         */
           uint32 M3UW                    : HF_BITS_1;  /* [19]           rw         */
           uint32 M3UR                    : HF_BITS_1;  /* [20]           rw         */
           uint32 M3SM                    : HF_BITS_2;  /* [22:21]        rw         */
           uint32 RSVD_31_23              : HF_BITS_9;  /* [31:23]        ro         */
    } W2;

    /* 0x10C*/
    struct {
           uint32 RSVD_15_0               :HF_BITS_16;  /* [15:0]         ro         */
           uint32 EN                      : HF_BITS_1;  /* [16]           rw         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } W3;
    } SMPU_MRC[HF_SIZE_16];

};    /*smpu_reg*/

struct Reg_Smpu_W {
    uint8 zReserved0x00[HF_SIZE_4];   /*pad 0x00 - 03*/
    /* 0x04*/
    uint32 SMPU_CS;
    uint8 zReserved0x08[HF_SIZE_8];   /*pad 0x08 - 0F*/

    /* 0x10*/
    uint32 SMPU_S_EA[HF_SIZE_6];
    uint8 zReserved0x28[HF_SIZE_8];   /*pad 0x28 - 2F*/
    /* 0x30*/
    uint32 SMPU_S_EMRC[HF_SIZE_6];
    uint8 zReserved0x48[HF_SIZE_8];   /*pad 0x48 - 4F*/
    /* 0x50*/
    uint32 SMPU_S_ES[HF_SIZE_6];
    uint8 zReserved0x068[HF_SIZE_152];   /*pad 0x068 - 0FF*/

    /* 0x100*/
    struct {
    uint32 W0;
    /* 0x104*/
    uint32 W1;
    /* 0x108*/
    uint32 W2;
    /* 0x10C*/
    uint32 W3;
    } SMPU_MRC[HF_SIZE_16];
};    /*smpu_reg*/

typedef volatile struct Reg_Smpu_Bf Reg_Smpu_BfType;
typedef volatile struct Reg_Smpu_W Reg_Smpu_WType;

struct Reg_Spi_Bf {
    /* 0x00*/
    struct {
           uint32 RSVD_30_0               :HF_BITS_31;  /* [30:0]         ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           rw         */
    } SPI_WPR;

    /* 0x04*/
    struct {
           uint32 SPI_EN                  : HF_BITS_1;  /* [0]            rw         */
           uint32 FRF                     : HF_BITS_2;  /* [2:1]          rw         */
           uint32 RSVD_4_3                : HF_BITS_2;  /* [4:3]          ro         */
           uint32 MASTER_MODE             : HF_BITS_1;  /* [5]            rw         */
           uint32 TXFCLR                  : HF_BITS_1;  /* [6]            wo         */
           uint32 RXFCLR                  : HF_BITS_1;  /* [7]            wo         */
           uint32 PCSPOL                  : HF_BITS_4;  /* [11:8]         rw         */
           uint32 RSVD_16_12              : HF_BITS_5;  /* [16:12]        ro         */
           uint32 PINSEL                  : HF_BITS_2;  /* [18:17]        rw         */
           uint32 RSVD_31_19              : HF_BITS_13; /* [31:19]        ro         */
    } SPI_CTRLR0;

    /* 0x08*/
    struct {
           uint32 CLKSRC                  : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_1                  : HF_BITS_1;  /* [1]            ro         */
           uint32 SAMPLE_POINT            : HF_BITS_5;  /* [6:2]          rw         */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 TRIGEN                  : HF_BITS_2;  /* [9:8]          rw         */
           uint32 CALIB_EN                : HF_BITS_1;  /* [10]           rw         */
           uint32 CALIB_SEL               : HF_BITS_1;  /* [11]           rw         */
           uint32 CONTI_SCK               : HF_BITS_1;  /* [12]           rw         */
           uint32 RSVD_25_13              :HF_BITS_13;  /* [25:13]        ro         */
           uint32 CONTI_MODE              : HF_BITS_1;  /* [26]           rw         */
           uint32 TRI_TXD                 : HF_BITS_1;  /* [27]           rw         */
           uint32 RSVD_31_28              : HF_BITS_4;  /* [31:28]        ro         */
    } SPI_CTRLR1;

    /* 0xc*/
    struct {
           uint32 TXFTLR                  : HF_BITS_2;  /* [1:0]          rw         */
           uint32 RSVD_7_2                : HF_BITS_6;  /* [7:2]          ro         */
           uint32 RXFTLR                  : HF_BITS_2;  /* [9:8]          rw         */
           uint32 RSVD_15_10              : HF_BITS_6;  /* [15:10]        ro         */
           uint32 TX_FIFO_COUNT           : HF_BITS_3;  /* [18:16]        ro         */
           uint32 RSVD_23_19              : HF_BITS_5;  /* [23:19]        ro         */
           uint32 RX_FIFO_COUNT           : HF_BITS_3;  /* [26:24]        ro         */
           uint32 RSVD_31_27              : HF_BITS_5;  /* [31:27]        ro         */
    } SPI_FTLR;

    /* 0x10*/
    struct {
           uint32 DMA_EN                  : HF_BITS_2;  /* [1:0]          rw         */
           uint32 RSVD_15_2               :HF_BITS_14;  /* [15:2]         ro         */
           uint32 DMATDL                  : HF_BITS_2;  /* [17:16]        rw         */
           uint32 RSVD_23_18              : HF_BITS_6;  /* [23:18]        ro         */
           uint32 DMARDL                  : HF_BITS_2;  /* [25:24]        rw         */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]        ro         */
    } SPI_DMACR;

    /* 0x14*/
    struct {
           uint32 BUSY                    : HF_BITS_1;  /* [0]            ro         */
           uint32 TXF                     : HF_BITS_1;  /* [1]            ro         */
           uint32 TXE                     : HF_BITS_1;  /* [2]            ro         */
           uint32 RXE                     : HF_BITS_1;  /* [3]            ro         */
           uint32 RXF                     : HF_BITS_1;  /* [4]            ro         */
           uint32 EOJ                     : HF_BITS_1;  /* [5]            ro         */
           uint32 TXO                     : HF_BITS_1;  /* [6]            ro         */
           uint32 TXU                     : HF_BITS_1;  /* [7]            ro         */
           uint32 RXO                     : HF_BITS_1;  /* [8]            ro         */
           uint32 RXU                     : HF_BITS_1;  /* [9]            ro         */
           uint32 RSVD_10                 : HF_BITS_1;  /* [10]           ro         */
           uint32 SS_ERR                  : HF_BITS_1;  /* [11]           ro         */
           uint32 TX_AEMPTY               : HF_BITS_1;  /* [12]           ro         */
           uint32 RX_AFULL                : HF_BITS_1;  /* [13]           ro         */
           uint32 CALIBDONE               : HF_BITS_1;  /* [14]           ro         */
           uint32 FRAME_TXERR             : HF_BITS_1;  /* [15]           ro         */
           uint32 CALIB_ERR               : HF_BITS_1;  /* [16]           ro         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } SPI_SR;

    /* 0x18*/
    struct {
           uint32 TXAEIE                  : HF_BITS_1;  /* [0]            rw         */
           uint32 RXAFIE                  : HF_BITS_1;  /* [1]            rw         */
           uint32 TXOIE                   : HF_BITS_1;  /* [2]            rw         */
           uint32 RXUIE                   : HF_BITS_1;  /* [3]            rw         */
           uint32 ERRIE                   : HF_BITS_1;  /* [4]            rw         */
           uint32 EOJIE                   : HF_BITS_1;  /* [5]            rw         */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]         ro         */
    } SPI_IER;

    /* 0x1c*/
    struct {
           uint32 TXOCLR                  : HF_BITS_1;  /* [0]            wo         */
           uint32 RXUCLR                  : HF_BITS_1;  /* [1]            wo         */
           uint32 RXOCLR                  : HF_BITS_1;  /* [2]            wo         */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]            ro         */
           uint32 TXUCLR                  : HF_BITS_1;  /* [4]            wo         */
           uint32 SSERRCLR                : HF_BITS_1;  /* [5]            wo         */
           uint32 EOJCLR                  : HF_BITS_1;  /* [6]            wo         */
           uint32 CALIBDONECLR            : HF_BITS_1;  /* [7]            wo         */
           uint32 FRTXERRCLR              : HF_BITS_1;  /* [8]            wo         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } SPI_ICR;

    /* 0x20*/
    struct {
           uint32 TX_FNUM                 : HF_BITS_8;  /* [7:0]          rw         */
           uint32 RSVD_15_8               : HF_BITS_8;  /* [15:8]         ro         */
           uint32 RX_FNUM                 : HF_BITS_8;  /* [23:16]        rw         */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } SPI_TFNR;

    /* 0x24*/
    struct {
    struct {
           uint32 SS2SS                   : HF_BITS_8;  /* [7:0]          rw         */
           uint32 CK2CK                   : HF_BITS_8;  /* [15:8]         rw         */
           uint32 CK2SS                   : HF_BITS_4;  /* [19:16]        rw         */
           uint32 SS2CK                   : HF_BITS_4;  /* [23:20]        rw         */
           uint32 PRESC                   : HF_BITS_8;  /* [31:24]        rw         */
    } SPI_TXDLYR;

    /* 0x28*/
    struct {
           uint32 DFS                     : HF_BITS_5;  /* [4:0]          rw         */
           uint32 RSVD_12_5               : HF_BITS_8;  /* [12:5]         ro         */
           uint32 SCPH                    : HF_BITS_1;  /* [13]           rw         */
           uint32 SCPOL                   : HF_BITS_1;  /* [14]           rw         */
           uint32 TXDIR                   : HF_BITS_1;  /* [15]           rw         */
           uint32 BAUD_RATE               : HF_BITS_8;  /* [23:16]        rw         */
           uint32 SLVSEL                  : HF_BITS_4;  /* [27:24]        rw         */
           uint32 RSVD_31_28              : HF_BITS_4;  /* [31:28]        ro         */
    } SPI_TXATTR;
    } SPI_DLY_AND_ATT[HF_SIZE_4];
 

    /* 0x44*/
    struct {
           uint32 TDR                     :HF_BITS_32;  /* [31:0]         wo         */
    } SPI_TDR;

    /* 0x48*/
    struct {
           uint32 RDR                     :HF_BITS_32;  /* [31:0]         ro         */
    } SPI_RDR;

    /* 0x4C*/
    struct {
           uint32 PRESC_VAL_GEN           : HF_BITS_8;  /* [7:0]          ro         */
           uint32 BAUD_RATE_GEN           : HF_BITS_8;  /* [15:8]         ro         */
           uint32 RSVD_23_16              : HF_BITS_8;  /* [23:16]        ro         */
           uint32 SAMPLE_POINT_GEN        : HF_BITS_5;  /* [28:24]        ro         */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } SPI_CALIB;

};    /*spi_reg*/

struct Reg_Spi_W {
    /* 0x00*/
    uint32 SPI_WPR;
    /* 0x04*/
    uint32 SPI_CTRLR0;
    /* 0x08*/
    uint32 SPI_CTRLR1;
    /* 0xc*/
    uint32 SPI_FTLR;
    /* 0x10*/
    uint32 SPI_DMACR;
    /* 0x14*/
    uint32 SPI_SR;
    /* 0x18*/
    uint32 SPI_IER;
    /* 0x1c*/
    uint32 SPI_ICR;
    /* 0x20*/
    uint32 SPI_TFNR;
    /* 0x24*/
    struct {
    uint32 SPI_TXDLYR;
    /* 0x28*/
    uint32 SPI_TXATTR;
    } SPI_DLY_AND_ATT[HF_SIZE_4];
    
    /* 0x44*/
    uint32 SPI_TDR;
    /* 0x48*/
    uint32 SPI_RDR;
    /* 0x4C*/
    uint32 SPI_CALIB;
};    /*spi_reg*/

typedef volatile struct Reg_Spi_Bf Reg_Spi_BfType;
typedef volatile struct Reg_Spi_W Reg_Spi_WType;

struct Reg_Srmc_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x08*/
    struct {
           uint32 WAKEUP                  : HF_BITS_1;  /* [0]            ro         */
           uint32 LVD                     : HF_BITS_1;  /* [1]            ro         */
           uint32 LOC                     : HF_BITS_1;  /* [2]            ro         */
           uint32 LOL                     : HF_BITS_1;  /* [3]            ro         */
           uint32 OOT                     : HF_BITS_1;  /* [4]            ro         */
           uint32 WDOG                    : HF_BITS_1;  /* [5]            ro         */
           uint32 PIN                     : HF_BITS_1;  /* [6]            ro         */
           uint32 POR                     : HF_BITS_1;  /* [7]            ro         */
           uint32 JTAG                    : HF_BITS_1;  /* [8]            ro         */
           uint32 LOCKUP                  : HF_BITS_1;  /* [9]            ro         */
           uint32 SW                      : HF_BITS_1;  /* [10]           ro         */
           uint32 ADM_AP                  : HF_BITS_1;  /* [11]           ro         */
           uint32 SERU_COLD               : HF_BITS_1;  /* [12]           ro         */
           uint32 SERU_SYS                : HF_BITS_1;  /* [13]           ro         */
           uint32 RSVD_14                 : HF_BITS_1;  /* [14]           ro         */
           uint32 SACKERR                 : HF_BITS_1;  /* [15]           ro         */
           uint32 SLVW                    : HF_BITS_1;  /* [16]           ro         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } SRMC_SRS;

    /* 0x0C*/
    struct {
           uint32 RSTFLTSRW               : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSTFLTSS                : HF_BITS_1;  /* [2]            r/w        */
           uint32 RSVD_7_3                : HF_BITS_5;  /* [7:3]          ro         */
           uint32 RSTFLTSEL               : HF_BITS_5;  /* [12:8]         r/w        */
           uint32 RSVD_30_13              :HF_BITS_18;  /* [30:13]        r          */
           uint32 LOCKUP_RST_EN           : HF_BITS_1;  /* [31]           r/w        */
    } SRMC_CTRL;

    uint8 zReserved0x010[HF_SIZE_8];   /*pad 0x010 - 017*/

    /* 0x18*/
    struct {
           uint32 SWAKEUP                 : HF_BITS_1;  /* [0]            w1c        */
           uint32 SLVD                    : HF_BITS_1;  /* [1]            w1c        */
           uint32 SLOC                    : HF_BITS_1;  /* [2]            w1c        */
           uint32 SLOL                    : HF_BITS_1;  /* [3]            w1c        */
           uint32 OOT                     : HF_BITS_1;  /* [4]            w1c        */
           uint32 SWDOG                   : HF_BITS_1;  /* [5]            w1c        */
           uint32 SPIN                    : HF_BITS_1;  /* [6]            w1c        */
           uint32 SPOR                    : HF_BITS_1;  /* [7]            w1c        */
           uint32 JTAG                    : HF_BITS_1;  /* [8]            w1c        */
           uint32 SLOCKUP                 : HF_BITS_1;  /* [9]            w1c        */
           uint32 SSW                     : HF_BITS_1;  /* [10]           w1c        */
           uint32 SADM_AP                 : HF_BITS_1;  /* [11]           w1c        */
           uint32 SSERU_COLD              : HF_BITS_1;  /* [12]           w1c        */
           uint32 SSERU_SYS               : HF_BITS_1;  /* [13]           w1c        */
           uint32 RSVD_14                 : HF_BITS_1;  /* [14]           ro         */
           uint32 SSACKERR                : HF_BITS_1;  /* [15]           w1c        */
           uint32 SLVW                    : HF_BITS_1;  /* [16]           w1c        */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } SRMC_SSRS;

    /* 0x1C*/
    struct {
           uint32 DELAY                   : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 LOC                     : HF_BITS_1;  /* [2]            r/w        */
           uint32 LOL                     : HF_BITS_1;  /* [3]            r/w        */
           uint32 OOT                     : HF_BITS_1;  /* [4]            r/w        */
           uint32 WDOG                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 PIN                     : HF_BITS_1;  /* [6]            r/w        */
           uint32 GIE                     : HF_BITS_1;  /* [7]            r/w        */
           uint32 JTAG                    : HF_BITS_1;  /* [8]            r/w        */
           uint32 LOCKUP                  : HF_BITS_1;  /* [9]            r/w        */
           uint32 SW                      : HF_BITS_1;  /* [10]           r/w        */
           uint32 RSVD_11                 : HF_BITS_1;  /* [11]           ro         */
           uint32 SERU_COLD               : HF_BITS_1;  /* [12]           r/w        */
           uint32 SERU_SYS                : HF_BITS_1;  /* [13]           r/w        */
           uint32 RSVD_14                 : HF_BITS_1;  /* [14]           ro         */
           uint32 SACKERR                 : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } SRMC_SRIE;

    /* 0x20*/
    struct {
           uint32 APD                     : HF_BITS_1;  /* [0]            r/w        */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } SRMC_PMPROT;

    /* 0x24*/
    struct {
           uint32 DSMC                    : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 RSVD_7_2                : HF_BITS_6;  /* [7:2]          ro         */
           uint32 DSMACKTMO               : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } SRMC_PMCTRL;

    /* 0x28*/
    struct {
           uint32 PMSTAT                  : HF_BITS_4;  /* [3:0]          ro         */
           uint32 RSVD_7_4                : HF_BITS_4;  /* [7:4]          ro         */
           uint32 DSMABORT                : HF_BITS_1;  /* [8]            ro         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } SRMC_PMSTAT;

    /* 0x2C*/
    struct {
           uint32 WUPSRC_EN2_0            : HF_BITS_3;  /* [2:0]          r/w        */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]            ro         */
           uint32 WUPSRC_EN15_4           :HF_BITS_12;  /* [15:4]         r/w        */
           uint32 WUPSRC_PL2_0            : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 RSVD_19                 : HF_BITS_1;  /* [19]           ro         */
           uint32 WUPSRC_PL15_4           :HF_BITS_12;  /* [31:20]        r/w        */
    } SRMC_DSMWUPC1;

    /* 0x30*/
    struct {
           uint32 WUPSRC_EN23_16          : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_15_8               : HF_BITS_8;  /* [15:8]         ro         */
           uint32 WUPSRC_PL23_16          : HF_BITS_8;  /* [23:16]        r/w        */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } SRMC_DSMWUPC2;

    /* 0x34*/
    struct {
           uint32 WUPS_2_0                : HF_BITS_3;  /* [2:0]         w1c        */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]           ro         */
           uint32 WUPS_23_4               :HF_BITS_20;  /* [23:4]        w1c        */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]       ro         */
    } SRMC_DSMWUPS;

};    /*srmc_reg*/

struct Reg_Srmc_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x08*/
    uint32 SRMC_SRS;
    /* 0x0C*/
    uint32 SRMC_CTRL;
    uint8 zReserved0x010[HF_SIZE_8];   /*pad 0x010 - 017*/

    /* 0x18*/
    uint32 SRMC_SSRS;
    /* 0x1C*/
    uint32 SRMC_SRIE;
    /* 0x20*/
    uint32 SRMC_PMPROT;
    /* 0x24*/
    uint32 SRMC_PMCTRL;
    /* 0x28*/
    uint32 SRMC_PMSTAT;
    /* 0x2C*/
    uint32 SRMC_DSMWUPC1;
    /* 0x30*/
    uint32 SRMC_DSMWUPC2;
    /* 0x34*/
    uint32 SRMC_DSMWUPS;
};    /*srmc_reg*/

typedef volatile struct Reg_Srmc_Bf Reg_Srmc_BfType;
typedef volatile struct Reg_Srmc_W Reg_Srmc_WType;

struct Reg_Stim_Bf {
    uint8 zReserved0x00[HF_SIZE_4];   /*pad 0x00 - 03*/

    /* 0x04*/
    struct {
           uint32 CNT                     :HF_BITS_32;  /* [31:0]         ro         */
    } STIM_CNT[HF_SIZE_4];

    /* 0x14*/
    struct {
           uint32 CV                      :HF_BITS_32;  /* [31:0]         r/w        */
    } STIM_CV[HF_SIZE_4];

    /* 0x24*/
    struct {
           uint32 CLKS                    : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 PSDIV                   : HF_BITS_4;  /* [5:2]          r/w        */
           uint32 PSEN                    : HF_BITS_1;  /* [6]            r/w        */
           uint32 POL                     : HF_BITS_1;  /* [7]            r/w        */
           uint32 PSRC                    : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 MODE                    : HF_BITS_1;  /* [10]           r/w        */
           uint32 RSTDIS                  : HF_BITS_1;  /* [11]           r/w        */
           uint32 DMAE                    : HF_BITS_1;  /* [12]           r/w        */
           uint32 IE                      : HF_BITS_1;  /* [13]           r/w        */
           uint32 EN                      : HF_BITS_1;  /* [14]           r/w        */
           uint32 FLAG                    : HF_BITS_1;  /* [15]           w1c        */
           uint32 RSVD_31_16              : HF_BITS_16; /* [31:16]        ro         */
    } STIM_SC[HF_SIZE_4];
};    /*stim_reg*/

struct Reg_Stim_W {
    uint8 zReserved0x00[HF_SIZE_4];   /*pad 0x00 - 03*/
    /* 0x04*/
    uint32 STIM_CNT[HF_SIZE_4];
    /* 0x14*/
    uint32 STIM_CV[HF_SIZE_4];
    /* 0x24*/
    uint32 STIM_SC[HF_SIZE_4];
};    /*stim_reg*/

typedef volatile struct Reg_Stim_Bf Reg_Stim_BfType;
typedef volatile struct Reg_Stim_W Reg_Stim_WType;

struct Reg_Tdg_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 TDGEN                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 RSVD_3_1                : HF_BITS_3;  /* [3:1]          ro         */
           uint32 TRIGS                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 CNTMD                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 CLRMD                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 PRES                    : HF_BITS_3;  /* [10:8]         r/w        */
           uint32 RSVD_15_11              : HF_BITS_5;  /* [15:11]        ro         */
           uint32 CFGUP                   : HF_BITS_1;  /* [16]           r/w        */
           uint32 SWTRG                   : HF_BITS_1;  /* [17]           wo         */
           uint32 RSVD_19_18              : HF_BITS_2;  /* [19:18]        ro         */
           uint32 UPMD                    : HF_BITS_2;  /* [21:20]        r/w        */
           uint32 RSVD_30_22              : HF_BITS_9;  /* [30:22]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } TDG_CTRL1;

    /* 0xC*/
    struct {
           uint32 CDO0IE                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 CDO1IE                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 CDO2IE                  : HF_BITS_1;  /* [2]            r/w        */
           uint32 CDO3IE                  : HF_BITS_1;  /* [3]            r/w        */
           uint32 CDO4IE                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 CDO5IE                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 CDO6IE                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 ERRIE                   : HF_BITS_1;  /* [8]            r/w        */
           uint32 RSVD_15_9               : HF_BITS_7;  /* [15:9]         ro         */
           uint32 CH0E                    : HF_BITS_1;  /* [16]           r/w        */
           uint32 CH1E                    : HF_BITS_1;  /* [17]           r/w        */
           uint32 CH2E                    : HF_BITS_1;  /* [18]           r/w        */
           uint32 CH3E                    : HF_BITS_1;  /* [19]           r/w        */
           uint32 CH4E                    : HF_BITS_1;  /* [20]           r/w        */
           uint32 CH5E                    : HF_BITS_1;  /* [21]           r/w        */
           uint32 CH6E                    : HF_BITS_1;  /* [22]           r/w        */
           uint32 RSVD_30_23              : HF_BITS_8;  /* [30:23]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } TDG_CTRL2;

    /* 0x10*/
    struct {
           uint32 CDO0IF                  : HF_BITS_1;  /* [0]            w1c        */
           uint32 CDO1IF                  : HF_BITS_1;  /* [1]            w1c        */
           uint32 CDO2IF                  : HF_BITS_1;  /* [2]            w1c        */
           uint32 CDO3IF                  : HF_BITS_1;  /* [3]            w1c        */
           uint32 CDO4IF                  : HF_BITS_1;  /* [4]            w1c        */
           uint32 CDO5IF                  : HF_BITS_1;  /* [5]            w1c        */
           uint32 CDO6IF                  : HF_BITS_1;  /* [6]            w1c        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 ERRIF                   : HF_BITS_1;  /* [8]            w1c        */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } TDG_STAT;

    /* 0x14*/
    struct {
           uint32 MOD                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } TDG_MOD;

    /* 0x18*/
    struct {
           uint32 CNT                     :HF_BITS_16;  /* [15:0]         ro         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } TDG_CNT;

    /* 0x1C*/
    struct {
    struct {
           uint32 RSVD_7_0                : HF_BITS_8;  /* [7:0]                     */
           uint32 DO0E                    : HF_BITS_1;  /* [8]            r/w        */
           uint32 DO1E                    : HF_BITS_1;  /* [9]            r/w        */
           uint32 DO2E                    : HF_BITS_1;  /* [10]           r/w        */
           uint32 DO3E                    : HF_BITS_1;  /* [11]           r/w        */
           uint32 DO4E                    : HF_BITS_1;  /* [12]           r/w        */
           uint32 DO5E                    : HF_BITS_1;  /* [13]           r/w        */
           uint32 DO6E                    : HF_BITS_1;  /* [14]           r/w        */
           uint32 DO7E                    : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_30_16              :HF_BITS_15;  /* [30:16]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } TDG_CHnCTRL;

    /* 0x20*/
    struct {
           uint32 DOOFS                  :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } TDG_CHnDOOFS[HF_SIZE_8];


    /* 0x40*/
    struct {
           uint32 CDOINTDLY               :HF_BITS_10;  /* [9:0]          r/w        */
           uint32 RSVD_15_10              : HF_BITS_6;  /* [15:10]        ro         */
           uint32 LDCO                    : HF_BITS_1;  /* [16]           ro         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        ro         */
    } TDG_CHnCDOINTDLY;
    } TDG_CHCFG[HF_SIZE_7];

};    /*tdg_reg*/

struct Reg_Tdg_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 TDG_CTRL1;
    /* 0xC*/
    uint32 TDG_CTRL2;
    /* 0x10*/
    uint32 TDG_STAT;
    /* 0x14*/
    uint32 TDG_MOD;
    /* 0x18*/
    uint32 TDG_CNT;
    /* 0x1C*/
    struct {
    uint32 TDG_CHnCTRL;
    /* 0x20*/
    uint32 TDG_CHnDOOFS[HF_SIZE_8];

    /* 0x40*/
    uint32 TDG_CHnCDOINTDLY;
    } TDG_CHCFG[HF_SIZE_7];
};    /*tdg_reg*/

typedef volatile struct Reg_Tdg_Bf Reg_Tdg_BfType;
typedef volatile struct Reg_Tdg_W Reg_Tdg_WType;

struct Reg_Tim_Bf {
    /* 0x00*/
    struct {
           uint32 CKSRC                   : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 PSDIV                   : HF_BITS_3;  /* [4:2]          r/w        */
           uint32 DBGM                    : HF_BITS_2;  /* [6:5]          r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]                       */
           uint32 GTBIN                   : HF_BITS_1;  /* [8]            r/w        */
           uint32 GTBOUT                  : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]                   */
    } TIM_TIMEBASE;

    /* 0x04*/
    struct {
           uint32 CNT                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_CNT;

    /* 0x08*/
    struct {
           uint32 CNTINIT                 :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_CNTINIT;

    /* 0x0C*/
    struct {
           uint32 MOD                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_MOD;

    /* 0x10*/
    struct {
           uint32 CHOE0                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 CHOE1                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 CHOE2                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 CHOE3                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 CHOE4                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 CHOE5                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 CHOE6                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 CHOE7                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 RLDIE                   : HF_BITS_1;  /* [8]            r/w        */
           uint32 TOIE                    : HF_BITS_1;  /* [9]            r/w        */
           uint32 CNTMODE                 : HF_BITS_1;  /* [10]           r/w        */
           uint32 INIT                    : HF_BITS_1;  /* [11]           w/o        */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]                   */
    } TIM_GLBCR;

    /* 0x14*/
    struct {
           uint32 CH0F                    : HF_BITS_1;  /* [0]            w0c        */
           uint32 CH1F                    : HF_BITS_1;  /* [1]            w0c        */
           uint32 CH2F                    : HF_BITS_1;  /* [2]            w0c        */
           uint32 CH3F                    : HF_BITS_1;  /* [3]            w0c        */
           uint32 CH4F                    : HF_BITS_1;  /* [4]            w0c        */
           uint32 CH5F                    : HF_BITS_1;  /* [5]            w0c        */
           uint32 CH6F                    : HF_BITS_1;  /* [6]            w0c        */
           uint32 CH7F                    : HF_BITS_1;  /* [7]            w0c        */
           uint32 RLDF                    : HF_BITS_1;  /* [8]            w0c        */
           uint32 TOF                     : HF_BITS_1;  /* [9]            w0c        */
           uint32 WPDIS                   : HF_BITS_1;  /* [10]           r/w        */
           uint32 RSVD_31_11              :HF_BITS_21;  /* [31:11]                   */
    } TIM_GLBSR;

    /* 0x18*/
    struct {
           uint32 ELS                     : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 CMS                     : HF_BITS_2;  /* [3:2]          r/w        */
           uint32 CHIE                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 CHF                     : HF_BITS_1;  /* [5]            w0c        */
           uint32 DMA                     : HF_BITS_1;  /* [6]            r/w        */
           uint32 ICRST                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 CHIS                    : HF_BITS_1;  /* [8]            r/o        */
           uint32 CHOS                    : HF_BITS_1;  /* [9]            r/o        */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]                   */
    } TIM_CMC[HF_SIZE_8];

    /* 0x38*/
    struct {
           uint32 CCV                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_CCV[HF_SIZE_8];

    /* 0x58*/
    struct {
           uint32 INIT0                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 INIT1                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 INIT2                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 INIT3                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 INIT4                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 INIT5                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 INIT6                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 INIT7                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 POL0                    : HF_BITS_1;  /* [8]            r/w        */
           uint32 POL1                    : HF_BITS_1;  /* [9]            r/w        */
           uint32 POL2                    : HF_BITS_1;  /* [10]           r/w        */
           uint32 POL3                    : HF_BITS_1;  /* [11]           r/w        */
           uint32 POL4                    : HF_BITS_1;  /* [12]           r/w        */
           uint32 POL5                    : HF_BITS_1;  /* [13]           r/w        */
           uint32 POL6                    : HF_BITS_1;  /* [14]           r/w        */
           uint32 POL7                    : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_OUTCR;

    /* 0x5C*/
    struct {
           uint32 CH0OC                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 CH1OC                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 CH2OC                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 CH3OC                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 CH4OC                   : HF_BITS_1;  /* [4]            r/w        */
           uint32 CH5OC                   : HF_BITS_1;  /* [5]            r/w        */
           uint32 CH6OC                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 CH7OC                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 CH0OCV                  : HF_BITS_1;  /* [8]            r/w        */
           uint32 CH1OCV                  : HF_BITS_1;  /* [9]            r/w        */
           uint32 CH2OCV                  : HF_BITS_1;  /* [10]           r/w        */
           uint32 CH3OCV                  : HF_BITS_1;  /* [11]           r/w        */
           uint32 CH4OCV                  : HF_BITS_1;  /* [12]           r/w        */
           uint32 CH5OCV                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 CH6OCV                  : HF_BITS_1;  /* [14]           r/w        */
           uint32 CH7OCV                  : HF_BITS_1;  /* [15]           r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_OUTSWCR;

    /* 0x60*/
    struct {
           uint32 FCTLEN0                 : HF_BITS_1;  /* [0]            r/w        */
           uint32 DTEN0                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 COMB0                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 SYNCEN0                 : HF_BITS_1;  /* [3]            r/w        */
           uint32 DECAPEN0                : HF_BITS_1;  /* [4]            r/w        */
           uint32 DECAP0                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]                     */
           uint32 FCTLEN1                 : HF_BITS_1;  /* [8]            r/w        */
           uint32 DTEN1                   : HF_BITS_1;  /* [9]            r/w        */
           uint32 COMB1                   : HF_BITS_1;  /* [10]           r/w        */
           uint32 SYNCEN1                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 DECAPEN1                : HF_BITS_1;  /* [12]           r/w        */
           uint32 DECAP1                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 FCTLEN2                 : HF_BITS_1;  /* [16]           r/w        */
           uint32 DTEN2                   : HF_BITS_1;  /* [17]           r/w        */
           uint32 COMB2                   : HF_BITS_1;  /* [18]           r/w        */
           uint32 SYNCEN2                 : HF_BITS_1;  /* [19]           r/w        */
           uint32 DECAPEN2                : HF_BITS_1;  /* [20]           r/w        */
           uint32 DECAP2                  : HF_BITS_1;  /* [21]           r/w        */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]                   */
           uint32 FCTLEN3                 : HF_BITS_1;  /* [24]           r/w        */
           uint32 DTEN3                   : HF_BITS_1;  /* [25]           r/w        */
           uint32 COMB3                   : HF_BITS_1;  /* [26]           r/w        */
           uint32 SYNCEN3                 : HF_BITS_1;  /* [27]           r/w        */
           uint32 DECAPEN3                : HF_BITS_1;  /* [28]           r/w        */
           uint32 DECAP3                  : HF_BITS_1;  /* [29]           r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]                   */
    } TIM_PCR;

    /* 0x64*/
    struct {
           uint32 FILVAL0                 : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 FILVAL1                 : HF_BITS_4;  /* [7:4]          r/w        */
           uint32 FILVAL2                 : HF_BITS_4;  /* [11:8]         r/w        */
           uint32 FILVAL3                 : HF_BITS_4;  /* [15:12]        r/w        */
           uint32 DTPS                    : HF_BITS_2;  /* [17:16]        r/w        */
           uint32 DTVAL                   : HF_BITS_6;  /* [23:18]        r/w        */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]                   */
    } TIM_FILTER;

    /* 0x68*/
    struct {
           uint32 FAULTEN0                : HF_BITS_1;  /* [0]            r/w        */
           uint32 FIFEN0                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 FLTPOL0                 : HF_BITS_1;  /* [2]            r/w        */
           uint32 FAULTEN1                : HF_BITS_1;  /* [3]            r/w        */
           uint32 FIFEN1                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 FLTPOL1                 : HF_BITS_1;  /* [5]            r/w        */
           uint32 FAULTEN2                : HF_BITS_1;  /* [6]            r/w        */
           uint32 FIFEN2                  : HF_BITS_1;  /* [7]            r/w        */
           uint32 FLTPOL2                 : HF_BITS_1;  /* [8]            r/w        */
           uint32 FAULTEN3                : HF_BITS_1;  /* [9]            r/w        */
           uint32 FIFEN3                  : HF_BITS_1;  /* [10]           r/w        */
           uint32 FLTPOL3                 : HF_BITS_1;  /* [11]           r/w        */
           uint32 FLTIE                   : HF_BITS_1;  /* [12]           r/w        */
           uint32 FLTCEN                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 FLTCM                   : HF_BITS_1;  /* [14]           r/w        */
           uint32 FSTATE                  : HF_BITS_1;  /* [15]           r/w        */
           uint32 FIFVAL                  : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]                   */
    } TIM_FLTCR;

    /* 0x6C*/
    struct {
           uint32 FAULTF0                 : HF_BITS_1;  /* [0]            w0c        */
           uint32 FAULTF1                 : HF_BITS_1;  /* [1]            w0c        */
           uint32 FAULTF2                 : HF_BITS_1;  /* [2]            w0c        */
           uint32 FAULTF3                 : HF_BITS_1;  /* [3]            w0c        */
           uint32 FAULTF                  : HF_BITS_1;  /* [4]            w0c        */
           uint32 FAULTIN                 : HF_BITS_1;  /* [5]            ro         */
           uint32 WPEN                    : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_31_7               :HF_BITS_25;  /* [31:7]                    */
    } TIM_FLTSR;

    /* 0x70*/
    struct {
           uint32 SWTRIG                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]                     */
           uint32 SYNCINIT                : HF_BITS_1;  /* [8]            r/w        */
           uint32 SYNCOSWC                : HF_BITS_1;  /* [9]            r/w        */
           uint32 RSVD_17_10              : HF_BITS_8;  /* [17:10]                   */
           uint32 SWWRBUF                 : HF_BITS_1;  /* [18]           r/w        */
           uint32 SWRSTCNT                : HF_BITS_1;  /* [19]           r/w        */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]                   */
    } TIM_SYNC;

    /* 0x74*/
    struct {
           uint32 CH0SEL                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 CH1SEL                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 CH2SEL                  : HF_BITS_1;  /* [2]            r/w        */
           uint32 CH3SEL                  : HF_BITS_1;  /* [3]            r/w        */
           uint32 CH4SEL                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 CH5SEL                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 CH6SEL                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 CH7SEL                  : HF_BITS_1;  /* [7]            r/w        */
           uint32 LOADEN                  : HF_BITS_1;  /* [8]            r/w        */
           uint32 GLDEN                   : HF_BITS_1;  /* [9]            r/w        */
           uint32 GLDOK                   : HF_BITS_1;  /* [10]           r/w        */
           uint32 HCSEL                   : HF_BITS_1;  /* [11]           r/w        */
           uint32 LOADMODE                : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]                   */
           uint32 LDFREQ                  : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]                   */
    } TIM_RELOAD;

    /* 0x78*/
    struct {
           uint32 HCV                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } TIM_HCV;

    /* 0x7C*/
    struct {
           uint32 TRIGE0                  : HF_BITS_1;  /* [0]            r/w        */
           uint32 TRIGE1                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 TRIGE2                  : HF_BITS_1;  /* [2]            r/w        */
           uint32 TRIGE3                  : HF_BITS_1;  /* [3]            r/w        */
           uint32 TRIGE4                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 TRIGE5                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 TRIGE6                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 TRIGE7                  : HF_BITS_1;  /* [7]            r/w        */
           uint32 PWM0PTRIG               : HF_BITS_1;  /* [8]            r/w        */
           uint32 PWM0NTRIG               : HF_BITS_1;  /* [9]            r/w        */
           uint32 PWM0CTRIG               : HF_BITS_1;  /* [10]           r/w        */
           uint32 PWM1PTRIG               : HF_BITS_1;  /* [11]           r/w        */
           uint32 PWM1NTRIG               : HF_BITS_1;  /* [12]           r/w        */
           uint32 PWM1CTRIG               : HF_BITS_1;  /* [13]           r/w        */
           uint32 INITRIGE                : HF_BITS_1;  /* [14]           r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]                      */
           uint32 TRIGF                   : HF_BITS_1;  /* [16]           w0c        */
           uint32 PWM0TRIGF               : HF_BITS_1;  /* [17]           w0c        */
           uint32 PWM1TRIGF               : HF_BITS_1;  /* [18]           w0c        */
           uint32 RSVD_31_19              :HF_BITS_13;  /* [31:19]                   */
    } TIM_TRIG;

    /* 0x80*/
    struct {
           uint32 QDEN                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 TOFDIR                  : HF_BITS_1;  /* [1]            r/o        */
           uint32 QDDIR                   : HF_BITS_1;  /* [2]            r/o        */
           uint32 QDMODE                  : HF_BITS_1;  /* [3]            r/w        */
           uint32 PHBPOL                  : HF_BITS_1;  /* [4]            r/w        */
           uint32 PHAPOL                  : HF_BITS_1;  /* [5]            r/w        */
           uint32 PHBFLTREN               : HF_BITS_1;  /* [6]            r/w        */
           uint32 PHAFLTREN               : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } TIM_QDCTRL;

    uint8 zReserved0x084[HF_SIZE_124];   /*pad 0x084 - 0FF*/

    /* 0x100*/
    struct {
           uint32 MOD_DITHER              : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_31_5               :HF_BITS_27;  /* [31:5]                    */
    } TIM_MOD_DITHER;

    /* 0x104*/
    struct {
           uint32 CV_DITHER               : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_31_5               :HF_BITS_27;  /* [31:5]                    */
    } TIM_CV_DITHER[HF_SIZE_8];

};    /*tim_reg*/

struct Reg_Tim_W {
    /* 0x00*/
    uint32 TIM_TIMEBASE;
    /* 0x04*/
    uint32 TIM_CNT;
    /* 0x08*/
    uint32 TIM_CNTINIT;
    /* 0x0C*/
    uint32 TIM_MOD;
    /* 0x10*/
    uint32 TIM_GLBCR;
    /* 0x14*/
    uint32 TIM_GLBSR;
    /* 0x18*/
    uint32 TIM_CMC[HF_SIZE_8];
    /* 0x38*/
    uint32 TIM_CCV[HF_SIZE_8];
    /* 0x58*/
    uint32 TIM_OUTCR;
    /* 0x5C*/
    uint32 TIM_OUTSWCR;
    /* 0x60*/
    uint32 TIM_PCR;
    /* 0x64*/
    uint32 TIM_FILTER;
    /* 0x68*/
    uint32 TIM_FLTCR;
    /* 0x6C*/
    uint32 TIM_FLTSR;
    /* 0x70*/
    uint32 TIM_SYNC;
    /* 0x74*/
    uint32 TIM_RELOAD;
    /* 0x78*/
    uint32 TIM_HCV;
    /* 0x7C*/
    uint32 TIM_TRIG;
    /* 0x80*/
    uint32 TIM_QDCTRL;
    uint8 zReserved0x084[HF_SIZE_124];   /*pad 0x084 - 0FF*/

    /* 0x100*/
    uint32 TIM_MOD_DITHER;
    /* 0x104*/
    uint32 TIM_CV_DITHER[HF_SIZE_8];
};    /*tim_reg*/

typedef volatile struct Reg_Tim_Bf Reg_Tim_BfType;
typedef volatile struct Reg_Tim_W Reg_Tim_WType;

struct Reg_Tmu_Bf {
    /* 0x0*/
    struct {
           uint32 SEL                     : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_15_8               : HF_BITS_8;  /* [15:8]         ro         */
           uint32 EN                      : HF_BITS_1;  /* [16]           r/w        */
           uint32 RSVD_30_17              :HF_BITS_14;  /* [30:17]        ro         */
           uint32 LOCK                    : HF_BITS_1;  /* [31]           r/w        */
    } TMU_CFG[HF_SIZE_67];

};    /*tmu_reg*/

struct Reg_Tmu_W {
    /* 0x0*/
    uint32 TMU_CFG[HF_SIZE_67];

};    /*tmu_reg*/

typedef volatile struct Reg_Tmu_Bf Reg_Tmu_BfType;
typedef volatile struct Reg_Tmu_W Reg_Tmu_WType;

struct Reg_Trng_Bf {
    /* 0x00*/
    struct {
           uint32 RNG_ENABLE              : HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 SAMPLE_DIV              : HF_BITS_4;  /* [11:8]         RW         */
           uint32 RSVD_15_12              : HF_BITS_4;  /* [15:12]        RO         */
           uint32 SAMPLE_ADJUST           : HF_BITS_8;  /* [23:16]        RW         */
           uint32 ENTROPY_GEN_ENABLE      : HF_BITS_8;  /* [31:24]        RW         */
    } TRNG_CTRL;

    /* 0x04*/
    struct {
           uint32 TRNG_STATUS             : HF_BITS_1;  /* [0]            RO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } TRNG_STATUS;

    /* 0x08*/
    struct {
           uint32 FLYING_TEST_ENABLE      : HF_BITS_4;  /* [3:0]          RW         */
           uint32 RSVD_7_4                : HF_BITS_4;  /* [7:4]          RO         */
           uint32 FLYING_TEST_PARAMETER   : HF_BITS_5;  /* [12:8]         RW         */
           uint32 RSVD_31_13              :HF_BITS_19;  /* [31:13]        RO         */
    } TRNG_FLYING_TEST_CTRL;

    /* 0x0c*/
    struct {
           uint32 ENCRY_RENEW             : HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         RO         */
    } TRNG_ENCRY_RESEED;

    /* 0x10*/
    struct {
           uint32 RESEED_LIMIT            : HF_BITS_8;  /* [7:0]          RW         */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]         RO         */
    } TRNG_RESEED_LIMIT;

    /* 0x14*/
    struct {
           uint32 DRBG_DATA               :HF_BITS_16;  /* [15:0]         RO         */
           uint32 DRBG_DATA_VLD           : HF_BITS_1;  /* [16]           RO         */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]        RO         */
    } TRNG_OUTPUT_DRBG;

    uint8 zReserved0x018[HF_SIZE_8];   /*pad 0x018 - 01F*/

    /* 0x20*/
    struct {
           uint32 PERSONALIZATION_STRING0 :HF_BITS_32;  /* [31:0]         RW         */
    } TRNG_PERSONALIZATION_STRING0;

    /* 0x24*/
    struct {
           uint32 PERSONALIZATION_STRING1 :HF_BITS_32;  /* [31:0]         RW         */
    } TRNG_PERSONALIZATION_STRING1;

    /* 0x28*/
    struct {
           uint32 ADDITIONAL_INPUT0       :HF_BITS_32;  /* [31:0]         RW         */
    } TRNG_ADDITIONAL_INPUT0;

    /* 0x2c*/
    struct {
           uint32 ADDITIONAL_INPUT1       :HF_BITS_32;  /* [31:0]         RW         */
    } TRNG_ADDITIONAL_INPUT1;

    uint8 zReserved0x030[HF_SIZE_32];   /*pad 0x030 - 04F*/

    /* 0x50*/
    struct {
           uint32 SEED_GEN_INTERRUPT_STATUS: HF_BITS_1;  /* [0]            RO         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 MONOBIT_FAIL            : HF_BITS_1;  /* [8]            RO         */
           uint32 RUN_FAIL                : HF_BITS_1;  /* [9]            RO         */
           uint32 LONG_RUN_FAIL           : HF_BITS_1;  /* [10]           RO         */
           uint32 POKER_FAIL              : HF_BITS_1;  /* [11]           RO         */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]        RO         */
    } TRNG_INTERRUPT_STATUS;

    /* 0x54*/
    struct {
           uint32 SEED_GEN_INTERRUPT_ENABLE: HF_BITS_1;  /* [0]            RW         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 MONOBIT_FAIL_ENABLE     : HF_BITS_1;  /* [8]            RW         */
           uint32 RUN_FAIL_ENABLE         : HF_BITS_1;  /* [9]            RW         */
           uint32 LONG_RUN_FAIL_ENABLE    : HF_BITS_1;  /* [10]           RW         */
           uint32 POKER_FAIL_ENABLE       : HF_BITS_1;  /* [11]           RW         */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]        RO         */
    } TRNG_INTERRUPT_ENABLE;

    uint8 zReserved0x058[HF_SIZE_4];   /*pad 0x058 - 05B*/

    /* 0x5c*/
    struct {
           uint32 SEED_GEN_INTERRUPT_CLEAR: HF_BITS_1;  /* [0]            WO         */
           uint32 RSVD_7_1                : HF_BITS_7;  /* [7:1]          RO         */
           uint32 MONOBIT_FAIL_CLEAR      : HF_BITS_1;  /* [8]            WO         */
           uint32 RUN_FAIL_CLEAR          : HF_BITS_1;  /* [9]            WO         */
           uint32 LONG_RUN_FAIL_CLEAR     : HF_BITS_1;  /* [10]           WO         */
           uint32 POKER_FAIL_CLEAR        : HF_BITS_1;  /* [11]           WO         */
           uint32 RSVD_31_12              :HF_BITS_20;  /* [31:12]        RO         */
    } TRNG_INTERRUPT_CLEAR;

};    /*trng_reg*/

struct Reg_Trng_W {
    /* 0x00*/
    uint32 TRNG_CTRL;
    /* 0x04*/
    uint32 TRNG_STATUS;
    /* 0x08*/
    uint32 TRNG_FLYING_TEST_CTRL;
    /* 0x0c*/
    uint32 TRNG_ENCRY_RESEED;
    /* 0x10*/
    uint32 TRNG_RESEED_LIMIT;
    /* 0x14*/
    uint32 TRNG_OUTPUT_DRBG;
    uint8 zReserved0x018[HF_SIZE_8];   /*pad 0x018 - 01F*/

    /* 0x20*/
    uint32 TRNG_PERSONALIZATION_STRING0;
    /* 0x24*/
    uint32 TRNG_PERSONALIZATION_STRING1;
    /* 0x28*/
    uint32 TRNG_ADDITIONAL_INPUT0;
    /* 0x2c*/
    uint32 TRNG_ADDITIONAL_INPUT1;
    uint8 zReserved0x030[HF_SIZE_32];   /*pad 0x030 - 04F*/

    /* 0x50*/
    uint32 TRNG_INTERRUPT_STATUS;
    /* 0x54*/
    uint32 TRNG_INTERRUPT_ENABLE;
    uint8 zReserved0x058[HF_SIZE_4];   /*pad 0x058 - 05B*/

    /* 0x5c*/
    uint32 TRNG_INTERRUPT_CLEAR;
};    /*trng_reg*/

typedef volatile struct Reg_Trng_Bf Reg_Trng_BfType;
typedef volatile struct Reg_Trng_W Reg_Trng_WType;

struct Reg_Uart_Bf {
    /* 0x0*/
    struct {
           uint32 RBR_LSB                 : HF_BITS_8;  /* [7:0]          ro         */
           uint32 RBR_MSB                 : HF_BITS_1;  /* [8]            ro         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]                    */
    } UART_RBR;

    /* 0x4*/
    struct {
           uint32 THR_LSB                 : HF_BITS_8;  /* [7:0]          wo         */
           uint32 THR_MSB                 : HF_BITS_1;  /* [8]            wo         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]                    */
    } UART_THR;

    /* 0x8*/
    struct {
           uint32 DLR                     :HF_BITS_16;  /* [15:0]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } UART_DLR;

    /* 0xc*/
    struct {
           uint32 ERBFI                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 ETBEI                   : HF_BITS_1;  /* [1]            r/w        */
           uint32 ELSI                    : HF_BITS_1;  /* [2]            r/w        */
           uint32 EDSSI                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 TOI                     : HF_BITS_1;  /* [4]            r/w        */
           uint32 RSVD_6_5                : HF_BITS_2;  /* [6:5]          ro         */
           uint32 PTIME                   : HF_BITS_1;  /* [7]            r/w        */
           uint32 RSVD_11_8               : HF_BITS_4;  /* [11:8]         r          */
           uint32 ASYNC_INT_EN            : HF_BITS_1;  /* [12]           r/w        */
           uint32 BYDET_INT_EN            : HF_BITS_1;  /* [13]           r/w        */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]                   */
    } UART_IER;

    /* 0x10*/
    struct {
           uint32 IID                     : HF_BITS_4;  /* [3:0]          ro         */
           uint32 RSVD_5_4                : HF_BITS_2;  /* [5:4]                     */
           uint32 FIFOSE                  : HF_BITS_2;  /* [7:6]          ro         */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } UART_IIR;

    /* 0x14*/
    struct {
           uint32 FIFOE                   : HF_BITS_1;  /* [0]            rw         */
           uint32 RFIFOR                  : HF_BITS_1;  /* [1]            wo         */
           uint32 XFIFOR                  : HF_BITS_1;  /* [2]            wo         */
           uint32 RSVD_3                  : HF_BITS_1;  /* [3]            ro         */
           uint32 TET                     : HF_BITS_5;  /* [8:4]          rw         */
           uint32 RCVR                    : HF_BITS_5;  /* [13:9]         rw         */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]                   */
    } UART_FCR;

    /* 0x18*/
    struct {
           uint32 DLS                     : HF_BITS_2;  /* [1:0]          r/w        */
           uint32 STOP                    : HF_BITS_1;  /* [2]            r/w        */
           uint32 PEN                     : HF_BITS_1;  /* [3 ]            r/w        */
           uint32 EPS                     : HF_BITS_1;  /* [4]            r/w        */
           uint32 STP                     : HF_BITS_1;  /* [5 ]            r/w        */
           uint32 BC                      : HF_BITS_1;  /* [6]            r/w        */
           uint32 DLAB                    : HF_BITS_1;  /* [7]            r/w        */
           uint32 LBKEN                   : HF_BITS_1;  /* [8]            r/w        */
           uint32 RX_SMP_DLY              : HF_BITS_4;  /* [12:9]         r/w        */
           uint32 LBK_SW                  : HF_BITS_1;  /* [13]           r/w        */
           uint32 IDLE_DET_LENGTH         : HF_BITS_3;  /* [16:14]        r/w        */
           uint32 IDLE_DET_EN             : HF_BITS_1;  /* [17]           r/w        */
           uint32 IDLE_DMA_EN             : HF_BITS_1;  /* [18]           r/w        */
           uint32 RSVD_20_19              : HF_BITS_2;  /* [20:19]        ro         */
           uint32 UART_LIN_EN             : HF_BITS_1;  /* [21]           r/w        */
           uint32 RSVD_31_22              :HF_BITS_10;  /* [31:22]                   */
    } UART_LCR;

    /* 0x1c*/
    struct {
           uint32 RSVD_0                  : HF_BITS_1;  /* [0]                       */
           uint32 RTS                     : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]                       */
           uint32 LB                      : HF_BITS_1;  /* [4]            r/w        */
           uint32 AFCE                    : HF_BITS_1;  /* [5 ]            r/w        */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]                    */
    } UART_AFCR;

    /* 0x20*/
    struct {
           uint32 DR                      : HF_BITS_1;  /* [0]            ro         */
           uint32 OE                      : HF_BITS_1;  /* [1]            rw1c       */
           uint32 PE                      : HF_BITS_1;  /* [2]            rw1c       */
           uint32 FE                      : HF_BITS_1;  /* [3]            rw1c       */
           uint32 BI                      : HF_BITS_1;  /* [4]            rw1c       */
           uint32 THRE                    : HF_BITS_1;  /* [5]            ro         */
           uint32 TEMT                    : HF_BITS_1;  /* [6]            ro         */
           uint32 RFE                     : HF_BITS_1;  /* [7]            rw1c       */
           uint32 ADDR_RCVD               : HF_BITS_1;  /* [8]            rw1c       */
           uint32 ASYNC_INT               : HF_BITS_1;  /* [9]            rw1c       */
           uint32 RSVD_31_10              :HF_BITS_22;  /* [31:10]        ro         */
    } UART_LSR;

    /* 0x24*/
    struct {
           uint32 RSVD_3_0                : HF_BITS_4;  /* [3:0]                     */
           uint32 CTS                     : HF_BITS_1;  /* [4]            ro         */
           uint32 RSVD_31_5               :HF_BITS_27;  /* [31:5]                    */
    } UART_MSR;

    /* 0x28*/
    struct {
           uint32 LIN_ERR                 : HF_BITS_1;  /* [0]            RO         */
           uint32 WAKEUP_OP_SUCC          : HF_BITS_1;  /* [1]            rw1c       */
           uint32 HEADER_OP_SUCC          : HF_BITS_1;  /* [2]            rw1c       */
           uint32 RSP_OP_SUCC             : HF_BITS_1;  /* [3]            rw1c       */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]                    */
    } UART_LIN_LISR;

    uint8 zReserved0x02C[HF_SIZE_4];   /*pad 0x02C - 02F*/

    /* 0x30*/
    struct {
           uint32 LIN_ERR_EN              : HF_BITS_1;  /* [0]            r/w        */
           uint32 WAKEUP_OP_SUCC_EN       : HF_BITS_1;  /* [1]            r/w        */
           uint32 HEADER_OP_SUCC_EN       : HF_BITS_1;  /* [2]            r/w        */
           uint32 RSP_OP_SUCC_EN          : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]         ro         */
    } UART_LIN_INT_EN;

    uint8 zReserved0x034[HF_SIZE_4];   /*pad 0x034 - 037*/

    /* 0x38*/
    struct {
           uint32 SYNC_FIELD_ERROR        : HF_BITS_1;  /* [0]            rw1c       */
           uint32 PID_ERROR               : HF_BITS_1;  /* [1]            rw1c       */
           uint32 CHECKSUM_ERROR          : HF_BITS_1;  /* [2]            rw1c       */
           uint32 TO_ERROR                : HF_BITS_1;  /* [3]            rw1c       */
           uint32 BIT_ERR                 : HF_BITS_1;  /* [4]            rw1c       */
           uint32 WUP_TO                  : HF_BITS_1;  /* [5]            rw1c       */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]                    */
    } UART_LIN_ERR;

    /* 0x3C*/
    struct {
           uint32 NUM_SMP                 : HF_BITS_5;  /* [4:0]          r/w        */
           uint32 RSVD_31_5               :HF_BITS_27;  /* [31:5]         ro         */
    } UART_SMP_CR;

    /* 0x40*/
    struct {
           uint32 FD_LMT_L                : HF_BITS_4;  /* [3:0]            r/w      */
           uint32 DLR_LMT_L               :HF_BITS_16;  /* [19:4]           r/w      */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]          ro       */
    } UART_DLR_LMT_L;

    /* 0x44*/
    struct {
           uint32 FD_LMT_H                : HF_BITS_4;  /* [3:0]            r/w      */
           uint32 DLR_LMT_H               :HF_BITS_16;  /* [19:4]           r/w      */
           uint32 RSVD_31_20              :HF_BITS_12;  /* [31:20]          ro       */
    } UART_DLR_LMT_H;

    uint8 zReserved0x048[HF_SIZE_52];   /*pad 0x048 - 07B*/

    /* 0x7C*/
    struct {
           uint32 BUSY                    : HF_BITS_1;  /* [0]            ro         */
           uint32 TFNF                    : HF_BITS_1;  /* [1]            ro         */
           uint32 TFE                     : HF_BITS_1;  /* [2]            ro         */
           uint32 RFNE                    : HF_BITS_1;  /* [3]            ro         */
           uint32 RFF                     : HF_BITS_1;  /* [4]            ro         */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]                     */
           uint32 BREAK_LENGTH            : HF_BITS_8;  /* [15:8]         ro         */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } UART_USR;

    /* 0x80*/
    struct {
           uint32 TFL                     : HF_BITS_6;  /* [5:0]          ro         */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]         ro         */
    } UART_TFL;

    /* 0x84*/
    struct {
           uint32 RFL                     : HF_BITS_6;  /* [5:0]          ro         */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]         ro         */
    } UART_RFL;

    uint8 zReserved0x088[HF_SIZE_56];   /*pad 0x088 - 0BF*/

    /* 0xC0*/
    struct {
           uint32 FD                      : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]                    */
    } UART_FD;

    /* 0xC4*/
    struct {
           uint32 RAR                     : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } UART_RAR;

    /* 0xC8*/
    struct {
           uint32 TAR                     : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_31_8               :HF_BITS_24;  /* [31:8]                    */
    } UART_TAR;

    /* 0xCC*/
    struct {
           uint32 DLS_E                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 ADDR_MATCH              : HF_BITS_1;  /* [1]            r/w        */
           uint32 SEND_ADDR               : HF_BITS_1;  /* [2]            r/w        */
           uint32 TRANSMIT_MODE           : HF_BITS_1;  /* [3]            r/w        */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]                    */
    } UART_LCR_EXT;

    uint8 zReserved0x0D0[HF_SIZE_48];   /*pad 0x0D0 - 0FF*/

    /* 0x100*/
    struct {
           uint32 LIN_MODE                : HF_BITS_1;  /* [0]            r/w        */
           uint32 MASTER_MODE             : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_2                  : HF_BITS_1;  /* [2]            ro         */
           uint32 OP_START                : HF_BITS_1;  /* [3 ]           r/w        */
           uint32 RSVD_4                  : HF_BITS_1;  /* [4]            ro         */
           uint32 OP_MODE                 : HF_BITS_2;  /* [6:5]          r/w        */
           uint32 RSVD_10_7               : HF_BITS_4;  /* [10:7]         ro         */
           uint32 AUTO_SYNC_CHK_EN        : HF_BITS_1;  /* [11]           r/w        */
           uint32 AUTO_SYNC_EN            : HF_BITS_1;  /* [12]           r/w        */
           uint32 PID_OVRD_EN             : HF_BITS_1;  /* [13]           r/w        */
           uint32 BIT_ERR_DET_EN          : HF_BITS_1;  /* [14]           r/w        */
           uint32 RSVD_15                 : HF_BITS_1;  /* [15]                      */
           uint32 COL_SMP_DLY             : HF_BITS_4;  /* [19:16]        r/w        */
           uint32 HD_TO_CFG               : HF_BITS_6;  /* [25:20]        r/w        */
           uint32 RSVD_31_26              : HF_BITS_6;  /* [31:26]                   */
    } UART_LIN_CTL;

    /* 0x104*/
    struct {
           uint32 RSP_LENGTH              : HF_BITS_4;  /* [3:0]          r/w        */
           uint32 RSP_DIR                 : HF_BITS_1;  /* [4]            r/w        */
           uint32 CHECKSUM_TYPE           : HF_BITS_1;  /* [5]            r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]                     */
           uint32 ADD_TO_CNT              : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]                   */
    } UART_LIN_RSP_CFG;

    /* 0x108*/
    struct {
           uint32 PID                     : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 RSVD_8                  : HF_BITS_1;  /* [8]                       */
           uint32 LIN_DEL_LENGTH          : HF_BITS_3;  /* [11:9]         r/w        */
           uint32 LBKM                    : HF_BITS_5;  /* [16:12]        r/w        */
           uint32 RSVD_31_17              :HF_BITS_15;  /* [31:17]                   */
    } UART_LIN_HEADER_CFG;

    /* 0x10C*/
    struct {
           uint32 WUP_OP_SEL              : HF_BITS_1;  /* [0]            r/w        */
           uint32 WUP_SEND_LEN            : HF_BITS_7;  /* [7:1]          r/w        */
           uint32 PID_FE_DET_EN           : HF_BITS_1;  /* [8]          r/w        */
           uint32 RSVD_15_9               : HF_BITS_7;  /* [15:9]                    */
           uint32 WDR                     :HF_BITS_16;  /* [31:16]                   */
    } UART_LIN_WUP_CFG1;

    /* 0x110*/
    struct {
           uint32 WUP_DET_THE_LOW         :HF_BITS_12;  /* [11: 0]        r/w        */
           uint32 RSVD_15_12              : HF_BITS_4;  /* [15:12]        ro         */
           uint32 WUP_DET_THE_HIGH        :HF_BITS_12;  /* [27:16]        r/w        */
           uint32 WUP_TO_ACT              : HF_BITS_1;  /* [28]           r/w        */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        RO         */
    } UART_LIN_WUP_CFG2;

    /* 0x114*/
    struct {
           uint32 FID0                    : HF_BITS_6;  /* [5:0]          r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]                     */
           uint32 FID1                    : HF_BITS_6;  /* [13:8]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 FID2                    : HF_BITS_6;  /* [21:16]        r/w        */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]                   */
           uint32 FID3                    : HF_BITS_6;  /* [29:24]        r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]                   */
    } UART_LIN_PID_FILTER_0;

    /* 0x118*/
    struct {
           uint32 FID4                    : HF_BITS_6;  /* [5:0]          r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]                     */
           uint32 FID5                    : HF_BITS_6;  /* [13:8]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 FID6                    : HF_BITS_6;  /* [21:16]        r/w        */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]                   */
           uint32 FID7                    : HF_BITS_6;  /* [29:24]        r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]                   */
    } UART_LIN_PID_FILTER_1;

    /* 0x11c*/
    struct {
           uint32 FID8                    : HF_BITS_6;  /* [5:0]          r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]                     */
           uint32 FID9                    : HF_BITS_6;  /* [13:8]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 FID10                   : HF_BITS_6;  /* [21:16]        r/w        */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]                   */
           uint32 FID11                   : HF_BITS_6;  /* [29:24]        r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]                   */
    } UART_LIN_PID_FILTER_2;

    /* 0x120*/
    struct {
           uint32 FID12                   : HF_BITS_6;  /* [5:0]          r/w        */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]                     */
           uint32 FID13                   : HF_BITS_6;  /* [13:8]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 FID14                   : HF_BITS_6;  /* [21:16]        r/w        */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]                   */
           uint32 FID15                   : HF_BITS_6;  /* [29:24]        r/w        */
           uint32 RSVD_31_30              : HF_BITS_2;  /* [31:30]                   */
    } UART_LIN_PID_FILTER_3;

    /* 0x124*/
    struct {
           uint32 FID_VAGUE               : HF_BITS_6;  /* [5:0]          r/w        */
           uint32 RSVD_31_6               :HF_BITS_26;  /* [31:6]                    */
    } UART_LIN_PID_FILTER_VAGUE;

    /* 0x128*/
    struct {
           uint32 FID_MASK                :HF_BITS_17;  /* [16:0]         r/w        */
           uint32 FID_VAGUE_MASK          : HF_BITS_6;  /* [22:17]        r/w        */
           uint32 LIN_FILTER_EN           : HF_BITS_1;  /* [23]           r/w        */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]                   */
    } UART_LIN_PID_FILTER_CTRL;

    uint8 zReserved0x12C[HF_SIZE_4];   /*pad 0x12C - 12F*/

    /* 0x130*/
    struct {
           uint32 UART_CAN_ERR            : HF_BITS_1;  /* [0]            RO         */
           uint32 UART_CAN_OP_SUCC        : HF_BITS_1;  /* [1]            rw1c       */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]                    */
    } UART_CAN_LISR;

    /* 0x134*/
    struct {
           uint32 UART_CAN_OP_ERR_EN      : HF_BITS_1;  /* [0]            r/w        */
           uint32 UART_CAN_OP_SUCC_EN     : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         ro         */
    } UART_CAN_INT_EN;

    /* 0x138*/
    struct {
           uint32 CRC_ERROR               : HF_BITS_1;  /* [0]            rw1c       */
           uint32 TO_ERROR                : HF_BITS_1;  /* [1]            rw1c       */
           uint32 BIT_ERR                 : HF_BITS_1;  /* [2]            rw1c       */
           uint32 DATA_TO                 : HF_BITS_1;  /* [3]            r          */
           uint32 RSVD_31_4               :HF_BITS_28;  /* [31:4]                    */
    } UART_CAN_ERR;

    /* 0x13C*/
    struct {
           uint32 UART_CAN_MODE           : HF_BITS_1;  /* [0]            r/w        */
           uint32 UART_CAN_OP_START       : HF_BITS_1;  /* [1]            r/w        */
           uint32 RSVD_7_2                : HF_BITS_6;  /* [7:2]                     */
           uint32 UART_CAN_BIT_ERR_DET_EN : HF_BITS_1;  /* [8]            r/w        */
           uint32 CLIS_SMP_DLY            : HF_BITS_5;  /* [13:9]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 UART_CAN_TO_CNT         : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 RSVD_31_21              :HF_BITS_11;  /* [31:21]                   */
    } UART_CAN_CTL;

    /* 0x140*/
    struct {
           uint32 DATA_LENGTH             : HF_BITS_6;  /* [5:0]          r/w        */
           uint32 CRC_EN                  : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_15_7               : HF_BITS_9;  /* [15:7]                    */
           uint32 CRC_START               : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 RSVD_23_21              : HF_BITS_3;  /* [23:21]                   */
           uint32 CRC_END                 : HF_BITS_5;  /* [28:24]        r/w        */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } UART_CAN_RX_CFG;

    /* 0x144*/
    struct {
           uint32 BKEN                    : HF_BITS_1;  /* [0]            r/w        */
           uint32 RSVD_1                  : HF_BITS_1;  /* [1]            ro         */
           uint32 LBKM                    : HF_BITS_5;  /* [6:2]          r/w        */
           uint32 SYNC_EN                 : HF_BITS_1;  /* [7]            r/w        */
           uint32 CRC_EN                  : HF_BITS_1;  /* [8]            r/w        */
           uint32 HEADER_DATA_LENGTH      : HF_BITS_5;  /* [13:9]         r/w        */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]                   */
           uint32 CRC_START               : HF_BITS_5;  /* [20:16]        r/w        */
           uint32 RSVD_23_21              : HF_BITS_3;  /* [23:21]                   */
           uint32 CRC_END                 : HF_BITS_5;  /* [28:24]        r/w        */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]                   */
    } UART_CAN_TX_CFG;

    /* 0x148*/
    struct {
           uint32 CRC_POLY                : HF_BITS_8;  /* [7:0]          r/w        */
           uint32 CRC_SEED                : HF_BITS_8;  /* [15:8]         r/w        */
           uint32 REFIN                   : HF_BITS_1;  /* [16]           wo         */
           uint32 REFOUT                  : HF_BITS_1;  /* [17]           wo         */
           uint32 RSVD_31_18              :HF_BITS_14;  /* [31:18]                   */
    } UART_CAN_CRC_CFG;

};    /*lin_reg*/

struct Reg_Uart_W {
    /* 0x0*/
    uint32 UART_RBR;
    /* 0x4*/
    uint32 UART_THR;
    /* 0x8*/
    uint32 UART_DLR;
    /* 0xc*/
    uint32 UART_IER;
    /* 0x10*/
    uint32 UART_IIR;
    /* 0x14*/
    uint32 UART_FCR;
    /* 0x18*/
    uint32 UART_LCR;
    /* 0x1c*/
    uint32 UART_AFCR;
    /* 0x20*/
    uint32 UART_LSR;
    /* 0x24*/
    uint32 UART_MSR;
    /* 0x28*/
    uint32 UART_LIN_LISR;
    uint8 zReserved0x02C[HF_SIZE_4];   /*pad 0x02C - 02F*/

    /* 0x30*/
    uint32 UART_LIN_INT_EN;
    uint8 zReserved0x034[HF_SIZE_4];   /*pad 0x034 - 037*/

    /* 0x38*/
    uint32 UART_LIN_ERR;
    /* 0x3C*/
    uint32 UART_SMP_CR;
    /* 0x40*/
    uint32 UART_DLR_LMT_L;
    /* 0x44*/
    uint32 UART_DLR_LMT_H;
    uint8 zReserved0x048[HF_SIZE_52];   /*pad 0x048 - 07B*/

    /* 0x7C*/
    uint32 UART_USR;
    /* 0x80*/
    uint32 UART_TFL;
    /* 0x84*/
    uint32 UART_RFL;
    uint8 zReserved0x088[HF_SIZE_56];   /*pad 0x088 - 0BF*/

    /* 0xC0*/
    uint32 UART_FD;
    /* 0xC4*/
    uint32 UART_RAR;
    /* 0xC8*/
    uint32 UART_TAR;
    /* 0xCC*/
    uint32 UART_LCR_EXT;
    uint8 zReserved0x0D0[HF_SIZE_48];   /*pad 0x0D0 - 0FF*/

    /* 0x100*/
    uint32 UART_LIN_CTL;
    /* 0x104*/
    uint32 UART_LIN_RSP_CFG;
    /* 0x108*/
    uint32 UART_LIN_HEADER_CFG;
    /* 0x10C*/
    uint32 UART_LIN_WUP_CFG1;
    /* 0x110*/
    uint32 UART_LIN_WUP_CFG2;
    /* 0x114*/
    uint32 UART_LIN_PID_FILTER_0;
    /* 0x118*/
    uint32 UART_LIN_PID_FILTER_1;
    /* 0x11c*/
    uint32 UART_LIN_PID_FILTER_2;
    /* 0x120*/
    uint32 UART_LIN_PID_FILTER_3;
    /* 0x124*/
    uint32 UART_LIN_PID_FILTER_VAGUE;
    /* 0x128*/
    uint32 UART_LIN_PID_FILTER_CTRL;
    uint8 zReserved0x12C[HF_SIZE_4];   /*pad 0x12C - 12F*/

    /* 0x130*/
    uint32 UART_CAN_LISR;
    /* 0x134*/
    uint32 UART_CAN_INT_EN;
    /* 0x138*/
    uint32 UART_CAN_ERR;
    /* 0x13C*/
    uint32 UART_CAN_CTL;
    /* 0x140*/
    uint32 UART_CAN_RX_CFG;
    /* 0x144*/
    uint32 UART_CAN_TX_CFG;
    /* 0x148*/
    uint32 UART_CAN_CRC_CFG;
};    /*uart_reg*/

typedef volatile struct Reg_Uart_Bf Reg_Uart_BfType;
typedef volatile struct Reg_Uart_W Reg_Uart_WType;

struct Reg_Wdog_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x8*/
    struct {
           uint32 WDOGE                   : HF_BITS_1;  /* [0]            r/w        */
           uint32 DEBUGE                  : HF_BITS_1;  /* [1]            r/w        */
           uint32 WAITE                   : HF_BITS_1;  /* [2]            r/w        */
           uint32 STOPE                   : HF_BITS_1;  /* [3]            r/w        */
           uint32 INTE                    : HF_BITS_1;  /* [4]            r/w        */
           uint32 WINE                    : HF_BITS_1;  /* [5]            r/w        */
           uint32 CFGUA                   : HF_BITS_1;  /* [6]            r/w        */
           uint32 RSVD_7                  : HF_BITS_1;  /* [7]            ro         */
           uint32 CLKS                    : HF_BITS_2;  /* [9:8]          r/w        */
           uint32 RSVD_11_10              : HF_BITS_2;  /* [11:10]        ro         */
           uint32 TICEN                   : HF_BITS_1;  /* [12]           r/w        */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 TSTM                    : HF_BITS_3;  /* [18:16]        r/w        */
           uint32 RSVD_23_19              : HF_BITS_5;  /* [23:19]        ro         */
           uint32 CFGUF                   : HF_BITS_1;  /* [24]           ro         */
           uint32 UNLKF                   : HF_BITS_1;  /* [25]           ro         */
           uint32 INTF                    : HF_BITS_1;  /* [26]           w1c        */
           uint32 RSVD_31_27              : HF_BITS_5;  /* [31:27]        ro         */
    } WDOG_CS;

    /* 0xC*/
    struct {
           uint32 TMO                     :HF_BITS_32;  /* [31:0]         r/w        */
    } WDOG_TMO;

    /* 0x10*/
    struct {
           uint32 WIN                     :HF_BITS_32;  /* [31:0]         r/w        */
    } WDOG_WIN;

    /* 0x14*/
    struct {
           uint32 CNT                     :HF_BITS_32;  /* [31:0]         r/w        */
    } WDOG_CNT;

};    /*wdog_reg*/

struct Reg_Wdog_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x8*/
    uint32 WDOG_CS;
    /* 0xC*/
    uint32 WDOG_TMO;
    /* 0x10*/
    uint32 WDOG_WIN;
    /* 0x14*/
    uint32 WDOG_CNT;
};    /*wdog_reg*/

typedef volatile struct Reg_Wdog_Bf Reg_Wdog_BfType;
typedef volatile struct Reg_Wdog_W Reg_Wdog_WType;

struct Reg_Xspi_Bf {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/

    /* 0x08*/
    struct {
           uint32 WEN                     : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } XSPI_REGWEN;

    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    struct {
           uint32 XSPI_EN                 : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_31_1               :HF_BITS_31;  /* [31:1]         ro         */
    } XSPI_ENABLE_CFG;

    /* 0x14*/
    struct {
           uint32 COMMU_MODE_EN           : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_30_1               :HF_BITS_30;  /* [30:1]         ro         */
           uint32 XSPI_IDLE_FLAG          : HF_BITS_1;  /* [31]           ro         */
    } XSPI_MODE_CFG;

    /* 0x18*/
    struct {
           uint32 OSPI_MODE_EN            : HF_BITS_1;  /* [0]            rw         */
           uint32 HYPERBUS_MODE_EN        : HF_BITS_1;  /* [1]            rw         */
           uint32 OPCODE_2BYTES_EN        : HF_BITS_1;  /* [2]            rw         */
           uint32 RWDS_CTRL_EN            : HF_BITS_1;  /* [3]            rw         */
           uint32 RWDS_MASK_EN            : HF_BITS_1;  /* [4]            rw         */
           uint32 RWDS_MASK_POLARITY      : HF_BITS_1;  /* [5]            rw         */
           uint32 SCLK_DIFF_OUT_EN        : HF_BITS_1;  /* [6]            rw         */
           uint32 ADDI_DUMMY_CLOCK_EN     : HF_BITS_1;  /* [7]            rw         */
           uint32 WEL_OPCODE_UPPER        : HF_BITS_8;  /* [15:8]         rw         */
           uint32 STIAC_CMD_OPCODE_UPPER  : HF_BITS_8;  /* [23:16]        rw         */
           uint32 RSVD_31_24              : HF_BITS_8;  /* [31:24]        ro         */
    } XSPI_HYPERRAM_CFG;

    /* 0x1C*/
    struct {
           uint32 DEV_SS_MODE_SEL         : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_3_1                : HF_BITS_3;  /* [3:1]          ro         */
           uint32 DEV_SS_SEL              : HF_BITS_4;  /* [7:4]          rw         */
           uint32 CLOCK_PHASE             : HF_BITS_1;  /* [8]            rw         */
           uint32 CLOCK_POLARITY          : HF_BITS_1;  /* [9]            rw         */
           uint32 RSVD_11_10              : HF_BITS_2;  /* [11:10]        ro         */
           uint32 BAUD_RATE               : HF_BITS_4;  /* [15:12]        rw         */
           uint32 AUTO_WEL_DIS            : HF_BITS_1;  /* [16]           rw         */
           uint32 RSVD_19_17              : HF_BITS_3;  /* [19:17]        ro         */
           uint32 WEL_OPCODE              : HF_BITS_8;  /* [27:20]        rw         */
           uint32 DMA_EN                  : HF_BITS_1;  /* [28]           rw         */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } XSPI_BASE_CFG;

    /* 0x20*/
    struct {
           uint32 ADDR_BYTES_NUM          : HF_BITS_2;  /* [1:0]          rw         */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          ro         */
           uint32 MODE_BITS_EN            : HF_BITS_1;  /* [4]            rw         */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 MODE_BITS               : HF_BITS_8;  /* [15:8]         rw         */
           uint32 CMD_TRANS_TYPE          : HF_BITS_2;  /* [17:16]        rw         */
           uint32 RSVD_19_18              : HF_BITS_2;  /* [19:18]        ro         */
           uint32 ALL_DDR_MODE_EN         : HF_BITS_1;  /* [20]           rw         */
           uint32 DTR_MODE_EN             : HF_BITS_1;  /* [21]           rw         */
           uint32 DUMMY_TRANS_CFG         : HF_BITS_1;  /* [22]           rw         */
           uint32 RSVD_23                 : HF_BITS_1;  /* [23]           ro         */
           uint32 FLASH_PIN_WP_EN         : HF_BITS_1;  /* [24]           rw         */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        ro         */
    } XSPI_TRANS_CFG;

    /* 0x24*/
    struct {
           uint32 DFAC_EN                 : HF_BITS_1;  /* [0]            rw         */
           uint32 RSVD_3_1                : HF_BITS_3;  /* [3:1]          ro         */
           uint32 AHB_DECODE_EN           : HF_BITS_1;  /* [4]            rw         */
           uint32 AHB_REMAP_EN            : HF_BITS_1;  /* [5]            rw         */
           uint32 RSVD_7_6                : HF_BITS_2;  /* [7:6]          ro         */
           uint32 XIP_MODE_EN             : HF_BITS_1;  /* [8]            rw         */
           uint32 RSVD_31_9               :HF_BITS_23;  /* [31:9]         ro         */
    } XSPI_DFAC_CFG;

    /* 0x28*/
    struct {
           uint32 AHB_REMAP_OFFSET        :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_REMAP_ADDR;

    uint8 zReserved0x02C[HF_SIZE_4];   /*pad 0x02C - 02F*/

    /* 0x30*/
    struct {
           uint32 CS0_DEV_SIZE            : HF_BITS_2;  /* [1:0]          rw         */
           uint32 CS1_DEV_SIZE            : HF_BITS_2;  /* [3:2]          rw         */
           uint32 CS2_DEV_SIZE            : HF_BITS_2;  /* [5:4]          rw         */
           uint32 CS3_DEV_SIZE            : HF_BITS_2;  /* [7:6]          rw         */
           uint32 FLASH_BLOCK_BYTES       : HF_BITS_5;  /* [12:8]         rw         */
           uint32 RSVD_15_13              : HF_BITS_3;  /* [15:13]        ro         */
           uint32 FLASH_PAGE_BYTES        :HF_BITS_12;  /* [27:16]        rw         */
           uint32 FLASH_PAGE_BRK_EN       : HF_BITS_1;  /* [28]           rw         */
           uint32 RSVD_31_29              : HF_BITS_3;  /* [31:29]        ro         */
    } XSPI_FLASH_SIZE;

    /* 0x34*/
    struct {
           uint32 FLASH_WR_PROT_EN        : HF_BITS_1;  /* [0]            rw         */
           uint32 FLASH_WR_PROT_INV       : HF_BITS_1;  /* [1]            rw         */
           uint32 RSVD_31_2               :HF_BITS_30;  /* [31:2]         ro         */
    } XSPI_FLASH_PROT_CFG;

    /* 0x38*/
    struct {
           uint32 FLASH_WP_LOWER_BLOCKS   :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_FLASH_PROT_LOW;

    /* 0x3C*/
    struct {
           uint32 FLASH_WP_UPPER_BLOCKS   :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_FLASH_PROT_HIGH;

    uint8 zReserved0x040[HF_SIZE_16];   /*pad 0x040 - 04F*/

    /* 0x50*/
    struct {
           uint32 READ_OPCODE             : HF_BITS_8;  /* [7:0]          rw         */
           uint32 READ_OPCODE_UPPER       : HF_BITS_8;  /* [15:8]         rw         */
           uint32 RD_ADDR_TRANS_TYPE      : HF_BITS_2;  /* [17:16]        rw         */
           uint32 RD_DATA_TRANS_TYPE      : HF_BITS_2;  /* [19:18]        rw         */
           uint32 RD_DUMM_CLKS_NUM        : HF_BITS_5;  /* [24:20]        rw         */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        ro         */
    } XSPI_RD_CMD_CFG;

    uint8 zReserved0x054[HF_SIZE_4];   /*pad 0x054 - 057*/

    /* 0x58*/
    struct {
           uint32 WRITE_OPCODE            : HF_BITS_8;  /* [7:0]          rw         */
           uint32 WRITE_OPCODE_UPPER      : HF_BITS_8;  /* [15:8]         rw         */
           uint32 WR_ADDR_TRANS_TYPE      : HF_BITS_2;  /* [17:16]        rw         */
           uint32 WR_DATA_TRANS_TYPE      : HF_BITS_2;  /* [19:18]        rw         */
           uint32 WR_DUMM_CLKS_NUM        : HF_BITS_5;  /* [24:20]        rw         */
           uint32 RSVD_31_25              : HF_BITS_7;  /* [31:25]        ro         */
    } XSPI_WR_CMD_CFG;

    uint8 zReserved0x05C[HF_SIZE_68];   /*pad 0x05C - 09F*/

    /* 0xA0*/
    struct {
           uint32 STIAC_START_TRIG        : HF_BITS_1;  /* [0]            wo         */
           uint32 STIAC_ONGOING_FLAG      : HF_BITS_1;  /* [1]            ro         */
           uint32 RSVD_3_2                : HF_BITS_2;  /* [3:2]          ro         */
           uint32 STIAC_CMD_OPCODE        : HF_BITS_8;  /* [11:4]         rw         */
           uint32 STIAC_ADDR_NUM          : HF_BITS_2;  /* [13:12]        rw         */
           uint32 STIAC_ADDR_EN           : HF_BITS_1;  /* [14]           rw         */
           uint32 STIAC_MODE_BITS_EN      : HF_BITS_1;  /* [15]           rw         */
           uint32 STIAC_DUMMY_BYTES_NUM   : HF_BITS_6;  /* [21:16]        rw         */
           uint32 RSVD_23_22              : HF_BITS_2;  /* [23:22]        ro         */
           uint32 STIAC_RD_DATA_NUM       : HF_BITS_3;  /* [26:24]        rw         */
           uint32 STIAC_RD_DATA_EN        : HF_BITS_1;  /* [27]           rw         */
           uint32 STIAC_WR_DATA_NUM       : HF_BITS_3;  /* [30:28]        rw         */
           uint32 STIAC_WR_DATA_EN        : HF_BITS_1;  /* [31]           rw         */
    } XSPI_STIAC_CFG;

    /* 0xA4*/
    struct {
           uint32 STIAC_ADDR              :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_STIAC_ADDR;

    /* 0xA8*/
    struct {
           uint32 STIAC_RDATA_LOWER       :HF_BITS_32;  /* [31:0]         ro         */
    } XSPI_STIAC_RDATA_LOWER;

    /* 0xAC*/
    struct {
           uint32 STIAC_RDATA_UPPER       :HF_BITS_32;  /* [31:0]         ro         */
    } XSPI_STIAC_RDATA_UPPER;

    /* 0xB0*/
    struct {
           uint32 STIAC_WDATA_LOWER       :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_STIAC_WDATA_LOWER;

    /* 0xB4*/
    struct {
           uint32 STIAC_WDATA_UPPER       :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_STIAC_WDATA_UPPER;

    uint8 zReserved0x0B8[HF_SIZE_8];   /*pad 0x0B8 - 0BF*/

    /* 0xC0*/
    struct {
           uint32 STATUS_READ_OPCODE      : HF_BITS_8;  /* [7:0]          rw         */
           uint32 STATUS_READ_BIT_INDX    : HF_BITS_3;  /* [10:8]         rw         */
           uint32 RSVD_11                 : HF_BITS_1;  /* [11]           ro         */
           uint32 STATUS_READ_POLARITY    : HF_BITS_1;  /* [12]           rw         */
           uint32 STATUS_READ_DIS         : HF_BITS_1;  /* [13]           rw         */
           uint32 RSVD_15_14              : HF_BITS_2;  /* [15:14]        ro         */
           uint32 STATUS_READ_TRUE_NUM    : HF_BITS_8;  /* [23:16]        rw         */
           uint32 STATUS_READ_CS_DELAY    : HF_BITS_8;  /* [31:24]        rw         */
    } XSPI_FLASH_PROG_STATUS;

    /* 0xC4*/
    struct {
           uint32 STATUS_READ_MAX_CYC     :HF_BITS_32;  /* [31:0]         rw         */
    } XSPI_STATUS_READ_MAX_CYC;

    uint8 zReserved0x0C8[HF_SIZE_8];   /*pad 0x0C8 - 0CF*/

    /* 0xD0*/
    struct {
           uint32 TXFIFO_FULL_THR         : HF_BITS_5;  /* [4:0]          rw         */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 TXFIFO_FILL_LVL         : HF_BITS_6;  /* [13:8]         ro         */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        ro         */
    } XSPI_TXFIFO_FULL_THR;

    /* 0xD4*/
    struct {
           uint32 RXFIFO_EMPTY_THR        : HF_BITS_5;  /* [4:0]          rw         */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 RXFIFO_FILL_LVL         : HF_BITS_6;  /* [13:8]         ro         */
           uint32 RSVD_31_14              :HF_BITS_18;  /* [31:14]        ro         */
    } XSPI_RXFIFO_EMPTY_THR;

    uint8 zReserved0x0D8[HF_SIZE_8];   /*pad 0x0D8 - 0DF*/

    /* 0xE0*/
    struct {
           uint32 TRANS_CS_START_DLY      : HF_BITS_8;  /* [7:0]          rw         */
           uint32 TRANS_CS_END_DLY        : HF_BITS_8;  /* [15:8]         rw         */
           uint32 SINGLE_CS_DLY           : HF_BITS_8;  /* [23:16]        rw         */
           uint32 DIFF_DEV_CS_DLY         : HF_BITS_8;  /* [31:24]        rw         */
    } XSPI_SIGNAL_DELAY_CFG;

    /* 0xE4*/
    struct {
           uint32 CLK_LOOPBACK_EN         : HF_BITS_1;  /* [0]            rw         */
           uint32 CLK_LOOPBACK_DLY        : HF_BITS_4;  /* [4:1]          rw         */
           uint32 RSVD_7_5                : HF_BITS_3;  /* [7:5]          ro         */
           uint32 RDATA_CAP_DLY           : HF_BITS_4;  /* [11:8]         rw         */
           uint32 RSVD_27_12              :HF_BITS_16;  /* [27:12]        ro         */
           uint32 TX_DATA_SEND_CYC_DLY    : HF_BITS_3;  /* [30:28]        rw         */
           uint32 RSVD_31                 : HF_BITS_1;  /* [31]           ro         */
    } XSPI_RDATA_CAP_CFG;

    uint8 zReserved0x0E8[HF_SIZE_24];   /*pad 0x0E8 - 0FF*/

    /* 0x100*/
    struct {
           uint32 TXFIFO_WR_FULL          : HF_BITS_1;  /* [0]            ro         */
           uint32 TXFIFO_WR_NOT_FULL      : HF_BITS_1;  /* [1]            ro         */
           uint32 TXFIFO_WR_OVERFLOW      : HF_BITS_1;  /* [2]            rw1c       */
           uint32 TXFIFO_RD_UNDERFLOW     : HF_BITS_1;  /* [3]            rw1c       */
           uint32 RXFIFO_WR_FULL          : HF_BITS_1;  /* [4]            ro         */
           uint32 RXFIFO_RD_NOT_EMPTY     : HF_BITS_1;  /* [5]            ro         */
           uint32 RXFIFO_WR_OVERFLOW      : HF_BITS_1;  /* [6]            rw1c       */
           uint32 RXFIFO_RD_UNDERFLOW     : HF_BITS_1;  /* [7]            rw1c       */
           uint32 RSVD_11_8               : HF_BITS_4;  /* [11:8]         ro         */
           uint32 AHB_ACCESS_ERR          : HF_BITS_1;  /* [12]           rw1c       */
           uint32 WP_AREA_HIT             : HF_BITS_1;  /* [13]           rw1c       */
           uint32 STATUS_READ_CYC_EXPIRED : HF_BITS_1;  /* [14]           rw1c       */
           uint32 REG_CONFIG_ERR          : HF_BITS_1;  /* [15]           rw1c       */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } XSPI_INT_RPT_FLAG;

    /* 0x104*/
    struct {
           uint32 TXFIFO_WR_FULL_INT_EN   : HF_BITS_1;  /* [0]            rw         */
           uint32 TXFIFO_WR_NOT_FULL_INT_EN: HF_BITS_1;  /* [1]            rw         */
           uint32 TXFIFO_WR_OVERFLOW_INT_EN: HF_BITS_1;  /* [2]            rw         */
           uint32 TXFIFO_RD_UNDERFLOW_INT_EN: HF_BITS_1;  /* [3]            rw         */
           uint32 RXFIFO_WR_FULL_INT_EN   : HF_BITS_1;  /* [4]            rw         */
           uint32 RXFIFO_RD_NOT_EMPTY_INT_EN: HF_BITS_1;  /* [5]            rw         */
           uint32 RXFIFO_WR_OVERFLOW_INT_EN: HF_BITS_1;  /* [6]            rw         */
           uint32 RXFIFO_RD_UNDERFLOW_INT_EN: HF_BITS_1;  /* [7]            rw         */
           uint32 RSVD_11_8               : HF_BITS_4;  /* [11:8]         ro         */
           uint32 AHB_ACCESS_ERR_INT_EN   : HF_BITS_1;  /* [12]           rw         */
           uint32 WP_AREA_HIT_INT_EN      : HF_BITS_1;  /* [13]           rw         */
           uint32 STATUS_READ_CYC_INT_EN  : HF_BITS_1;  /* [14]           rw         */
           uint32 REG_CONFIG_ERR_INT_EN   : HF_BITS_1;  /* [15]           rw       */
           uint32 RSVD_31_16              :HF_BITS_16;  /* [31:16]        ro         */
    } XSPI_INT_EN;

};    /*xspi_reg*/

struct Reg_Xspi_W {
    uint8 zReserved0x00[HF_SIZE_8];   /*pad 0x00 - 07*/
    /* 0x08*/
    uint32 XSPI_REGWEN;
    uint8 zReserved0x0C[HF_SIZE_4];   /*pad 0x0C - 0F*/

    /* 0x10*/
    uint32 XSPI_ENABLE_CFG;
    /* 0x14*/
    uint32 XSPI_MODE_CFG;
    /* 0x18*/
    uint32 XSPI_HYPERRAM_CFG;
    /* 0x1C*/
    uint32 XSPI_BASE_CFG;
    /* 0x20*/
    uint32 XSPI_TRANS_CFG;
    /* 0x24*/
    uint32 XSPI_DFAC_CFG;
    /* 0x28*/
    uint32 XSPI_REMAP_ADDR;
    uint8 zReserved0x02C[HF_SIZE_4];   /*pad 0x02C - 02F*/

    /* 0x30*/
    uint32 XSPI_FLASH_SIZE;
    /* 0x34*/
    uint32 XSPI_FLASH_PROT_CFG;
    /* 0x38*/
    uint32 XSPI_FLASH_PROT_LOW;
    /* 0x3C*/
    uint32 XSPI_FLASH_PROT_HIGH;
    uint8 zReserved0x040[HF_SIZE_16];   /*pad 0x040 - 04F*/

    /* 0x50*/
    uint32 XSPI_RD_CMD_CFG;
    uint8 zReserved0x054[HF_SIZE_4];   /*pad 0x054 - 057*/

    /* 0x58*/
    uint32 XSPI_WR_CMD_CFG;
    uint8 zReserved0x05C[HF_SIZE_68];   /*pad 0x05C - 09F*/

    /* 0xA0*/
    uint32 XSPI_STIAC_CFG;
    /* 0xA4*/
    uint32 XSPI_STIAC_ADDR;
    /* 0xA8*/
    uint32 XSPI_STIAC_RDATA_LOWER;
    /* 0xAC*/
    uint32 XSPI_STIAC_RDATA_UPPER;
    /* 0xB0*/
    uint32 XSPI_STIAC_WDATA_LOWER;
    /* 0xB4*/
    uint32 XSPI_STIAC_WDATA_UPPER;
    uint8 zReserved0x0B8[HF_SIZE_8];   /*pad 0x0B8 - 0BF*/

    /* 0xC0*/
    uint32 XSPI_FLASH_PROG_STATUS;
    /* 0xC4*/
    uint32 XSPI_STATUS_READ_MAX_CYC;
    uint8 zReserved0x0C8[HF_SIZE_8];   /*pad 0x0C8 - 0CF*/

    /* 0xD0*/
    uint32 XSPI_TXFIFO_FULL_THR;
    /* 0xD4*/
    uint32 XSPI_RXFIFO_EMPTY_THR;
    uint8 zReserved0x0D8[HF_SIZE_8];   /*pad 0x0D8 - 0DF*/

    /* 0xE0*/
    uint32 XSPI_SIGNAL_DELAY_CFG;
    /* 0xE4*/
    uint32 XSPI_RDATA_CAP_CFG;
    uint8 zReserved0x0E8[HF_SIZE_24];   /*pad 0x0E8 - 0FF*/

    /* 0x100*/
    uint32 XSPI_INT_RPT_FLAG;
    /* 0x104*/
    uint32 XSPI_INT_EN;
};    /*xspi_reg*/

typedef volatile struct Reg_Xspi_Bf Reg_Xspi_BfType;
typedef volatile struct Reg_Xspi_W Reg_Xspi_WType;
/** @} end of group Platform_Public_TypeDefinition */

/** @defgroup Platform_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Platform_Global_VariableDeclaration */

/** @defgroup Platform_Public_FunctionDeclaration
 *  @{
 */

/** @} end of group Platform_Public_FunctionDeclaration */

/** @} end of group PLATFORM */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /*Z20K148MS_H*/
