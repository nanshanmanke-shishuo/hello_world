/**************************************************************************************************/
/**
 * @file      : I2c_Drv.h
 * @brief     : I2C module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef I2C_DRV_H
#define I2C_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup I2C
 *  @{
 */

/** @defgroup I2c_Public_MacroDefinition
 *  @{
 */

/** @} end of group I2c_Public_MacroDefinition */

/** @defgroup I2c_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief I2C master and slave type definition
 */
typedef enum
{
    I2C_MASTER = 0U, /*!< I2C master mode define.*/
    I2C_SLAVE = 1U   /*!< I2C slave mode define.*/
} I2c_ModeType;

/**
 *  @brief I2C speed type definition
 */
typedef enum
{
    I2C_SPEED_STANDARD = 1U, /*!< I2C standard speed define.(0 to 100 Kb/s)*/
    I2C_SPEED_FAST = 2U,     /*!< I2C fast speed define.(up to 400 Kb/s)*/
    I2C_SPEED_HIGH = 3U,     /*!< I2C high speed define.(Reference to RM)*/
    I2C_SPEED_FAST_PLUS = 6U /*!< I2C fast mode plus define.(up to 1000 Kb/s)*/
} I2c_SpeedType;

/**
 *  @brief I2C address type definition
 */
typedef enum
{
    I2C_ADDR_BITS_7 = 0U, /*!< I2C 7 bits address mode define.*/
    I2C_ADDR_BITS_10 = 1U /*!< I2C 10 bits address mode define.*/
} I2c_AddrType;

/**
 *  @brief I2C Restart and stop type definition
 */
typedef enum
{
    I2C_RESTART_AND_STOP_DISABLE = 0U, /*!< No RESTART and STOP signals are generated. */
    I2C_STOP_EN = 1U,                  /*!< A STOP is issued after the byte is sent or received. */
    I2C_RESTART_EN = 2U /*!< A RESTART is issued before the byte is sent or received.*/
} I2c_RestartStopType;

/**
 *  @brief I2C stop_detect if addressed type definition
 */
typedef enum
{
    I2C_SLV_STOP_DET = 0U, /*!< In slave mode:I2C generates the STOP_DETECT interrupt
                                       flag no matter slave address match or not. */
    I2C_SLV_STOP_DET_WHEN_ADDRESS_MATCH = 1U /*!< In slave mode:I2C generates the STOP_DETECT
                                    interrupt flag only slave address matches*/
} I2c_StopDetAddressedType;

/**
 *  @brief I2C stop_detect if master active type definition
 */
typedef enum
{
    I2C_MST_STOP_DET = 0U,            /*!< In master mode:I2C generates the STOP_DETECT
                                                      interrupt flag no matter master's state. */
    I2C_MST_STOP_DET_WHEN_ACTIVE = 1U /*!< In master mode:I2C generates the STOP_DETECT
                                 interrupt flag only when I2C master is active.*/
} I2c_StopDetActiveType;

/**
 *  @brief I2C generates slave data nack type definition
 */
typedef enum
{
    I2C_GEN_NACK_OR_ACK_NORMAL = 0U, /*!< I2C generates NACK/ACK normally.*/
    I2C_GEN_NACK_AFTER_RCV = 1U      /*!< I2C generates NACK after data byte is received.Then
                                      this data will be aborted,not pushed into RX FIFO. */
} I2c_GenSlvDataNackType;

/**
 *  @brief I2C choose different transfer address type definition
 */
typedef enum
{
    I2C_DEST_ADDR = 0U,     /*!< I2C transfers DEST_ADDR normally.*/
    I2C_GEN_CALL_ADDR = 2U, /*!< I2C will launch a General Call (transfer data is 0x00),
                                 only writes may be performed.Any read option will
                                 result asserting ERROR_ABORT flag. */
    I2C_START_BYTE = 3U     /*!< I2C transfers START BYTE (transfer data is 0x01),
                                 should no slave ack. */
} I2c_MstCmdSelectType;

/**
 *  @brief I2C interrupt type definition
 */
typedef enum
{
    I2C_INT_GEN_CALL = 0U,        /*!< A General Call address is received and it is acknowledged. */
    I2C_INT_TX_OVER = 1U,         /*!< Transmit FIFO above TX FIFO depth and CPU attempts to issue
                                another I2C command by writing to the I2C_COMMAND_DATA register. */
    I2C_INT_ERROR_ABORT = 2U,     /*!< Error abort interrupt. */
    I2C_INT_ACTIVITY = 3U,        /*!< I2C activity interrupt. There are three ways to clear it:
                                   - Disabling the I2C module
                                   - Writing 1 to the I2C_STATUS0[ACTIVITY]
                                   - System reset */
    I2C_INT_STOP_DET = 4U,        /*!< A STOP signal generated interrupt. */
    I2C_INT_START_DET = 5U,       /*!< A START or RESTART signal generated interrupt. */
    I2C_INT_SLV_ADDR2_MATCH = 6U, /*!< I2C Slave address2 match interrupt enable. */
    I2C_INT_SLV_ADDR1_MATCH = 7U, /*!< I2C Slave address1 match interrupt enable. */
    I2C_INT_SLV_ADDR0_MATCH = 8U, /*!< I2C Slave address0 match interrupt enable. */
    I2C_INT_RD_REQ = 9U,          /*!< Slave read request interrupt. */
    I2C_INT_RX_DONE = 10U,        /*!< The transmission done interrupt,only valid for I2C as a slave
                                   transmitter. */
    I2C_INT_RX_UNDER = 11U,       /*!< Receive FIFO underflow interrupt. */
    I2C_INT_RX_OVER = 12U,        /*!< Received FIFO overflow interrupt. */
    I2C_INT_RESTART_DET = 13U, /*!< A RESTART signal generated interrupt,operating in slave mode and
                                the slave is the addressed slave. */
    I2C_INT_SCL_STUCK_AT_LOW = 14U, /*!< SCL stuck at low interrupt. */
    I2C_INT_SDA_STUCK_AT_LOW = 15U, /*!< SDA stuck at low interrupt. */
    I2C_INT_RX_FULL = 16U,          /*!< Received FIFO full interrupt. */
    I2C_INT_TX_EMPTY = 17U,         /*!< Transmit FIFO empty interrupt.
                                    - When TXFIFO_EMPTY_EN = 0:
                                    This bit is set to 1 when the transmit buffer is at or below the
                                    threshold value set in the I2C_TXFIFO_WATER_MARK register.
                                    - When TXFIFO_EMPTY_EN = 1:
                                    This bit is set to 1 when the transmit buffer is at or below the
                                    threshold value set in the I2C_TXFIFO_WATER_MARK register and
                                    the transmission of the address/data from the internal shift
                                    register for the most recently popped command is completed. */
    I2C_INT_ALL = 18U               /*!< All the interrupt. */
} I2c_IntType;

/**
 *  @brief I2C status type definition
 */
typedef enum
{
    I2C_MST_ACTIVITY = 0U, /*!< When master is not under idle bit, this bit will be set 1.
                                 - 0: means MASTER FSM is idle
                                 - 1: means MASTER FSM is not idle */
    I2C_SLV_ACTIVITY = 1U, /*!< When slave is not under idle bit, this bit will be set 1.
                              - 0: means SLAVE FSM is idle
                              - 1: means SLAVE FSM is not idle */
    I2C_TXFIFO_EMPTY_MASTER_HOLD = 2U, /*!< This bit indicates Tx FIFO is empty, and the the
                                         previous transferred command does not have Stop bit,so
                                         master hold the bus. */
    I2C_TXFIFO_EMPTY_SLAVE_HOLD = 3U,  /*!< This bit indicates when the Tx FIFO is empty, slave will
                                         hold the bus until slave TX FIFO has data to Transmit for
                                         the read request. */
    I2C_RXFIFO_FULL_MASTER_HOLD = 4U,  /*!< This bit indicates RX FIFO is full and receive new data,
                                         so master will hold the bus. */
    I2C_RXFIFO_FULL_SLAVE_HOLD = 5U,   /*!< This bit indicates RX FIFO is full and receive new data,
                                         so slave will hold the bus. */
    I2C_STATUS_TFNF = 6U,              /*!< Transmit FIFO not full,means TX FIFO still has one or
                                         more empty locations. */
    I2C_STATUS_TFE = 7U,  /*!< Transmit FIFO empty,means TX FIFO is completely empty. */
    I2C_STATUS_RFNE = 8U, /*!< Receive FIFO not empty.When RX FIFO has one or more
                            entries already. This bit will be set to 1. */
    I2C_STATUS_RFF = 9U,  /*!< Receive FIFO full.When RX FIFO is completely full,
                            this bit will be set 1. */
    I2C_SDA_ERR_RECOVER_STUCK_LOW = 10U, /*!< SDA error recover from stuck at low phase.This bit is
                                      set when SDA fail to recover,and still stuck at low phase. */
    I2C_SLAVE_IS_DISABLED_UNDER_ACT = 11U, /*!< Slave is disabled under active state.When read as 1,
                                            it means slave is potentially disabled during slave
                                            transfer phase. */
    I2C_SLAVE_RX_DATA_DISCARD = 12U, /*!< Slave receive data discard.When read as 1, it means I2C
                                      slave is aborted with at least one data byte from I2C
                                      transfer due to MODULE_EN from 1 to 0. */
    I2C_ENABLE = 13U                 /*!< I2C enable flag.
                                       - 0: means I2C is disable
                                       - 1: means I2C is enabled */
} I2c_StatusType;

/**
 *  @brief I2C tx abort Source type definition
 */
typedef enum
{
    I2C_ERR_GEN_CALL_NO_ACK = 0U,     /*!< I2C in master mode sent a General Call and no slave
                                          on the bus acknowledged the General Call. */
    I2C_ERR_GEN_CALL_READ = 1U,       /*!< I2C in master mode sent a General Call but the user
                                       programmed the byte following the General Call to be
                                       a read from the bus */
    I2C_ERR_START_BYTE_ACK_DET = 2U,  /*!< Master has sent a START Byte and the START Byte was
                                       acknowledged (wrong behavior) */
    I2C_ERR_SBYTE_NORSTRT = 3U,       /*!< The start is disabled and the user is trying to send
                                       a START Byte */
    I2C_ERR_H_NO_RSTRT = 4U,          /*!< The Restart is disabled and the user is trying to use
                                       the master to transfer data in high speed mode. */
    I2C_ERR_H_MCODE_ACK_DET = 5U,     /*!< Master is in High Speed mode and the High Speed
                                       Master code was acknowledged (wrong behavior). */
    I2C_ERR_7BIT_ADDR_NO_ACK = 6U,    /*!< Master is in 7-bit addressing mode and the address
                                       sent was not acknowledged by any slave */
    I2C_ERR_10BIT_ADDR1_NO_ACK = 7U,  /*!< Master is in 10-bit address mode and the first 10-bit
                                       address byte was not acknowledged by any slave. */
    I2C_ERR_10BIT_ADDR2_NO_ACK = 8U,  /*!< Master is in 10-bit address mode and the second
                                       address byte of the 10-bit address was not
                                       acknowledged by any slave. */
    I2C_ERR_10BIT_READ_NO_RSTRT = 9U, /*!< Will assert 1 when read 10 bit under EN_RESTART = 0. */
    I2C_ERR_DATA_NO_ACK = 10U,        /*!< This is a master-mode only bit. Master has received
                                      an acknowledgement for the address, but when it sent
                                      data byte(s) following the address, it did not
                                      receive an acknowledge from the remote slave(s). */
    I2C_ERR_MASTER_LOST = 11U,        /*!< Master has lost arbitration, or if
                                         I2C_ERROR_STATUS[13] is also set, then the slave
                                         transmitter has lost arbitration. */
    I2C_ERR_MASTER_DIS = 12U,         /*!< User tries to initiate a Master operation with the
                                      Master mode disabled */
    I2C_ERR_SLAVE_ARBLOST = 13U,      /*!< Slave lost the bus while transmitting data to a
                                      remote master.I2C_ERROR_STATUS[14] is set at the same
                                      time. */
    I2C_ERR_MASTER_ABRT = 14U,        /*!< This is a master-mode-only bit. Master has detected
                                      the transfer abort. */
    I2C_ERR_SLAVE_READ_REQ = 15U,     /*!< When the processor side responds to a slave mode
                                      request for data to be transmitted to a remote master
                                      and user writes a 1 in CMD_MASTER_DIRECTION (bit 8)
                                      of I2C_COMMAND_REG register. */
    I2C_ERR_SLAVE_FLUSH_TXFIFO = 16U, /*!< Slave has received a read command and some data
                                      exists in the TX FIFO so the slave issues a
                                      ERROR_ABORT interrupt to flush old data in TX FIFO. */
    I2C_ERR_SDA_LOW_TIMEOUT = 17U     /*!< SDA stuck at low and timeout error for master mode. */
} I2c_ErrorStatusType;

/**
 *  @brief I2C No. type definition
 */
typedef enum
{
    I2C_ID_0 = 0U /*!< I2C0 port define */
#if (I2C_INSTANCE_NUM > 1U)
        ,
    I2C_ID_1 = 1U, /*!< I2C1 port define */
    I2C_ID_2 = 2U, /*!< I2C2 port define */
    I2C_ID_3 = 3U  /*!< I2C3 port define */
#endif
} I2c_IdType;

/**
 *  @brief I2C Reset Fifo type definition
 */
typedef enum
{
    I2C_RESET_GLOBAL = 0U, /*!< I2C reset both tx and rx fifo */
    I2C_RESET_TXFIFO = 1U, /*!< I2C reset TXFIFO   */
    I2C_RESET_RXFIFO = 2U  /*!< I2C reset RXFIFO   */
} I2c_ResetFifoType;

/**
 *  @brief I2C SCL timing selection type definition
 */
typedef enum
{
    I2C_DEFAULT_SCL_TIMING_CONFIG = 0U, /* Use default SCL timing configuration, which is up to
                                          100Kb/s for standard mode, up to 400Kb/s for fast mode,
                                          up to 1Mb/s for fast mode plus and up to 2.0Mb/s for high
                                          speed mode. The default duty ratio is approximately 50%
                                          with time limit of I2C specification. */
    I2C_CUSTOM_SCL_TIMING_CONFIG = 1U   /* Use custom SCL timing configuration by calling
                                        I2c_ConfigSclTiming(), the calculation of target bitrate
                                        and duty ratio is shown in Reference Manual */
} I2c_SclTimingSelectType;

/**
 *  @brief I2C SCL timing config definition
 */
typedef struct
{
    I2c_SpeedType SpeedMode; /*!< Specifies the I2C speed mode */
    uint16        HighCount; /*!< Sets the high count in units of I2C functional clock period,
                                The SCL actual high time phase equals highCount+spikeCount+7 */
    uint16 LowCount;         /*!< Sets the low count in units of I2C functional clock period,
                                The SCL actual low time phase equals lowCount+1 */
    uint16 SpikeCount;       /*!< Configure spike filter count in units of I2C functional clock
                                period */
} I2c_SclTimingType;

/**
 *  @brief I2C Configuration Structure type definition
 */
typedef struct
{
    I2c_ModeType MasterSlaveMode;         /*!< Specifies the I2C mode.
                                            - I2C_MASTER: I2C master enable
                                            - I2C_SLAVE: I2C slave enable*/
    I2c_SpeedType SpeedMode;              /*!< Specifies the I2C speed mode.
                                            - I2C_SPEED_STANDARD: standard speed (0 to 100 Kb/s)
                                            - I2C_SPEED_FAST: fast speed (<= 400 Kb/s)
                                            - I2C_SPEED_HIGH: high speed (Reference to RM)
                                            - I2C_SPEED_FAST_PLUS: fast plus speed(<= 1000 Kb/s) */
    I2c_AddrType AddrBitMode;             /*!< I2C start its transfer in 7 or 10 bits address mode
                                            - I2C_ADDR_BITS_7: 7 bits address mode
                                            - I2C_ADDR_BITS_10: 10 bits address mode */
    uint16 DestinationAddr;               /*!< This is the destination address for any master
                                            transaction, it  is ignored for I2C general call.
                                            This address can be 10 bits or less.*/
    uint32 OwnSlaveAddr0;                 /*!< Slave0 address when the I2C is operating as a slave.
                                            This parameter can be a 7-bit or 10-bit address. */
    uint32 OwnSlaveAddr1;                 /*!< Slave1 address when the I2C is operating as a slave.
                                              This parameter can be a 7-bit or 10-bit address. */
    uint32 OwnSlaveAddr2;                 /*!< Slave2 address when the I2C is operating as a slave.
                                              This parameter can be a 7-bit or 10-bit address. */
    Common_ControlStateType Restart;      /*!< Determines whether RESTART conditions may be
                                         sent when acting as a master.
                                     - COMMON_ENABLE: enable RESTART condition
                                     - COMMON_DISABLE: disable RESTART condition
                                     When the RESTART is disabled, the I2C module master is
                                     incapable of performing the following functions:
                                     - Sending a START BYTE
                                     - Performing any high-speed mode operation
                                     - Performing direction changes in combined format mode
                                     - Performing a read operation with a 10-bit address */
    uint32 OscFreq;                       /*!< Frequency of the OSC clock when I2C select OSC or
                                              SPLL(using OSC as reference clock) as clock source.
                                              Meaningless when select other clock source */
    I2c_SclTimingSelectType SclTimingSel; /*!< I2C SCL timing selection
                                        - I2C_DEFAULT_SCL_TIMING_CONFIG: use default configuration
                                        - I2C_CUSTOM_SCL_TIMING_CONFIG: use custom configuration */
} I2c_ConfigType;

/**
 *  @brief I2C FIFO threshold level type definition
 */
typedef struct
{
    uint32 RecvFifoThr;     /*!< Receive FIFO threshold level,the valid range is 0 - 3. */
    uint32 TransmitFifoThr; /*!< Transmit FIFO threshold level,the valid range is 0 - 3. */
} I2c_FifoConfigType;

/**
 *  @brief I2C SDA hold time type definition
 */
typedef struct
{
    uint32 SdaReceiveHoldTime;  /*!< Sets the required SDA hold time in units of I2C function
                                       clock period, when I2C module acts as a receiver.
                                       SDA data hold time after SCL negedge. */
    uint32 SdaTransmitHoldTime; /*!< Sets the required SDA hold time in units of I2C function
                                       clock period, when I2C module acts as a transmitter.
                                       SDA data hold time after SCL negedge. */
} I2c_SdaHoldTimeType;

/**
 *  @brief I2C DMA request FIFO level type definition
 */
typedef struct
{
    uint32 I2cDmaTransmitReqLevel; /*!< DMA transmit data level, the valid range is 0 - 3 */
    uint32 I2cDmaRecvReqLevel;     /*!< DMA Receive data level, the valid range is 0 - 3 */
} I2c_DmaConfigType;

/** @} end of group I2c_Public_TypeDefinition*/

/** @defgroup I2c_Global_VariableDeclaration
 *  @{
 */

/** @} end of group I2c_Global_VariableDeclaration */

/** @defgroup I2c_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Install call back function
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  IntType: Specified interrupt type. I2C_INT_ALL is invalid.
 *                           -I2C_INT_GEN_CALL
 *                           -I2C_INT_TX_OVER
 *                           -I2C_INT_ERROR_ABORT
 *                           -I2C_INT_ACTIVITY
 *                           -I2C_INT_STOP_DET
 *                           -I2C_INT_START_DET
 *                           -I2C_INT_SLV_ADDR2_MATCH
 *                           -I2C_INT_SLV_ADDR1_MATCH
 *                           -I2C_INT_SLV_ADDR0_MATCH
 *                           -I2C_INT_RD_REQ
 *                           -I2C_INT_RX_DONE
 *                           -I2C_INT_RX_UNDER
 *                           -I2C_INT_RX_OVER
 *                           -I2C_INT_RESTART_DET
 *                           -I2C_INT_SCL_STUCK_AT_LOW
 *                           -I2C_INT_SDA_STUCK_AT_LOW
 *                           -I2C_INT_RX_FULL
 *                           -I2C_INT_TX_EMPTY
 * @param[in]  CbFun: Pointer to callback function.
 *
 * @return none
 *
 */
void I2c_InstallCallBackFunc(const I2c_IdType I2cId, const I2c_IntType IntType,
                             Isr_CbFuncType *const CbFun);

/**
 * @brief      Initialize the I2C.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cConfigStruct: Pointer to a I2C configuration structure.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The I2C is successfully initialized
 * @retval     COMMON_ERR:  called while I2C is enabled or speed mode is invalid or the functional
 *                         clock does not match with given speed mode on default data transfer rate.
 *
 * @note       When OSC or SPLL or FRO64M is selected as I2C functional clock,
 *             the default data transfer rate is up to 100 Kb/s under standard speed mode,
 *             the default data transfer rate is up to 400 Kb/s under fast speed mode,
 *             the default data transfer rate is up to 1 Mb/s under fast plus speed mode.
 *             If I2C functional clock frequency(after divider in PARCC) is lower than minimum
 *             required frequency of given speed mode, the init function will return COMMON_ERR.
 *             the default data transfer rate is referenced to the Reference Manual under
 *             high-speed mode.
 *
 */
Common_ResultStatusType I2c_Init(const I2c_IdType            I2cId,
                                 const I2c_ConfigType *const I2cConfigStruct);

/**
 * @brief      Set the target address, this is ignored for I2C general call.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  TargetAddr: The target address for any master transaction.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is valid.
 * @retval     COMMON_ERR:  The configuration is invalid.
 *
 */
Common_ResultStatusType I2c_SetTargetAddr(const I2c_IdType I2cId, const uint32 TargetAddr);

/**
 * @brief      Set the Value of the I2C high speed mode master code.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  Value: High speed mode master code. The valid range is 0, 1, 2 ... 7.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The high speed mode master code is successfully configured.
 * @retval     COMMON_ERR:  The high speed mode master code is invalid when I2C module is enabled.
 *
 */
Common_ResultStatusType I2c_SetMasterModeCodeAddr(const I2c_IdType I2cId, const uint32 Value);

/**
 * @brief      Issues the STOP_DETECT interrupt if addressed in slave mode.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  StopDetAddressedType: Specified types.
 *             - I2C_SLV_STOP_DET:I2C issues the STOP_DETECT
 *               irrespective of whether it is addressed or not.
 *             - I2C_SLV_STOP_DET_WHEN_ADDRESS_MATCH:I2C issues the STOP_DETECT interrupt
 *               only when it is addressed.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The STOP_DETECT interrupt mode is successfully configured.
 * @retval     COMMON_ERR:  The STOP_DETECT interrupt mode configuration is invalid.
 *
 */
Common_ResultStatusType
I2c_StopDetIfSlvAddressed(const I2c_IdType               I2cId,
                          const I2c_StopDetAddressedType StopDetAddressedType);

/**
 * @brief      Issues the STOP_DETECT interrupt if master active.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  StopDetMstActiveType: Specified types.
 *             - I2C_MST_STOP_DET: I2C issues the STOP_DETECT
 *               irrespective of whether the master is active.
 *             - I2C_MST_STOP_DET_WHEN_ACTIVE: I2C issues the STOP_DETECT interrupt
 *               only when the master is active.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The STOP_DETECT interrupt mode is successfully configured
 * @retval     COMMON_ERR:  The STOP_DETECT interrupt mode configuration is invalid
 *
 */
Common_ResultStatusType I2c_StopDetIfMstActive(const I2c_IdType            I2cId,
                                               const I2c_StopDetActiveType StopDetMstActiveType);

/**
 * @brief      Control whether I2C module should hold the bus when the Rx FIFO
 *             is physically full to its RXFIFO_DEPTH.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  NewState: Enable/Disable function state.
 *             - COMMON_ENABLE: Hold the bus when the Rx FIFO is physically full to its
 *               RXFIFO_DEPTH.
 *             - COMMON_DISABLE: When Rx FIFO's RXFIFO_DEPTH is physically full,
 *               the bus is not hold.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is valid
 * @retval     COMMON_ERR:  The configuration is invalid
 *
 */
Common_ResultStatusType I2c_EnableHoldBus(const I2c_IdType              I2cId,
                                          const Common_ControlStateType NewState);

/**
 * @brief      Configure speed mode and SCL timing.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  SclTimingConfig: Pointer to a SCL timing configuration structure.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: The SCL timing configuration is successfully configured.
 * @retval     COMMON_ERR:  The SCL timing configuration is configured while I2C is enabled or
 *                          speed mode is invalid.
 *
 * @note       This function is to configure speed mode and
 *             custom data transfer rate and duty cycle with any clock source supported.
 *             This function need to be called after I2c_Init() with SclTimingSel selecting
 *             I2C_CUSTOM_SCL_TIMING_CONFIG.
 *             Please refer to RM for the valid maximum and minimum values of HighCount and LowCount
 *             in different rate modes.
 *
 */
Common_ResultStatusType I2c_ConfigSclTiming(const I2c_IdType               I2cId,
                                            const I2c_SclTimingType *const SclTimingConfig);

/**
 * @brief      Initializes the I2C DMA.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cDmaConfig: Pointer to a I2C DMA configuration structure.
 *
 * @return     none
 *
 */
void I2c_ConfigDma(const I2c_IdType I2cId, const I2c_DmaConfigType *const I2cDmaConfig);

/**
 * @brief      Enable/Disable I2C DMA function.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  TransmitDmaCtrl: Transmit DMA Enable/Disable function state.
 * @param[in]  RcvDmaCtrl: Receive DMA Enable/Disable function state.
 *
 * @return     none
 *
 */
void I2c_EnableDma(const I2c_IdType I2cId, const Common_ControlStateType TransmitDmaCtrl,
                   const Common_ControlStateType RcvDmaCtrl);

/**
 * @brief      Set I2C SDA Transmit hold time.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cSdaTxHoldTime: Pointer to a I2C SDA Transmit hold time structure.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: SDA transmit hold time is successfully configured.
 * @retval     COMMON_ERR:  SDA transmit hold time cannot be configured when I2C module enabled.
 *
 */
Common_ResultStatusType I2c_SetSdaTxHoldTime(const I2c_IdType                 I2cId,
                                             const I2c_SdaHoldTimeType *const I2cSdaTxHoldTime);

/**
 * @brief      Set I2C SDA Receive hold time.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cSdaRxHoldTime: Pointer to a I2C SDA Receive hold time structure.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: SDA receive hold time is successfully configured.
 * @retval     COMMON_ERR:  SDA receive hold time cannot be configured when I2C module enabled.
 *
 */
Common_ResultStatusType I2c_SetSdaRxHoldTime(const I2c_IdType                 I2cId,
                                             const I2c_SdaHoldTimeType *const I2cSdaRxHoldTime);

/**
 * @brief      SCL stuck at low timeout.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  TimeOut: SCL stuck at low time of duration.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: SCL hold low timeout is successfully configured.
 * @retval     COMMON_ERR:  SCL hold low timeout cannot be configured when I2C module enabled.
 *
 * @note       I2C module generates the SCL_STUCK_AT_LOW interrupt to indicate
 *             SCL stuck at low if it detects the SCL stuck at low for the
 *             I2C_SCL_LOW_TIMEOUT in units of I2C function clock period.
 *
 */
Common_ResultStatusType I2c_SetSclHoldLowTimeout(const I2c_IdType I2cId, const uint32 TimeOut);

/**
 * @brief      SDA stuck at low timeout.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  TimeOut: SDA stuck at low time of duration.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: SDA hold low timeout is successfully configured.
 * @retval     COMMON_ERR:  SDA hold low timeout cannot be configured when I2C module enabled.
 *
 * @note       I2C module initiates the recovery of SDA line through enabling
 *             the SDA_RECOVER_EN bit if it detects the SDA stuck at low for the
 *             I2C_SDA_LOW_TIMEOUT in units of I2C function clock period.
 *
 */
Common_ResultStatusType I2c_SetSdaHoldLowTimeout(const I2c_IdType I2cId, const uint32 TimeOut);

/**
 * @brief      Enable I2C.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
void I2c_Enable(const I2c_IdType I2cId);

/**
 * @brief      Disable I2C.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
void I2c_Disable(const I2c_IdType I2cId);

/**
 * @brief      I2C bus recover feature in master mode.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  NewState: Enable/Disable function state.
 *            - COMMON_ENABLE: Means bus recover feature is enable.
 *            - COMMON_DISABLE: Means bus recover feature is disabled.
 *
 * @return     none
 *
 */
void I2c_EnableRecoverMstBus(const I2c_IdType I2cId, const Common_ControlStateType NewState);

/**
 * @brief      I2C SDA recover feature.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  NewState: Enable/Disable function state.
 *            - COMMON_ENABLE: Means SDA recover feature is enable.
 *            - COMMON_DISABLE: Means SDA recover feature is disabled.
 *
 * @return     none
 *
 */
void I2c_EnableRecoverSda(const I2c_IdType I2cId, const Common_ControlStateType NewState);

/**
 * @brief       Block or not block the transmission of data on I2C bus.
 *
 * @param[in]   I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]   NewState: Enable/Disable function state.
 *              - COMMON_ENABLE: Blocks the transmission of data on I2C bus even if
 *                    Tx FIFO has data to transmit.
 *              - COMMON_DISABLE: The transmission of data starts on I2C bus automatically,
 *                     as soon as the first data is available in the Tx FIFO.
 *
 * @return      none
 *
 * @note        Need to prioritize calling this function when I2C is idle, and Tx FIFO is empty.
 *              It will block Tx FIFO transfer when any data is put into Tx FIFO until block the
 *              transmission of data is disabled.
 *
 */
void I2c_EnableBlockMasterTx(const I2c_IdType I2cId, const Common_ControlStateType NewState);

/**
 * @brief      Enable/Disable transfer abort.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  NewState: Enable/Disable function state.
 *             - COMMON_ENABLE: ABORT operation in progress.
 *             - COMMON_DISABLE: ABORT not initiated or ABORT done.
 *
 * @return     none
 *
 */
void I2c_EnableMasterTxAbort(const I2c_IdType I2cId, const Common_ControlStateType NewState);

/**
 * @brief      Configure the FIFO threshold level.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  FifoConfig: Pointer to FIFO type structure.
 *
 * @return none
 *
 */
void I2c_ConfigFifo(const I2c_IdType I2cId, const I2c_FifoConfigType *const FifoConfig);

/**
 * @brief      Get transmit FIFO level
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The number of valid data entries in the transmit FIFO memory.
 *
 */
uint32 I2c_GetTxFifoLevel(const I2c_IdType I2cId);

/**
 * @brief      Get receive FIFO level
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The number of valid data entries in the receive FIFO memory.
 *
 */
uint32 I2c_GetRxFifoLevel(const I2c_IdType I2cId);

/**
 * @brief      I2C master selects transfer address function.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  TransAddrType:transfer address types
 *             - I2C_DEST_ADDR
 *             - I2C_GEN_CALL_ADDR
 *             - I2C_START_BYTE
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is valid.
 * @retval     COMMON_ERR:  The configuration is invalid.
 *
 */
Common_ResultStatusType I2c_SelectMasterCmd(const I2c_IdType           I2cId,
                                            const I2c_MstCmdSelectType TransAddrType);

/**
 * @brief      Enable/Disable I2C general call ack function.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  NewState: Enable/Disable function state.
 *             - COMMON_ENABLE: I2C responses with a ACK when it receives a general call.
 *             - COMMON_DISABLE: No ACK the general call and doesn't generate general
 *                      call interrupt.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: General call ACK state is successfully configured.
 * @retval     COMMON_ERR:  Need to disable the I2C module to reconfigure general call ACK state.
 *
 */
Common_ResultStatusType I2c_EnableGeneralCallAck(const I2c_IdType              I2cId,
                                                 const Common_ControlStateType NewState);

/**
 * @brief      Generate a NACK for the data part of a transfer when i2c is
 *             acting as a slave receiver
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  GenNack: Generate ACK/NACK type.
 *             - I2C_GEN_NACK_AFTER_RCV:I2C generates NACK after data byte received.
 *             - I2C_GEN_NACK_OR_ACK_NORMAL:I2C generates NACK/ACK normally.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: Generate ACK/NACK type is successfully configured.
 * @retval     COMMON_ERR:  Generate ACK/NACK invalid, only can config in I2C slave mode.
 *
 */
Common_ResultStatusType I2c_SelectSlaveGenerateNackCmd(const I2c_IdType             I2cId,
                                                       const I2c_GenSlvDataNackType GenNack);

/**
 * @brief      Send one byte when i2c as a master.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  RestartStopType: Specified Restart,Stop type.
 *             - I2C_RESTART_AND_STOP_DISABLE
 *             - I2C_STOP_EN
 *             - I2C_RESTART_EN
 * @param[in]  Data: The data to be send.
 *
 * @return     none
 *
 */
void I2c_MasterSendByte(const I2c_IdType I2cId, const I2c_RestartStopType RestartStopType,
                        const uint8 Data);

/**
 * @brief      Send one byte when i2c as a slave.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  Data: The data to be send.
 *
 * @return     none
 *
 */
void I2c_SlaveSendByte(const I2c_IdType I2cId, const uint8 Data);

/**
 * @brief      Master read request.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  RestartStopType: Specified Restart,Stop type.
 *             - I2C_RESTART_AND_STOP_DISABLE
 *             - I2C_STOP_EN
 *             - I2C_RESTART_EN
 *
 * @return     none
 *
 */
void I2c_MasterReadCmd(const I2c_IdType I2cId, const I2c_RestartStopType RestartStopType);

/**
 * @brief      I2C read one byte .
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The received data
 *
 */
uint8 I2c_ReceiveByte(const I2c_IdType I2cId);

/**
 * @brief      Set sda setup time when i2c is acting as a slave transmitter.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  Length: The Length of setup time is calculated using
 *                     [(SDA_SETUP_TIMING - 1) * (i2c function clock period)].
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The I2C SDA recover configuration is valid
 * @retval     COMMON_ERR:  The I2C SDA recover configuration is invalid
 *
 */
Common_ResultStatusType I2c_SetSdaSetupTime(const I2c_IdType I2cId, const uint8 Length);

/**
 * @brief      Enable/Disable specified interrupt type.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  IntType:  Specified interrupt type.
 *             - I2C_INT_GEN_CALL
 *             - I2C_INT_TX_OVER
 *             - I2C_INT_ERROR_ABORT
 *             - I2C_INT_ACTIVITY
 *             - I2C_INT_STOP_DET
 *             - I2C_INT_START_DET
 *             - I2C_INT_SLV_ADDR2_MATCH
 *             - I2C_INT_SLV_ADDR1_MATCH
 *             - I2C_INT_SLV_ADDR0_MATCH
 *             - I2C_INT_RD_REQ
 *             - I2C_INT_RX_DONE
 *             - I2C_INT_RX_UNDER
 *             - I2C_INT_RX_OVER
 *             - I2C_INT_RESTART_DET
 *             - I2C_INT_SCL_STUCK_AT_LOW
 *             - I2C_INT_SDA_STUCK_AT_LOW
 *             - I2C_INT_RX_FULL
 *             - I2C_INT_TX_EMPTY
 *             - I2C_INT_ALL
 * @param[in]  NewState:  Interrupt enable/disable type.
 *             - COMMON_ENABLE: enable interrupt
 *             - COMMON_DISABLE: disable interrupt
 *
 * @return     none
 *
 */
void I2c_IntMask(const I2c_IdType I2cId, const I2c_IntType IntType,
                 const Common_ControlStateType NewState);

/**
 * @brief      Check whether interrupt status flag is set or not for given
 *             interrupt type.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  IntType:  Specified interrupt type.
 *             - I2C_INT_GEN_CALL
 *             - I2C_INT_TX_OVER
 *             - I2C_INT_ERROR_ABORT
 *             - I2C_INT_ACTIVITY
 *             - I2C_INT_STOP_DET
 *             - I2C_INT_START_DET
 *             - I2C_INT_SLV_ADDR2_MATCH
 *             - I2C_INT_SLV_ADDR1_MATCH
 *             - I2C_INT_SLV_ADDR0_MATCH
 *             - I2C_INT_RD_REQ
 *             - I2C_INT_RX_DONE
 *             - I2C_INT_RX_UNDER
 *             - I2C_INT_RX_OVER
 *             - I2C_INT_RESTART_DET
 *             - I2C_INT_SCL_STUCK_AT_LOW
 *             - I2C_INT_SDA_STUCK_AT_LOW
 *             - I2C_INT_RX_FULL
 *             - I2C_INT_TX_EMPTY
 *
 * @return     The status flag of interrupt status register.
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType I2c_GetIntStatus(const I2c_IdType I2cId, const I2c_IntType IntType);

/**
 * @brief      Check whether error status flag is set or not
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  ErrorType:  Specified abort type.
 *             - I2C_ERR_GEN_CALL_NO_ACK
 *             - I2C_ERR_GEN_CALL_READ
 *             - I2C_ERR_START_BYTE_ACK_DET
 *             - I2C_ERR_SBYTE_NORSTRT
 *             - I2C_ERR_H_NO_RSTRT
 *             - I2C_ERR_H_MCODE_ACK_DET
 *             - I2C_ERR_7BIT_ADDR_NO_ACK
 *             - I2C_ERR_10BIT_ADDR1_NO_ACK
 *             - I2C_ERR_10BIT_ADDR2_NO_ACK
 *             - I2C_ERR_10BIT_READ_NO_RSTRT
 *             - I2C_ERR_DATA_NO_ACK
 *             - I2C_ERR_MASTER_LOST
 *             - I2C_ERR_MASTER_DIS
 *             - I2C_ERR_SLAVE_ARBLOST
 *             - I2C_ERR_MASTER_ABRT
 *             - I2C_ERR_SLAVE_READ_REQ
 *             - I2C_ERR_SLAVE_FLUSH_TXFIFO
 *             - I2C_ERR_SDA_LOW_TIMEOUT
 *
 * @return     The status flag of error status register.
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType I2c_GetErrorStatus(const I2c_IdType          I2cId,
                                         const I2c_ErrorStatusType ErrorType);

/**
 * @brief      Clear specified interrupt type.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  IntType:  Specified interrupt type.
 *             - I2C_INT_GEN_CALL
 *             - I2C_INT_TX_OVER
 *             - I2C_INT_ERROR_ABORT
 *             - I2C_INT_ACTIVITY
 *             - I2C_INT_STOP_DET
 *             - I2C_INT_START_DET
 *             - I2C_INT_SLV_ADDR2_MATCH
 *             - I2C_INT_SLV_ADDR1_MATCH
 *             - I2C_INT_SLV_ADDR0_MATCH
 *             - I2C_INT_RD_REQ
 *             - I2C_INT_RX_DONE
 *             - I2C_INT_RX_UNDER
 *             - I2C_INT_RX_OVER
 *             - I2C_INT_RESTART_DET
 *             - I2C_INT_SCL_STUCK_AT_LOW
 *             - I2C_INT_SDA_STUCK_AT_LOW
 *             - I2C_INT_ALL
 *
 * @return     none
 *
 * @note       This API cannot clear RXFIFO_FULL and TXFIFO_EMPTY flag.
 *
 */
void I2c_ClearInt(const I2c_IdType I2cId, const I2c_IntType IntType);

/**
 * @brief      Clear all error status.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
void I2c_ClearAllErrorStatus(const I2c_IdType I2cId);

/**
 * @brief      The number of Tx FIFO data Master-Transmitter commands that
 *             are flushed due to ERROR_ABORT or SlaveTransmitter interrupt.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The error flush count.
 *
 */
uint32 I2c_GetErrorFlushCount(const I2c_IdType I2cId);

/**
 * @brief      Check whether status flag is set or not for given status type
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  StatusType:  Specified status type.
 *             - I2C_MST_ACTIVITY
 *             - I2C_SLV_ACTIVITY
 *             - I2C_TXFIFO_EMPTY_MASTER_HOLD
 *             - I2C_TXFIFO_EMPTY_SLAVE_HOLD
 *             - I2C_RXFIFO_FULL_MASTER_HOLD
 *             - I2C_RXFIFO_FULL_SLAVE_HOLD
 *             - I2C_STATUS_TFNF
 *             - I2C_STATUS_TFE
 *             - I2C_STATUS_RFNE
 *             - I2C_STATUS_RFF
 *             - I2C_SDA_ERR_RECOVER_STUCK_LOW
 *             - I2C_SLAVE_IS_DISABLED_UNDER_ACT
 *             - I2C_SLAVE_RX_DATA_DISCARD
 *             - I2C_ENABLE
 *
 * @return     The status flag of i2c status register.
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType I2c_GetStatus(const I2c_IdType I2cId, const I2c_StatusType StatusType);

/**
 * @brief      ENABLE/DISABLE I2C burst read from slave.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  NewState: Enable/Disable function state.
 *             - COMMON_ENABLE: Enable I2C burst read from slave.
 *             - COMMON_DISABLE: Disable I2C burst read from slave.
 *
 * @return     Common_ResultStatusType:The return value type.
 * @retval     COMMON_SUCC: The configuration is valid.
 * @retval     COMMON_ERR:  The configuration is invalid.
 *
 */
Common_ResultStatusType I2c_EnableMasterBurstRead(const I2c_IdType              I2cId,
                                                  const Common_ControlStateType NewState);

/**
 * @brief      In burst mode,Master read request with byte counter.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  ByteNum: The number of consecutive bytes received.The valid value is less than or
 *             equal to 0xFF.
 *
 * @return     none
 *
 * @note       In master burst read mode, the read command must be I2C_RESTART_AND_STOP_DISABLE.
 *
 */
void I2c_MasterBurstReadCmd(const I2c_IdType I2cId, const uint32 ByteNum);

/**
 * @brief      Reset I2C FIFO.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cResetFifoType: Select the type of FIFO to be cleared.
 *             -I2C_RESET_GLOBAL: I2C reset both tx and rx fifo
 *             -I2C_RESET_TXFIFO: I2C reset TXFIFO
 *             -I2C_RESET_RXFIFO: I2C reset RXFIFO
 *
 *
 * @return     none
 *
 */
void I2c_ResetFifo(const I2c_IdType I2cId, const I2c_ResetFifoType I2cResetFifoType);

/**
 * @brief      Enable/Disable I2C work during stop mode.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3
 * @param[in]  NewState: Enable/Disable function state.
 *             - COMMON_ENABLE: Enable i2c working during stop mode.
 *             - COMMON_DISABLE: Disable i2c working during stop mode.
 *
 * @return     none
 *
 */
void I2c_EnableWorkDurStopMode(const I2c_IdType I2cId, const Common_ControlStateType NewState);

/** @} end of group I2c_Public_FunctionDeclaration */

/** @} end of group I2C */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* End of I2C_DRV_H*/
