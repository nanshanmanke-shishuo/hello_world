/**************************************************************************************************/
/**
 * @file      : Uart_Drv.h
 * @brief     : Uart module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef UART_DRV_H
#define UART_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup UART
 *  @{
 */

/** @defgroup Uart_Public_MacroDefinition
 *  @{
 */
#define UART_INT_NUM          (14U)
#define UART_LIN_DATA_LEN_MAX (8U)
#define UART_CAN_DATA_LEN_MAX (31U)
/** @} end of group Uart_Public_MacroDefinition */

/** @defgroup Uart_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief UART ID type definition
 *         In 146MS and 148MS, there are 6 UART instances.
 *         In 146MB and 148MB, there are 2 UART instances.
 */
typedef enum
{
    UART0_ID = 0U, /*!< UART instance 0 ID */
    UART1_ID       /*!< UART instance 1 ID */
#if (6U == UART_INSTANCE_NUM)
    ,
    UART2_ID,      /*!< UART instance 2 ID */
    UART3_ID,      /*!< UART instance 3 ID */
    UART4_ID,      /*!< UART instance 4 ID */
    UART5_ID       /*!< UART instance 5 ID */
#endif
} Uart_IdType;

/**
 *  @brief UART mode type definition
 */
typedef enum
{
    UART_MODE_UART = 0U, /*!< UART mode */
    UART_MODE_LIN        /*!< LIN mode */
} Uart_ModeType;

/**
 *  @brief UART parity type definition
 */
typedef enum
{
    UART_PARITY_NONE = 0U, /*!< UART parity none */
    UART_PARITY_ODD,       /*!< UART parity odd  */
    UART_PARITY_EVEN,      /*!< UART parity even */
    UART_PARITY_STP_0,     /*!< UART parity stick logic 0 */
    UART_PARITY_STP_1      /*!< UART parity stick logic 1 */
} Uart_ParityType;

/**
 *  @brief UART data bits type definition
 */
typedef enum
{
    UART_DATABITS_5 = 0U, /*!< UART data bits length: 5 bits */
    UART_DATABITS_6,      /*!< UART data bits length: 6 bits */
    UART_DATABITS_7,      /*!< UART data bits length: 7 bits */
    UART_DATABITS_8,      /*!< UART data bits length: 8 bits */
    UART_DATABITS_9       /*!< UART data bits length: 9 bits */
} Uart_DataBitsType;

/**
 *  @brief UART CAN data bits type definition
 */
typedef enum
{
    UART_CAN_DATABITS_5 = 0U, /*!< UART data bits length: 5 bits */
    UART_CAN_DATABITS_6,      /*!< UART data bits length: 6 bits */
    UART_CAN_DATABITS_7,      /*!< UART data bits length: 7 bits */
    UART_CAN_DATABITS_8       /*!< UART data bits length: 8 bits */
} Uart_CanDataBitsType;

/**
 *  @brief UART stop bits type definition
 */
typedef enum
{
    UART_STOPBITS_1 = 0U, /*!< UART stop bits length: 1 bit */
    UART_STOPBITS_1P5_2   /*!< UART stop bits length: 1.5 or 2 bits */
} Uart_StopBitsType;

/**
 *  @brief UART over sample rate type definition
 */
typedef enum
{
    UART_OVER_SAMPLE_RATE_4 = 4U,  /*!< UART over sample rate :4 */
    UART_OVER_SAMPLE_RATE_8 = 8U,  /*!< UART over sample rate :8 */
    UART_OVER_SAMPLE_RATE_16 = 16U /*!< UART over sample rate :16 */
} Uart_OverSmpRateType;

/**
 *  @brief UART IDLE detect length type definition
 */
typedef enum
{
    UART_IDLE_DETECT_LENGTH_1 = 0U, /*!< UART idle detection length: 1 T(bit)    */
    UART_IDLE_DETECT_LENGTH_2,      /*!< UART idle detection length: 2 T(bit)   */
    UART_IDLE_DETECT_LENGTH_4,      /*!< UART idle detection length: 4 T(bit)   */
    UART_IDLE_DETECT_LENGTH_8,      /*!< UART idle detection length: 8 T(bit)   */
    UART_IDLE_DETECT_LENGTH_16,     /*!< UART idle detection length: 16 T(bit)  */
    UART_IDLE_DETECT_LENGTH_32,     /*!< UART idle detection length: 32 T(bit)  */
    UART_IDLE_DETECT_LENGTH_64,     /*!< UART idle detection length: 64 T(bit)  */
    UART_IDLE_DETECT_LENGTH_128     /*!< UART idle detection length: 128 T(bit) */
} Uart_IdleDetectLengthType;

/**
 *  @brief UART Line status bit type definition
 */
typedef enum
{
    UART_LINESTA_DR = 0U,   /*!< Data ready */
    UART_LINESTA_OE,        /*!< Overrun error */
    UART_LINESTA_PE,        /*!< Parity error */
    UART_LINESTA_FE,        /*!< Framing Error */
    UART_LINESTA_BI,        /*!< Break interrupt flag */
    UART_LINESTA_THRE,      /*!< Transmit holding register empty */
    UART_LINESTA_TEMT,      /*!< Transmit empty */
    UART_LINESTA_RFE,       /*!< RCV FIFO error */
    UART_LINESTA_TRANS_ERR, /*!< Indicate whether any of 'OE','PE',
                            'FE','BI' and 'RFE' happens */
    UART_LINESTA_ADDR_RCVD, /*!< Address receive */
    UART_LINESTA_ASYNC,     /*!< async interrupt flag*/
    UART_LINESTA_ALL        /*!< all line status */
} Uart_LineStatusType;

/**
 *  @brief UART status type definition
 */
typedef enum
{
    UART_STA_BUSY = 0U, /*!< UART busy status */
    UART_STA_TFNF,      /*!< UART tx fifo not full */
    UART_STA_TFE,       /*!< UART tx fifo empty */
    UART_STA_RFNE,      /*!< UART receive fifo not empty */
    UART_STA_RFF        /*!< UART receive fifo full */
} Uart_StatusType;

/**
 *  @brief UART, LIN and CAN interrupt type definition
 */
typedef enum
{
    UART_INT_RBFI = 0U,          /*!< Received data available interrupt.*/
    UART_INT_TBEI,               /*!< Transmit holding register empty interrupt */
    UART_INT_LSI,                /*!< RX line status interrupt*/
    UART_INT_MODEM,              /*!< CTS interrupt */
    UART_INT_RCVRTO,             /*!< Character timeout interrupt, it is
                                     effective only when enable the fifo */
    UART_INT_PTIME,              /*!< Programmable THRE interrupt*/
    UART_INT_ASYNC,              /*!< stop mode wake up: Async interrupt */
    UART_INT_BYDET,              /*!< Busy detect interrupt */
    UART_INT_LIN_ERR,            /*!< LIN ERR interrupt.*/
    UART_INT_LIN_WUP_OP_SUCC,    /*!< LIN wakeup operation success interrupt */
    UART_INT_LIN_HEADER_OP_SUCC, /*!< LIN header operation success interrupt*/
    UART_INT_LIN_RSP_OP_SUCC,    /*!< LIN response operation success interrupt */
    UART_INT_LIN_ALL,            /*!< All LIN interrupt */
    UART_INT_CAN_OP_ERR,         /*!< CAN operation error */
    UART_INT_CAN_OP_SUCC,        /*!< CAN operation success */
    UART_INT_CAN_ALL,            /*!< ALL CAN interrupt */
    UART_INT_ALL                 /*!< All UART interrupt */
} Uart_IntType;

/**
 *  @brief  LIN interrupt status type definition
 */
typedef enum
{
    UART_LIN_INTSTA_ERR = 0U,       /*!< LIN error status.*/
    UART_LIN_INTSTA_WUP_OP_SUCC,    /*!< LIN wakeup success */
    UART_LIN_INTSTA_HEADER_OP_SUCC, /*!< LIN header operation success*/
    UART_LIN_INTSTA_RSP_OP_SUCC     /*!< LIN response operation success */
} Uart_LinIntStaType;

/**
 *  @brief  CAN interrupt status type definition
 */
typedef enum
{
    UART_CAN_INTSTA_OP_ERR = 0U, /*!< CAN operation error status.*/
    UART_CAN_INTSTA_OP_SUCC      /*!< CAN operation success status */
} Uart_CanIntStaType;

/**
 *  @brief UART LIN error status type definition
 */
typedef enum
{
    UART_LIN_ERROR_SYNC = 0U, /*!< LIN sync field error.*/
    UART_LIN_ERROR_PID,       /*!< LIN pid error */
    UART_LIN_ERROR_CHECKSUM,  /*!< LIN checksum error*/
    UART_LIN_ERROR_TO,        /*!< LIN timeout error */
    UART_LIN_ERROR_BIT,       /*!< LIN bit error */
    UART_LIN_ERROR_WUP_TO,    /*!< LIN wakeup timeout error */
    UART_LIN_ERROR_ALL        /*!< All LIN error */
} Uart_LinErrorType;

/**
 *  @brief UART CAN error status type definition
 */
typedef enum
{
    UART_CAN_ERROR_CRC = 0U, /*!< CAN CRC error */
    UART_CAN_ERROR_TO,       /*!< CAN timeout error */
    UART_CAN_ERROR_BIT,      /*!< CAN bit error */
    UART_CAN_ERROR_DATA_TO,  /*!< CAN received data length error */
    UART_CAN_ERROR_ALL       /*!< All CAN error */
} Uart_CanErrorType;

/**
 *  @brief UART LIN mode type definition
 */
typedef enum
{
    UART_LIN_SLAVE = 0U, /*!< work as a LIN slave */
    UART_LIN_MASTER      /*!< work as a LIN master */
} Uart_LinModeType;

/**
 *  @brief UART LIN break detect length type definition
 */
typedef enum
{
    UART_LIN_DETECT_BREAK_DATA_LEN_PLUS_1P5 = 0U, /*!< The detect break length is data length
                                                      configured in UART_LCR[DLS] plus 1.5 bits, for
                                                      example, if UART_LCR[DLS] is 0b11, the detect
                                                      break length will be 8 plus 1.5, which is 9.5
                                                      bits zeros. */
    UART_LIN_DETECT_BREAK_10P5                    /*!< The detect break length is 10.5 bits zero. */
} Uart_LinBreakDetLenType;

/**
 *  @brief UART LIN checksum type definition
 */
typedef enum
{
    UART_LIN_CHECKSUM_CLASSIC = 0U, /*!< classic checksum */
    UART_LIN_CHECKSUM_ENHANCED      /*!< enhanced checksum */
} Uart_LinCheckSumType;

/**
 *  @brief UART LIN wakeup timeout action type definition
 */
typedef enum
{
    UART_LIN_WUP_TO_ACT_IGNORE = 0U, /*!< When dominant pulse which is longer than the high
                                    threshold, it is not taken as a valid wakeup signal. LIN will
                                    ignore his signal and detect next valid domininant pulse */
    UART_LIN_WUP_TO_ACT_ERR          /*!< When dominant pulse which is longer than the high
                                    threshold, LIN will set the UART_LIN_ERR[WAKEUP_TO_ERR] and
                                    stop the wakeup operation. If error interrupt is enabled,
                                    it will generate an interrupt */
} Uart_LinWakeupTOActType;

/**
 *  @brief Lin send response result type definition
 */
typedef enum
{
    UART_LIN_SEND_RESPONSE_SUCC = 0U, /*!< Send response ok */
    UART_LIN_SEND_RESPONSE_ERR,       /*!< Failed to send response */
    UART_LIN_SEND_RESPONSE_TO,        /*!< Send response timeout, the response was not sent within
                                         the specified time */
    UART_LIN_SEND_RESPONSE_BIT_ERR    /*!< Bit error occurred while sending the response */
} Uart_LinSendRspResultType;

/**
 *  @brief UART Configuration Structure type definition
 */
typedef struct
{
    uint32                  BaudRate;        /*!< baud rate */
    Uart_DataBitsType       DataBits;        /*!< Data size, 5/6/7/8/9 bits */
    Uart_ParityType         Parity;          /*!< Parity Enable */
    Uart_StopBitsType       StopBits;        /*!< Number of stop bits */
    Common_ControlStateType AutoFlowControl; /*!< Auto flow control enable */
    uint32                  OscFreq;         /*!< the frequency of the OSC clock source */
} Uart_ConfigType;

/**
 *  @brief UART FIFO Configuration Structure type definition
 */
typedef struct
{
    Common_ControlStateType FifoEnable;  /*!< Enable/disable FIFO function*/
    Common_ControlStateType TxFifoReset; /*!< Reset tx FIFO */
    Common_ControlStateType RxFifoReset; /*!< Reset rx FIFO */
    uint8                   FifoTet;     /*!< Set TX FIFO Empty trigger level,
                                              range: 0,1,2...31 */
    uint8 FifoRt;                        /*!< Set RX FIOFIO available trigger level,
                                              range: 1/2/3/4...32 */
} Uart_FifoConfigType;

/**
 *  @brief UART idle detect Structure type definition
 */
typedef struct
{
    Common_ControlStateType   Cmd;        /*!< Enable/disable idle detect*/
    Uart_IdleDetectLengthType Len;        /*!< IDLE detect length:
                                           -UART_IDLE_DETECT_LENGTH_1
                                           -UART_IDLE_DETECT_LENGTH_2
                                           -UART_IDLE_DETECT_LENGTH_4
                                           -UART_IDLE_DETECT_LENGTH_8
                                           -UART_IDLE_DETECT_LENGTH_16
                                           -UART_IDLE_DETECT_LENGTH_32
                                           -UART_IDLE_DETECT_LENGTH_64
                                           -UART_IDLE_DETECT_LENGTH_128 */
    Common_ControlStateType TriggerDmaEn; /*!< Idle detect will/will not trigger DMA*/
} Uart_IdleDetectConfigType;

/**
 *  @brief UART LIN Configuration Structure type definition
 */
typedef struct
{
    uint32                  BaudRate;      /*!< baud rate */
    uint32                  OscFreq;       /*!< the frequency of the OSC clock source */
    Uart_LinModeType        Mode;          /*!< LIN mode */
    Common_ControlStateType AutoSyncEn;    /*!< Auto sync enable flag, if is set to
                                                ENABLE, it will detect the baudrate
                                                through the sync part of header and set
                                                the baudrate automatically */
    Common_ControlStateType IdFilterEn;    /*!< Whether enable ID filter when it receives
                                                header  */
    Common_ControlStateType BitErrorEn;    /*!< Whether enable bit error detection */
    Common_ControlStateType AutoSyncChkEn; /*!< Baud rate autosync check, it only works when
                                                  baud rate autosync is enable.*/
    uint32 HighLimitBaudRate;              /*!< High limit of baud rate for baud rate autosync
                                                check. The integer divisor calculated by it will
                                                be written into DLR_LMT_H, and the fraction
                                                divisor will written into FD_LMT_H.*/
    uint32 LowLimitBaudRate;               /*!< Low limit of baud rate for baud rate autosync
                                                check. The integer divisor calculated by it will
                                                be written into DLR_LMT_L, and the fraction
                                                divisor will written into FD_LMT_L.*/
} Uart_LinConfigType;

/**
 *  @brief UART CAN Configuration Structure type definition
 */
typedef struct
{
    uint32 BaudRate; /*!< baud rate */
    uint32 OscFreq;  /*!< the frequency of the OSC clock source */

    Common_ControlStateType BitErrorEn;     /*!< Whether enable bit error detection */
    Uart_ParityType         Parity;         /*!< Parity Type */
    Uart_CanDataBitsType    DataBits;       /*!< Data bits type */
    Uart_StopBitsType       StopBits;       /*!< Stop bits type */
    uint8                   TimeOutCounter; /*!< if the data frame still does not received after the
                                                 counter decrease to 0, timeout will be asserted */
} Uart_CanConfigType;

/**
 *  @brief UART CAN header Structure type definition
 */
typedef struct
{
    Common_ControlStateType BitBreakEn; /*!< Enable/Disable the frame break*/
    uint32                  BreakLen;   /*!< break field length */
    Common_ControlStateType SyncEn;     /*!< Enable/Disable sync field for CAN header */
    Common_ControlStateType CrcEn;      /*!< Enable/Disable crc for data operation */
    uint32                  Len;        /*!< tx frame data length */
    uint8                   Data[UART_CAN_DATA_LEN_MAX]; /*!< the header data */
    uint32                  CrcStart; /*!< CRC calculation start byte, 0,1,2...31 */
    uint32                  CrcEnd;   /*!< CRC calculation end byte, 0,1,2...31 */
} Uart_CanTxFrameType;

/**
 *  @brief UART CAN RX process Structure type definition
 */
typedef struct
{
    uint32                  Len;      /*!< data length, include CRC and RSP */
    Common_ControlStateType CrcEn;    /*!< Enable/Disable crc for data operation */
    uint32                  CrcStart; /*!< CRC calculation start byte, 0,1,2...31 */
    uint32                  CrcEnd;   /*!< CRC calculation end byte, 0,1,2...31 */
    uint8                   Data[UART_CAN_DATA_LEN_MAX]; /*!< the header data */
} Uart_CanRxConfigType;

/**
 * @brief UART CAN CRC config structure type definition
 */
typedef struct
{
    uint32 CrcPoly; /*!< CRC POLY */
    uint32 CrcSeed; /*!< CRC SEED */
    uint32 RefIn;   /*!< transpose the input byte */
    uint32 RefOut;  /*!< transpose the output byte, when TX, this
                           mean the transmit crc byte is transposed;
                           when in RX, this means the check will use
                           the transposed byte to compare with the
                           input CRC byte */
} Uart_CanCrcConfigType;

/**
 *  @brief UART LIN header Structure type definition
 */
typedef struct
{
    uint32 Pid;      /*!< 8-bit PID.
                          The default mode is that PID will be calculated
                          by hardware (PID_OVRD_EN = 0),  user only needs
                          to provide the 6-bit ID, PID will be
                          calculated by hardware and the bit7 and bit 8 of
                          this parameter will be ignored and overwritten by
                          hardware.
                          If PID is calculated by software
                          (PID_OVRD_EN = 1), user need to provide
                           8-bit PID  */
    uint32 BreakLen; /*!< break field length */
    uint32 DeleLen;  /*!< delemiter length */
} Uart_LinHeaderType;

/**
 *  @brief UART LIN header Structure type definition
 */
typedef struct
{
    Uart_LinCheckSumType CheckType;                   /*!< checksum type */
    uint32               Len;                         /*!< response length exclude checksum */
    uint8                Data[UART_LIN_DATA_LEN_MAX]; /*!< the response payload exclude checksum*/
    uint32               TimeoutCnt; /*!< The timeout counter for read back for one byte.
                                          After sending a response byte, if no data is read
                                          back after reading TimeoutCnt times, the process of
                                          sending a response will be considered to be time out.
              
                                          The TimeoutCnt required to send a byte is about:
                                          CoreClockFrequency / (2 * BaudRate). User need to use
                                          a suitable value based on your own environment to
                                          ensure the successful transmission of one byte.*/
} Uart_LinResponseType;

/**
 *  @brief UART LIN wakeup type definition
 */
typedef struct
{
    uint16                  WakeupFreq;       /*!< wakeup frequency */
    uint16                  WakeupDetThrLow;  /*!< wakeup detection low threhold */
    uint16                  WakeupDetThrHigh; /*!< wakeup detection high threhold  */
    Uart_LinWakeupTOActType ActCmd;           /*!< the action when lin wakeup timeout */
} Uart_LinDetWakeupCfgType;

/**
 * @brief UART interrupt handler array
 */
typedef void(HandlerFuncPtr)(Uart_IdType Uart_Id);

/** @} end of group Uart_Public_TypeDefinition */

/** @defgroup Uart_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Uart_Global_VariableDeclaration */

/** @defgroup Uart_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Initializes the UART
 *
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Config:  Pointer to a UART configuration structure
 *
 * @return     none
 *
 *
 */
void Uart_Init(const Uart_IdType Uart_Id, const Uart_ConfigType *const Config);

/**
 * @brief      Get over sample rate function
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[out] OverSmpRate: The over sample rate.
 * @return     Common_ResultStatusType:
 *                    COMMON_SUCC: over sample rate is valid.
 *                    COMMON_ERR: over sample rate is invalid.
 */
Common_ResultStatusType Uart_GetOverSmpRate(const Uart_IdType           Uart_Id,
                                            Uart_OverSmpRateType *const OverSmpRate);

/**
 * @brief      UART/UART_LIN/UART_CAN enable/disable function
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cmd: Enable/Disable UART/UART_LIN/UART_CAN function.
 * @return none
 *
 */
void Uart_Enable(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd);

/**
 * @brief      Set UART rts enable
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  NewState: Enable/Disable function state
 *
 * @return     none
 *
 */
void Uart_EnableRts(const Uart_IdType Uart_Id, const Common_ControlStateType NewState);

/**
 * @brief      Reset uart receive fifo
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return     none
 */
void Uart_ResetRxFifo(const Uart_IdType Uart_Id);

/**
 * @brief      Reset uart transmit fifo
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return     none
 */
void Uart_ResetTxFifo(const Uart_IdType Uart_Id);

/**
 * @brief      Config idle detect
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @param[in]  Config: config idle detect
 *
 * @return     none
 *
 */
void Uart_ConfigIdleDetect(const Uart_IdType                      Uart_Id,
                           const Uart_IdleDetectConfigType *const Config);

/**
 * @brief      Config UART sample point, default is 8
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @param[in]  DelVal: config UART sample point
 *
 * @note       Default sample ratio is 16, sample delay set to 8 means sample
 *             at the center of data. No special requirements. You are advised to
 *             retain the default value
 *
 * @return     none
 *
 */
void Uart_SetSampleDelay(const Uart_IdType Uart_Id, const uint8 DelVal);

/**
 * @brief      Config Lin readback sample point, default is 8
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @param[in]  DelVal: config Lin sample point
 *
 * @note       Default sample ratio is 16, sample delay set to 8 means sample
 *             at the center of data. No special requirements. You are advised to
 *             retain the default value
 *
 * @return     none
 *
 */
void Uart_LinSetSampleDelay(const Uart_IdType Uart_Id, const uint8 DelVal);

/**
 * @brief      Send break function, user can choose the length of break
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Len:     the length of break
 *
 * @return
 *             - SUCC : break is sent
 *             - ERR : break length is invalid
 *
 */
Common_ResultStatusType Uart_SendBreak(const Uart_IdType Uart_Id, const uint8 Len);

/**
 * @brief      Send break function. When this function called, UART will send break continuously
 *             until Uart_StopSendBreak called.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     None
 *
 */
void Uart_SendBreakWithoutLen(const Uart_IdType Uart_Id);

/**
 * @brief      Stop send break. This function shall be called after Uart_SendBreakWithoutLen to stop
 *             send break.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     None
 *
 */
void Uart_StopSendBreak(const Uart_IdType Uart_Id);

/**
 * @brief      Get the status of CTS(clear to send).
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     Common_FlagStatusType:
 *             -COMMON_SET: CTS is set.
 *             -COMMON_RESET: CTS is reset.
 *
 */
Common_FlagStatusType Uart_GetCtsStatus(const Uart_IdType Uart_Id);

/**
 * @brief      Get the detected break length.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The detected break length.
 *
 */
uint8 Uart_GetDetBreakLength(const Uart_IdType Uart_Id);

/**
 * @brief      Enable UART loopback mode
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  newState: Enable/Disable function state
 *
 * @return     none
 *
 */
void Uart_EnableLoopBackMode(const Uart_IdType Uart_Id, const Common_ControlStateType NewState);

/**
 * @brief     Wait for UART busy bit clear
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Cycle: wait time need user calculation
 *
 * @return ResultStatusType
 *                       - SUCC: busy bit is cleared
 *                       - ERR: UART is still busy
 *
 */
Common_ResultStatusType Uart_WaitBusyClear(const Uart_IdType Uart_Id, const uint32 Cycle);

/**
 * @brief      Set DMA transfer enable/disable when character timeout in fifo
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Cmd: ENABLE/DISABLE
 * @return     none
 */
void Uart_EnableDmaTrigger(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd);

/**
 * @brief      Receive one byte data from the UART RX FIFO
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     The received data
 *
 */
uint8 Uart_ReceiveByte(const Uart_IdType Uart_Id);

/**
 * @brief      Read received bytes from the RX FIFO
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  length:  the number of bytes to be read. When call this function,
 *                      the user needs to make sure that the "length" is not
 *                      greater than the number of bytes that is available in
 *                      RX FIFO
 * @param[out]  data:  points to the memory where the data to be stored.
 *
 * @return     none
 *
 * @note      Users need to guarantee that all data is valid(UART_LSR.DR is SET) when read
 *            from RX FIFO.
 *
 */
void Uart_ReceiveBytes(const Uart_IdType Uart_Id, const uint32 Length, uint8 Data[]);

/**
 * @brief      Empty the RX FIFO. This function reads received data until RX
 *             FIFO is empty
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     None
 *
 * @note       Users need to ensure that only a limited amount of data enter into RX FIFO when this
 *             function is called, otherwise the function will run out of time
 */
void Uart_EmptyRxFifo(const Uart_IdType Uart_Id);

/**
 * @brief      Send one byte data to the UART peripheral
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Data:  The data to be sent
 * @return     none
 */
void Uart_SendByte(const Uart_IdType Uart_Id, const uint8 Data);

/**
 * @brief      Config UART FIFO function
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  FifoConfig:  Pointer to a Uart_FIFOConfigType Structure
 *
 * @return     Common_ResultStatusType
 *             -COMMON_SUCC: Config FIFO successfully.
 *             -COMMON_ERR: Parameter is invalid.
 *
 */
Common_ResultStatusType Uart_ConfigFifo(const Uart_IdType                Uart_Id,
                                        const Uart_FifoConfigType *const FifoConfig);

/**
 * @brief      Get UART (Uart_USR) status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Type: select one type
 *
 * @return     UART status
 *
 */
Common_FlagStatusType Uart_GetStatus(const Uart_IdType Uart_Id, const Uart_StatusType Type);

/**
 * @brief      Get current value of Line Status register
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  LineStatus:
 *                       - Uart_LINESTA_DR
 *                       - Uart_LINESTA_OE
 *                       - Uart_LINESTA_PE
 *                       - Uart_LINESTA_FE
 *                       - Uart_LINESTA_BI
 *                       - Uart_LINESTA_THRE
 *                       - Uart_LINESTA_TEMT
 *                       - Uart_LINESTA_RFE
 *                       - Uart_LINESTA_TRANS_ERR
 *                       - Uart_LINESTA_ADDR_RCVD
 *                       - Uart_LINESTA_ALL
 *
 *
 * @return     The state value of UART Line Status register
 */
Common_FlagStatusType Uart_GetLineStatus(const Uart_IdType         Uart_Id,
                                         const Uart_LineStatusType LineStatus);

/**
 * @brief      Get current LIN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @note       This api is used to get lin interrupt status when the interrupt is masked
 * @return     The state value of LIN interrupt status register
 *
 */
Common_IntStatusType Uart_LinGetIntStatus(const Uart_IdType        Uart_Id,
                                          const Uart_LinIntStaType StaType);

/**
 * @brief      Clear LIN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @note       Uart_LIN_INTSTA_ERR need call Uart_LinClearErrorStatus() to clear
 * @return     none.
 *
 */
void Uart_LinClearIntStatus(const Uart_IdType Uart_Id, const Uart_LinIntStaType StaType);

/**
 * @brief      Control PID error detect
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  CtlType: Enable/Disable PID error detect.
 *
 * @return     none
 *
 */
void Uart_EnablePidErrDet(const Uart_IdType Uart_Id, const Common_ControlStateType CtlType);

/**
 * @brief      Clear line status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  LineStatus:
 *                       - Uart_LINESTA_OE
 *                       - Uart_LINESTA_PE
 *                       - Uart_LINESTA_FE
 *                       - Uart_LINESTA_BI
 *                       - Uart_LINESTA_RFE
 *                       - Uart_LINESTA_TRANS_ERR
 *                       - Uart_LINESTA_ADDR_RCVD
 *                       - Uart_LINESTA_ASYNC
 *                       - Uart_LINESTA_ALL
 *
 * @note       none
 *
 * @return     none
 *
 */
void Uart_ClearLineStatusFlag(const Uart_IdType Uart_Id, const Uart_LineStatusType LineStatus);

/**
 * @brief      Get Lin error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     The state value of LIN error Status register
 *
 */
Common_IntStatusType Uart_LinGetErrorStatus(const Uart_IdType       Uart_Id,
                                            const Uart_LinErrorType ErrType);

/**
 * @brief      Clear Lin error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     none
 *
 */
void Uart_LinClearErrorStatus(const Uart_IdType Uart_Id, const Uart_LinErrorType ErrType);

/**
 * @brief      LIN detect wakeup signal config
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  WupCfg:  Wakeup configuration
 *
 * @return     ERR
 *             SUCC
 *
 */
Common_ResultStatusType Uart_LinDetectWakeupSignal(const Uart_IdType                     Uart_Id,
                                                   const Uart_LinDetWakeupCfgType *const WupCfg);

/**
 * @brief      LIN send wakeup signal function
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  WuFreq:  the frequency of wakeup counter.
 *                      Wakeup counter clock frequency = (serial clock freq)/(16 * WDR)
 * @param[in]  Num: the length of wakeup signal will be calculated as follows
 *                  length = num / wuFreq
 *
 * @return     ERR
 *             SUCC
 *
 */
Common_ResultStatusType Uart_LinSendWakeupSignal(const Uart_IdType Uart_Id, const uint16 WuFreq,
                                                 const uint8 Num);

/*
 * @brief      Config the ID filter values for ID filter 0-15. It will config
 *             the ID filter values for ID filter 0 - (idNum-1) in order. The
 *             value to be configured is stored in the memory that idValues points
 *             to.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  idNum:  the number of IDs to be configured. The range is 1-16.
 * @param[in]  idValues:  a pointer to the ID filter value that will be used to
 *                        config the ID filters. The size of the memory must
 *                        not be smaller than idNum
 * @return
 *            - SUCC
 *            - ERR : parameter error
 *
 */
Common_ResultStatusType Uart_LinConfigIdFilters(const Uart_IdType Uart_Id, const uint8 IdNum,
                                                const uint8 IdValues[]);

/**
 * @brief      Enable/Disable ID filters
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  IdIndex:  the IDs to be enabled/disabled. The bit0-15 correspond to
 *                   ID filter 0-15. Bit 16 corresponds to the vague ID filter.
 *                   If a bit is 1,the corresponding ID filter is enabled;
 *                   otherwise it is disabled.
 * @return    none
 *
 */
void Uart_LinControlIdFilters(const Uart_IdType Uart_Id, const uint32 IdIndex);

/**
 * @brief      Disable the vague ID filter
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return     none
 *
 */
void Uart_LinDisableVagueIdFilter(const Uart_IdType Uart_Id);

/**
 * @brief      Set break detect length.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:     Break detect length
 *                      -UART_LIN_DETECT_BREAK_DATA_LEN_PLUS_1P5
 *                      -UART_LIN_DETECT_BREAK_10P5
 *
 * @return     none
 *
 */
void Uart_SetBreakDetectLength(const Uart_IdType Uart_Id, const Uart_LinBreakDetLenType Len);

/**
 * @brief      Enable and config the ID vague filter
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  IdFilterValue:  the value of ID filter. Its range is 0 - 0x3F.
 * @param[in]  IdFilterMask:  the mask of the vague ID filter. If a bit of
 *                            idFilterMask is 0, this bit in the vague ID filter
 *                            is ignored. Only bit0-5 is valid.
 * @return     none
 *
 */
void Uart_LinEnableVagueIdFilter(const Uart_IdType Uart_Id, const uint8 IdFilterValue,
                                 const uint8 IdFilterMask);

/**
 * @brief      Disable a ID filter
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  IdIndex:  the index of ID filter. It indicates which ID filter
 *                       will be disabled. Its range is 0-15
 * @return
 *            - SUCC
 *            - ERR : parameter error
 *
 */
Common_ResultStatusType Uart_LinDisableIdFilter(const Uart_IdType Uart_Id, const uint8 IdIndex);

/**
 * @brief      Enable a ID filter and config the ID filter value
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  IdIndex:  the index of ID filter. It indicates which ID filter
 *                       will be enabled. Its range is 0-15
 * @param[in]  IdFilterValue:  the value of ID filter.
 * @return
 *            - SUCC
 *            - ERR : parameter error
 *
 */
Common_ResultStatusType Uart_LinEnableIdFilter(const Uart_IdType Uart_Id, const uint8 IdIndex,
                                               const uint8 IdFilterValue);

/**
 * @brief      install call back function for interrupts
 *
 * @param[in]  Uart_Id: Select the UART port,should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID.
 * @param[in]  IntType: select the interrupt
 * @param[in]  CbFun: pointer to callback function
 *
 * @return     none
 */
void Uart_InstallCallBackFunc(const Uart_IdType Uart_Id, const Uart_IntType IntType,
                              Isr_CbFuncType *const CbFun);

/**
 * @brief       Mask/Unmask the UART interrupt
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  IntType:  Specifies the interrupt type
 * @param[in]  IntMask:  Enable/Disable Specified interrupt type
 * @return     none
 * @note       UART_INT_LSI is not suggested to be unmasked in lin slave mode. When
 *             lin slave receives header, the break\sync field\PID will be put
 *             into uart receive buffer register, it will cause OE, BI and FE flags set.
 *             If UART_INT_LSI is unmasked, line status interrupt will be triggered.
 */
void Uart_IntMask(const Uart_IdType Uart_Id, const Uart_IntType IntType,
                  const Common_IntMaskType IntMask);

/**
 * @brief      Get UART FIFO status
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return     status
 */
Common_ControlStateType Uart_GetFifoStatus(const Uart_IdType Uart_Id);

/**
 * @brief      Get receive FIFO level
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     The number of valid data entries in the receive FIFO memory.
 *
 */
uint8 Uart_GetRxFifoLevel(const Uart_IdType Uart_Id);

/**
 * @brief      Get transmit FIFO level
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     The number of valid data entries in the transmit FIFO memory.
 *
 */
uint8 Uart_GetTxFifoLevel(const Uart_IdType Uart_Id);

/**
 * @brief      Set receive 9 bits data mode 0
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID.
 * @return     none
 */
void Uart_9BitsM0Rx(const Uart_IdType Uart_Id);

/**
 * @brief      Program the address of  receive 9 bits data, mode 1
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID.
 * @param[in]  Addr: Set address
 * @return     none
 */
void Uart_9BitsM1SetAddr(const Uart_IdType Uart_Id, const uint8 Addr);

/**
 * @brief      Select 9 bits hardware receive mode 1
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID.
 * @return     none
 */
void Uart_9BitsHWRecvEnable(const Uart_IdType Uart_Id);

/**
 * @brief      Receive address from the UART peripheral.
 *
 * @param[in]  Uart_Id: Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @return     the received address
 *
 * @note       It is necessary to set the expected address data in UART_RAR[RAR].
 *             When UART_LCR_EXT[ADDR_MATCH] is 1, The hardware layer will automatically recognize
 *             the address, after receiving the matched address which is same with RAR, the matched
 *             address data character and following data character will be pushed to UART_RBR.
 */
uint16 Uart_9BitsM1RxAddr(const Uart_IdType Uart_Id);

/**
 * @brief      Receive one byte data from the UART peripheral, mode 1
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return     The received data
 */
uint16 Uart_9BitsM1RxData(const Uart_IdType Uart_Id);

/**
 * @brief      Program the transmit target address, 9bits, mode 0
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Addr:  program the address
 * @return     none
 */
void Uart_9BitsM0SetAddr(const Uart_IdType Uart_Id, const uint8 Addr);

/**
 * @brief      Set send address bit, mode 0
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return     none
 */
void Uart_9BitsM0SendAddr(const Uart_IdType Uart_Id);

/**
 * @brief      Send 9 bits data to the UART peripheral, mode 1
 * @param[in]  Uart_Id:  Select the UART port,should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Data:  The data to be send
 * @return     none
 */
void Uart_9BitsM1TxData(const Uart_IdType Uart_Id, const uint16 Data);

/**
 * @brief      Config UART in LIN mode
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Config:  points to the configuration of LIN mode
 * @return     none
 *
 */
void Uart_LinConfig(const Uart_IdType Uart_Id, const Uart_LinConfigType *const Config);

/**
 * @brief      Set header timeout length.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:      header timeout length
 *
 * @return     none
 *
 * @note       if the baudrate deviation between master and slave is 14%, the HeaderTimeoutCfg is
 *             (47.6-10.5 -10)*1.14+20.5=51.28, where 47.6 is T(header_Nominal), 10.5 is the break
 *             detect T(Bits) and 10 is the PID T(Bits). So the HeaderTimeoutCfg shall be 52.
 */
void Uart_LinSetHeaderTimeoutLen(const Uart_IdType Uart_Id, const uint8 Len);

/**
 * @brief      Set UART over sample rate.
 *
 * @param[in]  Uart_Id:  UART peripheral selected, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  Len:      Uart_OverSmpRateType: UART_OVER_SAMPLE_RATE_4
 *                                             UART_OVER_SAMPLE_RATE_8
 *                                             UART_OVER_SAMPLE_RATE_16
 *
 * @return     none
 *
 * @note       1. The UART baud rate calculate is changed from func_clk/(16*divisor) to
 *             func_clk/(NUM_SMP * divisor). UART_LCR[RX_SMP_DLY]should also be changed with the
 *             NUM_SMP, the recommended value shall be (NUM_SMP / 2).
 *             2. The over sample rate can only be changed in UART mode, and it must remain at 16 in
 *                LIN and UART_CAN mode.
 *
 */
void Uart_SetOverSampleRate(const Uart_IdType Uart_Id, const Uart_OverSmpRateType OverSmpRate);

/**
 * @brief      Enable/Disable LIN software calculate PID parity.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Cmd:
 *                -ENABLE:software calculate pid
 *                -DISABLE:hardware calculate pid,default is hardware calculate.
 *
 * @return     none
 *
 */
void Uart_LinEnableSwCalcPid(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd);

/**
 * @brief      Enable/Disable LIN readback detect bit error function.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Cmd:  ENABLE/DISABLE
 *
 * @return     none
 *
 */
void Uart_LinEnableBitErrorDetect(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd);

/**
 * @brief      Set UART in LIN mode as a LIN master and start to send the header
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Header:  points to the header to be send
 * @return     status
 *             - SUCC : header is sent
 *             - ERR : header is not sent due to UART is busy
 */
Common_ResultStatusType Uart_LinSendHeader(const Uart_IdType               Uart_Id,
                                           const Uart_LinHeaderType *const Header);

/**
 * @brief       This function stops receiving/sending header/response of LIN.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     none
 */
void Uart_LinStopTransmission(const Uart_IdType Uart_Id);

/**
 * @brief       If LIN is sending/receiving header/response
 *                this function returns SET, otherwise, return RESET.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     SET/RESET
 */
Common_FlagStatusType Uart_LinGetTransmissionStatus(const Uart_IdType Uart_Id);

/**
 * @brief      Set LIN as a slave and start to receive a header.
 *             FIFO is disabled before it starts to receive a header
 *
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @return
 *            - SUCC : it starts to receive header
 *            - ERR : it dose not start to receive header due to UART is busy
 */
Common_ResultStatusType Uart_LinStartReceiveHeader(const Uart_IdType Uart_Id);

/**
 * @brief      Read the 6-bit ID(exclude parity bits) of header
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     ID
 */
uint8 Uart_LinGetId(const Uart_IdType Uart_Id);

/**
 * @brief      read the 8-bit PID of header
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     ID
 */
uint32 Uart_LinGetPid(const Uart_IdType Uart_Id);

/**
 * @brief      start to send a response
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Rsp:  Points to response structure to be sent.
 *
 * @return     Uart_LinSendRspResultType
 *                   UART_LIN_SEND_RESPONSE_SUCC: Send response ok
 *                   UART_LIN_SEND_RESPONSE_ERR: Failed to send response
 *                   UART_LIN_SEND_RESPONSE_TO: Send response timeout, the response was not sent
 *                                              within the specified readback times
 *                   UART_LIN_SEND_RESPONSE_BIT_ERR: Bit error occurred while sending the response
 *
 * @note       Response done interrupt will not be triggered when using this function to
 *             send response, this function sends response in UART mode.
 */
Uart_LinSendRspResultType Uart_LinSendResponse(const Uart_IdType                 Uart_Id,
                                               const Uart_LinResponseType *const Rsp);

/**
 * @brief      start to receive a response
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Check:  checksum type.
 * @param[in]  Len:  response length.
 * @return
 *            - SUCC : it starts to receive response
 *            - ERR : it dose not start to receive response due to UART is busy
 */
Common_ResultStatusType Uart_LinStartReceiveResponse(const Uart_IdType          Uart_Id,
                                                     const Uart_LinCheckSumType Check,
                                                     const uint32               Len);

/**
 * @brief       Add LIN response timeout function
 *              The normal response timeout= (response length(byte) + checksum(1 byte)) * 1.4
 *      If the api is called, timeout = (response length(byte) + checksum(1 byte)) * 1.4 + len(bits)
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID
 * @param[in]  Len: several bits time added to delay LIN response timeout
 *
 * @return     none
 */
void Uart_LinAddResponseTimeout(const Uart_IdType Uart_Id, const uint32 Len);

/**
 * @brief      read a response. if a reponse is received, this function can be
 *             called to get the data of response. This function is called
 *             after Uart_LinStartReceiveResponse() and Uart_INTSTA_RSP_DONE
 *             status is set.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Len:  response length to be read.
 * @param[in]  Data:  points to the memory where the response data to be stored.
 *                    the memory size must not be smaller than len
 * @return     none
 */
void Uart_LinReadResponse(const Uart_IdType Uart_Id, const uint32 Len, uint8 Data[]);

/**
 * @brief      Config Can readback sample point, default is 8
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  DelVal: config CAN sample point
 *
 * @note       Default sample ratio is 16, sample delay set to 8 means sample
 *             at the center of data. No special requirements. You are advised to
 *             retain the default value
 *
 * @return     none
 *
 */
void Uart_CanSetSampleDelay(const Uart_IdType Uart_Id, const uint8 DelVal);

/**
 * @brief      Config UART in CAN mode
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 *
 * @param[in]  Config:  points to the configuration of CAN mode
 *
 * @return     none
 *
 */
void Uart_CanConfig(const Uart_IdType Uart_Id, const Uart_CanConfigType *const Config);

/**
 * @brief      Enable/Disable CAN readback detect bit error function.
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Cmd:  ENABLE/DISABLE
 *
 * @return     none
 *
 */
void Uart_CanEnableBitErrorDetect(const Uart_IdType Uart_Id, const Common_ControlStateType Cmd);

/**
 * @brief       This function stops receiving/sending header/response of CAN.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     none
 */
void Uart_CanStopTransmission(const Uart_IdType Uart_Id);

/**
 * @brief      UART CAN start to send header
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  TxFrame: Points to a frame to be sent.
 * @return
 *               -SUCC: header is sent
 *               -ERR: response is not sent
 */
Common_ResultStatusType Uart_CanSendFrame(const Uart_IdType                Uart_Id,
                                          const Uart_CanTxFrameType *const TxFrame);

/**
 * @brief      Config UART_CAN receive data operation.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  RxFrame: Points to a frame to be sent.
 * @return     None
 */
void Uart_CanConfigRx(const Uart_IdType Uart_Id, const Uart_CanRxConfigType *const RxFrame);

/**
 * @brief        Config the CAN CRC calculation.
 * @param[in]    Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]    Config:  Points to the CRC config structure.
 *
 * @return       none
 */
void Uart_CanCrcConfig(const Uart_IdType Uart_Id, const Uart_CanCrcConfigType *const Config);

/**
 * @brief      Set the timer counter.
 *
 * @param[in]  Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 * @param[in]  Len:  the counter length.
 *
 * @return     none
 */
void Uart_CanTimeoutCounter(const Uart_IdType Uart_Id, const uint32 Len);

/**
 * @brief      Get current UART_CAN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @return     The status of specific interrupt.
 *
 */
Common_IntStatusType Uart_CanGetIntStatus(const Uart_IdType        Uart_Id,
                                          const Uart_CanIntStaType StaType);

/**
 * @brief       If CAN is sending/receiving header/response/wakeup signal
 *                this function returns SET, otherwise, return RESET.
 *
 * @param[in]   Uart_Id:  Select the UART port.It should be  UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID.
 *
 * @return     SET/RESET
 */
Common_FlagStatusType Uart_CanGetTransmissionStatus(const Uart_IdType Uart_Id);

/**
 * @brief      UART CAN read data.
 * @param[in]  Uart_Id:  Select the UART port.It should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID
 * @param[in]  Len:  response length to be read.
 * @param[in]  Data:  points to the memory where the response data to be stored.
 *                    the memory size must not be smaller than len
 * @return     none
 */
void Uart_CanRead(const Uart_IdType Uart_Id, const uint32 Len, uint8 Data[]);

/**
 * @brief      Clear CAN interrupt Status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                     UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  StaType: select one interrupt status
 *
 * @note       Uart_CAN_ERR need call Uart_CanClearErrorStatus() to clear.
 * @return     none
 *
 */
void Uart_CanClearIntStatus(const Uart_IdType Uart_Id, const Uart_CanIntStaType StaType);

/**
 * @brief      Clear Can error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     none
 *
 */
void Uart_CanClearErrorStatus(const Uart_IdType Uart_Id, const Uart_CanErrorType ErrType);

/**
 * @brief      Get Can error status
 *
 * @param[in]  Uart_Id:  Select the UART port, should be UART0_ID, UART1_ID,
 *                      UART2_ID, UART3_ID, UART4_ID, UART5_ID.
 * @param[in]  ErrType: Specifies the error status type
 *
 * @return     The state value of CAN error Status register
 *
 */
Common_IntStatusType Uart_CanGetErrorStatus(const Uart_IdType       Uart_Id,
                                            const Uart_CanErrorType ErrType);

/** @} end of group Uart_Public_FunctionDeclaration */

/** @} end of group UART */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* UART_DRV_H */
