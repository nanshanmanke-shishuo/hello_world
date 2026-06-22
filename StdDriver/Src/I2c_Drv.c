/**************************************************************************************************/
/**
 * @file      : I2c_Drv.c
 * @brief     : I2C module driver source file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "I2c_Drv.h"
#include "Clk_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup I2C
 *  @{
 */

/** @defgroup I2c_Private_MacroDefinition
 *  @{
 */

/**
 *  @brief I2C array limit declaration marco
 */
#define I2C_NUM_INT               (19UL)
#define I2C_MASTER_DIRECTION_READ (0x100U)
#define I2C_EIGHT_BIT_VALID       (0xFFU)
#define I2C_COMMAND_BIT           (9U)
#define I2C_VALUE_SEVEN           (7U)
#define I2C_SPEED_VALID           (0x3U)
#define I2C_NUMBER_13             (13U)
#define I2C_NUMBER_24             (24U)
#define I2C_NUMBER_25             (25U)
#define I2C_NUMBER_4              (4U)
/**
 * @brief Defines register write access unlock value
 */
#define I2C_DRV_REG_WRITE_ACCESS_UNLOCK (0x0U)

/**
 * @brief Defines register write access lock value
 */
#define I2C_DRV_REG_WRITE_ACCESS_LOCK (0x1U)
#define I2C_UNLOCK_KEY                (0x5AA50000U) /*!< I2C Unlock Key */

#define I2C_STD_SPEED_SPKLEN       (0x01U)       /*!< I2C standard speed spike suppression limit */
#define I2C_FAST_SPEED_SPKLEN      (0x01U)       /*!< I2C fast speed spike suppression limit */
#define I2C_FAST_PLUS_SPEED_SPKLEN (0x02U)       /*!< I2C fast plus speed spike suppression limit */
#define I2C_HIGH_SPEED_SPKLEN      (0x01U)       /*!< I2C high speed spike suppression limit */
#define I2C_HIGH_SPEED_SCL_HC      (0x00000006U) /*!< High speed I2C Clock SCL High Count  */
#define I2C_HIGH_SPEED_SCL_LC      (0x0000000BU) /*!< High speed I2C Clock SCL Low Count  */

#define I2C_STD_SPEED_BITRATE       (100000U)  /*!< I2C standard speed mode bitrate */
#define I2C_FAST_SPEED_BITRATE      (400000U)  /*!< I2C fast speed mode bitrate */
#define I2C_FAST_PLUS_SPEED_BITRATE (1000000U) /*!< I2C fast plus speed mode bitrate */

#define I2C_STD_SPEED_MIN_FREQ                                                                     \
    (2700000U) /*!< I2C standard speed mode minimum functional                                     \
                     clock frequency*/
#define I2C_FAST_SPEED_MIN_FREQ                                                                    \
    (12000000U) /*!< I2C fast speed mode minimum functional                                        \
                      clock frequency*/
#define I2C_FAST_PLUS_SPEED_MIN_FREQ                                                               \
    (32000000U) /*!< I2C fast plus speed mode minimum functional                                   \
                      clock frequency*/
#define I2C_HIGH_SPEED_MIN_FREQ                                                                    \
    (51000000U) /*!< I2C high speed mode minimum functional                                        \
                      clock frequency*/

/** @} end of group I2c_Private_MacroDefinition*/

/** @defgroup I2c_Private_TypeDefinition
 * @{
 */

/** @} end of group I2c_Private_TypeDefinition */

/** @defgroup I2c_Private_VariableDefinition
 *  @{
 */

static Reg_I2c_BfType *const I2c_RegBfPtr[I2C_INSTANCE_NUM] = {(Reg_I2c_BfType *)I2C0_BASE_ADDR
#if (I2C_INSTANCE_NUM > 1U)
                                                               ,
                                                               (Reg_I2c_BfType *)I2C1_BASE_ADDR,
                                                               (Reg_I2c_BfType *)I2C2_BASE_ADDR,
                                                               (Reg_I2c_BfType *)I2C3_BASE_ADDR
#endif
};

static Reg_I2c_WType *const I2c_RegWPtr[I2C_INSTANCE_NUM] = {(Reg_I2c_WType *)I2C0_BASE_ADDR
#if (I2C_INSTANCE_NUM > 1U)
                                                             ,
                                                             (Reg_I2c_WType *)I2C1_BASE_ADDR,
                                                             (Reg_I2c_WType *)I2C2_BASE_ADDR,
                                                             (Reg_I2c_WType *)I2C3_BASE_ADDR
#endif
};

/**
 *  @brief I2C ISR callback function pointer array
 */
static Isr_CbFuncType *I2c_IsrCb[I2C_INSTANCE_NUM][I2C_INT_ALL] = {
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
#if (I2C_INSTANCE_NUM > 1U)
    ,
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#endif
};

/**
 *  @brief I2C interrupt enable array
 */
static const uint32 I2c_IntEnableTable[I2C_NUM_INT] = {
    0x00000001U, /*!< I2C_INT_GEN_CALL */
    0x00000002U, /*!< I2C_INT_TX_OVER */
    0x00000004U, /*!< I2C_INT_ERROR_ABORT */
    0x00000008U, /*!< I2C_INT_ACTIVITY */
    0x00000010U, /*!< I2C_INT_STOP_DET */
    0x00000020U, /*!< I2C_INT_START_DET */
    0x00000040U, /*!< I2C_INT_SLV_ADDR2_MATCH */
    0x00000080U, /*!< I2C_INT_SLV_ADDR1_MATCH */
    0x00000100U, /*!< I2C_INT_SLV_ADDR0_MATCH */
    0x00400000U, /*!< I2C_INT_RD_REQ */
    0x00800000U, /*!< I2C_INT_RX_DONE */
    0x01000000U, /*!< I2C_INT_RX_UNDER */
    0x02000000U, /*!< I2C_INT_RX_OVER */
    0x04000000U, /*!< I2C_INT_RESTART_DET */
    0x08000000U, /*!< I2C_INT_SCL_STUCK_AT_LOW */
    0x10000000U, /*!< I2C_INT_SDA_STUCK_AT_LOW */
    0x40000000U, /*!< I2C_INT_RX_FULL */
    0x80000000U, /*!< I2C_INT_TX_EMPTY */
    0xDFC001FFU  /*!< I2C_INT_ALL */
};

/** @} end of group I2c_Private_VariableDefinition */

/** @defgroup I2c_Global_VariableDefinition
 * @{
 */

/** @} end of group I2c_Global_VariableDefinition */

/** @defgroup I2c_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean I2c_UnlockRegAccess(const I2c_IdType I2cId);

LOCAL_INLINE void I2c_LockRegAccess(const I2c_IdType I2cId, const boolean SavedUnlockResult);

static Common_ResultStatusType I2c_CalcDefaultSclTiming(const I2c_IdType            I2cId,
                                                        const I2c_ConfigType *const I2cConfigStruct,
                                                        I2c_SclTimingType *const SclTimingConfig);
static void                    I2c_IntHandler(const I2c_IdType I2cId);
void                           I2c0_DriverIrqHandler(void);
#if (I2C_INSTANCE_NUM > 1U)
void I2c1_DriverIrqHandler(void);
void I2c2_DriverIrqHandler(void);
void I2c3_DriverIrqHandler(void);
#endif
/** @} end of group I2c_Private_FunctionDeclaration */

/** @defgroup I2c_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     This function unlocks I2C registers if write access is not allowed.
 *
 * @param[in] I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean I2c_UnlockRegAccess(const I2c_IdType I2cId)
{
    const Reg_I2c_BfType *const I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    Reg_I2c_WType *const        I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    boolean Ret = FALSE;

    /* check if write access of I2C register is locked or not */
    if (I2C_DRV_REG_WRITE_ACCESS_UNLOCK != (uint32)I2cRegBfPtr->I2C_LOCK_REG.LOCK)
    {
        /* unlock write access */
        I2cRegWPtr->I2C_LOCK_REG = I2C_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of I2C registers.
 *
 * @param[in] I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void I2c_LockRegAccess(const I2c_IdType I2cId, const boolean SavedUnlockResult)
{
    Reg_I2c_BfType *const I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        I2cRegBfPtr->I2C_LOCK_REG.LOCK = I2C_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Calculate default SCL timing configuration.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cConfigStruct: Pointer to a I2C configuration structure.
 * @param[out] SclTimingConfig: Pointer to stucture to store calculated SCL timing configuration.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Calculate default SCL timing configuration successfully.
 * @retval     COMMON_ERR:  The functional clock does not match with given speed mode on default
 *                          data transfer rate.
 */
static Common_ResultStatusType I2c_CalcDefaultSclTiming(const I2c_IdType            I2cId,
                                                        const I2c_ConfigType *const I2cConfigStruct,
                                                        I2c_SclTimingType *const    SclTimingConfig)
{
    uint32                  ClkFreq;
    uint32                  FuncClkCycles;
    uint32                  ActualLowCycles;
    uint32                  ActualHighCycles;
    Common_ResultStatusType ReturnValue = COMMON_SUCC;
    const Clk_ModuleType    Clk[I2C_INSTANCE_NUM] = {CLK_I2C0
#if (I2C_INSTANCE_NUM > 1U)
                                                  ,
                                                  CLK_I2C1, CLK_I2C2, CLK_I2C3
#endif
    };

    COMMON_ASSERT((I2cConfigStruct) != NULL_PTR);
    COMMON_ASSERT((SclTimingConfig) != NULL_PTR);
    ClkFreq = Clk_GetClkFreq(Clk[I2cId], I2cConfigStruct->OscFreq);

    SclTimingConfig->SpeedMode = I2cConfigStruct->SpeedMode;
    switch (I2cConfigStruct->SpeedMode)
    {
        case I2C_SPEED_STANDARD:
            if (ClkFreq >= I2C_STD_SPEED_MIN_FREQ)
            {
                /* Configure to 50% duty cycle, which satisfy minimum SCL low period time(4.7us)
                   of I2C specification.
                   If number of I2C functional clock cycles in one SCL cycle is even number, then
                   configure SCL actual low phase equals SCL actual high phase.
                   If it is odd number, then configure SCL actual low phase equals
                   SCL actual high phase - 1 to satisfy minimum HCNT value limit*/
                SclTimingConfig->HighCount =
                    (uint16)((((ClkFreq / I2C_STD_SPEED_BITRATE) + 1U) >> 1U) -
                             I2C_STD_SPEED_SPKLEN - I2C_VALUE_SEVEN);
                SclTimingConfig->LowCount =
                    (uint16)(((ClkFreq / I2C_STD_SPEED_BITRATE) >> 1U) - 1U);
                SclTimingConfig->SpikeCount = I2C_STD_SPEED_SPKLEN;
            }
            else
            {
                ReturnValue = COMMON_ERR;
            }
            break;

        case I2C_SPEED_FAST:
            if (ClkFreq >= I2C_FAST_SPEED_MIN_FREQ)
            {
                FuncClkCycles = ClkFreq / I2C_FAST_SPEED_BITRATE;
                /* Configure low count to satisfy minimum SCL low period time(1.3us)
                   of I2C specification, Round up*/
                ActualLowCycles = (((FuncClkCycles)*I2C_NUMBER_13) + I2C_NUMBER_24) / I2C_NUMBER_25;
                ActualHighCycles = FuncClkCycles - ActualLowCycles;
                SclTimingConfig->HighCount =
                    (uint16)(ActualHighCycles - I2C_FAST_SPEED_SPKLEN - I2C_VALUE_SEVEN);
                SclTimingConfig->LowCount = (uint16)(ActualLowCycles - 1U);
                SclTimingConfig->SpikeCount = I2C_FAST_SPEED_SPKLEN;
            }
            else
            {
                ReturnValue = COMMON_ERR;
            }
            break;

        case I2C_SPEED_HIGH:
            if (ClkFreq >= I2C_HIGH_SPEED_MIN_FREQ)
            {
                /* configure fixed value since high speed mode is only supported
                   when SPLL or FRO64M is selected as I2C functional clock. */
                SclTimingConfig->HighCount = I2C_HIGH_SPEED_SCL_HC;
                SclTimingConfig->LowCount = I2C_HIGH_SPEED_SCL_LC;
                SclTimingConfig->SpikeCount = I2C_HIGH_SPEED_SPKLEN;
            }
            else
            {
                ReturnValue = COMMON_ERR;
            }
            break;

        case I2C_SPEED_FAST_PLUS:
            if (ClkFreq >= I2C_FAST_PLUS_SPEED_MIN_FREQ)
            {
                /* Configure to 50% duty cycle, which satisfy minimum SCL low period time(0.5us)
                   of I2C specification. */
                SclTimingConfig->HighCount =
                    (uint16)(((ClkFreq / I2C_FAST_PLUS_SPEED_BITRATE) >> 1U) -
                             I2C_FAST_PLUS_SPEED_SPKLEN - I2C_VALUE_SEVEN);
                SclTimingConfig->LowCount =
                    (uint16)((((ClkFreq / I2C_FAST_PLUS_SPEED_BITRATE) + 1U) >> 1U) - 1U);
                SclTimingConfig->SpikeCount = I2C_FAST_PLUS_SPEED_SPKLEN;
            }
            else
            {
                ReturnValue = COMMON_ERR;
            }
            break;

        default:
            ReturnValue = COMMON_ERR;
            break;
    }

    return ReturnValue;
}

/**
 * @brief      I2C interrupt handle.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
static void I2c_IntHandler(const I2c_IdType I2cId)
{
    boolean              GlobalUnlockResult;
    uint32               IntStatus;
    uint32               IntIndex;
    I2c_IntType          IntType;
    Reg_I2c_WType *const I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    /* Interrupt Handling Table */
    const I2c_IntType I2cIntOrderTable[I2C_INT_ALL] = {
        I2C_INT_GEN_CALL,         I2C_INT_TX_OVER,          I2C_INT_ERROR_ABORT,
        I2C_INT_ACTIVITY,         I2C_INT_START_DET,        I2C_INT_RESTART_DET,
        I2C_INT_SLV_ADDR2_MATCH,  I2C_INT_SLV_ADDR1_MATCH,  I2C_INT_SLV_ADDR0_MATCH,
        I2C_INT_TX_EMPTY,         I2C_INT_RD_REQ,           I2C_INT_RX_FULL,
        I2C_INT_RX_DONE,          I2C_INT_RX_UNDER,         I2C_INT_RX_OVER,
        I2C_INT_SCL_STUCK_AT_LOW, I2C_INT_SDA_STUCK_AT_LOW, I2C_INT_STOP_DET};

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    /* Read the interrupt status */
    IntStatus = I2cRegWPtr->I2C_STATUS0;
    /* get status */
    IntStatus &= I2cRegWPtr->I2C_INT_ENABLE;
    /* Clear the interrupt status */
    I2cRegWPtr->I2C_STATUS0 = IntStatus;

    for (IntIndex = (uint32)0U; IntIndex < (uint32)I2C_INT_ALL; IntIndex++)
    {
        IntType = I2cIntOrderTable[IntIndex];

        if ((IntStatus & I2c_IntEnableTable[IntType]) != 0U)
        {
            if (I2c_IsrCb[I2cId][IntType] != NULL_PTR)
            {
                I2c_IsrCb[I2cId][IntType]();
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
    }
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

/**
 * @brief  I2C0 interrupt function.
 *
 * @param  none
 *
 * @return none
 *
 */
void I2c0_DriverIrqHandler(void)
{
    I2c_IntHandler(I2C_ID_0);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#if (I2C_INSTANCE_NUM > 1U)
/**
 * @brief  I2C1 interrupt function.
 *
 * @param  none
 *
 * @return none
 *
 */
void I2c1_DriverIrqHandler(void)
{
    I2c_IntHandler(I2C_ID_1);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  I2C2 interrupt function.
 *
 * @param  none
 *
 * @return none
 *
 */
void I2c2_DriverIrqHandler(void)
{
    I2c_IntHandler(I2C_ID_2);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
/**
 * @brief  I2C3 interrupt function.
 *
 * @param  none
 *
 * @return none
 *
 */
void I2c3_DriverIrqHandler(void)
{
    I2c_IntHandler(I2C_ID_3);
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif
/** @} end of group I2c_Private_FunctionDefinition */

/** @defgroup I2c_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Install call back function.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  IntType:  Specified interrupt type. I2C_INT_ALL is invalid.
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
 * @param[in]  CbFun: Pointer to callback function.
 *
 * @return none
 *
 */
void I2c_InstallCallBackFunc(const I2c_IdType I2cId, const I2c_IntType IntType,
                             Isr_CbFuncType *const CbFun)
{
    if ((IntType < I2C_INT_ALL) && ((uint32)I2cId < I2C_INSTANCE_NUM))
    {
        I2c_IsrCb[I2cId][IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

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
                                 const I2c_ConfigType *const I2cConfigStruct)
{
    uint32                  I2cEnableBit;
    I2c_SclTimingType       DefaultSclTimingConfig;
    Common_ResultStatusType ReturnValue = COMMON_SUCC;
    Reg_I2c_BfType         *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT((I2cConfigStruct) != NULL_PTR);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;

    if (I2C_DEFAULT_SCL_TIMING_CONFIG == I2cConfigStruct->SclTimingSel)
    {
        ReturnValue = I2c_CalcDefaultSclTiming(I2cId, I2cConfigStruct, &DefaultSclTimingConfig);
        if (COMMON_SUCC == ReturnValue)
        {
            ReturnValue = I2c_ConfigSclTiming(I2cId, &DefaultSclTimingConfig);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }

    if (0U == I2cEnableBit)
    {
        (void)I2c_UnlockRegAccess(I2cId);
        /* Set the I2C master or slave mode */
        if (I2C_MASTER == I2cConfigStruct->MasterSlaveMode)
        {
            /* Disable slave */
            I2cRegBfPtr->I2C_CONFIG1.SLAVE_MODE_DIS = 1U;
            /* Enable master */
            I2cRegBfPtr->I2C_CONFIG1.MASTER_MODE_EN = 1U;
            /* Set I2C start its transfer in 7 or 10 bits address mode */
            I2cRegBfPtr->I2C_CONFIG1.MASTER_10BIT_ADDR_SEL = (uint32)(I2cConfigStruct->AddrBitMode);
            /* Set whether RESTART conditions may be sent */
            I2cRegBfPtr->I2C_CONFIG1.MASTER_RESTART_EN =
                ((COMMON_ENABLE == I2cConfigStruct->Restart) ? 1UL : 0UL);
            I2cRegBfPtr->I2C_DEST_ADDR.DEST_ADDR = I2cConfigStruct->DestinationAddr;
        }
        else
        {
            /* Enable slave */
            I2cRegBfPtr->I2C_CONFIG1.SLAVE_MODE_DIS = 0U;
            /* Disable master */
            I2cRegBfPtr->I2C_CONFIG1.MASTER_MODE_EN = 0U;
            /* Set I2C slave address mode */
            I2cRegBfPtr->I2C_CONFIG1.SLAVE_10BIT_ADDR_SEL = (uint32)(I2cConfigStruct->AddrBitMode);
            /* Set I2C slave address */
            I2cRegBfPtr->I2C_SLAVE_ADDR.SLV_ADDR = I2cConfigStruct->OwnSlaveAddr0;
            I2cRegBfPtr->I2C_SLAVE_ADDR1.SLAVE_ADDR1 = I2cConfigStruct->OwnSlaveAddr1;
            I2cRegBfPtr->I2C_SLAVE_ADDR2.SLAVE_ADDR2 = I2cConfigStruct->OwnSlaveAddr2;
        }
        /* lock I2C registers */
        I2c_LockRegAccess(I2cId, TRUE);
    }
    else
    {
        ReturnValue = COMMON_ERR;
    }

    return ReturnValue;
}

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
                                            const I2c_SclTimingType *const SclTimingConfig)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_SUCC;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT((SclTimingConfig) != NULL_PTR);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;

    if (0U == I2cEnableBit)
    {
        /* Set the I2C speed mode */
        I2cRegBfPtr->I2C_CONFIG1.SPEED_SEL =
            ((uint32)(SclTimingConfig->SpeedMode)) & I2C_SPEED_VALID;
        switch (SclTimingConfig->SpeedMode)
        {
            case I2C_SPEED_STANDARD:
                I2cRegBfPtr->I2C_STD_SCL_HCNT.STD_SCL_HCNT = SclTimingConfig->HighCount;
                I2cRegBfPtr->I2C_STD_SCL_LCNT.STD_SCL_LCNT = SclTimingConfig->LowCount;
                I2cRegBfPtr->I2C_FSTD_SPKCNT.FSTD_SPKLEN = SclTimingConfig->SpikeCount;
                break;

            case I2C_SPEED_FAST:
            case I2C_SPEED_FAST_PLUS:
                I2cRegBfPtr->I2C_FST_SCL_HCNT.FST_SCL_HCNT = SclTimingConfig->HighCount;
                I2cRegBfPtr->I2C_FST_SCL_LCNT.FST_SCL_LCNT = SclTimingConfig->LowCount;
                I2cRegBfPtr->I2C_FSTD_SPKCNT.FSTD_SPKLEN = SclTimingConfig->SpikeCount;
                break;

            case I2C_SPEED_HIGH:
                I2cRegBfPtr->I2C_HS_SCL_HCNT.HS_SCL_HCNT = SclTimingConfig->HighCount;
                I2cRegBfPtr->I2C_HS_SCL_LCNT.HS_SCL_LCNT = SclTimingConfig->LowCount;
                I2cRegBfPtr->I2C_HS_SPKCNT.HS_SPKLEN = SclTimingConfig->SpikeCount;
                break;

            default:
                ReturnValue = COMMON_ERR;
                break;
        }
    }
    else
    {
        ReturnValue = COMMON_ERR;
    }

    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
    return ReturnValue;
}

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
Common_ResultStatusType I2c_SetTargetAddr(const I2c_IdType I2cId, const uint32 TargetAddr)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);
        /* Set the target address */
        I2cRegBfPtr->I2C_DEST_ADDR.DEST_ADDR = TargetAddr;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
Common_ResultStatusType I2c_SetMasterModeCodeAddr(const I2c_IdType I2cId, const uint32 Value)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT(Value <= I2C_VALUE_SEVEN);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);
        /* Set the Value of the I2C high speed mode master code */
        I2cRegBfPtr->I2C_CONFIG0.H_MCODE = Value;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
                          const I2c_StopDetAddressedType StopDetAddressedType)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);
        I2cRegBfPtr->I2C_CONFIG1.SLAVE_STOP_DET_EN = (uint32)StopDetAddressedType;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
                                               const I2c_StopDetActiveType StopDetMstActiveType)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_CONFIG1.MASTER_STOP_DET_EN = (uint32)StopDetMstActiveType;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
                                          const Common_ControlStateType NewState)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_CONFIG1.HOLD_EN_RXFIFO_FULL = (uint32)NewState;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

/**
 * @brief      Initializes the I2C DMA.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  I2cDmaConfig: Pointer to a I2C DMA configuration structure.
 *
 * @return     none
 *
 */
void I2c_ConfigDma(const I2c_IdType I2cId, const I2c_DmaConfigType *const I2cDmaConfig)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT((I2cDmaConfig) != NULL_PTR);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    /* Set Transmit data level */
    I2cRegBfPtr->I2C_DMA_CTRL.DMA_TXFIFO_WATERMARK = I2cDmaConfig->I2cDmaTransmitReqLevel;
    /* Set Receive data level */
    I2cRegBfPtr->I2C_DMA_CTRL.DMA_RXFIFO_WATERMARK = I2cDmaConfig->I2cDmaRecvReqLevel;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
                   const Common_ControlStateType RcvDmaCtrl)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    /* Enable/Disable the I2C DMA transmit function */
    I2cRegBfPtr->I2C_DMA_CTRL.TXFIFO_DMA_EN = (uint32)TransmitDmaCtrl;
    /* Enable/Disable the I2C DMA receive function */
    I2cRegBfPtr->I2C_DMA_CTRL.RXFIFO_DMA_EN = (uint32)RcvDmaCtrl;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
                                             const I2c_SdaHoldTimeType *const I2cSdaTxHoldTime)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT((I2cSdaTxHoldTime) != NULL_PTR);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;

    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_SDA_HOLD_TIMING.SDA_TX_HOLD_TIMING = I2cSdaTxHoldTime->SdaTransmitHoldTime;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
                                             const I2c_SdaHoldTimeType *const I2cSdaRxHoldTime)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT((I2cSdaRxHoldTime) != NULL_PTR);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;

    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_SDA_HOLD_TIMING.SDA_RX_HOLD_TIMING = I2cSdaRxHoldTime->SdaReceiveHoldTime;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
Common_ResultStatusType I2c_SetSclHoldLowTimeout(const I2c_IdType I2cId, const uint32 TimeOut)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_SCL_LOW_TIMEOUT.SCL_LOW_TIMEOUT = TimeOut;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
Common_ResultStatusType I2c_SetSdaHoldLowTimeout(const I2c_IdType I2cId, const uint32 TimeOut)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_SDA_LOW_TIMEOUT.SDA_LOW_TIMEOUT = TimeOut;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

/**
 * @brief      Enable I2C.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
void I2c_Enable(const I2c_IdType I2cId)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    /* Enable the I2C */
    I2cRegBfPtr->I2C_CONFIG0.MODULE_EN = 1U;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

/**
 * @brief      Disable I2C.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
void I2c_Disable(const I2c_IdType I2cId)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    /* Disable the I2C */
    I2cRegBfPtr->I2C_CONFIG0.MODULE_EN = 0U;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
void I2c_EnableRecoverMstBus(const I2c_IdType I2cId, const Common_ControlStateType NewState)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    I2cRegBfPtr->I2C_CONFIG0.BUS_RECOVER_EN = (uint32)NewState;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
void I2c_EnableRecoverSda(const I2c_IdType I2cId, const Common_ControlStateType NewState)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    I2cRegBfPtr->I2C_CONFIG0.SDA_RECOVER_EN = (uint32)NewState;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
void I2c_EnableBlockMasterTx(const I2c_IdType I2cId, const Common_ControlStateType NewState)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    I2cRegBfPtr->I2C_CONFIG0.MASTER_BLK_TXFIFO = (uint32)NewState;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
void I2c_EnableMasterTxAbort(const I2c_IdType I2cId, const Common_ControlStateType NewState)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    I2cRegBfPtr->I2C_CONFIG0.MASTER_ABORT = (uint32)NewState;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

/**
 * @brief      Configure the FIFO threshold level.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  FifoConfig: Pointer to FIFO type structure.
 *
 * @return     none
 *
 */
void I2c_ConfigFifo(const I2c_IdType I2cId, const I2c_FifoConfigType *const FifoConfig)
{

    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT((FifoConfig) != NULL_PTR);
    COMMON_ASSERT((FifoConfig->RecvFifoThr) < I2C_NUMBER_4);
    COMMON_ASSERT((FifoConfig->TransmitFifoThr) < I2C_NUMBER_4);

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    /* Set Receive FIFO threshold level */
    I2cRegBfPtr->I2C_RXFIFO_WATER_MARK.RXFIFO_WATER_MARK = FifoConfig->RecvFifoThr;
    /* Set Transmit FIFO threshold level */
    I2cRegBfPtr->I2C_TXFIFO_WATER_MARK.TXFIFO_WATER_MARK = FifoConfig->TransmitFifoThr;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

/**
 * @brief      Get transmit FIFO level.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The number of valid data entries in the transmit FIFO memory.
 *
 */
uint32 I2c_GetTxFifoLevel(const I2c_IdType I2cId)
{
    const Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    return (uint32)(I2cRegBfPtr->I2C_TX_FIFO_CNT.TX_FIFO_CNT);
}

/**
 * @brief      Get receive FIFO level.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The number of valid data entries in the receive FIFO memory.
 *
 */
uint32 I2c_GetRxFifoLevel(const I2c_IdType I2cId)
{
    const Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    return (uint32)(I2cRegBfPtr->I2C_RX_FIFO_CNT.RX_FIFO_CNT);
}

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
                                            const I2c_MstCmdSelectType TransAddrType)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        I2cRegBfPtr->I2C_DEST_ADDR.MASTER_CMD_SEL = (uint32)TransAddrType;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
                                                 const Common_ControlStateType NewState)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);
        /* Set general call ACK function */
        I2cRegBfPtr->I2C_CONFIG0.SLAVE_ACK_GENCALL = (uint32)NewState;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

/**
 * @brief      Generate a NACK for the data part of a transfer when i2c is
 *             acting as a slave receiver.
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
                                                       const I2c_GenSlvDataNackType GenNack)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        /* Generate a NACK for the data part of a transfer */
        I2cRegBfPtr->I2C_CONFIG0.SLAVE_NACK = (uint32)GenNack;
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

/**
 * @brief      Send one byte when I2C as a master.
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
                        const uint8 Data)
{
    Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    /* Send one byte */
    I2cRegWPtr->I2C_COMMAND_DATA =
        ((uint32)(RestartStopType) << I2C_COMMAND_BIT) | (((uint32)Data));
}

/**
 * @brief      Send one byte when I2C as a slave.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 * @param[in]  Data: The data to be send.
 *
 * @return     none
 *
 */
void I2c_SlaveSendByte(const I2c_IdType I2cId, const uint8 Data)
{
    Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    /* Send one byte */
    I2cRegWPtr->I2C_COMMAND_DATA = ((uint32)Data);
}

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
void I2c_MasterReadCmd(const I2c_IdType I2cId, const I2c_RestartStopType RestartStopType)
{
    Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    /* Set read command */
    I2cRegWPtr->I2C_COMMAND_DATA =
        ((uint32)(RestartStopType) << I2C_COMMAND_BIT) | I2C_MASTER_DIRECTION_READ;
}

/**
 * @brief      I2C read one byte.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The received data
 *
 */
uint8 I2c_ReceiveByte(const I2c_IdType I2cId)
{
    const Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    /* Read one byte */
    return ((uint8)(I2cRegWPtr->I2C_COMMAND_DATA & I2C_EIGHT_BIT_VALID));
}

/**
 * @brief      Set sda setup time when I2C is acting as a slave transmitter.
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
Common_ResultStatusType I2c_SetSdaSetupTime(const I2c_IdType I2cId, const uint8 Length)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if ((0U == I2cEnableBit) && ((uint32)Length > 1U))
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

        /* SDA setup time */
        I2cRegBfPtr->I2C_SDA_SETUP_TIMING.SDA_SETUP_TIMING = ((uint32)Length);
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
                 const Common_ControlStateType NewState)
{
    boolean        GlobalUnlockResult;
    Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    if (COMMON_DISABLE == NewState)
    {
        I2cRegWPtr->I2C_INT_ENABLE &= (~I2c_IntEnableTable[IntType]);
    }
    else
    {
        I2cRegWPtr->I2C_INT_ENABLE |= I2c_IntEnableTable[IntType];
    }

    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
Common_FlagStatusType I2c_GetIntStatus(const I2c_IdType I2cId, const I2c_IntType IntType)
{

    const uint32         I2cIntTable[I2C_INT_ALL] = {0U,  1U,  2U,  3U,  4U,  5U,  6U,  7U,  8U,
                                                     22U, 23U, 24U, 25U, 26U, 27U, 28U, 30U, 31U};
    uint32               IntBitStatus;
    const Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    COMMON_ASSERT((uint32)(IntType) < (uint32)I2C_INT_ALL);

    IntBitStatus = (((I2cRegWPtr->I2C_STATUS0) & ((uint32)0x01U << (uint32)I2cIntTable[IntType])) >>
                    (uint32)I2cIntTable[IntType]);

    return (Common_FlagStatusType)IntBitStatus;
}

/**
 * @brief      Check whether error status flag is set or not.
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
                                         const I2c_ErrorStatusType ErrorType)
{
    uint32               BitStatus;
    const Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    BitStatus = (((I2cRegWPtr->I2C_ERROR_STATUS) & ((uint32)0x01U << (uint32)ErrorType)) >>
                 (uint32)ErrorType);
    return (Common_FlagStatusType)BitStatus;
}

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
void I2c_ClearInt(const I2c_IdType I2cId, const I2c_IntType IntType)
{
    boolean        GlobalUnlockResult;
    Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    I2cRegWPtr->I2C_STATUS0 = I2c_IntEnableTable[IntType];
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

/**
 * @brief      Clear all error status.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     none
 *
 */
void I2c_ClearAllErrorStatus(const I2c_IdType I2cId)
{
    const Reg_I2c_BfType *I2cRegBfPtr;
    volatile uint32       DummyData;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    /* Dummy read to clear all error status */
    DummyData = I2cRegBfPtr->I2C_RD_CLR_ERR_STATUS.CLR_ERR;
    (void)DummyData;
}

/**
 * @brief      The number of Tx FIFO data Master-Transmitter commands that
 *             are flushed due to ERROR_ABORT or SlaveTransmitter interrupt.
 *
 * @param[in]  I2cId: Select the I2C port, should be I2C_ID_0, I2C_ID_1, I2C_ID_2, I2C_ID_3.
 *
 * @return     The error flush count.
 *
 */
uint32 I2c_GetErrorFlushCount(const I2c_IdType I2cId)
{
    const Reg_I2c_BfType *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);

    return (uint32)I2cRegBfPtr->I2C_ERROR_STATUS.ERR_TXFIFO_FLUSH_CNT;
}

/**
 * @brief      Check whether status flag is set or not for given status type.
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
Common_FlagStatusType I2c_GetStatus(const I2c_IdType I2cId, const I2c_StatusType StatusType)
{
    uint32               BitStatus;
    const Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);
    BitStatus =
        (((I2cRegWPtr->I2C_STATUS1) & ((uint32)0x01U << (uint32)StatusType)) >> (uint32)StatusType);
    return (Common_FlagStatusType)BitStatus;
}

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
                                                  const Common_ControlStateType NewState)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2cEnableBit;
    Common_ResultStatusType ReturnValue = COMMON_ERR;
    Reg_I2c_BfType         *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    I2cEnableBit = I2cRegBfPtr->I2C_CONFIG0.MODULE_EN;
    if (0U == I2cEnableBit)
    {
        GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);
        if (COMMON_ENABLE == NewState)
        {
            I2cRegBfPtr->I2C_CONFIG1.M_BURST_RD_EN = 1U;
        }
        else
        {
            I2cRegBfPtr->I2C_CONFIG1.M_BURST_RD_EN = 0U;
        }
        I2c_LockRegAccess(I2cId, GlobalUnlockResult);
        ReturnValue = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return ReturnValue;
}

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
void I2c_MasterBurstReadCmd(const I2c_IdType I2cId, const uint32 ByteNum)
{
    Reg_I2c_WType *I2cRegWPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));
    COMMON_ASSERT(((uint32)ByteNum <= I2C_EIGHT_BIT_VALID));
    I2cRegWPtr = (Reg_I2c_WType *)(I2c_RegWPtr[I2cId]);

    /* Set read command */
    I2cRegWPtr->I2C_COMMAND_DATA = I2C_MASTER_DIRECTION_READ | (ByteNum & I2C_EIGHT_BIT_VALID);
}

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
void I2c_EnableWorkDurStopMode(const I2c_IdType I2cId, const Common_ControlStateType NewState)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;

    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    I2cRegBfPtr->I2C_CONFIG0.STOP_EN = (uint32)NewState;
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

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
void I2c_ResetFifo(const I2c_IdType I2cId, const I2c_ResetFifoType I2cResetFifoType)
{
    boolean         GlobalUnlockResult;
    Reg_I2c_BfType *I2cRegBfPtr;
    COMMON_ASSERT(((uint32)I2cId < I2C_INSTANCE_NUM));

    I2cRegBfPtr = (Reg_I2c_BfType *)(I2c_RegBfPtr[I2cId]);
    GlobalUnlockResult = I2c_UnlockRegAccess(I2cId);

    if (I2C_RESET_GLOBAL == I2cResetFifoType)
    {
        I2cRegBfPtr->I2C_CONFIG0.FIFO_GLOBAL_RESET = 1U;
        I2cRegBfPtr->I2C_CONFIG0.FIFO_GLOBAL_RESET = 0U;
    }
    else if (I2C_RESET_TXFIFO == I2cResetFifoType)
    {
        I2cRegBfPtr->I2C_CONFIG0.TXFIFO_RESET = 1U;
        I2cRegBfPtr->I2C_CONFIG0.TXFIFO_RESET = 0U;
    }
    else if (I2C_RESET_RXFIFO == I2cResetFifoType)
    {
        I2cRegBfPtr->I2C_CONFIG0.RXFIFO_RESET = 1U;
        I2cRegBfPtr->I2C_CONFIG0.RXFIFO_RESET = 0U;
    }
    else
    {
        /* Do Nothing */
    }
    I2c_LockRegAccess(I2cId, GlobalUnlockResult);
}

/** @} end of group I2c_Public_FunctionDefinition */

/** @} end of group I2C */

/** @} end of group Z20K148MS_Peripheral_Driver */
