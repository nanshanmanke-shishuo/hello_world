/**************************************************************************************************/
/**
 * @file      : Dma_Drv.c
 * @brief     : Dma module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "Dma_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup DMA
 *  @{
 */

/** @defgroup Dma_Private_MacroDefinition
 *  @{
 */

#define DMAMUX_SOURCE_MASK (0x000000FFU)

#define DMA_CHANNEL0_MASK  (0x00000001U)
#define DMA_CHANNEL1_MASK  (0x00000002U)
#define DMA_CHANNEL2_MASK  (0x00000004U)
#define DMA_CHANNEL3_MASK  (0x00000008U)
#if (DMA_CHANNEL_NUM == 16U)
#define DMA_CHANNEL4_MASK  (0x00000010U)
#define DMA_CHANNEL5_MASK  (0x00000020U)
#define DMA_CHANNEL6_MASK  (0x00000040U)
#define DMA_CHANNEL7_MASK  (0x00000080U)
#define DMA_CHANNEL8_MASK  (0x00000100U)
#define DMA_CHANNEL9_MASK  (0x00000200U)
#define DMA_CHANNEL10_MASK (0x00000400U)
#define DMA_CHANNEL11_MASK (0x00000800U)
#define DMA_CHANNEL12_MASK (0x00001000U)
#define DMA_CHANNEL13_MASK (0x00002000U)
#define DMA_CHANNEL14_MASK (0x00004000U)
#define DMA_CHANNEL15_MASK (0x00008000U)
#endif

#define DMA_CHANNEL_PRI_MASK      ((uint32)0x0000000FU)
#define DMA_CHANNEL_PREEMPT_MASK  ((uint32)0x00000003U)
#define DMA_PRIORITY_REG_BASEADDR ((uint32)(&(Dma_RegBfPtr->DMA_CPRI0)))

#define DMA_ERROR_ALL_SHIFT         (15U)
#define DMA_ERROR_CXE_SHIFT         (14U)
#define DMA_ERROR_PRIORITY_SHIFT    (13U)
#define DMA_ERROR_SRCADDR_SHIFT     (7U)
#define DMA_ERROR_SRCOFFSET_SHIFT   (6U)
#define DMA_ERROR_DESTADDR_SHIFT    (5U)
#define DMA_ERROR_DESTOFFSET_SHIFT  (4U)
#define DMA_ERROR_TRANSFERNUM_SHIFT (3U)
#define DMA_ERROR_SRCBUS_SHIFT      (1U)
#define DMA_ERROR_DESTBUS_SHIFT     (0U)

#define DMA_GCC_WPEN0_MASK    (0x80808000U)
#define DMA_GCC_WPEN1_MASK    (0x80800080U)
#define DMA_GCC_WPEN2_MASK    (0x80008080U)
#define DMA_GCC_WPEN3_MASK    (0x00808080U)
#define DMA_GCC_WPEN03_MASK   (0x00808000U)
#define DMA_GCC_WPEN23_MASK   (0x00008080U)
#define DMA_GCC_CACIS_MASK    (0x40000000U)
#define DMA_GCC_CACES_MASK    (0x00400000U)
#define DMA_GCC_SACSTART_MASK (0x00004000U)
#define DMA_GCC_CACDONE_MASK  (0x00000040U)
#define DMA_GCC_CACIES_MASK   (0x40400000U)
#define DMA_GCC_CCIS_MASK     (0x0F000000U)
#define DMA_GCC_CCES_MASK     (0x000F0000U)
#define DMA_GCC_CCIES_MASK    (0x0F0F0000U)
#define DMA_GCC_CCES_SHIFT    (16U)
#define DMA_GCC_CCIS_SHIFT    (24U)

#define DMA_DMAE_DMAEBM_SHIFT (16U)

#define DMA_ARRAY_SIZE_3  (3U)
#define DMA_ARRAY_SIZE_10 (10U)
#define DMA_ARRAY_SIZE_16 (16U)
#define DMA_SHIFT_2       (0x2U)
#define DMA_NUM_3         ((uint32)3U)
#define DMA_NUM_4         ((uint32)4U)
#define DMA_NUM_24        ((uint32)24U)
#define DMA_NUM_30        ((uint32)30U)

/** @} end of group Dma_Private_MacroDefinition */

/** @defgroup Dma_Private_TypeDefinition
 *  @{
 */

/** @} end of group Dma_Private_TypeDefinition*/

/** @defgroup Dma_Private_VariableDefinition
 *  @{
 */

/*!< DMAMUX Register */
static Reg_Dmamux_BfType *const DmaMux_RegBfPtr = (Reg_Dmamux_BfType *)DMAMUX_BASE_ADDR;
/*!< DMA Register */
static Reg_Dma_BfType *const Dma_RegBfPtr = (Reg_Dma_BfType *)DMA_BASE_ADDR;
/*!< DMA Word Register */
static Reg_Dma_WType *const Dma_RegWPtr = (Reg_Dma_WType *)DMA_BASE_ADDR;

/**
 * @brief dma channel mask array
 */
static const uint32 Dma_ChannelMask[DMA_ARRAY_SIZE_16] = {
    DMA_CHANNEL0_MASK,  DMA_CHANNEL1_MASK,  DMA_CHANNEL2_MASK,  DMA_CHANNEL3_MASK,
#if (DMA_CHANNEL_NUM == 16U)
    DMA_CHANNEL4_MASK,  DMA_CHANNEL5_MASK,  DMA_CHANNEL6_MASK,  DMA_CHANNEL7_MASK,
    DMA_CHANNEL8_MASK,  DMA_CHANNEL9_MASK,  DMA_CHANNEL10_MASK, DMA_CHANNEL11_MASK,
    DMA_CHANNEL12_MASK, DMA_CHANNEL13_MASK, DMA_CHANNEL14_MASK, DMA_CHANNEL15_MASK
#endif
};

static const uint32 Dma_GccWpenMask[DMA_ARRAY_SIZE_3] = {DMA_GCC_WPEN2_MASK, DMA_GCC_WPEN3_MASK,
                                                         DMA_GCC_WPEN23_MASK};

/**
 * @brief DMA ISR CallBack VECTOR structure
 */
static Isr_CbFuncType *Dma_IsrCb[DMA_CHANNEL_NUM][DMA_INT_ALL] = {
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
#if (DMA_CHANNEL_NUM == 16U)
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR}
#endif
};

/** @} end of group Dma_Private_VariableDefinition */

/** @defgroup Dma_Global_VariableDefinition
 *  @{
 */

/** @} end of group Dma_Global_VariableDefinition */

/** @defgroup Dma_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean Dma_GetRemainderBitop(const uint32 Number, const Dma_TransferSizeType Size);
LOCAL_INLINE boolean Dma_GetSignedRemainder(const sint16 Number, const Dma_TransferSizeType Size);
LOCAL_INLINE uint32  Dma_GetPriorityRegShift(const Dma_ChannelType Channel);
LOCAL_INLINE uint32  Dma_GetPreemptRegShift(const Dma_ChannelType Channel);
static void          Dma_DoneIntHandler(const Dma_ChannelType Channel);
void                 Dma_Err_DriverIrqHandler(void);
void                 Dma_Ch0_DriverIrqHandler(void);
void                 Dma_Ch1_DriverIrqHandler(void);
void                 Dma_Ch2_DriverIrqHandler(void);
void                 Dma_Ch3_DriverIrqHandler(void);
#if (DMA_CHANNEL_NUM == 16U)
void                 Dma_Ch4_DriverIrqHandler(void);
void                 Dma_Ch5_DriverIrqHandler(void);
void                 Dma_Ch6_DriverIrqHandler(void);
void                 Dma_Ch7_DriverIrqHandler(void);
void                 Dma_Ch8_DriverIrqHandler(void);
void                 Dma_Ch9_DriverIrqHandler(void);
void                 Dma_Ch10_DriverIrqHandler(void);
void                 Dma_Ch11_DriverIrqHandler(void);
void                 Dma_Ch12_DriverIrqHandler(void);
void                 Dma_Ch13_DriverIrqHandler(void);
void                 Dma_Ch14_DriverIrqHandler(void);
void                 Dma_Ch15_DriverIrqHandler(void);
#endif
/** @} end of group Dma_Private_FunctionDeclaration */

/** @defgroup Dma_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief      the function checks whether unsigned number x is multiple of 1,2,4
 *
 * @param[in]  Number: unsigned number to check
 * @param[in]  Size: dma transfer size
 *
 * @return     boolean: check result
 *
 */
LOCAL_INLINE boolean Dma_GetRemainderBitop(const uint32 Number, const Dma_TransferSizeType Size)
{
    return (boolean)(Number & (((uint32)1U << (uint32)Size) - 1U));
}

/**
 * @brief      the function checks whether signed number x is multiple of 1,2,4
 *
 * @param[in]  Number: signed number to check
 * @param[in]  Size: dma transfer size
 *
 * @return     boolean: check result
 *
 */
LOCAL_INLINE boolean Dma_GetSignedRemainder(const sint16 Number, const Dma_TransferSizeType Size)
{
    const uint32 AbsNumber = ((sint32)Number >= 0) ? (uint32)Number : (uint32)(-(sint32)Number);
    return (boolean)(AbsNumber & (((uint32)1U << (uint32)Size) - 1U));
}

/**
 * @brief     the function returns the offset of CPRI in the priority register DMA_CPRI
 * @param[in] Channel: dma channel id
 *
 */
LOCAL_INLINE uint32 Dma_GetPriorityRegShift(const Dma_ChannelType Channel)
{
    return (uint32)(DMA_NUM_24 - (((uint32)Channel & DMA_NUM_3) << DMA_NUM_3));
}

/**
 * @brief     the function returns the offset of CPDIS in the priority register DMA_CPRI
 * @param[in] Channel: dma channel id
 *
 */
LOCAL_INLINE uint32 Dma_GetPreemptRegShift(const Dma_ChannelType Channel)
{
    return (uint32)(DMA_NUM_30 - (((uint32)Channel & DMA_NUM_3) << DMA_NUM_3));
}

/**
 * @brief      Dma done interrupt handle
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
static void Dma_DoneIntHandler(const Dma_ChannelType Channel)
{
    uint32 Status;

    Status = Dma_RegWPtr->DMA_CIS;

    if ((Status & Dma_ChannelMask[Channel]) != 0U)
    {
        Dma_RegWPtr->DMA_GCC =
            DMA_GCC_WPEN03_MASK | ((uint32)Channel << DMA_GCC_CCIS_SHIFT) | (uint32)Channel;

        if (Dma_IsrCb[Channel][DMA_INT_DONE] != NULL_PTR)
        {
            Dma_IsrCb[Channel][DMA_INT_DONE]();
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

/**
 * @brief      DMA error interrupt handle
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Err_DriverIrqHandler(void)
{
    uint32 Status;
    uint32 Loop;

    Status = Dma_RegWPtr->DMA_CES;
    Status &= Dma_RegWPtr->DMA_EIE;

    /* clear all channel error Status */
    Dma_RegWPtr->DMA_GCC = DMA_GCC_WPEN2_MASK | DMA_GCC_CACES_MASK;

    for (Loop = (uint32)DMA_CHANNEL0; Loop < DMA_CHANNEL_NUM; Loop++)
    {
        if ((Status & Dma_ChannelMask[Loop]) != 0U)
        {
            if (Dma_IsrCb[Loop][DMA_INT_ERROR] != NULL_PTR)
            {
                Dma_IsrCb[Loop][DMA_INT_ERROR]();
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

/**
 * @brief      Dma channel 0 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch0_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL0);
    Common_Dsb();
}

/**
 * @brief      Dma channel 1 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch1_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL1);
    Common_Dsb();
}

/**
 * @brief      Dma channel 2 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch2_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL2);
    Common_Dsb();
}

/**
 * @brief      Dma channel 3 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch3_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL3);
    Common_Dsb();
}

#if (DMA_CHANNEL_NUM == 16U)
/**
 * @brief      Dma channel 4 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch4_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL4);
    Common_Dsb();
}

/**
 * @brief      Dma channel 5 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch5_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL5);
    Common_Dsb();
}

/**
 * @brief      Dma channel 6 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch6_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL6);
    Common_Dsb();
}

/**
 * @brief      Dma channel 7 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch7_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL7);
    Common_Dsb();
}

/**
 * @brief      Dma channel 8 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch8_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL8);
    Common_Dsb();
}

/**
 * @brief      Dma channel 9 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch9_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL9);
    Common_Dsb();
}

/**
 * @brief      Dma channel 10 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch10_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL10);
    Common_Dsb();
}

/**
 * @brief      Dma channel 11 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch11_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL11);
    Common_Dsb();
}

/**
 * @brief      Dma channel 12 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch12_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL12);
    Common_Dsb();
}

/**
 * @brief      Dma channel 13 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch13_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL13);
    Common_Dsb();
}

/**
 * @brief      Dma channel 14 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch14_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL14);
    Common_Dsb();
}

/**
 * @brief      Dma channel 15 interrupt function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_Ch15_DriverIrqHandler(void)
{
    Dma_DoneIntHandler(DMA_CHANNEL15);
    Common_Dsb();
}
#endif
/** @} end of group Dma_Private_FunctionDefinition */

/** @defgroup Dma_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      select dmamux input source Function
 *
 * @param[in]  OutChannel:     output channel id.
 * @param[in]  QuestSource:    request source.
 *
 * @return     None
 *
 */
void Dmamux_SelChannelSource(const Dma_ChannelType       OutChannel,
                             const Dma_RequestSourceType QuestSource)
{
    COMMON_ASSERT((uint32)OutChannel < DMA_CHANNEL_NUM);

    DmaMux_RegBfPtr->DMA_MUX_CH_CFG[OutChannel].SRC_MUX = (uint32)QuestSource & DMAMUX_SOURCE_MASK;
}

/**
 * @brief      enable dmamux output channel Function
 *
 * @param[in]  OutChannel:     output channel id.
 *
 * @return     None
 *
 */
void Dmamux_OutputChannelEnable(const Dma_ChannelType OutChannel)
{
    COMMON_ASSERT((uint32)OutChannel < DMA_CHANNEL_NUM);

    DmaMux_RegBfPtr->DMA_MUX_CH_CFG[OutChannel].ENABLE = 1U;
}

/**
 * @brief      disable dmamux output channel Function
 *
 * @param[in]  OutChannel:     output channel id.
 *
 * @return     None
 *
 */
void Dmamux_OutputChannelDisable(const Dma_ChannelType OutChannel)
{
    COMMON_ASSERT((uint32)OutChannel < DMA_CHANNEL_NUM);

    DmaMux_RegBfPtr->DMA_MUX_CH_CFG[OutChannel].ENABLE = 0U;
}

/**
 * @brief      dma Initializes Function
 *
 * @param[in]  DmaConfigPtr: Pointer to a DMA configuration structure. NULL_PTR is invalid.
 *
 * @return     None
 *
 */
void Dma_Init(const Dma_ConfigType *const DmaConfigPtr)
{
    COMMON_ASSERT(DmaConfigPtr != NULL_PTR);
    Dma_RegBfPtr->DMA_CONF.HOEE = (uint32)DmaConfigPtr->DmaErrorBehavior;
    Dma_RegBfPtr->DMA_CONF.DBGE = (uint32)DmaConfigPtr->DmaDebugBehavior;
    Dma_RegBfPtr->DMA_CONF.RRCAE = (uint32)DmaConfigPtr->DmaPriorityArbitration;
}

/**
 * @brief      get dma busy Status Function
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType: busy Status.
 *
 */
Common_FlagStatusType Dma_GetDmaBusyStatus(void)
{
    return ((Common_FlagStatusType)Dma_RegBfPtr->DMA_CONF.BUSY);
}

/**
 * @brief      halt dma Function
 *
 * @param[in]  Cmd: halt control
 *                  - COMMON_ENABLE: stall the dma start a new channels for transfer
 *                  - COMMON_DISABLE: dma is not stall
 *
 * @return     None
 *
 */
void Dma_HaltControl(const Common_ControlStateType Cmd)
{
    Dma_RegBfPtr->DMA_CONF.HALT = (uint32)Cmd;
}

/**
 * @brief      get dma halt Status Function
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType: whether dma halt is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetHaltStatus(void)
{
    return ((Common_FlagStatusType)Dma_RegBfPtr->DMA_CONF.HALT);
}

/**
 * @brief      cancel dma transfer Function
 *
 * @param none
 *
 * @return     None
 *
 */
void Dma_CancelTransfer(void)
{
    Dma_RegBfPtr->DMA_CONF.CX = 1U;
}

/**
 * @brief      cancel dma transfer and generate cancel dma transfer error Function
 *
 * @param      none
 *
 * @return     None.
 *
 * @note       In addition to cancelling the transfer, this function treats the cancel as an error
 *             condition, thus updating the Error Status register (DMA_ES) and generating an error
 *             interrupt.
 */
void Dma_CancelTransferWithErrorFlagSet(void)
{
    Dma_RegBfPtr->DMA_CONF.CXEE = 1U;
}

/**
 * @brief      get dma cancel transfer Status Function
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType: whether dma transfer cancel is completed or not.
 * @retval     COMMON_SET: cancel is operating
 * @retval     COMMON_RESET: the cancel has been done
 *
 */
Common_FlagStatusType Dma_GetCancelStatus(void)
{
    return ((Common_FlagStatusType)Dma_RegBfPtr->DMA_CONF.CX);
}

/**
 * @brief      set dma priority arbitration mode Function
 *
 * @param[in]  Arbitration: arbitration mode
 *
 * @return     None
 *
 */
void Dma_SetPriorityArbitrationMode(const Dma_PriorityArbitrationType Arbitration)
{
    Dma_RegBfPtr->DMA_CONF.RRCAE = (uint32)Arbitration;
}

/**
 * @brief       get dma current priority arbitration mode Function
 *
 * @param[in]  None
 *
 * @return     Dma_PriorityArbitrationType: current priority arbitration mode.
 *
 */
Dma_PriorityArbitrationType Dma_GetPriorityArbitrationMode(void)
{
    return ((Dma_PriorityArbitrationType)Dma_RegBfPtr->DMA_CONF.RRCAE);
}

/**
 * @brief      enable dma channel request Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_ChannelRequestEnable(const Dma_ChannelType Channel)
{
    Dma_RegWPtr->DMA_DMAE =
        (1UL << ((uint32)Channel + DMA_DMAE_DMAEBM_SHIFT)) | (1UL << (uint32)Channel);
}

/**
 * @brief      disable dma channel request Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_ChannelRequestDisable(const Dma_ChannelType Channel)
{
    Dma_RegWPtr->DMA_DMAE = 1UL << ((uint32)Channel + DMA_DMAE_DMAEBM_SHIFT);
}

/**
 * @brief      get dma channel request Status Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether dma channel request enable bit is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetChannelRequestStatus(const Dma_ChannelType Channel)
{
    return ((Common_FlagStatusType)((uint32)((Dma_RegWPtr->DMA_DMAE >> (uint32)Channel) & 0x01U)));
}

/**
 * @brief      set dma channel priority Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Priority: channel priority
 *
 * @return     None
 *
 */
void Dma_SetChannelPriority(const Dma_ChannelType Channel, const Dma_ChannelPriorityType Priority)
{
    uint32                 RegValue;
    volatile uint32 *const PriRegBase =
        (volatile uint32 *)(DMA_PRIORITY_REG_BASEADDR +
                            (((uint32)Channel >> DMA_SHIFT_2) * DMA_NUM_4));

    RegValue = *PriRegBase;
    RegValue &= ~(DMA_CHANNEL_PRI_MASK << Dma_GetPriorityRegShift(Channel));
    RegValue |= (uint32)Priority << Dma_GetPriorityRegShift(Channel);
    *PriRegBase = RegValue;
}

/**
 * @brief      get dma channel priority Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Dma_ChannelPriorityType: channel priority.
 *
 */
Dma_ChannelPriorityType Dma_GetChannelPriority(const Dma_ChannelType Channel)
{
    volatile const uint32 *const PriRegBase =
        (volatile uint32 *)(DMA_PRIORITY_REG_BASEADDR +
                            (((uint32)Channel >> DMA_SHIFT_2) * DMA_NUM_4));

    return ((Dma_ChannelPriorityType)((uint32)(((*PriRegBase) >> Dma_GetPriorityRegShift(Channel)) &
                                               DMA_CHANNEL_PRI_MASK)));
}

/**
 * @brief      set dma channel preempt type Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Preempt: channel preempt type
 *
 * @return     None
 *
 */
void Dma_SetChannelPreempt(const Dma_ChannelType Channel, const Dma_ChannelPreemptType Preempt)
{
    uint32                 RegValue;
    volatile uint32 *const PriRegBase =
        (volatile uint32 *)(DMA_PRIORITY_REG_BASEADDR +
                            (((uint32)Channel >> DMA_SHIFT_2) * DMA_NUM_4));

    RegValue = *PriRegBase;
    RegValue &= ~(DMA_CHANNEL_PREEMPT_MASK << Dma_GetPreemptRegShift(Channel));
    RegValue |= (uint32)Preempt << Dma_GetPreemptRegShift(Channel);
    *PriRegBase = RegValue;
}

/**
 * @brief      get dma channel preempt type Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Dma_ChannelPreemptType: channel preempt type.
 *
 */
Dma_ChannelPreemptType Dma_GetChannelPreempt(const Dma_ChannelType Channel)
{
    volatile const uint32 *const PriRegBase =
        (volatile uint32 *)(DMA_PRIORITY_REG_BASEADDR +
                            (((uint32)Channel >> DMA_SHIFT_2) * DMA_NUM_4));

    return ((Dma_ChannelPreemptType)((uint32)(((*PriRegBase) >> Dma_GetPreemptRegShift(Channel)) &
                                              DMA_CHANNEL_PREEMPT_MASK)));
}

/**
 * @brief      set dma source address Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Address: dma transfer source address.
 *
 * @return     None
 *
 */
void Dma_SetSrcAddr(const Dma_ChannelType Channel, const uint32 Address)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_SADDR.SADDR = Address;
}

/**
 * @brief      get dma source address Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint32: dma source address.
 *
 */
uint32 Dma_GetSrcAddr(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    return ((uint32)Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_SADDR.SADDR);
}

/**
 * @brief      set dma destination address Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Address: dma transfer destination address
 *
 * @return     None
 *
 */
void Dma_SetDestAddr(const Dma_ChannelType Channel, const uint32 Address)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_DADDR.DADDR = Address;
}

/**
 * @brief      get dma destination address Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint32:dma destination address.
 *
 */
uint32 Dma_GetDestAddr(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    return ((uint32)Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_DADDR.DADDR);
}

/**
 * @brief      set dma source address offset in minor loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma source address offset in minor loop
 *
 * @return     None
 *
 */
void Dma_SetMinorLoopSrcOffset(const Dma_ChannelType Channel, const sint16 Offset)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_AOFF.SAOFF = Offset;
}

/**
 * @brief      set dma destination address offset in minor loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma destination address offset in minor loop
 *
 * @return     None
 *
 */
void Dma_SetMinorLoopDestOffset(const Dma_ChannelType Channel, const sint16 Offset)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_AOFF.DAOFF = Offset;
}

/**
 * @brief      set dma source address offset after a major loop done Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma source address offset after a major loop done
 *
 * @return     None
 *
 */
void Dma_SetMajorLoopSrcOffset(const Dma_ChannelType Channel, const sint16 Offset)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_MLAOFF.MLSAOFF = Offset;
}

/**
 * @brief      set dma destination address offset after a major loop done Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Offset: dma destination address offset after a major loop done
 *
 * @return     None
 *
 */
void Dma_SetMajorLoopDestOffset(const Dma_ChannelType Channel, const sint16 Offset)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_MLAOFF.MLDAOFF = Offset;
}

/**
 * @brief      set total number of minor loop in a major loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Num: number of minor loop in a major loop
 *
 * @return     None
 *
 */
void Dma_SetMinorLoopNum(const Dma_ChannelType Channel, const uint16 Num)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_ITER.MLITER = (uint16)(Num);
}

/**
 * @brief      get total number of minor loop in one major loop Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint16: number of minor loop in a major loop.
 *
 */
uint16 Dma_GetMinorLoopNum(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    return ((uint16)Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_ITER.MLITER);
}

/**
 * @brief      get number of minor loop that not finished in one major loop Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     uint16: number of rest minor loop in a major loop.
 *
 */
uint16 Dma_GetRestMinorLoopNum(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    return ((uint16)Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_ITER.MLSTA);
}

/**
 * @brief      set dma source transfer size Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Size: dma source transfer size
 *
 * @return     None
 *
 */
void Dma_SetSrcTransferSize(const Dma_ChannelType Channel, const Dma_TransferSizeType Size)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.SSIZE = (uint32)Size;
}

/**
 * @brief      set dma destination transfer size Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Size: dma destination transfer size
 *
 * @return     None
 *
 */
void Dma_SetDestTransferSize(const Dma_ChannelType Channel, const Dma_TransferSizeType Size)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.DSIZE = (uint32)Size;
}

/**
 * @brief      bus bandwidth control function which decides how many clock cycles
 *             to stall for DMA engine after each read/write
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  BwcStall: dma engine stalls after each read/write
 *
 * @return     None
 *
 */
void Dma_SetBwcStall(const Dma_ChannelType Channel, const Dma_BwcType BwcStall)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.BWC = (uint32)BwcStall;
}

/**
 * @brief      set dma transfer num of bytes in a minor loop Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Num: dma transfer num of bytes in a minor loop
 *
 * @return     None
 *
 */
void Dma_SetTransferByteNum(const Dma_ChannelType Channel, const uint32 Num)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_NUM.NUM = Num;
}

/**
 * @brief      disables/enables the DMA request after the transfer complete Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  Cmd: disable request after done
 *                  - COMMON_ENABLE: disables the DMA request after the transfer complete
 *                  - COMMON_DISABLE: enables the DMA request after the transfer complete
 *
 * @return     None
 *
 */
void Dma_SetDisableRequestAfterDone(const Dma_ChannelType         Channel,
                                    const Common_ControlStateType Cmd)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.REQDIS = (uint32)Cmd;
}

/**
 * @brief      software trigger one channel dma transfer Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_TriggerChannelStart(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.START = 1U;
}

#if (DMA_CHANNEL_NUM == 16U)
/**
 * @brief      software trigger all channel dma transfer Function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_TriggerAllChannelStart(void)
{
    Dma_RegWPtr->DMA_GCC = DMA_GCC_WPEN1_MASK | DMA_GCC_SACSTART_MASK;
}
#endif
/**
 * @brief      get one channel hardware DMA request Status Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether a channel hardware DMA request is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetHwRequestStatus(const Dma_ChannelType Channel)
{
    return ((Common_FlagStatusType)((uint32)((Dma_RegWPtr->DMA_CHRS >> (uint32)Channel) & 0x01U)));
}

/**
 * @brief      get dma last error Status Function
 *
 * @param[in]  Error: error type
 *
 * @return     Common_FlagStatusType: whether a dma error is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetLastErrorStatus(const Dma_ErrorType Error)
{    
    const uint32 DmaErrorShift[DMA_ARRAY_SIZE_10] = {
        DMA_ERROR_CXE_SHIFT,         DMA_ERROR_PRIORITY_SHIFT, DMA_ERROR_SRCADDR_SHIFT,
        DMA_ERROR_SRCOFFSET_SHIFT,   DMA_ERROR_DESTADDR_SHIFT, DMA_ERROR_DESTOFFSET_SHIFT,
        DMA_ERROR_TRANSFERNUM_SHIFT, DMA_ERROR_SRCBUS_SHIFT,   DMA_ERROR_DESTBUS_SHIFT,
        DMA_ERROR_ALL_SHIFT};

    COMMON_ASSERT((uint32)Error < DMA_ARRAY_SIZE_10);

    return ((Common_FlagStatusType)((uint32)((Dma_RegWPtr->DMA_ES >> DmaErrorShift[Error]) & 1U)));
}

/**
 * @brief      get last error channel id Function
 *
 * @param[in]  None
 *
 * @return     Dma_ChannelType: channel which occur the last error
 *
 */
Dma_ChannelType Dma_GetLastErrorChannel(void)
{
    return ((Dma_ChannelType)Dma_RegBfPtr->DMA_ES.CHEF);
}

/**
 * @brief      get channel int flag Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 *
 * @return     Common_IntStatusType: whether a channel int is asserted or not.
 *
 */
Common_IntStatusType Dma_GetIntStatus(const Dma_ChannelType Channel, const Dma_IntType IntType)
{
    uint32 RetVal;

    switch (IntType)
    {
        case DMA_INT_ERROR:
            RetVal = (Dma_RegWPtr->DMA_CES >> (uint32)Channel) & 0x01U;
            break;

        case DMA_INT_DONE:
            RetVal = (Dma_RegWPtr->DMA_CIS >> (uint32)Channel) & 0x01U;
            break;

        case DMA_INT_ALL:
            RetVal = Dma_RegWPtr->DMA_CIS;
            RetVal |= Dma_RegWPtr->DMA_CES;
            RetVal = (RetVal >> (uint32)Channel) & 0x01U;
            break;

        default:
            RetVal = 0U;
            break;
    }

    return ((Common_IntStatusType)RetVal);
}

/**
 * @brief      clear channel int flag Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 *
 * @return     None
 *
 */
void Dma_ClearIntStatus(const Dma_ChannelType Channel, const Dma_IntType IntType)
{
    const uint32 DmaGccClearChannelsMask[DMA_ARRAY_SIZE_3] = {DMA_GCC_CCES_MASK, DMA_GCC_CCIS_MASK,
        DMA_GCC_CCIES_MASK};
        
    COMMON_ASSERT((uint32)IntType < DMA_ARRAY_SIZE_3);

    Dma_RegWPtr->DMA_GCC =
        Dma_GccWpenMask[IntType] |
        ((((uint32)Channel << DMA_GCC_CCES_SHIFT) | ((uint32)Channel << DMA_GCC_CCIS_SHIFT)) &
         DmaGccClearChannelsMask[IntType]);
}

/**
 * @brief      clear all channels int flag Function
 *
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 *
 * @return     None
 *
 */
void Dma_ClearAllChannelsIntStatus(const Dma_IntType IntType)
{
    const uint32 DmaGccClearAllChannelsMask[DMA_ARRAY_SIZE_3] = {
        DMA_GCC_CACES_MASK, DMA_GCC_CACIS_MASK, DMA_GCC_CACIES_MASK};
    
    COMMON_ASSERT((uint32)IntType < DMA_ARRAY_SIZE_3);

    Dma_RegWPtr->DMA_GCC = Dma_GccWpenMask[IntType] | DmaGccClearAllChannelsMask[IntType];
}

/**
 * @brief      get channel done flag Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether a channel done flag is asserted or not.
 *
 */
Common_FlagStatusType Dma_GetDoneStatus(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    return ((Common_FlagStatusType)Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.DONE);
}

/**
 * @brief      clear channel done flag Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     None
 *
 */
void Dma_ClearDoneStatus(const Dma_ChannelType Channel)
{
    Dma_RegWPtr->DMA_GCC = DMA_GCC_WPEN0_MASK | (uint32)Channel;
}

/**
 * @brief      clear all channels done flag Function
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dma_ClearAllChannelsDoneStatus(void)
{
    Dma_RegWPtr->DMA_GCC = DMA_GCC_WPEN0_MASK | DMA_GCC_CACDONE_MASK;
}

/**
 * @brief      get channel busy Status Function
 *
 * @param[in]  Channel: dma channel id
 *
 * @return     Common_FlagStatusType: whether a channel is busy or not.
 *
 */
Common_FlagStatusType Dma_GetChannelBusyStatus(const Dma_ChannelType Channel)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    return ((Common_FlagStatusType)Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.BUSY);
}

/**
 * @brief      set channel int mask Function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: int type
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 *                      - DMA_INT_ALL: all interrupt
 * @param[in]  IntMask: int mask
 *
 * @return     None
 *
 */
void Dma_IntMask(const Dma_ChannelType Channel, const Dma_IntType IntType,
                 const Common_IntMaskType IntMask)
{
    uint32       RegValue;
    const uint32 IntEnable = (COMMON_UNMASK == IntMask) ? 1U : 0U;

    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    switch (IntType)
    {
        case DMA_INT_ERROR:
            RegValue = Dma_RegWPtr->DMA_EIE;
            RegValue &= ~Dma_ChannelMask[Channel];
            RegValue |= (IntEnable << (uint32)Channel);
            Dma_RegWPtr->DMA_EIE = RegValue;
            break;

        case DMA_INT_DONE:
            Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.INTE = IntEnable;
            break;

        case DMA_INT_ALL:
            RegValue = Dma_RegWPtr->DMA_EIE;
            RegValue &= ~Dma_ChannelMask[Channel];
            RegValue |= (IntEnable << (uint32)Channel);
            Dma_RegWPtr->DMA_EIE = RegValue;
            Dma_RegBfPtr->DMA_CH_CONFIG[Channel].DMA_CS.INTE = IntEnable;
            break;

        default:
            /*Do nothing*/
            break;
    }
}

/**
 * @brief      Install callback function
 *
 * @param[in]  Channel: dma channel id
 * @param[in]  IntType: select interrupt type. DMA_INT_ALL is invalid.
 *                      - DMA_INT_ERROR: error interrupt
 *                      - DMA_INT_DONE: done interrupt
 * @param[in]  CbFun: indicate callback function
 *
 * @return    none
 *
 */
void Dma_InstallCallBackFunc(const Dma_ChannelType Channel, const Dma_IntType IntType,
                             Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT((uint32)Channel < DMA_CHANNEL_NUM);

    if (IntType < DMA_INT_ALL)
    {
        Dma_IsrCb[Channel][IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      dma transfer config Function
 *
 * @param[in]  Config:   Pointer to dma transfer configuration structure. NULL_PTR is invalid.
 *
 * @return     Common_ResultStatusType: function execution result
 *
 */
Common_ResultStatusType Dma_ConfigTransfer(const Dma_TransferConfigType *const Config)
{
    Common_ResultStatusType RetFlag = COMMON_SUCC;
    uint32                  RegValue;
    Dma_ChannelType         ChannelId;
    volatile uint32        *PriRegBase;

    COMMON_ASSERT(Config != NULL_PTR);
    COMMON_ASSERT((uint32)Config->Channel < DMA_CHANNEL_NUM);

    ChannelId = Config->Channel;
    PriRegBase = (volatile uint32 *)(DMA_PRIORITY_REG_BASEADDR +
                                     (((uint32)ChannelId >> DMA_SHIFT_2) * DMA_NUM_4));

    if ((Dma_GetRemainderBitop(Config->SrcAddr, Config->SrcTransferSize) != (boolean)FALSE) ||
        (Dma_GetRemainderBitop(Config->DestAddr, Config->DestTransferSize) != (boolean)FALSE))
    {
        RetFlag = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    if ((Dma_GetSignedRemainder(Config->MinorLoopSrcOffset, Config->SrcTransferSize) !=
         (boolean)FALSE) ||
        (Dma_GetSignedRemainder(Config->MinorLoopDestOffset, Config->DestTransferSize) !=
         (boolean)FALSE))
    {
        RetFlag = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    if ((Dma_GetSignedRemainder(Config->MajorLoopSrcOffset, Config->SrcTransferSize) !=
         (boolean)FALSE) ||
        (Dma_GetSignedRemainder(Config->MajorLoopDestOffset, Config->DestTransferSize) !=
         (boolean)FALSE))
    {
        RetFlag = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    if ((Dma_GetRemainderBitop(Config->TransferByteNum, Config->SrcTransferSize) !=
         (boolean)FALSE) ||
        (Dma_GetRemainderBitop(Config->TransferByteNum, Config->DestTransferSize) !=
         (boolean)FALSE))
    {
        RetFlag = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    if (0U == Config->TransferByteNum)
    {
        RetFlag = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    if (COMMON_SUCC == RetFlag)
    {
        /* dma channel config */
        DmaMux_RegBfPtr->DMA_MUX_CH_CFG[ChannelId].SRC_MUX =
            (uint32)Config->Source & DMAMUX_SOURCE_MASK;
        if (DMA_REQ_SOFTWARE != Config->Source)
        {
            DmaMux_RegBfPtr->DMA_MUX_CH_CFG[ChannelId].ENABLE = 1U;
        }
        else
        {
            DmaMux_RegBfPtr->DMA_MUX_CH_CFG[ChannelId].ENABLE = 0U;
        }

        RegValue = *PriRegBase;

        RegValue &= ~(DMA_CHANNEL_PRI_MASK << Dma_GetPriorityRegShift(ChannelId));
        RegValue |= (uint32)Config->ChannelPriority << Dma_GetPriorityRegShift(ChannelId);

        RegValue &= ~(DMA_CHANNEL_PREEMPT_MASK << Dma_GetPreemptRegShift(ChannelId));
        RegValue |= (uint32)Config->ChannelPreempt << Dma_GetPreemptRegShift(ChannelId);

        *PriRegBase = RegValue;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_CS.INTE = 1U - (uint32)Config->DoneIntMask;
        Dma_RegWPtr->DMA_EIE &= ~Dma_ChannelMask[ChannelId];
        Dma_RegWPtr->DMA_EIE |= ((1U - (uint32)Config->ErrorIntMask) << (uint32)ChannelId);

        /* transfer config */
        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_SADDR.SADDR = Config->SrcAddr;
        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_DADDR.DADDR = Config->DestAddr;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_AOFF.SAOFF = Config->MinorLoopSrcOffset;
        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_AOFF.DAOFF = Config->MinorLoopDestOffset;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_CS.SSIZE = (uint32)Config->SrcTransferSize;
        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_CS.DSIZE = (uint32)Config->DestTransferSize;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_CS.BWC = (uint32)Config->BwcStall;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_NUM.NUM = Config->TransferByteNum;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_MLAOFF.MLSAOFF = Config->MajorLoopSrcOffset;
        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_MLAOFF.MLDAOFF = Config->MajorLoopDestOffset;

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_ITER.MLITER = (uint16)(Config->MinorLoopNum);

        Dma_RegBfPtr->DMA_CH_CONFIG[ChannelId].DMA_CS.REQDIS =
            (uint32)Config->DisableRequestAfterDoneCmd;
    }
    else
    {
        /* Do nothing */
    }

    return RetFlag;
}

/** @} end of group Dma_Public_FunctionDefinition */

/** @} end of group DMA */

/** @} end of group Z20K148MS_Peripheral_Driver */
