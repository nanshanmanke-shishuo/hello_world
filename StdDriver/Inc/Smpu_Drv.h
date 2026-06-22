/**************************************************************************************************/
/**
 * @file      : Smpu_Drv.h
 * @brief     : SMPU module driver header file.
 *              - Platform: Z20K144MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef SMPU_DRV_H
#define SMPU_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SMPU
 *  @{
 */

/** @defgroup  Smpu_Public_MarcoDefinition
 *  @{
 */

/** @} end of group Smpu_Public_MacroDefinition */

/** @defgroup Smpu_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief SMPU bus master type definition
 */
typedef enum
{
    SMPU_BUS_MASTER_0 = 0U, /*!< Bus master 0 */
    SMPU_BUS_MASTER_1 = 1U, /*!< Bus master 1 */
    SMPU_BUS_MASTER_2 = 2U, /*!< Bus master 2 */
    SMPU_BUS_MASTER_3 = 3U  /*!< Bus master 3 */
} Smpu_BusMasterType;

/**
 *  @brief SMPU slave port type definition
 * 
 *  @note For Z20K148MS series (including Z20K146MS), all slave ports are available
 *
 *  @note For Z20K148MB series (including Z20K146MB), only slave port 0-4 are available
 */
typedef enum
{
    SMPU_SLV_PORT_0 = 0U, /*!< Slave port 0 */
    SMPU_SLV_PORT_1 = 1U, /*!< Slave port 1 */
    SMPU_SLV_PORT_2 = 2U, /*!< Slave port 2 */
    SMPU_SLV_PORT_3 = 3U, /*!< Slave port 3 */
#if (SMPU_SLV_PORT_NUM == 6U)
    SMPU_SLV_PORT_4 = 4U, /*!< Slave port 4 */
    SMPU_SLV_PORT_5 = 5U  /*!< Slave port 5 */
#else
    SMPU_SLV_PORT_4 = 4U /*!< Slave port 4 */
#endif
} Smpu_SlavePortType;

/**
 *  @brief SMPU memory region type definition
 */
typedef enum
{
    SMPU_MEMORY_REGION_0  = 0U,  /*!< Memory region 0  */
    SMPU_MEMORY_REGION_1  = 1U,  /*!< Memory region 1  */
    SMPU_MEMORY_REGION_2  = 2U,  /*!< Memory region 2  */
    SMPU_MEMORY_REGION_3  = 3U,  /*!< Memory region 3  */
    SMPU_MEMORY_REGION_4  = 4U,  /*!< Memory region 1  */
    SMPU_MEMORY_REGION_5  = 5U,  /*!< Memory region 5  */
    SMPU_MEMORY_REGION_6  = 6U,  /*!< Memory region 6  */
    SMPU_MEMORY_REGION_7  = 7U,  /*!< Memory region 7  */
    SMPU_MEMORY_REGION_8  = 8U,  /*!< Memory region 8  */
    SMPU_MEMORY_REGION_9  = 9U,  /*!< Memory region 9  */
    SMPU_MEMORY_REGION_10 = 10U, /*!< Memory region 10 */
    SMPU_MEMORY_REGION_11 = 11U, /*!< Memory region 11 */
    SMPU_MEMORY_REGION_12 = 12U, /*!< Memory region 12 */
    SMPU_MEMORY_REGION_13 = 13U, /*!< Memory region 13 */
    SMPU_MEMORY_REGION_14 = 14U, /*!< Memory region 14 */
    SMPU_MEMORY_REGION_15 = 15U  /*!< Memory region 15 */
} Smpu_MemoryRegionType;

/**
 *  @brief SMPU slave port n error status type definition
 * 
 *  @note For Z20K148MS series (including Z20K146MS), all slave ports are available
 *
 *  @note For Z20K148MB series (including Z20K146MB), only slave port 0-4 are available
 */
typedef enum
{
    SMPU_SLV_PORT_0_ERROR = 1U,  /*!< Slave port0 access error mask in SMPU_CS */
    SMPU_SLV_PORT_1_ERROR = 2U,  /*!< Slave port1 access error mask in SMPU_CS */
    SMPU_SLV_PORT_2_ERROR = 4U,  /*!< Slave port2 access error mask in SMPU_CS */
    SMPU_SLV_PORT_3_ERROR = 8U,  /*!< Slave port3 access error mask in SMPU_CS */
#if (SMPU_SLV_PORT_NUM == 6U)
    SMPU_SLV_PORT_4_ERROR = 16U, /*!< Slave port4 access error mask in SMPU_CS */
    SMPU_SLV_PORT_5_ERROR = 32U  /*!< Slave port5 access error mask in SMPU_CS */
#else
    SMPU_SLV_PORT_4_ERROR = 16U  /*!< Slave port4 access error mask in SMPU_CS */
#endif
} Smpu_SlvPortErrorStatusType;

/**
 *  @brief SMPU access control for bus master in supervisor mode type definition
 */
typedef enum
{
    SMPU_ALL_ALLOWED        = 0U, /*!< Read/write/execute are all allowed */
    SMPU_READ_EXE_ALLOWED   = 1U, /*!< Read/execute are allowed, write is not allowed */
    SMPU_READ_WRITE_ALLOWED = 2U, /*!< Read/write are allowed, execute is not allowed */
    SMPU_SAME_WITH_USERMODE = 3U  /*!< Access control are same with user mode */
} Smpu_SupvModeAccessType;

/**
 *  @brief SMPU access type definition
 */
typedef enum
{
    SMPU_ACCESS_TYPE_INS  = 0U, /*!< Access type: instruction access */
    SMPU_ACCESS_TYPE_DATA = 1U  /*!< Access type: data access */
} Smpu_AccessErrorType;

/**
 *  @brief SMPU access mode definition
 */
typedef enum
{
    SMPU_ACCESS_MODE_USER = 0U, /*!< Access mode: user mode */
    SMPU_ACCESS_MODE_SVR  = 1U  /*!< Access mode: supervisor mode */
} Smpu_AccessModeType;

/**
 *  @brief SMPU init configure struct definition
 */
typedef struct
{
    Smpu_BusMasterType BusMaster;                 /*!< Bus master number */
    uint32 StartAddress;                          /*!< Start address protected by MRCn(n=0~15) */
    uint32 EndAddress;                            /*!< End address protected by MRCn(n=0~15) */
    Common_ControlStateType ExeAllow;             /*!< Enable/Disable execute access */
    Common_ControlStateType WriteAllow;           /*!< Enable/Disable write access */
    Common_ControlStateType ReadAllow;            /*!< Enable/Disable read access */
    Smpu_SupvModeAccessType SupervisorModeAccess; /*!< Access control for supervisor mode */
} Smpu_ConfigType;

/**
 *  @brief SMPU slave port error cause struct definition
 */
typedef struct
{
    Common_FlagStatusType ErrorCause; /*!< whether slave port is caused by writing operation
                                          - COMMON_RESET: it is caused by reading
                                          - COMMON_SET: it is caused by writing
                                          */
    Smpu_AccessModeType ErrorMode;    /*!< Indicates error caused in which mode */
    Smpu_AccessErrorType ErrorType;   /*!< Indicates error caused by which type of access */
} Smpu_ErrorDetailsType;

/** @} end of group Smpu_Public_TypeDefinition*/

/** @defgroup Smpu_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Smpu_Global_VariableDeclaration */

/** @defgroup Smpu_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Initializes the SMPU, and the following parameters could be configure: Memory region
 *             protection unit, bus master, start address, end address, execute access, write
 *             access, read access and the access control in supervisor mode.
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  SmpuConfigStruct: Pointer to a SMPU configuration structure.
 *
 * @return     None
 *
 */
void Smpu_Init(const Smpu_MemoryRegionType Region, const Smpu_ConfigType * const SmpuConfigStruct);

/**
 * @brief      Configure the range of address protected by MRCn.
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  StartAddress: Start address protected by MRCn(n=0~15).
 * @param[in]  EndAddress: End address protected by MRCn(n=0~15).
 *
 * @return     None
 *
 * @note       Memory regions address can overlap. If MRC1 is accessible and MRC2 is
 *             not in the overlapping part, then the overlapping part is accessible.
 *
 */
void Smpu_ConfigMemoryRegionRange(const Smpu_MemoryRegionType Region, const uint32 StartAddress,
                                  const uint32 EndAddress);

/**
 * @brief      Configure the execute access control of bus master for a region in user mode.
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  BusMaster: Select bus master number.
 * @param[in]  ExeAllow: Execute access control
 *                     - Enable: execute is allowed
 *                     - Disable: execute is not allowed
 *
 * @return     None
 *
 */
void Smpu_CtrlUserModeExeAllow(const Smpu_MemoryRegionType Region,
                               const Smpu_BusMasterType BusMaster,
                               const Common_ControlStateType ExeAllow);

/**
 * @brief      Configure the write access control of bus master for a region in user mode.
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  BusMaster: Select bus master number.
 * @param[in]  WriteAllow: Write access control
 *                       - Enable: write is allowed
 *                       - Disable: write is not allowed
 *
 * @return     None
 *
 */
void Smpu_CtrlUserModeWriteAllow(const Smpu_MemoryRegionType Region,
                                 const Smpu_BusMasterType BusMaster,
                                 const Common_ControlStateType WriteAllow);

/**
 * @brief      Configure the read access control of bus master for each region in user mode.
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  BusMaster: Select bus master number.
 * @param[in]  ReadAllow: Read access control
 *                      - Enable: read is allowed
 *                      - Disable: read is not allowed
 *
 * @return     None
 *
 */
void Smpu_CtrlUserModeReadAllow(const Smpu_MemoryRegionType Region,
                                const Smpu_BusMasterType BusMaster,
                                const Common_ControlStateType ReadAllow);

/**
 * @brief      Configure the write/read/execute access control for bus master in supervisor mode
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  BusMaster: Select bus master number.
 * @param[in]  ControlType: Access control types for bus master
 *              - SMPU_ALL_ALLOWED: Read/write/execute are all allowed
 *              - SMPU_READ_EXE_ALLOWED: Read/execute are allowed, write is not allowed
 *              - SMPU_READ_WRITE_ALLOWED: Read/write are allowed, execute is not allowed
 *              - SMPU_SAME_WITH_USERMODE: Access control are same with user mode
 *
 * @return     None
 *
 */
void Smpu_CtrlSupervisorModeAccess(const Smpu_MemoryRegionType Region,
                                   const Smpu_BusMasterType BusMaster,
                                   const Smpu_SupvModeAccessType ControlType);

/**
 * @brief      Global SMPU enable
 *
 * @param      None
 *
 * @return     None
 *
 */
void Smpu_Enable(void);

/**
 * @brief      Global SMPU disable
 *
 * @param      None
 *
 * @return     None
 *
 */
void Smpu_Disable(void);

/**
 * @brief      Memory region n configuration enable
 *
 * @param[in]  Region: Select memory region protect unit.
 *
 * @return     None
 *
 */
void Smpu_EnableMemoryRegion(const Smpu_MemoryRegionType Region);

/**
 * @brief      Memory region n configuration disable
 *
 * @param[in]  Region: Select memory region protect unit.
 *
 * @return     None
 *
 */
void Smpu_DisableMemoryRegion(const Smpu_MemoryRegionType Region);

/**
 * @brief      Record whether the error was detected by appointed memory region protect unit or not.
 *
 * @param[in]  SlavePort: Select slave port type: SMPU_SLV_PORT_0, SMPU_SLV_PORT_1, SMPU_SLV_PORT_2.
 * @param[in]  Region: Select memory region protect unit.
 *
 * @return     Error status
 * @retval     SET: Error was detected by this memory region protect unit
 * @retval     RESET: No error was detected by this memory region protect unit
 *
 * @note       This function detected a MRC.
 */
Common_FlagStatusType Smpu_GetMrcErrorStatus(const Smpu_SlavePortType SlavePort,
                                             const Smpu_MemoryRegionType Region);

/**
 * @brief      Record the error was detected by which MRC in slave port
 *
 * @param[in]  SlavePort: Select slave port type: SMPU_SLV_PORT_0, SMPU_SLV_PORT_1, SMPU_SLV_PORT_2.
 *
 * @return     Error detected by MRCn number.(n = 0~15)
 *             (Bit n corresponds to MRCn, and bit n set 1 when error occurs in MRCn.
 *              If there is an error, a return value of 0 means an undefined default protected area
 *              has been accessed)
 *
 */
uint32 Smpu_GetErrorMrcId(const Smpu_SlavePortType SlavePort);

/**
 * @brief      Get the bus master that caused the access error.
 *
 * @param[in]  SlavePort: Select slave port type
 *
 * @return     Error master number:
 * @retval     0: bus master0 caused the access error
 * @retval     1: bus master1 caused the access error
 * @retval     2: bus master2 caused the access error
 * @retval     3: bus master3 caused the access error
 *
 */
uint32 Smpu_GetAccessErrorMasterId(const Smpu_SlavePortType SlavePort);

/**
 * @brief         Get access error details: caused by which operation, caused in which mode and
 * caused by accessing with type of data.
 *
 * @param[in]     SlavePort: Select slave port type
 * @param[inout]  ErrorDetails: Save the details of the error
 *
 * @return        None
 *
 */
void Smpu_GetAccessErrorDetails(const Smpu_SlavePortType SlavePort,
                                Smpu_ErrorDetailsType * const ErrorDetails);

/**
 * @brief      Get slave port n error address.
 *
 * @param[in]  SlavePort: Select slave port type
 *
 * @return     Slave port n error address
 *
 */
uint32 Smpu_GetSlavePortErrorAddress(const Smpu_SlavePortType SlavePort);

/**
 * @brief      Get slave port n error status.
 *
 * @param[in]  ErrorMask: slave port n error type mask
 *
 * @return     Selected slave port error status
 * @retval     SET: slave port n access error occurred.
 * @retval     RESET: slave port n access error didn't occur.
 *
 */
Common_FlagStatusType Smpu_GetSlavePortErrorStatus(const Smpu_SlvPortErrorStatusType ErrorMask);

/**
 * @brief      Clear slave port n error status.
 *
 * @param[in]  ErrorMask: slave port n error type mask
 *
 * @return     None
 *
 */
void Smpu_ClearSlavePortErrorStatus(const Smpu_SlvPortErrorStatusType ErrorMask);

/** @} end of group Smpu_Public_FunctionDeclaration */

/** @} end of group SMPU */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* SMPU_DRV_H */
