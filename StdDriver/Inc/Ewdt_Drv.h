/**************************************************************************************************/
/**
 * @file      : Ewdt_Drv.h
 * @brief     : EWDT module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef EWDT_DRV_H
#define EWDT_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup EWDT
 *  @{
 */

/** @defgroup  Ewdt_Public_MarcoDefinition
 *  @{
 */

/** @} end of group Ewdt_Public_MacroDefinition */

/** @defgroup Ewdt_Public_TypeDefinition
 *  @{
 */

/**
 * @brief EWDT input pin configuration definition.
 */
typedef enum
{
    EWDT_INPUT_DISABLED    = 0U, /*!< Input pin disabled                */
    EWDT_INPUT_ASSERT_LOW  = 1U, /*!< Input pin asserts when on low level */
    EWDT_INPUT_ASSERT_HIGH = 3U  /*!< Input pin asserts when on high level */
} Ewdt_InputStatusType;

/*!
 * @brief EWDT operate mode configuration structure.
 */
typedef struct
{
    Common_ControlStateType Wait;  /*!< Wait mode control
                                    - COMMON_ENABLE: counter continue
                                    - COMMON_DISABLE: counter halt
                                    */
    Common_ControlStateType Debug; /*!< Debug mode control
                                    - COMMON_ENABLE: counter continue
                                    - COMMON_DISABLE: counter halt
                                    */
} Ewdt_OperationModeType;

/*!
 * @brief EWDT configuration structure.
 */
typedef struct
{
    Ewdt_InputStatusType Input;     /*!< input config */
    Ewdt_OperationModeType OpMode;  /*!< Wait/Debug mode control */
    Common_IntMaskType IntMask;     /*!< int mask */
    uint32 CmpLowValue;             /*!< The window value: 32 bits */
    uint32 CmpHighValue;            /*!< The timeout value: 32 bits */
    Common_ControlStateType Enable; /*!< EWDT control
                                        - COMMON_ENABLE: enable EWDT
                                        - COMMON_DISABLE: disable EWDT
                                        */
    Common_ControlStateType Ticen;  /*!< time interval check
                                        - COMMON_ENABLE: enable time interval check
                                        - COMMON_DISABLE: disable time interval check
                                        */
} Ewdt_ConfigType;

/**
 *  @brief EWDT interrupt type definition
 */
typedef enum
{
    EWDT_INT_OUTPUTASSERT = 0U, /*!< EWDT output assert interrupt */
    EWDT_INT_ALL          = 1U  /*!< all interrupt */
} Ewdt_IntType;

/** @} end of group Ewdt_Public_TypeDefinition  */

/** @defgroup Ewdt_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Ewdt_Global_VariableDeclaration */

/** @defgroup Ewdt_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      EWDT initializes function.
 *
 * @param[in]  InitConfigPtr: Pointer to a EWDT configuration structure.
 *
 * @return     Common_ResultStatusType: The result of EWDT configuration.
 * @retval     COMMON_ERR: Failed to config EWDT.
 * @retval     COMMON_SUCC: Config EWDT successfully.
 *
 */
Common_ResultStatusType Ewdt_Init(const Ewdt_ConfigType * const InitConfigPtr);

/**
 * @brief      Refresh EWDT count function.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Ewdt_Refresh(void);

/**
 * @brief      Get EWDT input pin assertion config function.
 *
 * @param      None
 *
 * @return     Ewdt_InputStatusType: Input pin assertion config status.
 * @retval     EWDT_INPUT_DISABLED: Input pin disabled.
 * @retval     EWDT_INPUT_ASSERT_LOW: Input pin asserts when on low level.
 * @retval     EWDT_INPUT_ASSERT_HIGH: Input pin asserts when on high level.
 *
 */
Ewdt_InputStatusType Ewdt_GetInputAssertConfig(void);

/**
 * @brief      Get EWDT compare low reg value function.
 *
 * @param      None
 *
 * @return     uint32: Compare low reg value.
 *
 */
uint32 Ewdt_GetCompareLowValue(void);

/**
 * @brief      Get EWDT compare high reg value function.
 *
 * @param      None
 *
 * @return     uint32: Compare high reg value.
 *
 */
uint32 Ewdt_GetCompareHighValue(void);

/**
 * @brief      Get EWDT counter current value function.
 *
 * @param      None
 *
 * @return     uint32: Current counter count value.
 *
 */
uint32 Ewdt_GetCounter(void);

/**
 * @brief      Get flag indicates EWDT is enable/disable function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: EWDT enable status.
 * @retval     COMMON_RESET: EWDT is disabled.
 * @retval     COMMON_SET: EWDT is enabled.
 *
 */
Common_FlagStatusType Ewdt_GetEnableStatus(void);

/**
 * @brief      Get interrupt mask function.
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: all int type
 *
 * @return     Common_IntMaskType: Interrupt mask type.
 * @retval     COMMON_UNMASK: Interrupt unmask.
 * @retval     COMMON_MASK: Interrupt mask.
 *
 */
Common_IntMaskType Ewdt_GetIntMaskStatus(const Ewdt_IntType IntType);

/**
 * @brief      Clear EWDT interrupt flag function.
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: all int type
 *
 * @return     None
 *
 */
void Ewdt_ClearIntStatus(const Ewdt_IntType IntType);

/**
 * @brief      Get EWDT int flag function
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: all int type
 *
 * @return     Common_IntStatusType: Whether an int is occurred or not.
 * @return     COMMON_RESET: No interrupt occurred.
 * @return     COMMON_SET: Interrupt occurred.
 *
 */
Common_IntStatusType Ewdt_GetIntStatus(const Ewdt_IntType IntType);

/**
 * @brief      Install callback function.
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: invalid input
 * @param[in]  CbFun: indicate callback function.
 *
 * @return     None
 *
 */
void Ewdt_InstallCallBackFunc(const Ewdt_IntType IntType, Isr_CbFuncType * const CbFun);

/** @} end of group Ewdt_Public_FunctionDeclaration */

/** @} end of group EWDT */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* EWDT_DRV_H */
