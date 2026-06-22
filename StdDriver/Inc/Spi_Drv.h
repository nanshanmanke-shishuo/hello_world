/**************************************************************************************************/
/**
 * @file      : Spi_Drv.h
 * @brief     : SPI module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SPI_DRV_H
#define SPI_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SPI
 *  @{
 */

/** @defgroup Spi_Public_MacroDefinition
 *  @{
 */

#define SPI_ATT_CONFIG_NUM (4U)

/** @} end of group Spi_Public_MacroDefinition */

/** @defgroup Spi_Public_TypeDefinition
 *  @{
 */
/**
 *  @brief Serial spi master or slave mode type define
 */
typedef enum
{
    SPI_MODE_SLAVE = 0U, /*!< Slave mode */
    SPI_MODE_MASTER      /*!< Master mode */
} Spi_MasterSlaveModeType;

/**
 * @brief Frame data mode type define
 */
typedef enum
{
    SPI_MODE_TYPICAL = 0U, /*!< typical mode */
    SPI_MODE_FLEXIBLE      /*!< flexible mode */
} Spi_FrameDataModeType;

/**
 * @brief Calibration method selection type define
 */
typedef enum
{
    SPI_CALIBRATION_DISABLED = 0U, /*!< calibration is disabled */
    SPI_CALIBRATION_FREE,          /*!< free calibration */
    SPI_CALIBRATION_DEFINED        /*!< defined calibration */
} Spi_CalibrationMethodType;

typedef enum
{
    SPI_TRIGGER_DISABLED = 0U, /*!< No Tx or Rx trigger output */
    SPI_TRIGGER_TX,            /*!< Tx trigger output when the frame is transmitted completely */
    SPI_TRIGGER_RX,            /*!< Rx trigger output when the frame is received completely */
    SPI_TRIGGER_TXRX           /*!< Tx trigger output when the frame is transmitted completely and
                                    Rx trigger output when the frame is received completely */
} Spi_TriggerType;

/**
 *  @brief Serial clock phase type define
 */
typedef enum
{
    SPI_CLK_PHASE_FIRST = 0U, /*!< First data bit is captured at the first SCK edge */
    SPI_CLK_PHASE_SECOND      /*!< First data bit is captured at the second SCK edge */
} Spi_ClkPhaseType;

/**
 *  @brief Serial clock polarity type define
 */
typedef enum
{
    SPI_CLK_INACTIVE_LOW = 0U, /*!< Inactive state of serial clock is low */
    SPI_CLK_INACTIVE_HIGH      /*!< Inactive state of serial clock is high */
} Spi_ClkPolarType;

/**
 *  @brief SS line polarity type define
 */
typedef enum
{
    SPI_PCS_ACTIVE_LOW = 0U, /*!< active state of SS line is low */
    SPI_PCS_ACTIVE_HIGH      /*!< active state of SS line is high */
} Spi_PcsPolarType;

/**
 *  @brief SPI status bit type definition
 */
typedef enum
{
    SPI_STATUS_BUSY = 0U,         /*!< SPI busy flag */
    SPI_STATUS_TXF = 1U,          /*!< Transmit FIFO full */
    SPI_STATUS_TXE = 2U,          /*!< Transmit FIFO empty */
    SPI_STATUS_RXE = 3U,          /*!< Receive FIFO empty */
    SPI_STATUS_RXF = 4U,          /*!< Receive FIFO full */
    SPI_STATUS_EOJ = 5U,          /*!< End of transfer job */
    SPI_STATUS_TXO = 6U,          /*!< Transmit FIFO overflow */
    SPI_STATUS_TXU = 7U,          /*!< Transmit FIFO underflow */
    SPI_STATUS_RXO = 8U,          /*!< Receive FIFO overflow */
    SPI_STATUS_RXU = 9U,          /*!< Receive FIFO underflow */
    SPI_STATUS_SS_ERR = 11U,      /*!< SS line unintended active or inactive */
    SPI_STATUS_TX_AEMPTY = 12U,   /*!< Transmit FIFO almost empty.
                                 Transmit FIFO level not greater than Transmit FIFO threshold level */
    SPI_STATUS_RX_AFULL = 13U,    /*!< Receive FIFO almost full.
                                 Receive FIFO level greater than Receive FIFO threshold level */
    SPI_STATUS_CALIBDONE = 14U,   /*!< Calibration done */
    SPI_STATUS_FRAME_TXERR = 15U, /*!< Frame transmit error */
    SPI_STATUS_CALIB_ERR = 16U,   /*!< Calibration error */
    SPI_STATUS_ALL = 17U          /*!< All the Status */
} Spi_StatusType;

/**
 * @brief SPI interrupt definition
 */
typedef enum
{
    SPI_INT_TXAE = 0U, /*!< Transmit FIFO almost empty interrupt */
    SPI_INT_RXAF,      /*!< Received FIFO almost full interrupt */
    SPI_INT_TXO,       /*!< Transmit FIFO overflow interrupt */
    SPI_INT_RXU,       /*!< Receive FIFO underflow interrupt */
    SPI_INT_ERR,       /*!< Error interrupt(TXU/RXO/SS_ERR/FRAME_TXERR) */
    SPI_INT_EOJ,       /*!< End of Job interrupt */
    SPI_INT_ALL        /*!< All the interrupt */
} Spi_IntType;

/**
 *  @brief SPI slave select type definition
 */
typedef enum
{
    SPI_SS_DISABLE = 0U, /*!< Disable slave select */
    SPI_SS_PCS0 = 1U,    /*!< Select PCS0 */
    SPI_SS_PCS1 = 2U,    /*!< Select PCS1 */
    SPI_SS_PCS2 = 4U,    /*!< Select PCS2 */
    SPI_SS_PCS3 = 8U     /*!< Select PCS3 */
} Spi_SelectSlaveType;

/**
 *  @brief SPI all ID type definition
 */
typedef enum
{
    SPI_ID_0 = 0U, /*!< SPI0 ID define */
    SPI_ID_1,      /*!< SPI1 ID define */
#if (2U < SPI_INSTANCE_NUM)
    SPI_ID_2,      /*!< SPI2 ID define */
    SPI_ID_3,      /*!< SPI3 ID define */
#if (4U < SPI_INSTANCE_NUM)
    SPI_ID_4,      /*!< SPI4 ID define */
    SPI_ID_5       /*!< SPI5 ID define */
#endif
#endif
} Spi_IdType;

/**
 *  @brief SPI transmit/receive direction type definition
 */
typedef enum
{
    SPI_MSB = 0U, /*!< MSB first transmit  */
    SPI_LSB       /*!< LSB first transmit  */
} Spi_TransmitDirType;

/**
 * @brief   SPI input/output pin select type definition
 */
typedef enum
{
    SPI_RXD_TXD = 0U, /*!< Data input from RXD and output to TXD, default value */
    SPI_TXD_RXD,      /*!< Data input from TXD and output to RXD */
    SPI_RXD_RXD,      /*!< Data input from RXD and output to RXD */
    SPI_TXD_TXD       /*!< Data input from TXD and output to TXD */
} Spi_PinSelectType;

/**
 * @brief   SPI transfer attribute and delay configuration selection type definition
 */
typedef enum
{
    SPI_ATT_DLY_SEL_0 = 1U, /*!< transfer attribute and delay configuration selection 0 */
    SPI_ATT_DLY_SEL_1 = 2U, /*!< transfer attribute and delay configuration selection 1 */
    SPI_ATT_DLY_SEL_2 = 4U, /*!< transfer attribute and delay configuration selection 2 */
    SPI_ATT_DLY_SEL_3 = 8U  /*!< transfer attribute and delay configuration selection 3 */
} Spi_AttDlySelectType;

/**
 *  @brief SPI attribute configuration type definition
 */
typedef struct
{
    Spi_SelectSlaveType Slave;    /*!< Slave selection for this transmit attribution
                                       SPI0-SPI1 can use PCS0/PCS1/PCS2/PCS3 to select slave
                                       SPI2-SPI5 can use PCS0/PCS1 to select slave */
    uint8 DataSize;               /*!< Configure data frame size
                                     - Size of 4 to 32 bits */
    Spi_ClkPhaseType ClkPhase;    /*!< Serial clock phase
                                     - SPI_CLK_PHASE_FIRST:  first edge
                                     - SPI_CLK_PHASE_SECOND: second edge */
    Spi_ClkPolarType ClkPolarity; /*!< Serial clock polarity
                                     - SPI_CLK_INACTIVE_LOW:  low inactive
                                     - SPI_CLK_INACTIVE_HIGH: high inactive */
    Spi_TransmitDirType TransDir; /*!< MSB or LSB transmit first
                                     - SPI_MSB_TRANSMIT: MSB transmit first
                                     - SPI_LSB_TRANSMIT: LSB transmit first */
    uint8 Prescaler;              /*!< baudrate counter and all delay counter are based on
                                       pre-scaled function clock by this value */
    uint8 ClkDivider;             /*!< Clock Divider.The frequency of the sclk_out is derived
                                     from the following equation:
                                     Fsck = Ffunc_clk/[ClkDivider * (Prescaler + 1)] */
} Spi_AttConfigType;

/**
 *  @brief SPI master time delay parameters structure type definition
 */
typedef struct
{
    uint8 Ss2CkDelay; /*!< SS active edge to SCK leading edge delay, valid range is [0, 15] */
    uint8 Ck2CkDelay; /*!< SCK trailing edge to SCK leading edge delay, valid range is [0, 255] */
    uint8 Ck2SsDelay; /*!< SCK trailing edge to SS inactive edge delay, valid range is [0, 15] */
    uint8 Ss2SsDelay; /*!< SS inactive edge to SS active edge delay,valid range is [0, 255] */
} Spi_DlyConfigType;

/**
 *  @brief SPI Configuration Structure type definition
 */
typedef struct
{
    Spi_MasterSlaveModeType Mode;        /*!< SPI master or slave mode
                                           - SPI_MODE_SLAVE:slave mode
                                           - SPI_MODE_MASTER:master mode */
    Spi_FrameDataModeType FrameDataMode; /*!< the frame data mode
                                     - SPI_MODE_TYPICAL: typical mode(maximum 32bit frame data)
                                     - SPI_MODE_FLEXIBLE: flexible mode(16bit command
                                            & maximum 16bit frame data) */
    uint32 AttNumber; /*!< Transmit attribution number. Length of TarConfig array.
                           Should be 1 in typical mode.
                           Should be 1-4 in flexible mode */
    Spi_AttConfigType AttConfig[SPI_ATT_CONFIG_NUM]; /*!< Attribute configuration array. */
    uint32            TransFifoThr; /*!< Transmit FIFO threshold level, the valid range is 0 - 3 */
    uint32            RecvFifoThr;  /*!< Receive FIFO threshold level, the valid range is 0 - 3 */
} Spi_ConfigType;

/**
 *  @brief SPI DMA request FIFO level Configuration Structure type definition
 */
typedef struct
{
    Common_ControlStateType TransDmaEn;       /*!< Transmit DMA Enable/Disable function state */
    Common_ControlStateType RecvDmaEn;        /*!< Receive DMA Enable/Disable function state. */
    uint32                  DmaTransReqLevel; /*!< Transmit data level, the valid range is 0 - 3 */
    uint32                  DmaRecvReqLevel;  /*!< Receive data level, the valid range is 0 - 3 */
} Spi_DmaConfigType;

/**
 * @brief SPI flexible mode command structure type definition
 */
typedef struct
{
    Common_ControlStateType ContinueMode; /*!< COMMON_ENABLE: enable continue mode
                                               COMMON_DISABLE: disable continue mode */
    Common_ControlStateType TriState;     /*!< COMMON_ENABLE: enable tri-state after frame transfer
                                          COMMON_DISABLE: disable tri-state after frame transfer */
    Spi_AttDlySelectType AttDlySelect; /*!< transfer attribute and delay configuration selection */
} Spi_FlexibleCmdType;

/** @} end of group Spi_Public_TypeDefinition  */

/** @defgroup Spi_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Spi_Global_VariableDeclaration */

/** @defgroup Spi_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      Initializes the SPI. This API can only be called when the SPI device is disabled.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  SpiConfig:  Pointer to a SPI configuration structure.
 *                         If NULL_PTR is passed, this function does nothing.
 *
 * @return     None.
 * @note   In typical mode, AttConfig[0] parameters is used.
 *
 */
void Spi_Init(const Spi_IdType SpiId, const Spi_ConfigType *const SpiConfig);

/**
 * @brief      Configure the SPI DMA.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  DmaConfig:  Pointer to a SPI Master DMA configuration structure.
 *                         If NULL_PTR is passed, this function does nothing.
 *
 * @return     None.
 *
 */
void Spi_ConfigDma(const Spi_IdType SpiId, const Spi_DmaConfigType *const DmaConfig);

/**
 * @brief      Enable the SPI.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_Enable(const Spi_IdType SpiId);

/**
 * @brief      Disable the SPI.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_Disable(const Spi_IdType SpiId);

/**
 * @brief      Set transmit data frame number.
 *             The TX frame counter starts with "FrameNum" and decrements after one frame is
 *             transmitted and reloads with "FrameNum" when the counter value is 0.
 *             After the SS is inactive, the TX frame counter stops.
 *             When using tri-line half-duplex transfer, "FrameNum" cannot be set to 255.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  FrameNum: data frame number.
 *             - 0: No frame will be transmitted and no data will be pushed into TX FIFO.
 *             - 255: the field has no effect to frame transfer and the transfer starts or stops
 *                    according to receive data frame number.
 *             - 1-254: the transfer stops until the TX frame counter value equals to 0
 *                      if the TX FIFO is not empty.
 *
 * @return     None.
 *
 */
void Spi_SetTxDataFrameNum(const Spi_IdType SpiId, const uint8 FrameNum);

/**
 * @brief      Set receive data frame number.
 *             The RX frame counter starts with "FrameNum" and decrements after one frame is
 *             received and reloads with "FrameNum" when the counter value is 0.
 *             After the SS is inactive, the RX frame counter stops.
 *             When using tri-line half-duplex transfer, "FrameNum" cannot be set to 255.
 *
 * @param[in]  SpiId: Select the SPI id.
 * @param[in]  FrameNum: data frame number.
 *             - 0: No frame will be received and no data will be pushed into RX FIFO.
 *             - 255: the field has no effect to frame transfer and the transfer starts or stops
 *                    according to transmit data frame number.
 *             - 1-254: the transfer stops until the RX frame counter value equals to 0
 *                      if the RX FIFO is not empty.
 *
 * @return     None.
 *
 */
void Spi_SetRxDataFrameNum(const Spi_IdType SpiId, const uint8 FrameNum);

/**
 * @brief Select data input and output pin, mux data input/output to TXD/RXD.
 *        This API can only be called when the SPI device is disabled.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] PinSel: data input and output pin
 *              - SPI_RXD_TXD: data input from RXD and output to TXD
 *              - SPI_TXD_RXD: data input from TXD and output to RXD
 *              - SPI_RXD_RXD: data input from RXD and output to RXD
 *              - SPI_TXD_TXD: data input from TXD and output to TXD
 *
 * @return None.
 */
void Spi_ConfigDataPinSelect(const Spi_IdType SpiId, const Spi_PinSelectType PinSel);

/**
 * @brief Configure SS line polarity.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] Slave: Select target SS line.
 *          - SPI_SS_PCS0
 *          - SPI_SS_PCS1
 *          - SPI_SS_PCS2: only valid for SPI0 and SPI1, invalid for SPI2 - SPI5
 *          - SPI_SS_PCS3: only valid for SPI0 and SPI1, invalid for SPI2 - SPI5
 * @param[in] PcsPolarity: SS line polarity select
 *          - SPI_PCS_ACTIVE_LOW: Active state of SS line is low
 *          - SPI_PCS_ACTIVE_HIGH: Active state of SS line is high
 *
 * @return None.
 */
void Spi_ConfigPcsPolarity(const Spi_IdType SpiId, const Spi_SelectSlaveType Slave,
                           const Spi_PcsPolarType PcsPolarity);

/**
 * @brief Select the frame data mode. This API can only be called when the SPI device is disabled.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] FrameDataMode: the frame data mode
 *              - SPI_MODE_TYPICAL: typical mode
 *              - SPI_MODE_FLEXIBLE: flexible mode
 *
 * @return    None.
 */
void Spi_ConfigFrameDataMode(const Spi_IdType SpiId, const Spi_FrameDataModeType FrameDataMode);

/**
 * @brief Enable or disable TXD line enter tri-state after frame transfer
 *        This API can only be called when the SPI device is disabled.
 *        This API only effects master typical mode and slave mode, because "TriStateEn" is
 *        designated on each transmission in flexible mode.
 *
 * @param[in] SpiId: Select the SPI id.
 * @param[in] TriStateEn: tri-state control
 *              - COMMON_ENABLE: enter tri-state after frame transfer
 *              - COMMON_DISABLE: output controlled by push-pull logic after frame transfer
 *
 * @return    None.
 */
void Spi_EnableTxdTriState(const Spi_IdType SpiId, const Common_ControlStateType TriStateEn);

/**
 * @brief Enable or disable continuous transferring several frames without SS line inactive.
 *        This API can only be called when the SPI device is disabled.
 *        This API only effects master typical mode and slave mode, because "ContinueEn" is
 *        designated on each transmission in flexible mode.
 *
 * @param[in]  SpiId: Select the SPI id.
 * @param[in]  ContinueEn: continue mode control
 *                  - COMMON_ENABLE: SS line is active between frames for master/slave device.
 *                  - COMMON_DISABLE: SS line is toggled between frames for master/slave device.
 * @return     None.
 *
 */
void Spi_EnableContinueMode(const Spi_IdType SpiId, const Common_ControlStateType ContinueEn);

/**
 * @brief Configure baudrate and sample point calibration, only valid in master mode.
 *        This API can only be called when the SPI device is disabled.
 *
 * @param[in] SpiId: Select the SPI id.
 * @param[in] CalibrationMethod: select calibration method for master device
 *       - SPI_CALIBRATION_DISABLED: no calibration
 *       - SPI_CALIBRATION_FREE: free calibration.
 *       - SPI_CALIBRATION_DEFINED: defined calibration
 *
 * @return  None.
 *
 */
void Spi_ConfigCalibration(const Spi_IdType                SpiId,
                           const Spi_CalibrationMethodType CalibrationMethod);

/**
 * @brief      Enable or disable the continuous SCK output function even if SS line is inactive.
 *             For some special applications, the data frames are transferred during the SS is
 * active and the slave device uses the SCK clock to handle with data frames. This API can only be
 * called when the SPI device is disabled.
 * @param[in]  SpiId: Select the SPI id.
 * @param[in]  ContinueSckEn: continuous SCK output function control
 *                  - COMMON_ENABLE: Enable the continuous SCK output function.
 *                  - COMMON_DISABLE: Disable the continuous SCK output function.
 *
 * @return     None.
 */
void Spi_EnableContinuousSck(const Spi_IdType SpiId, const Common_ControlStateType ContinueSckEn);

/**
 * @brief Enable or disable trigger output to the TMU module when Tx/Rx frame transfer done.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] Trigger: trigger source to enable
 *              - SPI_TRIGGER_DISABLED: No Tx or Rx trigger output
 *              - SPI_TRIGGER_TX: Tx trigger output when the frame is transmitted completely
 *              - SPI_TRIGGER_RX: Rx trigger output when the frame is received completely
 *              - SPI_TRIGGER_TXRX: both Tx and Rx trigger output
 *
 * @return    None.
 */
void Spi_ConfigTrigger(const Spi_IdType SpiId, const Spi_TriggerType Trigger);

/**
 * @brief      Select external master capture clock source to sample the Rxd line data bit.
 *             Note that clock source(SCK) is not changed, this API only changes sample clock
 * source. This is usually called if the IO delay the master device is unacceptable. For more
 * detailed information, please refer to reference manual. This API can only be called when the SPI
 * device is disabled.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  ExtSampleEn: External sample source control.
 *              - COMMON_ENABLE: Select external SCK(pad SCK) to capture the RXD line data bit.
 *              - COMMON_DISABLE: Select internal SCK to capture the RXD line data bit.
 *
 * @return     None.
 *
 */
void Spi_SelectExternalSampleSource(const Spi_IdType              SpiId,
                                    const Common_ControlStateType ExtSampleEn);

/**
 * @brief      Configure delay time parameters. For specific delay times, please refer to the RM.
 *             All delay counter is in unit of pre-scaled function clock period by "Prescaler".
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  DlyConfig: Pointer to array of delay time configuration structures.
 *                        NULL_PTR is invalid.
 * @param[in]  DlyNumber: Length of array DlyConfig, should <= 4. Recommend to be same as AttNumber.
 *
 * @return     None.
 *
 */
void Spi_ConfigDelayTime(const Spi_IdType SpiId, const Spi_DlyConfigType DlyConfig[],
                         const uint32 DlyNumber);

/**
 * @brief      Send data in master typical mode or slave mode.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  Data:  The data to be send.
 *
 * @return     None.
 *
 */
void Spi_SendData(const Spi_IdType SpiId, const uint32 Data);

/**
 * @brief      Send data in master flexible mode.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  Data:  The data to be send.
 * @param[in]  Cmd:   Flexible mode command.
 *
 * @return     None.
 *
 */
void Spi_SendFlexibleData(const Spi_IdType SpiId, const uint16 Data,
                          const Spi_FlexibleCmdType *const Cmd);

/**
 * @brief      Configure Receive Data (rxd) Sample Delay. Note that the sample delay function does
 *             not work when pad SCLK works as capture clock(CLKSRC=1).
 *             This API can only be called when the SPI device is disabled.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  DelayTime: Value represents number of function cycles delayed on the sample
 *             of the rxd signal. There is no delay for capturing edge when DelayTime is zero.
 *             The maximum value of DelayTime should not be larger than half of selected baud_rate
 *             period, otherwise the captured data is the next SCK driving edge data.
 *
 * @return     None.
 *
 */
void Spi_ConfigRxdSampleDelay(const Spi_IdType SpiId, const uint32 DelayTime);

/**
 * @brief      Receive data.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     uint32: The received data.
 *
 */
uint32 Spi_ReceiveData(const Spi_IdType SpiId);

/**
 * @brief      Get transmit FIFO level.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     uint32: The number of valid data entries in the transmit FIFO memory.
 *
 */
uint32 Spi_GetTxFifoLevel(const Spi_IdType SpiId);

/**
 * @brief      Get receive FIFO level.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     uint32: The number of valid data entries in the receive FIFO memory.
 *
 */
uint32 Spi_GetRxFifoLevel(const Spi_IdType SpiId);

/**
 * @brief      Reset transmit FIFO.
 *
 * @param[in]  SpiId: Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_ResetTxFifo(const Spi_IdType SpiId);

/**
 * @brief      Reset receive FIFO.
 *
 * @param[in]  SpiId: Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_ResetRxFifo(const Spi_IdType SpiId);

/**
 * @brief      Check whether status flag is set or not for given status type.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  Status:  Specified status type. SPI_STATUS_ALL is invalid.
 *             - SPI_STATUS_BUSY
 *             - SPI_STATUS_TXF
 *             - SPI_STATUS_TXE
 *             - SPI_STATUS_RXE
 *             - SPI_STATUS_RXF
 *             - SPI_STATUS_EOJ
 *             - SPI_STATUS_TXO
 *             - SPI_STATUS_TXU
 *             - SPI_STATUS_RXO
 *             - SPI_STATUS_RXU
 *             - SPI_STATUS_SS_ERR
 *             - SPI_STATUS_TX_AEMPTY
 *             - SPI_STATUS_RX_AFULL
 *             - SPI_STATUS_CALIBDONE
 *             - SPI_STATUS_FRAME_TXERR
 *             - SPI_STATUS_CALIB_ERR
 *
 * @return     Common_FlagStatusType: The state value of SPI Status register.
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType Spi_GetStatus(const Spi_IdType SpiId, const Spi_StatusType Status);

/**
 * @brief      Mask/Unmask specified  interrupt type.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  IntType:  Specified interrupt type.
 *             - SPI_INT_TXAE
 *             - SPI_INT_RXAF
 *             - SPI_INT_TXO
 *             - SPI_INT_RXU
 *             - SPI_INT_ERR
 *             - SPI_INT_EOJ
 *             - SPI_INT_ALL
 * @param[in]  IntMask:  Interrupt mask/unmask type.
 *             - COMMON_UNMASK: Enable interrupt.
 *             - COMMON_MASK: Disable interrupt.
 *
 * @return     None.
 *
 */
void Spi_SetIntMask(const Spi_IdType SpiId, const Spi_IntType IntType,
                    const Common_IntMaskType IntMask);

/**
 * @brief      Clear status flags, including clearable interrupt flags and non-interrupt flags.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  StatusType:  Specified status flag type.
 *             - SPI_STATUS_EOJ
 *             - SPI_STATUS_TXO
 *             - SPI_STATUS_TXU
 *             - SPI_STATUS_RXO
 *             - SPI_STATUS_RXU
 *             - SPI_STATUS_SS_ERR
 *             - SPI_STATUS_CALIBDONE
 *             - SPI_STATUS_FRAME_TXERR
 *             - SPI_STATUS_ALL
 *
 * @return     None.
 *
 * @note        The status flags that are not listed in the parameter "StatusType" are controlled
 *             by hardware automatically. So these types are invalid for parameter "StatusType".
 *             SPI_STATUS_ALL here means all interrupt flags except invalid ones.
 */
void Spi_ClearStatus(const Spi_IdType SpiId, const Spi_StatusType StatusType);

/**
 * @brief      install call back function.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  IntType:  Select the interrupt. SPI_INT_ALL is invalid.
 * @param[in]  CbFun:  Pointer to callback function.
 *
 * @return     None.
 *
 */
void Spi_InstallCallbackFunc(const Spi_IdType SpiId, const Spi_IntType IntType,
                             Isr_CbFuncType *const CbFun);

/** @} end of group Spi_Public_FunctionDeclaration */

/** @} end of group SPI */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* SPI_DRV_H */
