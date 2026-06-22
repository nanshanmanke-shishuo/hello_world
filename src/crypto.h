/**************************************************************************************************/
/**
 * @file      : crypto.h
 * @brief     : AES 对称加解密封装层，基于智芯 ZHX 内部密钥。
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : ZHX 密钥通过 KeyType（固定 KMU_ZHX_AES）+ KeyId 定位，
 *              密钥需提前烧录至对应 KeyId 槽位 [0, 19]。
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef CRYPTO_H
#define CRYPTO_H

#include "Common_Drv.h"

/**
 * @brief  AES 加密模式枚举
 */
typedef enum
{
    CRYPTO_MODE_ECB = 0x00U, /*!< ECB 模式 */
    CRYPTO_MODE_CBC = 0x01U, /*!< CBC 模式 */
    CRYPTO_MODE_OFB = 0x02U, /*!< OFB 模式 */
    CRYPTO_MODE_CTR = 0x03U, /*!< CTR 模式 */
    CRYPTO_MODE_CFB = 0x04U, /*!< CFB 模式 */
    CRYPTO_MODE_GCM = 0x05U, /*!< GCM 模式 */
    CRYPTO_MODE_CCM = 0x06U, /*!< CCM 模式 */
    CRYPTO_MODE_CMAC = 0x08U /*!< CMAC 模式 */
} Crypto_CipherMode;

/**
 * @brief  AES 密钥强度枚举
 */
typedef enum
{
    CRYPTO_KEY_AES128 = 0x00U, /*!< AES-128 */
    CRYPTO_KEY_AES256 = 0x01U  /*!< AES-256 */
} Crypto_KeyStrength;

/**
 * @brief  AES 对称加密（ECB/CBC/CFB/OFB/CTR）
 *
 * @param[in]  Mode:       加密模式（不支持 GCM/CCM/CMAC）
 * @param[in]  Key:        密钥强度
 * @param[in]  KeyId:      ZHX AES 密钥 index [0, 19]
 * @param[in]  Iv:        初始化向量（ECB 模式传 NULL）
 * @param[in]  Plaintext:  明文数据
 * @param[in]  Len:        数据长度（字节），须为 16 的整数倍
 * @param[out] Ciphertext: 密文输出缓冲区
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  加密成功
 * @retval    COMMON_ERR:   参数无效或操作失败
 * @retval    COMMON_BUSY:  KMU 或 AES 忙
 */
Common_ResultStatusType Crypto_AesEncrypt(const Crypto_CipherMode Mode, const Crypto_KeyStrength Key,
                                       const uint8 KeyId, const uint8 *Iv,
                                       const uint8 *Plaintext, const uint32 Len,
                                       uint8 *Ciphertext);

/**
 * @brief  AES 对称解密（ECB/CBC/CFB/OFB/CTR）
 *
 * @param[in]  Mode:       解密模式（不支持 GCM/CCM/CMAC）
 * @param[in]  Key:        密钥强度
 * @param[in]  KeyId:      ZHX AES 密钥 index [0, 19]
 * @param[in]  Iv:        初始化向量（ECB 模式传 NULL）
 * @param[in]  Ciphertext: 密文数据
 * @param[in]  Len:        数据长度（字节），须为 16 的整数倍
 * @param[out] Plaintext:  明文输出缓冲区
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  解密成功
 * @retval    COMMON_ERR:   参数无效或操作失败
 * @retval    COMMON_BUSY:  KMU 或 AES 忙
 */
Common_ResultStatusType Crypto_AesDecrypt(const Crypto_CipherMode Mode, const Crypto_KeyStrength Key,
                                       const uint8 KeyId, const uint8 *Iv,
                                       const uint8 *Ciphertext, const uint32 Len,
                                       uint8 *Plaintext);

/**
 * @brief  AES 认证加密（GCM/CCM）
 *
 * @param[in]  Mode:       加密模式（仅支持 GCM / CCM）
 * @param[in]  Key:        密钥强度
 * @param[in]  KeyId:      ZHX AES 密钥 index [0, 19]
 * @param[in]  Iv:        Nonce / IV
 * @param[in]  IvLen:     IV 长度（字节）
 * @param[in]  Plaintext:  明文数据
 * @param[in]  Len:        明文长度（字节）
 * @param[out] Ciphertext: 密文输出缓冲区
 * @param[in]  Aad:        附加认证数据（无则传 NULL）
 * @param[in]  AadLen:    AAD 长度（字节，无则传 0）
 * @param[out] Tag:       认证标签输出缓冲区
 * @param[in]  TagLen:    标签长度（字节，GCM: 1~16，CCM: 4/6/8/10/12/14/16）
 *
 * @return    Common_ResultStatusType
 */
Common_ResultStatusType Crypto_AuthEncrypt(const Crypto_CipherMode Mode,
                                           const Crypto_KeyStrength Key,
                                           const uint8 KeyId, const uint8 *Iv,
                                           const uint32 IvLen, const uint8 *Plaintext,
                                           const uint32 Len, uint8 *Ciphertext, const uint8 *Aad,
                                           const uint32 AadLen, uint8 *Tag, const uint8 TagLen);

/**
 * @brief  AES 认证解密（GCM/CCM）
 *
 * @param[in]  Mode:       解密模式（仅支持 GCM / CCM）
 * @param[in]  Key:        密钥强度
 * @param[in]  KeyId:      ZHX AES 密钥 index [0, 19]
 * @param[in]  Iv:        Nonce / IV
 * @param[in]  IvLen:     IV 长度（字节）
 * @param[in]  Ciphertext: 密文数据
 * @param[in]  Len:        密文长度（字节）
 * @param[out] Plaintext:  明文输出缓冲区
 * @param[in]  Aad:        附加认证数据（无则传 NULL）
 * @param[in]  AadLen:    AAD 长度（字节，无则传 0）
 * @param[in]  Tag:       待验证的认证标签
 * @param[in]  TagLen:    标签长度（字节）
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  解密成功，Tag 验证通过
 * @retval    COMMON_ERR:   解密失败或 Tag 不匹配
 */
Common_ResultStatusType Crypto_AuthDecrypt(const Crypto_CipherMode Mode,
                                           const Crypto_KeyStrength Key,
                                           const uint8 KeyId, const uint8 *Iv,
                                           const uint32 IvLen, const uint8 *Ciphertext,
                                           const uint32 Len, uint8 *Plaintext, const uint8 *Aad,
                                           const uint32 AadLen, const uint8 *Tag,
                                           const uint8 TagLen);

/**
 * @brief  CMAC 生成
 *
 * @param[in]  Key:      密钥强度
 * @param[in]  KeyId:    ZHX AES 密钥 index [0, 19]
 * @param[in]  Data:     输入数据
 * @param[in]  Len:      数据长度（字节）
 * @param[out] Mac:      MAC 输出缓冲区
 * @param[in]  MacLen:   MAC 长度（字节，1~16）
 *
 * @return    Common_ResultStatusType
 */
Common_ResultStatusType Crypto_GenerateMac(const Crypto_KeyStrength Key,
                                           const uint8 KeyId, const uint8 *Data, const uint32 Len,
                                           uint8 *Mac, const uint8 MacLen);

/**
 * @brief  CMAC 验证
 *
 * @param[in]  Key:        密钥强度
 * @param[in]  KeyId:      ZHX AES 密钥 index [0, 19]
 * @param[in]  Data:       输入数据
 * @param[in]  Len:        数据长度（字节）
 * @param[in]  ExpectedMac: 期望的 MAC 值
 * @param[in]  MacLen:     MAC 长度（字节，1~16）
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  MAC 验证通过
 * @retval    COMMON_ERR:   MAC 验证失败
 */
Common_ResultStatusType Crypto_VerifyMac(const Crypto_KeyStrength Key,
                                         const uint8 KeyId, const uint8 *Data, const uint32 Len,
                                         const uint8 *ExpectedMac, const uint8 MacLen);

#define CRYPTO_SHA256_HASH_SIZE  32U

/**
 * @brief  SHA-256 初始化（分包计算前调用）
 */
void Crypto_HashStart(void);

/**
 * @brief  SHA-256 分包更新（可多次调用）
 *
 * @param[in]  data:  输入数据
 * @param[in]  len:   数据长度（字节）
 * @return     Common_ResultStatusType
 */
Common_ResultStatusType Crypto_HashUpdate(const uint8 *data, uint32 len);

/**
 * @brief  SHA-256 完成计算，输出 32 字节 hash
 *
 * @param[out] hash:  32 字节输出缓冲区
 * @return     Common_ResultStatusType
 */
Common_ResultStatusType Crypto_HashFinish(uint8 *hash);

/**
 * @brief  一次性 SHA-256（起始地址到结束地址）
 *
 * @param[in]  startAddr:  起始地址
 * @param[in]  endAddr:    结束地址（不包含）
 * @param[out] hash:       32 字节输出缓冲区
 * @return     Common_ResultStatusType
 */
Common_ResultStatusType Crypto_Sha256_Total(const uint8 *startAddr, const uint8 *endAddr, uint8 *hash);

#define CRYPTO_RSA2048_SIG_SIZE  256U  /*!< RSA-2048 签名/模数长度（字节） */

/**
 * @brief  RSA 私钥签名（使用 KMU 内部私钥）
 *
 * @param[in]  KeyId:      KMU 私钥索引 [0, 19]
 * @param[in]  hash:       待签名的 hash 数据
 * @param[in]  hashLen:    hash 长度（字节）
 * @param[out] signature:  签名输出缓冲区（至少 256 字节）
 * @param[in,out] sigLen:  输入时传入缓冲区大小，返回实际签名长度
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  签名成功
 * @retval    COMMON_ERR:   参数无效或签名失败
 * @retval    COMMON_BUSY:  PKC 忙
 */
Common_ResultStatusType Crypto_RsaSign(const uint8 KeyId, const uint8 *hash, uint32 hashLen,
                                       uint8 *signature, uint32 *sigLen);

/**
 * @brief  RSA 公钥验签（使用外部传入的公钥）
 *
 * @param[in]  n:          公钥模数（大端序）
 * @param[in]  nLen:       模数长度（字节，如 RSA-2048 为 256）
 * @param[in]  e:          公钥指数（大端序）
 * @param[in]  eLen:       指数长度（字节）
 * @param[in]  hash:       原始 hash 数据
 * @param[in]  hashLen:    hash 长度（字节）
 * @param[in]  signature:  待验证的签名数据
 * @param[in]  sigLen:     签名长度（字节）
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  验签成功
 * @retval    COMMON_ERR:   验签失败或参数无效
 * @retval    COMMON_BUSY:  PKC 忙
 */
Common_ResultStatusType Crypto_RsaVerify(const uint8 *n, uint32 nLen, const uint8 *e, uint32 eLen,
                                         const uint8 *hash, uint32 hashLen,
                                         const uint8 *signature, uint32 sigLen);

/**
 * @brief  生成随机数（基于硬件 TRNG）
 *
 * @param[out] buf:  随机数输出缓冲区
 * @param[in]  len:  需要生成的字节数（> 0）
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  成功
 * @retval    COMMON_ERR:   参数无效或 TRNG 失败
 */
Common_ResultStatusType Crypto_RandomGenerate(uint8 *buf, uint32 len);

#endif /* CRYPTO_H */
