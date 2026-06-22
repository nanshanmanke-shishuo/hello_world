按你的修正重新整理了：**Counter/CID 从 0 开始**，`WP/KV/KU/VO` 做成 `bool` 参数让使用者选择；`KT/KL` 由密钥类型和长度自动生成。手册里 ZHX_KEY 由 Header、Payload、Space 组成，Header 包含 `CID[27:0]`、`FID[10:0]` 和 padding；FID 中正好包含 `WP/KV/KU/VO/KT/KL`。 

# ZHX 系列密钥注入代码生成需求文档

## 1. 目标

生成一套用于 Z20K148MS MCU 的 ZHX 系列密钥注入代码，支持：

1. ZHX_MASTER_KEY 主密钥注入
2. AES 密钥注入
3. RSA 密钥注入

代码需要完成：

```text
1. 根据用户输入生成 ZHX_KEY Header
2. 拼接 ZHX_KEY 明文数据
3. 调用 AES-256-GCM 生成 CipherText 和 Tag
4. 生成注入所需 IV / AAD / LENX / CipherText / MAC
5. 调用底层 SetKey / KMU API 完成密钥注入
```

---

## 2. 基本流程

密钥注入整体流程如下：

```text
用户选择 KeyType / KeyIndex / KeyLength
        ↓
用户输入 Counter/CID
        ↓
用户选择 WP / KV / KU / VO
        ↓
程序自动生成 KT / KL
        ↓
程序生成 FID
        ↓
程序生成 ZHX_KEY Header
        ↓
程序拼接 ZHX_KEY 明文：
    Plaintext = Header || Payload || Space
        ↓
程序使用 AES-256-GCM 加密 Plaintext
        ↓
输出 CipherText + Tag
        ↓
调用 SetKey / KMU ZHX key update API
```

---

## 3. 支持的密钥类型

### 3.1 主密钥 ZHX_MASTER_KEY

主密钥信息：

```text
KeyType = MASTER
KT      = 0
KeyIndex = 0
KL      = 2
Length  = 256 bit
Payload = 256 bit master key
```

主密钥注入需要区分两种模式：

```c
typedef enum
{
    ZHX_MASTER_INJECT_FIRST_TIME = 0,
    ZHX_MASTER_INJECT_UPDATE     = 1
} ZhxMasterInjectMode;
```

模式说明：

```text
首次注入主密钥：
    AuthKey = 默认全 0 key
    只允许用于授权 key 和目标 key 相同的首次注入场景

更新主密钥：
    AuthKey = 旧的 ZHX_MASTER_KEY
```

---

### 3.2 AES 密钥

AES 信息：

```text
KeyType = AES
KT      = 1
KeyIndex = 0 ~ 19
```

支持长度：

```text
AES128:
    KL = 0
    Payload = 128 bit = 16 byte = 4 word

AES256:
    KL = 2
    Payload = 256 bit = 32 byte = 8 word
```

AES 明文输入要求：

```text
AES128 = 32 个 hex 字符
AES256 = 64 个 hex 字符
```

---

### 3.3 RSA 密钥

RSA 信息：

```text
KeyType = RSA
KT      = 3
KeyIndex = 0 ~ 1
```

支持长度：

```text
RSA2048:
    KL = 4
    n = 2048 bit
    d = 2048 bit
    Payload = n || d

RSA3072:
    KL = 5
    n = 3072 bit
    d = 3072 bit
    Payload = n || d

RSA4096:
    KL = 6
    n = 4096 bit
    d = 4096 bit
    Payload = n || d
```

RSA 输入要求：

```text
1. n 为 modulus
2. d 为 privateExponent
3. 程序内部拼接 Payload = n || d
4. n 和 d 必须等长
5. OpenSSL 输出中 modulus 前面的 00 前导字节需要去掉
6. 输入必须是连续 hex 字符，不允许冒号、空格、换行
```

---

## 4. ZHX_KEY 格式

ZHX_KEY 明文由三部分组成：

```text
ZHX_KEY = Header || Payload || Space
```

说明：

```text
Header  = CID[27:0] + FID[10:0] + Padding
Payload = 真实密钥数据
Space   = 剩余空间，按手册要求填充，通常填 1
```

代码中需要提供函数统一生成 ZHX_KEY 明文。

---

## 5. Counter / CID 设计

Counter 对应 ZHX_KEY Header 里的：

```text
CID[27:0] / CNT
```

本项目设计规定：

```text
Counter 从 0 开始
Counter 使用 28 bit
Counter 最大值不得超过 0x0FFFFFFF
```

代码检查要求：

```c
if (counter > 0x0FFFFFFFU)
{
    return ZHX_KEY_ERR_COUNTER;
}
```

说明：

```text
1. Counter/CID 由调用者输入
2. Counter 从 0 开始
3. 如果底层可以读取旧 Counter，更新时建议检查 new_counter > old_counter
4. 如果底层无法读取旧 Counter，则由使用者保证 Counter 正确递增
```

---

## 6. FID 字段设计

FID 共 11 bit：

```text
FID[10]    = WP
FID[9]     = KV
FID[8]     = KU
FID[7]     = VO
FID[6:4]   = KT
FID[3:0]   = KL
```

字段含义：

```text
WP = Write Protection，是否写保护
KV = Key Valid，是否有效
KU = Key Usage，密钥用途
VO = Verify Only，是否仅验证
KT = Key Type，密钥类型
KL = Key Length，密钥长度
```

---

## 7. WP / KV / KU / VO 作为 bool 参数

`WP / KV / KU / VO` 需要由使用者配置，代码中使用 bool 类型参数。

建议定义：

```c
typedef struct
{
    bool write_protection;  /* WP: true = 写保护 */
    bool key_valid;         /* KV: true = 密钥有效 */
    bool key_usage;         /* KU: true = MAC 类用途，false = 普通用途 */
    bool verify_only;       /* VO: true = 仅验证 */
} ZhxKeyAttr;
```

含义：

```text
write_protection:
    false = 不写保护
    true  = 写保护

key_valid:
    false = 密钥无效
    true  = 密钥有效

key_usage:
    false = 普通用途，例如 AES 加解密、RSA 普通用途
    true  = MAC 生成 / MAC 验证类用途

verify_only:
    false = 非仅验证
    true  = 仅验证
```

开发阶段推荐默认值：

```c
ZhxKeyAttr attr = {
    .write_protection = false,
    .key_valid        = true,
    .key_usage        = false,
    .verify_only      = false
};
```

量产写保护时可以设置：

```c
ZhxKeyAttr attr = {
    .write_protection = true,
    .key_valid        = true,
    .key_usage        = false,
    .verify_only      = false
};
```

MAC 验证类密钥可以设置：

```c
ZhxKeyAttr attr = {
    .write_protection = false,
    .key_valid        = true,
    .key_usage        = true,
    .verify_only      = true
};
```

---

## 8. KT 自动生成

KT 不需要使用者手动输入，由 KeyType 自动生成。

定义：

```c
typedef enum
{
    ZHX_KEY_TYPE_MASTER = 0U,
    ZHX_KEY_TYPE_AES    = 1U,
    ZHX_KEY_TYPE_HMAC   = 2U,
    ZHX_KEY_TYPE_RSA    = 3U,
    ZHX_KEY_TYPE_ECC    = 4U
} ZhxKeyType;
```

映射关系：

```text
MASTER -> KT = 0
AES    -> KT = 1
HMAC   -> KT = 2
RSA    -> KT = 3
ECC    -> KT = 4
```

本项目当前只要求实现：

```text
MASTER
AES
RSA
```

---

## 9. KL 自动生成

KL 不需要使用者手动输入，由 KeyLength 自动生成。

定义：

```c
typedef enum
{
    ZHX_KEY_LEN_128BIT  = 0U,
    ZHX_KEY_LEN_256BIT  = 2U,
    ZHX_KEY_LEN_512BIT  = 3U,
    ZHX_KEY_LEN_2048BIT = 4U,
    ZHX_KEY_LEN_3072BIT = 5U,
    ZHX_KEY_LEN_4096BIT = 6U
} ZhxKeyLength;
```

映射关系：

```text
AES128      -> KL = 0
AES256      -> KL = 2
MASTER256   -> KL = 2
RSA2048     -> KL = 4
RSA3072     -> KL = 5
RSA4096     -> KL = 6
```

---

## 10. FID 生成函数

代码需要实现：

```c
static uint32_t Zhx_BuildFid(const ZhxKeyAttr *attr,
                             ZhxKeyType key_type,
                             ZhxKeyLength key_len)
{
    uint32_t fid = 0U;

    if (attr == NULL)
    {
        return 0U;
    }

    fid |= ((attr->write_protection ? 1U : 0U) << 10);
    fid |= ((attr->key_valid        ? 1U : 0U) << 9);
    fid |= ((attr->key_usage        ? 1U : 0U) << 8);
    fid |= ((attr->verify_only      ? 1U : 0U) << 7);
    fid |= (((uint32_t)key_type & 0x7U) << 4);
    fid |= (((uint32_t)key_len  & 0xFU));

    return fid;
}
```

要求：

```text
1. WP/KV/KU/VO 使用 bool 参数
2. KT 由 key_type 自动生成
3. KL 由 key_len 自动生成
4. 不允许调用者直接手写 FID
```

---

## 11. Header 生成函数

需要实现函数：

```c
static bool Zhx_BuildKeyHeader(uint32_t counter,
                               uint32_t fid,
                               uint32_t header[4])
{
    if (header == NULL)
    {
        return false;
    }

    if (counter > 0x0FFFFFFFU)
    {
        return false;
    }

    /*
     * TODO:
     * 按 ZHX_KEY Header 位图拼接：
     * CID[27:0] = counter
     * FID[10:0] = fid
     * Padding 按手册要求填充
     *
     * 注意：
     * 这里必须严格按照手册 Figure 21-10 的 bit 位置实现。
     * 最终 word 顺序需要结合 SDK 示例或实测确认。
     */

    header[0] = 0U;
    header[1] = 0U;
    header[2] = 0xFFFFFFFFU;
    header[3] = 0xFFFFFFFFU;

    return true;
}
```

要求：

```text
1. Header 拼位必须封装成函数
2. Counter 只允许 28 bit
3. FID 只允许 11 bit
4. Padding 统一处理
5. 需要单元测试验证 Header 拼接结果
```

---

## 12. Payload 生成规则

### 12.1 MASTER Payload

```text
Payload = master key
Length  = 256 bit = 32 byte = 8 word
```

---

### 12.2 AES Payload

```text
AES128:
    Payload = AES key
    Length = 128 bit = 16 byte = 4 word

AES256:
    Payload = AES key
    Length = 256 bit = 32 byte = 8 word
```

---

### 12.3 RSA Payload

```text
RSA2048:
    Payload = n || d
    n = 256 byte
    d = 256 byte
    Payload = 512 byte

RSA3072:
    Payload = n || d
    n = 384 byte
    d = 384 byte
    Payload = 768 byte

RSA4096:
    Payload = n || d
    n = 512 byte
    d = 512 byte
    Payload = 1024 byte
```

---

## 13. Plaintext 拼接

GCM 加密前的明文为：

```text
Plaintext = ZHX_KEY Header || Payload || Space
```

代码需要实现：

```c
bool Zhx_BuildPlaintext(const uint32_t header[4],
                        const uint8_t *payload,
                        uint32_t payload_len,
                        uint8_t *plaintext,
                        uint32_t plaintext_max_len,
                        uint32_t *plaintext_len);
```

要求：

```text
1. Header 在最前面
2. Header 后面接 Payload
3. Payload 后面接 Space
4. Space 按手册要求填 1，即 0xFF
5. 不允许动态内存 malloc
6. 所有长度必须检查
```

---

## 14. IV 设计

IV 有效长度为：

```text
96 bit = 12 byte
```

但为了适配硬件寄存器，头文件中按 4 word 保存：

```c
static const uint32_t iv[4] = {
    0x11111111U,
    0x11111111U,
    0x11111111U,
    0x00000000U
};
```

说明：

```text
前 3 个 word = 96 bit 有效 IV
最后 1 个 word = padding
```

要求：

```text
1. IV 有效长度固定 96 bit
2. 同一个 AuthKey 下 IV 不得重复
3. 开发阶段可以手动输入
4. 量产阶段建议随机生成
```

---

## 15. AAD 设计

ZHX key update 中 AAD 使用 Key ID，固定长度：

```text
AAD = Key ID
AAD length = 128 bit = 16 byte = 4 word
```

代码中设计为：

```c
static const uint32_t aad[4] = {
    /* Key ID */
};
```

要求：

```text
1. AAD 由 key_type 和 key_index 自动生成
2. AAD 不需要用户手动输入
3. AAD 固定 128 bit
4. word 顺序需要与 SDK / 手册要求保持一致
```

---

## 16. LENX 设计

LENX 表示：

```text
LENX = LEN[A] || LEN[C]
```

其中：

```text
LEN[A] = AAD bit length
LEN[C] = CipherText bit length
```

本项目中：

```text
LEN[A] = 128 bit
LEN[C] = CipherText 实际 bit 长度
```

代码中设计为：

```c
static const uint32_t lenx[4] = {
    /* 128-bit LENX */
};
```

要求：

```text
1. LEN[A] 固定为 128 bit
2. LEN[C] 根据 cipher text 长度自动计算
3. AES / RSA / MASTER 的 LEN[C] 不同，不能写死
4. LENX word 顺序必须与 SDK / 手册保持一致
```

---

## 17. AES-256-GCM 输入输出

GCM 输入：

```text
Key       = AuthKey
IV        = 96 bit IV
AAD       = Key ID，128 bit
Plaintext = Header || Payload || Space
```

GCM 输出：

```text
CipherText
Tag
```

Tag 长度：

```text
128 bit = 16 byte
```

---

## 18. AuthKey 选择规则

### 18.1 注入 AES / RSA

```text
AuthKey = ZHX_MASTER_KEY
```

### 18.2 首次注入 ZHX_MASTER_KEY

```text
AuthKey = 默认全 0 key
```

限制：

```text
首次主密钥注入模式只允许在 authorized key 为空时使用。
此时只能更新自身，不能更新其他 user key。
```

### 18.3 更新 ZHX_MASTER_KEY

```text
AuthKey = 旧的 ZHX_MASTER_KEY
```

禁止：

```text
禁止使用 NewKey 自己加密自己。
```

---

## 19. 注入数据结构

建议定义：

```c
typedef struct
{
    ZhxKeyType key_type;
    uint32_t key_index;
    ZhxKeyLength key_len;
    uint32_t counter;
    ZhxKeyAttr attr;
    uint32_t fid;

    const uint32_t *iv;
    uint32_t iv_word_len;

    const uint32_t *aad;
    uint32_t aad_word_len;

    const uint32_t *lenx;
    uint32_t lenx_word_len;

    const uint32_t *cipher;
    uint32_t cipher_word_len;

    const uint32_t *mac;
    uint32_t mac_word_len;
    uint32_t mac_bit_len;

} ZhxKeyUpdateImage;
```

---

## 20. 头文件示例

```c
#ifndef ZHX_KEY_IMAGE_AES0_H
#define ZHX_KEY_IMAGE_AES0_H

#include <stdint.h>
#include <stdbool.h>
#include "zhx_key_inject.h"

static const uint32_t g_aes0_iv[4] = {
    0x11111111U,
    0x11111111U,
    0x11111111U,
    0x00000000U
};

static const uint32_t g_aes0_aad[4] = {
    /* Key ID, 128 bit */
    0x00000000U,
    0x00000000U,
    0x00000000U,
    0x00000000U
};

static const uint32_t g_aes0_lenx[4] = {
    /* LEN[A] || LEN[C] */
    0x00000000U,
    0x00000080U,
    0x00000000U,
    0x00000000U
};

static const uint32_t g_aes0_cipher[] = {
    /* AES-256-GCM CipherText */
};

static const uint32_t g_aes0_mac[4] = {
    /* AES-256-GCM Tag */
};

static const ZhxKeyUpdateImage g_aes0_key_image = {
    .key_type        = ZHX_KEY_TYPE_AES,
    .key_index       = 0U,
    .key_len         = ZHX_KEY_LEN_128BIT,
    .counter         = 0U,
    .attr            = {
        .write_protection = false,
        .key_valid        = true,
        .key_usage        = false,
        .verify_only      = false
    },
    .fid             = 0U,

    .iv              = g_aes0_iv,
    .iv_word_len     = 4U,

    .aad             = g_aes0_aad,
    .aad_word_len    = 4U,

    .lenx            = g_aes0_lenx,
    .lenx_word_len   = 4U,

    .cipher          = g_aes0_cipher,
    .cipher_word_len = sizeof(g_aes0_cipher) / sizeof(g_aes0_cipher[0]),

    .mac             = g_aes0_mac,
    .mac_word_len    = 4U,
    .mac_bit_len     = 128U
};

#endif
```

---

## 21. 注入接口设计

需要生成：

```c
typedef enum
{
    ZHX_KEY_INJECT_OK = 0,
    ZHX_KEY_INJECT_ERR_PARAM,
    ZHX_KEY_INJECT_ERR_TYPE,
    ZHX_KEY_INJECT_ERR_INDEX,
    ZHX_KEY_INJECT_ERR_LEN,
    ZHX_KEY_INJECT_ERR_COUNTER,
    ZHX_KEY_INJECT_ERR_GCM,
    ZHX_KEY_INJECT_ERR_DRIVER,
    ZHX_KEY_INJECT_ERR_VERIFY
} ZhxKeyInjectResult;

ZhxKeyInjectResult ZhxKey_InjectOne(const ZhxKeyUpdateImage *image);
ZhxKeyInjectResult ZhxKey_InjectAll(void);
```

---

## 22. ZhxKey_InjectOne 流程

```c
ZhxKeyInjectResult ZhxKey_InjectOne(const ZhxKeyUpdateImage *image)
{
    if (image == NULL)
    {
        return ZHX_KEY_INJECT_ERR_PARAM;
    }

    /*
     * 1. 检查 key_type
     * 2. 检查 key_index
     * 3. 检查 key_len
     * 4. 检查 counter <= 0x0FFFFFFF
     * 5. 检查 IV/AAD/LENX/MAC 长度
     * 6. 检查 cipher 非空
     * 7. 调用底层 SetKey / KMU 接口
     */

    return ZHX_KEY_INJECT_OK;
}
```

---

## 23. 参数检查要求

必须检查：

```text
1. KeyType 合法：
   MASTER / AES / RSA

2. KeyIndex 合法：
   MASTER = 0
   AES = 0 ~ 19
   RSA = 0 ~ 1

3. KeyLength 合法：
   MASTER = 256
   AES = 128 / 256
   RSA = 2048 / 3072 / 4096

4. Counter 合法：
   Counter <= 0x0FFFFFFF
   Counter 从 0 开始
   如可读取旧 counter，更新时建议检查 new_counter > old_counter

5. IV 长度：
   iv_word_len = 4
   有效 IV = 前 3 word，即 96 bit

6. AAD 长度：
   aad_word_len = 4
   AAD 固定 128 bit

7. MAC 长度：
   mac_word_len = 4
   mac_bit_len = 128

8. CipherText 长度：
   不为 0
   按 4 byte 对齐

9. RSA 输入：
   n 和 d 长度一致
   n 不能包含 OpenSSL 前导 00
```

---

## 24. 底层 SetKey / KMU Stub

如果当前没有真实 SDK，先生成 Stub：

```c
int ZhxKmu_SetKey(const ZhxKeyUpdateImage *image)
{
    /*
     * TODO:
     * Replace with real KMU / SetKey API.
     */
    return 0;
}
```

真实适配时需要完成：

```text
1. 配置 KMU_ZHX_KEY_IV_ADDR
2. 配置 KMU_ZHX_KEY_AAD_ADDR
3. 配置 KMU_ZHX_KEY_LENX_ADDR
4. 配置 KMU_ZHX_NEW_KEY_ADDR
5. 配置 KMU_ZHX_KEY_MAC_ADDR
6. 配置 KMU_ZHX_KEY_MAC_LEN
7. 配置 KMU_ZHX_CTRL[KEY_TYPE]
8. 配置 KMU_ZHX_CTRL[KEY_ID]
9. 配置 KMU_GLB_CTRL[OP_MODE] = ZHX key update
10. 写 KMU_START[START] 启动
11. 等待完成
12. 检查 KMU_ERROR_STATUS / MAC_CHECK_STATUS
```

---


```

含义：

```text
zhx_key_types.h        类型、枚举、宏定义
zhx_key_pack.h/.c      FID、Header、Payload、Plaintext、AAD、LENX 拼装
zhx_key_inject.h/.c    调用 SetKey / KMU 完成注入
zhx_key_image_xxx.h    生成好的 IV/AAD/LENX/Cipher/MAC 数据
```

---

## 26. 代码生成要求

请根据本文档生成 C 语言代码，要求：

```text
1. 嵌入式 C 风格
2. 不使用 malloc
3. 不使用动态内存
4. 所有输入参数必须检查
5. WP/KV/KU/VO 使用 bool 类型
6. KT/KL 由程序自动生成
7. FID 拼装封装成函数
8. Header 拼装封装成函数
9. AAD / LENX 拼装封装成函数
10. 字节序转换封装成函数
11. 底层 KMU / SetKey API 使用 Stub 占位
12. 提供 AES128、AES256、RSA2048 示例
13. 注释清楚说明每个字段含义
```

---


```

---

## 28. 最终代码应支持

```text
1. 首次主密钥注入
2. 主密钥更新
3. AES128 注入
4. AES256 注入
5. RSA2048 注入
6. RSA3072 注入
7. RSA4096 注入
8. bool 参数配置 WP/KV/KU/VO
9. 自动生成 KT/KL/FID
10. 自动生成 ZHX_KEY Header
11. 自动生成 AAD = Key ID
12. 自动生成 LENX = LEN[A] || LEN[C]
13. AES-256-GCM 生成 CipherText + Tag
14. SetKey / KMU API 注入
```

这版已经把 **Counter 从 0 开始** 和 **WP/KV/KU/VO 用 bool 让使用者选择** 改进去了。
