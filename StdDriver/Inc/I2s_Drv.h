/**************************************************************************************************/
/**
 * @file      : I2s_Drv.h
 * @brief     : I2S module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef I2S_DRV_H
#define I2S_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup I2S
 *  @{
 */

/** @defgroup I2s_Public_MacroDefinition
 *  @{
 */
#define I2S_CHANNEL_NUM  (4U)
#define I2S_INSTANCE_NUM (2U)
/** @} end of group I2s_Public_MacroDefinition */

/** @defgroup I2s_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief TDM channel id definition
 */
typedef enum
{
    I2S_TDM_CHANNEL0_ID = 0U, /*!< TDM Channel0 */
    I2S_TDM_CHANNEL1_ID = 1U, /*!< TDM Channel1 */
    I2S_TDM_CHANNEL2_ID = 2U, /*!< TDM Channel2 */
    I2S_TDM_CHANNEL3_ID = 3U, /*!< TDM Channel3 */
    I2S_TDM_CHANNEL4_ID = 4U, /*!< TDM Channel4 */
    I2S_TDM_CHANNEL5_ID = 5U, /*!< TDM Channel5 */
    I2S_TDM_CHANNEL6_ID = 6U, /*!< TDM Channel6 */
    I2S_TDM_CHANNEL7_ID = 7U  /*!< TDM Channel7 */
} I2s_TdmChannelIdType;

/**
 *  @brief I2S No. type definition
 */
typedef enum
{
    I2S_ID_0 = 0U, /*!< I2S0  */
    I2S_ID_1 = 1U  /*!< I2S1  */
} I2s_IdType;

/**
 *  @brief I2S channel id definition
 */
typedef enum
{
    I2S_CHANNEL0_ID = 0U, /*!< I2S Channel0 */
    I2S_CHANNEL1_ID = 1U, /*!< I2S Channel1 */
    I2S_CHANNEL2_ID = 2U, /*!< I2S Channel2 */
    I2S_CHANNEL3_ID = 3U  /*!< I2S Channel3 */
} I2s_ChannelIdType;

/**
 *  @brief I2S master and slave type definition
 */
typedef enum
{
    I2S_MODE_SLAVE = 0U, /*!< I2S Slave Mode */
    I2S_MODE_MASTER = 1U /*!< I2S Master Mode */
} I2s_ModeType;

/**
 *  @brief I2S and TDM type definition
 */
typedef enum
{
    I2S_TDM_MODE = 0U, /*!< TDM Mode */
    I2S_MODE = 1U      /*!< I2S Mode */
} I2s_TdmChooseType;

/**
 *  @brief I2S gate bclk cycles definition
 */
typedef enum
{
    I2S_NO_BCLK_GATING = 0U,          /*!< I2S No Gating */
    I2S_BCLK_GATED_AFTER_12BCLK = 1U, /*!< I2S gated after the 12 serial bit clock cycles */
    I2S_BCLK_GATED_AFTER_16BCLK = 2U, /*!< I2S gated after the 16 serial bit clock cycles */
    I2S_BCLK_GATED_AFTER_20BCLK = 3U, /*!< I2S gated after the 20 serial bit clock cycles */
    I2S_BCLK_GATED_AFTER_24BCLK = 4U  /*!< I2S gated after the 24 serial bit clock cycles */
} I2s_NumBclkGateType;

/**
 *  @brief I2S bclk cycles definition
 */
typedef enum
{
    I2S_BCLK_16_CYCLES = 0U, /*!< I2S left or right word line contains 16 bit clock cycles */
    I2S_BCLK_24_CYCLES = 1U, /*!< I2S left or right word line contains 24 bit clock cycles */
    I2S_BCLK_32_CYCLES = 2U  /*!< I2S left or right word line contains 32 bit clock cycles */
} I2s_BclkNumType;

/**
 *  @brief I2S audio resolution definition
 */
typedef enum
{
    I2S_AUDIO_RESOLUTION_12BIT = 0x1U, /*!< I2S 12-bit resolution */
    I2S_AUDIO_RESOLUTION_16BIT = 0x2U, /*!< I2S 16-bit resolution */
    I2S_AUDIO_RESOLUTION_20BIT = 0x3U, /*!< I2S 20-bit resolution */
    I2S_AUDIO_RESOLUTION_24BIT = 0x4U, /*!< I2S 24-bit resolution */
    I2S_AUDIO_RESOLUTION_32BIT = 0x5U  /*!< I2S 32-bit resolution */
} I2s_AudioResolutionType;

/**
 *  @brief I2S FIFO trigger level definition
 */
typedef enum
{
    I2S_TRIGGER_LEVEL_DEPTH_0 = 0U, /*!< I2S Trigger Level 0 */
    I2S_TRIGGER_LEVEL_DEPTH_1 = 1U, /*!< I2S Trigger Level 1 */
    I2S_TRIGGER_LEVEL_DEPTH_2 = 2U, /*!< I2S Trigger Level 2 */
    I2S_TRIGGER_LEVEL_DEPTH_3 = 3U, /*!< I2S Trigger Level 3 */
    I2S_TRIGGER_LEVEL_DEPTH_4 = 4U, /*!< I2S Trigger Level 4 */
    I2S_TRIGGER_LEVEL_DEPTH_5 = 5U, /*!< I2S Trigger Level 5 */
    I2S_TRIGGER_LEVEL_DEPTH_6 = 6U, /*!< I2S Trigger Level 6 */
    I2S_TRIGGER_LEVEL_DEPTH_7 = 7U  /*!< I2S Trigger Level 7 */
} I2s_FifoTriggerLevelType;

/**
 *  @brief I2S transfer Mode select: cyclic Mode, left channel Mode, right channel Mode.
 */
typedef enum
{
    I2S_CYCLIC_MODE = 0U,       /*!< I2S Cycle mode */
    I2S_LEFT_CHANNEL_MODE = 1U, /*!< I2S Left mode */
    I2S_RIGHT_CHANNEL_MODE = 2U /*!< I2S Right mode */
} I2s_TransferModeType;

/**
 *  @brief I2S Interrupt typedef
 */
typedef enum
{
    I2S_RXFIFO_DATA_AVAILABLE_INT = 0U, /*!< I2S receive fifo data available interrupt */
    I2S_RXFIFO_ERR_INT = 1U,            /*!< I2S receive fifo overrun interrupt */
    I2S_TXFIFO_EMPTY_INT = 2U,          /*!< I2S transmit fifo empty interrupt */
    I2S_TXFIFO_ERR_INT = 3U,            /*!< I2S transmit fifo overrun interrupt */
    I2S_INT_ALL                         /*!< ALL I2S interrupt */
} I2s_InterruptType;

/**
 *  @brief I2S Interrupt typedef
 */
typedef enum
{
    I2S_TDM_TXFIFO_EMPTY_INT = 0U,          /*!< TDM TXFIFO empty interrupt */
    I2S_TDM_RXFIFO_DATA_AVAILABLE_INT = 1U, /*!< TDM RXFIFO data available interrupt */
    I2S_TDM_TXFIFO_ERR_INT = 2U,            /*!< TDM TxFIFO error interrupt*/
    I2S_TDM_RXFIFO_ERR_INT = 3U,            /*!< TDM FxFIFO error interrupt*/
    I2S_TDM_INT_ALL                         /*!< ALL TDM interrupt */
} I2s_TdmInterruptType;

/**
 *  @brief I2S Interrupt Status typedef
 */
typedef enum
{
    I2S_INT_STATUS_RX_FULL = 4U,  /*!< I2S RxFIFO Full Trigger Level Reach Status */
    I2S_INT_STATUS_RX_ERR = 5U,   /*!< I2S RxFIFO Full Overrun Status */
    I2S_INT_STATUS_TX_EMPTY = 6U, /*!< I2S TxFIFO Empty Trigger Level Reach Status */
    I2S_INT_STATUS_TX_ERR = 7U    /*!< I2S TxFIFO Overrun Status */
} I2s_IntStatusType;

/**
 *  @brief I2S Interrupt Status typedef
 */
typedef enum
{
    I2S_TDM_INT_STATUS_EMPTY = 8U,        /*!< TDM TxFIFO Empty Trigger Level Reach Status*/
    I2S_TDM_INT_STATUS_RX_AVAILABLE = 9U, /*!< TDM RxFIFO Data Available Status */
    I2S_TDM_INT_STATUS_TX_ERR = 10U,      /*!< TDM TxFIFO Error Status */
    I2S_TDM_INT_STATUS_RX_ERR = 11U       /*!< TDM RxFIFO Error Status */
} I2s_TdmIntStatusType;

/**
 *  @brief I2S channel feature definition
 */
typedef enum
{
    I2S_CHANNEL_DISABLE = 0U, /*!< Disable I2S Channel Transmit and Receive Feature */
    I2S_CHANNEL_ENABLE = 1U   /*!< Enable I2S Channel Transmit and Receive Feature */
} I2s_ChannelEnableType;

/**
 *  @brief TDM channel number
 */
typedef enum
{
    I2S_TDM_2CH = 0U, /*!< TDM 2ch */
    I2S_TDM_4CH,      /*!< TDM 4ch */
    I2S_TDM_6CH,      /*!< TDM 6ch */
    I2S_TDM_8CH       /*!< TDM 8ch */
} I2s_TdmChannelNumType;

/**
 *  @brief TDM fsync width
 */
typedef enum
{
    I2S_TDM_WIDTH1 = 0U, /*!< 1 clock cycle */
    I2S_TDM_WIDTH2,      /*!< 1 channel block(32 clock cycles)*/
    I2S_TDM_WIDTH3       /*!< 1/2 TDM channels block*/
} I2s_TdmFsyncWidthType;

/**
 *  @brief I2S channel feature enable structure definition
 */
typedef struct
{
    I2s_ChannelEnableType Channels[I2S_CHANNEL_NUM]; /*!< I2S Channel0~3 function Status */
} I2s_ChannelsEnableConfigType;

/**
 *  @brief I2S configuration structure typedef
 */
typedef struct
{
    I2s_ModeType Mode;                  /*!< Configure I2S Mode:
                                            - I2S_MODE_SLAVE: I2S Slave Mode Select
                                            - I2S_MODE_MASTER: I2S Master Mode Select
                                        */
    I2s_NumBclkGateType I2sNumBclkGate; /*!< Configure I2S gate bclk cycles:
                                                - I2S_NO_BCLK_GATING: I2S No Gating
                                                - I2S_BCLK_GATED_AFTER_12BCLK: I2S gated
                                                    after the 12 serial bit clock cycles
                                                - I2S_BCLK_GATED_AFTER_16BCLK: I2S gated
                                                    after the 16 serial bit clock cycles
                                                - I2S_BCLK_GATED_AFTER_20BCLK: I2S gated
                                                    after the 20 serial bit clock cycles
                                                - I2S_BCLK_GATED_AFTER_24BCLK: I2S gated
                                                    after the 24 serial bit clock cycles
                                                - I2S_BCLK_GATED_AFTER_32BCLK: I2S gated
                                                    after the 32 serial bit clock cycles
                                        */
    I2s_BclkNumType I2sBclkNum;         /*!< Configure I2S bclk cycles in left or right word line:
                                                        - I2S_BCLK_16_CYCLES: word line contains
                                                                              16 bit clock cycles
                                                        - I2S_BCLK_24_CYCLES: word line contains 24
                                                                                bit clock cycles
                                                        - I2S_BCLK_32_CYCLES: word line contains 32
                                                                                bit clock cycles
                                        */
    uint8 MasterClkDiv;                 /*!< Configure I2S master clock divider,
                                        actual division value is (MasterClkDiv+1)*2
                                        */
    I2s_AudioResolutionType AudioResolution;          /*!< Configure I2S channel resolution:
                                                          - I2S_AUDIO_RESOLUTION_12BIT: I2S 12 bit
                                                                          audio resolution
                                                          - I2S_AUDIO_RESOLUTION_16BIT: I2S 16 bit
                                                                          audio resolution
                                                          - I2S_AUDIO_RESOLUTION_20BIT: I2S 20 bit
                                                                          audio resolution
                                                          - I2S_AUDIO_RESOLUTION_24BIT: I2S 24 bit
                                                                          audio resolution
                                                          - I2S_AUDIO_RESOLUTION_32BIT: I2S 32 bit
                                                                          audio resolution
                                                      */
    I2s_FifoTriggerLevelType RxfifoFullTriggerLevel;  /*!< Configure I2S channel receive FIFO full
                                                                      trigger level:
                                                      - I2S_TRIGGER_LEVEL_DEPTH_0: I2S receive
                                                                      FIFO trigger level 0
                                                      ......
                                                      - I2S_TRIGGER_LEVEL_DEPTH_15: I2S receive
                                                                      FIFO trigger level 7
                                                      */
    I2s_FifoTriggerLevelType TxfifoEmptyTriggerLevel; /*!< Configure I2S channel transmit
                                                                       FIFO empty trigger level:
                                                      - I2S_TRIGGER_LEVEL_DEPTH_0:
                                                      I2S transmit FIFO empty trigger level 0
                                                      ......
                                                      - I2S_TRIGGER_LEVEL_DEPTH_7:
                                                       I2S transmit FIFO empty trigger level 7
                                                      */
} I2s_ConfigType;

/**
 *  @brief TDM configuration structure typedef
 */
typedef struct
{
    I2s_ModeType Mode;                  /*!< Configure I2S Mode:
                                            - I2S_MODE_SLAVE: I2S Slave Mode Select
                                            - I2S_MODE_MASTER: I2S Master Mode Select
                                        */
    I2s_NumBclkGateType I2sNumBclkGate; /*!< Configure I2S gate bclk cycles:
                                            - I2S_NO_BCLK_GATING: I2S No Gating
                                            - I2S_BCLK_GATED_AFTER_12BCLK: I2S gated after the 12
                                                                serial bit clock cycles
                                            - I2S_BCLK_GATED_AFTER_16BCLK: I2S gated after the 16
                                                                serial bit clock cycles
                                            - I2S_BCLK_GATED_AFTER_20BCLK: I2S gated after the 20
                                                                serial bit clock cycles
                                            - I2S_BCLK_GATED_AFTER_24BCLK: I2S gated after the 24
                                                                serial bit clock cycles
                                            - I2S_BCLK_GATED_AFTER_32BCLK: I2S gated after the 32
                                                                serial bit clock cycles
                                        */
    I2s_BclkNumType I2sBclkNum;         /*!< Configure I2S bclk cycles in left or right word line:
                                            - I2S_BCLK_16_CYCLES: word line contains 16 bit clock
                                                                cycles
                                            - I2S_BCLK_24_CYCLES: word line contains 24 bit clock
                                                                cycles
                                            - I2S_BCLK_32_CYCLES: word line contains 32 bit clock
                                                                cycles
                                        */
    uint8 MasterClkDiv;                 /*!< Configure I2S master clock divider, actual division
                                            value is (MasterClkDiv+1)*2 */
    I2s_TdmChannelNumType ChannelNum;   /*!< Configure TDM channel number
                                            - TDM 2ch
                                            - TDM 4ch
                                            - TDM 6ch
                                            - TDM 8ch
                                        */
    I2s_TdmFsyncWidthType Fsyncwidth;   /*!< Configure TDM fsync width:
                                           -0 :1 clock cycle
                                           -1 :1 channel block(32 clock cycles)
                                           -2 :1/2 TDM channels block
                                       */
    I2s_AudioResolutionType AudioResolution; /*!< Configure TDM channel resolution:
                                                   - I2S_AUDIO_RESOLUTION_12BIT: I2S 12 bit audio
                                                                          resolution
                                                   - I2S_AUDIO_RESOLUTION_16BIT: I2S 16 bit audio
                                                                          resolution
                                                   - I2S_AUDIO_RESOLUTION_20BIT: I2S 20 bit audio
                                                                          resolution
                                                   - I2S_AUDIO_RESOLUTION_24BIT: I2S 24 bit audio
                                                                          resolution
                                                   - I2S_AUDIO_RESOLUTION_32BIT: I2S 32 bit audio
                                                                          resolution
                                              */

    I2s_FifoTriggerLevelType RxfifoFullTriggerLevel;  /*!< Configure TDM channel receive FIFO
                                                          full trigger level:
                                                          - I2S_TRIGGER_LEVEL_DEPTH_0: I2S receive
                                                          FIFO trigger level 0
                                                          ......
                                                          - I2S_TRIGGER_LEVEL_DEPTH_7: I2S receive
                                                          FIFO trigger level 7
                                                     */
    I2s_FifoTriggerLevelType TxfifoEmptyTriggerLevel; /*!< Configure TDM channel transmit FIFO
                                                          empty trigger level:
                                                          - I2S_TRIGGER_LEVEL_DEPTH_0:
                                                          I2S transmit FIFO empty trigger level 0
                                                          ......
                                                          - I2S_TRIGGER_LEVEL_DEPTH_7:
                                                          I2S transmit FIFO empty trigger level 7
                                                      */
} I2s_TdmConfigType;

/** @} end of group I2s_Public_TypeDefinition*/

/** @defgroup I2s_Global_VariableDeclaration
 *  @{
 */

/** @} end of group I2s_Global_VariableDeclaration */

/** @defgroup I2s_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Install call back function
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  I2sIntType:      Specified interrupt type. I2S_INT_ALL is invalid.
 *                                  - TXFIFO_OVERRUN_INT
 *                                  - TXFIFO_EMPTY_INT
 *                                  - RXFIFO_OVERRUN_INT
 *                                  - RXFIFO_DATA_AVAILABLE_INT
 * @param[in]  CbFun:           Pointer to callback function.
 *
 * @return     none
 *
 */
void I2s_InstallCallBackFunc(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                             const I2s_InterruptType I2sIntType, Isr_CbFuncType *const CbFun);

/**
 * @brief      Install call back function
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  TdmIntType:      Specified interrupt type. I2S_TDM_INT_ALL is invalid.
 *                                  - I2S_TDM_TXFIFO_EMPTY_INT
 *                                  - I2S_TDM_RXFIFO_DATA_AVAILABLE_INT
 *                                  - I2S_TDM_TXFIFO_ERR_INT
 *                                  - I2S_TDM_RXFIFO_ERR_INT
 * @param[in]  CbFun:           Pointer to callback function.
 *
 * @return none
 *
 */
void I2s_TdmInstallCallBackFunc(const I2s_IdType I2sId, const I2s_TdmInterruptType TdmIntType,
                                Isr_CbFuncType *const CbFun);

/**
 * @brief       Reset all I2S Receiver FIFO contents.
 *
 * @param[in]   I2sId: Select the I2S ID:
 *                     - I2S_ID_0
 *                     - I2S_ID_1
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It can only be reset when I2S_RX_EN = 0
 *
 */
Common_ResultStatusType I2s_ResetAllRxfifo(const I2s_IdType I2sId);

/**
 * @brief       Reset all I2S Transmit FIFO contents.
 *
 * @param[in]   I2sId: Select the I2S ID:
 *                     - I2S_ID_0
 *                     - I2S_ID_1
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It can only be reset when I2S_TX_EN = 0
 *
 */
Common_ResultStatusType I2s_ResetAllTxfifo(const I2s_IdType I2sId);

/**
 * @brief       Enable or disable the I2S receiver.
 *
 * @param[in]   I2sId:  Select the I2S ID:
 *                      - I2S_ID_0
 *                      - I2S_ID_1
 * @param[in]   Status: Select the I2s receiver Status.
 *                      - COMMON_ENABLE
 *                      - COMMON_DISABLE
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It can only be enabled when I2S transmit is disabled.
 *
 */
Common_ResultStatusType I2s_EnableReceiver(const I2s_IdType              I2sId,
                                           const Common_ControlStateType Status);

/**
 * @brief       Enable or disable the I2S transmitter.
 *
 * @param[in]   I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]   Status:          Select the I2s transmitter Status.
 *                                  - COMMON_ENABLE
 *                                  - COMMON_DISABLE
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It can only be enabled when I2S receive is disabled.
 *
 */
Common_ResultStatusType I2s_EnableTransmitter(const I2s_IdType              I2sId,
                                              const Common_ControlStateType Status);

/**
 * @brief      Configure the I2S audio master clock divider.
 *             Actual division value is (MCK_DIV+1)*2
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                              - I2S_ID_0
 *                              - I2S_ID_1
 * @param[in]  MasterClkDiv:    I2S Master Clock divider.
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note       The MasterClkDiv value is supported from 0x6 to 0xff.
 *             It's valid only during I2S master mode. And it can only be configured when
 *             I2S_MODULE_EN = 0 and I2S_MASTER_EN = 0.
 *
 */
Common_ResultStatusType I2s_SetMasterClkDiv(const I2s_IdType I2sId, const uint8 MasterClkDiv);

/**
 * @brief      Enable or disable the Tdm interrupt
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  IntType:         I2S interrupt type.
 *                                  - I2S_TDM_TXFIFO_EMPTY_INT
 *                                  - I2S_TDM_RXFIFO_DATA_AVAILABLE_INT
 *                                  - I2S_TDM_TXFIFO_ERR_INT
 *                                  - I2S_TDM_RXFIFO_ERR_INT
 *                                  - I2S_TDM_INT_ALL
 * @param[in]  IntMask:         COMMON_MASK/COMMON_UNMASK
 *
 * @return     none
 *
 */
void I2s_TdmIntMask(const I2s_IdType I2sId, const I2s_TdmInterruptType IntType,
                    const Common_IntMaskType IntMask);

/**
 * @brief       Configure the I2S bclk gated cycles.
 *
 * @param[in]   I2sId:          Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]   I2sNumBclkGate: I2S gated after the num of bclk cycles:
 *                                  - I2S_NO_BCLK_GATING
 *                                  - I2S_BCLK_GATED_AFTER_12BCLK
 *                                  - I2S_BCLK_GATED_AFTER_16BCLK
 *                                  - I2S_BCLK_GATED_AFTER_20BCLK
 *                                  - I2S_BCLK_GATED_AFTER_24BCLK
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It's valid only during I2S master mode. And it can only be configured when
 *              I2S_MODULE_EN = 0.
 *
 */
Common_ResultStatusType I2s_SetGateBclkNum(const I2s_IdType          I2sId,
                                           const I2s_NumBclkGateType I2sNumBclkGate);

/**
 * @brief      Set the I2S number of bclk cycles during left or right word line.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  I2sBclkNum:      I2S number of bclk cycles during left or right word line:
 *                                  - I2S_BCLK_16_CYCLES
 *                                  - I2S_BCLK_24_CYCLES
 *                                  - I2S_BCLK_32_CYCLES
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note       It's valid only during I2S master Mode, and can only be configured when I2S
 *             I2S_MASTER_EN = 0.The number of bclk cycles should be equal or greater than tx/rx
 *             audio resolutions configured from individual channel configure register.
 *             When choose TDM mode, it can only be configured 32 bclk cycles.
 *
 */
Common_ResultStatusType I2s_SetBclkNum(const I2s_IdType I2sId, const I2s_BclkNumType I2sBclkNum);

/**
 * @brief      Select I2S Mode as Master or Slave
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Mode:            I2S Mode
 *                                  - I2S_MODE_SLAVE:slave Mode
 *                                  - I2S_MODE_MASTER:master Mode
 *
 * @return     none
 *
 */
void I2s_SelectMode(const I2s_IdType I2sId, const I2s_ModeType Mode);

/**
 * @brief      Set actual receive data resolutions.
 *             Configurable audio data resolutions of 12, 16, 20, 24, and 32 bits.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  AudioResolution: I2S resolution:
 *                                  - I2S_AUDIO_RESOLUTION_12BIT
 *                                  - I2S_AUDIO_RESOLUTION_16BIT
 *                                  - I2S_AUDIO_RESOLUTION_20BIT
 *                                  - I2S_AUDIO_RESOLUTION_24BIT
 *                                  - I2S_AUDIO_RESOLUTION_32BIT
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It can only be configured when any of CHn_RX_EN, I2S_RX_EN and I2S_MODULE_EN is 0.
 *
 */
Common_ResultStatusType I2s_SetChannelRxResolution(const I2s_IdType              I2sId,
                                                   const I2s_ChannelIdType       ChannelId,
                                                   const I2s_AudioResolutionType AudioResolution);

/**
 * @brief       Set actual transmit data resolutions.
 *              Configurable audio data resolutions of 12, 16, 20, 24, and 32 bits.
 *
 * @param[in]   I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]   ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]   AudioResolution: I2S resolution:
 *                                  - I2S_AUDIO_RESOLUTION_12BIT
 *                                  - I2S_AUDIO_RESOLUTION_16BIT
 *                                  - I2S_AUDIO_RESOLUTION_20BIT
 *                                  - I2S_AUDIO_RESOLUTION_24BIT
 *                                  - I2S_AUDIO_RESOLUTION_32BIT
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 * @note        It can only be configured when any of CHn_TX_EN, I2S_TX_EN and I2S_MODULE_EN is 0.
 *
 */
Common_ResultStatusType I2s_SetChannelTxResolution(const I2s_IdType              I2sId,
                                                   const I2s_ChannelIdType       ChannelId,
                                                   const I2s_AudioResolutionType AudioResolution);

/**
 * @brief       Enable channel receive feature.
 *
 * @param[in]   I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]   I2sChannelsConfigStruct: I2S channel feature enable structure.
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 */
Common_ResultStatusType
I2s_EnableChannelRx(const I2s_IdType                   I2sId,
                    const I2s_ChannelsEnableConfigType I2sChannelsConfigStruct);

/**
 * @brief       Enable channel transmit feature.
 *
 * @param[in]   I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]   I2sChannelsConfigStruct: I2S channel feature enable structure.
 *
 * @return      Common_ResultStatusType: function execution result
 * @retval      COMMON_SUCC:Success state
 * @retval      COMMON_ERR:Error state
 *
 */
Common_ResultStatusType
I2s_EnableChannelTx(const I2s_IdType                   I2sId,
                    const I2s_ChannelsEnableConfigType I2sChannelsConfigStruct);

/**
 * @brief      Enable I2S Module.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Status:          Select the I2S Module Status.
 *                                  - COMMON_ENABLE
 *                                  - COMMON_DISABLE
 *
 * @return     none
 *
 */
void I2s_Enable(const I2s_IdType I2sId, const Common_ControlStateType Status);

/**
 * @brief      Get specify channel Interrupt Status
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  I2sStatus:       Select I2S Status type to check:
 *                                  - I2S_INT_STATUS_RX_FULL
 *                                  - I2S_INT_STATUS_RX_ERR
 *                                  - I2S_INT_STATUS_TX_EMPTY
 *                                  - I2S_INT_STATUS_TX_ERR
 *
 * @return     Common_FlagStatusType:Interrupt bit status
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType I2s_GetChannelInterruptStatus(const I2s_IdType        I2sId,
                                                    const I2s_ChannelIdType ChannelId,
                                                    const I2s_IntStatusType I2sStatus);

/**
 * @brief      Clear the I2S interrupt
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  IntType:         I2S interrupt type.
 *                                  - I2S_RXFIFO_DATA_AVAILABLE_INT
 *                                  - I2S_RXFIFO_ERR_INT
 *                                  - I2S_TXFIFO_EMPTY_INT
 *                                  - I2S_TXFIFO_ERR_INT
 *                                  - I2S_INT_ALL
 *
 * @return     none
 *
 * @note       This api cannot clear RXFIFO_DAF and TXFIFO_EMPTY flag.
 *
 */
void I2s_ClearInt(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                  const I2s_InterruptType IntType);

/**
 * @brief      Enable or disable the I2S interrupt
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  IntType:         I2S interrupt type.
 *                                  - I2S_RXFIFO_DATA_AVAILABLE_INT
 *                                  - I2S_RXFIFO_ERR_INT
 *                                  - I2S_TXFIFO_EMPTY_INT
 *                                  - I2S_TXFIFO_ERR_INT
 *                                  - I2S_INT_ALL
 * @param[in]  IntMask:         COMMON_MASK/COMMON_UNMASK
 *
 * @return     none
 *
 */
void I2s_IntMask(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                 const I2s_InterruptType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Reset receive channel fifo.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 *
 * @return     none
 *
 */
void I2s_ResetChannelRxfifo(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId);

/**
 * @brief      Reset transmit channel fifo.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 *
 * @return     none
 *
 */
void I2s_ResetChannelTxfifo(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId);

/**
 * @brief      Configure the TXFIFO empty level.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  TxfifoEmptyTriggerLevel: Configure the I2S TxFIFO Empty Trigger level.
 *                                  - I2S_TRIGGER_LEVEL_DEPTH_0
 *                                  - ......
 *                                  - I2S_TRIGGER_LEVEL_DEPTH_7
 *
 * @return     none
 *
 */
void I2s_SetChannelTxfifoEmptyTriggerLevel(const I2s_IdType               I2sId,
                                           const I2s_ChannelIdType        ChannelId,
                                           const I2s_FifoTriggerLevelType TxfifoEmptyTriggerLevel);

/**
 * @brief      Configure the RXFIFO full level.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelId:       Select the I2S Channel ID:
 *                                  - I2S_CHANNEL0_ID
 *                                  - I2S_CHANNEL1_ID
 *                                  - I2S_CHANNEL2_ID
 *                                  - I2S_CHANNEL3_ID
 * @param[in]  RxfifoFullTriggerLevel: Configure the I2S RxFIFO Full Trigger level.
 *                                  - I2S_TRIGGER_LEVEL_DEPTH_0
 *                                  - ......
 *                                  - I2S_TRIGGER_LEVEL_DEPTH_7
 *
 * @return     none
 *
 */
void I2s_SetChannelRxfifoFullTriggerLevel(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                                          const I2s_FifoTriggerLevelType RxfifoFullTriggerLevel);

/**
 * @brief      Reset I2S_CYCLE_TX_DATA register to the lowest enabled Transmit channel.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 *
 * @return     none
 *
 */
void I2s_ResetCycleTx(const I2s_IdType I2sId);

/**
 * @brief      Reset I2S_CYCLE_RX_DATA register to the lowest enabled Receive channel.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 *
 * @return     none
 *
 */
void I2s_ResetCycleRx(const I2s_IdType I2sId);

/**
 * @brief      Initializes the I2S.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Config: Pointer to a I2S configuration structure.
 *
 * @return     none
 *
 */
void I2s_Init(const I2s_IdType I2sId, const I2s_ConfigType *const Config);

/**
 * @brief      Initializes the TDM.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Config: Pointer to a TDM configuration structure.
 *
 * @return     none
 *
 */
void I2s_InitTdm(const I2s_IdType I2sId, const I2s_TdmConfigType *const Config);

/**
 * @brief      I2S Transmit data.
 *
 * @param[in]  I2sId:               Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]  ChannelId:           Select the I2S Channel ID:
 *                                      - I2S_CHANNEL0_ID
 *                                      - I2S_CHANNEL1_ID
 *                                      - I2S_CHANNEL2_ID
 *                                      - I2S_CHANNEL3_ID
 * @param[in]  I2sTransferMode:     Select I2S transfer Mode:
 *                                      - I2S_CYCLIC_MODE
 *                                      - I2S_LEFT_CHANNEL_MODE
 *                                      - I2S_RIGHT_CHANNEL_MODE
 * @param[in]  Data:                I2S transmit data
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The I2S transmit data successfully.
 * @retval     COMMON_ERR:  The I2S transmit data Failed.
 *
 */
Common_ResultStatusType I2s_TransmitData(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                                         const I2s_TransferModeType I2sTransferMode,
                                         const uint32               Data);

/**
 * @brief      I2S receive data.
 *
 * @param[in]  I2sId:               Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]  ChannelId:           Select the I2S Channel ID:
 *                                      - I2S_CHANNEL0_ID
 *                                      - I2S_CHANNEL1_ID
 *                                      - I2S_CHANNEL2_ID
 *                                      - I2S_CHANNEL3_ID
 * @param[in]  I2sTransferMode:     Select I2S transfer Mode:
 *                                      - I2S_CYCLIC_MODE
 *                                      - I2S_LEFT_CHANNEL_MODE
 *                                      - I2S_RIGHT_CHANNEL_MODE
 *
 * @return     Data:Received data.
 *
 */
uint32 I2s_ReceiveData(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                       const I2s_TransferModeType I2sTransferMode);

/**
 * @brief      Set transmit audio resolution.
 *             Configurable audio data resolutions of 12, 16, 20, 24, and 32 bits.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  AudioResolution: I2S resolution:
 *                                  - I2S_AUDIO_RESOLUTION_12BIT
 *                                  - I2S_AUDIO_RESOLUTION_16BIT
 *                                  - I2S_AUDIO_RESOLUTION_20BIT
 *                                  - I2S_AUDIO_RESOLUTION_24BIT
 *                                  - I2S_AUDIO_RESOLUTION_32BIT
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is successfully got.
 * @retval     COMMON_ERR:  This configuration is invalid.
 *
 * @note       This field is writable only if the I2S transmitter is disabled.
 *
 */
Common_ResultStatusType I2s_ConfigTdmTxChannel(const I2s_IdType              I2sId,
                                               const I2s_AudioResolutionType AudioResolution);

/**
 * @brief      Set TDM channel number.
 *             Configurable TDM channel number 2 ,4 ,6 ,8 .
 *
 * @param[in]  I2sId:      Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  ChannelNum: TDM channel number:
 *                                  - I2S_TDM_2CH
 *                                  - I2S_TDM_4CH
 *                                  - I2S_TDM_6CH
 *                                  - I2S_TDM_8CH
 *
 * @return     none
 *
 */
void I2s_SetTdmChannelNum(const I2s_IdType I2sId, const I2s_TdmChannelNumType ChannelNum);

/**
 * @brief      Configurable TDM fsync width .
 *
 * @param[in]  I2sId:      Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Fsyncwidth: TDM fsync width:
 *                                  - I2S_TDM_WIDTH1 :1 clock cycle
 *                                  - I2S_TDM_WIDTH2 :1 channel block(32 clock cycles)
 *                                  - I2S_TDM_WIDTH3 :1/2 TDM channels block
 *
 * @return     none
 *
 */
void I2s_SetTdmFsyncWidth(const I2s_IdType I2sId, const I2s_TdmFsyncWidthType Fsyncwidth);

/**
 * @brief      Configurable TDM delay mode.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Status:          Select the I2S TDM Delay Status.
 *                                  - COMMON_DISABLE : Sdo becomes the first valid rising
 *                                                    edge of sclk after fsync is valid
 *                                  - COMMON_ENABLE :  Sdo becomes the second valid rising
 *                                                    edge of sclk after fsync is valid
 *
 * @return     none
 *
 */
void I2s_SetTdmDelay(const I2s_IdType I2sId, const Common_ControlStateType Status);

/**
 * @brief      Set loopback test
 *
 * @param[in]  I2sId:    Select the I2S ID:
 *                                   - I2S_ID_0
 *                                   - I2S_ID_1
 * @param[in]  NewState: Enable/Disable function state.
 *                                   - COMMON_ENABLE: enable loopback test.
 *                                   - COMMON_DISABLE: disable loopback test.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is successfully got.
 * @retval     COMMON_ERR:  This configuration is invalid.
 *
 * @note       This field is writable only if the I2S module is disabled.
 *
 */
Common_ResultStatusType I2s_SetLoopbackTest(const I2s_IdType              I2sId,
                                            const Common_ControlStateType NewState);

/**
 * @brief      Select I2S or TDM Mode
 *
 * @param[in]  I2sId:    Select the I2S ID:
 *                                   - I2S_ID_0
 *                                   - I2S_ID_1
 * @param[in]  ModeType: I2S/TDM Mode.
 *                                   - I2S_TDM_MODE
 *                                   - I2S_MODE
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is successfully got.
 * @retval     COMMON_ERR:  This configuration is invalid.
 *
 * @note       This field is writable only if the I2S module is disabled.
 *
 */
Common_ResultStatusType I2s_SelectFuncMode(const I2s_IdType        I2sId,
                                           const I2s_TdmChooseType ModeType);

/**
 * @brief      Set receive audio resolution.
 *             Configurable audio data resolutions of 12, 16, 20, 24, and 32 bits.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  AudioResolution: I2S resolution:
 *                                  - I2S_AUDIO_RESOLUTION_12BIT
 *                                  - I2S_AUDIO_RESOLUTION_16BIT
 *                                  - I2S_AUDIO_RESOLUTION_20BIT
 *                                  - I2S_AUDIO_RESOLUTION_24BIT
 *                                  - I2S_AUDIO_RESOLUTION_32BIT
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is successfully got.
 * @retval     COMMON_ERR:  This configuration is invalid.
 *
 * @note       This field is writable only if the I2S receiver is disabled.
 *
 */
Common_ResultStatusType I2s_ConfigTdmRxChannel(const I2s_IdType              I2sId,
                                               const I2s_AudioResolutionType AudioResolution);

/**
 * @brief      Inverse I2S sclk.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Mode:            I2S Mode
 *                                  - I2S_MODE_SLAVE:slave Mode
 *                                  - I2S_MODE_MASTER:master Mode
 * @return     none
 *
 * @note       The state of the sclk for master and slave should be the same.
 *             This function needs to be called before enabling the I2S module.
 *
 */
void I2s_SetSclkInv(const I2s_IdType I2sId, const I2s_ModeType Mode);

/**
 * @brief      Clear I2S sclk.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  Mode:            I2S Mode
 *                                  - I2S_MODE_SLAVE:slave Mode
 *                                  - I2S_MODE_MASTER:master Mode
 * @return     none
 *
 * @note       The state of the sclk for master and slave should be the same.
 *             This function needs to be called before enabling the I2S module.
 *
 */
void I2s_ClearSclkInv(const I2s_IdType I2sId, const I2s_ModeType Mode);

/**
 * @brief      TDM Transmit data.
 *
 * @param[in]  I2sId:               Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]  ChannelId:           Select the TDM Channel ID:
 *                                      - I2S_TDM_CHANNEL0_ID
 *                                      - I2S_TDM_CHANNEL1_ID
 *                                      - I2S_TDM_CHANNEL2_ID
 *                                      - I2S_TDM_CHANNEL3_ID
 *                                      - I2S_TDM_CHANNEL4_ID
 *                                      - I2S_TDM_CHANNEL5_ID
 *                                      - I2S_TDM_CHANNEL6_ID
 *                                      - I2S_TDM_CHANNEL7_ID
 * @param[in]  Data:                TDM transmit data
 *
 * @return     none
 *
 */
void I2s_TransmitTdmData(const I2s_IdType I2sId, const I2s_TdmChannelIdType ChannelId,
                         const uint32 Data);

/**
 * @brief      TDM Receive data.
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]  ChannelId:       Select the TDM Channel ID:
 *                                      - I2S_TDM_CHANNEL0_ID
 *                                      - I2S_TDM_CHANNEL1_ID
 *                                      - I2S_TDM_CHANNEL2_ID
 *                                      - I2S_TDM_CHANNEL3_ID
 *                                      - I2S_TDM_CHANNEL4_ID
 *                                      - I2S_TDM_CHANNEL5_ID
 *                                      - I2S_TDM_CHANNEL6_ID
 *                                      - I2S_TDM_CHANNEL7_ID
 *
 * @return     Data:            Received data.
 *
 */
uint32 I2s_ReceiveTdmData(const I2s_IdType I2sId, const I2s_TdmChannelIdType ChannelId);

/**
 * @brief       Enable or disable the I2S transmitter and receiver for loopback test.
 *
 * @param[in]   I2sId:           Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]   Status:          Select the I2s loopback test Status.
 *                                      - COMMON_ENABLE
 *                                      - COMMON_DISABLE
 *
 * @return      none
 *
 */
void I2s_EnableLoopBackTestTxRx(const I2s_IdType I2sId, const Common_ControlStateType Status);

/**
 * @brief      I2S channel DMA enable, only for I2S mode.
 *
 * @param[in]  I2sId:               Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]  ChannelId:           Select the I2S Channel ID:
 *                                      - I2S_CHANNEL0_ID
 *                                      - I2S_CHANNEL1_ID
 *                                      - I2S_CHANNEL2_ID
 *                                      - I2S_CHANNEL3_ID
 * @param[in]  Status:              Enable/Disable I2S dma.
 *                                      - COMMON_ENABLE
 *                                      - COMMON_DISABLE
 * @return     None
 *
 */
void I2s_EnableDma(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId,
                   const Common_ControlStateType Status);

/**
 * @brief      I2S Tdm DMA enable, only for TDM mode.
 *
 * @param[in]  I2sId:               Select the I2S ID:
 *                                      - I2S_ID_0
 *                                      - I2S_ID_1
 * @param[in]  Status:              Enable/Disable TDM dma.
 *                                      - COMMON_ENABLE
 *                                      - COMMON_DISABLE
 *
 */
void I2s_EnableTdmDma(const I2s_IdType I2sId, const Common_ControlStateType Status);

/**
 * @brief      Get specify channel Interrupt Status
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  TdmStatus:      Specified interrupt type. I2S_TDM_INT_ALL is invalid.
 *                                  - I2S_TDM_TXFIFO_EMPTY_INT
 *                                  - I2S_TDM_RXFIFO_DATA_AVAILABLE_INT
 *                                  - I2S_TDM_TXFIFO_ERR_INT
 *                                  - I2S_TDM_RXFIFO_ERR_INT
 *
 * @return     Common_FlagStatusType:Interrupt bit status
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType I2s_GetTdmInterruptStatus(const I2s_IdType           I2sId,
                                                const I2s_TdmIntStatusType TdmStatus);

/**
 * @brief      Clear the TDM interrupt status
 *
 * @param[in]  I2sId:           Select the I2S ID:
 *                                  - I2S_ID_0
 *                                  - I2S_ID_1
 * @param[in]  IntType:       Specified interrupt type.
 *                                  - I2S_TDM_TXFIFO_EMPTY_INT
 *                                  - I2S_TDM_RXFIFO_DATA_AVAILABLE_INT
 *                                  - I2S_TDM_TXFIFO_ERR_INT
 *                                  - I2S_TDM_RXFIFO_ERR_INT
 *                                  - I2S_TDM_INT_ALL
 *
 * @return     none
 *
 * @note       This api cannot clear I2S_TDM_TXFIFO_EMPTY_INT and
 *             I2S_TDM_RXFIFO_DATA_AVAILABLE_INT flag.
 *
 */
void I2s_ClearTdmInt(const I2s_IdType I2sId, const I2s_TdmInterruptType IntType);

/** @} end of group I2s_Public_FunctionDeclaration */

/** @} end of group I2S */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* End of I2S_DRV_H */
