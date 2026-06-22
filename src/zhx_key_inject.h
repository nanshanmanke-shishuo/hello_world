/**************************************************************************************************/
/**
 * @file      : zhx_key_inject.h
 * @brief     : ZHX 密钥注入与状态查询接口
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : 密钥注入通过 KMU 的 ZHX key update 实现，
 *              新密钥须由 master key 经 AES-256-GCM 预加密。
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef ZHX_KEY_INJECT_H
#define ZHX_KEY_INJECT_H

#include "Common_Drv.h"
#include "Kmu_Drv.h"
#include "Dflash_Drv.h"

/**
 * @brief  ZHX 密钥注入
 *
 * @param[in]  KeyId:         密钥索引（AES[0,19] / HMAC[0,4] / RSA[0,1] / ECC[0,5]）
 * @param[in]  KeyType:       密钥类型（仅支持 ZHX 类型）
 * @param[in]  cipherText:    经 AES-256-GCM 加密后的新密钥数据（4 字节对齐，MSB-LSB）
 * @param[in]  iv:            GCM IV 缓冲区（128 bit，4 字节对齐）
 * @param[in]  tag:           GCM Tag 缓冲区（128 bit，4 字节对齐）
 * @param[in]  keyLen:        密钥长度（字节），含 key header
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC:  注入成功
 * @retval    COMMON_ERR:   参数无效或注入失败
 * @retval    COMMON_BUSY:  KMU 忙
 */
Common_ResultStatusType ZhxKey_Inject(const uint8 KeyId, const Kmu_KeyType KeyType,
                                      const uint32 *cipherText,
                                      const uint32 *iv, const uint32 *tag,
                                      const uint32 keyLen);

/**
 * @brief  查询 KMU 模块当前运行状态
 *
 * @return    Kmu_StatusType
 * @retval    KMU_IDLE:  KMU 空闲，可操作
 * @retval    KMU_BUSY:  KMU 正忙，需等待
 */
Kmu_StatusType ZhxKey_GetKmuStatus(void);

/**
 * @brief  KMU 错误信息结构体
 *         将 KMU_ERROR_STATUS 的每一位解析为可读的标志位
 */
typedef struct
{
    boolean FlashProgErr;    /*!< Flash program error */
    boolean FlashEraseErr;   /*!< Flash erase error */
    boolean AhbReadErr;      /*!< AHB read error */
    boolean ConfigErr;       /*!< Configuration error */
    boolean KeyWriteProErr;  /*!< Key write protection error */
    boolean KeyUpdateErr;    /*!< Key update error */
    boolean KeyEmptyErr;     /*!< Empty key error */
    boolean KeyInvalidErr;   /*!< Invalid key error */
    boolean KeyAccErr;       /*!< ACC error */
    boolean HasError;        /*!< 任意错误存在（汇总标志） */
} ZhxKey_ErrorInfoType;

/**
 * @brief  查询 KMU 全部错误状态
 *
 * @return    ZhxKey_ErrorInfoType
 * @note      直接读取 KMU_ALL_ERR，并将每一位解析为结构体字段
 */
ZhxKey_ErrorInfoType ZhxKey_GetKmuError(void);



#endif /* ZHX_KEY_INJECT_H */
