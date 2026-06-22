/**************************************************************************************************/
/**
 * @file      : security_config.c
 * @brief     : MCU 安全模式配置实现
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "security_config.h"
#include "Dflash_Drv.h"
#include "Wdog_Drv.h"

/* 0th IFR phrase (address 0x02200000) 用于配置是否在复位后进入安全模式 */
#define TH0_IFR_0x02200000      0x02200000U
/* 对应安全模式的数值 */
#define SECURITYMODE_VALUE      0x0000F5ECU
/* 存放 backdoor key 的 IFR 起始地址 */
#define BACKDOORKEY_ADDR        0x02200010U

/* DFlash 命令配置 */
static Dflash_CmdConfigType s_FlashCmdCfg = {
    .Act      = DFLASH_CMD_ACT_WAIT,
    .CallBack = Wdog_Refresh,
};

/* 128-bit backdoor 密钥（LSB-aligned，须与 IFR 预配置值一致） */
static uint32 s_BackdoorKey[4] = {
    0x11223344U,
    0x55667788U,
    0x99AABBCCU,
    0xDDEEFF00U,
};

/**
 * @brief  写入安全模式配置值到 IFR
 */
static void Write_SecurityModeValue(void)
{
    Dflash_EnterSecurityMode(&s_FlashCmdCfg);
}

/**
 * @brief  将 backdoor 密钥写入 IFR 指定地址
 */
static void Write_BackdoorKey(void)
{
    Dflash_Program(BACKDOORKEY_ADDR, 16U, (uint8*)s_BackdoorKey, s_FlashCmdCfg.CallBack);
}

/* ================================================================================================ */
/* 对外接口                                                                                         */
/* ================================================================================================ */

/**
 * @brief  配置 backdoor 密钥并进入安全模式，随后复位 MCU
 */
void Enter_SecurityModeWithKey(void)
{
    Write_BackdoorKey();
    Write_SecurityModeValue();
    Common_SwResetSystem();
}

/**
 * @brief  擦除安全模式配置所在的 IFR sector，随后复位 MCU 以解除安全模式
 */
void Erae0TH_IFR_ExitSecurityMode(void)
{
    Dflash_EraseSector(TH0_IFR_0x02200000, &s_FlashCmdCfg);
    Common_SwResetSystem();
}

/**
 * @brief  使用 backdoor 密钥临时退出安全模式
 */
void BackdoorKey_ExitSecurityMode(void)
{
    Dflash_QueryKey((uint8*)s_BackdoorKey);
}

/**
 * @brief  查询 MCU 当前是否处于安全模式
 *
 * @return   boolean
 * @retval   TRUE:   处于安全模式
 * @retval   FALSE:  未处于安全模式
 */
boolean Is_SecurityModeEnabled(void)
{
    const Common_FlagStatusType stat = Dflash_GetStatus(DFLASH_STATUS_FSEC);
    return (COMMON_SET == stat) ? TRUE : FALSE;
}
