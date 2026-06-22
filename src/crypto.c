/**************************************************************************************************/
/**
 * @file      : crypto.c
 * @brief     : AES 对称加解密封装层实现，基于智芯 ZHX 内部密钥。
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : 密钥需提前烧录至 KMU 的 ZHX AES key slot。
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "crypto.h"
#include "Aes_Drv.h"
#include "Kmu_Drv.h"
#include "Hmac_Drv.h"
#include "Pkcs1.h"
#include "Trng_Drv.h"

/** @addtogroup Crypto
 *  @{
 */

/** @defgroup Crypto_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief  将对外枚举转换为底层 AES 驱动枚举
 */
static Aes_AlgorithmType Crypto_MapKeyStrength(const Crypto_KeyStrength Key)
{
    Aes_AlgorithmType algo;

    switch (Key)
    {
        case CRYPTO_KEY_AES128:
            algo = AES_ALG_AES_128;
            break;
        case CRYPTO_KEY_AES256:
        default:
            algo = AES_ALG_AES_256;
            break;
    }

    return algo;
}

/**
 * @brief  将对外模式枚举转换为底层 AES 模式枚举
 */
static Aes_CipherModeType Crypto_MapCipherMode(const Crypto_CipherMode Mode)
{
    Aes_CipherModeType cipherMode;

    switch (Mode)
    {
        case CRYPTO_MODE_ECB:
            cipherMode = AES_MODE_ECB;
            break;
        case CRYPTO_MODE_CBC:
            cipherMode = AES_MODE_CBC;
            break;
        case CRYPTO_MODE_OFB:
            cipherMode = AES_MODE_OFB;
            break;
        case CRYPTO_MODE_CTR:
            cipherMode = AES_MODE_CTR;
            break;
        case CRYPTO_MODE_CFB:
            cipherMode = AES_MODE_CFB;
            break;
        case CRYPTO_MODE_GCM:
            cipherMode = AES_MODE_GCM;
            break;
        case CRYPTO_MODE_CCM:
            cipherMode = AES_MODE_CCM;
            break;
        case CRYPTO_MODE_CMAC:
            cipherMode = AES_MODE_CMAC;
            break;
    }

    return cipherMode;
}

/**
 * @brief  构建 ZHX 内部密钥的 KMU 配置
 */
static void Crypto_BuildKmuConfig(Kmu_KeyInfoType *const KmuConfig,
                                  const uint8 KeyId, const Kmu_OperationType OpMode)
{
    if (NULL_PTR != KmuConfig)
    {
        KmuConfig->KeyUsageType   = KMU_INTERNAL_KEY;
        KmuConfig->CmdType        = KMU_NORMAL_CMD;
        KmuConfig->KeyPtr         = NULL_PTR;
        KmuConfig->KeyLen         = 0U;
        KmuConfig->OpMode         = OpMode;
        KmuConfig->KeyType        = KMU_ZHX_AES;
        KmuConfig->KeyBank        = 0U;
        KmuConfig->XtsDataKeyBank = 0U;
        KmuConfig->KeyId          = KeyId;
        KmuConfig->XtsDataKeyId   = 0U;
    }
}

/**
 * @brief  构建 AES 工作配置（基础模式）

 */
static void Crypto_BuildAesConfig(Aes_ConfigType *const Config, const Crypto_CipherMode Mode,
                                  const Crypto_KeyStrength Key, const Aes_OperationType Opt,
                                  const uint8 *Iv, const uint32 IvLen)
{
    if (NULL_PTR != Config)
    {
        Config->Algo          = Crypto_MapKeyStrength(Key);
        Config->Opt           = Opt;
        Config->CipherMode    = Crypto_MapCipherMode(Mode);
        Config->InEndianMode  = AES_ENDIAN_BIG;
        Config->OutEndianMode = AES_ENDIAN_BIG;
        Config->IvLen         = IvLen;
        Config->Iv            = (uint8 *)Iv;
    }
}


/**
 * @brief  参数有效性校验
 */
static Common_ResultStatusType Crypto_CheckParams(const void *InBuf, const void *OutBuf,
                                                   const uint32 Len)
{
    Common_ResultStatusType ret = COMMON_SUCC;

    if ((NULL_PTR == InBuf) || (NULL_PTR == OutBuf) || (0U == Len))
    {
        ret = COMMON_ERR;
    }

    return ret;
}

/** @} end of group Crypto_Private_FunctionDefinition */

/** @defgroup Crypto_Public_FunctionDefinition
 *  @{
 */

Common_ResultStatusType Crypto_AesEncrypt(const Crypto_CipherMode Mode, const Crypto_KeyStrength Key,
                                       const uint8 KeyId, const uint8 *Iv,
                                       const uint8 *Plaintext, const uint32 Len,
                                       uint8 *Ciphertext)
{
    Common_ResultStatusType ret;
    Kmu_KeyInfoType         kmuConfig;
    Aes_ConfigType          aesConfig;
    Aes_CryptDataType       cryptData;

    /* 参数校验 */
    ret = Crypto_CheckParams(Plaintext, Ciphertext, Len);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 模式检查：GCM/CCM/CMAC 应使用专用接口 */
    if ((CRYPTO_MODE_GCM == Mode) || (CRYPTO_MODE_CCM == Mode) || (CRYPTO_MODE_CMAC == Mode))
    {
        return COMMON_ERR;
    }

    /* 构建配置 */
    Crypto_BuildKmuConfig(&kmuConfig, KeyId, KMU_ZHX_ENCRYPT);
    Crypto_BuildAesConfig(&aesConfig, Mode, Key, AES_ENCRYPTION, Iv, AES_BLOCKSIZE_IN_BYTES);

    cryptData.InText  = Plaintext;
    cryptData.TextLen = Len;
    cryptData.OutText = Ciphertext;
    cryptData.Aad     = NULL_PTR;
    cryptData.AadLen  = 0U;
    cryptData.Tag     = NULL_PTR;
    cryptData.TagLen  = 0U;

    ret = Aes_Crypt(&kmuConfig, &aesConfig, &cryptData);

    return ret;
}

Common_ResultStatusType Crypto_AesDecrypt(const Crypto_CipherMode Mode, const Crypto_KeyStrength Key,
                                       const uint8 KeyId, const uint8 *Iv,
                                       const uint8 *Ciphertext, const uint32 Len,
                                       uint8 *Plaintext)
{
    Common_ResultStatusType ret;
    Kmu_KeyInfoType         kmuConfig;
    Aes_ConfigType          aesConfig;
    Aes_CryptDataType       cryptData;

    /* 参数校验 */
    ret = Crypto_CheckParams(Ciphertext, Plaintext, Len);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 模式检查 */
    if ((CRYPTO_MODE_GCM == Mode) || (CRYPTO_MODE_CCM == Mode) || (CRYPTO_MODE_CMAC == Mode))
    {
        return COMMON_ERR;
    }

    /* 构建配置 */
    Crypto_BuildKmuConfig(&kmuConfig, KeyId, KMU_ZHX_ENCRYPT);
    Crypto_BuildAesConfig(&aesConfig, Mode, Key, AES_DECRYPTION, Iv, AES_BLOCKSIZE_IN_BYTES);

    cryptData.InText  = Ciphertext;
    cryptData.TextLen = Len;
    cryptData.OutText = Plaintext;
    cryptData.Aad     = NULL_PTR;
    cryptData.AadLen  = 0U;
    cryptData.Tag     = NULL_PTR;
    cryptData.TagLen  = 0U;

    ret = Aes_Crypt(&kmuConfig, &aesConfig, &cryptData);

    return ret;
}

Common_ResultStatusType Crypto_AuthEncrypt(const Crypto_CipherMode Mode, const Crypto_KeyStrength Key,
                                           const uint8 KeyId, const uint8 *Iv,
                                           const uint32 IvLen, const uint8 *Plaintext,
                                           const uint32 Len, uint8 *Ciphertext, const uint8 *Aad,
                                           const uint32 AadLen, uint8 *Tag, const uint8 TagLen)
{
    Common_ResultStatusType ret;
    Kmu_KeyInfoType         kmuConfig;
    Aes_ConfigType          aesConfig;
    Aes_CryptDataType       cryptData;

    /* 参数校验 */
    ret = Crypto_CheckParams(Plaintext, Ciphertext, Len);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    if ((NULL_PTR == Iv) || (NULL_PTR == Tag) || (0U == TagLen))
    {
        return COMMON_ERR;
    }

    /* 仅支持 GCM / CCM */
    if ((CRYPTO_MODE_GCM != Mode) && (CRYPTO_MODE_CCM != Mode))
    {
        return COMMON_ERR;
    }

    /* 构建配置 */
    Crypto_BuildKmuConfig(&kmuConfig, KeyId, KMU_ZHX_ENCRYPT);
    Crypto_BuildAesConfig(&aesConfig, Mode, Key, AES_ENCRYPTION, Iv, IvLen);

    cryptData.InText  = Plaintext;
    cryptData.TextLen = Len;
    cryptData.OutText = Ciphertext;
    cryptData.Aad     = Aad;
    cryptData.AadLen  = AadLen;
    cryptData.Tag     = Tag;
    cryptData.TagLen  = TagLen;

    ret = Aes_CryptWithAuth(&kmuConfig, &aesConfig, &cryptData);

    return ret;
}

Common_ResultStatusType Crypto_AuthDecrypt(const Crypto_CipherMode Mode, const Crypto_KeyStrength Key,
                                           const uint8 KeyId, const uint8 *Iv,
                                           const uint32 IvLen, const uint8 *Ciphertext,
                                           const uint32 Len, uint8 *Plaintext, const uint8 *Aad,
                                           const uint32 AadLen, const uint8 *Tag,
                                           const uint8 TagLen)
{
    Common_ResultStatusType ret;
    Kmu_KeyInfoType         kmuConfig;
    Aes_ConfigType          aesConfig;
    Aes_CryptDataType       cryptData;

    /* 参数校验 */
    ret = Crypto_CheckParams(Ciphertext, Plaintext, Len);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    if ((NULL_PTR == Iv) || (NULL_PTR == Tag) || (0U == TagLen))
    {
        return COMMON_ERR;
    }

    /* 仅支持 GCM / CCM */
    if ((CRYPTO_MODE_GCM != Mode) && (CRYPTO_MODE_CCM != Mode))
    {
        return COMMON_ERR;
    }

    /* 构建配置 */
    Crypto_BuildKmuConfig(&kmuConfig, KeyId, KMU_ZHX_ENCRYPT);
    Crypto_BuildAesConfig(&aesConfig, Mode, Key, AES_DECRYPTION, Iv, IvLen);

    cryptData.InText  = Ciphertext;
    cryptData.TextLen = Len;
    cryptData.OutText = Plaintext;
    cryptData.Aad     = Aad;
    cryptData.AadLen  = AadLen;
    cryptData.Tag     = (uint8 *)Tag;  /* Tag 在解密时是输入，但底层定义为 uint8* */
    cryptData.TagLen  = TagLen;

    ret = Aes_CryptWithAuth(&kmuConfig, &aesConfig, &cryptData);

    return ret;
}

Common_ResultStatusType Crypto_GenerateMac(const Crypto_KeyStrength Key,
                                           const uint8 KeyId, const uint8 *Data, const uint32 Len,
                                           uint8 *Mac, const uint8 MacLen)
{
    Common_ResultStatusType ret;
    Kmu_KeyInfoType         kmuConfig;
    Aes_ConfigType          aesConfig;
    Aes_CryptDataType       cryptData;

    /* 参数校验 */
    if ((NULL_PTR == Data) || (NULL_PTR == Mac) || (0U == Len) || (0U == MacLen) ||
        (MacLen > AES_BLOCKSIZE_IN_BYTES))
    {
        return COMMON_ERR;
    }

    /* 构建配置 — CMAC 生成用 KMU_ZHX_CMAC_GEN */
    Crypto_BuildKmuConfig(&kmuConfig, KeyId, KMU_ZHX_CMAC_GEN);
    Crypto_BuildAesConfig(&aesConfig, CRYPTO_MODE_CMAC, Key, AES_ENCRYPTION, NULL_PTR, 0U);

    cryptData.InText  = Data;
    cryptData.TextLen = Len;
    cryptData.OutText = NULL_PTR;
    cryptData.Aad     = NULL_PTR;
    cryptData.AadLen  = 0U;
    cryptData.Tag     = Mac;
    cryptData.TagLen  = MacLen;

    ret = Aes_GenerateMac(&kmuConfig, &aesConfig, &cryptData);

    return ret;
}

Common_ResultStatusType Crypto_VerifyMac(const Crypto_KeyStrength Key,
                                         const uint8 KeyId, const uint8 *Data, const uint32 Len,
                                         const uint8 *ExpectedMac, const uint8 MacLen)
{
    Common_ResultStatusType ret;
    Kmu_KeyInfoType         kmuConfig;
    Aes_ConfigType          aesConfig;
    Aes_CryptDataType       cryptData;
    uint32                  macBuf[AES_BLOCKSIZE_IN_BYTES / 4U];  /* 4 字节对齐的 MAC 缓冲区 */
    uint8                   dummyTag[AES_BLOCKSIZE_IN_BYTES];   /* 占位 Tag（验证模式下硬件不写入） */
    uint8                   i;                                   /* 循环变量 */

    /* 参数校验 */
    if ((NULL_PTR == Data) || (NULL_PTR == ExpectedMac) || (0U == Len) || (0U == MacLen) ||
        (MacLen > AES_BLOCKSIZE_IN_BYTES))
    {
        return COMMON_ERR;
    }

    /* AES_GetTag 已输出小端格式 MAC（Aes_GetOutputData 反转了字序）
     * 直接拷贝到对齐缓冲区，无需再反转字节
     */
    for (i = 0U; i < MacLen; i++)
    {
        ((uint8 *)macBuf)[i] = ExpectedMac[i];
    }
    for (; i < sizeof(macBuf); i++)
    {
        ((uint8 *)macBuf)[i] = 0U;
    }

    /* 加载期望的 MAC 到 KMU 硬件 */
    ret = Kmu_LoadMac(KMU_ZHX_AES, (uint32)MacLen * 8U, macBuf);
    if (COMMON_SUCC != ret)
    {
        return ret;
    }

    /* 构建 CMAC 验证配置 */
    Crypto_BuildKmuConfig(&kmuConfig, KeyId, KMU_ZHX_CMAC_VERIFY);
    Crypto_BuildAesConfig(&aesConfig, CRYPTO_MODE_CMAC, Key, AES_ENCRYPTION, NULL_PTR, 0U);

    cryptData.InText  = Data;
    cryptData.TextLen = Len;
    cryptData.OutText = NULL_PTR;
    cryptData.Aad     = NULL_PTR;
    cryptData.AadLen  = 0U;
    cryptData.Tag     = dummyTag;
    cryptData.TagLen  = MacLen;

    ret = Aes_GenerateMac(&kmuConfig, &aesConfig, &cryptData);

    /* 查询 KMU 硬件 MAC 比对结果 */
    if (COMMON_SUCC == ret)
    {
        if (FALSE == Kmu_GetMacVerifyResult())
        {
            ret = COMMON_ERR;
        }
    }

    return ret;
}

/** @defgroup Crypto_Private_VariableDefinition
 *  @{
 */

/* SHA-256 内部状态 */
static uint8   s_shaBuffer[64U];
static uint32  s_shaBufferLen;
static boolean s_shaStarted;

/** @} end of group Crypto_Private_VariableDefinition */

/** @defgroup Crypto_Public_FunctionDefinition_Sha256
 *  @{
 */

void Crypto_HashStart(void)
{
    s_shaBufferLen = 0U;
    s_shaStarted = FALSE;
}

Common_ResultStatusType Crypto_HashUpdate(const uint8 *data, uint32 len)
{
    Common_ResultStatusType ret = COMMON_SUCC;
    uint32 offset = 0U;
    uint32 i;

    if (NULL_PTR == data)
    {
        return COMMON_ERR;
    }

    if (!s_shaStarted)
    {
        Hmac_ConfigType config;
        config.Algorithm        = HMAC_SHA256;
        config.OutputFormat     = TRUE;
        config.InputFormat      = TRUE;
        config.CalculationType  = FALSE;
        config.KeyInfo.KeyPtr   = NULL_PTR;
        config.KeyInfo.KeyLen   = 0U;

        ret = Hmac_Start(&config);
        if (COMMON_SUCC != ret) return ret;
        s_shaStarted = TRUE;
    }

    /* 1. 先填满内部缓冲区 */
    if (s_shaBufferLen > 0U)
    {
        uint32 copyLen = 64U - s_shaBufferLen;
        if (copyLen > len) copyLen = len;

        for (i = 0U; i < copyLen; i++)
        {
            s_shaBuffer[s_shaBufferLen + i] = data[offset + i];
        }
        s_shaBufferLen += copyLen;
        offset += copyLen;
        len -= copyLen;

        if (s_shaBufferLen == 64U)
        {
            ret = Hmac_Update(s_shaBuffer, 64U, HMAC_SHA256);
            if (COMMON_SUCC != ret) return ret;
            s_shaBufferLen = 0U;
        }
    }

    /* 2. 处理完整的 64 字节块 */
    while (len >= 64U)
    {
        ret = Hmac_Update(&data[offset], 64U, HMAC_SHA256);
        if (COMMON_SUCC != ret) return ret;
        offset += 64U;
        len -= 64U;
    }

    /* 3. 剩余数据存入缓冲区 */
    if (len > 0U)
    {
        for (i = 0U; i < len; i++)
        {
            s_shaBuffer[s_shaBufferLen + i] = data[offset + i];
        }
        s_shaBufferLen += len;
    }

    return COMMON_SUCC;
}

Common_ResultStatusType Crypto_HashFinish(uint8 *hash)
{
    Common_ResultStatusType ret;

    if (NULL_PTR == hash)
    {
        return COMMON_ERR;
    }

    if (!s_shaStarted)
    {
        /* 从未 Update 过，计算空数据 hash */
        Hmac_ConfigType config;
        config.Algorithm        = HMAC_SHA256;
        config.OutputFormat     = TRUE;
        config.InputFormat      = TRUE;
        config.CalculationType  = FALSE;

        ret = Hmac_Start(&config);
        if (COMMON_SUCC != ret) return ret;
        s_shaStarted = TRUE;
    }

    /* 刷出缓冲区剩余数据（作为最后一个不完整块） */
    if (s_shaBufferLen > 0U)
    {
        ret = Hmac_Update(s_shaBuffer, s_shaBufferLen, HMAC_SHA256);
        if (COMMON_SUCC != ret) return ret;
        s_shaBufferLen = 0U;
    }

    /* 硬件自动填充并输出结果 */
    ret = Hmac_Finish(hash, HMAC_SHA256);

    return ret;
}

Common_ResultStatusType Crypto_Sha256_Total(const uint8 *startAddr, const uint8 *endAddr, uint8 *hash)
{
    Hmac_ConfigType config;
    uint32 dataLen;

    if ((NULL_PTR == startAddr) || (NULL_PTR == endAddr) || (NULL_PTR == hash))
    {
        return COMMON_ERR;
    }

    if (endAddr <= startAddr)
    {
        return COMMON_ERR;
    }

    dataLen = (uint32)(endAddr - startAddr);

    config.Algorithm        = HMAC_SHA256;
    config.OutputFormat     = TRUE;
    config.InputFormat      = TRUE;
    config.CalculationType  = FALSE;

    return Hmac_GenerateHmac(startAddr, hash, dataLen, &config);
}

/** @defgroup Crypto_Public_FunctionDefinition_Rsa
 *  @{
 */

Common_ResultStatusType Crypto_RsaSign(const uint8 KeyId, const uint8 *hash, uint32 hashLen,
                                       uint8 *signature, uint32 *sigLen)
{
    uint32 ret;
    Crypto_StateType state;
    Kmu_KeyInfoType kmuConfig;
    Pkcs1_RsaPrikeyType prikey;
    Pkcs1_RsaV1P5SignType signPara;

    if ((NULL_PTR == hash) || (NULL_PTR == signature) || (NULL_PTR == sigLen) ||
        (0U == hashLen) || (0U == *sigLen))
    {
        return COMMON_ERR;
    }

    if (*sigLen < CRYPTO_RSA2048_SIG_SIZE)
    {
        return COMMON_ERR;
    }

    /* KMU 内部 RSA 密钥 */
    kmuConfig.KeyUsageType   = KMU_INTERNAL_KEY;
    kmuConfig.CmdType        = KMU_NORMAL_CMD;
    kmuConfig.KeyPtr         = NULL_PTR;
    kmuConfig.KeyLen         = 0U;
    kmuConfig.OpMode         = KMU_ZHX_RSA_SIGN;
    kmuConfig.KeyType        = KMU_ZHX_RSA;
    kmuConfig.KeyBank        = 0U;
    kmuConfig.XtsDataKeyBank = 0U;
    kmuConfig.KeyId          = KeyId;
    kmuConfig.XtsDataKeyId   = 0U;

    prikey.NPtr       = NULL_PTR;
    prikey.NByteSize  = CRYPTO_RSA2048_SIG_SIZE;
    prikey.DPtr       = NULL_PTR;
    prikey.DByteSize  = CRYPTO_RSA2048_SIG_SIZE;
    prikey.KeyInfoPtr = &kmuConfig;

    signPara.PrikeyPtr = &prikey;
    signPara.HashMode  = CRYPTO_MODE_SHA2_256_NONE;

    ret = Pkcs1_StartCalculateSignV1P5(&signPara, hash, hashLen);
    if (PKCS1_SUCCESS != ret) return COMMON_ERR;

    do { state = Pkcs1_MainFunction(); } while (CRYPTO_STATUS_PROCESSING == state);
    if (CRYPTO_STATUS_DONE != state) return COMMON_ERR;

    ret = Pkcs1_ReadOutputSignV1P5(signature, sigLen, CRYPTO_RSA2048_SIG_SIZE);
    if (PKCS1_SUCCESS != ret) return COMMON_ERR;

    return COMMON_SUCC;
}

Common_ResultStatusType Crypto_RsaVerify(const uint8 *n, uint32 nLen, const uint8 *e, uint32 eLen,
                                         const uint8 *hash, uint32 hashLen,
                                         const uint8 *signature, uint32 sigLen)
{
    uint32 ret;
    Crypto_StateType state;
    Pkcs1_RsaPubkeyType pubkey;
    Pkcs1_RsaV1P5VerifyType verifyPara;

    if ((NULL_PTR == n) || (NULL_PTR == e) || (NULL_PTR == hash) || (NULL_PTR == signature) ||
        (0U == nLen) || (0U == eLen) || (0U == hashLen) || (0U == sigLen))
    {
        return COMMON_ERR;
    }

    if (CRYPTO_RSA2048_SIG_SIZE != sigLen)
    {
        return COMMON_ERR;
    }

    pubkey.NPtr      = n;
    pubkey.NByteSize = nLen;
    pubkey.EPtr      = e;
    pubkey.EByteSize = eLen;

    verifyPara.PubkeyPtr = &pubkey;
    verifyPara.HashMode  = CRYPTO_MODE_SHA2_256_NONE;

    ret = Pkcs1_StartCalculateVerifyV1P5(&verifyPara, signature, sigLen);
    if (PKCS1_SUCCESS != ret) return COMMON_ERR;

    do { state = Pkcs1_MainFunction(); } while (CRYPTO_STATUS_PROCESSING == state);
    if (CRYPTO_STATUS_DONE != state) return COMMON_ERR;

    ret = Pkcs1_ReadOutputVerifyV1P5(hash, hashLen, CRYPTO_MODE_SHA2_256_NONE, nLen);
    if (PKCS1_SUCCESS != ret) return COMMON_ERR;

    return COMMON_SUCC;
}

/** @} end of group Crypto_Public_FunctionDefinition_Rsa */

/** @defgroup Crypto_Public_FunctionDefinition_Random
 *  @{
 */

/* TRNG 单次初始化标志 */
static boolean s_trngInitialized = FALSE;

Common_ResultStatusType Crypto_RandomGenerate(uint8 *buf, uint32 len)
{
    Common_ResultStatusType ret;
    uint32 i;
    uint16 randVal;

    if ((NULL_PTR == buf) || (0U == len))
    {
        return COMMON_ERR;
    }

    /* 首次调用：自动配置并启动 TRNG */
    if (!s_trngInitialized)
    {
        Trng_ConfigType trngCfg;
        trngCfg.FlyingTestType        = 0x0FU; /*!< 启用全部飞行测试 */
        trngCfg.PersonalizationString0 = 0U;
        trngCfg.PersonalizationString1 = 0U;
        trngCfg.AdditionalInput0       = 0U;
        trngCfg.AdditionalInput1       = 0U;
        trngCfg.ReseedInterval         = 255U; /*!< 非 0，每 255 组后自动重播种 */

        ret = Trng_Config(&trngCfg);
        if (COMMON_SUCC != ret)
        {
            return ret;
        }

        Trng_Enable();
        s_trngInitialized = TRUE;
    }

    /* 循环获取 16-bit 随机数并填充缓冲区 */
    for (i = 0U; i < len; )
    {
        ret = Trng_GetRandom(&randVal);
        if (COMMON_SUCC != ret)
        {
            return ret;
        }

        buf[i] = (uint8)(randVal & 0xFFU);
        i++;
        if (i < len)
        {
            buf[i] = (uint8)((randVal >> 8U) & 0xFFU);
            i++;
        }
    }

    return COMMON_SUCC;
}

/** @} end of group Crypto_Public_FunctionDefinition_Random */

/** @} end of group Crypto_Public_FunctionDefinition */

/** @} end of group Crypto */
