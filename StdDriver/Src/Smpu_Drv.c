/**************************************************************************************************/
/**
 * @file      : Smpu_Drv.c
 * @brief     : SMPU module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Smpu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SMPU
 *  @{
 */

/** @defgroup Smpu_Private_MacroDefinition
 *  @{
 */

#define SMPU_GE_BIT_POSITION (8U) /* SMPU Global Enable Bit Position */
#define SMPU_MRC_MST_UW_OFFSET                                                                     \
    (0x01U) /* SMPU MRC Write Access Control Offset of Master n in User Mode */
#define SMPU_MRC_MST_UR_OFFSET                                                                     \
    (0x02U) /* SMPU MRC Read Access Control Offset of Master n in User Mode */
#define SMPU_MRC_MST_SM_OFFSET                                                                     \
    (0x03U) /* SMPU MRC Access Control Offset of Master n in Supervisor Mode */
#define SMPU_ADDR_OFFSET    (0x05U)  /* SMPU START/END ADDRESS Configuration Offset */
#define SMPU_MRC_MST_OFFSET (0x06U)  /* SMPU MRC Offset of Master */
#define SMPU_SLV_ERR        (0x3FU)  /* SMPU Slave Access Error Captured Bit */
#define SMPU_MRC_MST_ACC    (0x01FU) /* SMPU Master Access Control Configuration Bit */

/** @} end of group Smpu_Private_MacroDefinition*/

/** @defgroup Smpu_Private_TypeDefinition
 *  @{
 */

/** @} end of group Smpu_Private_TypeDefinition */

/** @defgroup Smpu_Global_VariableDefinition
 *  @{
 */

/** @} end of group Smpu_Global_VariableDefinition */

/** @defgroup Smpu_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief SMPU Register address array
 */
static Reg_Smpu_BfType * const Smpu_RegBfPtr = (Reg_Smpu_BfType *)SMPU_BASE_ADDR;
static Reg_Smpu_WType * const Smpu_RegWPtr   = (Reg_Smpu_WType *)SMPU_BASE_ADDR;

/** @} end of group Smpu_Private_VariableDefinition */

/** @defgroup Smpu_Private_FunctionDeclaration
 *  @{
 */

/** @} end of group Smpu_Private_FunctionDeclaration */

/** @defgroup Smpu_Private_FunctionDefinition
 *  @{
 */

/** @} end of group Smpu_Private_FunctionDefinition */

/** @defgroup Smpu_Public_FunctionDefinition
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
void Smpu_Init(const Smpu_MemoryRegionType Region, const Smpu_ConfigType * const SmpuConfigStruct)
{
    uint32 RegVal;
    COMMON_ASSERT(SmpuConfigStruct != NULL_PTR);

    Smpu_RegBfPtr->SMPU_MRC[Region].W0.SADDR  = SmpuConfigStruct->StartAddress >> SMPU_ADDR_OFFSET;
    Smpu_RegBfPtr->SMPU_MRC[Region].W1.EADDR  = SmpuConfigStruct->EndAddress >> SMPU_ADDR_OFFSET;
    RegVal                                    = Smpu_RegWPtr->SMPU_MRC[Region].W2;
    RegVal                                   &= ~(uint32)(SMPU_MRC_MST_ACC
                        << ((uint32)(SmpuConfigStruct->BusMaster) * SMPU_MRC_MST_OFFSET));
    RegVal                                   |= ((uint32)(SmpuConfigStruct->ExeAllow)
               << ((uint32)(SmpuConfigStruct->BusMaster) * SMPU_MRC_MST_OFFSET));
    RegVal                                   |= ((uint32)(SmpuConfigStruct->WriteAllow)
               << (((uint32)(SmpuConfigStruct->BusMaster) * SMPU_MRC_MST_OFFSET) +
                   SMPU_MRC_MST_UW_OFFSET));
    RegVal                                   |= ((uint32)(SmpuConfigStruct->ReadAllow)
               << (((uint32)(SmpuConfigStruct->BusMaster) * SMPU_MRC_MST_OFFSET) +
                   SMPU_MRC_MST_UR_OFFSET));
    RegVal                                   |= ((uint32)(SmpuConfigStruct->SupervisorModeAccess)
               << (((uint32)(SmpuConfigStruct->BusMaster) * SMPU_MRC_MST_OFFSET) +
                   SMPU_MRC_MST_SM_OFFSET));
    Smpu_RegWPtr->SMPU_MRC[Region].W2         = RegVal;
}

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
                                  const uint32 EndAddress)
{
    Smpu_RegBfPtr->SMPU_MRC[Region].W0.SADDR = StartAddress >> SMPU_ADDR_OFFSET;
    Smpu_RegBfPtr->SMPU_MRC[Region].W1.EADDR = EndAddress >> SMPU_ADDR_OFFSET;
}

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
                               const Common_ControlStateType ExeAllow)
{
    uint32 Offset;
    Offset = (uint32)BusMaster;
    Offset = Offset * SMPU_MRC_MST_OFFSET;
    if (COMMON_DISABLE == ExeAllow)
    {
        Smpu_RegWPtr->SMPU_MRC[Region].W2 &= ~((uint32)0x01U << Offset);
    }
    else
    {
        Smpu_RegWPtr->SMPU_MRC[Region].W2 |= ((uint32)0x01U << Offset);
    }
}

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
                                 const Common_ControlStateType WriteAllow)
{
    uint32 Offset;
    Offset = (uint32)BusMaster * SMPU_MRC_MST_OFFSET;
    Offset = Offset + SMPU_MRC_MST_UW_OFFSET;
    if (COMMON_DISABLE == WriteAllow)
    {
        Smpu_RegWPtr->SMPU_MRC[Region].W2 &= ~((uint32)0x01U << Offset);
    }
    else
    {
        Smpu_RegWPtr->SMPU_MRC[Region].W2 |= ((uint32)0x01U << Offset);
    }
}

/**
 * @brief      Configure the read access control of bus master for each region in user mode.
 *
 * @param[in]  Region: Select memory region protect unit.
 * @param[in]  BusMaster: Select bus master number.
 * @param[in]  ReadAllow: Read access control
 *                      - Enable: read is allowed
 *                      - Disable: read is not allowed
 * @return     None
 *
 */
void Smpu_CtrlUserModeReadAllow(const Smpu_MemoryRegionType Region,
                                const Smpu_BusMasterType BusMaster,
                                const Common_ControlStateType ReadAllow)
{
    uint32 Offset;
    Offset = (uint32)BusMaster * SMPU_MRC_MST_OFFSET;
    Offset = Offset + SMPU_MRC_MST_UR_OFFSET;
    if (COMMON_DISABLE == ReadAllow)
    {
        Smpu_RegWPtr->SMPU_MRC[Region].W2 &= ~((uint32)0x01U << Offset);
    }
    else
    {
        Smpu_RegWPtr->SMPU_MRC[Region].W2 |= ((uint32)0x01U << Offset);
    }
}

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
                                   const Smpu_SupvModeAccessType ControlType)
{
    uint32 Offset;
    uint32 RegVal;
    Offset                             = (uint32)BusMaster * SMPU_MRC_MST_OFFSET;
    Offset                             = Offset + SMPU_MRC_MST_SM_OFFSET;
    RegVal                             = Smpu_RegWPtr->SMPU_MRC[Region].W2;
    RegVal                            &= ~((uint32)SMPU_MRC_MST_SM_OFFSET << Offset);
    RegVal                            |= (((uint32)ControlType & SMPU_MRC_MST_SM_OFFSET) << Offset);
    Smpu_RegWPtr->SMPU_MRC[Region].W2  = RegVal;
}

/**
 * @brief      Global SMPU enable
 *
 * @param      None
 *
 * @return     None
 *
 */
void Smpu_Enable(void)
{
    Smpu_RegWPtr->SMPU_CS = (1UL << SMPU_GE_BIT_POSITION);
}

/**
 * @brief      Global SMPU disable
 *
 * @param      None
 *
 * @return     None
 *
 */
void Smpu_Disable(void)
{
    Smpu_RegWPtr->SMPU_CS = 0U;
}

/**
 * @brief      Memory region n configuration enable
 *
 * @param[in]  Region: Select memory region protect unit.
 *
 * @return     None
 *
 */
void Smpu_EnableMemoryRegion(const Smpu_MemoryRegionType Region)
{
    Smpu_RegBfPtr->SMPU_MRC[Region].W3.EN = 1U;
}

/**
 * @brief      Memory region n configuration disable
 *
 * @param[in]  Region: Select memory region protect unit.
 *
 * @return     None
 *
 */
void Smpu_DisableMemoryRegion(const Smpu_MemoryRegionType Region)
{
    Smpu_RegBfPtr->SMPU_MRC[Region].W3.EN = 0U;
}

/**
 * @brief      Record whether the error was detected by appointed memory region protect unit or not.
 *
 * @param[in]  SlavePort: Select slave port type
 * @param[in]  Region: Select memory region protect unit.
 *
 * @return     Error status
 * @retval     SET: Error detected by this memory region protect unit
 * @retval     RESET: No error detected by this memory region protect unit
 *
 * @note       This function detected a MRC.
 */
Common_FlagStatusType Smpu_GetMrcErrorStatus(const Smpu_SlavePortType SlavePort,
                                             const Smpu_MemoryRegionType Region)
{
    uint32 MrcStatus = Smpu_RegBfPtr->SMPU_S_EMRC[SlavePort].EMRC;
    MrcStatus        = ((MrcStatus & (uint32)(0x01U << (uint32)Region)) >> (uint32)Region);
    return (Common_FlagStatusType)MrcStatus;
}

/**
 * @brief      Record the error was detected by which MRC in slave port
 *
 * @param[in]  SlavePort: Select slave port type
 *
 * @return     Error was detected by MRCn number.(n = 0~15)
 *             (Bit n corresponds to MRCn, and bit n set 1 when error occurs in MRCn.
 *              If there is an error, a return value of 0 means an undefined default protected area
 *              has been accessed)
 *
 */
uint32 Smpu_GetErrorMrcId(const Smpu_SlavePortType SlavePort)
{
    return Smpu_RegBfPtr->SMPU_S_EMRC[SlavePort].EMRC;
}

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
uint32 Smpu_GetAccessErrorMasterId(const Smpu_SlavePortType SlavePort)
{
    return (uint32)Smpu_RegBfPtr->SMPU_S_ES[SlavePort].EMN;
}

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
                                Smpu_ErrorDetailsType * const ErrorDetails)
{
    COMMON_ASSERT(ErrorDetails != NULL_PTR);
    ErrorDetails->ErrorCause =
        ((uint32)Smpu_RegBfPtr->SMPU_S_ES[SlavePort].ERW != 0U) ? COMMON_SET : COMMON_RESET;
    ErrorDetails->ErrorMode = ((uint32)Smpu_RegBfPtr->SMPU_S_ES[SlavePort].EUS == 0U) ?
                                  SMPU_ACCESS_MODE_USER :
                                  SMPU_ACCESS_MODE_SVR;
    ErrorDetails->ErrorType = ((uint32)Smpu_RegBfPtr->SMPU_S_ES[SlavePort].EATTR == 0U) ?
                                  SMPU_ACCESS_TYPE_INS :
                                  SMPU_ACCESS_TYPE_DATA;
}

/**
 * @brief      Get slave port n error address.
 *
 * @param[in]  SlavePort: Select slave port type
 *
 * @return     Slave port n error address
 *
 */
uint32 Smpu_GetSlavePortErrorAddress(const Smpu_SlavePortType SlavePort)
{
    return Smpu_RegWPtr->SMPU_S_EA[SlavePort];
}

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
Common_FlagStatusType Smpu_GetSlavePortErrorStatus(const Smpu_SlvPortErrorStatusType ErrorMask)
{
    Common_FlagStatusType BitStatus;

    if (0U == ((Smpu_RegWPtr->SMPU_CS) & (uint32)ErrorMask))
    {
        BitStatus = COMMON_RESET;
    }
    else
    {
        BitStatus = COMMON_SET;
    }

    return BitStatus;
}

/**
 * @brief      Clear slave port n error status.
 *
 * @param[in]  ErrorMask: slave port n error type mask
 *
 * @return     None
 *
 */
void Smpu_ClearSlavePortErrorStatus(const Smpu_SlvPortErrorStatusType ErrorMask)
{
    uint32 RegVal          = Smpu_RegWPtr->SMPU_CS;
    RegVal                &= ~(uint32)(SMPU_SLV_ERR);
    RegVal                 = RegVal | (uint32)ErrorMask;
    Smpu_RegWPtr->SMPU_CS  = RegVal;
}

/** @} end of group Smpu_Public_FunctionDefinition */

/** @} end of group SMPU */

/** @} end of group Z20K148MS_Peripheral_Driver */
