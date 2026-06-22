/*************************************************************************************************/
/**
 * @file      : Int_Drv.C
 * @brief     : Int module driver header code
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Int_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup INT
 *  @{
 */

/** @defgroup Int_Private_MacroDefinition
 *  @{
 */
#define INT_NVIC_IRQ_OFFSET   (16)
#define INT_OFFSET_2          (0x2U)
#define INT_SIZE_4            (0x4U)
#define INT_OFFSET_5          (0x5U)
#define INT_SIZE_PRIO_ALL     (0x8U)
#define INT_MASK_5BITS        (0x1FU)
#define INT_MASK_4BITS        (0xFU)
#define INT_PRIO_MASK_8BITS   (0xFFU)
#define INT_SYSTICK_MAXCOUNT  (0xFFFFFFU)
#define INT_PRIORITY_MAXVALUE (15U)
/** @} end of group Int_Private_MacroDefinition */

/** @defgroup Int_Private_TypeDefinition
 *  @{
 */

/** @} end of group Int_Private_TypeDefinition */

/** @defgroup Int_Global_VariableDefinition
 *  @{
 */

/** @} end of group Int_Global_VariableDefinition */

/** @defgroup Int_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief Int Register address array
 */

static Z20_SCBType *const  Int_ScbRegPtr = (Z20_SCBType *)Z20_SCB_BASE;
static Z20_NVICType *const Int_NvicRegPtr = (Z20_NVICType *)Z20_NVIC_BASE;

/** @} end of group Int_Private_VariableDefinition */

/** @defgroup Int_Private_FunctionDeclaration
 *  @{
 */

/** @} end of group Int_Private_FunctionDeclaration */

/** @defgroup Int_Private_FunctionDefinition
 *  @{
 */

/** @} end of group Int_Private_FunctionDefinition */

/** @defgroup Int_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief     Enable Interrupt.
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return    Common_ResultStatusType: Status of enable IRQ
 * @retval    COMMON_ERR  : Interrupt enable failed.
 * @retval    COMMON_SUCC : Interrupt enable successful.
 *
 */
Common_ResultStatusType Int_EnableIrq(const Z20_IrqNumType IrqNum)
{
    Common_ResultStatusType Ret = COMMON_ERR;

    if ((sint32)(IrqNum) >= 0)
    {
        Int_NvicRegPtr->ISER[(((uint32)IrqNum) >> INT_OFFSET_5)] =
            (uint32)(1UL << (((uint32)IrqNum) & INT_MASK_5BITS));

        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return (Ret);
}

/**
 * @brief     Get interrupt enable status.
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return    uint32: Interrupt enable status
 * @retval    0: Interrupt is not enabled.
 * @retval    1: Interrupt is enabled.
 *
 */
uint32 Int_GetEnableIrq(const Z20_IrqNumType IrqNum)
{
    uint32 IntEnStatus = 0U;
    uint32 Tmp;

    if ((sint32)(IrqNum) >= 0)
    {
        Tmp = (uint32)Int_NvicRegPtr->ISER[(((uint32)IrqNum) >> INT_OFFSET_5)];
        IntEnStatus =
            (uint32)(((Tmp & (1UL << (((uint32)IrqNum) & INT_MASK_5BITS))) != 0U) ? 1U : 0U);
    }
    else
    {
        /* Do nothing */
    }

    return (IntEnStatus);
}

/**
 * @brief     Disable interrupt.
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return    Common_ResultStatusType:Status of disable IRQ
 * @retval    COMMON_ERR  : Interrupt disable failed.
 * @retval    COMMON_SUCC : Interrupt disable successful.
 *
 */
Common_ResultStatusType Int_DisableIrq(const Z20_IrqNumType IrqNum)
{
    Common_ResultStatusType Ret = COMMON_ERR;

    if ((sint32)(IrqNum) >= 0)
    {
        Int_NvicRegPtr->ICER[(((uint32)IrqNum) >> INT_OFFSET_5)] =
            (uint32)(1UL << (((uint32)IrqNum) & INT_MASK_5BITS));
        Common_Dsb();
        Common_Isb();

        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return (Ret);
}

/**
 * @brief     Get interrupt pending status.
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return    uint32: Interrupt pending status
 * @retval    0: Interrupt status is not pending.
 * @retval    1: Interrupt status is pending.
 *
 */
uint32 Int_GetPendingIrq(const Z20_IrqNumType IrqNum)
{
    uint32 IntPendingStatus = 0U;
    uint32 Tmp;

    if ((sint32)(IrqNum) >= 0)
    {
        Tmp = (uint32)Int_NvicRegPtr->ISPR[(((uint32)IrqNum) >> INT_OFFSET_5)];
        IntPendingStatus =
            (uint32)(((Tmp & (1UL << (((uint32)IrqNum) & INT_MASK_5BITS))) != 0UL) ? 1U : 0U);
    }
    else
    {
        /* Do nothing */
    }

    return (IntPendingStatus);
}

/**
 * @brief     Set interrupt to pending.
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return    Common_ResultStatusType:Status of set IRQ pending
 * @retval    COMMON_ERR  : Interrupt pending setting failed.
 * @retval    COMMON_SUCC : Interrupt pending setting successful.
 *
 */
Common_ResultStatusType Int_SetPendingIrq(const Z20_IrqNumType IrqNum)
{
    Common_ResultStatusType Ret = COMMON_ERR;

    if ((sint32)(IrqNum) >= 0)
    {
        Int_NvicRegPtr->ISPR[(((uint32)IrqNum) >> INT_OFFSET_5)] =
            (uint32)(1UL << (((uint32)IrqNum) & INT_MASK_5BITS));

        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return (Ret);
}

/**
 * @brief     Clear interrupt pending status
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return    Common_ResultStatusType:Status of clear IRQ pending
 * @retval    COMMON_ERR  : Interrupt pending clear failed.
 * @retval    COMMON_SUCC : Interrupt pending clear successful.
 *
 */
Common_ResultStatusType Int_ClearPendingIrq(const Z20_IrqNumType IrqNum)
{
    Common_ResultStatusType Ret = COMMON_ERR;

    if ((sint32)(IrqNum) >= 0)
    {
        Int_NvicRegPtr->ICPR[(((uint32)IrqNum) >> INT_OFFSET_5)] =
            (uint32)(1UL << (((uint32)IrqNum) & INT_MASK_5BITS));

        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }

    return (Ret);
}

/**
 * @brief     Get Interrupt Active Status
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *                    This function can only enable the interrupt whose IrqNum >= 0;
 *                    Otherwise, this function takes no effect.
 *
 * @return   uint32:Interrupt active status
 * @retval   0: Interrupt status is not active.
 * @retval   1: Interrupt status is active.
 *
 */
uint32 Int_GetActive(const Z20_IrqNumType IrqNum)
{
    uint32 ActiveStatus = 0U;
    uint32 Tmp;

    if ((sint32)(IrqNum) >= 0)
    {
        Tmp = (uint32)Int_NvicRegPtr->IABR[(((uint32)IrqNum) >> INT_OFFSET_5)];
        ActiveStatus =
            (uint32)(((Tmp & (1UL << (((uint32)IrqNum) & INT_MASK_5BITS))) != 0U) ? 1U : 0U);
    }
    else
    {
        /* Do nothing */
    }

    return (ActiveStatus);
}

/**
 * @brief     Set interrupt priority
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 * @param[in] Priority: Priority value, for IrqNum>=0 the priority value range should be within
 *                      0-15. For IrqNum<0, only system handler
 *                      MemManageFault/BusFault/UsageFault/SVCall_IRQn/DebugMonitor/PendSV_IRQn/SysTick_IRQn
 *                      can be set.
 *
 * @return    None
 *
 */
void Int_SetPriority(const Z20_IrqNumType IrqNum, const uint32 Priority)
{
    COMMON_ASSERT(Priority <= INT_PRIORITY_MAXVALUE);
    COMMON_ASSERT((NMI_IRQn != IrqNum) && (HardFault_IRQn != IrqNum));
    if ((sint32)(IrqNum) >= 0)
    {
        Int_NvicRegPtr->IP[((uint32)IrqNum)] =
            (uint8)((Priority << (INT_SIZE_PRIO_ALL - INT_PRIO_BITS)) &
                    (uint32)INT_PRIO_MASK_8BITS);
    }
    else
    {
        Int_ScbRegPtr->SHP[(((uint32)IrqNum) & INT_MASK_4BITS) - INT_SIZE_4] =
            (uint8)((Priority << (INT_SIZE_PRIO_ALL - INT_PRIO_BITS)) &
                    (uint32)INT_PRIO_MASK_8BITS);
    }
}

/**
 * @brief     Get interrupt priority
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *
 * @return    uint32: Interrupt priority value, the value is valid only for IrqNum>=0.
 *                    For IrqNum<0, only system handler MemManageFault/BusFault/UsageFault
 *                    /SVCall_IRQn/DebugMonitor/PendSV_IRQn/SysTick_IRQn can be get.
 *
 */
uint32 Int_GetPriority(const Z20_IrqNumType IrqNum)
{
    uint32 IntPriority;
    COMMON_ASSERT((NMI_IRQn != IrqNum) && (HardFault_IRQn != IrqNum));

    if ((sint32)(IrqNum) >= 0)
    {
        IntPriority =
            ((uint32)Int_NvicRegPtr->IP[((uint32)IrqNum)] >> (INT_SIZE_PRIO_ALL - INT_PRIO_BITS));
    }
    else
    {
        IntPriority =
            ((uint32)Int_ScbRegPtr->SHP[(((uint32)IrqNum) & INT_MASK_4BITS) - INT_SIZE_4] >>
             (INT_SIZE_PRIO_ALL - INT_PRIO_BITS));
    }

    return (IntPriority);
}

/**
 * @brief     Set interrupt vector address
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 * @param[in] Vector: Interrupt handler address
 *
 * @return    None
 *
 * @note      Interrupt VTOR must been relocated to SRAM before.
 *            If VTOR is not present address 0 must be mapped to SRAM.
 *
 */
void Int_SetVector(const Z20_IrqNumType IrqNum, const uint32 Vector)
{
    uint32 *const Vectors = (uint32 *)Int_ScbRegPtr->VTOR;

    Vectors[(sint32)IrqNum + INT_NVIC_IRQ_OFFSET] = Vector;
}

/**
 * @brief     Get interrupt vector address
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *
 * @return    uint32: Interrupt handler address.
 *
 */
uint32 Int_GetVector(const Z20_IrqNumType IrqNum)
{
    const uint32 *const Vectors = (uint32 *)Int_ScbRegPtr->VTOR;
    uint32              Result;

    Result = Vectors[(sint32)IrqNum + INT_NVIC_IRQ_OFFSET];

    return (Result);
}

/**
 * @brief     SYSTICK config and enable
 *
 * @param[in] Ticks: Tick value that to be set.
 *                   The Ticks value range is 1U to 0x1000000U.
 *
 * @return    Common_ResultStatusType:Status of config system tick
 * @retval    COMMON_ERR  : SysTick configure failed.
 * @retval    COMMON_SUCC : SysTick configure successful.
 *
 * @note      Initializes the System Timer and its interrupt, and starts the System Tick Timer.
 *            Counter is in free running mode to generate periodic interrupts.
 *            The reload value is equal to the set tick value minus one. When the ticks value is 1
 *            the reload value is 0. It has the effect of disabling the SysTick counter on the next
 *            wrap.
 *
 */
Common_ResultStatusType Int_ConfigSysTick(const uint32 Ticks)
{
    COMMON_ASSERT(Ticks >= 0x01U);
    Common_ResultStatusType       Ret = COMMON_SUCC;
    static Z20_SysTickType *const Int_SysTickPtr = (Z20_SysTickType *)Z20_SYSTICK_BASE;
    uint32                        Temp;

    if ((Ticks - 0x01U) > (INT_SYSTICK_MAXCOUNT))
    {
        Ret = COMMON_ERR;
    }
    else
    {
        /* Set reload register */
        Int_SysTickPtr->LOAD = (uint32)(Ticks - 0x01U);
        /* Set Priority */
        Temp = ((uint32)((uint32)0x01U << INT_PRIO_BITS) - 0x01U);
        Int_SetPriority(SysTick_IRQn, Temp);
        /* Load Counter Value */
        Int_SysTickPtr->VAL = 0U;
        /* Enable SysTick IRQ and Start Timer */
        Temp = ((uint32)((uint32)0x01U << INT_OFFSET_2) | (uint32)((uint32)0x01U << 1U) |
                ((uint32)0x01U));
        Int_SysTickPtr->CTRL = Temp;
    }

    return (Ret);
}

/** @} end of group Int_Public_FunctionDefinition */

/** @} end of group INT */

/** @} end of group Z20K148MS_Peripheral_Driver */
