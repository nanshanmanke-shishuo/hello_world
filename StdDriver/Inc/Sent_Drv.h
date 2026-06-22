/**************************************************************************************************/
/**
 * @file      : Sent_Drv.h
 * @brief     : SENT module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SENT_DRV_H
#define SENT_DRV_H
#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SENT
 *  @{
 */

/** @defgroup Sent_Public_MacroDefinition
 *  @{
 */
#define SENT_MAX_NIBBLE_NUM (6U)
/** @} end of group Sent_Public_MacroDefinition */

/** @defgroup Sent_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief instance number
 */
typedef enum
{
    SENT_ID_0 = 0U, /*!< Sent instance 0 */
    SENT_ID_1       /*!< Sent instance 1  */
} Sent_IdType;

/**
 *  @brief channel number
 */
typedef enum
{
    SENT_CHANNEL_0 = 0U, /*!< channel 0  */
    SENT_CHANNEL_1,      /*!< channel 1  */
    SENT_CHANNEL_2,      /*!< channel 2  */
    SENT_CHANNEL_3       /*!< channel 3  */
} Sent_ChannelType;

/**
 *  @brief clock type
 */
typedef enum
{
    SENT_SPCK = 0U, /*!< SPC clock divider */
    SENT_TICK,      /*!< Tick clock divider */
    SENT_TBPS       /*!< Time base prescale divider */
} Sent_ClockType;

/**
 *  @brief Level and Pulse Valid Polarity for input or output
 */
typedef enum
{
    SENT_LEVEL_LOW_NEGEDGE = 0U, /*!< Valid Level is low and need to check negative edge */
    SENT_LEVEL_HIGH_POSEDGE      /*!< Valid Level is high and need to check positive edge */
} Sent_ValidPolarityConfigType;

/**
 *  @brief serial message mode
 */
typedef enum
{
    SENT_MODE_DISABLE = 0U, /*!< Disable serial message mode */
    SENT_MODE_SHORT,        /*!< Short serial message mode */
    SENT_MODE_ENHANCED      /*!< Enhanced serial message mode */
} Sent_SerialMessageModeType;

/**
 *  @brief crc check method
 */
typedef enum
{
    SENT_METHOD_RECOMMENDED = 0U, /*!< CRC 4 bit is calculated in recommended method */
    SENT_METHOD_LEGACY            /*!< CRC 4 bit is calculated in legacy method */
} Sent_CheckMethodType;

/**
 * @brief time stamp type
 */
typedef enum
{
    SENT_FAST_DATA = 0U, /*!< Fast data time stamp */
    SENT_SERIAL_MESSAGE  /*!< Serial message time stamp */
} Sent_TimeStampType;

/**
 * @brief SENT channel length type
 */
typedef enum
{
    SENT_CALIBRA_PULSE_LENGTH = 0U, /*!< Calibration pulse length */
    SENT_FAST_DATA_LENGTH           /*!< Fast data length */
} Sent_LengthType;

/**
 * @brief Type selection while getting clock divider value
 */
typedef enum
{
    SENT_CURRENT_VALUE = 0U, /*!< Get clock divide value if calibration pulse tick length of
                                current fast data is not equal to 56 */
    SENT_PREVIOUS_VALUE      /*!< Get clock divide value if calibration pulse tick length of
                                previous fast data is not equal to 56 */
} Sent_ClockDivideValueType;

/**
 *  @brief SENT interrupt definition
 */
typedef enum
{
    SENT_INT_DRO = 0U, /*!< Data receive overtime interrupt */
    SENT_INT_FDO,      /*!< Fast data overwrite interrupt*/
    SENT_INT_FDR,      /*!< Fast data received interrupt */
    SENT_INT_FDNNE,    /*!< Fast data nibble number error interrupt */
    SENT_INT_FCRCE,    /*!< Fast data CRC error interrupt */
    SENT_INT_NPE,      /*!< Nibble pulse error interrupt */
    SENT_INT_SMDR,     /*!< Serial message data received interrupt */
    SENT_INT_SMDO,     /*!< Serial message data overwrite interrupt */
    SENT_INT_SCRCE,    /*!< Serial message CRC error interrupt */
    SENT_INT_SMDVE,    /*!< Serial message data value error interrupt */
    SENT_INT_SCCR,     /*!< Successive calibration check resynchronized interrupt */
    SENT_INT_CPLVE,    /*!< Calibration pulse length variation error interrupt */
    SENT_INT_CPLE,     /*!< Calibration pulse length error interrupt */
    SENT_INT_CPLDG,    /*!< Calibration pulse length variation during the gap interrupt */
    SENT_INT_RVE,      /*!< Ratio of calibration pulse to message length varies error */
    SENT_INT_ALL       /*!< All the interrupts */
} Sent_IntType;

/**
 * @brief register mirror type definition
 */
typedef enum
{
    SENT_FAST_DATA_TIME_STAMP_M = 0U, /*!< Register SENT_FTS_CH mirror */
    SENT_CALIBRATION_PULSE_LENGTH_M,  /*!< Register SENT_CPL_CH mirror */
    SENT_FAST_DATA_LENGTH_M,          /*!< Register SENT_FDL_CH mirror */
    SENT_FAST_MESSAGE_DATA_M,         /*!< Register SENT_FD_CH mirror */
    SENT_SERIAL_MESSAGE_TIME_STAMP_M, /*!< Register SENT_STS_CH mirror */
    SENT_SERIAL_MESSAGE_DATA_M,       /*!< Register SENT_SD_CH mirror */
    SENT_MIRROR_TYPE_ALL
} Sent_MirrorType;

/**
 * @brief SENT register write protection lock status type definition
 */
typedef enum
{
    SENT_LOCK = 1U,  /*!< Lock status */
    SENT_UNLOCK = 2U /*!< Unlock status */
} Sent_LockStatusType;

/**
 * @brief fast data info type definition
 */
typedef struct
{
    uint32 StatusCommunicationData; /*!< Status and communication nibble data */
    uint32 FastNibbleData[SENT_MAX_NIBBLE_NUM];
    /*!< Fast channel nibble data */
    uint32 CrcData; /*!< CRC checksum nibble data */
} Sent_FastDataInfoType;

/**
 * @brief serial message data info type definition
 */
typedef struct
{
    uint32 CrcNibbleData;    /*!< Serial Message CRC Checksum data */
    uint32 ConfigBit;        /*!< Serial Message Configurable Bit */
    uint32 MessageIdAndData; /*!< Serial message ID and data */
} Sent_SerialMessageInfoType;

/**
 * @brief Frame Check Mode for Successive Calibration Pulses
 */
typedef enum
{
    SENT_PRECEDING_FRAME = 0U, /*!< Preferred option in SAE J2716, the calibration
                                      pulse of current frame is compared to the
                                      calibration pulse of the preceding frame */
    SENT_LAST_VALID_FRAME      /*!< Option 2 in SAE J2716, the calibration pulse of
                                      current frame is compared to the calibration pulse
                                      of the last valid preceding frame */
} Sent_FrameCheckModeType;

/**
 * @brief Frame Check Mode for Successive Calibration Pulses
 */
typedef enum
{
    SENT_CRC_CAL_DATA_COMMON = 0U, /*!< CRC seed is the default CRC-4 seed XOR the Status
                                       and Communication Nibble data, data number is same
                                       as common number */
    SENT_CRC_CAL_DATA_ADD_ONE      /*!<  CRC seed is the default CRC-4 seed, the Status and
                                   Communication Nibble data is added in front of 1st data
                                   nibble data for CRC calculation, which means the nibble
                                   number in CRC calculation is common number+1 */
} Sent_CrcCalDataModeType;

/**
 *  @brief SENT channel configuration structure type definition
 */
typedef struct
{
    Common_ControlStateType SpcModeCmd;        /*!< SPC Mode Control */
    Common_ControlStateType TimePreDivDisable; /*!< Time Base Prescale Divider Updates
                                                    Automatically Disabled */

    Sent_ValidPolarityConfigType Polarity; /*!< Level and Pulse Valid Polarity for
                                                input or output (SPC included) */
    uint8 FdNibbleNumber;                  /*!< Fast Data Nibble Number
                                                the valid range is 1-6 */
    Sent_SerialMessageModeType SmMode;     /*!< Serial Message Mode */
    Common_ControlStateType    FdCrcCheck; /*!< Fast data CRC check control */
    Common_ControlStateType    SmCrcCheck; /*!< Serial Message CRC check control */

    Common_ControlStateType StatusNibbleCrcCmd;  /*!< Whether Status and Communication
                                  Nibble of Fast data is included in CRC calculation */
    Sent_CrcCalDataModeType StatusNibbleCrcMode; /*!< The mode Status and Communication
                    Nibble of Fast data used in CRC calculation, this field is valid
                    when StatusNibbleCrcCmd is COMMON_ENABLE.
              - SENT_CRC_CAL_DATA_COMMON: CRC seed is the default CRC-4 seed XOR the Status and
                    Communication Nibble data, data number is same as common number
              - SENT_CRC_CAL_DATA_ADD_ONE: CRC seed is the default CRC-4 seed, the Status and
                   Communication Nibble data is added in front of 1st data nibble data
                   for CRC calculation, which means the nibble number in CRC
                   calculation is common number + 1 */
    Sent_CheckMethodType CrcCheckMethod;         /* CRC check method.
                    When SPC (Short PWM Code) mode is enable, the CRC-4 Check is
                    calculated in SPC mode automatically, otherwise CRC-4 Check Mode of
                    Fast data or Short Message data is calculated as following:
                - SENT_METHOD_RECOMMENDED: CRC-4 is calculated in recommended method
                - SENT_METHOD_LEGACY: CRC-4 is calculated in legacy method */
    Sent_FrameCheckModeType FrameCheckMode;      /*!< Frame Check Mode for Successive
                        Calibration Pulses:
                - SENT_PRECEDING_FRAME: Preferred option in SAE J2716, the calibration
                    pulse of current frame is compared to the calibration pulse of
                    the preceding frame
                - SENT_LAST_VALID_FRAME: Option 2 in SAE J2716, the calibration pulse of
                    current frame is compared to the calibration pulse of the last valid
                    preceding frame */

    Common_ControlStateType PausePulseEn;   /*!< Pause Pulse Enable or not */
    Common_ControlStateType FixedTickLenEn; /*!< Fixed Tick Length Enable or not */
} Sent_ChannelConfigType;

/**
 *  @brief SENT ISR callback function type
 */
typedef void(Sent_CbFuncType)(const Sent_IdType SentId, const Sent_ChannelType ChannelId);

/**
 *  @brief SENT global time stamp counter overflow ISR callback function type
 */
typedef void(Sent_TscoCbFuncType)(const Sent_IdType SentId);

/** @} end of group Sent_Public_TypeDefinition*/

/** @defgroup Sent_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Sent_Global_VariableDeclaration */

/** @defgroup Sent_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Install channel callback function.
 *
 * @param[in]  IntType: select the interrupt. SENT_INT_ALL is invalid.
 * @param[in]  CbFun: pointer to callback function. callback function should have two parameters of
 *                    (Sent_IdType,Sent_ChannelType) type.
 *
 * @return     None.
 *
 */
void Sent_InstallCallBackFunc(const Sent_IntType IntType, Sent_CbFuncType *const CbFun);

/**
 * @brief      Install time stamp counter overflow callback function.
 *
 * @param[in]  CbFun: pointer to callback function. callback function should have one parameter of
 *                    Sent_IdType type.
 *
 * @return     None.
 *
 */
void Sent_InstallTscoCallBackFunc(Sent_TscoCbFuncType *const CbFun);

/**
 * @brief      Initialize SENT channel.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  ChannelConfig: Pointer to a SENT channel configuration structure.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: initialized successfully.
 * @retval     COMMON_ERR: parameter ChannelConfig is null pointer.
 *
 */
Common_ResultStatusType Sent_InitChannel(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                         const Sent_ChannelConfigType *const ChannelConfig);

/**
 * @brief      Enable SENT channel.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     None.
 *
 */
void Sent_EnableChannel(const Sent_IdType SentId, const Sent_ChannelType ChannelId);

/**
 * @brief      Disable SENT channel.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     None.
 *
 */
void Sent_DisableChannel(const Sent_IdType SentId, const Sent_ChannelType ChannelId);

/**
 * @brief      Enable SENT module.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
void Sent_Enable(const Sent_IdType SentId);

/**
 * @brief      Disable SENT module.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
void Sent_Disable(const Sent_IdType SentId);

/**
 * @brief      Enable or disable the SENT DMA.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  SmDmaReqEn: Serial message DMA request enable.
 * @param[in]  FdDmaReqEn: Fast data DMA request enable.
 *
 * @return     None.
 */
void Sent_EnableDma(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                    const Common_ControlStateType SmDmaReqEn,
                    const Common_ControlStateType FdDmaReqEn);

/**
 * @brief      Config Clock Divider.
 *             SENT_TBPS divider is recommended to be DIV_PRO
 *             SENT_SPCK divider is recommended to generate 4MHz SPC clock
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  Clock: Clock type
 * @param[in]  Divider: Divider for target clock type
 *                      for SENT_TICK, valid range is [1, 128].
 *                      for SENT_SPCK, valid range is [1, 128].
 *                      for SENT_TBPS, valid range is [1, 256].
 *                      Do nothing if invalid value is given.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: config clock divider successfully.
 * @retval     COMMON_ERR: input parameter is invalid.
 *
 */
Common_ResultStatusType Sent_SetClockDivider(const Sent_IdType      SentId,
                                             const Sent_ChannelType ChannelId,
                                             const Sent_ClockType Clock, const uint32 Divider);

/**
 * @brief      SENT SPC output software trigger
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     None.
 *
 */
void Sent_TriggerSpcSwOutput(const Sent_IdType SentId, const Sent_ChannelType ChannelId);

/**
 * @brief      Config SENT timeout count value.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  CountValue: Timeout count value.
 *                        - 0: timeout function is disabled.
 *                        - >0: when the valid edge of calibration pulse is detected, the time-limit
 *                              counter is reset to 0 and count up. If the time-limit counter counts
 *                              to CountValue when SENT module is enabled, the data receive overtime
 *                              flag is set.
 *
 * @return     None.
 *
 */
void Sent_ConfigTimeoutValue(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                             const uint32 CountValue);

/**
 * @brief      Get Timeout value
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     timeout value.
 *
 */
uint32 Sent_GetTimeoutValue(const Sent_IdType SentId, const Sent_ChannelType ChannelId);

/**
 * @brief      Filter Count Number of Input Signal
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  Num: Max filter counter number.
 *                      000h: Not filter, only synchronize.
 *                      001h-1FFh: The signal is filtered using FLTNUM as
 *                                  the filter counter max number.
 *
 * @return     None.
 *
 */
void Sent_ConfigFilterNum(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                          const uint32 Num);

/**
 * @brief      Config channel n SPC mode. Config channel n SPC mode.
 *             For more information please refer to reference manual.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  PulseLength: The whole output length
 * @param[in]  ValidLevelLength: The valid level output length
 * @param[in]  DelayLength: The delay counter counts using SPC divided clock, valid range is 0-2047.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: config clock divider successfully.
 * @retval     COMMON_ERR: input parameter is invalid.
 *
 */
Common_ResultStatusType Sent_ConfigSpcOutputLength(const Sent_IdType      SentId,
                                                   const Sent_ChannelType ChannelId,
                                                   const uint32           PulseLength,
                                                   const uint32           ValidLevelLength,
                                                   const uint32           DelayLength);

/**
 * @brief      Mask/Unmask specified interrupt type.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  IntType:  Specified interrupt type.
 *                - SENT_INT_DRO
 *                - SENT_INT_FDO
 *                - SENT_INT_FDR
 *                - SENT_INT_FDNNE
 *                - SENT_INT_FCRCE
 *                - SENT_INT_NPE
 *                - SENT_INT_SMDR
 *                - SENT_INT_SMDO
 *                - SENT_INT_SCRCE
 *                - SENT_INT_SMDVE
 *                - SENT_INT_SCCR
 *                - SENT_INT_CPLVE
 *                - SENT_INT_CPLE
 *                - SENT_INT_CPLDG
 *                - SENT_INT_RVE
 *                - SENT_INT_ALL
 * @param[in]  IntMask:  Interrupt mask/unmask type.
 *                - COMMON_UNMASK: 0
 *                - COMMON_MASK: 1
 *
 * @return     None.
 *
 */
void Sent_MaskChannelInt(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                         const Sent_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Clear Interrupt Flag
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  IntType:  Specified interrupt type.
 *                - SENT_INT_DRO
 *                - SENT_INT_FDO
 *                - SENT_INT_FDR
 *                - SENT_INT_FDNNE
 *                - SENT_INT_FCRCE
 *                - SENT_INT_NPE
 *                - SENT_INT_SMDR
 *                - SENT_INT_SMDO
 *                - SENT_INT_SCRCE
 *                - SENT_INT_SMDVE
 *                - SENT_INT_SCCR
 *                - SENT_INT_CPLVE
 *                - SENT_INT_CPLE
 *                - SENT_INT_CPLDG
 *                - SENT_INT_RVE
 *                - SENT_INT_ALL
 *
 * @return     None.
 *
 */
void Sent_ClearChannelInt(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                          const Sent_IntType IntType);

/**
 * @brief      Get Interrupt Flag
 *             Note that interrupt flag of SENT_INT_ALL is undefined and meaningless.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  IntType:  Specified interrupt type.
 *                - SENT_INT_DRO
 *                - SENT_INT_FDO
 *                - SENT_INT_FDR
 *                - SENT_INT_FDNNE
 *                - SENT_INT_FCRCE
 *                - SENT_INT_NPE
 *                - SENT_INT_SMDR
 *                - SENT_INT_SMDO
 *                - SENT_INT_SCRCE
 *                - SENT_INT_SMDVE
 *                - SENT_INT_SCCR
 *                - SENT_INT_CPLVE
 *                - SENT_INT_CPLE
 *                - SENT_INT_CPLDG
 *                - SENT_INT_RVE
 *
 * @return     Common_FlagStatusType: interrupt status.
 * @retval     COMMON_SET: specific interrupt status is set
 * @retval     COMMON_RESET: specific interrupt status is reset
 *
 */
Common_FlagStatusType Sent_GetChannelIntFlag(const Sent_IdType      SentId,
                                             const Sent_ChannelType ChannelId,
                                             const Sent_IntType     IntType);

/**
 * @brief      Get Clock Divider Value
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  ValueType: value type
 *             - SENT_CURRENT_VALUE: get clock divide value if calibration pulse tick length of
 *                                   current fast data is not equal to 56
 *             - SENT_PREVIOUS_VALUE: get clock divide value if calibration pulse tick length of
 *                                   previous fast data is not equal to 56
 *
 * @return     Clock Divide Value.
 *
 */
uint32 Sent_GetChannelClkDivVal(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                const Sent_ClockDivideValueType ValueType);

/**
 * @brief      Get SPC Pulse Output Mode Flag
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 *
 * @return     SPC Pulse Output Mode Flag.
 * @retval     COMMON_SET: the data pin is in output mode
 * @retval     COMMON_RESET: the data pin is not in output mode
 *
 */
Common_FlagStatusType Sent_GetChannelPulseOutputFlag(const Sent_IdType      SentId,
                                                     const Sent_ChannelType ChannelId);

/**
 * @brief      Get Calibration Pulse Length or Fast Data Length. Software can calculate the ratio of
 *             calibration pulse to message length according to calibration pulse length and fast
 *             data length when fixed message length is used.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  LenType: length type
 *             - SENT_CALIBRA_PULSE_LENGTH: to get calibration pulse length
 *             - SENT_FAST_DATA_LENGTH: to get fast data length
 *
 * @return     Calibration Pulse Length or Fast Data Length.
 *
 * @note       Calibration Pulse Length or Fast Data Length is valid only in SENT mode.
 *             When working in SPC mode, this field is always 0.
 */
uint32 Sent_GetChannelFdOrCpLength(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                   const Sent_LengthType LenType);

/**
 * @brief      Get Fast Message Data
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[out] FastDataMessage: pointer of structure to store fast data
 *
 * @return     None.
 *
 */
void Sent_GetChannelFastMessageData(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                    Sent_FastDataInfoType *const FastDataMessage);

/**
 * @brief      Get Time Stamp. This records the time stamp counter captured number when the valid
 *             defined edge of fast data or serial message is happened.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  TimeStamp: Select time stamp type
 *             - SENT_FAST_DATA: to get fast data time stamp
 *             - SENT_SERIAL_MESSAGE: to get serial message time stamp
 *
 * @return     uint32: time stamp counter value.
 *
 */
uint32 Sent_GetChannelTimeStamp(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                const Sent_TimeStampType TimeStamp);

/**
 * @brief      Get Serial Message Data
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[out] SerialDataMessage: pointer of structure to store serial message data
 *
 * @return     None.
 *
 */
void Sent_GetChannelSerialMessageData(const Sent_IdType SentId, const Sent_ChannelType ChannelId,
                                      Sent_SerialMessageInfoType *const SerialDataMessage);

/**
 * @brief      Check the mirror register is same as target register or not.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  ChannelId: Select the channel id, should be SENT_CHANNEL_0, ... , SENT_CHANNEL_3.
 * @param[in]  MirrorType: register and mirror register to be check
 *             - SENT_FAST_DATA_TIME_STAMP_M: check register SENT_FTS_CH
 *             - SENT_CALIBRATION_PULSE_LENGTH_M: check register SENT_CPL_CH
 *             - SENT_FAST_DATA_LENGTH_M: check register SENT_FDL_CH
 *             - SENT_FAST_MESSAGE_DATA_M: check register SENT_FD_CH
 *             - SENT_SERIAL_MESSAGE_TIME_STAMP_M: check register SENT_STS_CH
 *             - SENT_SERIAL_MESSAGE_DATA_M: check register SENT_SD_CH
 *             - SENT_MIRROR_TYPE_ALL: check all register above
 *
 * @return     Common_ResultStatusType: check result
 * @retval     COMMON_SUCC: the mirror register is same as target register.
 * @retval     COMMON_ERR: error occurred, the mirror register is not same as target register.
 *
 */
Common_ResultStatusType Sent_CheckMirrorFun(const Sent_IdType      SentId,
                                            const Sent_ChannelType ChannelId,
                                            const Sent_MirrorType  MirrorType);

/**
 * @brief      Enable/Disable time stamp counter overflow interrupt
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  IntMask: Interrupt mask/unmask type.
 *                - COMMON_UNMASK: 0
 *                - COMMON_MASK: 1
 *
 * @return     None.
 *
 */
void Sent_MaskTscoInt(const Sent_IdType SentId, const Common_IntMaskType IntMask);

/**
 * @brief      Get time stamp counter overflow interrupt flag
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     Common_FlagStatusType: time stamp counter overflow interrupt flag.
 * @retval     COMMON_SET: time stamp counter overflow interrupt flag is set
 * @retval     COMMON_RESET: time stamp counter overflow interrupt flag is reset
 *
 */
Common_FlagStatusType Sent_GetTscoIntFlag(const Sent_IdType SentId);

/**
 * @brief      Clear time stamp counter overflow interrupt flag
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     None.
 *
 */
void Sent_ClearTscoIntFlag(const Sent_IdType SentId);

/**
 * @brief      Enable/Disable time stamp counter.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  Cmd: Enable/Disable time stamp counter.
 * @param[in]  Divider: Time stamp counter clock divider.
 *
 * @return     Common_ResultStatusType: result status.
 * @retval     COMMON_SUCC: initialized successfully.
 * @retval     COMMON_ERR: parameter ChannelConfig is null pointer.
 *
 */
Common_ResultStatusType Sent_ConfigTimeStampCounter(const Sent_IdType             SentId,
                                                    const Common_ControlStateType Cmd,
                                                    const uint32                  Divider);

/**
 * @brief      Get lock status of config registers with lock function.
 *
 * @param[in]  SentId:  Select the SENT id.
 *
 * @return     Sent_LockStatusType: lock status.
 * @retval     SENT_LOCK: registers are locked and cannot be written.
 * @retval     SENT_UNLOCK: registers are unlocked and can be written.
 *
 */
Sent_LockStatusType Sent_GetLockStatus(const Sent_IdType SentId);

/**
 * @brief      Configure lock status of config registers with lock function.
 *
 * @param[in]  SentId:  Select the SENT id.
 * @param[in]  Cmd: SENT_LOCK/SENT_UNLOCK
 *
 * @return     None.
 *
 */
void Sent_ConfigLockStatus(const Sent_IdType SentId, const Sent_LockStatusType Cmd);

/** @} end of group Sent_Public_FunctionDeclaration */

/** @} end of group SENT */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* SENT_DRV_H */
