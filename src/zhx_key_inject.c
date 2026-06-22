/**************************************************************************************************/
/**
 * @file      : zhx_key_inject.c
 * @brief     : ZHX 密钥注入与状态查询实现
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "zhx_key_inject.h"

Common_ResultStatusType ZhxKey_Inject(const uint8 KeyId, const Kmu_KeyType KeyType,
                                      const uint32 *cipherText,
                                      const uint32 *iv, const uint32 *tag,
                                      const uint32 keyLen)
{
    Common_ResultStatusType ret;
    Kmu_AddrInfoType addrInfo;

    if ((NULL_PTR == cipherText) || (NULL_PTR == iv) || (NULL_PTR == tag) || (0U == keyLen))
    {
        return COMMON_ERR;
    }

    addrInfo.NewKeyAddr = (uint32)cipherText;
    addrInfo.IvAddr     = (uint32)iv;
    addrInfo.TagAddr    = (uint32)tag;

    ret = Kmu_SetZhxKey(KeyId, addrInfo, KeyType, keyLen);

    return ret;
}

Kmu_StatusType ZhxKey_GetKmuStatus(void)
{
    return Kmu_GetStatus();
}

ZhxKey_ErrorInfoType ZhxKey_GetKmuError(void)
{
    const uint32 err = Kmu_GetErrStatus(KMU_ALL_ERR);
    ZhxKey_ErrorInfoType info;

    info.FlashProgErr   = ((err & KMU_FLASH_PROG_ERR)    != 0U) ? TRUE : FALSE;
    info.FlashEraseErr  = ((err & KMU_FLASH_ERASE_ERR)   != 0U) ? TRUE : FALSE;
    info.AhbReadErr     = ((err & KMU_AHB_READ_ERR)      != 0U) ? TRUE : FALSE;
    info.ConfigErr      = ((err & KMU_CONFIG_ERR)        != 0U) ? TRUE : FALSE;
    info.KeyWriteProErr = ((err & KMU_KEY_WRITE_PRO_ERR) != 0U) ? TRUE : FALSE;
    info.KeyUpdateErr   = ((err & KMU_KEY_UPDATE_ERR)    != 0U) ? TRUE : FALSE;
    info.KeyEmptyErr    = ((err & KMU_KEY_EMPTY_ERR)     != 0U) ? TRUE : FALSE;
    info.KeyInvalidErr  = ((err & KMU_KEY_INVALID_ERR)   != 0U) ? TRUE : FALSE;
    info.KeyAccErr      = ((err & KMU_KEY_ACC_ERR)       != 0U) ? TRUE : FALSE;
    info.HasError       = (err != 0U) ? TRUE : FALSE;

    return info;
}

