/*************************************************************************************************/
/**
 * @file      : Tdg_Drv.h
 * @brief     : TDG module driver header code
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef TDG_DRV_H
#define TDG_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TDG
 *  @{
 */

/** @defgroup Tdg_Public_MacroDefinition
 *  @{
 */

/** @} end of group Tdg_Public_MacroDefinition */

/** @defgroup Tdg_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief TDG ID type definition
 *
 *  @note For Z20K148MS series (including Z20K146MS), all TDG0, TDG1 and TDG2 are available
 *
 *  @note For Z20K148MB series (including Z20K146MB), only TDG0 is available
 *
 */
typedef enum
{
    TDG0_ID = 0U, /*!< TDG0  */
#if (TDG_INSTANCE_NUM > 1U)
    TDG1_ID = 1U, /*!< TDG1  */
    TDG2_ID = 2U  /*!< TDG2  */
#endif
} Tdg_IdType;

/**
 * @brief TDG channel configuration update mode type definition
 *
 * @note  The update mode shall be consistent with the clear mode. Which means, if the update mode
 *        is TDG_UPDATE_MODULATOR, the clear mode should be TDG_CLEAR_MODULATOR, and if the update
 *        mode is TDG_UPDATE_DELAY, the clear mode should be TDG_CLEAR_DELAY.
 *
 * @note  The initial update mode must be TDG_UPDATE_IMMEDIATELY, which means the configuration
 *        will be loaded immediately after the channel register is updated. After enabling the
 *        TDG, the update mode can be changed to TDG_UPDATE_MODULATOR or TDG_UPDATE_DELAY. Please
 *        refer to the RM for more details.
 *
 */
typedef enum
{
    TDG_UPDATE_IMMEDIATELY = 0U, /*!< Immediately load configuration afterupdate channel register */
    TDG_UPDATE_MODULATOR = 1U,   /*!< Load configuration when the counter switches from (MOD-1) to
                                  modulator value (MOD) */
    TDG_UPDATE_DELAY = 2U        /*!< Load configuration when all channel complete delay output */
} Tdg_UpdateModeType;

/**
 *  @brief TDG Clock Divide type definition
 */
typedef enum
{
    TDG_CLK_DIVIDE_1 = 0U,  /*!< TDG clock divide by 1*/
    TDG_CLK_DIVIDE_2 = 1U,  /*!< TDG clock divide by 2*/
    TDG_CLK_DIVIDE_4 = 2U,  /*!< TDG clock divide by 4*/
    TDG_CLK_DIVIDE_8 = 3U,  /*!< TDG clock divide by 8*/
    TDG_CLK_DIVIDE_16 = 4U, /*!< TDG clock divide by 16*/
    TDG_CLK_DIVIDE_32 = 5U, /*!< TDG clock divide by 32*/
    TDG_CLK_DIVIDE_64 = 6U, /*!< TDG clock divide by 64*/
    TDG_CLK_DIVIDE_128 = 7U /*!< TDG clock divide by 128*/
} Tdg_ClkDivideType;

/**
 *  @brief TDG Count Clear Mode type definition
 *
 *  @note  The clear mode shall be consistent with the update mode. See also: Tdg_UpdateModeType.
 */
typedef enum
{
    TDG_CLEAR_MODULATOR = 0U, /*!< Clear counter when counter switches from (MOD-1) to modulator
                                   value (MOD) */
    TDG_CLEAR_DELAY = 1U      /*!< Clear counter when the channel with the maximum accumulated
                                 delay output offset completes its delay output. Note: The
                                 accumulated delay output offset is the sum of the channel
                                 delay outputs 0-7, regardless of whether the delay outputs
                                 are enabled. */
} Tdg_CountClearModeType;

/**
 *  @brief TDG Count Mode type definition
 */
typedef enum
{
    TDG_COUNT_SINGLE = 0U,  /*!< Single loop mode */
    TDG_COUNT_INFINITY = 1U /*!< Infinity loop mode */
} Tdg_CountModeType;

/**
 *  @brief TDG Trig Source type definition
 */
typedef enum
{
    TDG_TRIG_EXTERNAL = 0U, /*!< External trig source */
    TDG_TRIG_SW = 1U        /*!< Software trig source */
} Tdg_TrigSourceType;

/**
 *  @brief TDG Channel ID type definition
 */
typedef enum
{
    TDG_CHANNEL_0 = 0U, /*!< TDG channel 0*/
    TDG_CHANNEL_1 = 1U, /*!< TDG channel 1*/
    TDG_CHANNEL_2 = 2U, /*!< TDG channel 2*/
    TDG_CHANNEL_3 = 3U, /*!< TDG channel 3*/
    TDG_CHANNEL_4 = 4U, /*!< TDG channel 4*/
    TDG_CHANNEL_5 = 5U, /*!< TDG channel 5*/
    TDG_CHANNEL_6 = 6U  /*!< TDG channel 6*/
} Tdg_ChannelIdType;

/**
 *  @brief TDG Interrupt type definition
 */
typedef enum
{
    TDG_INT_CH0 = 0U, /*!< Channel 0 INT*/
    TDG_INT_CH1 = 1U, /*!< Channel 1 INT*/
    TDG_INT_CH2 = 2U, /*!< Channel 2 INT*/
    TDG_INT_CH3 = 3U, /*!< Channel 3 INT*/
    TDG_INT_CH4 = 4U, /*!< Channel 4 INT*/
    TDG_INT_CH5 = 5U, /*!< Channel 5 INT*/
    TDG_INT_CH6 = 6U, /*!< Channel 6 INT*/
    TDG_INT_ERR = 7U, /*!< Error interrupt*/
    TDG_INT_ALL = 8U  /*!< Channel INT plus error INT */
} Tdg_IntType;

/**
 *  @brief TDG Delay Output point ID type definition
 */
typedef enum
{
    TDG_DO_0 = 0U, /*!< TDG delay output 0*/
    TDG_DO_1 = 1U, /*!< TDG delay output 1*/
    TDG_DO_2 = 2U, /*!< TDG delay output 2*/
    TDG_DO_3 = 3U, /*!< TDG delay output 3*/
    TDG_DO_4 = 4U, /*!< TDG delay output 4*/
    TDG_DO_5 = 5U, /*!< TDG delay output 5*/
    TDG_DO_6 = 6U, /*!< TDG delay output 6*/
    TDG_DO_7 = 7U  /*!< TDG delay output 7*/
} Tdg_DelayOutputIdType;

/**
 *  @brief TDG init configure struct definition
 */
typedef struct
{
    uint16             ModVal;        /*!< Modulate value */
    Tdg_CountModeType  CountMode;     /*!< Count mode */
    Tdg_ClkDivideType  ClkDivide;     /*!< Pre-scale clock source */
    Tdg_TrigSourceType TrigSource;    /*!< Counter trig source */
    Tdg_UpdateModeType UpdateMode;    /*!< Update mode. The update mode shall be consistent with the
                                         clear mode. See also: Tdg_UpdateModeType. */
    Tdg_CountClearModeType ClearMode; /*!< Counter clear mode */
} Tdg_InitConfigType;

/**
 *  @brief TDG delay output configure struct definition
 */
typedef struct
{
    Tdg_DelayOutputIdType   DoId;   /*!< Delay output id */
    uint16                  Offset; /*!< Delay output offset */
    Common_ControlStateType Cmd;    /*!< Delay output enable  */

} Tdg_DelayOutputConfigType;

/**
 *  @brief TDG Channel configure struct definition
 */
typedef struct
{
    Tdg_ChannelIdType ChannelId;         /*!< Channel id */
    uint16            IntDelayVal;       /*!< Delay output complete interrupt delay, the value
                                               range is 0-0x3FF */
    uint8 DoNum;                         /*!< Number of delay output point, the value range is
                                               0-8 */
    Tdg_DelayOutputConfigType *DoConfig; /*!< Delay output config pointer*/
} Tdg_ChannelConfigType;

/** @} end of group Tdg_Public_TypeDefinition */

/** @defgroup Tdg_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Tdg_Global_VariableDeclaration */

/** @defgroup Tdg_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief       TDG enable/disable function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Cmd: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return      None
 *
 */
void Tdg_Enable(const Tdg_IdType TdgId, const Common_ControlStateType Cmd);

/**
 * @brief       TDG initialize configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Config: Init config
 *
 * @return      None
 *
 */
void Tdg_InitConfig(const Tdg_IdType TdgId, const Tdg_InitConfigType *const Config);

/**
 * @brief       TDG configure update mode function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   UpdateMode:
 *                       -TDG_UPDATE_IMMEDIATELY
 *                       -TDG_UPDATE_MODULATOR
 *                       -TDG_UPDATE_DELAY
 *
 * @return None
 *
 */
void Tdg_SetUpdateMode(const Tdg_IdType TdgId, const Tdg_UpdateModeType UpdateMode);

/**
 * @brief       TDG select counter clear mode function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ClearMode:
 *                       -TDG_ClEAR_MODULATOR
 *                       -TDG_CLEAR_DELAY
 *
 * @return      None
 *
 */
void Tdg_SetCounterClearMode(const Tdg_IdType TdgId, const Tdg_CountClearModeType ClearMode);

/**
 * @brief       TDG set count mode function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   CountMode:
 *                       -TDG_COUNT_SINGLE
 *                       -TDG_COUNT_INFINITY
 *
 * @return      None
 *
 */
void Tdg_SetCountMode(const Tdg_IdType TdgId, const Tdg_CountModeType CountMode);

/**
 * @brief       TDG set trigger source function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Trig:
 *                       -TDG_TRIG_EXTERNAL
 *                       -TDG_TRIG_SW
 *
 * @return      None
 *
 */
void Tdg_SetTrigMode(const Tdg_IdType TdgId, const Tdg_TrigSourceType Trig);

/**
 * @brief       TDG load channel configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Common_ResultStatusType
 *                       - COMMON_SUCC: Load complete
 *                       - COMMON_ERR: Load fail
 *
 */
Common_ResultStatusType Tdg_LoadCmd(const Tdg_IdType TdgId);

/**
 * @brief       TDG software trigger function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      None
 *
 */
void Tdg_SoftwareTrig(const Tdg_IdType TdgId);

/**
 * @brief       TDG mod value configuration
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ModValue: Modulator value
 *
 * @return      None
 *
 */
void Tdg_SetModVal(const Tdg_IdType TdgId, const uint16 ModValue);

/**
 * @brief       TDG get mod value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Mod value
 *
 */
uint16 Tdg_GetModVal(const Tdg_IdType TdgId);

/**
 * @brief       TDG get counter value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Counter value
 *
 */
uint16 Tdg_GetCounterVal(const Tdg_IdType TdgId);

/**
 * @brief       TDG pre-scale the count clock source function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Divide:
 *                            -TDG_CLK_DIVIDE_1
 *                            -TDG_CLK_DIVIDE_2
 *                            -TDG_CLK_DIVIDE_4
 *                            -TDG_CLK_DIVIDE_8
 *                            -TDG_CLK_DIVIDE_16
 *                            -TDG_CLK_DIVIDE_32
 *                            -TDG_CLK_DIVIDE_64
 *                            -TDG_CLK_DIVIDE_128
 *
 * @return      None
 *
 */
void Tdg_DivideClk(const Tdg_IdType TdgId, const Tdg_ClkDivideType Divide);

/**
 * @brief       TDG channel enable/disable function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 * @param[in]   Cmd: COMMON_ENABLE/COMMON_DISABLE
 *
 * @return      None
 *
 */
void Tdg_ChannelEnable(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                       const Common_ControlStateType Cmd);

/**
 * @brief       TDG INT mask/unmask function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 * @param[in]   IntMask: COMMON_MASK/COMMON_UNMASK.
 *
 * @return      None
 *
 * @note        According to the RM document, when the counter is in single loop mode, if a new
 *              trigger arrives before the end of the current counting period, it generates an
 *              error interrupt.
 *
 */
void Tdg_SetIntMask(const Tdg_IdType TdgId, const Tdg_IntType IntType,
                    const Common_IntMaskType IntMask);

/**
 * @brief       TDG clear INT status function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 *
 * @return      None
 *
 */
void Tdg_ClearInt(const Tdg_IdType TdgId, const Tdg_IntType IntType);

/**
 * @brief       TDG get INT status function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 *
 * @return      IntStatus
 *
 * @note        IntType: TDG_INT_ALL is invalid for this function.
 *
 */
Common_IntStatusType Tdg_GetIntStatus(const Tdg_IdType TdgId, const Tdg_IntType IntType);

/**
 * @brief       TDG set INT delay for channel delay output complete interrupt function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 * @param[in]   DelayVal: Delay output complete interrupt delay
 *
 * @return      None
 *
 */
void Tdg_SetIntDelayVal(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                        const uint16 DelayVal);

/**
 * @brief       TDG get delay output complete interrupt delay value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 *
 * @return      Delay value
 *
 */
uint16 Tdg_GetChannelIntDelayVal(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId);

/**
 * @brief       TDG delay output configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 * @param[in]   DoConfig: Config delay output
 *
 * @return      None
 *
 * @note        Please ensure that the cumulative delay output offset does not exceed the overflow
 *              limit. Please refer to the Reference Manual for more details.
 *
 */
void Tdg_DelayOuputConfig(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                          const Tdg_DelayOutputConfigType *const DoConfig);

/**
 * @brief       TDG get delay output offset value function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel id
 * @param[in]   DoId: Select delay output id
 *
 * @return      Delay value
 *
 */
uint16 Tdg_GetChannelOffsetVal(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId,
                               const Tdg_DelayOutputIdType DoId);

/**
 * @brief       Clear TDG channel delay output function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel
 *
 * @return      None
 *
 */
void Tdg_ClearChannelDelayOutput(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId);

/**
 * @brief       TDG channel delay output configuration function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   Config: Pointer to channel configure struct
 * @param[in]   Cmd: Channel COMMON_ENABLE/COMMON_DISABLE
 *
 * @return      None
 *
 */
void Tdg_ChannelDelayOutputConfig(const Tdg_IdType TdgId, const Tdg_ChannelConfigType *const Config,
                                  const Common_ControlStateType Cmd);

/**
 * @brief       TDG get interrupt delay configuration load complete status function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   ChannelId: Select channel type.
 *
 * @return      IntStatus
 *
 */
Common_IntStatusType Tdg_GetDelayStatus(const Tdg_IdType TdgId, const Tdg_ChannelIdType ChannelId);

/**
 * @brief       TDG get channel number function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Channel number
 *
 */
uint8 Tdg_GetChannelNum(const Tdg_IdType TdgId);

/**
 * @brief       TDG get delay output point function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 *
 * @return      Delay output point
 *
 */
uint8 Tdg_GetDelayOutputNum(const Tdg_IdType TdgId);

/**
 * @brief       TDG install INT callback function
 *
 * @param[in]   TdgId: Select the TDG ID: TDG0_ID, ...
 * @param[in]   IntType: Select interrupt type.
 * @param[in]   CbFun: callback function.
 *
 * @return      None
 *
 * @note        IntType: TDG_INT_ALL is invalid for this function.
 *
 */
void Tdg_InstallCallBackFunc(const Tdg_IdType TdgId, const Tdg_IntType IntType,
                             Isr_CbFuncType *const CbFun);

/** @} end of group Tdg_Public_FunctionDeclaration */

/** @} end of group TDG */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* TDG_DRV_H */
