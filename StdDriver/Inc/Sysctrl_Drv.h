/**************************************************************************************************/
/**
 * @file      : Sysctrl_Drv.h
 * @brief     : Sysctrl module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SYSCTRL_DRV_H
#define SYSCTRL_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SYSCTRL
 *  @{
 */

/** @defgroup Sysctrl_Public_MacroDefinition
 *  @{
 */

/** @} end of Sysctrl_Public_MacroDefinition */

/** @defgroup Sysctrl_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief SYSCTRL module type definition
 */
typedef enum
{
    SYSCTRL_WDOG = 0U,      /*!< WDOG */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_EWDT = 0x04U,   /*!< EWDT */
#endif
    SYSCTRL_STIM = 0x08U,   /*!< STIM */
    SYSCTRL_TIM0 = 0x0CU,   /*!< TIM0 */
    SYSCTRL_TIM1 = 0x10U,   /*!< TIM1 */
    SYSCTRL_TIM2 = 0x14U,   /*!< TIM2 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_TIM3 = 0x18U,   /*!< TIM3 */
    SYSCTRL_MCPWM0 = 0x1CU, /*!< MCPWM0 */
    SYSCTRL_MCPWM1 = 0x20U, /*!< MCPWM1 */
    SYSCTRL_MCPWM2 = 0x24U, /*!< MCPWM2 */
#endif
    SYSCTRL_TDG0 = 0x28U,   /*!< TDG0 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_TDG1 = 0x2CU,   /*!< TDG1 */
    SYSCTRL_TDG2 = 0x30U,   /*!< TDG2 */
#endif
    SYSCTRL_CAN0 = 0x34U,   /*!< CAN0 */
    SYSCTRL_CAN1 = 0x38U,   /*!< CAN1 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_CAN2 = 0x3CU,   /*!< CAN2 */
    SYSCTRL_CAN3 = 0x40U,   /*!< CAN3 */
    SYSCTRL_CAN4 = 0x44U,   /*!< CAN4 */
    SYSCTRL_CAN5 = 0x48U,   /*!< CAN5 */
    SYSCTRL_CAN6 = 0x4CU,   /*!< CAN6 */
    SYSCTRL_CAN7 = 0x50U,   /*!< CAN7 */
#endif
    SYSCTRL_UART0 = 0x54U,  /*!< UART0 */
    SYSCTRL_UART1 = 0x58U,  /*!< UART1 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_UART2 = 0x5CU,  /*!< UART2 */
    SYSCTRL_UART3 = 0x60U,  /*!< UART3 */
    SYSCTRL_UART4 = 0x64U,  /*!< UART4 */
    SYSCTRL_UART5 = 0x68U,  /*!< UART5 */
#endif
    SYSCTRL_SPI0 = 0x6CU,   /*!< SPI0 */
    SYSCTRL_SPI1 = 0x70U,   /*!< SPI1 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_SPI2 = 0x74U,   /*!< SPI2 */
    SYSCTRL_SPI3 = 0x78U,   /*!< SPI3 */
    SYSCTRL_SPI4 = 0x7CU,   /*!< SPI4 */
    SYSCTRL_SPI5 = 0x80U,   /*!< SPI5 */
#endif
    SYSCTRL_I2C0 = 0x84U,   /*!< I2C0 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_I2C1 = 0x88U,   /*!< I2C1 */
    SYSCTRL_I2C2 = 0x8CU,   /*!< I2C2 */
    SYSCTRL_I2C3 = 0x90U,   /*!< I2C3 */
    SYSCTRL_I2S0 = 0x94U,   /*!< I2S0 */
    SYSCTRL_I2S1 = 0x98U,   /*!< I2S1 */
#endif
    SYSCTRL_ADC0 = 0x9CU,   /*!< ADC0 */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_ADC1 = 0xA0U,   /*!< ADC1 */
    SYSCTRL_ADC2 = 0xA4U,   /*!< ADC2 */
    SYSCTRL_CMP0 = 0xA8U,   /*!< CMP0 */
#endif
    SYSCTRL_CRC = 0xACU,    /*!< CRC */
    SYSCTRL_AES = 0xB0U,    /*!< AES */
    SYSCTRL_TRNG = 0xB4U,   /*!< TRNG */
    SYSCTRL_PFLASH = 0xB8U, /*!< PFLASH */
    SYSCTRL_DFLASH = 0xBCU, /*!< DFLASH */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_XSPI = 0xC0U,   /*!< XSPI */
#endif
    SYSCTRL_DMA = 0xC4U,    /*!< DMA */
    SYSCTRL_DMAMUX = 0xC8U, /*!< DMAMUX */
    SYSCTRL_PORTA = 0xCCU,  /*!< PORTA */
    SYSCTRL_PORTB = 0xD0U,  /*!< PORTB */
    SYSCTRL_PORTC = 0xD4U,  /*!< PORTC */
    SYSCTRL_PORTD = 0xD8U,  /*!< PORTD */
    SYSCTRL_PORTE = 0xDCU,  /*!< PORTE */
    SYSCTRL_TMU = 0xE0U,    /*!< TMU */
    SYSCTRL_SMPU = 0xE4U,   /*!< SMPU */
    SYSCTRL_GPIO = 0xE8U,   /*!< GPIO */
#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
    SYSCTRL_SENT0 = 0xECU,  /*!< SENT0 */
    SYSCTRL_SENT1 = 0xF0U,  /*!< SENT1 */
#endif
    SYSCTRL_HMAC = 0xF4U,   /*!< HMAC */
    SYSCTRL_PKC = 0xF8U,    /*!< PKC */
    SYSCTRL_CTIM0 = 0xFCU,  /*!< CTIM0 */
    SYSCTRL_KMU = 0x100U    /*!< KMU */
} Sysctrl_ModuleType;

/** @} end of group Sysctrl_Public_TypeDefinition */

/** @defgroup Sysctrl_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Sysctrl_Global_VariableDeclaration */

/** @defgroup Sysctrl_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Reset module
 *
 * @param[in]  Module: Select which module to reset.
 *                     The valid value is defined in enum.SYSCTRL_Module_t.
 *                     If type SYSCTRL_WDOG,SYSCTRL_DFLASH,SYSCTRL_PFLASH,SYSCTRL_SMPU,
 *                     SYSCTRL_DMA are used as input parameters for the function,
 *                     the function will take no effect.
 *
 * @return     none
 *
 */
void Sysctrl_ResetModule(const Sysctrl_ModuleType Module);

/**
 * @brief      Enable module. The module is enabled in normal/wait/stop modes.
 *
 * @param[in]  Module: Select which module to enable..
 *
 * @return     none
 *
 */
void Sysctrl_EnableModule(const Sysctrl_ModuleType Module);

/**
 * @brief      Enable module but the module is off in stop mode.
 *
 * @param[in]  Module: Select which module to enable.
 *                     The valid value is defined in enum.SYSCTRL_Module_t.
 *                     If type SYSCTRL_WDOG is used as input parameters for the function,
 *                     the function will take no effect.
 *
 * @return     none
 *
 */
void Sysctrl_EnableModuleWithOffInStopMode(const Sysctrl_ModuleType Module);

/**
 * @brief      Disable module
 *
 * @param[in]  Module: Select which module to disable.
 *
 * @return     none
 *
 */
void Sysctrl_DisableModule(const Sysctrl_ModuleType Module);

/**
 * @brief      Config the module write access limits
 *
 * @param[in]  Module: Select which module to enable.
 *                     The valid value is defined in enum.SYSCTRL_Module_t.
 *                     If type PARCC_DFLASH, PARCC_PFLASH, PARCC_PFLASH is used as input parameters
 *                     for the function, the function will take no effect.
 * @param[in]  WriteLock: write lock
 *                        - COMMON_ENABLE: Peripheral register write is denied
 *                        - COMMON_DISABLE:  Peripheral register write is allowed
 * @param[in]  SupervisorEn: supervisor enable
 *                        - COMMON_ENABLE: Peripheral register write is allowed in
 *                                  supervisor mode,but denied in user mode
 *                        - COMMON_DISABLE:  Peripheral register write is allowed in
 *                                   both supervisor and user mode
 *
 * @return     none
 *
 */
void Sysctrl_ModuleWriteControl(const Sysctrl_ModuleType      Module,
                                const Common_ControlStateType WriteLock,
                                const Common_ControlStateType SupervisorEn);

/** @} end of group Sysctrl_Public_FunctionDeclaration */

/** @} end of group SYSCTRL */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* SYSCTRL_DRV_H */
