/**************************************************************************************************/
/**
 * @file      : I2s_Drv.c
 * @brief     : I2S module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "I2s_drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup I2S
 *  @{
 */

/** @defgroup I2s_Private_MacroDefinition
 *  @{
 */
#define I2S_FOUR_BIT_VALID                    (0xFU)
#define I2S_NUM_FOUR                          (4U)
#define I2S_NUM_THREE                         (3U)
#define I2S_NUM_SHIFT_SIX                     (6U)
#define I2S_TDM_MASK_STATUS_NUM               (uint32)(0x30FFU)
#define I2S_TDM_MASK_RX_RESOLUTION_STATUS_NUM (uint32)(0x30F8U)
#define I2S_TDM_MASK_TX_RESOLUTION_STATUS_NUM (uint32)(0x30C7U)
#define I2S_TDM_MASK_DMA_EN_STATUS_NUM        (uint32)(0x30BFU)

/**
 *  @brief I2S array limit declaration marco
 */
#define I2S_TDM_NUM_INT_MASK   (5U)
#define I2S_TDM_NUM_INT_STATUS (5U)

/**
 * @brief Defines register write access unlock value
 */
#define I2S_DRV_REG_WRITE_ACCESS_UNLOCK (0U)

/**
 * @brief Defines register write access lock value
 */
#define I2S_DRV_REG_WRITE_ACCESS_LOCK (1U)
#define I2S_UNLOCK_KEY                (0x5AA50000U) /*!< I2S Unlock Key */

/** @} end of group I2s_Private_MacroDefinition*/

/** @defgroup I2s_Private_TypeDefinition
 * @{
 */

/** @} end of group I2s_Private_TypeDefinition */

/** @defgroup I2s_Private_VariableDefinition
 *  @{
 */
static uint32 I2s_TdmIntMaskStatus[I2S_INSTANCE_NUM] = {0U, 0U};

static const uint32 I2s_TdmIntStatusTable[I2S_TDM_NUM_INT_STATUS] = {
    0x00000100U, /*!< TDM TxFIFO empty interrupt */
    0x00000200U, /*!< TDM RxFIFO data available interrupt */
    0x00000400U, /*!< TDM TxFIFO error interrupt*/
    0x00000800U, /*!< TDM RxFIFO error interrupt*/
    0x00000F00U  /*!< TDM all interrupt*/
};

static const uint32 I2s_TdmIntMaskTable[I2S_TDM_NUM_INT_MASK] = {
    0x00000080U, /*!< TDM TxFIFO empty interrupt */
    0x00000080U, /*!< TDM RxFIFO available interrupt */
    0x00001000U, /*!< TDM TxFIFO error interrupt */
    0x00002000U, /*!< TDM RxFIFO error interrupt*/
    0x00003080U  /*!< TDM all interrupt*/
};

/**
 *  @brief I2S instance address array
 */
static Reg_I2s_BfType *const I2s_RegBfPtr[I2S_INSTANCE_NUM] = {(Reg_I2s_BfType *)I2S0_BASE_ADDR,
                                                               (Reg_I2s_BfType *)I2S1_BASE_ADDR};

static Reg_I2s_WType *const I2s_RegWPtr[I2S_INSTANCE_NUM] = {(Reg_I2s_WType *)I2S0_BASE_ADDR,
                                                             (Reg_I2s_WType *)I2S1_BASE_ADDR};

/**
 *  @brief I2S IRQHandler callback function pointer array
 */
static Isr_CbFuncType *I2s_IsrCbFunc[I2S_INSTANCE_NUM][I2S_CHANNEL_NUM][I2S_INT_ALL] = {
    {
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     },

    {
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
     }
};

/**
 *  @brief TDM IRQHandler callback function pointer array
 */
static Isr_CbFuncType *I2s_TdmIsrCbFunc[I2S_INSTANCE_NUM][I2S_TDM_INT_ALL] = {
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
};
/** @} end of group I2s_Private_VariableDefinition */

/** @defgroup I2s_Global_VariableDefinition
 * @{
 */

/** @} end of group I2s_Global_VariableDefinition */

/** @defgroup I2s_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean I2s_UnlockRegAccess(const I2s_IdType I2sId);

LOCAL_INLINE void I2s_LockRegAccess(const I2s_IdType I2sId, const boolean SavedUnlockResult);

static void I2s_IntHandler(const I2s_IdType I2sId);

static void I2s_TdmIntHandler(const I2s_IdType I2sId);

void I2s0_DriverIrqHandler(void);

void I2s1_DriverIrqHandler(void);

/** @} end of group I2s_Private_FunctionDeclaration */

/** @defgroup I2s_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief     This function unlocks I2S registers if write access is not allowed.
 *
 * @param[in] I2sId: Select the I2S ID:
 *                    - I2S_ID_0
 *                    - I2S_ID_1
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean I2s_UnlockRegAccess(const I2s_IdType I2sId)
{
    const Reg_I2s_BfType *const I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    Reg_I2s_WType *const        I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);

    boolean Ret = FALSE;

    /* check if write access of I2S register is locked or not */
    if (I2S_DRV_REG_WRITE_ACCESS_UNLOCK != (uint32)I2sRegBfPtr->I2S_LOCK_REG.LOCK)
    {
        /* unlock write access */
        I2sRegWPtr->I2S_LOCK_REG = I2S_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief     This function locks the write access of I2S registers.
 *
 * @param[in] I2sId: Select the I2S ID:
 *                    - I2S_ID_0
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    none
 *
 */
LOCAL_INLINE void I2s_LockRegAccess(const I2s_IdType I2sId, const boolean SavedUnlockResult)
{
    Reg_I2s_BfType *const I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        I2sRegBfPtr->I2S_LOCK_REG.LOCK = I2S_DRV_REG_WRITE_ACCESS_LOCK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      I2S interrupt handle
 *
 * @param[in]  I2sId: Select the I2S ID:
 *                    - I2S_ID_0
 *                    - I2S_ID_1
 * @return     none
 *
 */
static void I2s_IntHandler(const I2s_IdType I2sId)
{
    boolean              GlobalUnlockResult;
    uint32               IntStatus;
    uint32               IntMaskStatus;
    uint32               RegValue;
    uint32               IntType;
    uint8                ChannelPollNo;
    Reg_I2s_WType *const I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    for (ChannelPollNo = 0; (uint32)ChannelPollNo < I2S_CHANNEL_NUM; ChannelPollNo++)
    {
        /* Get interrupt register value */
        RegValue = I2sRegWPtr->I2S_CHANNEL[ChannelPollNo].I2S_CHANNELn_INT_CFG;
        /* Get the interrupt status, Only check enabled interrupts */
        IntStatus = RegValue & (RegValue >> I2S_NUM_FOUR);
        IntMaskStatus = RegValue & (RegValue << I2S_NUM_FOUR);
        /* Clear the interrupt */
        I2sRegWPtr->I2S_CHANNEL[ChannelPollNo].I2S_CHANNELn_INT_CFG =
            IntMaskStatus | (RegValue & I2S_FOUR_BIT_VALID);

        for (IntType = (uint32)I2S_RXFIFO_DATA_AVAILABLE_INT; IntType < (uint32)I2S_INT_ALL;
             IntType++)
        {
            if ((IntStatus & ((uint32)0x1U << IntType)) != 0U)
            {
                if (I2s_IsrCbFunc[I2sId][ChannelPollNo][IntType] != NULL_PTR)
                {
                    /* call the callback function */
                    I2s_IsrCbFunc[I2sId][ChannelPollNo][IntType]();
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
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

/**
 * @brief      TDM interrupt handle
 *
 * @param[in]  I2sId: Select the I2S ID:
 *                    - I2S_ID_0
 *                    - I2S_ID_1
 * @return     none
 *
 */
static void I2s_TdmIntHandler(const I2s_IdType I2sId)
{
    uint32               IntType;
    boolean              GlobalUnlockResult;
    uint32               IntStatus;
    uint32               I2sTdmConfigReg;
    Reg_I2s_WType *const I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    IntStatus = I2sRegWPtr->I2S_TDM_CONFIG;
    /* Check enable and flag */
    IntStatus = IntStatus & I2s_TdmIntMaskStatus[I2sId];
    /* Clear interrupt Status */
    I2sTdmConfigReg = (I2sRegWPtr->I2S_TDM_CONFIG & I2S_TDM_MASK_STATUS_NUM) | IntStatus;
    I2sRegWPtr->I2S_TDM_CONFIG = I2sTdmConfigReg;
    for (IntType = (uint32)I2S_TDM_TXFIFO_EMPTY_INT; IntType < (uint32)I2S_TDM_INT_ALL; IntType++)
    {
        if ((IntStatus & I2s_TdmIntMaskTable[IntType]) != 0U)
        {
            if (I2s_TdmIsrCbFunc[I2sId][IntType] != NULL_PTR)
            {
                /* Call the callback function */
                I2s_TdmIsrCbFunc[I2sId][IntType]();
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
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

/** @} end of group I2s_Private_FunctionDefinition */

/** @defgroup I2s_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      I2S0 interrupt function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void I2s0_DriverIrqHandler(void)
{
    const Reg_I2s_BfType *const I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2S_ID_0]);

    if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.MODE_SEL)
    {
        I2s_TdmIntHandler(I2S_ID_0);
    }
    else
    {
        I2s_IntHandler(I2S_ID_0);
    }
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      I2S1 interrupt function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void I2s1_DriverIrqHandler(void)
{
    const Reg_I2s_BfType *const I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2S_ID_1]);

    if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.MODE_SEL)
    {
        I2s_TdmIntHandler(I2S_ID_1);
    }
    else
    {
        I2s_IntHandler(I2S_ID_1);
    }
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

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
                             const I2s_InterruptType I2sIntType, Isr_CbFuncType *const CbFun)
{
    if ((I2sIntType < I2S_INT_ALL) && ((uint32)I2sId < I2S_INSTANCE_NUM))
    {
        I2s_IsrCbFunc[I2sId][ChannelId][I2sIntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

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
                                Isr_CbFuncType *const CbFun)
{
    if ((TdmIntType < I2S_TDM_INT_ALL) && ((uint32)I2sId < I2S_INSTANCE_NUM))
    {
        I2s_TdmIsrCbFunc[I2sId][TdmIntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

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
Common_ResultStatusType I2s_ResetAllRxfifo(const I2s_IdType I2sId)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    Res = COMMON_SUCC;

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_RXFIFO_RESET = 1U;
    }
    else
    {
        Res = COMMON_ERR;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
Common_ResultStatusType I2s_ResetAllTxfifo(const I2s_IdType I2sId)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res;

    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    Res = COMMON_SUCC;

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_TXFIFO_RESET = 1U;
    }
    else
    {
        Res = COMMON_ERR;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
                                           const Common_ControlStateType Status)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    Res = COMMON_SUCC;

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if (COMMON_DISABLE == Status)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN = 0U;
    }
    else
    {
        if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN)
        {
            I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN = 1U;
        }
        else
        {
            Res = COMMON_ERR;
        }
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
                                              const Common_ControlStateType Status)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    Res = COMMON_SUCC;

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if (COMMON_DISABLE == Status)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN = 0U;
    }
    else
    {
        if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN)
        {
            I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN = 1U;
        }
        else
        {
            Res = COMMON_ERR;
        }
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
void I2s_Enable(const I2s_IdType I2sId, const Common_ControlStateType Status)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if (COMMON_DISABLE == Status)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN = 0U;
    }
    else
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN = 1U;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                    const Common_IntMaskType IntMask)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    uint32         I2sTdmConfigReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    if (COMMON_UNMASK == IntMask)
    {
        I2s_TdmIntMaskStatus[I2sId] |=
            I2s_TdmIntStatusTable[IntType] | I2s_TdmIntMaskTable[IntType];
        I2sTdmConfigReg = (I2sRegWPtr->I2S_TDM_CONFIG & I2S_TDM_MASK_STATUS_NUM) |
                          ((I2s_TdmIntMaskTable[IntType]));
        I2sRegWPtr->I2S_TDM_CONFIG = I2sTdmConfigReg;
    }
    else
    {
        I2sTdmConfigReg = (I2sRegWPtr->I2S_TDM_CONFIG & I2S_TDM_MASK_STATUS_NUM) &
                          ((~I2s_TdmIntMaskTable[IntType]));
        I2sRegWPtr->I2S_TDM_CONFIG = I2sTdmConfigReg;
        I2s_TdmIntMaskStatus[I2sId] &=
            (~I2s_TdmIntStatusTable[IntType]) & (~I2s_TdmIntMaskTable[IntType]);
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
Common_ResultStatusType I2s_SetMasterClkDiv(const I2s_IdType I2sId, const uint8 MasterClkDiv)
{
    boolean                 GlobalUnlockResult;
    Common_ResultStatusType Res = COMMON_SUCC;
    Reg_I2s_BfType         *I2sRegBfPtr;
    uint32                  I2sModuleEnReg;
    uint32                  I2sMasterEnReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    I2sModuleEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN;
    I2sMasterEnReg = (uint32)I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN;

    if ((0U == I2sModuleEnReg) && (0U == I2sMasterEnReg))
    {
        GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
        I2sRegBfPtr->I2S_MASTER_CFG.MCK_DIV = (uint32)(MasterClkDiv);
        I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    }
    else
    {
        Res = COMMON_ERR;
    }
    return Res;
}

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
                                           const I2s_NumBclkGateType I2sNumBclkGate)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res = COMMON_SUCC;
    uint32                  I2sModuleEnReg;
    uint32                  I2sMasterEnReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    I2sModuleEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN;
    I2sMasterEnReg = (uint32)I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN;
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if ((0U == I2sModuleEnReg) && (0U == I2sMasterEnReg))
    {
        I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK_GATE = (uint32)(I2sNumBclkGate);
    }
    else
    {
        Res = COMMON_ERR;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
Common_ResultStatusType I2s_SetBclkNum(const I2s_IdType I2sId, const I2s_BclkNumType I2sBclkNum)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res = COMMON_SUCC;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    if (0U == (uint32)I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN)
    {
        if (0U != (uint32)I2sRegBfPtr->I2S_CONTROL.MODE_SEL)
        {
            I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK = (uint32)(I2sBclkNum);
        }
        else if (I2S_BCLK_32_CYCLES == I2sBclkNum)
        {
            I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK = (uint32)(I2sBclkNum);
        }
        else
        {
            Res = COMMON_ERR;
        }
    }
    else
    {
        Res = COMMON_ERR;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
void I2s_SelectMode(const I2s_IdType I2sId, const I2s_ModeType Mode)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    if (I2S_MODE_SLAVE == Mode)
    {
        I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN = 0U;
    }
    else
    {
        I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN = 1U;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                                                   const I2s_AudioResolutionType AudioResolution)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res = COMMON_SUCC;
    uint32                  I2sChRxEnReg;
    uint32                  I2sRxEnReg;
    uint32                  I2sModuleEnReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    I2sChRxEnReg = (uint32)I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.RX_EN;
    I2sRxEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN;
    I2sModuleEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN;
    if ((0U == I2sChRxEnReg) || (0U == I2sRxEnReg) || (0U == I2sModuleEnReg))
    {
        I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.RX_AUDIO_RESOLUTION =
            (uint32)(AudioResolution);
    }
    else
    {
        Res = COMMON_ERR;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
                                                   const I2s_AudioResolutionType AudioResolution)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    Common_ResultStatusType Res = COMMON_SUCC;
    uint32                  I2sChTxEnReg;
    uint32                  I2sTxEnReg;
    uint32                  I2sModuleEnReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sChTxEnReg = (uint32)I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.TX_EN;
    I2sTxEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN;
    I2sModuleEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN;
    if ((0U == I2sChTxEnReg) || (0U == I2sTxEnReg) || (0U == I2sModuleEnReg))
    {
        I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.TX_AUDIO_RESOLUTION =
            (uint32)(AudioResolution);
    }
    else
    {
        Res = COMMON_ERR;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
                    const I2s_ChannelsEnableConfigType I2sChannelsConfigStruct)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    uint8                   ChannelId;
    Common_ResultStatusType Res = COMMON_SUCC;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    for (ChannelId = 0; (uint32)ChannelId < I2S_CHANNEL_NUM; ChannelId++)
    {
        if (I2S_CHANNEL_ENABLE == I2sChannelsConfigStruct.Channels[ChannelId])
        {
            I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.RX_EN = 1U;
        }
        else if (I2S_CHANNEL_DISABLE == I2sChannelsConfigStruct.Channels[ChannelId])
        {
            I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.RX_EN = 0U;
        }
        else
        {
            Res = COMMON_ERR;
            break;
        }
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
                    const I2s_ChannelsEnableConfigType I2sChannelsConfigStruct)
{
    boolean                 GlobalUnlockResult;
    Reg_I2s_BfType         *I2sRegBfPtr;
    uint8                   ChannelId;
    Common_ResultStatusType Res = COMMON_SUCC;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    for (ChannelId = 0U; (uint32)ChannelId < I2S_CHANNEL_NUM; ChannelId++)
    {
        if (I2S_CHANNEL_ENABLE == I2sChannelsConfigStruct.Channels[ChannelId])
        {
            I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.TX_EN = 1U;
        }
        else if (I2S_CHANNEL_DISABLE == I2sChannelsConfigStruct.Channels[ChannelId])
        {
            I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.TX_EN = 0U;
        }
        else
        {
            Res = COMMON_ERR;
            break;
        }
    }

    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    return Res;
}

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
                                                    const I2s_IntStatusType I2sStatus)
{
    uint32               IntBitStatus;
    const Reg_I2s_WType *I2sRegWPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    IntBitStatus = (((I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG) &
                     ((uint32)0x01U << (uint32)I2sStatus)) >>
                    (uint32)I2sStatus);

    return (Common_FlagStatusType)IntBitStatus;
}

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
                                                const I2s_TdmIntStatusType TdmStatus)
{
    uint32               IntBitStatus;
    const Reg_I2s_WType *I2sRegWPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    IntBitStatus =
        (((I2sRegWPtr->I2S_TDM_CONFIG) & ((uint32)0x01U << (uint32)TdmStatus)) >> (uint32)TdmStatus);
    return (Common_FlagStatusType)IntBitStatus;
}

/**
 * @brief      Clear the I2S interrupt status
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
                  const I2s_InterruptType IntType)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    uint32         I2sChIntCfgReg;
    const uint32   I2s_IntStatusTable[I2S_TDM_NUM_INT_STATUS] = {
        0x00000010U, /*!< I2S RxFIFO data available interrupt */
        0x00000020U, /*!< I2S RxFIFO overrun interrupt */
        0x00000040U, /*!< I2S TxFIFO empty interrupt*/
        0x00000080U, /*!< I2S TxFIFO overrun interrupt*/
        0x000000F0U  /*!< I2S all interrupt*/
    };
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sChIntCfgReg =
        ((I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG & I2S_FOUR_BIT_VALID) |
         I2s_IntStatusTable[IntType]);
    I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG = I2sChIntCfgReg;

    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_ClearTdmInt(const I2s_IdType I2sId, const I2s_TdmInterruptType IntType)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    uint32         I2sTdmConfigReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sTdmConfigReg =
        ((I2sRegWPtr->I2S_TDM_CONFIG & I2S_TDM_MASK_STATUS_NUM) | I2s_TdmIntStatusTable[IntType]);

    I2sRegWPtr->I2S_TDM_CONFIG = I2sTdmConfigReg;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                 const I2s_InterruptType IntType, const Common_IntMaskType IntMask)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    uint32         I2sChIntCfgReg;
    const uint32   I2s_IntMaskTable[I2S_TDM_NUM_INT_MASK] = {
        0x00000001U, /*!< I2S and RxFIFO Data available interrupt */
        0x00000002U, /*!< I2S and RxFIFO overrun interrupt */
        0x00000004U, /*!< I2S and TxFIFO empty interrupt*/
        0x00000008U, /*!< I2S and TxFIFO overrun interrupt*/
        0x0000000FU  /*!< I2S and all interrupt*/
    };
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    if (COMMON_UNMASK == IntMask)
    {
        I2sChIntCfgReg =
            (I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG | I2s_IntMaskTable[IntType]) &
            I2S_FOUR_BIT_VALID;
        I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG = I2sChIntCfgReg;
    }
    else
    {
        I2sChIntCfgReg = (I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG &
                          (~(I2s_IntMaskTable[IntType])) & I2S_FOUR_BIT_VALID);
        I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_INT_CFG = I2sChIntCfgReg;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_ResetChannelRxfifo(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_TRIGGER_LEVEL_CFG.CH_RXFIFO_RESET = 1U;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_ResetChannelTxfifo(const I2s_IdType I2sId, const I2s_ChannelIdType ChannelId)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_TRIGGER_LEVEL_CFG.CH_TXFIFO_RESET = 1U;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                                           const I2s_FifoTriggerLevelType TxfifoEmptyTriggerLevel)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    /*clear the default value 0x3*/
    I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_TRIGGER_LEVEL_CFG.TXFIFO_EMPTY_TRIG_LEV =
        (uint32)TxfifoEmptyTriggerLevel;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                                          const I2s_FifoTriggerLevelType RxfifoFullTriggerLevel)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    /*clear the default value 0x3*/
    I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_TRIGGER_LEVEL_CFG.RXFIFO_FULL_TRIG_LEV =
        (uint32)RxfifoFullTriggerLevel;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_ResetCycleTx(const I2s_IdType I2sId)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    I2sRegWPtr->I2S_CYCLE_TX_RESET = 0x00000001U;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_ResetCycleRx(const I2s_IdType I2sId)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    I2sRegWPtr->I2S_CYCLE_RX_RESET = 0x00000001U;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_Init(const I2s_IdType I2sId, const I2s_ConfigType *const Config)
{
    Reg_I2s_BfType *I2sRegBfPtr;
    uint8           ChannelPollNo;
    COMMON_ASSERT((Config) != NULL_PTR);
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    (void)I2s_UnlockRegAccess(I2sId);
    /* Clear I2S_MODULE_EN enable. */
    I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN = (uint32)COMMON_DISABLE;
    /* Disable master mode. */
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN = 0U;
    I2sRegBfPtr->I2S_CONTROL.MODE_SEL = (uint32)1U;
    for (ChannelPollNo = 0; (uint32)ChannelPollNo < I2S_CHANNEL_NUM; ChannelPollNo++)
    {
        /* Clear channel transmit or receiver enable. */
        I2sRegBfPtr->I2S_CHANNEL[ChannelPollNo].I2S_CHANNELn_CFG.TX_EN = 0U;
        I2sRegBfPtr->I2S_CHANNEL[ChannelPollNo].I2S_CHANNELn_CFG.RX_EN = 0U;
        I2sRegBfPtr->I2S_CHANNEL[ChannelPollNo]
            .I2S_CHANNELn_TRIGGER_LEVEL_CFG.RXFIFO_FULL_TRIG_LEV =
            (uint32)Config->RxfifoFullTriggerLevel;
        I2sRegBfPtr->I2S_CHANNEL[ChannelPollNo]
            .I2S_CHANNELn_TRIGGER_LEVEL_CFG.TXFIFO_EMPTY_TRIG_LEV =
            (uint32)Config->TxfifoEmptyTriggerLevel;

        (void)I2s_SetChannelRxResolution(I2sId, (I2s_ChannelIdType)ChannelPollNo,
                                         Config->AudioResolution);
        (void)I2s_SetChannelTxResolution(I2sId, (I2s_ChannelIdType)ChannelPollNo,
                                         Config->AudioResolution);
        I2s_IntMask(I2sId, (I2s_ChannelIdType)ChannelPollNo, I2S_INT_ALL, COMMON_MASK);
    }
    /* I2S_MASTER_EN == 0 can be configured. */
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK_GATE = (uint32)Config->I2sNumBclkGate;
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK = (uint32)Config->I2sBclkNum;
    I2sRegBfPtr->I2S_MASTER_CFG.MCK_DIV = Config->MasterClkDiv;
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN = (uint32)Config->Mode;
    I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN = (uint32)COMMON_ENABLE;
    I2s_LockRegAccess(I2sId, TRUE);
}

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
void I2s_InitTdm(const I2s_IdType I2sId, const I2s_TdmConfigType *const Config)
{
    uint8           ChannelPollNo;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT((Config) != NULL_PTR);
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));
    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    (void)I2s_UnlockRegAccess(I2sId);
    /* Clear I2S_MODULE_EN enable. */
    I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN = (uint32)COMMON_DISABLE;
    /* Clear channel transmit or receiver enable. */
    I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN = 0U;
    I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN = 0U;
    /* Disable master mode. */
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN = 0U;
    I2sRegBfPtr->I2S_CONTROL.MODE_SEL = (uint32)0U;
    I2sRegBfPtr->I2S_MASTER_CFG.TDM_CH_NUM = (uint32)Config->ChannelNum;
    I2sRegBfPtr->I2S_MASTER_CFG.TDM_FSYNC_WIDTH = (uint32)Config->Fsyncwidth;
    I2sRegBfPtr->I2S_TDM_CONFIG.RX_CHANNEL_RESOLUTION = (uint32)Config->AudioResolution;
    I2sRegBfPtr->I2S_TDM_CONFIG.TX_CHANNEL_RESOLUTION = (uint32)Config->AudioResolution;

    for (ChannelPollNo = 0; (uint32)ChannelPollNo < I2S_CHANNEL_NUM; ChannelPollNo++)
    {
        I2sRegBfPtr->I2S_CHANNEL[ChannelPollNo]
            .I2S_CHANNELn_TRIGGER_LEVEL_CFG.RXFIFO_FULL_TRIG_LEV =
            (uint32)Config->RxfifoFullTriggerLevel;
        I2sRegBfPtr->I2S_CHANNEL[ChannelPollNo]
            .I2S_CHANNELn_TRIGGER_LEVEL_CFG.TXFIFO_EMPTY_TRIG_LEV =
            (uint32)Config->TxfifoEmptyTriggerLevel;
        I2s_IntMask(I2sId, (I2s_ChannelIdType)ChannelPollNo, I2S_INT_ALL, COMMON_MASK);
    }
    /* I2S_MASTER_EN == 0 can be configured. */
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK_GATE = (uint32)Config->I2sNumBclkGate;
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_NUM_BCLK = (uint32)I2S_BCLK_32_CYCLES;
    I2sRegBfPtr->I2S_MASTER_CFG.MCK_DIV = (uint32)Config->MasterClkDiv;
    I2sRegBfPtr->I2S_MASTER_CFG.I2S_MASTER_EN = (uint32)Config->Mode;
    I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN = (uint32)COMMON_ENABLE;
    I2s_LockRegAccess(I2sId, TRUE);
}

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
                                         const uint32               Data)
{
    const Reg_I2s_BfType   *I2sRegBfPtr;
    Reg_I2s_WType          *I2sRegWPtr;
    uint32                  I2sTxEnReg;
    uint32                  I2sModuleEnReg;
    Common_ResultStatusType ReturnValue = COMMON_SUCC;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    I2sTxEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN;
    I2sModuleEnReg = (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN;
    /*Cyclic Transfer Mode*/
    if (I2S_CYCLIC_MODE == I2sTransferMode)
    {
        if ((1U == I2sTxEnReg) && (1U == I2sModuleEnReg))
        {
            I2sRegWPtr->I2S_CYCLE_TX_DATA = Data;
        }
        else
        {
            ReturnValue = COMMON_ERR;
        }
    }
    /*Left Transfer Mode*/
    else if (I2S_LEFT_CHANNEL_MODE == I2sTransferMode)
    {
        I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_LEFT_DATA = Data;
    }
    /*Right Transfer Mode*/
    else
    {
        I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_RIGHT_DATA = Data;
    }
    return ReturnValue;
}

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
                       const I2s_TransferModeType I2sTransferMode)
{
    uint32               Data;
    const Reg_I2s_WType *I2sRegWPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));
    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);

    /*Cyclic Transfer Mode*/
    if (I2S_CYCLIC_MODE == I2sTransferMode)
    {
        Data = I2sRegWPtr->I2S_CYCLE_RX_DATA;
    }
    /*Left Transfer Mode*/
    else if (I2S_LEFT_CHANNEL_MODE == I2sTransferMode)
    {
        Data = I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_LEFT_DATA;
    }
    /*Right Transfer Mode*/
    else
    {
        Data = I2sRegWPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_RIGHT_DATA;
    }

    return Data;
}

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
                                               const I2s_AudioResolutionType AudioResolution)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2sBitStatus;
    Common_ResultStatusType Res;
    Reg_I2s_WType          *I2sRegWPtr;
    const Reg_I2s_BfType   *I2sRegBfPtr;
    uint32                  I2sTdmConfigReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    I2sBitStatus = I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN;

    if (0U == I2sBitStatus)
    {
        GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
        I2sTdmConfigReg = I2sRegWPtr->I2S_TDM_CONFIG;
        I2sRegWPtr->I2S_TDM_CONFIG = (I2sTdmConfigReg & I2S_TDM_MASK_TX_RESOLUTION_STATUS_NUM) |
                                     ((uint32)AudioResolution << I2S_NUM_THREE);
        I2s_LockRegAccess(I2sId, GlobalUnlockResult);
        Res = COMMON_SUCC;
    }
    else
    {
        Res = COMMON_ERR;
    }
    return Res;
}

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
void I2s_SetTdmChannelNum(const I2s_IdType I2sId, const I2s_TdmChannelNumType ChannelNum)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sRegBfPtr->I2S_MASTER_CFG.TDM_CH_NUM = (uint32)ChannelNum;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_SetTdmFsyncWidth(const I2s_IdType I2sId, const I2s_TdmFsyncWidthType Fsyncwidth)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sRegBfPtr->I2S_MASTER_CFG.TDM_FSYNC_WIDTH = (uint32)Fsyncwidth;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_SetTdmDelay(const I2s_IdType I2sId, const Common_ControlStateType Status)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sRegBfPtr->I2S_MASTER_CFG.TDM_DELAY_1T = (uint32)Status;
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                                            const Common_ControlStateType NewState)
{
    boolean                 GlobalUnlockResult;
    Common_ResultStatusType Res = COMMON_SUCC;
    Reg_I2s_BfType         *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN)
    {
        GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
        if (COMMON_DISABLE == NewState)
        {
            I2sRegBfPtr->I2S_CONTROL.LOOPBACK_TEST_EN = 0U;
        }
        else
        {
            I2sRegBfPtr->I2S_CONTROL.LOOPBACK_TEST_EN = 1U;
        }
        I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    }
    else
    {
        Res = COMMON_ERR;
    }
    return Res;
}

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
Common_ResultStatusType I2s_SelectFuncMode(const I2s_IdType I2sId, const I2s_TdmChooseType ModeType)
{
    boolean                 GlobalUnlockResult;
    Common_ResultStatusType Res = COMMON_SUCC;
    Reg_I2s_BfType         *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    if (0U == (uint32)I2sRegBfPtr->I2S_CONTROL.I2S_MODULE_EN)
    {
        GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

        if (I2S_TDM_MODE == ModeType)
        {
            I2sRegBfPtr->I2S_CONTROL.MODE_SEL = 0U;
        }
        else
        {
            I2sRegBfPtr->I2S_CONTROL.MODE_SEL = 1U;
        }
        I2s_LockRegAccess(I2sId, GlobalUnlockResult);
    }
    else
    {
        Res = COMMON_ERR;
    }
    return Res;
}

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
                                               const I2s_AudioResolutionType AudioResolution)
{
    boolean                 GlobalUnlockResult;
    uint32                  I2sBitStatus;
    uint32                  I2sTdmConfigReg;
    Common_ResultStatusType Res = COMMON_ERR;
    const Reg_I2s_BfType   *I2sRegBfPtr;
    Reg_I2s_WType          *I2sRegWPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    I2sBitStatus = I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN;
    if (0U == I2sBitStatus)
    {
        GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
        I2sTdmConfigReg = (I2sRegWPtr->I2S_TDM_CONFIG & I2S_TDM_MASK_RX_RESOLUTION_STATUS_NUM) |
                          (uint32)AudioResolution;
        I2sRegWPtr->I2S_TDM_CONFIG = I2sTdmConfigReg;
        I2s_LockRegAccess(I2sId, GlobalUnlockResult);
        Res = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }
    return Res;
}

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
void I2s_SetSclkInv(const I2s_IdType I2sId, const I2s_ModeType Mode)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    if (I2S_MODE_SLAVE == Mode)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_IN_SCLK_INV = 1U;
    }
    else
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_OUT_SCLK_INV = 1U;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_ClearSclkInv(const I2s_IdType I2sId, const I2s_ModeType Mode)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    if (I2S_MODE_SLAVE == Mode)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_IN_SCLK_INV = 0U;
    }
    else
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_OUT_SCLK_INV = 0U;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                         const uint32 Data)
{
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    I2sRegBfPtr->I2S_TDM_DATA_CH[ChannelId].TDM_CH_DATA = Data;
}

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
uint32 I2s_ReceiveTdmData(const I2s_IdType I2sId, const I2s_TdmChannelIdType ChannelId)
{
    uint32                Data;
    const Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    Data = (uint32)(I2sRegBfPtr->I2S_TDM_DATA_CH[ChannelId].TDM_CH_DATA);
    return Data;
}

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
void I2s_EnableLoopBackTestTxRx(const I2s_IdType I2sId, const Common_ControlStateType Status)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);

    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);
    if (COMMON_DISABLE == Status)
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN = 0U;
        I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN = 0U;
    }
    else
    {
        I2sRegBfPtr->I2S_CONTROL.I2S_RX_EN = 1U;
        I2sRegBfPtr->I2S_CONTROL.I2S_TX_EN = 1U;
    }
    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
                   const Common_ControlStateType Status)
{
    boolean         GlobalUnlockResult;
    Reg_I2s_BfType *I2sRegBfPtr;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegBfPtr = (Reg_I2s_BfType *)(I2s_RegBfPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sRegBfPtr->I2S_CHANNEL[ChannelId].I2S_CHANNELn_CFG.DMA_EN = (uint32)Status;

    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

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
void I2s_EnableTdmDma(const I2s_IdType I2sId, const Common_ControlStateType Status)
{
    boolean        GlobalUnlockResult;
    Reg_I2s_WType *I2sRegWPtr;
    uint32         I2sTdmConfigReg;
    COMMON_ASSERT(((uint32)I2sId < I2S_INSTANCE_NUM));

    I2sRegWPtr = (Reg_I2s_WType *)(I2s_RegWPtr[I2sId]);
    GlobalUnlockResult = I2s_UnlockRegAccess(I2sId);

    I2sTdmConfigReg = (I2sRegWPtr->I2S_TDM_CONFIG & I2S_TDM_MASK_DMA_EN_STATUS_NUM) |
                      ((uint32)Status << I2S_NUM_SHIFT_SIX);
    I2sRegWPtr->I2S_TDM_CONFIG = I2sTdmConfigReg;

    I2s_LockRegAccess(I2sId, GlobalUnlockResult);
}

/** @} end of group I2s_Public_FunctionDefinition */

/** @} end of group I2S */

/** @} end of group Z20K148MS_Peripheral_Driver */
