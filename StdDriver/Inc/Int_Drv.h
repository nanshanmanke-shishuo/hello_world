/*************************************************************************************************/
/**
 * @file      : Int_Drv.h
 * @brief     : Int module driver header code
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef INT_DRV_H
#define INT_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup INT
 *  @{
 */

/** @defgroup Int_Public_MacroDefinition
 *  @{
 */

/** @} end of Int_Public_MacroDefinition */

/** @defgroup Int_Public_TypeDefinition
 *  @{
 */

/** @} end of group Int_Public_TypeDefinition  */

/** @defgroup Int_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Int_Global_VariableDeclaration */

/** @defgroup Int_Public_FunctionDeclaration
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
Common_ResultStatusType Int_EnableIrq(const Z20_IrqNumType IrqNum);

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
uint32 Int_GetEnableIrq(const Z20_IrqNumType IrqNum);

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
Common_ResultStatusType Int_DisableIrq(const Z20_IrqNumType IrqNum);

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
uint32 Int_GetPendingIrq(const Z20_IrqNumType IrqNum);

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
Common_ResultStatusType Int_SetPendingIrq(const Z20_IrqNumType IrqNum);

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
Common_ResultStatusType Int_ClearPendingIrq(const Z20_IrqNumType IrqNum);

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
uint32 Int_GetActive(const Z20_IrqNumType IrqNum);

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
void Int_SetPriority(const Z20_IrqNumType IrqNum, const uint32 Priority);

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
uint32 Int_GetPriority(const Z20_IrqNumType IrqNum);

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
void Int_SetVector(const Z20_IrqNumType IrqNum, const uint32 Vector);

/**
 * @brief     Get interrupt vector address
 *
 * @param[in] IrqNum: Interrupt number, the valid value is defined in enum Z20_IrqNumType.
 *
 * @return    uint32: Interrupt handler address.
 *
 */
uint32 Int_GetVector(const Z20_IrqNumType IrqNum);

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
Common_ResultStatusType Int_ConfigSysTick(const uint32 Ticks);

/** @} end of group Int_Public_FunctionDeclaration */

/** @} end of group INT */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* INT_DRV_H */
