/**************************************************************************************************/
/**
 * @file      : security_config.h
 * @brief     : MCU 安全模式配置接口
 *              - 进入带 backdoor 的安全模式
 *              - 通过擦除 IFR 解除安全模式
 *              - 通过 backdoor 密钥临时退出安全模式
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef SECURITY_CONFIG_H
#define SECURITY_CONFIG_H

#include "Common_Drv.h"

/**
 * @brief  配置 backdoor 密钥并进入安全模式，随后复位 MCU
 *
 * @note   须预先确保全局变量 BackdoorKey 与期望的 backdoor 密钥一致。
 *         复位后 MCU 进入安全模式，可通过相同密钥临时退出。
 */
void Enter_SecurityModeWithKey(void);

/**
 * @brief  擦除安全模式配置所在的 IFR sector，随后复位 MCU 以解除安全模式
 *
 * @note   擦除后安全模式配置消失，MCU 复位后不再进入安全模式。
 */
void Erae0TH_IFR_ExitSecurityMode(void);

/**
 * @brief  使用 backdoor 密钥临时退出安全模式
 *
 * @note   临时退出后，若 MCU 发生复位，将自动恢复安全模式。
 *         适合在程序运行期间为 Attach 调试创造窗口。
 */
void BackdoorKey_ExitSecurityMode(void);

/**
 * @brief  查询 MCU 当前是否处于安全模式
 *
 * @return   boolean
 * @retval   TRUE:   处于安全模式
 * @retval   FALSE:  未处于安全模式
 */
boolean Is_SecurityModeEnabled(void);

#endif /* SECURITY_CONFIG_H */
