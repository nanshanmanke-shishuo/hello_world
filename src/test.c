/**************************************************************************************************/
/**
 * @file      : test.c
 * @brief     : KMU Master Key 注入测试
 **************************************************************************************************/

#include "test.h"
#include "crypto.h"
#include "zhx_key_inject.h"
#include "Kmu_Drv.h"
#include "Aes_Drv.h"
#include "security_config.h"

/**
 * @brief  AES-128 CBC 加解密测试
 *         使用 Crypto_AesEncrypt / Crypto_AesDecrypt（外部密钥）
 *         加密 → 解密 → 对比明文是否一致
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 加解密一致
 * @retval COMMON_ERR:  不一致或操作失败
 */
Common_ResultStatusType Test_Aes128Cbc(void)
{
    Common_ResultStatusType ret;
    uint32 i;

    /* IV: 16 字节全 0x11 */
    static const uint8 iv[16]  = {
       0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
       0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };

    /* 明文: 32 字节（2 个 AES 块） */
    static const uint8 plaintext[32]  = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
        0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU,
        0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
        0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU
    };

    /* 密文输出缓冲区 */
    static uint8 ciphertext[32] ;

    /* 解密输出缓冲区 */
    static uint8 decrypted[32] ;

    /* 加密 */
    ret = Crypto_AesEncrypt(CRYPTO_MODE_CBC, CRYPTO_KEY_AES128, 0U,
                         iv, plaintext, 32U, ciphertext);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 解密 */
    ret = Crypto_AesDecrypt(CRYPTO_MODE_CBC, CRYPTO_KEY_AES128, 0U,
                         iv, ciphertext, 32U, decrypted);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 对比解密结果 == 原始明文 */
    for (i = 0U; i < 32U; i++)
    {
        if (decrypted[i] != plaintext[i])
        {
            return COMMON_ERR;  /* 不一致 */
        }
    }

    return COMMON_SUCC;  /* 加解密一致 ✅ */
}

/**
 * @brief  AES-128 GCM 认证加解密回环测试
 *         加密 → 解密 → 对比明文 + Tag 验证
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 加解密一致，Tag 验证通过
 * @retval COMMON_ERR:  不一致或操作失败
 */
Common_ResultStatusType Test_Aes128Gcm(void)
{
    Common_ResultStatusType ret;
    uint32 i;

    /* IV: 12 字节全 0 (GCM Nonce) */
    static const uint8 iv[12] = {
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U
    };

    /* 明文: 32 字节 */
    static const uint8 plaintext[32] = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
        0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU,
        0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
        0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU
    };

    /* AAD: 8 字节 */
    static const uint8 aad[8] = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U
    };

    /* 输出缓冲区 */
    static uint8 ciphertext[32];
    static uint8 tag[16];
    static uint8 decrypted[32];

    /* 认证加密 */
    ret = Crypto_AuthEncrypt(CRYPTO_MODE_GCM, CRYPTO_KEY_AES128, 0U,
                             iv, 12U, plaintext, 32U,
                             ciphertext, aad, 8U, tag, 16U);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 认证解密 */
    ret = Crypto_AuthDecrypt(CRYPTO_MODE_GCM, CRYPTO_KEY_AES128, 0U,
                             iv, 12U, ciphertext, 32U,
                             decrypted, aad, 8U, tag, 16U);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 对比解密结果 == 原始明文 */
    for (i = 0U; i < 32U; i++)
    {
        if (decrypted[i] != plaintext[i])
        {
            return COMMON_ERR;
        }
    }

    return COMMON_SUCC;
}

/**
 * @brief  AES-128 CMAC 生成与验证测试
 *         生成 MAC → 验证同一 MAC → 应成功
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: MAC 生成和验证均通过
 * @retval COMMON_ERR:  操作失败
 */
Common_ResultStatusType Test_Aes128Cmac(void)
{
    Common_ResultStatusType ret;

    /* 测试数据: 32 字节 */
    static const uint8 data[32] = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
        0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU,
        0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
        0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU
    };

    static uint8 mac[16];

    /* 生成 CMAC */
    ret = Crypto_GenerateMac(CRYPTO_KEY_AES128, 0U, data, 32U, mac, 16U);
     uint32 genErr = Kmu_GetErrStatus(KMU_ALL_ERR);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }
    if (COMMON_SUCC != ret)
    {
        return ret;
    }
    
    /* 验证刚才生成的 MAC → 应返回 COMMON_SUCC */
    ret = Crypto_VerifyMac(CRYPTO_KEY_AES128, 0U, data, 32U, mac, 16U);

    return ret;
}

/**
 * @brief  SHA-256 分包 vs 一次性一致性测试
 *         40 + 60 两次 Update，与一次性 Total 结果对比
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 两种方式结果一致
 * @retval COMMON_ERR:  不一致或操作失败
 */
Common_ResultStatusType Test_Sha256(void)
{
    Common_ResultStatusType ret;
    uint32 i;

    /* 测试数据: 100 字节（非 64 倍数，可测不完整块处理） */
    static const uint8 testData[100] = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
        0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU,
        0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
        0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU,
        0x20U, 0x21U, 0x22U, 0x23U, 0x24U, 0x25U, 0x26U, 0x27U,
        0x28U, 0x29U, 0x2AU, 0x2BU, 0x2CU, 0x2DU, 0x2EU, 0x2FU,
        0x30U, 0x31U, 0x32U, 0x33U, 0x34U, 0x35U, 0x36U, 0x37U,
        0x38U, 0x39U, 0x3AU, 0x3BU, 0x3CU, 0x3DU, 0x3EU, 0x3FU,
        0x40U, 0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x46U, 0x47U,
        0x48U, 0x49U, 0x4AU, 0x4BU, 0x4CU, 0x4DU, 0x4EU, 0x4FU,
        0x50U, 0x51U, 0x52U, 0x53U, 0x54U, 0x55U, 0x56U, 0x57U,
        0x58U, 0x59U, 0x5AU, 0x5BU, 0x5CU, 0x5DU, 0x5EU, 0x5FU,
        0x60U, 0x61U, 0x62U, 0x63U
    };

    static uint8 hashChunk[CRYPTO_SHA256_HASH_SIZE];
    static uint8 hashTotal[CRYPTO_SHA256_HASH_SIZE];

    /* 分包计算: 40 + 60 两次 Update */
    Crypto_HashStart();
    ret = Crypto_HashUpdate(testData, 40U);
    if (COMMON_SUCC != ret) return ret;
    ret = Crypto_HashUpdate(&testData[40], 60U);
    if (COMMON_SUCC != ret) return ret;
    ret = Crypto_HashFinish(hashChunk);
    if (COMMON_SUCC != ret) return ret;

    /* 一次性计算 */
    ret = Crypto_Sha256_Total(testData, testData + 100U, hashTotal);
    if (COMMON_SUCC != ret) return ret;

    /* 对比两个结果 */
    for (i = 0U; i < CRYPTO_SHA256_HASH_SIZE; i++)
    {
        if (hashChunk[i] != hashTotal[i])
        {
            return COMMON_ERR;
        }
    }

    return COMMON_SUCC;
}

/**
 * @brief  KMU Master Key 注入
 *         使用提供的 GCM 密文/Tag，IV=0x11×12，AAD 为空
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 主密钥注入成功
 * @retval COMMON_ERR:  注入失败
 */
Common_ResultStatusType Test_KmuMasterKey(void)
{
    Common_ResultStatusType ret;

    /* IV: 12 字节全 0x11 + 4 字节 padding（KMU 硬件读取 16 字节） */
    static const uint8 iv[16] = {
        0x11U, 0x11U, 0x11U, 0x11U, 0x11U, 0x11U, 0x11U, 0x11U,
        0x11U, 0x11U, 0x11U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U
    };

    /* 密文: 48 字节 (32B key + 16B header) */
    static const uint8 cipherKey[48] = {
        0x14U, 0x19U, 0x0FU, 0x84U, 0x11U, 0xBEU, 0x89U, 0x9CU,
        0x45U, 0x98U, 0x17U, 0x56U, 0xCCU, 0x92U, 0xF4U, 0xDEU,
        0x0AU, 0xD1U, 0xEBU, 0x98U, 0x57U, 0x17U, 0x2EU, 0xD0U,
        0x3FU, 0xF0U, 0x69U, 0x62U, 0x17U, 0xEDU, 0x1BU, 0x4FU,
        0xF3U, 0xA1U, 0xFCU, 0x97U, 0xE8U, 0xF1U, 0x45U, 0x48U,
        0xC2U, 0x6DU, 0xFDU, 0x79U, 0xEBU, 0xA4U, 0x01U, 0x0EU
    };

    /* Tag: 16 字节 */
    static const uint8 tag[16] = {
        0x22U, 0xE0U, 0x2BU, 0x49U, 0xC1U, 0xF1U, 0x7BU, 0xB4U,
        0x0EU, 0x71U, 0x75U, 0x2FU, 0x63U, 0xC2U, 0xF6U, 0x95U
    };

    Kmu_AddrInfoType addrInfo;
    addrInfo.NewKeyAddr = (uint32)cipherKey;
    addrInfo.IvAddr     = (uint32)iv;
    addrInfo.TagAddr    = (uint32)tag;

    /* 恢复 ZHX 扇区（清除旧密钥计数器限制） */
    ret = Kmu_RecoverSector(KMU_NORMAL_CMD);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 注入主密钥 */
    ret = Kmu_SetZhxKey(0U, addrInfo, KMU_ZHX_MASTER, 48U);
      uint32 genErr = Kmu_GetErrStatus(KMU_ALL_ERR);
    return ret;
}

/**
 * @brief  验证 KMU 存储的密钥是否可用
 *         使用内部密钥 (KeyId=0) 做 CBC 加解密回环
 *
 * @return Common_ResultStatusType
 */
Common_ResultStatusType Test_VerifyStoredKeys(void)
{
    Common_ResultStatusType ret;
    uint32 i;

    static const uint8 iv[16] = {
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };

    static const uint8 plaintext[32] = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
        0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU,
        0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
        0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU
    };

    static uint8 ciphertext[32];
    static uint8 decrypted[32];

    /* KMU 配置 — 使用内部密钥 */
    Kmu_KeyInfoType kmuConfig;
    kmuConfig.KeyUsageType   = KMU_INTERNAL_KEY;
    kmuConfig.CmdType        = KMU_NORMAL_CMD;
    kmuConfig.KeyPtr         = NULL_PTR;
    kmuConfig.KeyLen         = 0U;
    kmuConfig.OpMode         = KMU_ZHX_ENCRYPT;
    kmuConfig.KeyType        = KMU_ZHX_AES;
    kmuConfig.KeyBank        = 0U;
    kmuConfig.XtsDataKeyBank = 0U;
    kmuConfig.KeyId          = 0U;
    kmuConfig.XtsDataKeyId   = 0U;

    /* AES 配置 */
    Aes_ConfigType aesConfig;
    aesConfig.Algo           = AES_ALG_AES_128;
    aesConfig.Opt            = AES_ENCRYPTION;
    aesConfig.CipherMode     = AES_MODE_CBC;
    aesConfig.InEndianMode   = AES_ENDIAN_BIG;
    aesConfig.OutEndianMode  = AES_ENDIAN_BIG;
    aesConfig.IvLen          = 16U;
    aesConfig.Iv             = (uint8 *)iv;

    /* 加密 */
    Aes_CryptDataType cryptData;
    cryptData.InText  = plaintext;
    cryptData.TextLen = 32U;
    cryptData.OutText = ciphertext;
    cryptData.Aad     = NULL_PTR;
    cryptData.AadLen  = 0U;
    cryptData.Tag     = NULL_PTR;
    cryptData.TagLen  = 0U;

    ret = Aes_Crypt(&kmuConfig, &aesConfig, &cryptData);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 解密 */
    aesConfig.Opt = AES_DECRYPTION;

    cryptData.InText  = ciphertext;
    cryptData.TextLen = 32U;
    cryptData.OutText = decrypted;

    ret = Aes_Crypt(&kmuConfig, &aesConfig, &cryptData);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 对比 */
    for (i = 0U; i < 32U; i++)
    {
        if (decrypted[i] != plaintext[i])
        {
            return COMMON_ERR;
        }
    }

    return COMMON_SUCC;
}

/**
 * @brief  注入 AES 密钥到 KeyId=5
 *         使用已存在的主密钥解密注入
 *
 * @return Common_ResultStatusType
 */
Common_ResultStatusType Test_InjectAesKey(void)
{
    Common_ResultStatusType ret;
    ZhxKey_ErrorInfoType kmuErr;

    /* Ciphertext: 48 字节 = 12 x uint32（MSB-LSB） */
    static const uint32 ciphertext[12] = {
        0x16D75A16U, 0x16F46D0DU, 0x9432D491U, 0xABC2E280U,
        0xA9C52BD3U, 0x024B6BC7U, 0xFCA57B50U, 0x28E85A30U,
        0x5DA7F940U, 0xC612D8EDU, 0x0A3DBCA9U, 0xAADC05CCU
    };

    /* Tag: 16 字节 = 4 x uint32（MSB-LSB） */
    static const uint32 tag[4] = {
        0xE6C15B8EU, 0x2EE53076U, 0x52E564ECU, 0xD35F72EEU
    };

    /* IV: 16 字节 = 4 x uint32（MSB-LSB，12 个 0x11 + 4 字节补 0） */
    static const uint32 iv[4] = {
        0x11111111U, 0x11111111U, 0x11111111U, 0x00000000U
    };

    ret = ZhxKey_Inject(8U, KMU_ZHX_AES, ciphertext, iv, tag, 48U);

    /* 调试：读取 KMU 错误码，用断点观察 kmuErr 各字段 */
    kmuErr = ZhxKey_GetKmuError();
    (void)kmuErr;

    return ret;
}

/**
 * @brief  注入 AES 密钥到 KeyId=8（uint32 数组直接调用 Kmu_SetZhxKey）
 *
 * @return Common_ResultStatusType
 */
Common_ResultStatusType Test_InjectAesKey_Direct(void)
{
    Common_ResultStatusType ret;
    uint32 kmuErr;

    /* Ciphertext: 48 字节，12 个 uint32（MSB-LSB 大端） */
    static const uint32 ciphertext[12] = {
        0x16D75A16U, 0x16F46D0DU, 0x9432D491U, 0xABC2E280U,
        0xA9C52BD3U, 0x024B6BC7U, 0xFCA57B50U, 0x28E85A30U,
        0x5DA7F940U, 0xC612D8EDU, 0x0A3DBCA9U, 0xAADC05CCU
    };

    /* Tag: 16 字节，4 个 uint32（MSB-LSB 大端） */
    static const uint32 tag[4] = {
        0xE6C15B8EU, 0x2EE53076U, 0x52E564ECU, 0xD35F72EEU
    };

    /* IV: 16 字节，4 个 uint32（MSB-LSB 大端，12 个 0x11 + 4 字节补 0） */
    static const uint32 iv[4] = {
        0x11111111U, 0x11111111U, 0x11111111U, 0x00000000U
    };

    Kmu_AddrInfoType addrInfo;
    addrInfo.NewKeyAddr = (uint32)ciphertext;
    addrInfo.IvAddr     = (uint32)iv;
    addrInfo.TagAddr    = (uint32)tag;

    ret = Kmu_SetZhxKey(8U, addrInfo, KMU_ZHX_AES, 48U);

    /* 调试：读取 KMU 错误码 */
    kmuErr = Kmu_GetErrStatus(KMU_ALL_ERR);
    (void)kmuErr;

    return ret;
}

/**
 * @brief  RSA-2048 签名+验签回环测试
 *         用 KMU 私钥签名，用内置公钥验签
 */
/**
 * @brief  安全模式 backdoor 解锁测试
 *         1. 观察当前是否处于安全模式
 *         2. 使用 backdoor 密钥短暂退出安全模式
 *         3. 再次观察状态
 *
 * @note   本测试假设 IFR 已预配置相同 backdoor 密钥，且芯片已处于安全模式。
 *         若芯片未进入安全模式，解锁操作无实际效果。
 */
void Test_SecureModeBackdoor(void)
{
    boolean isSecureBefore;
    boolean isSecureAfter;

    /* 预配置的 128-bit backdoor 密钥（示例值，须与 IFR 配置一致） */
    static const uint8 backdoorKey[16] = {
        0x11U, 0x22U, 0x33U, 0x44U,
        0x55U, 0x66U, 0x77U, 0x88U,
        0x99U, 0xAAU, 0xBBU, 0xCCU,
        0xDDU, 0xEEU, 0xFFU, 0x00U
    };

    /* 步骤1：观察解锁前状态 */
    isSecureBefore = ZhxKey_IsSecureMode();
    (void)isSecureBefore;   /* 打断点观察：TRUE=安全模式，FALSE=非安全模式 */

    /* 步骤2：执行 backdoor 解锁（短暂退出安全模式） */
    ZhxKey_ExitSecureModeTemporarily(backdoorKey);

    /* 步骤3：观察解锁后状态 */
    isSecureAfter = ZhxKey_IsSecureMode();
    (void)isSecureAfter;    /* 打断点观察：临时退出后应为 FALSE */
}

Common_ResultStatusType Test_RsaSignVerify(void)
{
    Common_ResultStatusType ret;
    uint32 sigLen;

    /* 公钥模数 n（256 字节，大端） */
    static const uint8 rsa_n[256] = {
        0xA4U, 0xE9U, 0x76U, 0xEFU, 0xD3U, 0x45U, 0x1AU, 0x8BU,
        0xF3U, 0xA2U, 0xAFU, 0x1CU, 0xFEU, 0xBDU, 0x72U, 0x85U,
        0xDFU, 0x9DU, 0x68U, 0x4FU, 0x04U, 0x62U, 0xC9U, 0xEFU,
        0xE6U, 0x5CU, 0xD6U, 0x39U, 0x9FU, 0xA3U, 0xB7U, 0xA3U,
        0x8BU, 0x1BU, 0xC5U, 0x3DU, 0xB9U, 0x58U, 0x15U, 0x1BU,
        0x67U, 0x61U, 0x54U, 0xBCU, 0x94U, 0x70U, 0x56U, 0x7AU,
        0x0DU, 0x8EU, 0x11U, 0x13U, 0xC9U, 0x0BU, 0xA4U, 0xD7U,
        0x4EU, 0x56U, 0x03U, 0x67U, 0x52U, 0x04U, 0x76U, 0x8FU,
        0xF7U, 0xECU, 0x9DU, 0x94U, 0xC5U, 0xC1U, 0xF2U, 0xD8U,
        0xA1U, 0x5FU, 0x64U, 0x54U, 0xACU, 0xDCU, 0x1FU, 0xF1U,
        0xD4U, 0x2DU, 0x91U, 0x96U, 0x5FU, 0xEDU, 0x8CU, 0x23U,
        0xCAU, 0xB7U, 0x9AU, 0xF3U, 0x7AU, 0x6CU, 0x86U, 0xAAU,
        0x5AU, 0xD1U, 0x66U, 0xBAU, 0x59U, 0x32U, 0x5BU, 0x8FU,
        0x16U, 0xFAU, 0x8CU, 0xA6U, 0x5EU, 0x11U, 0x0DU, 0x00U,
        0x4EU, 0xD2U, 0x7CU, 0x16U, 0x9AU, 0x77U, 0x24U, 0xA1U,
        0x0CU, 0x3DU, 0xBBU, 0x37U, 0x57U, 0xB6U, 0x09U, 0x94U,
        0x17U, 0xF5U, 0x30U, 0x82U, 0xCDU, 0x98U, 0x92U, 0x8AU,
        0x54U, 0x31U, 0x12U, 0x11U, 0xE0U, 0x5BU, 0x53U, 0xBEU,
        0x9EU, 0xD4U, 0x44U, 0x56U, 0x2DU, 0x9BU, 0x97U, 0xA2U,
        0xD4U, 0xCDU, 0x70U, 0x90U, 0x37U, 0x2AU, 0xCFU, 0x50U,
        0xA4U, 0x96U, 0x51U, 0x21U, 0x6CU, 0x44U, 0x9DU, 0x75U,
        0x46U, 0x5EU, 0xC1U, 0x2FU, 0x7CU, 0x57U, 0xDFU, 0xEAU,
        0xF0U, 0x5CU, 0x74U, 0xD8U, 0x34U, 0xADU, 0x7DU, 0xF0U,
        0xD7U, 0x1BU, 0xEDU, 0xD6U, 0xF3U, 0x07U, 0x32U, 0x06U,
        0x00U, 0x30U, 0x4BU, 0xA4U, 0x15U, 0xC5U, 0xD5U, 0x57U,
        0x8FU, 0x49U, 0x4DU, 0x2CU, 0x7CU, 0x33U, 0xC4U, 0xC9U,
        0x85U, 0xF1U, 0xADU, 0xA7U, 0x3CU, 0x49U, 0xF1U, 0x88U,
        0x1AU, 0xF4U, 0x98U, 0x86U, 0xBFU, 0xD8U, 0x83U, 0xABU,
        0x21U, 0x0BU, 0xAAU, 0xEDU, 0xE5U, 0x5FU, 0x77U, 0x93U,
        0x49U, 0xBEU, 0x85U, 0x4DU, 0x3CU, 0x5FU, 0xB4U, 0x9BU,
        0x78U, 0xC4U, 0x3EU, 0x67U, 0x3DU, 0xBBU, 0xF8U, 0xBDU,
        0x88U, 0x1AU, 0x2DU, 0x49U, 0x2BU, 0xB8U, 0x38U, 0xFDU
    };

    /* 公钥指数 e = 0x00010001（4 字节，大端） */
    static const uint8 rsa_e[4] = { 0x00U, 0x01U, 0x00U, 0x01U };

    /* 测试数据 */
    static const uint8 testData[32] = {
        0x00U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
        0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU,
        0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U,
        0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU
    };

    static uint8 hash[32];
    static uint8 sig[CRYPTO_RSA2048_SIG_SIZE];

    /* ① SHA-256 */
    Crypto_HashStart();
    Crypto_HashUpdate(testData, 32U);
    Crypto_HashFinish(hash);

    /* ② RSA 签名（KMU KeyId=0） */
    sigLen = sizeof(sig);
    ret = Crypto_RsaSign(0U, hash, 32U, sig, &sigLen);
    uint32 genErr = Kmu_GetErrStatus(KMU_ALL_ERR);
    if (COMMON_SUCC != ret) return ret;

    /* ③ RSA 验签 */
    ret = Crypto_RsaVerify(rsa_n, 256U, rsa_e, 4U, hash, 32U, sig, sigLen);
     genErr = Kmu_GetErrStatus(KMU_ALL_ERR);

    return ret;
}

/**
 * @brief  TRNG 随机数生成测试
 *         生成两组 16 字节随机数，验证：
 *         1) 函数返回成功
 *         2) 数据不全为 0
 *         3) 两次结果不相同
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 测试通过
 * @retval COMMON_ERR:  测试失败
 */
Common_ResultStatusType Test_RandomGenerate(void)
{
    Common_ResultStatusType ret;
    uint32 i;
    uint8 allZero;
    uint8 allSame;

    static uint8 buf1[16];
    static uint8 buf2[16];

    /* 生成第一组随机数 */
    ret = Crypto_RandomGenerate(buf1, 16U);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 生成第二组随机数 */
    ret = Crypto_RandomGenerate(buf2, 16U);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 检查 buf1 不全为 0 */
    allZero = TRUE;
    for (i = 0U; i < 16U; i++)
    {
        if (buf1[i] != 0U)
        {
            allZero = FALSE;
            break;
        }
    }
    if (allZero)
    {
        return COMMON_ERR;  /* 随机数全 0，异常 */
    }

    /* 检查 buf2 不全为 0 */
    allZero = TRUE;
    for (i = 0U; i < 16U; i++)
    {
        if (buf2[i] != 0U)
        {
            allZero = FALSE;
            break;
        }
    }
    if (allZero)
    {
        return COMMON_ERR;
    }

    /* 检查两次结果不相同 */
    allSame = TRUE;
    for (i = 0U; i < 16U; i++)
    {
        if (buf1[i] != buf2[i])
        {
            allSame = FALSE;
            break;
        }
    }
    if (allSame)
    {
        return COMMON_ERR;  /* 两次随机数完全相同，异常 */
    }

    return COMMON_SUCC;
}

/**
 * @brief  检查 ZHX AES KeyId=0 是否已经注入密钥
 *         使用 Kmu_LoadKey 尝试加载该密钥用于 AES 加密操作。
 *         - 若密钥已注入且有效，Kmu_LoadKey 返回 COMMON_SUCC。
 *         - 若密钥为空或无效，Kmu_LoadKey 返回 COMMON_ERR。
 *
 * @return boolean
 * @retval TRUE:  KeyId=0 已注入 AES 密钥
 * @retval FALSE: KeyId=0 未注入 AES 密钥或密钥无效
 */
boolean Test_IsAesKey0Present(void)
{
    Common_ResultStatusType ret;

    ret = Kmu_LoadKey(0U, 0U, KMU_ZHX_ENCRYPT, KMU_ZHX_AES, KMU_NORMAL_CMD);
    if (COMMON_SUCC == ret)
    {
        return TRUE;
    }

    return FALSE;
}

/**
 * @brief  注入 AES-128 密钥到 ZHX KeyId=1
 *         使用 ZhxKey_Inject API，以 Master Key 做 AuthKey 解密注入。
 *         注入后通过 ZhxKey_GetKmuError 查询详细错误状态。
 *
 * @return Common_ResultStatusType
 * @retval COMMON_SUCC: 注入成功
 * @retval COMMON_ERR:  注入失败
 */
Common_ResultStatusType Test_InjectAesKeyId1(void)
{
    Common_ResultStatusType ret;

    /* Ciphertext: 32 bytes = 8 x uint32 (MSB-LSB) */
    static const uint32 cipherKey[8] = {
        0x16D75A16U, 0x16F46D0DU, 0x9432D491U, 0xABC2E280U,
        0xA9C52BD3U, 0x024B6BC7U, 0xFCA57B50U, 0x28E85A30U
    };

    /* Tag: 16 bytes = 4 x uint32 (MSB-LSB) */
    static const uint32 tag[4] = {
        0x1922D221U, 0x284902BCU, 0x75BF6F7FU, 0x1D3FFB2AU
    };

    /* IV: 12 bytes = 3 x uint32 (MSB-LSB) + 1 x uint32 padding */
    static const uint32 iv[4] = {
        0x11111111U, 0x11111111U, 0x11111111U, 0x00000000U
    };

    /* 注入到 KeyId=1 */
    ret = ZhxKey_Inject(1U, KMU_ZHX_AES, cipherKey, iv, tag, 32U);
     ZhxKey_ErrorInfoType kmuErr = ZhxKey_GetKmuError();
    return ret;
}

/**
 * @brief  查询当前 MCU 是否处于安全模式
 *
 * @return boolean
 * @retval TRUE:   处于安全模式
 * @retval FALSE:  未处于安全模式
 */
boolean Test_IsSecurityMode(void)
{
    return Is_SecurityModeEnabled();
}

