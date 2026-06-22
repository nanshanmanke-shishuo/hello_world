/**************************************************************************************************/
/**
 * @file      : Ctim_Drv.c
 * @brief     : CTIM module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Ctim_Drv.h"

/** @addtogroup  Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @defgroup CTIM
 *  @{
 */

/** @defgroup Ctim_Private_MacroDefinition
 *  @{
 */
#define CTIM_INT_ALL_MASK           (uint32)(0x100FFU)
#define CTIM_INT_FALLING_FLAG_MASK  (uint32)(0xFU)
#define CTIM_INT_RISING_FLAG_MASK   (uint32)(0xF0U)
#define CTIM_INT_OVERFLOW_FLAG_MASK (uint32)(0x400U)
#define CTIM_INT_FLAG_MASK          (uint32)(0x4FFU)
#define CTIM_DMA_ALL_MASK           (uint32)(0xFF00U)
#define CTIM_DMA_OFFSET_MASK        (uint32)(8U)
#define CTIM_CHANNEL_NUM_MAX        (uint32)(5U)

#define CTIM_OVERFLOW_INT    (uint32)(10U)
#define CTIM_INT_ENABLE_MASK (uint32)(0x100FFU)

/*@} end of group Ctim_Private_MacroDefinition */

/** @defgroup Ctim_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief Ctim0
 */

static Reg_Ctimer_BfType *const Ctim_RegBfPtr = (Reg_Ctimer_BfType *)CTIM0_BASE_ADDR;

/**
 *  @brief Ctim0
 */
static Reg_Ctimer_WType *const Ctim_RegWPtr = (Reg_Ctimer_WType *)CTIM0_BASE_ADDR;

static Isr_CbFuncType *CtimIsrCbFunc[CTIM_INT_ALL] = {
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
    NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR,
};

/*@} end of group Ctim_Private_VariableDefinition */

/** @defgroup Ctim_Global_VariableDefinition
 *  @{
 */

/*@} end of group Ctim_Global_VariableDefinition */

/** @defgroup Ctim_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE void    Ctim_LockRegAccess(const boolean SavedlockResult);
LOCAL_INLINE boolean Ctim_UnlockRegAccess(void);
static void          Ctim_ChannelInit(const Ctim_ChannelConfigType ChannelConfig);
static void          Ctim_HandleFallingEdge(void);
static void          Ctim_HandleRisingEdge(void);
static void          Ctim_HandleOverFlow(void);
static void          Ctim_HandleChannel0FallingEdge(void);
static void          Ctim_HandleChannel1FallingEdge(void);
static void          Ctim_HandleChannel2FallingEdge(void);
static void          Ctim_HandleChannel3FallingEdge(void);
static void          Ctim_HandleChannel0RisingEdge(void);
static void          Ctim_HandleChannel1RisingEdge(void);
static void          Ctim_HandleChannel2RisingEdge(void);
static void          Ctim_HandleChannel3RisingEdge(void);

/*@} end of group Ctim_Private_FunctionDeclaration */

/** @defgroup Ctim_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief       This function locks the write access of CTIM registers.
 *
 * @param[in]   SavedlockResult :lock status.
 *
 * @return      none.
 *
 */
LOCAL_INLINE void Ctim_LockRegAccess(const boolean SavedlockResult)
{
    /* check if write access of CTIM register is locked or not */
    if ((boolean)FALSE == SavedlockResult)
    {
        /* unlock write access */
        Ctim_RegBfPtr->CTIM_REGWEN.REGWEN = (uint32)0U;
    }
    else
    {
        /* Do nothing*/
    }
}

/**
 * @brief       This function unlocks the write access of CTIM registers.
 *
 * @param[in]   none.
 *
 * @return      Lock status.
 *
 */
LOCAL_INLINE boolean Ctim_UnlockRegAccess(void)
{
    boolean Ret;
    Ret = (boolean)(Ctim_RegBfPtr->CTIM_REGWEN.REGWEN);
    /* check if write access of CTIM register is locked or not */
    if ((boolean)FALSE == Ret)
    {
        /* unlock write access */
        Ctim_RegBfPtr->CTIM_REGWEN.REGWEN = (uint32)1U;
    }
    else
    {
        /* Do nothing*/
    }

    return Ret;
}

static void Ctim_ChannelInit(const Ctim_ChannelConfigType ChannelConfig)
{
    const Ctim_ChannelIdType ChId = ChannelConfig.ChannelId;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChId)
    {
        case CTIM_CHANNEL_0:
            CtimBf->CTIM_CFG1.FILT0 = (uint32)ChannelConfig.GlitchFilter;
            CtimBf->CTIM_CFG2.ELS0 = (uint32)ChannelConfig.CaptureEdge;
            CtimBf->CTIM_CFG2.CR0 = (uint32)ChannelConfig.CounterReset;
            CtimBf->CTIM_IEN.FECF_IEN_0 = (uint32)ChannelConfig.FallInt;
            CtimBf->CTIM_IEN.RECF_IEN_0 = (uint32)ChannelConfig.RiseInt;
            CtimBf->CTIM_IEN.FECF_DEN_0 = (uint32)ChannelConfig.FallDMA;
            CtimBf->CTIM_IEN.RECF_DEN_0 = (uint32)ChannelConfig.RiseDMA;
            break;
        case CTIM_CHANNEL_1:
            CtimBf->CTIM_CFG1.FILT1 = (uint32)ChannelConfig.GlitchFilter;
            CtimBf->CTIM_CFG2.ELS1 = (uint32)ChannelConfig.CaptureEdge;
            CtimBf->CTIM_CFG2.CR1 = (uint32)ChannelConfig.CounterReset;
            CtimBf->CTIM_IEN.FECF_IEN_1 = (uint32)ChannelConfig.FallInt;
            CtimBf->CTIM_IEN.RECF_IEN_1 = (uint32)ChannelConfig.RiseInt;
            CtimBf->CTIM_IEN.FECF_DEN_1 = (uint32)ChannelConfig.FallDMA;
            CtimBf->CTIM_IEN.RECF_DEN_1 = (uint32)ChannelConfig.RiseDMA;
            break;
        case CTIM_CHANNEL_2:
            CtimBf->CTIM_CFG1.FILT2 = (uint32)ChannelConfig.GlitchFilter;
            CtimBf->CTIM_CFG2.ELS2 = (uint32)ChannelConfig.CaptureEdge;
            CtimBf->CTIM_CFG2.CR2 = (uint32)ChannelConfig.CounterReset;
            CtimBf->CTIM_IEN.FECF_IEN_2 = (uint32)ChannelConfig.FallInt;
            CtimBf->CTIM_IEN.RECF_IEN_2 = (uint32)ChannelConfig.RiseInt;
            CtimBf->CTIM_IEN.FECF_DEN_2 = (uint32)ChannelConfig.FallDMA;
            CtimBf->CTIM_IEN.RECF_DEN_2 = (uint32)ChannelConfig.RiseDMA;
            break;
        case CTIM_CHANNEL_3:
            CtimBf->CTIM_CFG1.FILT3 = (uint32)ChannelConfig.GlitchFilter;
            CtimBf->CTIM_CFG2.ELS3 = (uint32)ChannelConfig.CaptureEdge;
            CtimBf->CTIM_CFG2.CR3 = (uint32)ChannelConfig.CounterReset;
            CtimBf->CTIM_IEN.FECF_IEN_3 = (uint32)ChannelConfig.FallInt;
            CtimBf->CTIM_IEN.RECF_IEN_3 = (uint32)ChannelConfig.RiseInt;
            CtimBf->CTIM_IEN.FECF_DEN_3 = (uint32)ChannelConfig.FallDMA;
            CtimBf->CTIM_IEN.RECF_DEN_3 = (uint32)ChannelConfig.RiseDMA;
            break;
        default:
            /* Do nothing */
            break;
    }
}
/**
 * @brief      Ctim channel0 interrupt handle for  falling edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel0FallingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.FECF_IEN_0;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.FECF_0;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {
        if (CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH0] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH0]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel1 interrupt handle for  falling edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel1FallingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.FECF_IEN_1;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.FECF_1;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {
        if (CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH1] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH1]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel2 interrupt handle for  falling edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel2FallingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.FECF_IEN_2;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.FECF_2;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {

        if (CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH2] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH2]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel3 interrupt handle for  falling edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel3FallingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.FECF_IEN_3;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.FECF_3;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {

        if (CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH3] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_FALLING_EDGE_CH3]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel interrupt handle for  falling edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleFallingEdge(void)
{
    uint32                  IntFlagStatus;
    Reg_Ctimer_WType *const CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    IntFlagStatus = CtimWf->CTIM_FLAG & CTIM_INT_FALLING_FLAG_MASK;
    Ctim_HandleChannel0FallingEdge();
    Ctim_HandleChannel1FallingEdge();
    Ctim_HandleChannel2FallingEdge();
    Ctim_HandleChannel3FallingEdge();

    /*Clear interrupt flag*/
    CtimWf->CTIM_FLAG = IntFlagStatus;
}

/**
 * @brief      Ctim channel0 interrupt handle for  rising edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel0RisingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.RECF_IEN_0;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.RECF_0;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {
        if (CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH0] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH0]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel1 interrupt handle for  rising edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel1RisingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.RECF_IEN_1;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.RECF_1;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {
        if (CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH1] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH1]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel2 interrupt handle for  rising edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel2RisingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.RECF_IEN_2;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.RECF_2;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {

        if (CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH2] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH2]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel3 interrupt handle for  rising edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleChannel3RisingEdge(void)
{
    uint32                         RegValue1;
    uint32                         RegValue2;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.RECF_IEN_3;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.RECF_3;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {

        if (CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH3] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_RISING_EDGE_CH3]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
}

/**
 * @brief      Ctim channel interrupt handle for  rising edge capture event.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleRisingEdge(void)
{
    uint32                  IntFlagStatus;
    Reg_Ctimer_WType *const CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    IntFlagStatus = CtimWf->CTIM_FLAG & CTIM_INT_RISING_FLAG_MASK;
    Ctim_HandleChannel0RisingEdge();
    Ctim_HandleChannel1RisingEdge();
    Ctim_HandleChannel2RisingEdge();
    Ctim_HandleChannel3RisingEdge();
    /*Clear interrupt flag*/
    CtimWf->CTIM_FLAG = IntFlagStatus;
}

/**
 * @brief      Ctim channel interrupt handle for  overflow.
 *
 * @param[in]  none
 *
 *
 * @return none
 *
 */
static void Ctim_HandleOverFlow(void)
{
    uint32                         IntFlagStatus;
    uint32                         RegValue1;
    uint32                         RegValue2;
    Reg_Ctimer_WType *const        CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    IntFlagStatus = CtimWf->CTIM_FLAG & CTIM_INT_OVERFLOW_FLAG_MASK;
    RegValue1 = (uint32)CtimBf->CTIM_IEN.TOF_IEN;
    RegValue2 = (uint32)CtimBf->CTIM_FLAG.TOF;
    if (((uint32)1U == RegValue1) && ((uint32)1U == RegValue2))
    {
        if (CtimIsrCbFunc[CTIM_INT_OVERFLOW] != NULL_PTR)
        {
            /* call the callback function */
            CtimIsrCbFunc[CTIM_INT_OVERFLOW]();
        }
        else
        {
            /*Do nothing*/
        }
    }
    else
    {
    }
    /*Clear interrupt flag*/
    CtimWf->CTIM_FLAG = IntFlagStatus;
}

/*@} end of group Ctim_Private_FunctionDefinition */

/** @defgroup Ctim_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Ctim init.
 *
 * @param[in]  ConfigPtr: Pointer to Ctim configuration set .

 *
 * @return none
 *
 */
void Ctim_Init(const Ctim_ConfigType *const ConfigPtr)
{
    uint16                   ChNum;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Ctim_ChannelConfigType   ChannelConfig;
    COMMON_ASSERT(NULL_PTR != ConfigPtr);
    COMMON_ASSERT((uint32)CTIM_CHANNEL_NUM_MAX > (uint32)ConfigPtr->ChannelNum);
    (void)Ctim_UnlockRegAccess();
    CtimBf->CTIM_CFG1.DIV = (uint32)ConfigPtr->ClkDiv;
    CtimBf->CTIM_MOD.MOD = ConfigPtr->ChannelModVaule;
    for (ChNum = (uint16)0U; ChNum < ConfigPtr->ChannelNum; ChNum++)
    {
        ChannelConfig = ConfigPtr->ChannelConfigPtr[ChNum];
        Ctim_ChannelInit(ChannelConfig);
    }
    Ctim_LockRegAccess(FALSE);
}

/**
 * @brief       Ctim  Set Mod value.
 *
 * @param[in]  ModVal: Counter MOD value.
 *
 * @return none.
 *
 */
void Ctim_SetModValue(const uint32 ModVal)
{
    boolean                  Ret;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Ret = Ctim_UnlockRegAccess();
    CtimBf->CTIM_MOD.MOD = ModVal;
    Ctim_LockRegAccess(Ret);
}

/**
 * @brief       Ctim  Get Mod value.
 *
 * @param[in]  none.
 *
 * @return Counter MOD value.
 *
 */
uint32 Ctim_GetModValue(void)
{
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    return CtimBf->CTIM_MOD.MOD;
}

/**
 * @brief       Ctim DMA request mask/unmask function
 *
 * @param[in]  DmaType:  Select DMA request type.
 * @param[in]  IntMask:  Mask/unmask .
 *
 * @return none
 *
 */

void Ctim_DmaRequestMask(const Ctim_DmaRequestType DmaType, const Common_IntMaskType IntMask)
{
    boolean                 Ret;
    uint32                  RegValue;
    Reg_Ctimer_WType *const CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    Ret = Ctim_UnlockRegAccess();
    RegValue = (uint32)CtimWf->CTIM_IEN;
    if (IntMask == COMMON_UNMASK)
    {
        if (CTIM_DMA_ALL == DmaType)
        {
            
            CtimWf->CTIM_IEN = (uint32)(RegValue | (uint32)CTIM_DMA_ALL_MASK);
        }
        else
        {
            CtimWf->CTIM_IEN =
                (uint32)(RegValue | (uint32)((uint32)COMMON_ENABLE
                                             << ((uint32)DmaType + CTIM_DMA_OFFSET_MASK)));
        }
    }
    else
    {
        if (CTIM_DMA_ALL == DmaType)
        {
            CtimWf->CTIM_IEN = (uint32)(RegValue & (~CTIM_DMA_ALL_MASK));
        }
        else
        {
            CtimWf->CTIM_IEN =
                (uint32)(RegValue & (uint32)(~((uint32)COMMON_ENABLE
                                               << ((uint32)DmaType + CTIM_DMA_OFFSET_MASK))));
        }
    }
    Ctim_LockRegAccess(Ret);
}

/**
 * @brief       Ctim INT mask/unmask function
 *
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  IntMask:  Mask/unmask .
 *
 * @return none
 *
 */

void Ctim_IntMask(const Ctim_IntType IntType, const Common_IntMaskType IntMask)
{
    boolean                 Ret;
    uint32                  RegValue;
    Reg_Ctimer_WType *const CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    Ret = Ctim_UnlockRegAccess();
    RegValue = CtimWf->CTIM_IEN;
    if (IntMask == COMMON_UNMASK)
    {
        if (CTIM_INT_ALL == IntType)
        {
            CtimWf->CTIM_IEN = (uint32)(RegValue | (uint32)CTIM_INT_ALL_MASK);
        }
        else
        {
            CtimWf->CTIM_IEN = (uint32)(RegValue | ((uint32)COMMON_ENABLE << (uint32)IntType));
        }
    }
    else
    {
        if (CTIM_INT_ALL == IntType)
        {
            CtimWf->CTIM_IEN = (uint32)(RegValue & (~CTIM_INT_ALL_MASK));
        }
        else
        {
            CtimWf->CTIM_IEN =
                (uint32)(RegValue & (uint32)(~((uint32)COMMON_ENABLE << (uint32)IntType)));
        }
    }
    Ctim_LockRegAccess(Ret);
}

/**
 * @brief       Ctim INT status clear function
 *
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return none
 *
 */

void Ctim_IntClear(const Ctim_IntType IntType)
{
    uint32                  Value;
    Reg_Ctimer_WType *const CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    Value = CtimWf->CTIM_FLAG;
    if (IntType < CTIM_INT_OVERFLOW)
    {
        CtimWf->CTIM_FLAG =
            (uint32)((Value & ~(CTIM_INT_FLAG_MASK)) | ((uint32)COMMON_ENABLE << (uint32)IntType));
    }
    else if (IntType < CTIM_INT_ALL)
    {
        CtimWf->CTIM_FLAG =
            (uint32)((Value & ~(CTIM_INT_FLAG_MASK)) | ((uint32)1U << (uint32)CTIM_OVERFLOW_INT));
    }
    else
    {
        CtimWf->CTIM_FLAG = (uint32)CTIM_INT_FLAG_MASK;
    }
}

/**
 * @brief       Ctim get INT status  function
 *
 * @param[in]  IntType:  Select interrupt type.
 *
 * @return Int status.
 *
 */

uint32 Ctim_GetIntStatus(const Ctim_IntType IntType)
{
    uint32                        Value;
    uint32                        Ret;
    const Reg_Ctimer_WType *const CtimWf = (Reg_Ctimer_WType *)Ctim_RegWPtr;
    Value = CtimWf->CTIM_FLAG;
    if (IntType < CTIM_INT_OVERFLOW)
    {
        Ret = (Value >> (uint32)IntType) & 1U;
    }
    else if (IntType < CTIM_INT_ALL)
    {
        Ret = (Value >> CTIM_OVERFLOW_INT) & 1U;
    }
    else
    {
        Ret = Value & CTIM_INT_FLAG_MASK;
    }
    return Ret;
}

/**
 * @brief       Ctim get channel input status.
 *
 * @param[in]  ChannelId:  Channel Id .
 *
 * @return channel input status.
 *
 */
boolean Ctim_GetInputStatus(const Ctim_ChannelIdType ChannelId)
{
    uint32                         Ret = 0U;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            Ret = CtimBf->CTIM_FLAG.CH_VAL_0;
            break;
        case CTIM_CHANNEL_1:
            Ret = CtimBf->CTIM_FLAG.CH_VAL_1;
            break;
        case CTIM_CHANNEL_2:
            Ret = CtimBf->CTIM_FLAG.CH_VAL_2;
            break;
        case CTIM_CHANNEL_3:
            Ret = CtimBf->CTIM_FLAG.CH_VAL_3;
            break;
        default:
            /* Do nothing */
            break;
    }
    return (boolean)Ret;
}

/**
 * @brief       Ctim get channel glitch filter.
 *
 * @param[in]  ChannelId:  Channel Id.
 *
 * @return channel glitch filter
 *
 */
Ctim_FilterType Ctim_GetGlitchFilter(const Ctim_ChannelIdType ChannelId)
{
    uint32                         Ret = 0U;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            Ret = CtimBf->CTIM_CFG1.FILT0;
            break;
        case CTIM_CHANNEL_1:
            Ret = CtimBf->CTIM_CFG1.FILT1;
            break;
        case CTIM_CHANNEL_2:
            Ret = CtimBf->CTIM_CFG1.FILT2;
            break;
        case CTIM_CHANNEL_3:
            Ret = CtimBf->CTIM_CFG1.FILT3;
            break;
        default:
            /* Do nothing */
            break;
    }
    return (Ctim_FilterType)Ret;
}

/**
 * @brief       Ctim set channel glitch filter.
 *
 * @param[in]  ChannelId:  Channel Id.
 * @param[in]  Filter:  glitch filter value.
 *
 * @return one
 *
 */

void Ctim_SetGlitchFilter(const Ctim_ChannelIdType ChannelId, const Ctim_FilterType Filter)
{
    boolean                  Ret;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Ret = Ctim_UnlockRegAccess();
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            CtimBf->CTIM_CFG1.FILT0 = (uint32)Filter;
            break;
        case CTIM_CHANNEL_1:
            CtimBf->CTIM_CFG1.FILT1 = (uint32)Filter;
            break;
        case CTIM_CHANNEL_2:
            CtimBf->CTIM_CFG1.FILT2 = (uint32)Filter;
            break;
        case CTIM_CHANNEL_3:
            CtimBf->CTIM_CFG1.FILT3 = (uint32)Filter;
            break;
        default:
            /* Do nothing */
            break;
    }
    Ctim_LockRegAccess(Ret);
}

/**
 * @brief       Ctim enable/disable.
 *
 * @param[in]  Cmd:        COMMON_DISABLE/COMMON_ENABLE.
 *
 * @return one
 *
 */
void Ctim_EnableCmd(const Common_ControlStateType Cmd)
{
    boolean                  Ret;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Ret = Ctim_UnlockRegAccess();
    CtimBf->CTIM_CFG1.CTIM_EN = (uint32)Cmd;
    Ctim_LockRegAccess(Ret);
}

/**
 * @brief       Ctim get counter clock divider factor.
 *
 * @param[in]   none
 *
 * @return    counter clock divider factor.
 *
 */
Ctim_ClkDivideType Ctim_GetClockDiv(void)
{
    Ctim_ClkDivideType             Ret;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Ret = (Ctim_ClkDivideType)CtimBf->CTIM_CFG1.DIV;
    return Ret;
}

/**
 * @brief       Ctim set counter clock divider factor.
 *
 * @param[in]   ClkDiv: counter clock divider factor.
 *
 * @return      none.
 *
 */
void Ctim_SetClockDiv(const Ctim_ClkDivideType ClkDiv)
{
    boolean                  Ret;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Ret = Ctim_UnlockRegAccess();
    CtimBf->CTIM_CFG1.DIV = (uint32)ClkDiv;
    Ctim_LockRegAccess(Ret);
}

/**
 * @brief       Ctim get channel active capture edge selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      channel active capture edge selection.
 *
 */
Ctim_CaptureEdgeType Ctim_GetCaptureEdge(const Ctim_ChannelIdType ChannelId)
{
    uint32                         Ret = 0U;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            Ret = CtimBf->CTIM_CFG2.ELS0;
            break;
        case CTIM_CHANNEL_1:
            Ret = CtimBf->CTIM_CFG2.ELS1;
            break;
        case CTIM_CHANNEL_2:
            Ret = CtimBf->CTIM_CFG2.ELS2;
            break;
        case CTIM_CHANNEL_3:
            Ret = CtimBf->CTIM_CFG2.ELS3;
            break;
        default:
            /* Do nothing */
            break;
    }
    return (Ctim_CaptureEdgeType)Ret;
}

/**
 * @brief       Ctim set channel active capture edge selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 * @param[in]   Active:     active capture edge selection.
 *
 * @return      none.
 *
 */
void Ctim_SetCaptureEdge(const Ctim_ChannelIdType ChannelId, const Ctim_CaptureEdgeType Active)
{
    boolean                  Lock;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Lock = Ctim_UnlockRegAccess();
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            CtimBf->CTIM_CFG2.ELS0 = (uint32)Active;
            break;
        case CTIM_CHANNEL_1:
            CtimBf->CTIM_CFG2.ELS1 = (uint32)Active;
            break;
        case CTIM_CHANNEL_2:
            CtimBf->CTIM_CFG2.ELS2 = (uint32)Active;
            break;
        case CTIM_CHANNEL_3:
            CtimBf->CTIM_CFG2.ELS3 = (uint32)Active;
            break;
        default:
            /* Do nothing */
            break;
    }
    Ctim_LockRegAccess(Lock);
}

/**
 * @brief       Ctim get channel counter reset capture event selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      channel counter reset capture event selection.
 *
 */
Ctim_ResetCaptureType Ctim_GetCounterRstCapture(const Ctim_ChannelIdType ChannelId)
{
    uint32                         Ret = 0U;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            Ret = CtimBf->CTIM_CFG2.CR0;
            break;
        case CTIM_CHANNEL_1:
            Ret = CtimBf->CTIM_CFG2.CR1;
            break;
        case CTIM_CHANNEL_2:
            Ret = CtimBf->CTIM_CFG2.CR2;
            break;
        case CTIM_CHANNEL_3:
            Ret = CtimBf->CTIM_CFG2.CR3;
            break;
        default:
            /* Do nothing */
            break;
    }
    return (Ctim_ResetCaptureType)Ret;
}

/**
 * @brief       Ctim set channel counter reset capture event selection.
 *
 * @param[in]   ChannelId:  Channel Id.
 * @param[in]   ResetType:  channel counter reset capture event selection.
 *
 * @return      none.
 *
 */
void Ctim_SetCounterRstCapture(const Ctim_ChannelIdType    ChannelId,
                               const Ctim_ResetCaptureType ResetType)
{
    boolean                  Lock;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Lock = Ctim_UnlockRegAccess();
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            CtimBf->CTIM_CFG2.CR0 = (uint32)ResetType;
            break;
        case CTIM_CHANNEL_1:
            CtimBf->CTIM_CFG2.CR1 = (uint32)ResetType;
            break;
        case CTIM_CHANNEL_2:
            CtimBf->CTIM_CFG2.CR2 = (uint32)ResetType;
            break;
        case CTIM_CHANNEL_3:
            CtimBf->CTIM_CFG2.CR3 = (uint32)ResetType;
            break;
        default:
            /* Do nothing */
            break;
    }
    Ctim_LockRegAccess(Lock);
}

/**
 * @brief       Ctim get counter value.
 *
 * @param[in]   none.
 *
 * @return      Current counter’s value.
 *
 */
uint32 Ctim_GetCounterValue(void)
{
    uint32                         Value;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Value = CtimBf->CTIM_CNT.CNT;
    return Value;
}

/**
 * @brief       Ctim set counter value.
 *
 * @param[in]   Value:  counter’s value.
 *
 * @return      none
 *
 */
void Ctim_SetCounterValue(const uint32 Value)
{
    boolean                  Lock;
    Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    Lock = Ctim_UnlockRegAccess();
    CtimBf->CTIM_CNT.CNT = Value;
    Ctim_LockRegAccess(Lock);
}

/**
 * @brief       Ctim get rising edge capture value.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      Rising edge capture value.
 *
 */
uint32 Ctim_GetRisingCaptureValue(const Ctim_ChannelIdType ChannelId)
{
    uint32                         Value = 0U;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            Value = CtimBf->CTIM_RCAP0.RCAP0;
            break;
        case CTIM_CHANNEL_1:
            Value = CtimBf->CTIM_RCAP1.RCAP1;
            break;
        case CTIM_CHANNEL_2:
            Value = CtimBf->CTIM_RCAP2.RCAP2;
            break;
        case CTIM_CHANNEL_3:
            Value = CtimBf->CTIM_RCAP3.RCAP3;
            break;
        default:
            /* Do nothing */
            break;
    }
    return Value;
}

/**
 * @brief       Ctim get falling edge capture value.
 *
 * @param[in]   ChannelId:  Channel Id.
 *
 * @return      Falling edge capture value.
 *
 */
uint32 Ctim_GetFallingCaptureValue(const Ctim_ChannelIdType ChannelId)
{
    uint32                         Value = 0U;
    const Reg_Ctimer_BfType *const CtimBf = (Reg_Ctimer_BfType *)Ctim_RegBfPtr;
    switch (ChannelId)
    {
        case CTIM_CHANNEL_0:
            Value = CtimBf->CTIM_FCAP0.FCAP0;
            break;
        case CTIM_CHANNEL_1:
            Value = CtimBf->CTIM_FCAP1.FCAP1;
            break;
        case CTIM_CHANNEL_2:
            Value = CtimBf->CTIM_FCAP2.FCAP2;
            break;
        case CTIM_CHANNEL_3:
            Value = CtimBf->CTIM_FCAP3.FCAP3;
            break;
        default:
            /* Do nothing */
            break;
    }
    return Value;
}

/**
 * @brief       Ctim Install Call Back Function
 *
 * @param[in]  IntType:  Select interrupt type.
 * @param[in]  CbFun:    Callback function .
 *
 * @return none
 * @note   TIM_INT_ALL is  invalid as input .
 */

void Ctim_InstallCallBackFunc(const Ctim_IntType IntType, Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT(NULL_PTR != CbFun);
    if (IntType < CTIM_INT_ALL)
    {
        CtimIsrCbFunc[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief  Ctim rising interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Ctim_Recf_DriverIrqHandler(void)
{
    Ctim_HandleRisingEdge();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  Ctim falling interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Ctim_Fecf_DriverIrqHandler(void)
{
    Ctim_HandleFallingEdge();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  Ctim overflow interrupt function
 *
 * @param  none
 *
 * @return none
 *
 */
void Ctim_Overflow_DriverIrqHandler(void)
{
    Ctim_HandleOverFlow();
    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Ctim_Public_FunctionDefinition */

/*@} end of group CTIM */

/*@} end of group Z20K148MS_Peripheral_Driver */
