/**************************************************************************************************/
/**
 * @file      : Kmu_Drv.h
 * @brief     : Kmu driver module header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef KMU_DRV_H
#define KMU_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup KMU
 *  @{
 */

/** @defgroup Kmu_Public_MacroDefinition
 *  @{
 */

/** @} end of group Kmu_Public_MacroDefinition */

/** @defgroup Kmu_Public_TypeDefinition
 *  @{
 */

/**
 * @brief KMU operation type definition
 */
typedef enum
{
    KMU_SELF_CHECK = 0U,           /*!< KMU self check. */
    KMU_SHE_UPDATE = 1U,           /*!< SHE key update. */
    KMU_SHE_ENCRYPT = 2U,          /*!< SHE key for AES encryption/decryption. */
    KMU_SHE_MAC_GEN = 3U,          /*!< SHE key for MAC generation. */
    KMU_SHE_MAC_VERIFY = 4U,       /*!< SHE key for MAC verification. */
    KMU_SHE_MAC_GEN_BURST = 5U,    /*!< SHE key for MAC generation in burst mode. */
    KMU_SHE_MAC_VERIFY_BURST = 6U, /*!< SHE key for MAC verification in burst mode. */
    KMU_ZHX_ENCRYPT = 8U,          /*!< ZHX key load for AES encryption/decryption. */
    KMU_ZHX_CMAC_GEN = 9U,         /*!< ZHX key load for AES CMAC generation. */
    KMU_ZHX_CMAC_VERIFY = 10U,     /*!< ZHX key load for AES CMAC verification. */
    KMU_ZHX_HMAC_GEN = 11U,        /*!< ZHX key load for HMAC generation. */
    KMU_ZHX_HMAC_VERIFY = 12U,     /*!< ZHX key load for HMAC verification. */
    KMU_ZHX_RSA_SIGN = 13U,        /*!< ZHX key load for RSA signature. */
    KMU_ZHX_ECC_SIGN = 14U,        /*!< ZHX key load for ECC signature. */
    KMU_ZHX_UPDATE = 15U           /*!< ZHX key update. */
} Kmu_OperationType;

/**
 * @brief KMU key type definition
 */
typedef enum
{
    KMU_ZHX_MASTER = 0U, /*!< ZHX master key. */
    KMU_ZHX_AES,         /*!< ZHX AES key. */
    KMU_ZHX_HMAC,        /*!< ZHX HMAC key. */
    KMU_ZHX_RSA,         /*!< ZHX RSA key. */
    KMU_ZHX_ECC,         /*!< ZHX ECC key. */
    KMU_SHE_USER,        /*!< SHE user key. */
    KMU_SHE_MASTER       /*!< SHE master key. */
} Kmu_KeyType;

/**
 * @brief KMU interrupt type definition
 */
typedef enum
{
    KMU_INT_DONE = 0U, /*!< OP Done Interrupt. */
    KMU_ECC_ERROR      /*!< ECC Error Interrupt in internal SRAM. */
} Kmu_IntType;

/**
 * @brief KMU command type definition
 */
typedef enum
{
    KMU_INT_CMD = 0U, /*!< Command an operation with interrupt not mask. */
    KMU_NORMAL_CMD    /*!< Command an operation with interrupt masked. */
} Kmu_CmdExeType;

/**
 * @brief KMU status type definition
 */
typedef enum
{
    KMU_IDLE = 0U, /*!< KMU is idle. */
    KMU_BUSY       /*!< KMU is busy. */
} Kmu_StatusType;

/**
 * @brief KMU new key usage definition
 */
typedef enum
{
    KMU_EXTERNAL_KEY = 0U, /*!< External key. */
    KMU_INTERNAL_KEY       /*!< Internal key (KMU load). */
} Kmu_KeyUsageType;

/**
 * @brief KMU error type definition
 */
typedef enum
{
    KMU_FLASH_PROG_ERR = 1U,     /*!< Flash program error. */
    KMU_FLASH_ERASE_ERR = 2U,    /*!< Flash erase error. */
    KMU_AHB_READ_ERR = 4U,       /*!< AHB read error. */
    KMU_CONFIG_ERR = 8U,         /*!< Configuration error. */
    KMU_KEY_WRITE_PRO_ERR = 16U, /*!< Key write protection error. */
    KMU_KEY_UPDATE_ERR = 32U,    /*!< Key update error.  */
    KMU_KEY_EMPTY_ERR = 64U,     /*!< Empty key. */
    KMU_KEY_INVALID_ERR = 128U,  /*!< Invalid key. */
    KMU_KEY_ACC_ERR = 256U,      /*!< ACC error. */
    KMU_ALL_ERR = 0x1FFU         /*!< All errors */
} Kmu_ErrorType;

/**
 * @brief KMU sector status type definition
 */
typedef enum
{
    KMU_SHE_SC0_ERR = 1U,        /*!< SHE sector 0 error. */
    KMU_SHE_SC1_ERR = 2U,        /*!< SHE sector 1 error. */
    KMU_ZHX_SC0_ERR = 0x10U,     /*!< ZHX sector 0 error. */
    KMU_ZHX_SC1_ERR = 0x20U,     /*!< ZHX sector 1 error. */
    KMU_SHE_SC0_EMPTY = 0x100U,  /*!< SHE sector 0 empty. */
    KMU_SHE_SC1_EMPTY = 0x200U,  /*!< SHE sector 1 empty. */
    KMU_ZHX_SC0_EMPTY = 0x1000U, /*!< ZHX sector 0 empty. */
    KMU_ZHX_SC1_EMPTY = 0x2000U, /*!< ZHX sector 1 empty. */
    KMU_ALL_SEC_STATUS = 0x3333U /*!< Both sectors status. */
} Kmu_SecStatusType;

/**
 * @brief KMU configuration checklist definition
 */
typedef struct
{
    uint8 BankIdMax;      /*!< key bank maximum. */
    uint8 KeyIdMin;       /*!< Key index minimum. */
    uint8 KeyIdMax;       /*!< Key index maximum. */
    uint8 OperationMin;   /*!< Operation mode for current key minimum. */
    uint8 OperationMax;   /*!< Operation mode for current key maximum. */
    uint8 OperationExtra; /*!< Whether current key can be updated. */
} Kmu_CheckListType;

/**
 * @brief KMU key information definition
 */
typedef struct
{
    Kmu_KeyUsageType  KeyUsageType;   /*!< Key usage type. */
    Kmu_CmdExeType    CmdType;        /*!< KMU command type. */
    const uint8      *KeyPtr;         /*!< Point to external key. */
    uint32            KeyLen;         /*!< Key length. */
    Kmu_OperationType OpMode;         /*!< KMU operation type. */
    Kmu_KeyType       KeyType;        /*!< KMU key type. */
    uint8             KeyBank;        /*!< Key bank. */
    uint8             XtsDataKeyBank; /*!< XTS data key bank for AES. */
    uint8             KeyId;          /*!< Key index. */
    uint8             XtsDataKeyId;   /*!< XTS data key index for AES. */
} Kmu_KeyInfoType;

/**
 * @brief ZHX key update related data address information definition,
 *        must be word aligned
 */
typedef struct
{
    uint32 NewKeyAddr; /*!< Address of new key(ciphertext). */
    uint32 IvAddr;     /*!< Address of IV. */
    uint32 TagAddr;    /*!< Address of tag. */
} Kmu_AddrInfoType;

/** @} end of group Kmu_Public_TypeDefinition */

/** @defgroup Kmu_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Kmu_Global_VariableDeclaration */

/** @defgroup Kmu_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      KMU perform one self-check
 *
 * @param[in]  CmdType: The mode of commanding this operation.
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done, when using normal command means no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
Common_ResultStatusType Kmu_SelfCheck(const Kmu_CmdExeType CmdType);

/**
 * @brief      KMU perform one self-check, and DFLASH will be erased
 *             if ECC error occurred
 *
 * @param[in]  CmdType: The mode of commanding this operation.
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done, when using normal command means no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
Common_ResultStatusType Kmu_RecoverSector(const Kmu_CmdExeType CmdType);

/**
 * @brief      Loading key for further operation
 *             (except key update and self-check)
 *
 * @param[in]  KeyBank: The key bank of SHE user key is within [0, 5],
 * @param[in]  KeyId: The index of ZHX AES key within [0, 19].
 *                    The index of ZHX HMAC key within [0, 4].
 *                    The index of ZHX RSA key within [0, 1].
 *                    The index of ZHX ECC key within [0, 5].
 *                    The index of SHE user key is within [4, 13].
 * @param[in]  Operation: Current OP mode,
 *                        do not support key update and self-check.
 * @param[in]  KeyType: Current key type, and both master key are not allowed to load.
 * @param[in]  CmdType: The mode of commanding this operation.
 *
 * @return     Common_ResultStatusType: The result of current operation.
 * @retval     COMMON_SUCC: Current OP done, when using normal command means no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 */
Common_ResultStatusType Kmu_LoadKey(const uint8 KeyBank, const uint8 KeyId,
                                    const Kmu_OperationType Operation, const Kmu_KeyType KeyType,
                                    const Kmu_CmdExeType CmdType);

/**
 * @brief      Load source data for AES MAC generation/verification in burst mode
 *             using OP KMU_SHE_MAC_GEN_BURST or KMU_SHE_MAC_VERIFY_BURST with SHE user key.
 *
 * @param[in]  SrcAddr: Data buffer address,
 *                      must be 4 bytes aligned and in form of MSB - LSB.
 *
 * @return     Common_ResultStatusType: The result of this load.
 * @retval     COMMON_SUCC: Data load successfully.
 * @retval     COMMON_ERR: Data is not 4 bytes aligned.
 *
 */
Common_ResultStatusType Kmu_LoadData(const uint32 SrcAddr);

/**
 * @brief      Load MAC/CMAC/HMAC for MAC verification
 *
 * @param[in]  KeyType: Current key type, only support SHE user key, ZHX AES key and ZHX HMAC key.
 * @param[in]  MacLen: CMAC length in bit, within [1, 128] using ZHX AES key.
 *                     HMAC length in bit, within [1, 512] using ZHX HMAC key(different from
 *                     algorithm). Must be 128bit using SHE user key for MAC verification.
 * @param[in]  MacPtr: Point to the authentic MAC value in form of MSB - LSB.
 *
 * @return     Common_ResultStatusType: The result of this load.
 * @retval     COMMON_SUCC: The MAC load successfully.
 * @retval     COMMON_ERR: Failed to load the mac because of error key type
 *                         or MAC length.
 *
 */
Common_ResultStatusType Kmu_LoadMac(const Kmu_KeyType KeyType, const uint32 MacLen,
                                    const uint32 *const MacPtr);

/**
 * @brief      Get MAC/CMAC/HMAC verification result
 *
 * @param[in]  none
 *
 * @return     boolean: The result of MAC verification.
 * @retval     FALSE: MAC is not matched.
 * @retval     TRUE: MAC is matched.
 *
 */
boolean Kmu_GetMacVerifyResult(void);

/**
 * @brief        SHE key update operation
 *
 * @param[in]    KeyBank: The bank of SHE user key within [0, 5].
 *                        SHE master key bank is 0.
 * @param[in]    M1DataPtr: Point to confirmed M1 value in form of MSB - LSB.
 * @param[inout] M2DataPtr: Point to confirmed M2 value and restore M4 value
 *                          in form of MSB - LSB, it can not be NULL_PTR.
 * @param[inout] M3DataPtr: Point to confirmed M3 value and restore M5 value
 *                          in form of MSB - LSB, it can not be NULL_PTR.
 *
 * @return       Common_ResultStatusType: The result of current operation.
 * @retval       COMMON_SUCC: Current OP done and no error occurred.
 * @retval       COMMON_ERR: Current OP failed.
 * @retval       COMMON_BUSY: KMU is busy now.
 *
 * @note         1) new counter > old counter.
 *               2) SHE key can be updated by master key or it self.
 *               3) UID withdraw from high 120bit of register SCM_UNIQUEn.
 *               4) M1 and M3 should reserve 4 word space, M2 should reserve 8 word space.
 *               5) If update successfully without error, M4 will return to input M2 buffer
 *                  M5 will return to input M3 buffer.
 *
 */
Common_ResultStatusType Kmu_SetSheKey(const uint8 KeyBank, const uint32 *const M1SrcPtr,
                                      uint32 *const M2SrcPtr, uint32 *const M3SrcPtr);

/**
 * @brief      ZHX key update operation
 *
 * @param[in]  KeyId: The index of ZHX AES key within [0, 19].
 *                    The index of ZHX HMAC key within [0, 4].
 *                    The index of ZHX RSA key within [0, 1].
 *                    The index of ZHX ECC key within [0, 5].
 *                    ZHX master key index is 0.
 * @param[in]  AddrInfo: Address structure, point to AES-256-GCM algorithm related source data
 *                       buffer. Must be 4 bytes aligned and in form of MSB - LSB.
 * @param[in]  KeyType: Only support ZHX key.
 * @param[in]  KeyLen: Key length in byte(new key data + new key header).
 *
 * @return     Common_ResultStatusType: OP done status.
 * @retval     COMMON_SUCC: Current OP done and no error occurred.
 * @retval     COMMON_ERR: Current OP failed.
 * @retval     COMMON_BUSY: KMU is busy now.
 *
 * @note       1) new counter > old counter.
 *             2) IV/Tag must be 128bit.
 *             3) ZHX key can only be updated by master key.
 *
 */
Common_ResultStatusType Kmu_SetZhxKey(const uint8 KeyId, const Kmu_AddrInfoType AddrInfo,
                                      const Kmu_KeyType KeyType, const uint32 KeyLen);

/**
 * @brief      Get the status of KMU module
 *
 * @param[in]  none
 *
 * @return     Kmu_StatusType: KMU status.
 * @retval     KMU_IDLE: KMU is idle.
 * @retval     KMU_BUSY: KMU is busy.
 *
 */
Kmu_StatusType Kmu_GetStatus(void);

/**
 * @brief      Get the status of KMU interrupt flag
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 *
 * @return     Common_IntStatusType: Whether the interrupt asserted.
 * @retval     COMMON_RESET: Not asserted.
 * @retval     COMMON_SET: Asserted.
 *
 */
Common_IntStatusType Kmu_GetIntStatus(const Kmu_IntType IntType);

/**
 * @brief      Clear interrupt flag
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 *
 * @return     none
 *
 */
void Kmu_ClearIntStatus(const Kmu_IntType IntType);

/**
 * @brief      Interrupt mask set
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 * @param[in]  IntMask: Interrupt mask type:
 *                      - COMMON_UNMASK: Unmask.
 *                      - COMMON_MASK: Mask.
 *
 * @return     none
 *
 */
void Kmu_SetIntMask(const Kmu_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      KMU install callback function
 *
 * @param[in]  IntType: The interrupt type:
 *                      - KMU_INT_DONE: Current OP is done.
 *                      - KMU_ECC_ERROR: ECC error in internal SRAM occurred.
 * @param[in]  CallbackFuncPtr: Point to the callback function.
 *
 * @return     none
 *
 */
void Kmu_InstallCallBackFunc(const Kmu_IntType IntType, Isr_CbFuncType *const CallbackFuncPtr);

/**
 * @brief      Get KMU sector status
 *
 * @param[in]  SecStatusType: One specific sector status or all sectors status.
 *
 * @return     uint32: Sector status.
 *             when input type is not KMU_ALL_SEC_STATUS
 *             - 0: Chosen sector related flag not set.
 *             - 1: Chosen sector related flag set.
 *             when input type is KMU_ALL_SEC_STATUS
 *             - All sectors related flag status.
 *
 */
uint32 Kmu_GetSecStatus(const Kmu_SecStatusType SecStatusType);

/**
 * @brief      Get KMU error status
 *
 * @param[in]  ErrType: One specific error status or all errors status.
 *
 * @return     uint32: Errors status.
 *             when input type is not KMU_ALL_ERR
 *             - 0: Current error not emerged.
 *             - 1: Current error emerged.
 *             when input type is KMU_ALL_ERR
 *             - All related error flag status.
 *
 */
uint32 Kmu_GetErrStatus(const Kmu_ErrorType ErrType);

/** @} end of group Kmu_Public_FunctionDeclaration */

/** @} end of group KMU */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* KMU_DRV_H */
