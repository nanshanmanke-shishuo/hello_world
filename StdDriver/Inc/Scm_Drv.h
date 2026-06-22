/**************************************************************************************************/
/**
 * @file      : Scm_Drv.h
 * @brief     : SCM module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SCM_DRV_H
#define SCM_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SCM
 *  @{
 */

/** @defgroup Scm_Public_MacroDefinition
 *  @{
 */

/** @} end of Scm_Public_MacroDefinition */

/** @defgroup Scm_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief SCM interrupt type definition
 */
typedef enum
{
    SCM_CACHE_WBE_INT = 0U,      /*!< Cache write buffer error interrupt */
    SCM_CACHE_BE_INT = 1U,       /*!< Cache buffer error interrupt */
    SCM_FPU_INEXACT_INT = 2U,    /*!< FPU inexat interrupt */
    SCM_FPU_OVERFLOW_INT = 3U,   /*!< FPU overflow interrupt */
    SCM_FPU_UNDERFLOW_INT = 4U,  /*!< FPU underflow interrupt */
    SCM_FPU_INVALIDOP_INT = 5U,  /*!< FPU invalidop interrupt */
    SCM_FPU_DIVZERO_INT = 6U,    /*!< FPU divzero interrupt */
    SCM_FPU_DENORMALIN_INT = 7U, /*!< FPU denormalin interrupt */
    SCM_INT_ALL = 8U             /*!< All  interrupt */
} Scm_IntType;

/**
 *  @brief SCM software trigger type definition
 */
typedef enum
{
    SCM_SWTRIG0 = 0U, /*!< SWTRIG0 */
    SCM_SWTRIG1 = 1U, /*!< SWTRIG1 */
    SCM_SWTRIG2 = 2U, /*!< SWTRIG2 */
    SCM_SWTRIG3 = 3U  /*!< SWTRIG3 */
} Scm_SwTrigType;

/**
 *  @brief SRAM type definition
 */
typedef enum
{
    SCM_SRAML_TYPE = 0U, /*!< SRAML */
    SCM_SRAMU_TYPE = 1U, /*!< SRAMU */
    SCM_SRAMR_TYPE = 2U, /*!< SRAM retention */
    SCM_SRAMC_TYPE = 3U  /*!< cache SRAM */
} Scm_SramType;

/**
 *  @brief ADC channel mux select type definition
 */
typedef enum
{
    SCM_ADC1_CH14_MUX_PTB0_TYPE = 0U,  /*!< adc1 channel 14 mux select PTB0 */
    SCM_ADC1_CH14_MUX_PTB15_TYPE = 1U, /*!< adc1 channel 14 mux select PTB0 */
    SCM_ADC1_CH15_MUX_PTB1_TYPE = 2U,  /*!< adc1 channel 15 mux select PTB1 */
    SCM_ADC1_CH15_MUX_PTB16_TYPE = 3U  /*!< adc1 channel 15 mux select PTB16 */
} Scm_AdcChannelMuxType;

/**
 *  @brief Program Flash Size definition
 */
typedef enum
{
    SCM_PFSIZE512K_TYPE = 0U, /*!< Program flash0 512K, program flash1 512K */
    SCM_PFSIZE1M_TYPE   = 1U  /*!< Program flash0 1M, program flash1 1M */
} Scm_ProgramFlashSizeType;

/**
 *  @brief RAM Size definition
 */
typedef enum
{
    SCM_SRAMSIZE0_TYPE = 0U, /*!< sraml 0K, sramu 64K */
    SCM_SRAMSIZE1_TYPE = 1U, /*!< sraml 128K, sramu 64K */
    SCM_SRAMSIZE2_TYPE = 2U, /*!< sraml 0K, sramu 128K */
    SCM_SRAMSIZE3_TYPE = 3U  /*!< sraml 128K, sramu 128K */
} Scm_SramSizeType;

/**
 *  @brief Cache Size definition
 */
typedef enum
{
    SCM_CACHESIZE4K_TYPE = 0U,  /*!< 4K */
    SCM_CACHESIZE8K_TYPE = 1U,  /*!< 8K */
    SCM_CACHESIZE16K_TYPE = 2U, /*!< 16K */
    SCM_CACHESIZE32K_TYPE = 3U  /*!< 32K */
} Scm_CacheSizeType;

/**
 *  @brief Unique Identification definition
 */
typedef enum
{
    SCM_UNIQUE0_TYPE = 0U, /*!< UID_31_0 */
    SCM_UNIQUE1_TYPE = 1U, /*!< UID_63_32 */
    SCM_UNIQUE2_TYPE = 2U, /*!< UID_95_64 */
    SCM_UNIQUE3_TYPE = 3U  /*!< UID_127_96 */
} Scm_UniqueIdType;

/**
 *  @brief CPU mode type definition
 */
typedef enum
{
    SCM_USER_MODE = 0U, /*!< User mode */
    SCM_SUPV_MODE = 1U  /*!< Supervisor mode */
} Scm_CpuModeType;

/**
 *  @brief BUS access size type definition
 */
typedef enum
{
    SCM_ACC_SIZE_NO = 0U,  /*!< No access */
    SCM_ACC_SIZE_8B = 1U,  /*!< 8-bit access */
    SCM_ACC_SIZE_16B = 2U, /*!< 16-bit access */
    SCM_ACC_SIZE_32B = 3U  /*!< 32-bit access */
} Scm_AccessSizeType;

/**
 *  @brief BUS master type definition
 */
typedef enum
{
    SCM_MASTER_CPU = 0U,   /*!< CPU */
    SCM_MASTER_DEBUG = 1U, /*!< Debug */
    SCM_MASTER_DMA = 2U    /*!< DMA */
} Scm_MasterType;

/**
 *  @brief Cache bit error information
 */
typedef struct
{
    Scm_CpuModeType    CpuMode;    /* CPU mode when cache bit error happened. */
    Scm_AccessSizeType AccessSize; /* BUS access size when cache bit error happened. */
    Scm_MasterType     Master;     /* BUS master when cache bit error happened. */
} Scm_CacheBeInfoType;

/**
 *  @brief SCM device ID struct definition
 */
typedef struct
{
    uint8 PackageId;   /*!< Package ID*/
    uint8 FeatureId;   /*!< Feature ID*/
    uint8 RevisionId;  /*!< Revision ID*/
    uint8 FamilyId;    /*!< Family ID*/
    uint8 SubFamilyId; /*!< Sub Family ID*/
    uint8 SeriesId;    /*!< Series ID*/
    uint8 MemSizeId;   /*!< Memory size ID*/
} Scm_DeviceIdType;
/** @} end of group Scm_Public_TypeDefinition */

/** @defgroup Scm_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Scm_Global_VariableDeclaration */

/** @defgroup Scm_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      Mask/Unmask specified interrupt type.
 *
 * @param[in]  IntType:  Specified interrupt type.
 *             - SCM_CACHE_WBE_INT
 *             - SCM_CACHE_BE_INT
 *             - SCM_FPU_INEXACT_INT
 *             - SCM_FPU_OVERFLOW_INT
 *             - SCM_FPU_UNDERFLOW_INT
 *             - SCM_FPU_INVALIDOP_INT
 *             - SCM_FPU_DIVZERO_INT
 *             - SCM_FPU_DENORMALIN_INT
 *             - SCM_INT_ALL
 * @param[in]  IntMask:  Interrupt mask/unmask type.
 *             - COMMON_MASK: 1
 *             - COMMON_UNMASK: 0
 *
 * @return none.
 *
 */
void Scm_IntMask(const Scm_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Install interrupt callback function
 *
 * @param[in]  IntType: select interrupt type. SCM_INT_ALL is invalid.
 *             - SCM_CACHE_WBE_INT
 *             - SCM_CACHE_BE_INT
 *             - SCM_FPU_INEXACT_INT
 *             - SCM_FPU_OVERFLOW_INT
 *             - SCM_FPU_UNDERFLOW_INT
 *             - SCM_FPU_INVALIDOP_INT
 *             - SCM_FPU_DIVZERO_INT
 *             - SCM_FPU_DENORMALIN_INT
 * @param[in]  CbFunPtr  : callback function pointer
 *
 * @return     None
 *
 */
void Scm_InstallCallBackFunc(const Scm_IntType IntType, Isr_CbFuncType *const CbFunPtr);

/**
 * @brief      Software trigger To TMU
 *
 * @param[in]  SwTrigType: software trigger type
                        - SCM_SWTRIG0
                        - SCM_SWTRIG1
                        - SCM_SWTRIG2
                        - SCM_SWTRIG3
 *
 * @return     None
 *
 */
void Scm_SwTrig(const Scm_SwTrigType SwTrigType);

/**
 * @brief      Clear software trigger to TMU
 *
 * @param[in]  SwTrigType: software trigger type
                        - SCM_SWTRIG0
                        - SCM_SWTRIG1
                        - SCM_SWTRIG2
                        - SCM_SWTRIG3
 *
 * @return     None
 *
 */
void Scm_ClearSwTrig(const Scm_SwTrigType SwTrigType);

/**
 * @brief      Set Xbar master priority
 *
 * @param[in]  PriorityType: Xbar master priority type
 *                  - COMMON_ENABLE  round robin, the master last has the lowest priority.
 *                  - COMMON_DISABLE fixed priority, DMA>CPU.
 *
 * @return     None
 *
 */
void Scm_SetXbarMasterPriority(const Common_ControlStateType PriorityType);

/**
 * @brief      Cache Enablement
 *
 * @param[in]  CacheCtrl: Disable or enable cache
 *                     - COMMON_DISABLE
 *                     - COMMON_ENABLE
 *
 * @return     None
 * @note       If cache is enabled, cache parity miss will be enabled.
 *             If cache is disabled, cache parity miss will be disabled.
 *             It is recommended to clear cache SRAM before enabling cache.
 *
 *
 */
void Scm_EnableCache(const Common_ControlStateType CacheCtrl);

/**
 * @brief      Cache Parity Fault Enablement
 *
 * @param[in]  ParityFaultCtrl: Disable or enable parity fault
 *                     - COMMON_DISABLE
 *                     - COMMON_ENABLE
 *
 * @return     None
 *
 */
void Scm_EnableParityFault(const Common_ControlStateType ParityFaultCtrl);

/**
 * @brief      Cache Parity Miss Enablement
 *
 * @param[in]  ParityMissCtrl: Disable or enable parity miss
 *                     - COMMON_DISABLE
 *                     - COMMON_ENABLE
 *
 * @return     None
 *
 */
void Scm_EnableParityMiss(const Common_ControlStateType ParityMissCtrl);

/**
 * @brief      Clear Cache
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Scm_ClearCache(void);

/**
 * @brief      Set TIM2 channel1 input source selection
 *
 * @param[in]  SelectionType: TIM2 channel1 input source selection type
 *                     - COMMON_DISABLE TIM2_CH1 is default.
 *                     - COMMON_ENABLE  TIM2_CH1 is from XOR (TIM2 CH0, TIM2 CH1, TIM1 CH1).
 *
 * @return     None
 *
 */
void Scm_SetTim2Ch1Selection(const Common_ControlStateType SelectionType);

#if defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS)
/**
 * @brief      ADC channel mux selection
 *
 * @param[in]  ChMuxType: Channel select mux type
 *                     - SCM_ADC1_CH14_MUX_PTB0_TYPE
 *                     - SCM_ADC1_CH14_MUX_PTB15_TYPE
 *                     - SCM_ADC1_CH15_MUX_PTB1_TYPE
 *                     - SCM_ADC1_CH15_MUX_PTB16_TYPE
 *
 * @return     None
 *
 */
void Scm_SelectAdcChannelMux(const Scm_AdcChannelMuxType ChMuxType);
#endif
/**
 * @brief      SRAM init enable control function
 *
 * @param[in]  Cmd:  SRAM init enable
 *                   - COMMON_ENABLE
 *                   - COMMON_DISABLE
 *
 * @return     None
 *
 */
void Scm_EnableSramInit(const Common_ControlStateType Cmd);

/**
 * @brief      SRAM Init Trig Function
 *
 * @param[in]  SramType:  SRAM type
 *                   - SCM_SRAML_TYPE
 *                   - SCM_SRAMU_TYPE
 *                   - SCM_SRAMR_TYPE
 *                   - SCM_SRAMC_TYPE
 *
 * @return     status
 *                   - COMMON_ERR - some error.
 *                   - COMMON_SUCC - successful
 * @note       It is recommended to disable cache before triggering SRAM initialization of cache
 * SRAM, or hard fault will happen.
 */
Common_ResultStatusType Scm_TrigSramInit(const Scm_SramType SramType);

/**
 * @brief      Get cache bit error information when bit error happens.
 *
 * @param[in]  BeInfo: Pointer to cache bit error information.
 *
 * @return none
 *
 */
void Scm_GetCacheBeInfo(Scm_CacheBeInfoType *const BeInfo);

/**
 * @brief      Get FPU availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: FPU is not available
 *                   COMMON_SET: FPU is available
 *
 */
Common_FlagStatusType Scm_GetFpuAvailability(void);

/**
 * @brief      Get cache availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: Cache is not available
 *                   COMMON_SET: Cache is available
 *
 */
Common_FlagStatusType Scm_GetCacheAvailability(void);

/**
 * @brief      Get MPU availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: MPU is not available
 *                   COMMON_SET: MPU is available
 *
 */
Common_FlagStatusType Scm_GetMpuAvailability(void);

/**
 * @brief      Get Program Flash Size
 *
 * @param[in]  None
 *
 * @return     Program Flash Size
 *
 */
Scm_ProgramFlashSizeType Scm_GetProgramFlashSize(void);

/**
 * @brief      Get SRAM Size
 *
 * @param[in]  None
 *
 * @return     SRAM size
 *
 */
Scm_SramSizeType Scm_GetSramSize(void);

/**
 * @brief      Get Cache Size
 *
 * @param[in]  None
 *
 * @return     Cache Size
 *
 */
Scm_CacheSizeType Scm_GetCacheSize(void);

/**
 * @brief      Get Device ID
 *
 * @param[in]  none
 *
 * @return     Device ID
 *
 */
Scm_DeviceIdType Scm_GetDeviceId(void);

/**
 * @brief      Get Unique Identification 0
 *
 * @param[in]  IdType : Unique ID type
 *                   - SCM_UNIQUE0_TYPE
 *                   - SCM_UNIQUE1_TYPE
 *                   - SCM_UNIQUE2_TYPE
 *                   - SCM_UNIQUE3_TYPE
 *
 * @return     Unique IDx
 *
 */
uint32 Scm_GetUniqueId(const Scm_UniqueIdType IdType);

/**
 * @brief      Set boot from SRAMU enable/disable
 *
 * @param[in]  ControlState: Disable or enable boot from SRAMU
 *                  - COMMON_ENABLE  boot from SRAMU
 *                  - COMMON_DISABLE  boot from flash
 *
 * @return     None
 *
 */
void Scm_SetBootFromSramu(const Common_ControlStateType ControlState);

/**
 * @brief      Get ZHXKey availability
 *
 * @param[in]  None
 *
 * @return     Common_FlagStatusType:
 *                   COMMON_RESET: ZHXKey is not available
 *                   COMMON_SET: ZHXKey is available
 *
 */
Common_FlagStatusType Scm_GetZHXKeyAvailability(void);

/**
 * @brief      Get Sram ECC state.
 *
 * @param[in]  SramType: select which SRAM to config:
 *                    - SCM_SRAML_TYPE
 *                    - SCM_SRAMU_TYPE
 *
 * @return     Sram ECC status :
 *                 - COMMON_ENABLE: Sram ECC enable
 *                 - COMMON_DISABLE: Sram ECC disable
 *
 */
Common_ControlStateType Scm_GetSramEccState(const Scm_SramType SramType);

/** @} end of group Scm_Public_FunctionDeclaration */

/** @} end of group SCM */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* SCM_DRV_H */
