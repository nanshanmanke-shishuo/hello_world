/**************************************************************************************************/
/**
 * @file      : Can_Drv.h
 * @brief     : CAN module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : For CAN 0-1, 128 message buffers are available.
 *              For CAN 2-7, 64 message buffers are available.
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef CAN_DRV_H
#define CAN_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CAN
 *  @{
 */

/** @defgroup Can_Public_MacroDefinition
 *  @{
 */

#define CAN_ABORT_EN (1U)

#define CAN_DATA_LEN_64_BYTES  (64U)
#define CAN_PAYLOAD_FILTER_NUM (8U)

/** @} end of group Can_Public_MacroDefinition */

/** @defgroup Can_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief CAN ID type definition
 */
typedef enum
{
    CAN_ID_0 = 0U, /*!< CAN0 */
    CAN_ID_1 = 1U, /*!< CAN1 */
    
#if (CAN_INSTANCE_NUM >= 6U)
    CAN_ID_2 = 2U, /*!< CAN2 */
    CAN_ID_3 = 3U, /*!< CAN3 */
    CAN_ID_4 = 4U, /*!< CAN4 */
    CAN_ID_5 = 5U, /*!< CAN5 */
#endif

#if (8U == CAN_INSTANCE_NUM)
    CAN_ID_6 = 6U, /*!< CAN6 */
    CAN_ID_7 = 7U  /*!< CAN7 */
#endif
} Can_IdType;

/**
 *  @brief RxFIFO transfer type definition
 */
typedef enum
{
    CAN_RXFIFO_INTERRUPTS = 0U, /*!< Use interrupts for RxFIFO. */
    CAN_RXFIFO_DMA              /*!< Use DMA for RxFIFO. */
} Can_RxFifoTransferType;

/**
 *  @brief CAN Message ID type definition
 */
typedef enum
{
    CAN_MSG_ID_STD = 0U, /*!< Standard ID*/
    CAN_MSG_ID_EXT       /*!< Extended ID*/
} Can_MsgIdType;

/**
 *  @brief CAN Rx mask type definition
 */
typedef enum
{
    CAN_RX_MASK_GLOBAL = 0U, /*!< Rx global mask*/
    CAN_RX_MASK_INDIVIDUAL   /*!< Rx individual mask*/
} Can_RxMaskType;

/**
 *  @brief ID filter formats for Rx FIFO type definition
 */
typedef enum
{
    CAN_RX_FIFO_ID_FORMAT_A = 0U, /*!< One full ID (standard and extended)*/
    CAN_RX_FIFO_ID_FORMAT_B,      /*!< Two full standard IDs or two partial 14-bit  extended IDs*/
    CAN_RX_FIFO_ID_FORMAT_C,      /*!< Four partial 8-bit Standard,extended IDs */
    CAN_RX_FIFO_ID_FORMAT_D       /*!< All frames rejected.*/
} Can_RxFifoIdFormatType;

/**
 *  @brief CAN operation mode type definition
 */
typedef enum
{
    CAN_MODE_NORMAL = 0U, /*!< Normal mode or user mode */
    CAN_MODE_LISTEN_ONLY, /*!< Listen-only mode */
    CAN_MODE_LOOPBACK,    /*!< Loop-back mode */
    CAN_MODE_FREEZE,      /*!< Freeze mode */
    CAN_MODE_DISABLE      /*!< Module disable mode */
} Can_ModeType;

/**
 *  @brief CAN Rx FIFO ID filters number type definition
 */
typedef enum
{
    CAN_RX_FIFO_ID_FILTERS_8 = 0x0U,   /*!<   8 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_16 = 0x1U,  /*!<  16 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_24 = 0x2U,  /*!<  24 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_32 = 0x3U,  /*!<  32 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_40 = 0x4U,  /*!<  40 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_48 = 0x5U,  /*!<  48 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_56 = 0x6U,  /*!<  56 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_64 = 0x7U,  /*!<  64 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_72 = 0x8U,  /*!<  72 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_80 = 0x9U,  /*!<  80 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_88 = 0xAU,  /*!<  88 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_96 = 0xBU,  /*!<  96 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_104 = 0xCU, /*!< 104 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_112 = 0xDU, /*!< 112 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_120 = 0xEU, /*!< 120 Rx FIFO Filters */
    CAN_RX_FIFO_ID_FILTERS_128 = 0xFU  /*!< 128 Rx FIFO Filters */
} Can_RxFifoIdFilterNumType;

/**
 *  @brief CAN FD payload size definition
 */
typedef enum
{
    CAN_PAYLOAD_SIZE_8 = 0U, /*!< CAN FD message buffer payload size in bytes*/
    CAN_PAYLOAD_SIZE_16,     /*!< CAN FD message buffer payload size in bytes*/
    CAN_PAYLOAD_SIZE_32,     /*!< CAN FD message buffer payload size in bytes*/
    CAN_PAYLOAD_SIZE_64      /*!< CAN FD message buffer payload size in bytes*/
} Can_FdPayloadSizeType;

/**
 *  @brief CAN tx priority type definition
 */
typedef enum
{
    CAN_TX_PRI_HIGH_PRI_FIRST = 0U, /*!< highest-priority mailbox first, the priority is decided by
                                        the CAN frame. The lower value has an higher priority  */
    CAN_TX_PRI_LOW_NUM_MB_FIRST,    /*!< lowest-number mailbox first */
    CAN_TX_PRI_LOCAL_PRI_EN         /*!< local priority is enabled. The priority is decided by the
                                        local priority field which is not part of CAN frame*/
} Can_TxPriModeType;

/**
 *  @brief CAN MB code type definition
 */
typedef enum
{
    CAN_MB_RX_INACTIVE = 0x0U,    /*!< MB is not active.*/
    CAN_MB_RX_FULL = 0x2U,        /*!< MB is full.*/
    CAN_MB_RX_EMPTY = 0x4U,       /*!< MB is active and empty.*/
    CAN_MB_RX_OVERRUN = 0x6U,     /*!< MB is overwritten into a full buffer.*/
    CAN_MB_RX_RANSWER = 0xAU,     /*!< A frame was configured to recognize a Remote Request Frame
                                      and transmit a Response Frame in return.*/
    CAN_MB_TX_INACTIVE = 0x8U,    /*!< MB is not active.*/
    CAN_MB_TX_ABORT = 0x9U,       /*!< MB is aborted.*/
    CAN_MB_TX_DATA_REMOTE = 0xCU, /*!< MB is a TX Data Frame(MB RTR = 0). or a
                                       remote request frame (MB RTR = 1)*/
    CAN_MB_TX_TANSWER = 0xEU      /*!< MB is a Tx Response frame from an
                                       incoming Remote Request frame. */
} Can_MbCodeType;

/**
 *  @brief CAN interrupt type definition
 */
typedef enum
{
    CAN_INT_BUS_OFF = 0U,            /*!< CAN interrupt: bus off */
    CAN_INT_ERR = 1U,                /*!< CAN interrupt: error */
    CAN_INT_TXW = 2U,                /*!< CAN interrupt: TX warning */
    CAN_INT_RXW = 3U,                /*!< CAN interrupt: RX warning */
    CAN_INT_BUS_OFF_DONE = 4U,       /*!< CAN interrupt: bus off done*/
    CAN_INT_ERR_FAST = 5U,           /*!< CAN interrupt: error detected in Data
                                           Phase of CAN FD frames with BRS bit set*/
    CAN_INT_SELF_WAKEUP = 6U,        /*!< CAN interrupt: self wake up */
    CAN_INT_RXFIFO_FRAME = 7U,       /*!< CAN interrupt: RX FIFO frame available */
    CAN_INT_RXFIFO_WARNING = 8U,     /*!< CAN interrupt: RX FIFO warning */
    CAN_INT_RXFIFO_OVERFLOW = 9U,    /*!< CAN interrupt: RX FIFO overflow */
    CAN_INT_HOST_MEM_ERR = 10U,      /*!< CAN interrupt: non-correctable errors
                                           detected in memory reads issued by the CPU */
    CAN_INT_CAN_MEM_ERR = 11U,       /*!< CAN interrupt: non-correctable errors
                                          detected in memory reads issued by CAN */
    CAN_INT_COR_MEM_ERR = 12U,       /*!< CAN interrupt: correctable errors
                                          detected in memory reads  */
    CAN_INT_PN_WAKEUP_MATCH = 13U,   /*!< CAN interrupt: wakeup by match */
    CAN_INT_PN_WAKEUP_TIMEOUT = 14U, /*!< CAN interrupt: wakeup by timeout */
    CAN_INT_ERXFIFO_UNDERFLOW = 15U, /*!< CAN interrupt: Enhanced RX FIFO underflow */
    CAN_INT_ERXFIFO_OVERFLOW = 16U,  /*!< CAN interrupt: Enhanced RX FIFO overflow */
    CAN_INT_ERXFIFO_WATERMARK = 17U, /*!< CAN interrupt: Enhanced RX FIFO watermark indication */
    CAN_INT_ERXFIFO_DATA_AVAILABLE = 18U, /*!< CAN interrupt: Enhanced RX FIFO data available */
    CAN_INT_MB = 19U,                     /*!< CAN interrupt: MB transmission/reception
                                              completed or RX FIFO related interrupt */
    CAN_INT_ALL = 20U                     /*!< CAN all interrupts */
} Can_IntType;

/**
 *  @brief CAN message buffer interrupt type definition
 */
typedef enum
{
    CAN_MB_INT_0 = 0U, /*!< CAN 0-7 interrupt: MB0 transmission/reception completed */
    CAN_MB_INT_1,      /*!< CAN 0-7 interrupt: MB1 transmission/reception completed */
    CAN_MB_INT_2TO3,   /*!< CAN 0-7 interrupt: MB2-MB3 transmission/reception completed */
    CAN_MB_INT_4TO7,   /*!< CAN 0-7 interrupt: MB4-MB7 transmission/reception completed */
    CAN_MB_INT_8TO15,  /*!< CAN 0-7 interrupt: MB8-MB15 transmission/reception completed */
    CAN_MB_INT_16TO31, /*!< CAN 0-7 interrupt: MB16-MB31 transmission/reception completed */
    CAN_MB_INT_32TO47, /*!< CAN 0-7 interrupt: MB32-MB47 transmission/reception completed */
    CAN_MB_INT_48TO63, /*!< CAN 0-7 interrupt: MB48-MB63 transmission/reception completed */
    CAN_MB_INT_64TO95, /*!< CAN 0-1 interrupt: MB64-MB95 transmission/reception completed */
    CAN_MB_INT_96TO127 /*!< CAN 0-1 interrupt: MB96-MB127 transmission/reception completed */
} Can_MbIntType;

/**
 * @brief CAN Pretended Networking matching schemes
 */
typedef enum
{
    CAN_PN_MATCH_EXACT = 0U, /*!< Match an exact target value. */
    CAN_PN_MATCH_GEQ,        /*!< Match greater than or equal to a specified target value. */
    CAN_PN_MATCH_LEQ,        /*!< Match less than or equal to a specified target value. */
    CAN_PN_MATCH_RANGE       /*!< Match inside a range, greater than or equal
                                to a specified lower limit and smaller than or
                                  equal to a specified upper limit. */
} Can_PnFilterMatchType;

/**
 * @brief CAN Pretended Networking filtering combinations
 */
typedef enum
{
    CAN_FILTER_ID = 0U,          /*!< Message ID filtering only */
    CAN_FILTER_ID_PAYLOAD,       /*!< Message ID and payload filtering */
    CAN_FILTER_ID_NTIMES,        /*!< Message ID filtering occurring a specified number of times */
    CAN_FILTER_ID_PAYLOAD_NTIMES /*!< Message ID and payload filtering occurring a specified number
                                   of times */
} Can_PnFilterCombinationType;

/**
 *  @brief CAN error status type definition
 */
typedef enum
{
    CAN_STATUS_RXWRN = 8U,           /*!< CAN status: Rx Error Warning */
    CAN_STATUS_TXWRN = 9U,           /*!< CAN status: Tx Error Warning */
    CAN_STATUS_STUFF_ERR = 10U,      /*!< CAN status: stuff error */
    CAN_STATUS_FORM_ERR = 11U,       /*!< CAN status: form error */
    CAN_STATUS_CRC_ERR = 12U,        /*!< CAN status: CRC error */
    CAN_STATUS_ACK_ERR = 13U,        /*!< CAN status: ACK error */
    CAN_STATUS_BIT0_ERR = 14U,       /*!< CAN status: bit0 error */
    CAN_STATUS_BIT1_ERR = 15U,       /*!< CAN status: bit1 error */
    CAN_STATUS_ERROVR = 21U,         /*!< CAN status: error overrun */
    CAN_STATUS_STUFF_ERR_FAST = 26U, /*!< CAN status: stuff error in FD frame with the BRS bit set*/
    CAN_STATUS_FORM_ERR_FAST = 27U,  /*!< CAN status: form error in FD frame with the BRS bit set */
    CAN_STATUS_CRC_ERR_FAST = 28U,   /*!< CAN status: CRC error in FD frame with the BRS bit set */
    CAN_STATUS_BIT0_ERR_FAST = 30U,  /*!< CAN status: bit0 error in FD frame with the BRS bit set*/
    CAN_STATUS_BIT1_ERR_FAST = 31U,  /*!< CAN status: bit1 error in FD frame with the BRS bit set*/
    CAN_STATUS_ALL = 32U             /*!< CAN all status */
} Can_StatusType;

/**
 *  @brief CAN State type definition
 */
typedef enum
{
    CAN_STATE_NOT_SYNC = 0U, /*!< it is not synchronized to CAN bus*/
    CAN_STATE_IDLE,          /*!< CAN bus is in idle state */
    CAN_STATE_TX,            /*!< CAN is transmitting */
    CAN_STATE_RX,            /*!< CAN is receiving */
    CAN_STATE_INVALID        /*!< this is not a valid state */
} Can_StateType;

/**
 *  @brief CAN Fault Confinement State definition
 */
typedef enum
{
    CAN_FAULT_CONF_STATE_ERROR_ACTIVE = 0U, /*!< CAN Fault Confinement State: error active*/
    CAN_FAULT_CONF_STATE_ERROR_PASSIVE,     /*!< CAN Fault Confinement State: error passive */
    CAN_FAULT_CONF_STATE_BUS_OFF            /*!< CAN Fault Confinement State: bus off */

} Can_FaultConfStateType;

/**
 *  @brief CAN bus off recovery scheme type definition
 */
typedef enum
{
    CAN_BUS_OFF_RECOV_AUTO = 0U,  /*!< automatic recovering from Bus Off state occurs according to
                                       the CAN Specification */
    CAN_BUS_OFF_RECOV_MANUAL = 1U /*!< recover from bus off manually */
} Can_BusOffRecoveryType;

/**
 * @brief CAN Enhanced Rx Fifo Filter Type
 */
typedef enum
{
    CAN_ENHANCED_RXFIFO_FILTER_ONE = 0U,
    CAN_ENHANCED_RXFIFO_FILTER_RANGE,
    CAN_ENHANCED_RXFIFO_FILTER_TWO
} Can_EnhancedRxFifoFilterType;

/**
 *  @brief CAN bit timing configuration structures
 */
typedef struct
{
    uint32 PropSeg;    /*!< Propagation segment*/
    uint32 PhaseSeg1;  /*!< Phase segment 1*/
    uint32 PhaseSeg2;  /*!< Phase segment 2*/
    uint32 PreDivider; /*!< Clock prescaler division factor*/
    uint32 RJumpwidth; /*!< Resync jump width*/
} Can_BitTimingType;

/**
 *  @brief CAN RX FIFO ID filter table element structure
 */
typedef struct
{
    Common_FlagStatusType IsRemoteFrame;   /*!< Remote frame*/
    Common_FlagStatusType IsExtendedFrame; /*!< Extended frame*/
    uint32                Id;              /*!< Rx FIFO ID filter element*/
} Can_IdFilterType;

/**
 *  @brief CAN RX FIFO ID filter table element structure
 */
typedef struct
{
    Common_FlagStatusType        IsExtendedFrame; /*!< Extended frame*/
    Can_EnhancedRxFifoFilterType FilterType;      /*!< Filter type */
    Common_FlagStatusType        Rtr1;            /*!< Remote frame mask */
    Common_FlagStatusType        Rtr2;            /*!< Remote frame filter */
    uint32                       Id1;             /*!< Enhanced Rx FIFO ID filter element 1 */
    uint32                       Id2;             /*!< Enhanced Rx FIFO ID filter element 2 */
} Can_EnhancedIdFilterType;

/**
 *  @brief CAN Enhanced RX FIFO configuration structure
 */
typedef struct
{
    uint32                  StdFilterNum; /*!< Standard frame filter number */
    uint32                  ExtFilterNum; /*!< Extended frame filter number */
    uint32                  Watermark;    /*!< the Enhanced RX FIFO watermark */
    Common_ControlStateType DmaEn;        /*!< Enable or disable Enhanced RX FIFO DMA transfer */
    uint32 DmaWordNum; /*!< The number of words to be transferred by DMA for each data element,
                            only valid when DMA is enabled */
} Can_EnhancedRxFifoConfigType;

/**
 *  @brief CAN massage info structure
 */
typedef struct
{
    Can_MsgIdType           IdType;     /*!< Type of message ID (standard or extended)*/
    uint8                   DataLen;    /*!< Length of Data in Bytes*/
    Common_FlagStatusType   RemoteFlag; /*!< Specifies if the frame is standard or remote */
    Common_ControlStateType FdEn;       /*!< Enable or disable FD*/
    uint8                   FdPadding;  /*!< Set a value for padding. It will be used when the data
                                             length code (DLC) specifies a bigger data size than
                                             data_length to fill the MB */
    Common_ControlStateType BrsEn;      /*!< Enable bit rate switch inside a CAN FD format frame*/
} Can_MessageInfoType;

/**
 * @brief CAN message buffer structure
 */
typedef struct
{
    uint32 Cs;                          /*!< Control and Status. For more detailed descriptions,
                                           please refer to CAN_MBn_CS register table in RM.
                                           bit31(EDL): 0 - CAN Frame; 1 - CANFD Frame;
                                           bit30(BRS): Bit Rate Switch
                                           bit29(ESI): 0 - Error active; 1 - Error passive;
                                           bit27-24(CODE): Message Buffer Code
                                           bit22(SRR): Substitute Remote Request
                                           bit21(IDE): 0 - Standard Frame; 1- Extended Frame;
                                           bit20(RTR): 0 - Data Frame; 1 - Remote Request Frame;
                                           bit19-16(DLC): Data Length Code. This is raw DLC field
                                                          in CAN/CANFD frame and actual length of data
                                                          in bytes is stored in Can_MsgBufType.DataLen
                                           bit15-0(TIME_STAMP): Free-Running Counter Time Stamp */
    uint32 MsgId;                       /*!< Message ID*/
    uint8  Data[CAN_DATA_LEN_64_BYTES]; /*!< Data bytes of the CAN message*/
    uint8  DataLen;                     /*!< Length of data in bytes */
} Can_MsgBufType;

/**
 * @brief CAN configuration
 */
typedef struct
{
    uint32                    MbMaxNum;          /*!< The maximum number of Message Buffers */
    Common_ControlStateType   RxFifoEn;          /*!< select if use Legacy RX FIFO */
    Can_RxFifoIdFilterNumType RxFifoIdFilterNum; /*!< The number of RX FIFO ID filters needed.
                                                  It is only valid when legacy RXFIFO is enabled */
    Can_RxFifoTransferType TransferType;         /*!< Specifies if the Rx FIFO uses interrupts or
                                             DMA. It is only valid when legacy RXFIFO is enabled */
    Can_ModeType      Mode;                      /*!< CAN operation modes */
    Can_BitTimingType BitTiming;                 /*!< The bitrate used for standard frames or for
                                                   the arbitration phase of FD frames. */
    Common_ControlStateType FdEn;      /*!< Enable/Disable the Flexible Data Rate feature. */
    Can_FdPayloadSizeType   Payload0;  /*!< The payload size of the mailboxes specified in bytes.It
                                         is only valid when Flexible data rate feature is enabled*/
    Can_FdPayloadSizeType Payload1;    /*!< The payload size of the mailboxes specified in bytes.It
                                         is only valid when Flexible data rate feature is enabled*/
    Can_FdPayloadSizeType Payload2;    /*!< The payload size of the mailboxes specified in bytes.It
                                         is only valid when Flexible data rate feature is enabled*/
    Can_FdPayloadSizeType Payload3;    /*!< The payload size of the mailboxes specified in bytes.It
                                         is only valid when Flexible data rate feature is enabled*/
    Can_BitTimingType BitTimingFdData; /*!< The bitrate used for the data phase of FD frames. It is
                                           only valid when Flexible data rate feature is enabled */
} Can_ConfigType;

/**
 * @brief CAN Pretended Networking ID filter
 */
typedef struct
{
    Can_MsgIdType         IdType;     /*!< Specifies if the ID is standard or extended. */
    Common_FlagStatusType RemoteFlag; /*!< Specifies if the frame is data or remote frame. */
    uint32                Id;         /*!< Specifies the ID value. */
} Can_PnIdFilterType;

/**
 * @brief CAN Pretended Networking payload filter
 */
typedef struct
{
    uint8 DlcLow;                           /*!< Specifies the lower limit of the payload size. */
    uint8 DlcHigh;                          /*!< Specifies the upper limit of the payload size. */
    uint8 Payload1[CAN_PAYLOAD_FILTER_NUM]; /*!< Specifies the payload to be matched
                              (for MATCH_EXACT), the lower limit
                              (for MATCH_GEQ and MATCH_RANGE) or the upper limit
                              (for MATCH_LEQ). */
    uint8 Payload2[CAN_PAYLOAD_FILTER_NUM]; /*!< Specifies the mask (for MATCH_EXACT) or the upper
                          limit (for MATCH_RANGE). */
} Can_PnPayloadFilterType;

/**
 * @brief CAN Pretended Networking match configuration structure
 */
typedef struct
{
    Can_PnFilterCombinationType MatchScheme;   /*!< Defines the filtering scheme used. */
    uint16                      NumMatches;    /*!< The number of matches needed
                                               before generating an wake up event. */
    Can_PnFilterMatchType IdFilterType;        /*!< Defines the ID filtering scheme. */
    Can_PnIdFilterType    IdFilter1;           /*!< The configuration of the first ID filter
                                                    (match exact / lower limit / upper limit). */
    Can_PnIdFilterType IdFilter2;              /*!< The configuration of the second
                                             ID filter (mask / upper limit). */
    Can_PnFilterMatchType   PayloadFilterType; /*!< Defines the payload filtering scheme. */
    Can_PnPayloadFilterType PayloadFilter;     /*!< The configuration of the payload filter. */
} Can_PnMatchConfigType;

/**
 * @brief CAN Pretended Networking configuration structure
 */
typedef struct
{
    Common_ControlStateType WakeUpTimeout; /*!< Specifies if an wake up event is
                                   triggered on timeout. */
    uint16 Timeout;                        /*!< Defines a timeout value that
                                              generates an wake up event if
                                              wakeUpTimeout is true. */
    Common_ControlStateType WakeUpMatch;   /*!< Specifies if an wake up event is
                                   triggered on match. */
    Can_PnMatchConfigType MatchConfig;     /*!< configuration for match wakeup event. */
} Can_PnConfigType;

/**
 *  @brief CAN MB callback function type
 *        [CONSTRAINT]: The user must manually clear the MB interrupt flag in the callback function,
 *                      either by calling Can_GetMsgBuff (when reception is completed)
 *                      or Can_ClearMbIntStatus (when transmission is completed).
 *                      Otherwise, the MB interrupt will be repeatedly triggered.
 */
typedef void(Can_MbCbFuncType)(uint32 MbIdx);

/** @} end of group Can_Public_TypeDefinition */

/** @defgroup Can_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Can_Global_VariableDeclaration */

/** @defgroup Can_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      Get ESR1 buffer in interrupt call back functions. The ESR1
 *             will be stored into ESR1 buffer in Can_ErrHandler.
 *             If the call back functions which are installed through
 *             Can_InstallCallBackFunc()  needs to get the ESR1 , please use this
 *             function instead of Can_GetIntStatus or Can_GetStatus.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     uint32: ESR1 Buff Value
 *
 */
uint32 Can_GetESR1BufForCbf(const Can_IdType Id);

/**
 * @brief      Get CAN status from ESR1 Buffer
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Status: the status type to be get
 *             - CAN_STATUS_ALL: return COMMON_SET when any status flag is set in ESR1 Buffer
 *             - Other types: return COMMON_SET when specific status flag is set in ESR1 Buffer
 *
 * @return     Common_FlagStatusType: flag status
 * @retval     COMMON_SET: specific status flag is set
 * @retval     COMMON_RESET: specific status flag is reset
 *
 */
Common_FlagStatusType Can_GetStatusFromESR1Buf(const Can_IdType Id, const Can_StatusType Status);

/**
 * @brief      Initializes the CAN peripheral. This function will do soft reset
 *             for CAN module, and initialize CAN with provided parameters. This
 *             function needs to be called first before other config functions.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Config: points to the configuration struct
 *
 * @note       For CAN 2-7, 64 message buffers are available.
 *             For CAN 0-1, 128 message buffers are available.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Init(const Can_IdType Id, const Can_ConfigType *const Config);

/**
 * @brief      Deinit the CAN peripheral. This function disables all CAN
               interrupts, and disable the CAN
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Deinit(const Can_IdType Id);

/**
 * @brief      Set operation mode.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Mode: select the CAN operation mode
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetOperationMode(const Can_IdType Id, const Can_ModeType Mode);

/**
 * @brief      Disable/Enable self reception.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Ctrl: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetSelfRec(const Can_IdType Id, const Common_ControlStateType Ctrl);

/**
 * @brief      Select TX Priority mode.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Mode: select the CAN TX priority mode
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 */
Common_ResultStatusType Can_SelectTxPriorityMode(const Can_IdType Id, const Can_TxPriModeType Mode);
/**
 * @brief      Enable CAN.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Enable(const Can_IdType Id);

/**
 * @brief      Disable CAN.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_Disable(const Can_IdType Id);

/**
 * @brief      Sets the CAN bit timing for standard frames or the arbitration
 *             phase of FD frames.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  TimeSeg: A pointer to the CAN bit timing settings
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetStdBitTiming(const Can_IdType               Id,
                                            const Can_BitTimingType *const TimeSeg);

/**
 * @brief      Sets the CAN bit timing for the arbitration phase of FD frames of
               CAN.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  TimeSeg: A pointer to the CAN bit timing settings
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetFdArbBitTiming(const Can_IdType               Id,
                                              const Can_BitTimingType *const TimeSeg);

/**
 * @brief      Sets the CAN bit timing for the data phase of FD frames.
 *             Those time segment values are passed in by the user and are based
 *             on the required baudrate.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  TimeSeg: A pointer to the CAN bit timing settings
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetFdDataBitTiming(const Can_IdType               Id,
                                               const Can_BitTimingType *const TimeSeg);

/**
 * @brief      Sets the Rx masking type.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Type: select RX mask type
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMaskType(const Can_IdType Id, const Can_RxMaskType Type);

/**
 * @brief      Sets the CAN Rx MB global mask (standard or extended)
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMbGlobalMask(const Can_IdType Id, const Can_MsgIdType IdType,
                                              const uint32 Mask);

/**
 * @brief      Set Rx Message Buffer 14 mask (standard or extended)
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMb14Mask(const Can_IdType Id, const Can_MsgIdType IdType,
                                          const uint32 Mask);

/**
 * @brief      Set Rx Message Buffer 15 mask (standard or extended)
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMb15Mask(const Can_IdType Id, const Can_MsgIdType IdType,
                                          const uint32 Mask);

/**
 * @brief      Sets Rx MB individual mask
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IdType: Standard ID or extended ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 *
 * @param[in]  Mask: Mask Value. 11-bit standard mask or 29-bit extended mask
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxMbIndividualMask(const Can_IdType Id, const Can_MsgIdType IdType,
                                                  const uint32 MbIdx, const uint32 Mask);

/**
 * @brief      Sets Rx FIFO global mask. It masks the Rx FIFO ID Filter Table
 *             elements that do not have a corresponding individual mask.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Mask: Mask Value. Its format depends on the RX FIFO id filter
               format. It should be set as follows:

    Format A ID mask:
    bit31 | bit30 |      bit29 ... 1             | bit0
    RTR   | IDE(0)| IDmask(std:29-19, ext:29-1)  | reserved

    Format B ID mask:
    bit31 | bit30 |       bit29 ... 16        | bit 15 | bit 14 | bit13 ... 0
    RTR   | IDE   | ID0(std:29-19, ext:29-16) | RTR    | IDE    | ID1
                                                          (std:13-3, ext:13-0)

    Format C ID mask:
    bit31...bit 24 | bit23...bit16 |  bit15 ...bit8 | bit7 ... bit0
    IDmask0        | IDmask1       |    IDmask2     |    IDmask3

 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxFifoGlobalMask(const Can_IdType Id, const uint32 Mask);

/**
 * @brief      Sets Rx FIFO individual mask for the specific ID filter table
 *             element
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  ElementIdx: ID filter table element index. It indicates which
 *                         filter table element the mask is corresponding to.
 *                         It should not exceeds the MB number that is occupied
 *                         by Rx FIFO.
 * @param[in]  Mask: Mask Value. Its format depends on the RX FIFO id filter
               format. It should be set as follows:

    Format A ID mask:
    bit31 | bit30 |      bit29 ... 1             | bit0
    RTR   | IDE(0)| IDmask(std:29-19, ext:29-1)  | reserved

   Format B ID mask:
   bit31 | bit30 |       bit29 ... 16           | bit 15 | bit 14 | bit13 ... 0
   RTR   | IDE   | IDmask0(std:29-19, ext:29-16)| RTR    | IDE    | IDmask1
                                                            (std:13-3, ext:13-0)
   In the extended frame format B, IDmask0/IDmask1 corresponds to the 14 most
   significant bits of the received ID

   Format C ID mask:
   bit31...bit 24 | bit23...bit16 |  bit15 ...bit8 | bit7 ... bit0
   IDmask0        | IDmask1       |    IDmask2     |    IDmask3
   For format C IDmask corresponds to the 8 most significant bits of
   the received ID

 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetRxFifoIndividualMask(const Can_IdType Id, const uint32 ElementIdx,
                                                    const uint32 Mask);

/**
 * @brief      Configure transmit message buffer.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  LocalPrio: the local priority field, if the TX priority mode is
 *                        CAN_TX_PRI_LOCAL_PRI_EN, this parameter indicates the
 *                        local priority.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigTxMb(const Can_IdType Id, const uint8 MbIdx,
                                       const Can_MessageInfoType *const TxInfo, const uint32 MsgId,
                                       const uint8 LocalPrio);

/**
 * @brief      Configures a transmit message buffer for remote frame response
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  MsgData:  data of the message
 * @param[in]  LocalPrio: the local priority field, if the TX priority mode is
 *                        CAN_TX_PRI_LOCAL_PRI_EN, this parameter indicates the
 *                        local priority
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigRemoteResponseMb(const Can_IdType Id, const uint8 MbIdx,
                                                   const Can_MessageInfoType *const TxInfo,
                                                   const uint32 MsgId, const uint8 *const MsgData,
                                                   const uint8 LocalPrio);

/**
 * @brief      Configure a Rx message buffer.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  IdType: Type of message ID (standard or extended)
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigRxMb(const Can_IdType Id, const uint8 MbIdx,
                                       const Can_MsgIdType IdType, const uint32 MsgId);

/**
 * @brief      Sends a CAN frame. This function sends a CAN frame using
 *             a configured message buffer. Before calling this function,
 *             user needs to make sure that the MB to be configured is inactive,
 *             otherwise, it will return COMMON_BUSY.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index.The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  MsgData:  data of the message
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_BUSY: the MB to be configured is not in inactive status
 *
 */
Common_ResultStatusType Can_Send(const Can_IdType Id, const uint8 MbIdx,
                                 const Can_MessageInfoType *const TxInfo, const uint32 MsgId,
                                 const uint8 *const MsgData);

/**
 * @brief      Sends a CAN frame when the TX priority mode is CAN_TX_PRI_LOCAL_PRI_EN
 *             This function sends a CAN frame using a configured message buffer.
 *             It also configures the local priority. Before calling this
 *             function, user needs to make sure that the MB to be configured
 *             is inactive, otherwise, it will return COMMON_BUSY.
 *
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  TxInfo: TX MB info
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 * @param[in]  MsgData: data of the message
 * @param[in]  LocalPrio: the local priority field for the MB
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_BUSY: the MB to be configured is not in inactive status
 *
 */
Common_ResultStatusType Can_SendwithLocalPrio(const Can_IdType Id, const uint8 MbIdx,
                                              const Can_MessageInfoType *const TxInfo,
                                              const uint32 MsgId, const uint8 *const MsgData,
                                              const uint8 LocalPrio);

/**
 * @brief      receive a CAN frame into a configured MB.
 *             Before calling this function, user needs to make sure that the MB
 *             to be configured is inactive, otherwise, it will return COMMON_BUSY.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  IdType: type of message ID (standard or extended)
 * @param[in]  MsgId: message ID. Maximum 11-bit width standard message id or
 *                    maximum 29-bit extended message id.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_BUSY: the MB to be configured is not in inactive status
 *
 */
Common_ResultStatusType Can_ReceiveMb(const Can_IdType Id, const uint8 MbIdx,
                                      const Can_MsgIdType IdType, const uint32 MsgId);

/**
 * @brief      Configure RX FIFO ID filter table elements
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Format: the ID filter format
 * @param[in]  IdFilterTable: points to the ID filter table
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 * @note
 *       The number of elements in the ID filter table is defined by the
 *       following formula:
 *       - for format A: the number of Rx FIFO ID filters
 *       - for format B: twice the number of Rx FIFO ID filters
 *       - for format C: four times the number of Rx FIFO ID filters
 *       The user must provide the exact number of elements in order to avoid
 *       any misconfiguration.
 *
 *       Each element in the ID filter table specifies an ID to be used as
 *       acceptance criteria for the FIFO as follows:
 *       - for format A: In the standard frame format, bits 10 to 0 of the ID
 *         are used for frame identification. In the extended frame format, bits
 *         28 to 0 are used.
 *       - for format B: In the standard frame format, bits 10 to 0 of the ID
 *         are used for frame identification. In the extended frame format, only
 *         the 14 most significant bits (28 to 15) of the ID are compared to the
 *         14 most significant bits (28 to 15) of the received ID.
 *       - for format C: In both standard and extended frame formats, only the 8
 *         most significant bits(10 to 3 for standard, 28 to 21 for extended) of
 *         the ID are compared to the 8 most significant bits (10 to 3 for
 *         standard, 28 to 21 for extended) of the received ID.
 *
 */
Common_ResultStatusType Can_ConfigRxFifo(const Can_IdType Id, const Can_RxFifoIdFormatType Format,
                                         const Can_IdFilterType *const IdFilterTable);

/**
 * @brief      Get a message buffer field values.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index. The MB should not be occupied by RX FIFO if RX
 *                    FIFO is enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[out] MsgBuff: point to the address where the message buffer will be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 * @note       This API also clears the MB interrupt flag. The user must call this API in the
 *             callback function of the MB interrupt when reception is complete.
 *             Otherwise, the MB interrupt will be repeatedly triggered.
 */
Common_ResultStatusType Can_GetMsgBuff(const Can_IdType Id, const uint32 MbIdx,
                                       Can_MsgBufType *const MsgBuff);

/**
 * @brief      Read a frame in RX FIFO.
 *
 * @param[in]  Id: select the CAN ID
 * @param[out] MsgBuff: point to the address where the message buffer will be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MsgBuff is null pointer
 *
 */
Common_ResultStatusType Can_ReadRxFifo(const Can_IdType Id, Can_MsgBufType *const MsgBuff);

/**
 * @brief     make the MB to inactive status and disable the interrupt of this
 *            MB. The MBs occupied by RX FIFO can not be handle by this function.
 *            If MB is RX MB, it will become CAN_MB_RX_INACTIVE after
 *            this function; if MB is TX MB, it will become CAN_MB_TX_INACTIVE
 *            or CAN_MB_TX_ABORT after this function.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_InactiveMb(const Can_IdType Id, const uint8 MbIdx);

/**
 * @brief     It selects How CAN recovers from bus off state. If
 *            CAN_BUS_OFF_RECOV_AUTO is selected, automatic recovering from Bus
 *            Off state occurs according to the CAN Specification. If
 *            CAN_BUS_OFF_RECOV_MANUAL is selected, user can call
 *            Can_RecoverFromBusOffManually() to recover from bus off state.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Recov: It selects how to recover from bus off.
 *
 * @return     None
 *
 * @note this function shall be called before entering bus off state. If CAN
 *       recovers from bus off manually through Can_RecoverFromBusOffManually(),
 *       and user need to select CAN_BUS_OFF_RECOV_MANUAL for the next time,
 *       this function shall be called again.
 *
 */
void Can_SetBusOffRecoveryScheme(const Can_IdType Id, const Can_BusOffRecoveryType Recov);

/**
 * @brief      If CAN_BUS_OFF_RECOV_MANUAL is selected, user can call
 *             Can_RecoverFromBusOffManually() to recover from bus off state.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 *
 */
void Can_RecoverFromBusOffManually(const Can_IdType Id);

/**
 * @brief      Enables the Transceiver Delay Compensation feature in CAN FD mode
 *             and sets the Transceiver Delay Compensation Offset (offset value
 *             to be added to the measured transceiver's loop delay in order to
 *             define the position of the delayed comparison point when bit rate
 *             switching is active).
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Offset: Transceiver Delay Compensation Offset. valid range is [0, 31].
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnableFdTdc(const Can_IdType Id, const uint8 Offset);

/**
 * @brief      Disables the Transceiver Delay Compensation feature in CAN FD mode
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisableFdTdc(const Can_IdType Id);

/**
 * @brief   Gets the value of the Transceiver Delay Compensation.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return  uint8: The value of the transceiver loop delay measured from the transmitted
 *          EDL to R0 transition edge to the respective received one added to the TDCOFF value.
 */
uint8 Can_GetTdcValue(const Can_IdType Id);

/**
 * @brief     Gets the value of the TDC Fail flag.
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    Common_FlagStatusType: the value of the TDC Fail flag.
 * @retval    COMMON_SET: indicates that the TDC mechanism is out of range, unable to
 *                        compensate the transceiver's loop delay and successfully compare the
 *                        delayed received bits to the transmitted ones.
 * @retval    COMMON_RESET: measured loop delay is in range.
 */
Common_FlagStatusType Can_GetTdcFail(const Can_IdType Id);

/**
 * @brief     Clears the TDC Fail flag.
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    None
 *
 */
void Can_ClearTdcFail(const Can_IdType Id);

/**
 * @brief  if a message is received by RX FIFO, this function can get the number
 *         of the ID filter which the received message hit. It is only valid,
 *         when CAN_IFLAG1[BUF5I] is asserted.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     uint32: Hit id
 */
uint32 Can_GetRxFifoIdHit(const Can_IdType Id);

/**
 * @brief  Set the code of a message buffer
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: Index of the message buffer.
 *                    The MB should not be occupied by RX FIFO if RX FIFO is
 *                    enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[in]  Code: the code to be set
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_ERR: MbIdx is invalid, can not find the MB
 * @retval     COMMON_SUCC: success
 */
Common_ResultStatusType Can_SetMbCode(const Can_IdType Id, const uint32 MbIdx,
                                      const Can_MbCodeType Code);

#if (1U == CAN_ABORT_EN)
/**
 * @brief  Writes the abort code into the CODE field of the requested Tx message
 *         buffer to abort transmission. User needs to check if MB transmission
 *         is aborted or not after this function. It is suggested to use
 *         Can_InactiveMb() to abort MB transmission instead of this function.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: Index of the message buffer.
 *                    The MB should not be occupied by RX FIFO if RX FIFO is
 *                    enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_ERR: MbIdx is invalid
 * @retval     COMMON_SUCC: success
 *
 * @note  This function is available only when CAN_ABORT_EN = 1U
 *
 */
Common_ResultStatusType Can_AbortTxMb(const Can_IdType Id, const uint32 MbIdx);
#endif

/**
 * @brief  Enable/Disable global network time mechanism. If enabled, it resets
 *         the free running timer each time a message is received in message
 *         buffer 0. This feature provides means to synchronize multiple
 *         CAN stations with a special "SYNC" message, that is, global
 *         network time. If Rx FIFO is enabled, the first available mailbox,
 *         according to CAN_CTRL2[RFFN] setting, is used for timer
 *         synchronization instead of MB0.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  State: timer sync feature enable or not
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: some error
 */
Common_ResultStatusType Can_ControlGlobalNetworkTime(const Can_IdType              Id,
                                                     const Common_ControlStateType State);

/**
 * @brief     Get the lowest number inactive MB
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    uint8: the lowest number inactive MB.
 * @retval    0 - 127: the lowest number inactive MB
 * @retval    0xFF: it means that there is no inactive MB or it can not be read at this moment.
 *
 */
uint8 Can_GetInactiveMb(const Can_IdType Id);

/**
 * @brief      Get the code of a message buffer.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: Index of the message buffer.
 *                    The MB should not be occupied by RX FIFO if RX FIFO is
 *                    enabled, otherwise, it will return COMMON_ERR.
 *                    For CAN2-7, the maximum mbIdx is 63 if payload size is 8-byte.
 *                    For CAN0-1, the maximum mbIdx is 127 if payload size is 8-byte.
 * @param[out] Code: the code will be stored in the memory that pointed by this pointer
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_GetMbCode(const Can_IdType Id, const uint32 MbIdx, uint32 *const Code);

/**
 * @brief  enable timeout to be a wakeup source for Pretended Networking.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Timeout: timeout value.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnablePnTimeoutWakeup(const Can_IdType Id, const uint16 Timeout);

/**
 * @brief  Disable timeout to be a wakeup source for Pretended Networking.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisablePnTimeoutWakeup(const Can_IdType Id);

/**
 * @brief  enable and config the wakeup source of receiving matched messages
 *         for Pretended Networking.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Config: match wakeup config.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnablePnMatchWakeup(const Can_IdType                   Id,
                                                const Can_PnMatchConfigType *const Config);

/**
 * @brief     Disable the wakeup source of receiving matched messages for Pretended Networking.
 *
 * @param[in] Id: select the CAN ID
 *
 * @return    Common_ResultStatusType: result status
 * @retval    COMMON_SUCC: success
 * @retval    COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisablePnMatchWakeup(const Can_IdType Id);

/**
 * @brief      Configures Pretended Networking settings.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  PnConfig: Points to the Pretended Networking configuration structure.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnablePn(const Can_IdType Id, const Can_PnConfigType *const PnConfig);

/**
 * @brief      Disable Pretended Networking settings.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisablePn(const Can_IdType Id);

/**
 * @brief      Get a wakeup message buffer field values.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  WmbIdx: wakeup MB index. Its range is 0-3.
 * @param[out] MsgBuff: point to the address where the message buffer will be stored.
 *                      The size is 8 at least.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: MsgBuff is null pointer
 *
 */
Common_ResultStatusType Can_GetWakeupMsgBuff(const Can_IdType Id, const uint32 WmbIdx,
                                             Can_MsgBufType *const MsgBuff);

/**
 * @brief  Enable self wakeup function.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntEn: it indicates if the self wakeup interrupt is enabled.
 *                    If it is required to wake up the chip from stop mode
 *                    through self wakeup. IntEn has to be set to COMMON_ENABLE.
 * @param[in]  FilterEn: it indicates if the low-pass filter is enabled to
 *                        protect the Rx CAN input from spurious wake up
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_EnableSelfWakeup(const Can_IdType              Id,
                                             const Common_ControlStateType IntEn,
                                             const Common_ControlStateType FilterEn);

/**
 * @brief      Disable self wakeup function.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_DisableSelfWakeup(const Can_IdType Id);

/**
 * @brief      Enable enter into wait mode when received entering into wait mode request.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
void Can_EnableDozeMode(const Can_IdType Id);

/**
 * @brief      Disable enter into wait mode when received entering into wait mode request.
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
void Can_DisableDozeMode(const Can_IdType Id);

/**
 * @brief      Config the action when received a remote request frame
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  AutoResponse: config if remote response frame is transmitted
 *                          automatically after receiving a remote request frame.
 *                         - COMMON_ENABLE: The received remote request frame is not
 *                            stored and remote response frame, which is
 *                            configured through function
 *                            Can_ConfigRemoteResponseMb() is transmitted
 *                            automatically
 *                         - COMMON_DISABLE: remote request frame is stored in the
 *                           same fashion of a data frame in a RX message buffer,
 *                           configured through function Can_ReceiveMb(),
 *                           no automatic remote response is transmitted.
 *                         if RXFIFO is enabled and used to receive remote
 *                         request, remote request frame is stored and no
 *                         automatic remote response is transmitted.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_ConfigRemoteFrame(const Can_IdType              Id,
                                              const Common_ControlStateType AutoResponse);

/**
 * @brief      Read a frame in Enhanced RX FIFO.
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 * @param[out] MsgBuff: point to the address where the message buffer will be stored
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the parameter is invalid
 *
 */
Common_ResultStatusType Can_ReadEnhancedRxFifo(const Can_IdType Id, Can_MsgBufType *const MsgBuff);

/**
 * @brief      This function returns which Enhanced RX FIFO Filter Element(ERFFEL) was hit by the
 *             received message that is in the output of the Enhanced RX FIFO.
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 *
 * @return     uint32: Hit id
 */
uint32 Can_GetEnhancedRxFifoIdHit(const Can_IdType Id);

/**
 * @brief      Enable Enhanced RX FIFO and configure Enhanced RX FIFO ID filter table elements
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 * @param[in]  Config: pointer to the Enhanced RX FIFO configuration structure
 * @param[in]  IdFilterTable: pointer to the ID filter table
 *
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 * @note    The Enhanced RX FIFO DMA feature only supports watermark set to 1(CAN_ERFCR[ERFWM]=0),
 *          that is equivalent to the maximum number of CAN frames that DMA can transfer at a time.
 */
Common_ResultStatusType
Can_ConfigEnhancedRxFifo(const Can_IdType Id, const Can_EnhancedRxFifoConfigType *const Config,
                         const Can_EnhancedIdFilterType *const IdFilterTable);

/**
 * @brief      Disable Enhanced RX FIFO
 *
 * @param[in]  Id: select the CAN ID, shoule be CAN_ID_0 or CAN_ID_1.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the parameter is invalid
 *
 */
Common_ResultStatusType Can_DisableEnhancedRxFifo(const Can_IdType Id);

/**
 * @brief     Get the number of CAN messages stored in the Enhanced Rx FIFO. This is only valid with
 *            CAN_ID_0, CAN_ID_1.
 * @param[in] Id: select the CAN ID
 *
 * @return    uint8: the number of CAN messages stored in the Enhanced Rx FIFO.
 */
uint8 Can_GetEnhancedRxFifoLevel(const Can_IdType Id);

/**
 * @brief      Install callback function for interrupts except message buffer
 *             interrupts.
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the input parameter is invalid
 *
 */
Common_ResultStatusType Can_InstallCallBackFunc(const Can_IdType Id, const Can_IntType IntType,
                                                Isr_CbFuncType *const CbFun);

/**
 * @brief      Install callback function for message buffer interrupts
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIntType: select the MB interrupt type
 * @param[in]  MbCbf: indicate callback function
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the input parameter is invalid
 *
 * @note       [CONSTRAINT]: The user must manually clear the MB interrupt flag in the callback
 *                           function, either by calling Can_GetMsgBuff(when reception is completed)
 *                           or Can_ClearMbIntStatus(when transmission is completed).
 *                           Otherwise, the MB interrupt will be repeatedly triggered.
 *
 */
Common_ResultStatusType Can_InstallMbCallBackFunc(const Can_IdType        Id,
                                                  const Can_MbIntType     MbIntType,
                                                  Can_MbCbFuncType *const MbCbf);

/**
 * @brief      Interrupt mask/unmask
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: interrupt to be masked/unmasked
 * @param[in]  IntMask: COMMON_MASK/COMMON_UNMASK
 * @param[in]  Mb0t31: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB0-MB31) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB0, bit1 - MB1, ... ,bit31 - MB31). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb32t63: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB32-MB63) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB32, bit1 - MB33, ... ,bit31 - MB63). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb64t95: It is only valid for CAN0 and CAN1.
 *                      if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB64-MB95) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB64, bit1 - MB65, ... ,bit31 - MB95). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb96t127: It is only valid for CAN0 and CAN1.
 *                      if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB96-MB127) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB96, bit1 - MB97, ... ,bit31 - MB127). If a bit
 *                     is 1,it means the corresponding MB to be configured.
 *                     For other interrupt type, this parameter can be ignored.
 *
 * @note       For CAN2 - CAN7, only 64 MB is available. parameters Mb64t95 and
 *             Mb96t127 will be ignored.
 *             The following enhanced Rx FIFO interrupts are not available for CAN2 - CAN7 and
 *             will be ignored.
 *              CAN_INT_ERXFIFO_UNDERFLOW
 *              CAN_INT_ERXFIFO_OVERFLOW
 *              CAN_INT_ERXFIFO_WATERMARK
 *              CAN_INT_ERXFIFO_DATA_AVAILABLE
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: some error
 *
 */
Common_ResultStatusType Can_SetIntMask(const Can_IdType Id, const Can_IntType IntType,
                                       const Common_IntMaskType IntMask, const uint32 Mb0t31,
                                       const uint32 Mb32t63, const uint32 Mb64t95,
                                       const uint32 Mb96t127);

/**
 * @brief      MB Interrupt mask/unmask
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: the MB index
 * @param[in]  IntMask: COMMON_MASK/COMMON_UNMASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: success
 * @retval     COMMON_ERR: the input parameter is invalid
 *
 */
Common_ResultStatusType Can_SetMbIntMask(const Can_IdType Id, const uint32 MbIdx,
                                         const Common_IntMaskType IntMask);

/**
 * @brief      Configure all MB Interrupts masked/unmasked status
 *
 * @param[in]  Id: select the CAN ID.
 * @param[in]  Mb0t31: the configuration for MB0-31. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 * @param[in]  Mb32t63: the configuration for MB32-63. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 * @param[in]  Mb64t95: It is only valid for CAN0-1
 *                     the configuration for MB64-95. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 * @param[in]  Mb96t127: It is only valid for CAN0-1
 *                     the configuration for MB96-127. If a bit is 1, this
 *                     corresponding MB is unmasked(enabled); if a bit is 0, the
 *                     corresponding MB is masked(disabled).
 *
 * @note      Mb64t95 and Mb96t127 are only available for CAN0 and CAN1. For
 *            CAN2-7, their value will be ignored.
 *
 * @return     None
 *
 */
void Can_SetMbsIntMask(const Can_IdType Id, const uint32 Mb0t31, const uint32 Mb32t63,
                       const uint32 Mb64t95, const uint32 Mb96t127);

/**
 * @brief      Clear interrupt
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: select interrupt type
 * @param[in]  Mb0t31: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB0-MB31) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB0, bit1 - MB1, ... ,bit31 - MB31). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb32t63: if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB32-MB63) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB32, bit1 - MB33, ... ,bit31 - MB63). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb64t95: It is only valid for CAN0 and CAN1.
 *                     if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB64-MB95) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB64, bit1 - MB65, ... ,bit31 - MB95). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 * @param[in]  Mb96t127: It is only valid for CAN0 and CAN1.
 *                      if IntType is CAN_INT_MB, this parameter selects the MBs
 *                     (MB96-MB127) to be configured. Each bit corresponds a MB
 *                     (bit0 - MB96, bit1 - MB97, ... ,bit31 - MB127). If a bit
 *                     is 1, it means the corresponding MB interrupt is to be
 *                     cleared.
 *                     For other interrupt type, this parameter can be ignored.
 *
 * @note      For CAN2 - CAN7, only 64 MB is available. parameters Mb64t95 and
 *            Mb96t127 will be ignored.
 *            The following enhanced Rx FIFO interrupts are invalid for CAN2 - CAN7.
 *              CAN_INT_ERXFIFO_UNDERFLOW
 *              CAN_INT_ERXFIFO_OVERFLOW
 *              CAN_INT_ERXFIFO_WATERMARK
 *              CAN_INT_ERXFIFO_DATA_AVAILABLE
 *
 * @return     None
 *
 */
void Can_ClearInt(const Can_IdType Id, const Can_IntType IntType, const uint32 Mb0t31,
                  const uint32 Mb32t63, const uint32 Mb64t95, const uint32 Mb96t127);

/**
 * @brief      Clear MB interrupt status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  MbIdx: MB index to be cleared. For CAN2-7, its range is 0-63;
 *                    For CAN0-1, its range is 0-127
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_ERR: something error, fail to clear MB interrupt status
 * @retval     COMMON_SUCC: successfully clear MB interrupt status
 *
 */
Common_ResultStatusType Can_ClearMbIntStatus(const Can_IdType Id, const uint32 MbIdx);

/**
 * @brief      Get interrupt status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  IntType: select interrupt type
 * @param[in]  MbId: if IntType is CAN_INT_MB, this parameter selects the MB
 *                   status to be get. For CAN 2-7, it selects from MB0-MB63;
 *                   For CAN0-1, it selects from MB0-MB127.
 *
 * @return     Common_ResultStatusType: result status
 * @retval     COMMON_SET: interrupt status is set.
 * @retval     COMMON_RESET: interrupt status is reset.
 *
 * @note       The following enhanced Rx FIFO interrupts are invalid for CAN2 - CAN7.
 *              CAN_INT_ERXFIFO_UNDERFLOW
 *              CAN_INT_ERXFIFO_OVERFLOW
 *              CAN_INT_ERXFIFO_WATERMARK
 *              CAN_INT_ERXFIFO_DATA_AVAILABLE
 */
Common_IntStatusType Can_GetIntStatus(const Can_IdType Id, const Can_IntType IntType,
                                      const uint32 MbId);

/**
 * @brief      Get CAN state
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Can_StateType: CAN state
 * @retval     CAN_STATE_NOT_SYNC: it is not synchronized to CAN bus
 * @retval     CAN_STATE_IDLE: CAN bus is in idle state
 * @retval     CAN_STATE_TX: CAN is transmitting
 * @retval     CAN_STATE_RX: CAN is receiving
 * @retval     CAN_STATE_INVALID: this is not a valid state
 *
 */
Can_StateType Can_GetState(const Can_IdType Id);

/**
 * @brief      Get CAN status
 *
 * @param[in]  Id: select the CAN ID
 * @param[in]  Status: the status type to be get
 *             - CAN_STATUS_ALL: return COMMON_SET when any status is set
 *             - Other types: return COMMON_SET when specific status is set
 *
 * @return     Common_FlagStatusType: flag status
 * @retval     COMMON_SET: CAN status is set.
 * @retval     COMMON_RESET: CAN status is reset.
 *
 */
Common_FlagStatusType Can_GetStatus(const Can_IdType Id, const Can_StatusType Status);

/**
 * @brief      Clear CAN error overrun status
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     None
 *
 */
void Can_ClearErrOvrStatus(const Can_IdType Id);

/**
 * @brief      Get CAN Fault Confinement State
 *
 * @param[in]  Id: select the CAN ID
 *
 * @return     Can_FaultConfStateType: CAN Fault Confinement State
 * @retval     CAN_FAULT_CONF_STATE_ERROR_ACTIVE: error active
 * @retval     CAN_FAULT_CONF_STATE_ERROR_PASSIVE: error passive
 * @retval     CAN_FAULT_CONF_STATE_BUS_OFF: bus off
 *
 */
Can_FaultConfStateType Can_GetFaultConfinementState(const Can_IdType Id);

/** @} end of group Can_Public_FunctionDeclaration */

/** @} end of group CAN */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* CAN_DRV_H */
