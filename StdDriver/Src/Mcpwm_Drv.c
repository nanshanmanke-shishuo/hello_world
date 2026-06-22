/**************************************************************************************************/
/**
 * @file      : Mcpwm_Drv.c
 * @brief     : Mcpwm driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Mcpwm_Drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @defgroup MCPWM
 *  @brief MCPWM driver modules
 *  @{
 */

/** @defgroup Mcpwm_Private_MacroDefinition
 *  @{
 */
/**
 *  @brief MCPWM int mask definition
 */
#define MCPWM_CONTER_MASK        (0x1000U)
#define MCPWM_CNTMODE_MASK       (0x0100U)
#define MCPWM_CHANNELOUTPUT_MASK (0x0100U)
#define MCPWM_EIGHTSHIFT_MASK    (0x0008U)
#define MCPWM_PCRCOMBMASK        (0x0040U)
#define MCPWM_TRIGGERMODEMASK    (0x3U)
#define MCPWM_CH_INT_MASK        (0x00000020U)
#define MCPWM_FALUT0_INT_MASK    (0x00000001U)
#define MCPWM_FALUT1_INT_MASK    (0x00000002U)
#define MCPWM_FALUT2_INT_MASK    (0x00000004U)
#define MCPWM_FALUT3_INT_MASK    (0x00000008U)
#define MCPWM_INITTRIGE_MASK     (0x00010000U)
#define MCPWM_INITTRIGE_SHIFT    (16U)
#define MCPWM_ENDTRIGE_MASK      (0x00020000U)
#define MCPWM_ENDTRIGE_SHIFT     (17U)
#define MCPWM_CPP_MASK           (0x1U)
#define MCPWM_CVMODE_MASK        (0x2U)
#define MCPWM_CVMODE_SHIFT       (0x1U)
#define MCPWM_CHIE_MASK          (0x10U)
#define MCPWM_CHIE_SHIFT         (4U)
#define MCPWM_CHF_MASK           (0x20U)
#define MCPWM_DMA_MASK           (0x40U)
#define MCPWM_DMA_SHIFT          (6U)
#define MCPWM_FAULT_INT_MASK     (0x00000030U)
#define MCPWM_WPDIS_MASK         (0x0001FFFFU)
#define MCPWM_TRIG_MASK          (0x00040000U)
#define MCPWM_TOF0_INT_MASK      (0x00001000U)
#define MCPWM_TOF1_INT_MASK      (0x00002000U)
#define MCPWM_TOF2_INT_MASK      (0x00004000U)
#define MCPWM_TOF3_INT_MASK      (0x00008000U)
#define MCPWM_WPDIS_CLEARMASK    (0xFFFEFFFFU)
#define MCPWM_RLDF0_INT_MASK     (0x00000100U)
#define MCPWM_RLDF1_INT_MASK     (0x00000200U)
#define MCPWM_RLDF2_INT_MASK     (0x00000400U)
#define MCPWM_RLDF3_INT_MASK     (0x00000800U)
#define MCPWM_OUTSWCR_MASK       (0xFFFF0000U)

/** @} end of Mcpwm_Private_MacroDefinition */

/** @defgroup Mcpwm_Private_TypeDefinition
 * @{
 */

/** @} end of group Mcpwm_Private_TypeDefinition */

/** @defgroup Mcpwm_Global_VariableDefinition
 * @{
 */

/** @} end of group Mcpwm_Global_VariableDefinition */

/** @defgroup Mcpwm_Private_VariableDefinition
 *  @{
 */
/**
 *  @brief MCPWM0, MCPWM1 address array
 */
static Reg_Mcpwm_BfType *const McpwmRegPtr[MCPWM_INSTANCE_NUM] = {
#if (MCPWM_INSTANCE_NUM == 3U)
    (Reg_Mcpwm_BfType *)MCPWM0_BASE_ADDR,
    (Reg_Mcpwm_BfType *)MCPWM1_BASE_ADDR,
    (Reg_Mcpwm_BfType *)MCPWM2_BASE_ADDR
#else
    (Reg_Mcpwm_BfType *)MCPWM0_BASE_ADDR,
    (Reg_Mcpwm_BfType *)MCPWM1_BASE_ADDR
#endif
};

/**
 *  @brief MCPWM0, MCPWM1 address array
 */
static Reg_Mcpwm_WType *const McpwmRegWPtr[MCPWM_INSTANCE_NUM] = {
#if (MCPWM_INSTANCE_NUM == 3U)
    (Reg_Mcpwm_WType *)MCPWM0_BASE_ADDR,
    (Reg_Mcpwm_WType *)MCPWM1_BASE_ADDR,
    (Reg_Mcpwm_WType *)MCPWM2_BASE_ADDR
#else
    (Reg_Mcpwm_WType *)MCPWM0_BASE_ADDR,
    (Reg_Mcpwm_WType *)MCPWM1_BASE_ADDR
#endif
};

static Isr_CbFuncType *McpwmIsrCbFunc[MCPWM_INSTANCE_NUM][MCPWM_INT_ALL] = {
#if (MCPWM_INSTANCE_NUM == 3U)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
#else
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
     NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
#endif
};

/** @} end of group Mcpwm_Private_VariableDefinition */

/** @defgroup Mcpwm_Private_FunctionDeclaration
 *  @{
 */
static void Mcpwm_ChIntHandler(const Mcpwm_IdType McpwmId);
static void Mcpwm_FaultIntHandler(const Mcpwm_IdType McpwmId);
static void Mcpwm_OverflowIntHandler(const Mcpwm_IdType McpwmId);
static void Mcpwm_RlflIntHandler(const Mcpwm_IdType McpwmId);
static void Mcpwm_SetChannelPairCfg0(const Mcpwm_IdType                          McpwmId,
                                     const Mcpwm_CompPwmChannelConfigType *const ChannelConfig);
static void Mcpwm_SetChannelPairCfg1(const Mcpwm_IdType                          McpwmId,
                                     const Mcpwm_CompPwmChannelConfigType *const ChannelConfig);
static void Mcpwm_SetChannelPairCfg2(const Mcpwm_IdType                          McpwmId,
                                     const Mcpwm_CompPwmChannelConfigType *const ChannelConfig);
static void
Mcpwm_IndependentPwmChannelConfig0(const Mcpwm_IdType                      McpwmId,
                                   const Mcpwm_PwmChannelConfigType *const ChannelConfig);

static void
Mcpwm_IndependentPwmChannelConfig1(const Mcpwm_IdType                      McpwmId,
                                   const Mcpwm_PwmChannelConfigType *const ChannelConfig);

/*@} end of group Mcpwm_Private_FunctionDeclaration */

/** @defgroup Mcpwm_Public_FunctionDeclaration
 *  @{
 */
void Mcpwm0_Ch_DriverIrqHandler(void);
void Mcpwm0_Fault_DriverIrqHandler(void);
void Mcpwm0_Overflow_DriverIrqHandler(void);
void Mcpwm0_Rlfl_DriverIrqHandler(void);
void Mcpwm1_Ch_DriverIrqHandler(void);
void Mcpwm1_Fault_DriverIrqHandler(void);
void Mcpwm1_Overflow_DriverIrqHandler(void);
void Mcpwm1_Rlfl_DriverIrqHandler(void);
#if (MCPWM_INSTANCE_NUM == 3U)
void Mcpwm2_Ch_DriverIrqHandler(void);
void Mcpwm2_Fault_DriverIrqHandler(void);
void Mcpwm2_Overflow_DriverIrqHandler(void);
void Mcpwm2_Rlfl_DriverIrqHandler(void);
#endif

/** @} end of group Mcpwm_Public_FunctionDeclaration */

/** @defgroup Mcpwm_Private_FunctionDefinition
 * @{
 */

/**
 * @brief     This function unlocks MCPWM registers if write access is not allowed.
 *
 * @param[in]  McpwmId:  Select the MCPWM ID
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 */

LOCAL_INLINE boolean Mcpwm_UnlockRegAccess(const Mcpwm_IdType McpwmId)
{
    boolean Ret;
    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);
    Ret = (boolean)McpwmRegPtr[McpwmId]->MCPWM_GLBCR.WPEN;
    /* check if write access of MCPWM register is locked or not */
    if ((uint32)Ret == TRUE)
    {
        /* unlock write access */
        McpwmRegWPtr[McpwmId]->MCPWM_GLBSR = (uint32)MCPWM_WPDIS_MASK;
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

/**
 * @brief     This function locks the write access of MCPWM registers.
 *
 * @param[in]  McpwmId:  Select the MCPWM ID
 * @param[in]  SavedUnlockResult: Saved unlock result.
 *             TRUE: unlock is executed
 *             FALSE: unlock is not executed
 *
 * @return    None
 *
 */

LOCAL_INLINE void Mcpwm_LockRegAccess(const Mcpwm_IdType McpwmId, const boolean SavedUnlockResult)
{
    Reg_Mcpwm_BfType *MCPWMx;
    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    if (TRUE == (uint32)SavedUnlockResult)
    {
        /* lock write access */
        MCPWMx->MCPWM_GLBCR.WPEN = 1U;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      MCPWM channel interrupt handle
 *
 * @param[in]  McpwmId:  Select the MCPWM ID
 *
 * @return none
 *
 */
static void Mcpwm_ChIntHandler(const Mcpwm_IdType McpwmId)
{
    uint32                  McpwmChannel;
    uint32                  McpwmIntStatus;
    uint32                  IntStatus;
    Reg_Mcpwm_WType        *MCPWMwx;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    IntStatus = MCPWMwx->MCPWM_GLBSR;

    for (McpwmChannel = (uint32)MCPWM_INT_CH0; McpwmChannel <= (uint32)MCPWM_INT_CH7;
         McpwmChannel++)
    {
        if ((0U != ((uint32)IntStatus & ((uint32)1U << (uint32)McpwmChannel))) &&
            ((uint32)1U == (uint32)MCPWMx->MCPWM_CFG[McpwmChannel].CHIE))
        {
            /* get interrupt status */
            McpwmIntStatus = MCPWMwx->MCPWM_CFG[McpwmChannel];
            /* only set interrupt flag bit */
            McpwmIntStatus = McpwmIntStatus & (~((uint32)MCPWM_CH_INT_MASK));
            /* clear interrupt status */
            MCPWMwx->MCPWM_CFG[McpwmChannel] = McpwmIntStatus;
            if (McpwmIsrCbFunc[McpwmId][McpwmChannel] != NULL_PTR)
            {
                /* call the callback function */
                McpwmIsrCbFunc[McpwmId][McpwmChannel]();
            }
            else
            {
                /*Do nothing*/
            }
        }
        else
        {
            /* Do nothing*/
        }
    }
}

/**
 * @brief      MCPWM fault interrupt handle
 *
 * @param[in]  McpwmId:  Select the MCPWM ID
 *
 * @return none
 *
 */
static void Mcpwm_FaultIntHandler(const Mcpwm_IdType McpwmId)
{
    uint32                  IntFaultStatus;
    Reg_Mcpwm_WType        *MCPWMwx;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    /* Check the parameters */
    IntFaultStatus = MCPWMwx->MCPWM_FLTSR & MCPWM_FAULT_INT_MASK;
    /* Fault Control Interrupt */
    if ((IntFaultStatus != 0U) && ((uint32)1U == (uint32)MCPWMx->MCPWM_FLTCR.FLTIE))
    {
        MCPWMwx->MCPWM_FLTSR = (~((uint32)MCPWM_FAULT_INT_MASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_FAULT] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_FAULT]();
        }
        else
        {
            /*do nothing*/
        }
    }
    else
    {
        /*do nothing*/
    }
}

/**
 * @brief      MCPWM overflow interrupt handle
 *
 * @param[in]  McpwmId:  Select the MCPWM ID
 *
 * @return none
 *
 */
static void Mcpwm_OverflowIntHandler(const Mcpwm_IdType McpwmId)
{
    uint32                  IntStatus;
    Reg_Mcpwm_WType        *MCPWMwx;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    /* Check the parameters */
    IntStatus = MCPWMwx->MCPWM_GLBSR;

    /* Timer overlop 0 Interrupt */
    if (((IntStatus & MCPWM_TOF0_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.TOIE0))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR = ((uint32)((~(uint32)(MCPWM_TOF0_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO0] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO0]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }
    /* Timer timeout 1 Interrupt */
    if (((IntStatus & MCPWM_TOF1_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.TOIE1))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR = ((uint32)((~(uint32)(MCPWM_TOF1_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO1] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO1]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }
    /* Timer timeout 2 Interrupt */
    if (((IntStatus & MCPWM_TOF2_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.TOIE2))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR = ((uint32)((~(uint32)(MCPWM_TOF2_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO2] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO2]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }
    /* Timer timeout 3 Interrupt */
    if (((IntStatus & MCPWM_TOF3_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.TOIE3))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR = ((uint32)((~(uint32)(MCPWM_TOF3_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO3] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_TO3]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }
}

/**
 * @brief      MCPWM reload interrupt handle
 *
 * @param[in]  McpwmId:  Select the MCPWM ID
 *
 * @return none
 *
 */
static void Mcpwm_RlflIntHandler(const Mcpwm_IdType McpwmId)
{
    uint32                  IntStatus;
    Reg_Mcpwm_WType        *MCPWMwx;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    /* Check the parameters */
    IntStatus = MCPWMwx->MCPWM_GLBSR;

    /* Reload0 Interrupt */
    if (((IntStatus & MCPWM_RLDF0_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.RLDIE0))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR =
            ((uint32)((~(uint32)(MCPWM_RLDF0_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD0] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD0]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }

    /* Reload1 Interrupt */
    if (((IntStatus & MCPWM_RLDF1_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.RLDIE1))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR =
            ((uint32)((~(uint32)(MCPWM_RLDF1_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD1] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD1]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }

    /* Reload2 Interrupt */
    if (((IntStatus & MCPWM_RLDF2_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.RLDIE2))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR =
            ((uint32)((~(uint32)(MCPWM_RLDF2_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD2] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD2]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }
    /* Reload3 Interrupt */
    if (((IntStatus & MCPWM_RLDF3_INT_MASK) != 0U) &&
        ((uint32)1U == (uint32)MCPWMx->MCPWM_GLBCR.RLDIE3))
    {
        /* clear interrupt Status */
        MCPWMwx->MCPWM_GLBSR =
            ((uint32)((~(uint32)(MCPWM_RLDF3_INT_MASK)) & MCPWM_WPDIS_CLEARMASK));
        if (McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD3] != NULL_PTR)
        {
            /* call the callback function */
            McpwmIsrCbFunc[McpwmId][MCPWM_INT_RLD3]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
        /* Do nothing*/
    }
}

/**
 * @brief       MCPWM set channel pair config0 Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Complementary PWM Output Channel Config.
 *
 * @return none
 *
 */
static void Mcpwm_SetChannelPairCfg0(const Mcpwm_IdType                          McpwmId,
                                     const Mcpwm_CompPwmChannelConfigType *const ChannelConfig)
{
    const uint8 MainChannel = (uint8)ChannelConfig->PairId << 1U;
    const uint8 SecondChannel = MainChannel + (uint8)1U;
    Mcpwm_SetPairPulseEdgeCtrl(McpwmId, ChannelConfig->PairId, ChannelConfig->Pec);
    Mcpwm_PairAsymmetricCmd(McpwmId, ChannelConfig->PairId, ChannelConfig->Asym);
    if (COMMON_ENABLE == ChannelConfig->MainChannelOutputEnable)
    {
        Mcpwm_ChannelOutputEnable(McpwmId, (Mcpwm_ChannelIdType)MainChannel);
    }
    else
    {
        Mcpwm_ChannelOutputDisable(McpwmId, (Mcpwm_ChannelIdType)MainChannel);
    }

    if (COMMON_ENABLE == ChannelConfig->SecondChannelOutputEnable)
    {
        Mcpwm_ChannelOutputEnable(McpwmId, (Mcpwm_ChannelIdType)SecondChannel);
    }
    else
    {
        Mcpwm_ChannelOutputDisable(McpwmId, (Mcpwm_ChannelIdType)SecondChannel);
    }
}

/**
 * @brief       MCPWM set channel pair config1 Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Complementary PWM Output Channel Config.
 *
 * @return none
 *
 */
static void Mcpwm_SetChannelPairCfg1(const Mcpwm_IdType                          McpwmId,
                                     const Mcpwm_CompPwmChannelConfigType *const ChannelConfig)
{
    const uint8 MainChannel = (uint8)ChannelConfig->PairId << 1U;
    const uint8 SecondChannel = MainChannel + (uint8)1U;
    Mcpwm_SetChannelPulsePol(McpwmId, (Mcpwm_ChannelIdType)MainChannel, ChannelConfig->PulsePol);
    Mcpwm_SetChannelPolarity(McpwmId, (Mcpwm_ChannelIdType)MainChannel, ChannelConfig->Polarity);
    Mcpwm_SetChannelPolarity(McpwmId, (Mcpwm_ChannelIdType)SecondChannel, ChannelConfig->Polarity);
    Mcpwm_SetChannelCVal(McpwmId, (Mcpwm_ChannelIdType)MainChannel,
                         ChannelConfig->MainCompareValue);
    Mcpwm_SetChannelCVal(McpwmId, (Mcpwm_ChannelIdType)SecondChannel,
                         ChannelConfig->SecondCompareValue);
    Mcpwm_SetChannelOffValue(McpwmId, (Mcpwm_ChannelIdType)MainChannel,
                             ChannelConfig->MainChannelOffVal);
    Mcpwm_SetChannelOffValue(McpwmId, (Mcpwm_ChannelIdType)SecondChannel,
                             ChannelConfig->SecondChannelOffVal);
    Mcpwm_ChannelMatchTriggerModeConfig(McpwmId, (Mcpwm_ChannelIdType)MainChannel,
                                        ChannelConfig->MainChannelMatchTrigMode);
    Mcpwm_ChannelMatchTriggerModeConfig(McpwmId, (Mcpwm_ChannelIdType)SecondChannel,
                                        ChannelConfig->SecondChannelMatchTrigMode);
    Mcpwm_SetChannelCVMode(McpwmId, (Mcpwm_ChannelIdType)MainChannel,
                           ChannelConfig->MainChannelCVMode);
    Mcpwm_SetChannelCVMode(McpwmId, (Mcpwm_ChannelIdType)SecondChannel,
                           ChannelConfig->SecondChannelCVMode);
}
/**
 * @brief       MCPWM set channel pair config2 Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Complementary PWM Output Channel Config.
 *
 * @return none
 *
 */
static void Mcpwm_SetChannelPairCfg2(const Mcpwm_IdType                          McpwmId,
                                     const Mcpwm_CompPwmChannelConfigType *const ChannelConfig)
{
    const uint8 MainChannel = (uint8)ChannelConfig->PairId << 1U;
    const uint8 SecondChannel = MainChannel + (uint8)1U;
    if (COMMON_ENABLE == ChannelConfig->FaultCtrlEnable)
    {
        Mcpwm_SetChannelSafeStatusValForFaultA(McpwmId, (Mcpwm_ChannelIdType)MainChannel,
                                               ChannelConfig->MainSafeStatusForFaultA);
        Mcpwm_SetChannelSafeStatusValForFaultB(McpwmId, (Mcpwm_ChannelIdType)MainChannel,
                                               ChannelConfig->MainSafeStatusForFaultB);
        Mcpwm_SetChannelSafeStatusValForFaultA(McpwmId, (Mcpwm_ChannelIdType)SecondChannel,
                                               ChannelConfig->SecondSafeStatusForFaultA);
        Mcpwm_SetChannelSafeStatusValForFaultB(McpwmId, (Mcpwm_ChannelIdType)SecondChannel,
                                               ChannelConfig->SecondSafeStatusForFaultB);
    }
    else
    {
        /*do nothing*/
    }
    Mcpwm_PairCombineCmd(McpwmId, ChannelConfig->PairId, COMMON_ENABLE);
    Mcpwm_SetDeadtimeVal(McpwmId, ChannelConfig->PairId, ChannelConfig->DeadTimeVal);
    Mcpwm_PairFaultCtrlCmd(McpwmId, ChannelConfig->PairId, ChannelConfig->FaultCtrlEnable);
    Mcpwm_PairDeadtimeCmd(McpwmId, ChannelConfig->PairId, ChannelConfig->DeadTimeEnable);
    Mcpwm_PairSynchronizationCmd(McpwmId, ChannelConfig->PairId, ChannelConfig->CVUpdateEnable);
}

/**
 * @brief       MCPWM independent PWM channel config0 Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Independent PWM Output Channel Config.
 *
 * @return none
 *
 */
static void
Mcpwm_IndependentPwmChannelConfig0(const Mcpwm_IdType                      McpwmId,
                                   const Mcpwm_PwmChannelConfigType *const ChannelConfig)
{
    if (COMMON_ENABLE == ChannelConfig->ChannelOutputEnable)
    {
        Mcpwm_ChannelOutputEnable(McpwmId, ChannelConfig->ChannelId);
    }
    else
    {
        Mcpwm_ChannelOutputDisable(McpwmId, ChannelConfig->ChannelId);
    }
    Mcpwm_SetChannelPulsePol(McpwmId, ChannelConfig->ChannelId, ChannelConfig->PulsePol);
    Mcpwm_SetChannelCVMode(McpwmId, ChannelConfig->ChannelId, ChannelConfig->CVMode);
    Mcpwm_SetChannelPolarity(McpwmId, ChannelConfig->ChannelId, ChannelConfig->Polarity);
    Mcpwm_SetChannelCVal(McpwmId, ChannelConfig->ChannelId, ChannelConfig->CompareValue);
    Mcpwm_SetChannelOffValue(McpwmId, ChannelConfig->ChannelId, ChannelConfig->ChannelOffVal);
    Mcpwm_ChannelMatchTriggerModeConfig(McpwmId, ChannelConfig->ChannelId,
                                        ChannelConfig->ChannelMatchTrigMode);
}

/**
 * @brief       MCPWM independent PWM channel config0 Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Independent PWM Output Channel Config.
 *
 * @return none
 *
 */
static void
Mcpwm_IndependentPwmChannelConfig1(const Mcpwm_IdType                      McpwmId,
                                   const Mcpwm_PwmChannelConfigType *const ChannelConfig)
{
    const uint8 PairChId = (uint8)ChannelConfig->ChannelId >> 1U;
    if (COMMON_ENABLE == ChannelConfig->FaultCtrlEnable)
    {
        Mcpwm_SetChannelSafeStatusValForFaultA(McpwmId, ChannelConfig->ChannelId,
                                               ChannelConfig->SafeStatusForFaultA);
        Mcpwm_SetChannelSafeStatusValForFaultB(McpwmId, ChannelConfig->ChannelId,
                                               ChannelConfig->SafeStatusForFaultB);
    }
    else
    {
        /*do nothing */
    }

    Mcpwm_PairCombineCmd(McpwmId, (Mcpwm_PairIdType)PairChId, COMMON_DISABLE);
    Mcpwm_PairFaultCtrlCmd(McpwmId, (Mcpwm_PairIdType)PairChId, ChannelConfig->FaultCtrlEnable);
    Mcpwm_PairSynchronizationCmd(McpwmId, (Mcpwm_PairIdType)PairChId,
                                 ChannelConfig->CVUpdateEnable);
}

/** @} end of group Mcpwm_Private_FunctionDefinition */

/** @defgroup Mcpwm_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      MCPWM0 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm0_Ch_DriverIrqHandler(void)
{
    Mcpwm_ChIntHandler(MCPWM0_ID);
}

/**
 * @brief      MCPWM0 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm0_Fault_DriverIrqHandler(void)
{
    Mcpwm_FaultIntHandler(MCPWM0_ID);
}

/**
 * @brief      MCPWM0 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm0_Overflow_DriverIrqHandler(void)
{
    Mcpwm_OverflowIntHandler(MCPWM0_ID);
}

/**
 * @brief      MCPWM0 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm0_Rlfl_DriverIrqHandler(void)
{
    Mcpwm_RlflIntHandler(MCPWM0_ID);
}

/**
 * @brief      MCPWM1 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm1_Ch_DriverIrqHandler(void)
{
    Mcpwm_ChIntHandler(MCPWM1_ID);
}

/**
 * @brief      MCPWM1 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm1_Fault_DriverIrqHandler(void)
{
    Mcpwm_FaultIntHandler(MCPWM1_ID);
}

/**
 * @brief      MCPWM1 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm1_Overflow_DriverIrqHandler(void)
{
    Mcpwm_OverflowIntHandler(MCPWM1_ID);
}

/**
 * @brief      MCPWM1 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm1_Rlfl_DriverIrqHandler(void)
{
    Mcpwm_RlflIntHandler(MCPWM1_ID);
}

#if (MCPWM_INSTANCE_NUM == 3U)
/**
 * @brief      MCPWM2 Channel IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm2_Ch_DriverIrqHandler(void)
{
    Mcpwm_ChIntHandler(MCPWM2_ID);
}

/**
 * @brief      MCPWM2 Fault IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm2_Fault_DriverIrqHandler(void)
{
    Mcpwm_FaultIntHandler(MCPWM2_ID);
}

/**
 * @brief      MCPWM2 Overflow IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm2_Overflow_DriverIrqHandler(void)
{
    Mcpwm_OverflowIntHandler(MCPWM2_ID);
}

/**
 * @brief      MCPWM2 Rlfl IRQHandler
 *
 * @param[in]  none
 *
 * @return    none
 *
 */
void Mcpwm2_Rlfl_DriverIrqHandler(void)
{
    Mcpwm_RlflIntHandler(MCPWM2_ID);
}
#endif

/**
  * @brief       MCPWM Start counter with clock configuration
  *
  * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID, ... .
  * @param[in]  ClkSource:    Select MCPWM clock source:
  *                                  - MCPWM_CLK_SOURCE_CORE
                                     - MCPWM_CLK_SOURCE_FUNCTION
  *                                  - MCPWM_CLK_SOURCE_EXTERNAL
  * @param[in]  Divider:      Select MCPWM clock Divider.
  *
  * @return none
  *
  */
void Mcpwm_ClockSourceConfig(const Mcpwm_IdType McpwmId, const Mcpwm_ClkSourceType ClkSource,
                             const Mcpwm_ClkDivideType Divider)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMx->MCPWM_TIMEBASE.CKSRC = (uint32)ClkSource;
    MCPWMx->MCPWM_TIMEBASE.PSDIV = (uint32)Divider;
    MCPWMx->MCPWM_TIMEBASE.PS_EN = (uint32)1U;
    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Start counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return none
 *
 */
void Mcpwm_StartCounter(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId)
{
    boolean GlobalUnlockResult;
    uint32  RegVal;

    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_GLBCR;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMwx->MCPWM_GLBCR =
        (uint32)(RegVal | (uint32)((uint32)MCPWM_CONTER_MASK << ((uint32)CounterId)));

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Stop counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return none
 *
 */
void Mcpwm_StopCounter(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId)
{
    boolean          GlobalUnlockResult;
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_GLBCR;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMwx->MCPWM_GLBCR =
        (uint32)(RegVal & (uint32)(~((uint32)MCPWM_CONTER_MASK << ((uint32)CounterId))));

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Start Global counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 *
 * @return none
 *
 */
void Mcpwm_StartGlobalCounter(const Mcpwm_IdType McpwmId)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMx->MCPWM_GLBCR.GLBCNTEN = 1U;

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Stop Global counter
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 *
 * @return none
 *
 */
void Mcpwm_StopGlobalCounter(const Mcpwm_IdType McpwmId)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMx->MCPWM_GLBCR.GLBCNTEN = 0U;

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set Counter Counting Mode Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 * @param[in]  countingMode:   Counter Counting Mode.
 *
 * @return none
 *
 */
void Mcpwm_SetCountingMode(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                           const Mcpwm_CountingModeType CountingMode)
{
    boolean          GlobalUnlockResult;
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_GLBCR;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    if (MCPWM_COUNTING_UP == CountingMode)
    {
        MCPWMwx->MCPWM_GLBCR =
            RegVal & ((uint32) ~((uint32)MCPWM_CNTMODE_MASK << ((uint32)CounterId)));
    }
    else
    {
        MCPWMwx->MCPWM_GLBCR = RegVal | (uint32)((uint32)MCPWM_CNTMODE_MASK << ((uint32)CounterId));
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Get Counter Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return Counter Value
 *
 */
uint16 Mcpwm_GetCounterVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId)
{
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    return (uint16)(MCPWMx->MCPWM_CNT[CounterId].CNT);
}

/**
 * @brief       MCPWM Set Counter Mod(Max) Value Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:  Select the counter ID: MCPWM_COUNTER_0 ...
 * @param[in]  modVal:     Counter MOD value.
 *
 * @return none
 *
 */
void Mcpwm_SetCounterModVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                            const uint16 ModVal)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_MOD[CounterId].MOD = (uint32)ModVal;
}

/**
 * @brief       MCPWM Get Counter MOD Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return Counter MOD Value
 *
 */
uint16 Mcpwm_GetCounterModVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId)
{
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    return (uint16)(MCPWMx->MCPWM_MOD[CounterId].MOD);
}

/**
 * @brief       MCPWM Load Counter Init Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID, ... .
 * @param[in]  CounterId:      Select the counter ID: MCPWM_COUNTER_0 ...
 *
 * @return none
 *
 */
void Mcpwm_LoadCounterInitialVal(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_CNT[CounterId].CNT = (uint16)0x0U;
}

/**
 * @brief       MCPWM Set deadtime Value Function
 *
 * @param[in]  McpwmId:         Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  deadtimeVal:     Deadtime value, max value is 0xFFF.
 * @param[in]  PairId:          Select pair id for MCPWM.
 *
 * @return none
 *
 */
void Mcpwm_SetDeadtimeVal(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                          const uint16 DeadtimeVal)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMx->MCPWM_DTVAL[PairId].DTVAL = (uint32)DeadtimeVal;

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Get deadtime Value Function
 *
 * @param[in]  McpwmId:        Select the MCPWM ID: MCPWM0_ID, ... .
 * @param[in]  PairId:          Select pair id for MCPWM.
 *
 * @return Deadtime Value
 *
 */
uint16 Mcpwm_GetDeadtimeVal(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId)
{
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    return (uint16)(MCPWMx->MCPWM_DTVAL[PairId].DTVAL);
}

/**
 * @brief       MCPWM Set MOD Dither  Function
 *
 * @param[in]  McpwmId:     Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:          Select pair id for MCPWM.
 * @param[in]  ModDither:   Mod dither value, max value is 0x1F.
 *
 * @return none
 *
 */
void Mcpwm_SetModDither(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                        const uint8 ModDither)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    MCPWMx->MCPWM_MOD_DITHER[PairId].MOD_DITHER = (uint32)ModDither;
}

/**
 * @brief       MCPWM enable channel output Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Mcpwm_ChannelOutputEnable(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_GLBCR;
    MCPWMwx->MCPWM_GLBCR = RegVal | ((uint32)1U << (uint32)ChannelId);
}

/**
 * @brief       MCPWM disable channel output Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return none
 *
 */
void Mcpwm_ChannelOutputDisable(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_GLBCR;
    MCPWMwx->MCPWM_GLBCR = RegVal & (~((uint32)1U << ((uint32)ChannelId)));
}

/**
 * @brief       MCPWM DMA function enable/disable for selected channel
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  Cmd:        Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_DMACmd(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                  const Common_ControlStateType Cmd)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_CFG[ChannelId];

    MCPWMwx->MCPWM_CFG[ChannelId] =
        (((RegVal & (~(uint32)(MCPWM_DMA_MASK))) | ((uint32)Cmd << (MCPWM_DMA_SHIFT))) |
         MCPWM_CHF_MASK);
}

/**
 * @brief       MCPWM get channel output Status function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 *
 * @return mcpwm output Status
 *
 */
Mcpwm_PinStatusType Mcpwm_GetChannelOutputStatus(const Mcpwm_IdType        McpwmId,
                                                 const Mcpwm_ChannelIdType ChannelId)
{
    Mcpwm_PinStatusType     Ret;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    if ((uint32)MCPWMx->MCPWM_CFG[ChannelId].CHOS == 1U)
    {
        Ret = MCPWM_HIGH;
    }
    else
    {
        Ret = MCPWM_LOW;
    }

    return Ret;
}

/**
 * @brief       MCPWM set channel pulse Polarity for selected channel
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  Cpp:        MCPWM pulse Polarity.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelPulsePol(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Mcpwm_PulsePolarityType Cpp)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_CFG[ChannelId];

    MCPWMwx->MCPWM_CFG[ChannelId] =
        (((RegVal & (~(uint32)(MCPWM_CPP_MASK))) | (uint32)Cpp) | MCPWM_CHF_MASK);
}

/**
 * @brief       MCPWM Set  Compare Value Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  CVal:       Compare Value.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelCVal(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                          const uint16 CVal)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_CV[ChannelId].CV = (uint32)CVal;
}

/**
 * @brief       MCPWM Get Compare Value Function
 *
 * @param[in]   McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]   ChannelId:  Select channel ID.
 *
 * @return Compare Value
 *
 */
uint16 Mcpwm_GetChannelCVal(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId)
{
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    return ((uint16)(MCPWMx->MCPWM_CV[ChannelId].CV));
}

/**
 * @brief       MCPWM Set  CVal Dither Value Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  CvDither:   Compare Value Dither, max value is 0x1F.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelCVDither(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const uint8 CvDither)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_CV_DITHER[ChannelId].CV_DITHER = (uint32)CvDither;
}

/**
 * @brief       MCPWM Set  channel output value when counter is off
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select channel ID.
 * @param[in]  Level:      Low_Level/high_Level for channel output.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelOffValue(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Common_LevelType Level)
{
    uint32           RegVal;
    boolean          GlobalUnlockResult;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_OUTCR;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    if (COMMON_LEVEL_LOW == Level)
    {
        MCPWMwx->MCPWM_OUTCR =
            RegVal & (uint32)(~((uint32)MCPWM_CHANNELOUTPUT_MASK << ((uint32)ChannelId)));
    }
    else
    {
        MCPWMwx->MCPWM_OUTCR = RegVal | ((uint32)MCPWM_CHANNELOUTPUT_MASK << ((uint32)ChannelId));
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM set channel output Polarity for selected channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId: Select Channel Id.
 * @param[in]  Pol:       Output Polarity.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelPolarity(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Mcpwm_PolarityType Pol)
{
    uint32           RegVal;
    boolean          GlobalUnlockResult;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_OUTCR;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    if (MCPWM_POL_ACTIVE_HIGH == Pol)
    {
        /*output Polarity: high Level is active*/
        MCPWMwx->MCPWM_OUTCR = RegVal & (~((uint32)1U << ((uint32)ChannelId)));
    }
    else
    {
        /*output Polarity: low Level is active*/
        MCPWMwx->MCPWM_OUTCR = RegVal | ((uint32)1U << ((uint32)ChannelId));
    }
    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set channel match trigger Cmd enable/disable Function
 *
 * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  TriggerMode:  Channel Match Trigger Mode .
 *
 * @return none
 *
 */
void Mcpwm_ChannelMatchTriggerModeConfig(const Mcpwm_IdType           McpwmId,
                                         const Mcpwm_ChannelIdType    ChannelId,
                                         const Mcpwm_MatchTriggerType TriggerMode)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_OUTTRIG;
    RegVal &= ~(uint32)((uint32)MCPWM_TRIGGERMODEMASK << ((uint32)ChannelId << 1U));
    RegVal |= (uint32)(((uint32)TriggerMode << ((uint32)ChannelId << 1U)) | MCPWM_TRIG_MASK);
    MCPWMwx->MCPWM_OUTTRIG = RegVal;
}

/**
 * @brief       MCPWM Set init trigger Cmd enable/disable Function
 *
 * @param[in]  McpwmId: Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:     Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_InitTriggerCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_OUTTRIG;

    MCPWMwx->MCPWM_OUTTRIG = (((RegVal & (~(uint32)(MCPWM_INITTRIGE_MASK))) |
                               (((uint32)Cmd) << (MCPWM_INITTRIGE_SHIFT))) |
                              (MCPWM_TRIG_MASK));
}

/**
 * @brief       MCPWM Set end trigger Cmd enable/disable Function
 *
 * @param[in]  McpwmId: Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:     Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_EndTriggerCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_OUTTRIG;

    MCPWMwx->MCPWM_OUTTRIG =
        (((RegVal & (~(uint32)(MCPWM_ENDTRIGE_MASK))) | (((uint32)Cmd) << (MCPWM_ENDTRIGE_SHIFT))) |
         (MCPWM_TRIG_MASK));
}

/**
 * @brief       MCPWM Set  channel output software control value
 *
 * @param[in]  McpwmId:         Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:       Select channel ID.
 * @param[in]  OutputValue:     inactive/active for channel output.
 *                                          determine the output level together with polarity
 *
 * Note: Donot Call this function more than one time before PWM synchronization
 * event occur When SYNCOSWC = MCPWM_UPDATE_PWM_SYN.
 *
 * @return none
 *
 */
void Mcpwm_SetChannelOCV(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                         const Mcpwm_OutputValueType OutputValue)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_OUTSWCR;

    if (MCPWM_INACTIVE_VALUE == OutputValue)
    {
        MCPWMwx->MCPWM_OUTSWCR =
            RegVal & (~((uint32)MCPWM_CHANNELOUTPUT_MASK << ((uint32)ChannelId)));
    }
    else
    {
        MCPWMwx->MCPWM_OUTSWCR = RegVal | ((uint32)MCPWM_CHANNELOUTPUT_MASK << ((uint32)ChannelId));
    }
}

/**
 * @brief       MCPWM Set channel output software control enable/disable Function
 *
 * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:    Select channel id .
 * @param[in]  Cmd:          Enable/disable.
 *
 * Note: Donot Call this function more than one time before PWM synchronization
 * event occur When SYNCOSWC = MCPWM_UPDATE_PWM_SYN.
 *
 * @return none
 *
 */
void Mcpwm_ChannelOCCmd(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                        const Common_ControlStateType Cmd)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_OUTSWCR;

    if (COMMON_DISABLE == Cmd)
    {
        MCPWMwx->MCPWM_OUTSWCR = RegVal & (~((uint32)1U << ((uint32)ChannelId)));
    }
    else
    {
        MCPWMwx->MCPWM_OUTSWCR = RegVal | ((uint32)1U << ((uint32)ChannelId));
    }
}

/**
 * @brief       MCPWM Config  output software control for All channels
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Config:     Config values.
 *
 * @return none
 *
 */
void Mcpwm_ConfigAllOutputSoftwareControl(const Mcpwm_IdType McpwmId, const uint16 Config)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_OUTSWCR & (uint32)MCPWM_OUTSWCR_MASK;

    MCPWMwx->MCPWM_OUTSWCR = RegVal | (uint32)Config;
}
/**
 * @brief       MCPWM Set combine enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairCombineCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                          const Common_ControlStateType Cmd)
{

    boolean          GlobalUnlockResult;
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_PCR;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    if (COMMON_DISABLE == Cmd)
    {
        MCPWMwx->MCPWM_PCR = (RegVal & (uint32)(~((uint32)MCPWM_PCRCOMBMASK
                                                  << ((uint32)PairId * MCPWM_EIGHTSHIFT_MASK))));
    }
    else
    {
        MCPWMwx->MCPWM_PCR =
            (RegVal | ((uint32)MCPWM_PCRCOMBMASK << ((uint32)PairId * MCPWM_EIGHTSHIFT_MASK)));
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set pulse edge control for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  pec:       MCPWM pulse edge control.
 *
 * @return none
 *
 */
void Mcpwm_SetPairPulseEdgeCtrl(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                                const Mcpwm_PusleEdgeCtrlType Pec)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (PairId)
    {
        case MCPWM_PAIR_CHANNEL_0:
            MCPWMx->MCPWM_PCR.CVSEL0 = (uint32)Pec & 1U;
            MCPWMx->MCPWM_PCR.PEC0 = ((uint32)Pec >> 1U) & 1U;
            break;

        case MCPWM_PAIR_CHANNEL_1:
            MCPWMx->MCPWM_PCR.CVSEL1 = (uint32)Pec & 1U;
            MCPWMx->MCPWM_PCR.PEC1 = ((uint32)Pec >> 1U) & 1U;
            break;

        case MCPWM_PAIR_CHANNEL_2:
            MCPWMx->MCPWM_PCR.CVSEL2 = (uint32)Pec & 1U;
            MCPWMx->MCPWM_PCR.PEC2 = ((uint32)Pec >> 1U) & 1U;
            break;

        case MCPWM_PAIR_CHANNEL_3:
            MCPWMx->MCPWM_PCR.CVSEL3 = (uint32)Pec & 1U;
            MCPWMx->MCPWM_PCR.PEC3 = ((uint32)Pec >> 1U) & 1U;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set Asymmetric PWM output enable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id.
 * @param[in]  Asym:      MCPWM Asymmetric PWM output enable.
 * @return none
 *
 */
void Mcpwm_PairAsymmetricCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                             const Mcpwm_AsymType Asym)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (PairId)
    {
        case MCPWM_PAIR_CHANNEL_0:
            MCPWMx->MCPWM_PCR.ASYMEN0 = (uint32)Asym;
            break;

        case MCPWM_PAIR_CHANNEL_1:
            MCPWMx->MCPWM_PCR.ASYMEN1 = (uint32)Asym;
            break;

        case MCPWM_PAIR_CHANNEL_2:
            MCPWMx->MCPWM_PCR.ASYMEN2 = (uint32)Asym;
            break;

        case MCPWM_PAIR_CHANNEL_3:
            MCPWMx->MCPWM_PCR.ASYMEN3 = (uint32)Asym;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set enable/disable Synchronization of CV(n) and CV(n+1) for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairSynchronizationCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                                  const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (PairId)
    {
        case MCPWM_PAIR_CHANNEL_0:
            MCPWMx->MCPWM_PCR.SYNCEN0 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_1:
            MCPWMx->MCPWM_PCR.SYNCEN1 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_2:
            MCPWMx->MCPWM_PCR.SYNCEN2 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_3:
            MCPWMx->MCPWM_PCR.SYNCEN3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM Set deadtime insertion enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairDeadtimeCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                           const Common_ControlStateType Cmd)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (PairId)
    {
        case MCPWM_PAIR_CHANNEL_0:
            MCPWMx->MCPWM_PCR.DTEN0 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_1:
            MCPWMx->MCPWM_PCR.DTEN1 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_2:
            MCPWMx->MCPWM_PCR.DTEN2 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_3:
            MCPWMx->MCPWM_PCR.DTEN3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set fault control enable/disable for pairs of channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  PairId:    Select pair id .
 * @param[in]  Cmd:       Enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_PairFaultCtrlCmd(const Mcpwm_IdType McpwmId, const Mcpwm_PairIdType PairId,
                            const Common_ControlStateType Cmd)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (PairId)
    {
        case MCPWM_PAIR_CHANNEL_0:
            MCPWMx->MCPWM_PCR.FCTLEN0 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_1:
            MCPWMx->MCPWM_PCR.FCTLEN1 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_2:
            MCPWMx->MCPWM_PCR.FCTLEN2 = (uint32)Cmd;
            break;

        case MCPWM_PAIR_CHANNEL_3:
            MCPWMx->MCPWM_PCR.FCTLEN3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set fault input filter value
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  FilterVal: Fault input filter value(max value is 0xF, 0 is disabled).
 *
 * @return none
 *
 */
void Mcpwm_SetFaultFilterVal(const Mcpwm_IdType McpwmId, const uint8 FilterVal)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_FLTCR.FIFVAL = (uint32)FilterVal;
}

/**
 * @brief       MCPWM set fault input filter enable/disable for selected input channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_FaultFilterCmd(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId,
                          const Common_ControlStateType Cmd)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (InputId)
    {
        case MCPWM_FAULT_CHANNEL_0:
            MCPWMx->MCPWM_FLTCR.FIFEN0 = (uint32)Cmd;
            break;

        case MCPWM_FAULT_CHANNEL_1:
            MCPWMx->MCPWM_FLTCR.FIFEN1 = (uint32)Cmd;
            break;

        case MCPWM_FAULT_CHANNEL_2:
            MCPWMx->MCPWM_FLTCR.FIFEN2 = (uint32)Cmd;
            break;

        case MCPWM_FAULT_CHANNEL_3:
            MCPWMx->MCPWM_FLTCR.FIFEN3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set fault output State
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  State:     Inactive State / tri-State, if inactive State,
 *                        the safe State is decided by FLTASS and FLTBSS.
 *
 * @return none
 *
 */
void Mcpwm_SetFaultOutputState(const Mcpwm_IdType McpwmId, const Mcpwm_FaultSafeStateType State)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMx->MCPWM_FLTCR.FSTATE = (uint32)State;

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM Set fault clear Mode
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Mode:      Fault clear Mode.
 *
 * @return none
 *
 */
void Mcpwm_SetFaultClearMode(const Mcpwm_IdType McpwmId, const Mcpwm_FaultClearModeType Mode)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    MCPWMx->MCPWM_FLTCR.FLTCM = (uint32)Mode;

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM set fault input channel Polarity for selected input channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Pol:       Fault input channel Polarity.
 *
 * @return none
 *
 */
void Mcpwm_SetFaultInputPolarity(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId,
                                 const Mcpwm_PolarityType Pol)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (InputId)
    {
        case MCPWM_FAULT_CHANNEL_0:
            MCPWMx->MCPWM_FLTCR.FLTPOL0 = (uint32)Pol;
            break;

        case MCPWM_FAULT_CHANNEL_1:
            MCPWMx->MCPWM_FLTCR.FLTPOL1 = (uint32)Pol;
            break;

        case MCPWM_FAULT_CHANNEL_2:
            MCPWMx->MCPWM_FLTCR.FLTPOL2 = (uint32)Pol;
            break;

        case MCPWM_FAULT_CHANNEL_3:
            MCPWMx->MCPWM_FLTCR.FLTPOL3 = (uint32)Pol;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM set fault input enable/disable for selected input channel
 *
 * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:   Select fault input channel Id.
 * @param[in]  Cmd:       Fault input enable/disable.
 *
 * @return none
 *
 */
void Mcpwm_FaultInputCmd(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId,
                         const Common_ControlStateType Cmd)
{
    boolean           GlobalUnlockResult;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    switch (InputId)
    {
        case MCPWM_FAULT_CHANNEL_0:
            MCPWMx->MCPWM_FLTCR.FLTEN0 = (uint32)Cmd;
            break;

        case MCPWM_FAULT_CHANNEL_1:
            MCPWMx->MCPWM_FLTCR.FLTEN1 = (uint32)Cmd;
            break;

        case MCPWM_FAULT_CHANNEL_2:
            MCPWMx->MCPWM_FLTCR.FLTEN2 = (uint32)Cmd;
            break;

        case MCPWM_FAULT_CHANNEL_3:
            MCPWMx->MCPWM_FLTCR.FLTEN3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
  * @brief       MCPWM set selectd channel safe Status value for fault Group A(fault
                 input 0 and fault input 1).
  *
  * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
  * @param[in]  ChannelId: Select channel Id.
  * @param[in]  Level:     Safe Status Level: low Level/high Level.
  *
  * @return none
  *
  */
void Mcpwm_SetChannelSafeStatusValForFaultA(const Mcpwm_IdType        McpwmId,
                                            const Mcpwm_ChannelIdType ChannelId,
                                            const Common_LevelType    Level)
{
    boolean          GlobalUnlockResult;
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_FLTASS;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    if (COMMON_LEVEL_LOW == Level)
    {
        MCPWMwx->MCPWM_FLTASS = RegVal & (~((uint32)1U << ((uint32)ChannelId)));
    }
    else
    {
        MCPWMwx->MCPWM_FLTASS = RegVal | ((uint32)1U << ((uint32)ChannelId));
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
  * @brief       MCPWM set selectd channel safe Status value for fault Group B(fault
                 input 2 and fault input 3).
  *
  * @param[in]  McpwmId:   Select the MCPWM ID: MCPWM0_ID.
  * @param[in]  ChannelId: Select channel Id.
  * @param[in]  Level:     Safe Status Level: low Level/high Level.
  *
  * @return none
  *
  */
void Mcpwm_SetChannelSafeStatusValForFaultB(const Mcpwm_IdType        McpwmId,
                                            const Mcpwm_ChannelIdType ChannelId,
                                            const Common_LevelType    Level)
{
    boolean          GlobalUnlockResult;
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    RegVal = MCPWMwx->MCPWM_FLTBSS;
    GlobalUnlockResult = Mcpwm_UnlockRegAccess(McpwmId);

    if (COMMON_LEVEL_LOW == Level)
    {
        MCPWMwx->MCPWM_FLTBSS = RegVal & (~((uint32)1U << ((uint32)ChannelId)));
    }
    else
    {
        MCPWMwx->MCPWM_FLTBSS = RegVal | ((uint32)1U << ((uint32)ChannelId));
    }

    Mcpwm_LockRegAccess(McpwmId, GlobalUnlockResult);
}

/**
 * @brief       MCPWM output software control config Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  Config:     Software Control Config.
 *
 * @Note: This  function cannot be used when SYNCOSWC = MCPWM_UPDATE_PWM_SYN:
 * OUTSWCR register is updated with its buffer value only by PWM synchronization
 *
 * @return none
 *
 */
void Mcpwm_OutputSWCtrlConfig(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                              const Mcpwm_OutputSWCtrlConfigType *const Config)
{
    COMMON_ASSERT(NULL_PTR != Config);
    Mcpwm_SetChannelOCV(McpwmId, ChannelId, Config->OutputSWCtrlVal);
    Mcpwm_ChannelOCCmd(McpwmId, ChannelId, Config->OutputSWCtrlEnable);
}

/**
 * @brief       MCPWM get match trigger flag Function when any channel match trigger
 *              is generated, this flag is set by hardware.
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 *
 * @return flag Status
 *
 */
Common_FlagStatusType Mcpwm_GetMatchTriggerFlag(const Mcpwm_IdType McpwmId)
{
    Common_FlagStatusType   Ret;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    if ((uint32)MCPWMx->MCPWM_OUTTRIG.TRIGF == 1U)
    {
        Ret = COMMON_SET;
    }
    else
    {
        Ret = COMMON_RESET;
    }

    return Ret;
}

/**
 * @brief       MCPWM independent PWM channel config Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Independent PWM Output Channel Config.
 *
 * @return none
 *
 */
void Mcpwm_IndependentPwmChannelConfig(const Mcpwm_IdType                      McpwmId,
                                       const Mcpwm_PwmChannelConfigType *const ChannelConfig)
{

    COMMON_ASSERT(NULL_PTR != ChannelConfig);
    Mcpwm_IndependentPwmChannelConfig0(McpwmId, ChannelConfig);
    Mcpwm_IndependentPwmChannelConfig1(McpwmId, ChannelConfig);
}

/**
 * @brief       MCPWM initialise independent PWM output config Function
 *
 * @param[in]  McpwmId:    Selected the MCPWM ID: MCPWM0_ID.
 * @param[in]  CounterId:  Selected Counter ID.
 * @param[in]  Config:     Independent PWM Output Config.
 *
 * @return none
 *
 */
void Mcpwm_OutputIndependentPwmConfig(const Mcpwm_IdType               McpwmId,
                                      const Mcpwm_CounterIdType        CounterId,
                                      const Mcpwm_PwmConfigType *const Config)
{
    COMMON_ASSERT(NULL_PTR != Config);
    Mcpwm_IndependentPwmChannelConfig(McpwmId, Config->MainpwmChConfig);
    Mcpwm_IndependentPwmChannelConfig(McpwmId, Config->SecondpwmChConfig);

    Mcpwm_SetCountingMode(McpwmId, CounterId, Config->CntMode);
    Mcpwm_SetCounterModVal(McpwmId, CounterId, Config->CounterModVal);
}

/**
 * @brief       MCPWM Complementary PWM channel config Function
 *
 * @param[in]  McpwmId:       Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelConfig: Complementary PWM Output Channel Config.
 *
 * @return none
 * @note channel(n) match value should in range of 1~MOD channel(n+1) match value should in
 *  range 0~MOD-1 in complementary asymmetric center-aligned PWM mode
 *
 */
void Mcpwm_ComplementaryPwmChannelConfig(const Mcpwm_IdType                          McpwmId,
                                         const Mcpwm_CompPwmChannelConfigType *const ChannelConfig)
{
    COMMON_ASSERT(NULL_PTR != ChannelConfig);
    Mcpwm_SetChannelPairCfg0(McpwmId, ChannelConfig);
    Mcpwm_SetChannelPairCfg1(McpwmId, ChannelConfig);
    Mcpwm_SetChannelPairCfg2(McpwmId, ChannelConfig);
}

/**
 * @brief       MCPWM initialise complementary PWM output config Function
 *
 * @param[in]  McpwmId:    Selected the MCPWM ID: MCPWM0_ID.
 * @param[in]  CounterId:  Selected Counter ID.
 * @param[in]  Config:     Complementary PWM Output Config.
 *
 * @return none
 * @note channel(n) match value should in range of 1~MOD channel(n+1) match value should in
 *  range 0~MOD-1 in complementary asymmetric center-aligned PWM mode
 *
 */
void Mcpwm_OutputComplementaryPwmConfig(const Mcpwm_IdType                   McpwmId,
                                        const Mcpwm_CounterIdType            CounterId,
                                        const Mcpwm_CompPwmConfigType *const Config)
{
    COMMON_ASSERT(NULL_PTR != Config);
    Mcpwm_ComplementaryPwmChannelConfig(McpwmId, Config->CPwmChConfig);
    Mcpwm_SetCountingMode(McpwmId, CounterId, Config->CntMode);
    Mcpwm_SetCounterModVal(McpwmId, CounterId, Config->CounterModVal);
}

/**
 * @brief   MCPWM initialise fault control config Function, which used in pwm Mode
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Config:     Fault Control Config.
 *
 * @return none
 *
 */
void Mcpwm_FaultControlConfig(const Mcpwm_IdType                        McpwmId,
                              const Mcpwm_PwmFaultCtrlConfigType *const Config)
{
    uint8 i;
    COMMON_ASSERT(NULL_PTR != Config);
    Mcpwm_SetFaultFilterVal(McpwmId, Config->FaultFilterValue);
    Mcpwm_SetFaultOutputState(McpwmId, Config->Status);
    Mcpwm_SetFaultClearMode(McpwmId, Config->FaultClearMode);

    for (i = 0; i < Config->NumFaultInputChannels; i++)
    {
        Mcpwm_FaultFilterCmd(McpwmId, Config->FaultChannelConfig[i].InputChannel,
                             Config->FaultChannelConfig[i].FaultInputFilterEnable);
        Mcpwm_SetFaultInputPolarity(McpwmId, Config->FaultChannelConfig[i].InputChannel,
                                    Config->FaultChannelConfig[i].FaultInputPolarity);
        Mcpwm_FaultInputCmd(McpwmId, Config->FaultChannelConfig[i].InputChannel,
                            Config->FaultChannelConfig[i].FaultInputChannelEnable);
    }
}

/**
 * @brief       MCPWM enable/disable that Software Trigger activate CNT regsister sync
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_SWTrigCNTSyncCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_SYNC.SWRSTCNT = (uint32)Cmd;
}

/**
 * @brief       MCPWM enable/disable that Software Trigger activate wirte buffer regsister sync
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_SWTrigWRBUFSyncCmd(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_SYNC.SWWRBUF = (uint32)Cmd;
}

/**
 * @brief       MCPWM PWM synchronization software trigger Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 *
 * @return none
 *
 */
void Mcpwm_SyncSoftwareTrigger(const Mcpwm_IdType McpwmId)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_SYNC.SWTRIG = 1U;
}

/**
 * @brief       MCPWM Output Software Control Register update Mode select Function
 *
 * @param[in]  McpwmId:     Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  UpdateMode:  Update Mode.
 *
 * @return none
 *
 */
void Mcpwm_OSWCUpdateModeSelect(const Mcpwm_IdType            McpwmId,
                                const Mcpwm_RegUpdateModeType UpdateMode)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_SYNC.SYNCOSWC = (uint32)UpdateMode;
}

/**
 * @brief       MCPWM CPWM half cycle reload enable/disable Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:  Select counter id for CPWM.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_CPWMHalfCycleReloadCmd(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                                  const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (CounterId)
    {
        case MCPWM_COUNTER_0:
            MCPWMx->MCPWM_RELOAD.CPWMHCR0 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_1:
            MCPWMx->MCPWM_RELOAD.CPWMHCR1 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_2:
            MCPWMx->MCPWM_RELOAD.CPWMHCR2 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_3:
            MCPWMx->MCPWM_RELOAD.CPWMHCR3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM CPWM full cycle reload enable/disable Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:  Select counter id for CPWM.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_CPWMFullCycleReloadCmd(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                                  const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (CounterId)
    {
        case MCPWM_COUNTER_0:
            MCPWMx->MCPWM_RELOAD.CPWMFCR0 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_1:
            MCPWMx->MCPWM_RELOAD.CPWMFCR1 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_2:
            MCPWMx->MCPWM_RELOAD.CPWMFCR2 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_3:
            MCPWMx->MCPWM_RELOAD.CPWMFCR3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM Set reload Frequency Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:  Select counter id for CPWM.
 * @param[in]  Freq:       Reload Frequency, max is 0x1F.
 *
 * @return none
 *
 */
void Mcpwm_SetReloadFreq(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                         const uint8 Freq)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (CounterId)
    {
        case MCPWM_COUNTER_0:
            MCPWMx->MCPWM_LDFREQ.LDFREQ0 = (uint32)Freq;
            break;

        case MCPWM_COUNTER_1:
            MCPWMx->MCPWM_LDFREQ.LDFREQ1 = (uint32)Freq;
            break;

        case MCPWM_COUNTER_2:
            MCPWMx->MCPWM_LDFREQ.LDFREQ2 = (uint32)Freq;
            break;

        case MCPWM_COUNTER_3:
            MCPWMx->MCPWM_LDFREQ.LDFREQ3 = (uint32)Freq;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM Config Reload Param for selected pair of channels Function
 *
 * @param[in]  McpwmId:      Select the MCPWM ID: MCPWM0_ID, MCPWM1_ID.
 * @param[in]  CounterId:    Select counter id .
 * @param[in]  ReloadConfig: Pointer to reload param config struct.
 *
 * @return none
 *
 */
void Mcpwm_ReloadParamConfig(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                             const Mcpwm_ReloadConfigType *const ReloadConfig)
{
    COMMON_ASSERT(NULL_PTR != ReloadConfig);
    Mcpwm_CPWMHalfCycleReloadCmd(McpwmId, CounterId, ReloadConfig->HalfCycleEnable);
    Mcpwm_CPWMFullCycleReloadCmd(McpwmId, CounterId, ReloadConfig->FullCycleEnable);
    Mcpwm_SetReloadFreq(McpwmId, CounterId, ReloadConfig->LoadFrequency);
}

/**
 * @brief       MCPWM Reload Sync Config Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  CounterId:  Select counter id.
 * @param[in]  Cmd:        Enable/Disable.
 *
 * @return none
 *
 */
void Mcpwm_ReloadEnable(const Mcpwm_IdType McpwmId, const Mcpwm_CounterIdType CounterId,
                        const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (CounterId)
    {
        case MCPWM_COUNTER_0:
            MCPWMx->MCPWM_RELOAD.LOADEN0 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_1:
            MCPWMx->MCPWM_RELOAD.LOADEN1 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_2:
            MCPWMx->MCPWM_RELOAD.LOADEN2 = (uint32)Cmd;
            break;

        case MCPWM_COUNTER_3:
            MCPWMx->MCPWM_RELOAD.LOADEN3 = (uint32)Cmd;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM INT mask/unmask Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:    Select interrupt type.
 * @param[in]  IntMask:    Mask/unmask .
 *
 * @return none
 *
 */
void Mcpwm_IntMask(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType,
                   const Common_IntMaskType IntMask)
{
    uint32                        IntStatus;
    uint32                        RegVal;
    const Common_ControlStateType Cmd = (IntMask == COMMON_UNMASK) ? COMMON_ENABLE : COMMON_DISABLE;
    Reg_Mcpwm_WType              *MCPWMwx;
    Reg_Mcpwm_BfType             *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    IntStatus = MCPWMwx->MCPWM_GLBCR;

    switch (IntType)
    {
        case MCPWM_INT_CH0:
        case MCPWM_INT_CH1:
        case MCPWM_INT_CH2:
        case MCPWM_INT_CH3:
        case MCPWM_INT_CH4:
        case MCPWM_INT_CH5:
        case MCPWM_INT_CH6:
        case MCPWM_INT_CH7:
            RegVal = MCPWMwx->MCPWM_CFG[IntType];
            MCPWMwx->MCPWM_CFG[IntType] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            break;
        case MCPWM_INT_RLD0:
        case MCPWM_INT_RLD1:
        case MCPWM_INT_RLD2:
        case MCPWM_INT_RLD3:
        case MCPWM_INT_TO0:
        case MCPWM_INT_TO1:
        case MCPWM_INT_TO2:
        case MCPWM_INT_TO3:
            if (IntMask == COMMON_UNMASK)
            {
                MCPWMwx->MCPWM_GLBCR =
                    (uint32)(IntStatus | ((uint32)1U << (uint32)((uint32)IntType +
                                                                 (uint32)MCPWM_EIGHTSHIFT_MASK)));
            }
            else
            {
                MCPWMwx->MCPWM_GLBCR =
                    (uint32)(IntStatus &
                             (~((uint32)1U << (uint32)((uint32)IntType + MCPWM_EIGHTSHIFT_MASK))));
            }
            break;
        case MCPWM_INT_FAULT:
            MCPWMx->MCPWM_FLTCR.FLTIE = (uint32)Cmd;
            break;

        case MCPWM_INT_ALL:
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_0];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_0] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_1];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_1] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_2];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_2] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_3];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_3] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_4];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_4] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_5];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_5] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_6];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_6] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            RegVal = MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_7];
            MCPWMwx->MCPWM_CFG[(uint32)MCPWM_CHANNEL_7] =
                (uint32)((RegVal & ~(uint32)(MCPWM_CHIE_MASK)) |
                         ((uint32)((uint32)Cmd << MCPWM_CHIE_SHIFT)) | (MCPWM_CHF_MASK));
            MCPWMx->MCPWM_GLBCR.RLDIE0 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.RLDIE1 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.RLDIE2 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.RLDIE3 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.TOIE0 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.TOIE1 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.TOIE2 = (uint32)Cmd;
            MCPWMx->MCPWM_GLBCR.TOIE3 = (uint32)Cmd;
            MCPWMx->MCPWM_FLTCR.FLTIE = (uint32)Cmd;
            break;
        default:
            /* Do nothing */
            break;
    }
}

/**
 * @brief       MCPWM INT Status clear Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:    Select interrupt type.
 *
 * @return none
 *
 */
void Mcpwm_IntClear(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType)
{
    Reg_Mcpwm_WType  *MCPWMwx;
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    switch (IntType)
    {
        case MCPWM_INT_CH0:
        case MCPWM_INT_CH1:
        case MCPWM_INT_CH2:
        case MCPWM_INT_CH3:
        case MCPWM_INT_CH4:
        case MCPWM_INT_CH5:
        case MCPWM_INT_CH6:
        case MCPWM_INT_CH7:
            MCPWMx->MCPWM_CFG[IntType].CHF = 0U;
            break;

        case MCPWM_INT_RLD0:
        case MCPWM_INT_RLD1:
        case MCPWM_INT_RLD2:
        case MCPWM_INT_RLD3:
        case MCPWM_INT_TO0:
        case MCPWM_INT_TO1:
        case MCPWM_INT_TO2:
        case MCPWM_INT_TO3:
            (void)MCPWMwx->MCPWM_GLBSR;
            MCPWMwx->MCPWM_GLBSR =
                ((uint32)((~((uint32)1U << (uint32)IntType)) & MCPWM_WPDIS_CLEARMASK));
            break;
        case MCPWM_INT_FAULT:
            MCPWMx->MCPWM_FLTSR.FAULTFA = 0U;
            MCPWMx->MCPWM_FLTSR.FAULTFB = 0U;
            break;

        case MCPWM_INT_ALL:
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH0].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH1].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH2].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH3].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH4].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH5].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH6].CHF = 0U;
            MCPWMx->MCPWM_CFG[MCPWM_INT_CH7].CHF = 0U;
            MCPWMx->MCPWM_GLBSR.RLDF0 = 0U;
            MCPWMx->MCPWM_GLBSR.RLDF1 = 0U;
            MCPWMx->MCPWM_GLBSR.RLDF2 = 0U;
            MCPWMx->MCPWM_GLBSR.RLDF3 = 0U;
            MCPWMx->MCPWM_GLBSR.TOF0 = 0U;
            MCPWMx->MCPWM_GLBSR.TOF1 = 0U;
            MCPWMx->MCPWM_GLBSR.TOF2 = 0U;
            MCPWMx->MCPWM_GLBSR.TOF3 = 0U;
            MCPWMx->MCPWM_FLTSR.FAULTFA = 0U;
            MCPWMx->MCPWM_FLTSR.FAULTFB = 0U;
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM Get INT Status Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:    Select interrupt type.
 *
 * @return intStatus
 * @note   MCPWM_INT_ALL is invalid as input
 */
Common_IntStatusType Mcpwm_GetIntStatus(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType)
{
    Common_IntStatusType    IntStatus = COMMON_RESET;
    Reg_Mcpwm_WType const  *MCPWMwx;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (IntType)
    {
        case MCPWM_INT_CH0:
        case MCPWM_INT_CH1:
        case MCPWM_INT_CH2:
        case MCPWM_INT_CH3:
        case MCPWM_INT_CH4:
        case MCPWM_INT_CH5:
        case MCPWM_INT_CH6:
        case MCPWM_INT_CH7:
            IntStatus = (Common_IntStatusType)MCPWMx->MCPWM_CFG[IntType].CHF;
            break;

        case MCPWM_INT_RLD0:
        case MCPWM_INT_RLD1:
        case MCPWM_INT_RLD2:
        case MCPWM_INT_RLD3:
        case MCPWM_INT_TO0:
        case MCPWM_INT_TO1:
        case MCPWM_INT_TO2:
        case MCPWM_INT_TO3:
            IntStatus = ((((uint32)MCPWMwx->MCPWM_GLBSR & ((uint32)1U << (uint32)IntType)) != 0U)
                             ? COMMON_SET
                             : COMMON_RESET);
            break;
        case MCPWM_INT_FAULT:
            if ((uint32)MCPWMx->MCPWM_FLTSR.FAULTFA != 0U)
            {
                IntStatus = COMMON_SET;
            }
            else
            {
                /* do nothing*/
            }

            if ((uint32)MCPWMx->MCPWM_FLTSR.FAULTFB != 0U)
            {
                IntStatus = COMMON_SET;
            }
            else
            {
                /* do  nothing */
            }
            break;

        default:
            /* do nothing */
            break;
    }

    return IntStatus;
}

/**
 * @brief       MCPWM Get Fault detection flag Status of fault channel  Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:    Select fault input channel:MCPWM_FAULT_CHANNEL_0,.. .
 *
 * @return intStatus
 *
 */
Common_IntStatusType Mcpwm_GetFaultStatus(const Mcpwm_IdType             McpwmId,
                                          const Mcpwm_FaultChannelIdType InputId)
{
    Common_IntStatusType    IntStatus = COMMON_RESET;
    Reg_Mcpwm_BfType const *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    switch (InputId)
    {
        case MCPWM_FAULT_CHANNEL_0:
            IntStatus = (Common_IntStatusType)MCPWMx->MCPWM_FLTSR.FAULTF0;
            break;

        case MCPWM_FAULT_CHANNEL_1:
            IntStatus = (Common_IntStatusType)MCPWMx->MCPWM_FLTSR.FAULTF1;
            break;

        case MCPWM_FAULT_CHANNEL_2:
            IntStatus = (Common_IntStatusType)MCPWMx->MCPWM_FLTSR.FAULTF2;
            break;

        case MCPWM_FAULT_CHANNEL_3:
            IntStatus = (Common_IntStatusType)MCPWMx->MCPWM_FLTSR.FAULTF3;
            break;

        default:
            /* do nothing */
            break;
    }

    return IntStatus;
}

/**
 * @brief       MCPWM fault Status clear Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  InputId:    Select fault input channel:MCPWM_FAULT_CHANNEL_0,.. .
 *
 * @return none
 *
 */
void Mcpwm_FaultStatusClear(const Mcpwm_IdType McpwmId, const Mcpwm_FaultChannelIdType InputId)
{
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);

    switch (InputId)
    {
        case MCPWM_FAULT_CHANNEL_0:
            MCPWMwx->MCPWM_FLTSR = (~((uint32)MCPWM_FALUT0_INT_MASK));
            break;

        case MCPWM_FAULT_CHANNEL_1:
            MCPWMwx->MCPWM_FLTSR = (~((uint32)MCPWM_FALUT1_INT_MASK));
            break;

        case MCPWM_FAULT_CHANNEL_2:
            MCPWMwx->MCPWM_FLTSR = (~((uint32)MCPWM_FALUT2_INT_MASK));
            break;

        case MCPWM_FAULT_CHANNEL_3:
            MCPWMwx->MCPWM_FLTSR = (~((uint32)MCPWM_FALUT3_INT_MASK));
            break;

        default:
            /* do nothing */
            break;
    }
}

/**
 * @brief       MCPWM any channel match trigger flag clear Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 *
 * @return none
 *
 */
void Mcpwm_MatchTriggerFlagClear(const Mcpwm_IdType McpwmId)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);

    MCPWMx->MCPWM_OUTTRIG.TRIGF = 0U;
}

/**
 * @brief       MCPWM install interrupt callback function
 *
 * @param[in]  McpwmId:  Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  CbFun:    Callback function .
 *
 * @return none
 * @note   MCPWM_INT_ALL is invalid as input
 */
void Mcpwm_InstallCallBackFunc(const Mcpwm_IdType McpwmId, const Mcpwm_IntType IntType,
                               Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);
    COMMON_ASSERT(NULL_PTR != CbFun);
    if (IntType < MCPWM_INT_ALL)
    {
        McpwmIsrCbFunc[McpwmId][IntType] = CbFun;
    }
    else
    {
        /* do nothing */
    }
}
/**
 * @brief       MCPWM config global timebase input function
 *
 * @param[in]  McpwmId:  Select the MCPWM ID: MCPWM0_ID
 *
 * @return none
 * @note
 */
void Mcpwm_ConfigGlobalTimeBaseInput(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    MCPWMx->MCPWM_TIMEBASE.GTBIN_EN = (uint32)Cmd;
}

/**
 * @brief       MCPWM config global timebase output function
 *
 * @param[in]  McpwmId:  Select the MCPWM ID: MCPWM0_ID
 *
 * @return none
 * @note
 */
void Mcpwm_ConfigGlobalTimeBaseOutput(const Mcpwm_IdType McpwmId, const Common_ControlStateType Cmd)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    MCPWMx->MCPWM_TIMEBASE.GTBOUT_EN = (uint32)Cmd;
}

/**
 * @brief       MCPWM set Channel value mode  for selected channel
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ChannelId:  Select Channel Id.
 * @param[in]  CVMode:     Select Channel value mode .
 *
 * @return none
 *
 */
void Mcpwm_SetChannelCVMode(const Mcpwm_IdType McpwmId, const Mcpwm_ChannelIdType ChannelId,
                            const Mcpwm_ChannelValueModeType CVMode)
{
    uint32           RegVal;
    Reg_Mcpwm_WType *MCPWMwx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMwx = (Reg_Mcpwm_WType *)(McpwmRegWPtr[McpwmId]);
    RegVal = MCPWMwx->MCPWM_CFG[ChannelId];

    MCPWMwx->MCPWM_CFG[ChannelId] =
        (((RegVal & (~(uint32)(MCPWM_CVMODE_MASK))) | (((uint32)CVMode) << MCPWM_CVMODE_SHIFT)) |
         MCPWM_CHF_MASK);
}
/**
 * @brief       MCPWM Reload Mode Config Function
 *
 * @param[in]  McpwmId:    Select the MCPWM ID: MCPWM0_ID.
 * @param[in]  ReloadMode: Select Reload Mode.
 *
 * @return none
 *
 */
void Mcpwm_ReloadModeConfig(const Mcpwm_IdType McpwmId, const Mcpwm_LoadModeType ReloadMode)
{
    Reg_Mcpwm_BfType *MCPWMx;

    COMMON_ASSERT((uint32)McpwmId < MCPWM_INSTANCE_NUM);

    MCPWMx = (Reg_Mcpwm_BfType *)(McpwmRegPtr[McpwmId]);
    MCPWMx->MCPWM_RELOAD.LOADMODE = (uint32)ReloadMode;
}
/** @} end of group Mcpwm_Public_FunctionDefinition */

/*@} end of group MCPWM */

/*@} end of group Z20K148MS_Peripheral_Driver */
