/**************************************************************************************************/
/**
 * @file      : Eiru_Drv.h
 * @brief     : EIRU module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef EIRU_DRV_H
#define EIRU_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup EIRU
 *  @{
 */

/** @defgroup Eiru_Public_MacroDefinition
 *  @{
 */
/**
 *  @brief EIRU SRAM ECC error mask definition
 */
#define EIRU_SRAM_ECC_ERR_SINGLEBIT_MASK ((uint32)0x20000000U) /*!< SRAM ECC single bit error */
#define EIRU_SRAM_ECC_ERR_MULTIBIT_MASK  ((uint32)0x40000000U) /*!< SRAM ECC multi bit error */
#define EIRU_SRAM_ECC_ERR_OVERRUN_MASK   ((uint32)0x80000000U) /*!< SRAM ECC error overrun */
#define EIRU_SRAM_ECC_ERR_ALL_MASK       ((uint32)0xE0000000U) /*!< all SRAM ECC error status */
/** @} end of group Eiru_Public_MacroDefinition */

/** @defgroup Eiru_Public_TypeDefinition
 *  @{
 */
/**
 *  @brief SRAM ID type definition
 */
typedef enum
{
    EIRU_SRAM_0 = 0U, /*!< SRAM0 */
    EIRU_SRAM_1       /*!< SRAM1 */
} Eiru_SramType;

/**
 *  @brief SRAM retention type definition
 */
typedef enum
{
    EIRU_NON_RETENTION = 0U, /*!< Normal SRAM */
    EIRU_RETENTION           /*!< Retention SRAM */
} Eiru_RetentionType;

/**
 *  @brief EIRU master definition
 */
typedef enum
{
    EIRU_MASTER_CORE = 0U, /*!< Master: CPU */
    EIRU_MASTER_DEBUGGER,  /*!< Master: DEBUGGER */
    EIRU_MASTER_DMA        /*!< Master: DMA */
} Eiru_MasterType;

/**
 *  @brief EIRU access size definition
 */
typedef enum
{
    EIRU_ACC_SIZE_8BIT = 0U, /*!< access size: 8 bits */
    EIRU_ACC_SIZE_16BIT,     /*!< access size: 16 bits */
    EIRU_ACC_SIZE_32BIT      /*!< access size: 32 bits */
} Eiru_AccessSizeType;

/**
 *  @brief EIRU access type definition
 */
typedef enum
{
    EIRU_ACC_TYPE_OPCODE = 0U, /*!< access type: opcode fetch */
    EIRU_ACC_TYPE_DATA         /*!< access type: data access */
} Eiru_AccessTypeType;

/**
 *  @brief EIRU access mode definition
 */
typedef enum
{
    EIRU_ACC_MODE_USER = 0U, /*!< access mode: user */
    EIRU_ACC_MODE_PRIVIL     /*!< access mode: privileged */
} Eiru_AccessModeType;

/**
 *  @brief EIRU bufferable type definition
 */
typedef enum
{
    EIRU_NON_BUFFERABLE = 0U, /*!< non-bufferable */
    EIRU_BUFFERABLE           /*!< bufferable */
} Eiru_BufferableType;

/**
 *  @brief EIRU cacheable type definition
 */
typedef enum
{
    EIRU_NON_CACHEABLE = 0U, /*!< non-cacheable */
    EIRU_CACHEABAL           /*!< cacheable */
} Eiru_CacheableType;

/**
 *  @brief EIRU ECC bit mask definition
 */
typedef enum
{
    ECC_MASK_BIT_0 = 0U, /*!< ECC bit 0 mask */
    ECC_MASK_BIT_1,      /*!< ECC bit 1 mask */
    ECC_MASK_BIT_2,      /*!< ECC bit 2 mask */
    ECC_MASK_BIT_3,      /*!< ECC bit 3 mask */
    ECC_MASK_BIT_4,      /*!< ECC bit 4 mask */
    ECC_MASK_BIT_5,      /*!< ECC bit 5 mask */
    ECC_MASK_BIT_6,      /*!< ECC bit 6 mask */
    ECC_MASK_BIT_ALL     /*!< ECC all bits */
} Eiru_EccMaskBitType;

/**
 *  @brief EIRU Mask/Unmask definition
 */
typedef enum
{
    EIRU_INJECTION_MASK = 0U, /*!< Mask definition */
    EIRU_INJECTION_UNMASK     /*!< Unmask definition */
} Eiru_InjectionMaskType;

/**
 *  @brief EIRU data bit mask definition
 */
typedef enum
{
    DATA_MASK_BIT_0 = 0U, /*!< Data bit 0 mask */
    DATA_MASK_BIT_1,      /*!< Data bit 1 mask */
    DATA_MASK_BIT_2,      /*!< Data bit 2 mask */
    DATA_MASK_BIT_3,      /*!< Data bit 3 mask */
    DATA_MASK_BIT_4,      /*!< Data bit 4 mask */
    DATA_MASK_BIT_5,      /*!< Data bit 5 mask */
    DATA_MASK_BIT_6,      /*!< Data bit 6 mask */
    DATA_MASK_BIT_7,      /*!< Data bit 7 mask */
    DATA_MASK_BIT_8,      /*!< Data bit 8 mask */
    DATA_MASK_BIT_9,      /*!< Data bit 9 mask */
    DATA_MASK_BIT_10,     /*!< Data bit 10 mask */
    DATA_MASK_BIT_11,     /*!< Data bit 11 mask */
    DATA_MASK_BIT_12,     /*!< Data bit 12 mask */
    DATA_MASK_BIT_13,     /*!< Data bit 13 mask */
    DATA_MASK_BIT_14,     /*!< Data bit 14 mask */
    DATA_MASK_BIT_15,     /*!< Data bit 15 mask */
    DATA_MASK_BIT_16,     /*!< Data bit 16 mask */
    DATA_MASK_BIT_17,     /*!< Data bit 17 mask */
    DATA_MASK_BIT_18,     /*!< Data bit 18 mask */
    DATA_MASK_BIT_19,     /*!< Data bit 19 mask */
    DATA_MASK_BIT_20,     /*!< Data bit 20 mask */
    DATA_MASK_BIT_21,     /*!< Data bit 21 mask */
    DATA_MASK_BIT_22,     /*!< Data bit 22 mask */
    DATA_MASK_BIT_23,     /*!< Data bit 23 mask */
    DATA_MASK_BIT_24,     /*!< Data bit 24 mask */
    DATA_MASK_BIT_25,     /*!< Data bit 25 mask */
    DATA_MASK_BIT_26,     /*!< Data bit 26 mask */
    DATA_MASK_BIT_27,     /*!< Data bit 27 mask */
    DATA_MASK_BIT_28,     /*!< Data bit 28 mask */
    DATA_MASK_BIT_29,     /*!< Data bit 29 mask */
    DATA_MASK_BIT_30,     /*!< Data bit 30 mask */
    DATA_MASK_BIT_31,     /*!< Data bit 31 mask */
    DATA_MASK_BIT_ALL     /*!< Data all bits */
} Eiru_DataBitMaskType;

/**
 *  @brief EIRU CACHE parity error mask definition
 */
typedef enum
{
    EIRU_CACHE_PRT_ERR_FLAG_MASK = 30U, /*!< CACHE parity error flag */
    EIRU_CACHE_PRT_ERR_OVERRUN_MASK     /*!< CACHE parity error overrun */
} Eiru_CacheParityErrMaskType;

/**
 *  @brief EIRU SRAM config struct definition
 */
typedef struct
{
    uint32                  EeiAddress;           /*!< EIRU ECC error injection address */
    Common_ControlStateType EccErrInjectEnable;   /*!< EIRU ECC error injection enable */
    Common_ControlStateType ReadEccDisable;       /*!< Disable ECC error report when an ECC \
                                                         error occurred on SRAM read access */
    Common_ControlStateType WriteEccDisable;      /*!< Disable ECC check bit being calculated \
                                                         when writing a data to SRAM */
    Common_ControlStateType SingleBitDisable;     /*!< Disable single-bit ECC when accesses SRAM */
    Common_ControlStateType MultiBitDisable;      /*!< Disable multi-bit ECC when accesses SRAM */
    Common_ControlStateType PrtErrDisCacheEnable; /*!< EIRU parity error disable cache enable */
    Common_ControlStateType PrtErrReportEnable;   /*!< EIRU parity error report enable */
} Eiru_ConfigType;

/**
 *  @brief EIRU SRAM ECC error cause struct definition
 */
typedef struct
{
    uint32              ErrFaultAddr;     /*!< The access address that caused ECC error */
    uint32              ErrFaultData;     /*!< The fault data */
    Eiru_MasterType     ErrFaultMaster;   /*!< Indicates error caused by which master */
    Eiru_AccessSizeType ErrFaultSize;     /*!< Indicates error caused by what size of access */
    Eiru_AccessTypeType AccessType;       /*!< Indicates error caused by which type of access */
    Eiru_AccessModeType AccessMode;       /*!< Indicates error caused in which mode */
    Eiru_BufferableType BufferableStatus; /*!< Indicates error bufferable or not */
    Eiru_CacheableType  CacheableStatus;  /*!< Indicates error cacheable or not */
} Eiru_SramEccErrCauseType;

/** @} end of group Eiru_Public_TypeDefinition */

/** @defgroup Eiru_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Eiru_Global_VariableDeclaration */

/** @defgroup Eiru_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      Sets the configuration structure to default values.
 *
 * @param[out] ConfigPtr: A pointer to the configuration structure.
 *
 * @return     None
 *
 * @note       The parameter EccConfig should not be passed with NULL_PTR.
 *
 */
void Eiru_GetEccDefaultConfig(Eiru_ConfigType *const ConfigPtr);

/**
 * @brief      Config SRAM ECC. SRAM ECC is enabled by default. ECC config can
 *             be changed through this function.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  ConfigPtr: points to the struct that stores the parameters.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       The parameter ConfigPtr should not be passed with NULL_PTR.
 *             If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 */
Common_ResultStatusType Eiru_Init(const Eiru_RetentionType RetentionType, const Eiru_SramType Sram,
                                  const Eiru_ConfigType *const ConfigPtr);

/**
 * @brief      Set ECC error injection address
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  EeiAddress: ECC error injection address.
 *
 * @return     None
 *
 * @note       Only bit[31:2] of the address takes affect as [1:0] are reserved.
 *             Refer to RM for more information.
 *
 */
void Eiru_SetErrInjectAddress(const Eiru_RetentionType RetentionType, const uint32 EeiAddress);

/**
 * @brief      Sram ECC read control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC read status :
 *                   - COMMON_ENABLE: Sram ECC read disable
 *                   - COMMON_DISABLE: Sram ECC read enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetReadDisable(const Eiru_RetentionType      RetentionType,
                                            const Eiru_SramType           Sram,
                                            const Common_ControlStateType NewStatus);

/**
 * @brief      Sram ECC write control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC write status:
 *                 - COMMON_ENABLE: Sram ECC write disable
 *                 - COMMON_DISABLE: Sram ECC write enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetWriteDisable(const Eiru_RetentionType      RetentionType,
                                             const Eiru_SramType           Sram,
                                             const Common_ControlStateType NewStatus);

/**
 * @brief      Sram ECC single bit control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC single bit status :
 *                 - COMMON_ENABLE: Sram ECC single bit disable
 *                 - COMMON_DISABLE: Sram ECC single bit enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetSingleBitDisable(const Eiru_RetentionType      RetentionType,
                                                 const Eiru_SramType           Sram,
                                                 const Common_ControlStateType NewStatus);

/**
 * @brief      Sram ECC multi bit control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC multi bit status :
 *                 - COMMON_ENABLE: Sram ECC multi bit disable
 *                 - COMMON_DISABLE: Sram ECC multi bit enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetMultiBitDisable(const Eiru_RetentionType      RetentionType,
                                                const Eiru_SramType           Sram,
                                                const Common_ControlStateType NewStatus);

/**
 * @brief      ECC error injection enable
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC err injection enable :
 *                 - COMMON_ENABLE: ECC err injection enable
 *                 - COMMON_DISABLE: ECC err injection disable

 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetErrInjectEnable(const Eiru_RetentionType      RetentionType,
                                                const Eiru_SramType           Sram,
                                                const Common_ControlStateType NewStatus);

/**
 * @brief      Set ECC Injection Bit
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  EccBit: set the error injection bit
 * @param[in]  EccBitMask: Mask/Unmask error injection bit
                     - EIRU_INJECTION_MASK
                     - EIRU_INJECTION_UNMASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetEccInjectBit(const Eiru_RetentionType     RetentionType,
                                             const Eiru_SramType          Sram,
                                             const Eiru_EccMaskBitType    EccBit,
                                             const Eiru_InjectionMaskType EccBitMask);

/**
 * @brief      Clear All ECC Mask Bits
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_ClearEccInjectBits(const Eiru_RetentionType RetentionType,
                                                const Eiru_SramType      Sram);

/**
 * @brief      Set ECC data injection bit
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  DataBit: set the data injection bit
 * @param[in]  DataBitMask: Mask/Unmask data injection bit
                     - EIRU_INJECTION_MASK
                     - EIRU_INJECTION_UNMASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetDataInjectBit(const Eiru_RetentionType     RetentionType,
                                              const Eiru_SramType          Sram,
                                              const Eiru_DataBitMaskType   DataBit,
                                              const Eiru_InjectionMaskType DataBitMask);

/**
 * @brief      Clear All Data Mask Bits
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_ClearDataInjectBits(const Eiru_RetentionType RetentionType,
                                                 const Eiru_SramType      Sram);

/**
 * @brief      Get SRAM ECC error cause
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[out] Cause: the cause of SRAM COMMON_ERR error will be stored in the struct
 *                    that is pointed by this parameter.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       The parameter Cause should not be passed with NULL_PTR.
 *             If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_GetSramEccErrCause(const Eiru_RetentionType        RetentionType,
                                                const Eiru_SramType             Sram,
                                                Eiru_SramEccErrCauseType *const Cause);

/**
 * @brief      Get SRAM ECC error status
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  ErrMask: select the mask of error to get :
 *               - EIRU_SRAM_ECC_ERR_SINGLEBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_MULTIBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_OVERRUN_MASK
 *               - EIRU_SRAM_ECC_ERR_ALL_MASK
 *
 * @param[out] ErrStat: pointer to store error status
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       The parameter ErrStat should not be passed with NULL_PTR.
 *             If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_GetSramEccErrStatus(const Eiru_RetentionType RetentionType,
                                                 const Eiru_SramType Sram, const uint32 ErrMask,
                                                 Common_FlagStatusType *const ErrStat);

/**
 * @brief      Clear SRAM ECC error status
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  ErrMask: select the mask of error to clear :
 *               - EIRU_SRAM_ECC_ERR_SINGLEBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_MULTIBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_ALL_MASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_ClearSramEccErrStatus(const Eiru_RetentionType RetentionType,
                                                   const Eiru_SramType Sram, const uint32 ErrMask);

/**
 * @brief      Cache error report control.
 *
 * @param[in]  NewStatus: Sram ECC multi bit status :
 *                 - COMMON_ENABLE: Cache error report disable
 *                 - COMMON_DISABLE: Cache error report enable
 *
 * @return     None
 *
 */
void Eiru_SetCacheErrReportEnable(const Common_ControlStateType NewStatus);

/**
 * @brief      Disable CACHE when a parity error occurs.
 *
 * @param[in]  NewStatus: Parity error disable cache control :
 *                 - COMMON_ENABLE: disable CACHE when a parity error occurs
 *                 - COMMON_DISABLE: CACHE works normally when a parity error occurs
 *
 * @return     None
 *
 */
void Eiru_SetDisableCacheWhenParityErr(const Common_ControlStateType NewStatus);

/**
 * @brief      Get CACHE parity error address
 *
 * @param[out] ErrAddr: pointer to store fault address
 *
 * @return     None
 *
 */
void Eiru_GetCacheParityErrAddr(uint32 *const ErrAddr);

/**
 * @brief      Get CACHE parity error status
 *
 * @param[in]  PrtErrMask: select the mask of error status to get :
 *               - EIRU_CACHE_PRT_ERR_FLAG_MASK: CACHE parity error flag
 *               - EIRU_CACHE_PRT_ERR_OVERRUN_MASK: CACHE parity error overrun
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_SET: Specific error status is set.
 * @retval     COMMON_RESET: Specific error status is not set.
 *
 */
Common_FlagStatusType Eiru_GetCacheParityErrStatus(const Eiru_CacheParityErrMaskType PrtErrMask);

/**
 * @brief      Clear CACHE parity error status
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Eiru_ClearCacheParityErrStatus(void);

/** @} end of group Eiru_Public_FunctionDeclaration */

/** @} end of group EIRU */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* EIRU_DRV_H */
