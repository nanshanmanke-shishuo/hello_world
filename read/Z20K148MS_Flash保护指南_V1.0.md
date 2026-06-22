# Z20K148MS Flash 保护指南

- 文档编号：AN-MEM-004
- 文档类型：应用笔记
- 版本：第 1.0 版
- 日期：2026 年 03 月
- 厂商：智芯半导体

## 1 简介

本应用笔记主要介绍如何使用 Z20K148MS 系列 MCU 的 Debug 口保护、PFlash 擦写保护、OTP 配置以及在应用开发过程中需要考虑的因素。

## 目录

- [1 简介](#1-简介)
- [2 Debug 口保护](#2-debug-口保护)
  - [2.1 安全模式配置](#21-安全模式配置)
  - [2.2 Debug 擦除功能禁用配置](#22-debug-擦除功能禁用配置)
  - [2.3 安全模式的解除](#23-安全模式的解除)
  - [2.4 Debug 口保护状态](#24-debug-口保护状态)
- [3 PFlash 保护](#3-pflash-保护)
  - [3.1 PFlash 保护的作用](#31-pflash-保护的作用)
  - [3.2 PFlash 保护](#32-pflash-保护)
  - [3.3 PFlash 保护状态](#33-pflash-保护状态)
- [4 OTP](#4-otp)
  - [4.1 OTP 的作用](#41-otp-的作用)
  - [4.2 OTP](#42-otp)
- [附录 A：MCU 安全模式例程](#附录-amcu-安全模式例程)
- [附录 B：PFlash 保护例程](#附录-bpflash-保护例程)
- [附录 C：OTP 例程](#附录-cotp-例程)
- [Version history](#version-history)

## 2 Debug 口保护

Debug 口保护是通过往特定 IFR 地址写入配置数据来实现的。

往 IFR `0x0220_0000` 开始的 16 字节写入 `0xF5EC`，复位后 MCU 将进入安全模式。MCU 安全模式下，禁止用户通过 Debug 口访问 MCU 内存资源，无法进行调试。需要注意的是，该功能无法阻止自身代码读取内存并向外发送。

往 IFR `0x02205FF0` 开始的 4 字节写入 `0x3EE2`，禁用 Debug 擦除功能。Debug 擦除功能禁用后，用户无法通过 Debug 口寄存器的操作来实现 Flash 数据的擦除。

### 2.1 安全模式配置

MCU 安全模式有 2 种配置方式：传统安全模式配置、带 backdoor 的安全模式配置。客户可以根据需求选择合适的配置方式。

#### 2.1.1 传统安全模式配置

往 Flash0 IFR 地址 `0x0220_0000` 的 `[15:0]` 位写入 `0xF5EC`，复位后 MCU 将进入安全模式，禁止用户通过 Debug 访问 MCU 内存资源。

通过 `DFLASH_FSTAT[FSEC]` 或者 `ADM-AP Status` 寄存器的 `bit2`，可以查看当前是否处于安全模式。

以 SDK 为例，可以参考以下函数调用步骤进入安全模式：

```c
Dflash_EnterSecurityMode(&FlashCmdCfg); // MCU 安全模式配置
Common_SwResetSystem();                 // 复位 MCU，进入安全模式
```

#### 2.1.2 带 backdoor 的安全模式配置

backdoor 是安全模式的临时退出机制。带 backdoor 的安全模式配置，在传统安全模式配置基础上，额外增加了 backdoor 密钥配置和解锁程序。

MCU 进入安全模式后，给解锁程序输入预先设置的 backdoor 密钥，可以临时退出安全模式，允许通过 Debug 访问 MCU 内存资源。MCU 复位后，又会重新回到安全模式。

Z20K148MS 系列芯片 backdoor 密钥有 128 位，按照 LSB 对齐，需要在 MCU 进入安全模式之前，被配置到 Flash0 IFR 指定地址上。

backdoor 密钥在 Flash0 IFR 上的地址：

| Key 字段 | 地址 |
|---|---|
| `Key[31:0]` | `0x0220_0010` |
| `Key[63:32]` | `0x0220_0014` |
| `Key[95:64]` | `0x0220_0018` |
| `Key[127:96]` | `0x0220_001C` |

使用 backdoor 密钥临时退出安全模式时，需要往 DFlash 写入密钥：

| Key 字段 | 写入寄存器 |
|---|---|
| `Key[31:0]` | `DFLASH_DATA0` |
| `Key[63:32]` | `DFLASH_DATA1` |
| `Key[95:64]` | `DFLASH_DATA2` |
| `Key[127:96]` | `DFLASH_DATA3` |

以 SDK 为例，可以参考如下函数调用步骤完成密钥配置：

```c
/* backdoor 密钥存放的地址 */
#define BACKDOORKEY_ADDR 0x02200010U

/* 预留的 backdoor 密钥 */
uint32 BackdoorKey[4] = {
    0x11223344,
    0x55667788,
    0x99AABBCC,
    0xDDEEFF00
};

/* 写入 backdoor 密钥 */
Dflash_Program(BACKDOORKEY_ADDR, 16, (uint8*)BackdoorKey, FlashCmdCfg.CallBack);
```

backdoor 解锁程序步骤：先往 `DFLASH_FDATA0` / `DFLASH_FDATA1` / `DFLASH_FDATA2` / `DFLASH_FDATA3` 寄存器写入正确密钥；然后往 `DFLASH_FCNFG[0]` 寄存器写 1；如果密钥正确，临时退出安全模式。

以 SDK 为例，可以参考如下函数调用步骤临时退出安全模式：

```c
/* 预留的 backdoor 密钥 */
uint32 BackdoorKey[4] = {
    0x11223344,
    0x55667788,
    0x99AABBCC,
    0xDDEEFF00
};

/* 使用 backdoor 密钥临时退出安全模式，MCU 复位后，自动恢复安全模式 */
Dflash_QueryKey((uint8*)BackdoorKey);
```

临时退出安全模式后，如果使用 IAR 的 `Download and Debug` 或者 `Debug without Downloading` 功能，会导致 MCU 重启，并恢复到安全模式，无法继续 Debug 调试。

临时退出安全模式后，可以通过 J-Link Commander 或者 IAR 的 Attach 功能调试 MCU。需要注意的是，必须选用芯片对应内核的 device 来进行 attach；如果使用智芯的 device 会导致复位。

以 IAR Attach 为例，Processor variant 需要选 Core，并且选中匹配的内核 device。否则，Attach 会触发 MCU 复位，重新进入安全模式，导致无法继续调试。

### 2.2 Debug 擦除功能禁用配置

Debug 擦除功能是：往 MCU `ADM-AP Control[0]` 寄存器写 1，触发 MCU Flash 整片擦除，包括 DFlash / PFlash / PFlash IFR。

Debug 擦除执行后，所有的 Flash 数据都会被擦除，包括安全模式配置。

在 IFR `0x02205FF0` 开始的 4 字节写入 `0x3EE2`，可以禁用该功能。

Debug 擦除功能可以和 MCU 安全模式配合使用。如果 Debug 擦除功能没有被禁用，可以通过该功能以擦除配置的方式，退出 MCU 安全模式。

一旦 Debug 擦除功能被禁用，如果 MCU 内部没有预留程序用来擦除安全模式配置，也没有预留 backdoor 程序用来临时退出安全模式，将会导致 MCU 永远处于安全模式中，无法通过 Debug 口进行调试，这是 MCU 的最终安全状态。

### 2.3 安全模式的解除

安全模式解除具体分成 3 种：

1. 使用 backdoor 功能；
2. 内置程序擦除安全模式配置；
3. Debug 擦除安全模式配置。

其中，内置程序擦除安全模式配置指的是：在 MCU 内部预留一个可以擦除 Flash0 IFR `0x0220_0000` 数据的功能；特殊条件下，例如接收到特定的通信报文后，触发该功能擦除安全模式配置，从而退出安全模式。例程参考附录 A。

Debug 擦除安全模式配置需要 Debug 擦除功能没有被禁用。Debug 擦除可以在 J-Link Commander 工具中调用脚本来实现，脚本需向智芯申请。将脚本内容复制到 J-Link Commander 工具中即可。

### 2.4 Debug 口保护状态

寄存器 `DFLASH_FSTAT[FSEC]` 和 `ADM-AP Status` 寄存器的 `bit2`，可以显示 MCU 是否处于安全状态。

寄存器 `DFLASH_FSTAT[DBG_ERSALL_DIS]` 可以显示 Debug 擦除功能是否被禁用。

通过 `Dflash_GetStatus` 函数可以查询以上状态，使用方法如下：

```c
/* 查询 MCU 是否禁用 ADM-AP 的 Debug erase all 功能 */
Status = Dflash_GetStatus(DFLASH_STATUS_DBG_ERSALL_DIS);

/* 查询 MCU 是否处于安全模式 */
Status = Dflash_GetStatus(DFLASH_STATUS_FSEC);
```

MCU 处于安全模式时，Flash 寄存器不可访问，但是可以通过 J-Link 工具访问 JTAG-DP 和 ADM-AP 寄存器。其中，`ADM-AP Status` 寄存器的 `bit5` 可以显示 Debug 擦除功能是否被禁用。可以先查询这个寄存器，再决定是否执行擦除操作。

## 3 PFlash 保护

### 3.1 PFlash 保护的作用

Z20K148MS 系列 MCU 可以通过配置，使 2M PFlash 特定区域中的数据不被擦写，实现 PFlash 区域的保护。

PFlash 保护例程参考附录 B。

### 3.2 PFlash 保护

Flash0 IFR 第 512 个 phrase，也就是 `0x02202000`，和第 513 个 phrase，也就是 `0x02202010`，中存储了 PFlash 保护的配置信息。

每个 bit 对应 PFlash 的 1 个 sector，bit 值由 1 变为 0 表示对应的 sector 被保护。

例如，第 512 个 phrase 的第 1 个字节配置为 `0xCD`。`0xCD` 的 `Bit1` / `Bit4` / `Bit5` 为 0，对应的 `sector-0` / `sector-4` / `sector-5` 被配置擦写保护。

PFlash 保护状态在寄存器 `DFLASH_FSTAT[PROT_VLD]` 中显示。

Flash0 IFR 第 514 个 phrase，也就是 `0x02202020`，中存储了解锁密钥。该密钥用来解除 Flash0 IFR 第 512 个 phrase 和第 513 个 phrase 所在 sector 的擦写保护。

第 512 个 phrase 和第 513 个 phrase 配置完成后，PFlash 保护不会立即生效，直到完成这两个 phrase 数据的读取。

PFlash 保护生效后，第 512 个 phrase 和第 513 个 phrase 所在的 sector 也会受到擦写保护。要想重新配置这两个 phrase，需要使用预留在 Flash0 IFR 第 514 个 phrase 中的密钥进行解锁。

Flash0 IFR 第 514 个 phrase 中存储的密钥，由于保密设计读出来永远是 0。

解锁 PFlash 保护的时候：先把正确密钥按照地址从低到高依次写到寄存器中，也就是 `DFLASH_FDATA0` / `DFLASH_FDATA1` / `DFLASH_FDATA2` / `DFLASH_FDATA3`；然后读取第 514 个 phrase 中的密钥，通过指针读取即可。如果密钥正确，立即解除第 512 个 phrase 和第 513 个 phrase 所在的 sector 擦写保护，允许重新配置 PFlash 保护。

### 3.3 PFlash 保护状态

PFlash 保护关键字生效后，被保护的 sector 不可被擦写。执行擦写动作会失败，`PFLASH_FSTAT` 寄存器中的 `[ACCERR]` 置位。

## 4 OTP

### 4.1 OTP 的作用

OTP 可以对 Z20K148MS 系列 MCU 的 2M PFlash 做永久性保护。

PFlash 写保护中预留了密钥，可以在解锁后重新配置 PFlash 的擦写保护权限。OTP 中没有密钥解锁机制，一旦 PFlash 区域的擦写保护配置完成，无法再做修改。

OTP 例程参考附录 C。

### 4.2 OTP

Flash0 IFR 第 1025 个 phrase，也就是 `0x02204010`，和第 1026 个 phrase，也就是 `0x02204020`，中存储了 PFlash 的 OTP 控制信息。

OTP 控制信息共 256 bit，每个 bit 对应 1 个 PFlash 的 sector。bit 值为 0 的时候，对应的 sector 就会受到擦写保护。具体的对应关系参考 PFlash 保护章节的示意图。

Flash0 IFR 第 1024 个 phrase，也就是 `0x02204000`，中储存了 OTP 使能信息。该 phrase 写入 `0xC0DEC0DE` 并且复位 MCU 后，OTP 功能才会激活。

此时，该 phrase 所在的 sector 受到擦写保护，任何擦写指令都会执行失败，同时置位 `PFLASH_FSTAT` 寄存器的 `[ACCERR]`。

> 注：OTP 激活后无法通过内置代码修改 OTP 配置。但是，可以通过 Debug 擦除整个 Flash 区域，使 OTP 信息失效。所以，使用 OTP 功能需要结合 MCU 安全模式配置，保证 OTP 配置生效后 OTP 区域数据不被更改。

## 附录 A：MCU 安全模式例程

```c
#include "Dflash_Drv.h"
#include "Wdog_Drv.h"
#include "Common_Drv.h"

#define TH0_IFR_0x02200000 0x02200000U /* 配置是否在复位后进入安全模式 */
#define SECURITYMODE_VALUE 0x0000F5ECU /* 对应安全模式的数值 */
#define BACKDOORKEY_ADDR   0x02200010U /* 存放 backdoor key 的地址 */

Dflash_CmdConfigType FlashCmdCfg = {
    .Act = DFLASH_CMD_ACT_WAIT,
    .CallBack = Wdog_Refresh
};

uint32 BackdoorKey[4] = {
    0x11223344,
    0x55667788,
    0x99AABBCC,
    0xDDEEFF00
};

/* 0th IFR phrase (address 0x02200000) lower 4 bytes programmed to 0xF5EC */
void Write_SecurityModeValue()
{
    Dflash_EnterSecurityMode(&FlashCmdCfg);
}

/* 128-bit backdoor key is set up with LSB-aligned in IFR data of address
 * 0x02200010, 0x02200014, 0x02200018, 0x0220001C
 */
void Write_BackdoorKey()
{
    Dflash_Program(BACKDOORKEY_ADDR, 16, (uint8*)BackdoorKey, FlashCmdCfg.CallBack);
}

/* Forbid Debug erase all request */
void Disable_DebugEraseAllRequest()
{
    Dflash_SetDebugEraseAllDisable(&FlashCmdCfg);
}

/* 测试不配置密钥的情况下，进入安全模式 */
void Test_Enter_SecurityModeWithoutKey()
{
    Write_SecurityModeValue();
    Common_SwResetSystem();
}

/* 测试在配置密钥的情况下，进入安全模式 */
void Test_Enter_SecurityModeWithKey()
{
    Write_BackdoorKey();
    Write_SecurityModeValue();
    Common_SwResetSystem();
}

/* 擦除 0th IFR phrase (address 0x02200000) 配置，来解除安全模式 */
void Test_Erae0TH_IFR_ExitSecurityMode()
{
    Dflash_EraseSector(TH0_IFR_0x02200000, &FlashCmdCfg);
    Common_SwResetSystem();
}

/* backdoor key 临时退出安全模式，MCU 复位后，自动恢复安全模式 */
void Test_BackdoorKey_ExitSecurityMode()
{
    Dflash_QueryKey((uint8*)BackdoorKey);
}
```

## 附录 B：PFlash 保护例程

```c
/* Pflash0/Pflash1 全部 sector 的写保护配置数组
 * 写到 0x02202000，对应 flash0；写到 0x02202010，对应 flash1
 * 被保护的 sector 不能被擦除，也不能被写入
 */

/* flash0 最后 1 个 sector (0x000FE000) 写保护 */
uint8 Pfalsh_ProtectionCfg[32] = {
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0x7F,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0x7F
};

/* Pflash 写保护配置区域的解锁密钥
 * 写在 0x02202020
 */
uint8 Pfalsh_ProtectionKey[16] = {
    0x23,0x44,0xFA,0x66,
    0x23,0x44,0xFA,0x66,
    0x23,0x44,0xFA,0x66,
    0x23,0x44,0xFA,0x66
};

/* Pflash 写入的测试数据 */
uint8 Pflash_TestArray[16] = {
    0x66,0x66,0x66,0x66,
    0x66,0x66,0x66,0x66,
    0x66,0x66,0x66,0x66,
    0x66,0x66,0x66,0x66
};

static Dflash_CmdConfigType FlashCmdCfg = {
    .Act = DFLASH_CMD_ACT_WAIT,
    .CallBack = Wdog_Refresh
};

static Pflash_CmdConfigType P_FlashCmdCfg = {
    .Act = PFLASH_CMD_ACT_WAIT,
    .CallBack = Wdog_Refresh
};

/* 给 Pflash0/Pflash1 全部 sector 配置是否写保护 */
void Test_WriteCnf_PfalshProtection()
{
    Pflash_ConfigWriteProtection(Pfalsh_ProtectionCfg, Wdog_Refresh);
}

/* 给 Pflash 写保护配置区域设置解锁密钥 */
void Test_SetKey_PfalshProtectCfgRegion()
{
    Pflash_ConfigWriteProtectionKeyValue(Pfalsh_ProtectionKey, Wdog_Refresh);
}

/* 解锁 Pflash 写保护配置区域 */
void Test_Unlock_PfalshProtecCfgRegion()
{
    Pflash_UnlockWriteProtection((uint32*)Pfalsh_ProtectionKey);
}

/* Pflash 擦写保护测试 */
void Test_Protection()
{
    Common_ResultStatusType Test_Status;

    /* 擦除 Pflash 写保护配置区域，初始化测试条件 */
    Dflash_EraseSector(0x02202000, &FlashCmdCfg);

    /* 擦除 flash1 最后 1 个 sector，初始化测试条件 */
    Pflash_EraseSector(0x001FE000, &P_FlashCmdCfg);

    /* 给 Pflash 写保护配置区域设置解锁密钥 */
    /* 即使配置完密钥，0x02202020 to 0x0220202F 读出来的值永远是 0，IAR memory 也永远显示 0 */
    Test_SetKey_PfalshProtectCfgRegion();

    /* 设置 flash0 和 flash1 最后 1 个 sector 为写保护，并且进入写保护 */
    Test_WriteCnf_PfalshProtection();

    /* 往 flash1 最后 1 个 sector 写入数据，测试是否被保护 */
    Test_Status = Pflash_ProgramPhrase(0x001FE000, Pflash_TestArray, &P_FlashCmdCfg);
    Test_Status = Pflash_VerifyPage(0x001FE000, &P_FlashCmdCfg);
    if (COMMON_SUCC != Test_Status)
    {
        printf("Flash1 Write protection Test---Fail\n");
    }

    /* 擦除 flash1 最后 1 个 sector，测试是否被保护 */
    Test_Status = Pflash_EraseSector(0x001FE000, &P_FlashCmdCfg);
    Test_Status = Pflash_VerifySector(0x001FE000, &P_FlashCmdCfg);
    if (COMMON_SUCC != Test_Status)
    {
        printf("Flash1 Erase Test---Fail\n");
    }

    /* 解锁 Pflash 写保护配置区域 */
    Test_Unlock_PfalshProtecCfgRegion();

    /* 擦除 Pflash 写保护配置区域，使用 Dflash 的驱动才能擦除和写入 IFR 数据 */
    Test_Status = Dflash_EraseSector(0x02202000, &FlashCmdCfg);
    if (COMMON_SUCC != Test_Status)
    {
        printf("Unlock IFR0---Fail\n");
    }

    /* 往 flash0 最后 1 个 sector 写入数据，测试是否解除保护 */
    Common_DisableInterrupts();
    Test_Status = Pflash_ProgramPhrase(0x001FE000, Pflash_TestArray, &P_FlashCmdCfg);
    Common_EnableInterrupts();
    if (COMMON_SUCC == Test_Status)
    {
        printf("Flash0 Write Test---Success\n");
    }
}
```

## 附录 C：OTP 例程

```c
/* Pflash0/Pflash1 全部 sector 的 OTP 配置数组
 * 被保护的 sector 不能被擦除，也不能被写入
 */
uint8 Pfalsh_OTPCfg[32] = {
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF, /* flash0 无 OTP 保护 */
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0x7F  /* flash1 最后 1 个 sector 有 OTP 保护 */
};

static Dflash_CmdConfigType FlashCmdCfg = {
    .Act = DFLASH_CMD_ACT_WAIT,
    .CallBack = Wdog_Refresh
};

static Pflash_CmdConfigType P_FlashCmdCfg = {
    .Act = PFLASH_CMD_ACT_WAIT,
    .CallBack = Wdog_Refresh
};

/* Pflash 写入的测试数据 */
static uint8 Pflash_TestArray[16] = {
    0x66,0x66,0x66,0x66,
    0x66,0x66,0x66,0x66,
    0x66,0x66,0x66,0x66,
    0x66,0x66,0x66,0x66
};

/* 设置 OTP 保护 flash1 最后 1 个 sector */
void Test_OTP_Active()
{
    /* 擦除 flash1 最后 1 个 sector，初始化测试条件 */
    Pflash_EraseSector(0x001FE000, &P_FlashCmdCfg);

    /* 写入 Pflash0/Pflash1 全部 sector 的 OTP 配置数组 */
    Pflash_ConfigOtpProtection(Pfalsh_OTPCfg, Wdog_Refresh);

    /* 使能 OTP 配置 */
    Pflash_EnableOtpProtection(&FlashCmdCfg);

    /* MCU 复位激活 OTP */
    Common_SwResetSystem();
}

/* 测试 OTP 保护激活后，flash1 最后 1 个 sector 的擦写情况 */
void Test_OTP_Test()
{
    Common_ResultStatusType Test_Status;

    /* 往 flash1 最后 1 个 sector 写入数据，测试是否有 OTP 保护 */
    Common_DisableInterrupts();
    Test_Status = Pflash_ProgramPhrase(0x001FE000, Pflash_TestArray, &P_FlashCmdCfg);
    Common_EnableInterrupts();

    if (COMMON_SUCC != Test_Status)
    {
        printf("Flash1 OTP Test---Success\n");
    }
}
```

## Version history

| Version | Date | Editor | Description |
|---|---|---|---|
| 1.0 | 2026/03/26 | Liu Jichang | Released |

## How to Reach Us

- Home Page: zhixin-semi.com/
- Web Support: http://www.zhixin-semi.com/

Information in this document is provided solely to enable system and software implementers to use Zhixin products. There are no express or implied copyright licenses granted hereunder to design or fabricate any integrated circuits based on the information in this document. Zhixin reserves the right to make changes without further notice to any products herein.

Zhixin makes no warranty, representation, or guarantee regarding the suitability of its products for any particular purpose, nor does Zhixin assume any liability arising out of the application or use of any product or circuit, and specifically disclaims any and all liability, including without limitation consequential or incidental damages.

“Typical” parameters that may be provided in Zhixin data sheets and/or specifications can and do vary in different applications, and actual performance may vary over time. All operating parameters, including “typicals,” must be validated for each customer application by customer's technical experts.

Zhixin does not convey any license under its patent rights nor the rights of others. Zhixin sells products pursuant to standard terms and conditions of sale, which can be found at the following address: http://www.zhixin-semi.com/

Zhixin and the Zhixin logo are trademarks of Zhixin Semiconductor, Inc. All rights reserved.

©2026 Zhixin Semiconductor, Inc.

Document Number: AN-MEM-004

Rev. 1.0, Mar., 2026
