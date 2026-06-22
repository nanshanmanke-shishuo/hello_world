/**************************************************************************************************/
/**
 * @file      : Dma_Drv.h
 * @brief     : Dma module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef DMA_DRV_H
#define DMA_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup DMA
 *  @{
 */

/** @defgroup Dma_ Public_MarcoDefinition
 *  @{
 */

/** @} end of group Dma_Public_MacroDefinition */

/** @defgroup Dma_Public_TypeDefinition
 *  @{
 */

/**
 * @brief DMA channel priority type definition
 */
typedef enum
{
    DMA_CHN_PRIORITY0 = 0U, /*!< dma channel priority 0, the lowest */
    DMA_CHN_PRIORITY1,      /*!< dma channel priority 1 */
    DMA_CHN_PRIORITY2,      /*!< dma channel priority 2 */
    DMA_CHN_PRIORITY3,      /*!< dma channel priority 3 */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_CHN_PRIORITY4,      /*!< dma channel priority 4 */
    DMA_CHN_PRIORITY5,      /*!< dma channel priority 5 */
    DMA_CHN_PRIORITY6,      /*!< dma channel priority 6 */
    DMA_CHN_PRIORITY7,      /*!< dma channel priority 7 */
    DMA_CHN_PRIORITY8,      /*!< dma channel priority 8 */
    DMA_CHN_PRIORITY9,      /*!< dma channel priority 9 */
    DMA_CHN_PRIORITY10,     /*!< dma channel priority 10 */
    DMA_CHN_PRIORITY11,     /*!< dma channel priority 11 */
    DMA_CHN_PRIORITY12,     /*!< dma channel priority 12 */
    DMA_CHN_PRIORITY13,     /*!< dma channel priority 13 */
    DMA_CHN_PRIORITY14,     /*!< dma channel priority 14 */
    DMA_CHN_PRIORITY15      /*!< dma channel priority 15, the highest*/
#endif
} Dma_ChannelPriorityType;

/**
 * @brief DMA channel id type definition
 */
typedef enum
{
    DMA_CHANNEL0 = 0U, /*!< dma channel 0 */
    DMA_CHANNEL1,      /*!< dma channel 1 */
    DMA_CHANNEL2,      /*!< dma channel 2 */
    DMA_CHANNEL3,      /*!< dma channel 3 */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_CHANNEL4,      /*!< dma channel 4 */
    DMA_CHANNEL5,      /*!< dma channel 5 */
    DMA_CHANNEL6,      /*!< dma channel 6 */
    DMA_CHANNEL7,      /*!< dma channel 7 */
    DMA_CHANNEL8,      /*!< dma channel 8 */
    DMA_CHANNEL9,      /*!< dma channel 9 */
    DMA_CHANNEL10,     /*!< dma channel 10 */
    DMA_CHANNEL11,     /*!< dma channel 11 */
    DMA_CHANNEL12,     /*!< dma channel 12 */
    DMA_CHANNEL13,     /*!< dma channel 13 */
    DMA_CHANNEL14,     /*!< dma channel 14 */
    DMA_CHANNEL15      /*!< dma channel 15 */
#endif
} Dma_ChannelType;

/**
 * @brief DMA transfer size type definition
 */
typedef enum
{
    DMA_TRANSFER_SIZE_1B = 0U, /*!< dma once transfer size: 1 byte */
    DMA_TRANSFER_SIZE_2B,      /*!< dma once transfer size: 2 bytes */
    DMA_TRANSFER_SIZE_4B       /*!< dma once transfer size: 4 bytes */
} Dma_TransferSizeType;

/**
 * @brief Structure for the DMA hardware request source
 *
 * Defines the structure for the DMA hardware request collections. The user can
 * configure the hardware request into DMAMUX to trigger the DMA transfer
 * accordingly. The index of the hardware request varies according  to the SoC.
 */
typedef enum
{
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_I2S0_TDM               = 0U,   /*!< dma input source: i2s0 tdm */
    DMA_REQ_I2S1_TDM               = 1U,   /*!< dma input source: i2s1 tdm */
#endif
    DMA_REQ_UART0_TX               = 2U,   /*!< dma input source: uart0 tx */
    DMA_REQ_UART0_RX               = 3U,   /*!< dma input source: uart0 rx */
    DMA_REQ_UART1_TX               = 4U,   /*!< dma input source: uart1 tx */
    DMA_REQ_UART1_RX               = 5U,   /*!< dma input source: uart1 rx */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_UART2_TX               = 6U,   /*!< dma input source: uart2 tx */
    DMA_REQ_UART2_RX               = 7U,   /*!< dma input source: uart2 rx */
    DMA_REQ_UART3_TX               = 8U,   /*!< dma input source: uart3 tx */
    DMA_REQ_UART3_RX               = 9U,   /*!< dma input source: uart3 rx */
    DMA_REQ_UART4_TX               = 10U,  /*!< dma input source: uart4 tx */
    DMA_REQ_UART4_RX               = 11U,  /*!< dma input source: uart4 rx */
    DMA_REQ_UART5_TX               = 12U,  /*!< dma input source: uart5 tx */
    DMA_REQ_UART5_RX               = 13U,  /*!< dma input source: uart5 rx */
#endif
    DMA_REQ_SPI0_TX                = 14U,  /*!< dma input source: spi0 tx */
    DMA_REQ_SPI0_RX                = 15U,  /*!< dma input source: spi0 rx */
    DMA_REQ_SPI1_TX                = 16U,  /*!< dma input source: spi1 tx */
    DMA_REQ_SPI1_RX                = 17U,  /*!< dma input source: spi1 rx */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_SPI2_TX                = 18U,  /*!< dma input source: spi2 tx */
    DMA_REQ_SPI2_RX                = 19U,  /*!< dma input source: spi2 rx */
    DMA_REQ_SPI3_TX                = 20U,  /*!< dma input source: spi3 tx */
    DMA_REQ_SPI3_RX                = 21U,  /*!< dma input source: spi3 rx */
#endif
    DMA_REQ_STIM0                  = 22U,  /*!< dma input source: STIM0 */
    DMA_REQ_STIM1                  = 23U,  /*!< dma input source: STIM1 */
    DMA_REQ_STIM2                  = 24U,  /*!< dma input source: STIM2 */
    DMA_REQ_STIM3                  = 25U,  /*!< dma input source: STIM3 */
    DMA_REQ_I2C0_TX                = 26U,  /*!< dma input source: i2c0 tx */
    DMA_REQ_I2C0_RX                = 27U,  /*!< dma input source: i2c0 rx */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_I2C1_TX                = 28U,  /*!< dma input source: i2c1 tx */
    DMA_REQ_I2C1_RX                = 29U,  /*!< dma input source: i2c1 rx */
#endif
    DMA_REQ_CAN0                   = 30U,  /*!< dma input source: can0 */
    DMA_REQ_CAN1                   = 31U,  /*!< dma input source: can1 */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_CAN2                   = 32U,  /*!< dma input source: can2 */
    DMA_REQ_CAN3                   = 33U,  /*!< dma input source: can3 */
    DMA_REQ_CAN4                   = 34U,  /*!< dma input source: can4 */
    DMA_REQ_CAN5                   = 35U,  /*!< dma input source: can5 */
    DMA_REQ_CAN6                   = 36U,  /*!< dma input source: can6 */
    DMA_REQ_CAN7                   = 37U,  /*!< dma input source: can7 */
#endif
    DMA_REQ_TIM0_CHANNEL0          = 38U,  /*!< dma input source: tim0-channel0 */
    DMA_REQ_TIM0_CHANNEL1          = 39U,  /*!< dma input source: tim0-channel1 */
    DMA_REQ_TIM0_CHANNEL2          = 40U,  /*!< dma input source: tim0-channel2 */
    DMA_REQ_TIM0_CHANNEL3          = 41U,  /*!< dma input source: tim0-channel3 */
    DMA_REQ_TIM0_CHANNEL4          = 42U,  /*!< dma input source: tim0-channel4 */
    DMA_REQ_TIM0_CHANNEL5          = 43U,  /*!< dma input source: tim0-channel5 */
    DMA_REQ_TIM0_CHANNEL6          = 44U,  /*!< dma input source: tim0-channel6 */
    DMA_REQ_TIM0_CHANNEL7          = 45U,  /*!< dma input source: tim0-channel7 */
    DMA_REQ_TIM1_CHANNEL0          = 46U,  /*!< dma input source: tim1-channel0 */
    DMA_REQ_TIM1_CHANNEL1          = 47U,  /*!< dma input source: tim1-channel1 */
    DMA_REQ_TIM1_CHANNEL2          = 48U,  /*!< dma input source: tim1-channel2 */
    DMA_REQ_TIM1_CHANNEL3          = 49U,  /*!< dma input source: tim1-channel3 */
    DMA_REQ_TIM1_CHANNEL4          = 50U,  /*!< dma input source: tim1-channel4 */
    DMA_REQ_TIM1_CHANNEL5          = 51U,  /*!< dma input source: tim1-channel5 */
    DMA_REQ_TIM1_CHANNEL6          = 52U,  /*!< dma input source: tim1-channel6 */
    DMA_REQ_TIM1_CHANNEL7          = 53U,  /*!< dma input source: tim1-channel7 */
    DMA_REQ_TIM2_CHANNEL0          = 54U,  /*!< dma input source: tim2-channel0 */
    DMA_REQ_TIM2_CHANNEL1          = 55U,  /*!< dma input source: tim2-channel1 */
    DMA_REQ_TIM2_CHANNEL2          = 56U,  /*!< dma input source: tim2-channel2 */
    DMA_REQ_TIM2_CHANNEL3          = 57U,  /*!< dma input source: tim2-channel3 */
    DMA_REQ_TIM2_CHANNEL4          = 58U,  /*!< dma input source: tim2-channel4 */
    DMA_REQ_TIM2_CHANNEL5          = 59U,  /*!< dma input source: tim2-channel5 */
    DMA_REQ_TIM2_CHANNEL6          = 60U,  /*!< dma input source: tim2-channel6 */
    DMA_REQ_TIM2_CHANNEL7          = 61U,  /*!< dma input source: tim2-channel7 */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_TIM3_CHANNEL0          = 62U,  /*!< dma input source: tim3-channel0 */
    DMA_REQ_TIM3_CHANNEL1          = 63U,  /*!< dma input source: tim3-channel1 */
    DMA_REQ_TIM3_CHANNEL2          = 64U,  /*!< dma input source: tim3-channel2 */
    DMA_REQ_TIM3_CHANNEL3          = 65U,  /*!< dma input source: tim3-channel3 */
    DMA_REQ_TIM3_CHANNEL4          = 66U,  /*!< dma input source: tim3-channel4 */
    DMA_REQ_TIM3_CHANNEL5          = 67U,  /*!< dma input source: tim3-channel5 */
    DMA_REQ_TIM3_CHANNEL6          = 68U,  /*!< dma input source: tim3-channel6 */
    DMA_REQ_TIM3_CHANNEL7          = 69U,  /*!< dma input source: tim3-channel7 */
    DMA_REQ_MCPWM0_CHANNEL0        = 70U,  /*!< dma input source: mcpwm0-channel0 */
    DMA_REQ_MCPWM0_CHANNEL1        = 71U,  /*!< dma input source: mcpwm0-channel1 */
    DMA_REQ_MCPWM0_CHANNEL2        = 72U,  /*!< dma input source: mcpwm0-channel2 */
    DMA_REQ_MCPWM0_CHANNEL3        = 73U,  /*!< dma input source: mcpwm0-channel3 */
    DMA_REQ_MCPWM0_CHANNEL4        = 74U,  /*!< dma input source: mcpwm0-channel4 */
    DMA_REQ_MCPWM0_CHANNEL5        = 75U,  /*!< dma input source: mcpwm0-channel5 */
    DMA_REQ_MCPWM0_CHANNEL6        = 76U,  /*!< dma input source: mcpwm0-channel6 */
    DMA_REQ_MCPWM0_CHANNEL7        = 77U,  /*!< dma input source: mcpwm0-channel7 */
    DMA_REQ_MCPWM1_CHANNEL0        = 78U,  /*!< dma input source: mcpwm1-channel0 */
    DMA_REQ_MCPWM1_CHANNEL1        = 79U,  /*!< dma input source: mcpwm1-channel1 */
    DMA_REQ_MCPWM1_CHANNEL2        = 80U,  /*!< dma input source: mcpwm1-channel2 */
    DMA_REQ_MCPWM1_CHANNEL3        = 81U,  /*!< dma input source: mcpwm1-channel3 */
    DMA_REQ_MCPWM1_CHANNEL4        = 82U,  /*!< dma input source: mcpwm1-channel4 */
    DMA_REQ_MCPWM1_CHANNEL5        = 83U,  /*!< dma input source: mcpwm1-channel5 */
    DMA_REQ_MCPWM1_CHANNEL6        = 84U,  /*!< dma input source: mcpwm1-channel6 */
    DMA_REQ_MCPWM1_CHANNEL7        = 85U,  /*!< dma input source: mcpwm1-channel7 */
    DMA_REQ_WR_XSPI                = 86U,  /*!< dma write request input source: xspi */
    DMA_REQ_RD_XSPI                = 87U,  /*!< dmac read request input source: xspi */
#endif
    DMA_REQ_ADC0_FIFO0             = 88U,  /*!< dma fifo0 request input source: adc0 */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_ADC1_FIFO0             = 89U,  /*!< dma fifo0 request input source: adc1 */
    DMA_REQ_CMP                    = 90U,  /*!< dma input source: cmp */
#endif
    DMA_REQ_PORTA                  = 91U,  /*!< dma input source: PORTA */
    DMA_REQ_PORTB                  = 92U,  /*!< dma input source: PORTB */
    DMA_REQ_PORTC                  = 93U,  /*!< dma input source: PORTC */
    DMA_REQ_PORTD                  = 94U,  /*!< dma input source: PORTD */
    DMA_REQ_PORTE                  = 95U,  /*!< dma input source: PORTE */
    DMA_REQ_DMAMUX_ALWAYS_ENABLED0 = 96U,  /*!< dma input source: always on channel 0 */
    DMA_REQ_DMAMUX_ALWAYS_ENABLED1 = 97U,  /*!< dma input source: always on channel 1 */
    DMA_REQ_HMAC                   = 98U,  /*!< dma input source: hmac */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_SENT0_FD_CHANNEL0      = 99U,  /*!< dma input source: SENT0 FastData-channel0 */
    DMA_REQ_SENT0_FD_CHANNEL1      = 100U, /*!< dma input source: SENT0 FastData-channel1 */
    DMA_REQ_SENT0_SD_CHANNEL0      = 101U, /*!< dma input source: SENT0 SlowData-channel0 */
    DMA_REQ_SENT0_SD_CHANNEL1      = 102U, /*!< dma input source: SENT0 SlowData-channel1 */
#endif
    DMA_REQ_AES_OUT                = 103U, /*!< dma input source: AES-128 output */
    DMA_REQ_AES_IN                 = 104U, /*!< dma input source: AES-128 input */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_SENT0_FD_CHANNEL2      = 105U, /*!< dma input source: SENT0 FastData-channel2 */
    DMA_REQ_SENT0_FD_CHANNEL3      = 106U, /*!< dma input source: SENT0 FastData-channel3 */
    DMA_REQ_SENT0_SD_CHANNEL2      = 107U, /*!< dma input source: SENT0 SlowData-channel2 */
    DMA_REQ_SENT0_SD_CHANNEL3      = 108U, /*!< dma input source: SENT0 SlowData-channel3 */
    DMA_REQ_SENT1_FD_CHANNEL0      = 109U, /*!< dma input source: SENT1 FastData-channel0 */
    DMA_REQ_SENT1_FD_CHANNEL1      = 110U, /*!< dma input source: SENT1 FastData-channel1 */
    DMA_REQ_SENT1_SD_CHANNEL0      = 111U, /*!< dma input source: SENT1 SlowData-channel0 */
    DMA_REQ_SENT1_SD_CHANNEL1      = 112U, /*!< dma input source: SENT1 SlowData-channel1 */
    DMA_REQ_SENT1_FD_CHANNEL2      = 113U, /*!< dma input source: SENT1 FastData-channel2 */
    DMA_REQ_SENT1_FD_CHANNEL3      = 114U, /*!< dma input source: SENT1 FastData-channel3 */
    DMA_REQ_SENT1_SD_CHANNEL2      = 115U, /*!< dma input source: SENT1 SlowData-channel2 */
    DMA_REQ_SENT1_SD_CHANNEL3      = 116U, /*!< dma input source: SENT1 SlowData-channel3 */
    DMA_REQ_SPI4_TX                = 117U, /*!< dma input source: spi4 tx */
    DMA_REQ_SPI4_RX                = 118U, /*!< dma input source: spi4 rx */
    DMA_REQ_SPI5_TX                = 119U, /*!< dma input source: spi5 tx */
    DMA_REQ_SPI5_RX                = 120U, /*!< dma input source: spi5 rx */
    DMA_REQ_I2C2_TX                = 121U, /*!< dma input source: i2c2 tx */
    DMA_REQ_I2C2_RX                = 122U, /*!< dma input source: i2c2 rx */
    DMA_REQ_I2C3_TX                = 123U, /*!< dma input source: i2c3 tx */
    DMA_REQ_I2C3_RX                = 124U, /*!< dma input source: i2c3 rx */
    DMA_REQ_MCPWM2_CHANNEL0        = 125U, /*!< dma input source: mcpwm2-channel0 */
    DMA_REQ_MCPWM2_CHANNEL1        = 126U, /*!< dma input source: mcpwm2-channel1 */
    DMA_REQ_MCPWM2_CHANNEL2        = 127U, /*!< dma input source: mcpwm2-channel2 */
    DMA_REQ_MCPWM2_CHANNEL3        = 128U, /*!< dma input source: mcpwm2-channel3 */
    DMA_REQ_MCPWM2_CHANNEL4        = 129U, /*!< dma input source: mcpwm2-channel4 */
    DMA_REQ_MCPWM2_CHANNEL5        = 130U, /*!< dma input source: mcpwm2-channel5 */
    DMA_REQ_MCPWM2_CHANNEL6        = 131U, /*!< dma input source: mcpwm2-channel6 */
    DMA_REQ_MCPWM2_CHANNEL7        = 132U, /*!< dma input source: mcpwm2-channel7 */
    DMA_REQ_ADC2_FIFO0             = 133U, /*!< dma fifo0 request input source: adc2 */
#endif
    DMA_REQ_ADC0_FIFO1             = 134U, /*!< dma fifo1 request input source: adc0 */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_ADC1_FIFO1             = 135U, /*!< dma fifo1 request input source: adc1 */
    DMA_REQ_ADC2_FIFO1             = 136U, /*!< dma fifo1 request input source: adc2 */
#endif
    DMA_REQ_CTIM_RECF_CHANNEL0     = 137U, /*!< dma channel 0 recf request input source: ctim */
    DMA_REQ_CTIM_RECF_CHANNEL1     = 138U, /*!< dma channel 1 recf request input source: ctim */
    DMA_REQ_CTIM_RECF_CHANNEL2     = 139U, /*!< dma channel 2 recf request input source: ctim */
    DMA_REQ_CTIM_RECF_CHANNEL3     = 140U, /*!< dma channel 3 recf request input source: ctim */
    DMA_REQ_CTIM_FECF_CHANNEL0     = 141U, /*!< dma channel 0 fecf request input source: ctim */
    DMA_REQ_CTIM_FECF_CHANNEL1     = 142U, /*!< dma channel 1 fecf request input source: ctim */
    DMA_REQ_CTIM_FECF_CHANNEL2     = 143U, /*!< dma channel 2 fecf request input source: ctim */
    DMA_REQ_CTIM_FECF_CHANNEL3     = 144U, /*!< dma channel 3 fecf request input source: ctim */
#if (DMA_CHANNEL_NUM == 16U)
    DMA_REQ_I2S0_CHANNEL0          = 145U, /*!< dma input source: i2s0 channel0 */
    DMA_REQ_I2S0_CHANNEL1          = 146U, /*!< dma input source: i2s0 channel1 */
    DMA_REQ_I2S0_CHANNEL2          = 147U, /*!< dma input source: i2s0 channel2 */
    DMA_REQ_I2S0_CHANNEL3          = 148U, /*!< dma input source: i2s0 channel3 */
    DMA_REQ_I2S1_CHANNEL0          = 149U, /*!< dma input source: i2s1 channel0 */
    DMA_REQ_I2S1_CHANNEL1          = 150U, /*!< dma input source: i2s1 channel1 */
    DMA_REQ_I2S1_CHANNEL2          = 151U, /*!< dma input source: i2s1 channel2 */
    DMA_REQ_I2S1_CHANNEL3          = 152U, /*!< dma input source: i2s1 channel3 */
#endif
    DMA_REQ_SOFTWARE               = 255U  /*!< dma software request */
} Dma_RequestSourceType;

/**
 * @brief DMA behavior in debug mode type definition
 */
typedef enum
{
    DMA_DEBUG_CONTINUE = 0U, /*!< continue transfer in debug mode */
    DMA_DEBUG_HALT           /*!< halt next transfer in debug mode */
} Dma_DebugBehaviorType;

/**
 * @brief DMA priority arbitration type definition
 */
typedef enum
{
    DMA_FIXED_PRIORITY_ARBITRATION = 0U, /*!< fixed priority */
    DMA_ROUND_ROBIN_ARBITRATION          /*!< round-robin priority */
} Dma_PriorityArbitrationType;

/**
 * @brief DMA channel preempt type definition
 *
 * Defines the behavior of this channel and other channels in concurrency.
 *
 * When channel DMA request is servicing and a higher priority channel's
 * DMA request assert:
 * - NOSUSPEND: channel DMA service can not be suspended by other channel
 * - SUSPEND: channel DMA service can be suspended by other channel
 *
 * When channel DMA request assert but a lower priority channel's DMA
 * is servicing:
 * - NOPREEMPT: channel DMA request can not preempt a lower priority
 *               channel's service
 * - PREEMPT: channel DMA request can preempt a lower priority channel's
 *            service
 *
 * If a lower priority channel selects NO SUSPEND type, it will not be suspended
 * by any higher priority channel whatever preempt type the high priority channel
 * selects. A higher priority channel can preempt a lower priority channel only
 * when the higher priority channel selects PREEMPT type and the lower priority
 * channel selects SUSPEND type.
 * It is noted that preemption is available only when fixed-priority arbitration
 * is selected. After one suspended channel restored its transfer, it is available
 * for preemption when completes one read/write sequence. After a preempting channel
 * begins execution, it can not be preempted.
 */
typedef enum
{
    DMA_NOSUSPEND_PREEMPT   = 0U, /*!< NO SUSPEND and PREEMPT */
    DMA_NOSUSPEND_NOPREEMPT = 1U, /*!< NO SUSPEND and NO PREEMPT */
    DMA_SUSPEND_PREEMPT     = 2U, /*!< SUSPEND and PREEMPT */
    DMA_SUSPEND_NOPREEMPT   = 3U  /*!< SUSPEND and NO PREEMPT */
} Dma_ChannelPreemptType;

/**
 * @brief DMA behavior type definition when error occur
 */
typedef enum
{
    DMA_ERROR_CONTINUE = 0U, /*!< continue transfer when error occur */
    DMA_ERROR_HALT           /*!< halt next transfer when error occur */
} Dma_ErrorBehaviorType;

/**
 * @brief DMA init config type definition
 */
typedef struct
{
    Dma_DebugBehaviorType DmaDebugBehavior;             /*!< dma behavior in debug mode */
    Dma_PriorityArbitrationType DmaPriorityArbitration; /*!< dma priority arbitration */
    Dma_ErrorBehaviorType DmaErrorBehavior;             /*!< dma behavior in error mode */
} Dma_ConfigType;

/**
 *  @brief DMA interrupt type definition
 */
typedef enum
{
    DMA_INT_ERROR = 0U, /*!< dma error interrupt */
    DMA_INT_DONE,       /*!< dma done interrupt */
    DMA_INT_ALL         /*!< dma all interrupt */
} Dma_IntType;

/**
 *  @brief DMA error type definition
 */
typedef enum
{
    DMA_ERROR_CXE = 0U,    /*!< cancel transfer error */
    DMA_ERROR_PRIORITY,    /*!< dma priority error */
    DMA_ERROR_SRCADDR,     /*!< dma src addr unaligned error */
    DMA_ERROR_SRCOFFSET,   /*!< dma src offset unaligned error */
    DMA_ERROR_DESTADDR,    /*!< dma dest addr unaligned error */
    DMA_ERROR_DESTOFFSET,  /*!< dma dest offset unaligned error */
    DMA_ERROR_TRANSFERNUM, /*!< dma transfer size unaligned error */
    DMA_ERROR_SRCBUS,      /*!< dma src bus error */
    DMA_ERROR_DESTBUS,     /*!< dma dest bus error */
    DMA_ERROR_ALL          /*!< dma all error type */
} Dma_ErrorType;

/**
 *  @brief DMA bus bandwidth control type definition
 */
typedef enum
{
    DMA_BWC_NOSTALL = 0U, /*!< no dma engine stall */
    DMA_BWC_4STALL  = 2U, /*!< dma engine stalls for 4 core clock cycles after each read/write */
    DMA_BWC_8STALL  = 3U  /*!< dma engine stalls for 8 core clock cycles after each read/write */
} Dma_BwcType;

/**
 * @brief DMA transfer configuration.
 *
 * This structure configures the basic source/destination transfer attribute.
 */
typedef struct
{
    Dma_ChannelType Channel; /*!< specifies the channel used for dma transfer */
    Dma_ChannelPriorityType
        ChannelPriority;     /*!< dma channel priority - only used Fixed priority mode */
    Dma_ChannelPreemptType
        ChannelPreempt;      /*!< the behavior of this channel and other channels in concurrency */
    Dma_RequestSourceType Source;    /*!< selects the source of the DMA request for this channel */
    Common_IntMaskType DoneIntMask;  /*!< done interrupt mask
                            - COMMON_UNMASK: enable done interrupt
                            - COMMON_MASK: disable done interrupt */
    Common_IntMaskType ErrorIntMask; /*!< error interrupt mask
                            - COMMON_UNMASK: enable error interrupt
                            - COMMON_MASK: disable error interrupt */
    uint16 MinorLoopNum;             /*!< number of minor loop in a major loop */
    uint32 SrcAddr;                  /*!< address pointing to the source data */
    uint32 DestAddr;                 /*!< address pointing to the destination data */
    sint16 MinorLoopSrcOffset;       /*!< source address offset in minor loop */
    sint16 MinorLoopDestOffset;      /*!< destination address offset in minor loop */
    sint16 MajorLoopSrcOffset;       /*!< source address offset after a major loop done */
    sint16 MajorLoopDestOffset;      /*!< destination address offset after a major loop done */
    uint32 TransferByteNum;          /*!< transfer bytes number in a minor loop */
    Dma_TransferSizeType SrcTransferSize;  /*!< source data transfer size */
    Dma_TransferSizeType DestTransferSize; /*!< destination data transfer size */
    Common_ControlStateType
        DisableRequestAfterDoneCmd;        /*!< disable request after done control
                                      - COMMON_ENABLE: disable channel request after done
                                      - COMMON_DISABLE: enable channel request after done */
    Dma_BwcType BwcStall;                  /*!< bus bandwidth Control */
} Dma_TransferConfigType;

/** @} end of group Dma_Public_TypeDefinition  */

/** @defgroup Dma_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Dma_Global_VariableDeclaration */

/** @defgroup Dma_Public_FunctionDeclaration
 *  @brief DMA functions declaration
 *  @{
 */
/**
 * @brief      select dmamux input source Function
 *
 * @param[in]  OutChannel:     output channel id.
 * @param[in]  QuestSource:    request source.
 *
 * @return     None
 *
 */
void Dmamux_SelChannelSource(const Dma_ChannelType OutChannel,
                             const Dma_RequestSourceType QuestSource);

/**
 * @brief      enable dmamux output channel Function
 *
 * @param[in]  OutChannel:     output channel id.
 *
 * @return     None
 *
 */
void Dmamux_OutputChannelEnable(const Dma_ChannelType OutChannel);

/**
 * @brief      disable dmamux output channel Function
 *
 * @param[in]  OutChannel:     output channel id.
 *
 * @return     None
 *
 */
void Dmamux_OutputChannelDisable(const Dma_ChannelType OutChannel);

/**
 * @brief      dma Initializes Function
 *
 * @param[in]  DmaConfigPtr: Pointer to a DMA configuration structure. NULL_PTR is invalid.
 *
 * @return     None
 *
 */
void Dma_Init(const Dma_ConfigType * const DmaConfigPtr);

/**
 * @brief      get dma busy Status Function
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType: busy Status.
 *
 */
Common_FlagStatusType Dma_GetDmaBusyStatus(void);

/**
 * @brief      halt dma Function
 *
 * @param[in]  Cmd: halt control
 *                  - COMMON_ENABLE: stall the dma start a new channels for transfer
 *                  - COMMON_DISABLE: dma is not stall
 *
 * @return     None
 *
 */
void Dma_HaltControl(const Common_ControlStateType Cmd);

/**
 * @brief      get dma halt Status Function
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType: whether dma halt is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetHaltStatus(void);

/**
 * @brief      cancel dma transfer Function
 *
 * @param none
 *
 * @return     None
 *
 */
void Dma_CancelTransfer(void);

/**
 * @brief      cancel dma transfer and generate cancel dma transfer error Function
 *
 * @param      none
 *
 * @return     None.
 *
 * @note       In addition to cancelling the transfer, this function treats the cancel as an error
 *             condition, thus updating the Error Status register (DMA_ES) and generating an error
 *             interrupt.
 */
void Dma_CancelTransferWithErrorFlagSet(void);

/**
 * @brief      get dma cancel transfer Status Function
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType: whether dma transfer cancel is completed or not.
 * @retval     COMMON_SET: cancel is operating
 * @retval     COMMON_RESET: the cancel has been done
 *
 */
Common_FlagStatusType Dma_GetCancelStatus(void);

/**
 * @brief      set dma priority arbitration mode Function
 *
 * @param[in]  Arbitration: arbitration mode
 *
 * @return     None
 *
 */
void Dma_SetPriorityArbitrationMode(const Dma_PriorityArbitrationType Arbitration);

/**
 * @brief       get dma current priority arbitration mode Function
 *
 * @param[in]  None
 *
 * @return     Dma_PriorityArbitrationType: current priority arbitration mode.
 *
 */
Dma_PriorityArbitrationType Dma_GetPriorityArbitrationMode(void);

/**
 * @brief      enable dma channel request Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_ChannelRequestEnable(const Dma_ChannelType Channel);

/**
 * @brief      disable dma channel request Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_ChannelRequestDisable(const Dma_ChannelType Channel);

/**
 * @brief      get dma channel request Status Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether dma channel request enable bit is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetChannelRequestStatus(const Dma_ChannelType Channel);

/**
 * @brief      set dma channel priority Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Priority: channel priority
 *
 * @return     None
 *
 */
void Dma_SetChannelPriority(const Dma_ChannelType Channel, const Dma_ChannelPriorityType Priority);

/**
 * @brief      get dma channel priority Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Dma_ChannelPriorityType: channel priority.
 *
 */
Dma_ChannelPriorityType Dma_GetChannelPriority(const Dma_ChannelType Channel);

/**
 * @brief      set dma channel preempt type Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Preempt: channel preempt type
 *
 * @return     None
 *
 */
void Dma_SetChannelPreempt(const Dma_ChannelType Channel, const Dma_ChannelPreemptType Preempt);

/**
 * @brief      get dma channel preempt type Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Dma_ChannelPreemptType: channel preempt type.
 *
 */
Dma_ChannelPreemptType Dma_GetChannelPreempt(const Dma_ChannelType Channel);

/**
 * @brief      set dma source address Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Address: dma transfer source address.
 *
 * @return     None
 *
 */
void Dma_SetSrcAddr(const Dma_ChannelType Channel, const uint32 Address);

/**
 * @brief      get dma source address Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint32: dma source address.
 *
 */
uint32 Dma_GetSrcAddr(const Dma_ChannelType Channel);

/**
 * @brief      set dma destination address Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Address: dma transfer destination address
 *
 * @return     None
 *
 */
void Dma_SetDestAddr(const Dma_ChannelType Channel, const uint32 Address);

/**
 * @brief      get dma destination address Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint32:dma destination address.
 *
 */
uint32 Dma_GetDestAddr(const Dma_ChannelType Channel);

/**
 * @brief      set dma source address offset in minor loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma source address offset in minor loop
 *
 * @return     None
 *
 */
void Dma_SetMinorLoopSrcOffset(const Dma_ChannelType Channel, const sint16 Offset);

/**
 * @brief      set dma destination address offset in minor loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma destination address offset in minor loop
 *
 * @return     None
 *
 */
void Dma_SetMinorLoopDestOffset(const Dma_ChannelType Channel, const sint16 Offset);

/**
 * @brief      set dma source address offset after a major loop done Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma source address offset after a major loop done
 *
 * @return     None
 *
 */
void Dma_SetMajorLoopSrcOffset(const Dma_ChannelType Channel, const sint16 Offset);

/**
 * @brief      set dma destination address offset after a major loop done Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma destination address offset after a major loop done
 *
 * @return     None
 *
 */
void Dma_SetMajorLoopDestOffset(const Dma_ChannelType Channel, const sint16 Offset);

/**
 * @brief      set total number of minor loop in a major loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Num: number of minor loop in a major loop
 *
 * @return     None
 *
 */
void Dma_SetMinorLoopNum(const Dma_ChannelType Channel, const uint16 Num);

/**
 * @brief      get total number of minor loop in one major loop Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint16: number of minor loop in a major loop.
 *
 */
uint16 Dma_GetMinorLoopNum(const Dma_ChannelType Channel);

/**
 * @brief      get number of minor loop that not finished in one major loop Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint16: number of rest minor loop in a major loop.
 *
 */
uint16 Dma_GetRestMinorLoopNum(const Dma_ChannelType Channel);

/**
 * @brief      set dma source transfer size Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Size: dma source transfer size
 *
 * @return     None
 *
 */
void Dma_SetSrcTransferSize(const Dma_ChannelType Channel, const Dma_TransferSizeType Size);

/**
 * @brief      set dma destination transfer size Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Size: dma destination transfer size
 *
 * @return     None
 *
 */
void Dma_SetDestTransferSize(const Dma_ChannelType Channel, const Dma_TransferSizeType Size);

/**
 * @brief      bus bandwidth control function which decides how many clock cycles
 *             to stall for DMA engine after each read/write
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  BwcStall: dma engine stalls after each read/write
 *
 * @return     None
 *
 */
void Dma_SetBwcStall(const Dma_ChannelType Channel, const Dma_BwcType BwcStall);

/**
 * @brief      set dma transfer num of bytes in a minor loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Num: dma transfer num of bytes in a minor loop
 *
 * @return     None
 *
 */
void Dma_SetTransferByteNum(const Dma_ChannelType Channel, const uint32 Num);

/**
 * @brief      disables/enables the DMA request after the transfer complete Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Cmd: disable request after done
 *                  - COMMON_ENABLE: disables the DMA request after the transfer complete
 *                  - COMMON_DISABLE: enables the DMA request after the transfer complete
 *
 * @return     None
 *
 */
void Dma_SetDisableRequestAfterDone(const Dma_ChannelType Channel,
                                    const Common_ControlStateType Cmd);

/**
 * @brief      software trigger one channel dma transfer Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_TriggerChannelStart(const Dma_ChannelType Channel);

#if (DMA_CHANNEL_NUM == 16U)
/**
 * @brief      software trigger all channel dma transfer Function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_TriggerAllChannelStart(void);
#endif

/**
 * @brief      get one channel hardware DMA request Status Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether a channel hardware DMA request is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetHwRequestStatus(const Dma_ChannelType Channel);

/**
 * @brief      get dma last error Status Function
 *
 * @param[in]  Error: error type
 *
 * @return     Common_FlagStatusType: whether a dma error is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetLastErrorStatus(const Dma_ErrorType Error);

/**
 * @brief      get last error channel id Function
 *
 * @param[in]  None
 *
 * @return     Dma_ChannelType: channel which occur the last error
 *
 */
Dma_ChannelType Dma_GetLastErrorChannel(void);

/**
 * @brief      get channel int flag Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 *
 * @return     Common_IntStatusType: whether a channel int is asserted or not.
 *
 */
Common_IntStatusType Dma_GetIntStatus(const Dma_ChannelType Channel, const Dma_IntType IntType);

/**
 * @brief      clear channel int flag Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 *
 * @return     None
 *
 */
void Dma_ClearIntStatus(const Dma_ChannelType Channel, const Dma_IntType IntType);

/**
 * @brief      clear all channels int flag Function
 *
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 *
 * @return     None
 *
 */
void Dma_ClearAllChannelsIntStatus(const Dma_IntType IntType);

/**
 * @brief      get channel done flag Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether a channel done flag is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetDoneStatus(const Dma_ChannelType Channel);

/**
 * @brief      clear channel done flag Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_ClearDoneStatus(const Dma_ChannelType Channel);

/**
 * @brief      clear all channels done flag Function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_ClearAllChannelsDoneStatus(void);

/**
 * @brief      get channel busy Status Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether a channel is busy or not.
 *
 */
Common_FlagStatusType Dma_GetChannelBusyStatus(const Dma_ChannelType Channel);

/**
 * @brief      set channel int mask Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 * @param[in]  IntMask: int mask
 *
 * @return     None
 *
 */
void Dma_IntMask(const Dma_ChannelType Channel, const Dma_IntType IntType,
                 const Common_IntMaskType IntMask);

/**
 * @brief      Install callback function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: select interrupt type. DMA_INT_ALL is invalid.
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 * @param[in]  CbFun: indicate callback function
 *
 * @return    none
 *
 */
void Dma_InstallCallBackFunc(const Dma_ChannelType Channel, const Dma_IntType IntType,
                             Isr_CbFuncType * const CbFun);

/**
 * @brief      dma transfer config Function
 *
 * @param[in]  Config:   Pointer to dma transfer configuration structure. NULL_PTR is invalid.
 *
 * @return     Common_ResultStatusType: function execution result
 *
 */
Common_ResultStatusType Dma_ConfigTransfer(const Dma_TransferConfigType * const Config);

/** @} end of group Dma_Public_FunctionDeclaration */

/** @} end of group DMA */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* DMA_DRV_H */
