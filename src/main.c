/**************************************************************************************************/
/**
 * @file      : main.c
 * @brief     : Hello world example file.
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @note      : This example contains sample code for customer evaluation purpose only. It is not
 * part of the production code deliverables. The example code is only tested under defined
 * environment with related context of the whole example project. Therefore, it is not guaranteed
 * that the example always works under user environment due to the diversity of hardware and
 * software environment. Do not use pieces copy of the example code without prior and separate
 * verification and validation in user environment.
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Common_Drv.h"
#include "Wdog_Drv.h"
#include "Stim_Drv.h"
#include "Int_Drv.h"
#include "Clock_Config.h"
#include "Serial.h"
#include "Kmu_Drv.h"
#include "test.h"
#include "zhx_key_inject.h"
#include "uds_can.h"
#include "Pkcs1.h"

#define EX_HELLO_WORLD_STRING "Hello world example."

static void Ex_ErrorHandle(void);
static void Test_SecureModeBackdoor(void);



static void Ex_ErrorHandle(void)
{
    /*User or application must add logic code to tackle this situation.*/
    for (;;)
    {
        Wdog_Refresh();

        /*User or application must add logic code to tackle this situation.*/
    }
}





int main(void)
{
    Common_ResultStatusType ret;
     ret = Ex_ClockInit();
    if (COMMON_ERR == ret)
    {
        Ex_ErrorHandle();
    }
    else
    {
        /* Do nothing */
    }
    /* 使能 KMU、AES、HMAC、PKC、TRNG、CAN 模块时钟 */
    Sysctrl_EnableModule(SYSCTRL_KMU);
    Sysctrl_EnableModule(SYSCTRL_AES);
    Sysctrl_EnableModule(SYSCTRL_HMAC);
    Sysctrl_EnableModule(SYSCTRL_PKC);
    Sysctrl_EnableModule(SYSCTRL_TRNG);
    Pkcs1_Init();

    /* 初始化 UDS over CAN（ISO-TP + 0x31 签名验签） */
    // ret = UdsCan_Init();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    // /* CBC 加解密回环测试 */
    //  ret = Test_Aes128Cbc();
    //  if (COMMON_SUCC != ret)
    //    {
    //      Ex_ErrorHandle();
    //    }

    /* 注入 AES 密钥到 KeyId=8（uint32 数组直接调用 Kmu_SetZhxKey） */
    // ret = Test_InjectAesKey_Direct();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    //  /* GCM 认证加解密回环测试 */
    // ret = Test_Aes128Gcm();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    /* CMAC 生成与验证测试 */
    // ret = Test_Aes128Cmac();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    /* SHA-256 分包 vs 一次性一致性测试 */
    // ret = Test_Sha256();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    /* TRNG 随机数生成测试 */
    // ret = Test_RandomGenerate();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    /* RSA 签名+验签回环测试 */
    ret = Test_RsaSignVerify();
    if (COMMON_SUCC != ret)
    {
        Ex_ErrorHandle();
    }

    // /* KMU Master Key 注入 */
    // ret = Test_KmuMasterKey();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    // /* ZHX Master Key 首次注入（使用默认全 0 AuthKey） */
    // ret = Test_ZhxInjectMasterKey();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    // /* ZHX AES-128 密钥注入到 KeyId=1（使用内部 Master Key 做 AuthKey） */
    // ret = Test_ZhxInjectAesKey();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    /* 验证 KMU 存储的密钥可用 */
    // ret = Test_VerifyStoredKeys();
    // if (COMMON_SUCC != ret)
    // {
    //     Ex_ErrorHandle();
    // }

    /* 检查 AES KeyId=0 是否已注入 */
    // boolean isAesKey0Present = Test_IsAesKey0Present();
    // if (FALSE == isAesKey0Present)
    // {
    //     Ex_ErrorHandle();
    // }

    /* 注入 AES-128 到 KeyId=1（使用指定密文包） */
    // ret = Test_InjectAesKeyId1();
    // if (COMMON_SUCC != ret)
    // {
    //     /* 查询详细 KMU 错误信息（可打断点观察） */
    //     ZhxKey_ErrorInfoType kmuErr = ZhxKey_GetKmuError();
    //     (void)kmuErr;
    //     Ex_ErrorHandle();
    // }

    /* 查询当前是否处于安全模式（可打断点观察返回值） */
    boolean isSecure = Test_IsSecurityMode();
    // (void)isSecure;

        for (;;)
    {
        
        Wdog_Refresh();
    }
}

