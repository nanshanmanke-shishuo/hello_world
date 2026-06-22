/**************************************************************************************************/
/**
 * @file      : Common_Drv.h
 * @brief     : COMMON module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup COMMON
 *  @{
 */

/** @defgroup Common_Private_MacroDefinition
 * @{
 */
#define COMMON_MVFR0_SINGLE_PRECISION_MASK  ((uint32)0x0FU)
#define COMMON_MVFR0_SINGLE_PRECISION_POS   (0x04U)
#define COMMON_MVFR0_DOUBLE_PRECISION_MASK  ((uint32)0x0FU)
#define COMMON_MVFR0_DOUBLE_PRECISION_POS   (0x08U)
#define COMMON_MVFR0_SINGLE_PRECISION_VALUE (0x020U)

#define COMMON_ARRAY_BYTE_OFFSET0 (0x00U)
#define COMMON_ARRAY_BYTE_OFFSET1 (0x01U)
#define COMMON_ARRAY_BYTE_1_POS   (0x08U)
#define COMMON_ARRAY_BYTE_OFFSET2 (0x02U)
#define COMMON_ARRAY_BYTE_2_POS   (0x10U)
#define COMMON_ARRAY_BYTE_OFFSET3 (0x03U)
#define COMMON_ARRAY_BYTE_3_POS   (0x18U)

#define COMMON_AIRCR_VECTKEY_WRITE_VALUE ((uint32)0x05FAU)
#define COMMON_AIRCR_VECTKEY_POS         (0x10U)
#define COMMON_AIRCR_PRIGROUP_MASK       ((uint32)0x07U)
#define COMMON_AIRCR_PRIGROUP_POS        (0x08U)
#define COMMON_AIRCR_SYSRESETREQ_MASK    ((uint32)0x01U)
#define COMMON_AIRCR_SYSRESETREQ_POS     (0x02U)

/** @} end of Common_Private_MacroDefinition */

/** @defgroup Common_Private_TypeDefinition
 * @{
 */

/** @} end of group Common_Private_TypeDefinition */

/** @defgroup Common_Private_VariableDefinition
 *  @{
 */

/** @} end of group Common_Private_VariableDefinition */

/** @defgroup Common_Global_VariableDefinition
 * @{
 */

/**
 *  @brief COMMON Register address array
 */
static Z20_MPUType *const Z20MpuRegPtr = (Z20_MPUType *)Z20_MPU_BASE;

/** @} end of group Common_Global_VariableDefinition */

/** @defgroup Common_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE void Common_SetControl(const uint32 Value);
/** @} end of group Common_Private_FunctionDeclaration */

/** @defgroup Common_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief      Set the CONTROL register.
 *
 * @param[in]  Value: Control value
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_SetControl(const uint32 Value)
{
    ASMV_KEYWORD("MSR CONTROL, %0" : : "r"(Value));
    (void)Value;
}
/** @} end of group Common_Private_FunctionDefinition */

/** @defgroup Common_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Delay for some cycles
 *
 * @param[in]  DelayCount: the cycles to delay
 *
 * @return     None
 *
 */
void Common_Delay(const uint32 DelayCount)
{
    volatile uint32 Count = 0U;

    while (Count < DelayCount)
    {
        Count++;
    }
}

/**
 * @brief      Convert 4 byte into a word. The first byte is the lowest byte in
 *             the word(little end).
 *
 * @param[in]  Bytes: it points to an array with 4 bytes.
 *
 * @return     Result: Word value
 *
 */
uint32 Common_ConvertBytesToWord(uint8 const Bytes[COMMON_ARRAY_LEN_4])
{
    volatile uint32 Result;

    Result = Bytes[COMMON_ARRAY_BYTE_OFFSET0] |
             ((uint32)Bytes[COMMON_ARRAY_BYTE_OFFSET1] << COMMON_ARRAY_BYTE_1_POS) |
             ((uint32)Bytes[COMMON_ARRAY_BYTE_OFFSET2] << COMMON_ARRAY_BYTE_2_POS) |
             ((uint32)Bytes[COMMON_ARRAY_BYTE_OFFSET3] << COMMON_ARRAY_BYTE_3_POS);

    return (Result);
}

/**
 * @brief      Software system reset.
 *
 * @param[in]  None.
 *
 * @return     None.
 *
 * @note       The AIRCR register operated in the function is Application Interrupt and Reset
 *             Control Register. This register is used for priority grouping and automatic reset
 *             control
 *
 */
void Common_SwResetSystem(void)
{
    static Z20_SCBType *const Z20ScbRegPtr = (Z20_SCBType *)Z20_SCB_BASE;
    const uint32              tmp = Z20ScbRegPtr->AIRCR;
    /* Ensure completion of memory access before reset config*/
    Common_Dsb();

    Z20ScbRegPtr->AIRCR =
        (uint32)((uint32)(COMMON_AIRCR_VECTKEY_WRITE_VALUE << COMMON_AIRCR_VECTKEY_POS) |
                 ((uint32)(tmp & (COMMON_AIRCR_PRIGROUP_MASK << COMMON_AIRCR_PRIGROUP_POS))) |
                 ((uint32)(COMMON_AIRCR_SYSRESETREQ_MASK << COMMON_AIRCR_SYSRESETREQ_POS)));
    /* Ensure completion of memory access */
    Common_Dsb();

    /* wait for reset */
    while (TRUE)
    {
        Common_Nop();
    }
}

/**
 * @brief      Config privileged mode in CONTROL register.
 *
 * @param[in]  Mode:
 *             0:   privileged
 *             1:   unprivileged
 *
 * @return     None.
 *
 * @note       The CONTROL register defines the stack pointer selection (main stack pointer/process
 *             stack pointer).Thread mode access level (privileged/non-privileged). In addition, for
 *             the Cortex-M4 processor with a floating point unit, there is a bit in the CONTROL
 *             register that indicates whether the current context (the code being executed) uses
 *             the floating point unit.
 *
 */
void Common_SetPrivilegeMode(const uint8 Mode)
{
    const uint32 Tmp0 = ((uint32)Mode & (uint32)0x01U);
    uint32       Tmp1 = Common_GetControl();
    Tmp1 &= (~((uint32)0x01U));
    Tmp1 |= Tmp0;
    Common_SetControl(Tmp1);
    (void)Tmp0;
    (void)Tmp1;
}

/**
 * @brief     Get FPU type
 *
 * @param[in] None
 *
 * @return    uint32: FPU type id
 * @retval    0: No FPU
 * @retval    1: Single precision FPU
 *
 * @note      The FPU type is determined by the value of the MVFR0 and MVFR1.
 *
 */
uint32 Common_GetFpuType(void)
{
    uint32                          Mvfr0Reg;
    uint32                          Result;
    static const Z20_FPUType *const Z20FpuRegPtr = (Z20_FPUType *)Z20_FPU_BASE;
    uint32                          Temp;

    Mvfr0Reg = Z20FpuRegPtr->MVFR0;
    Temp = (uint32)(Mvfr0Reg & ((uint32)(COMMON_MVFR0_SINGLE_PRECISION_MASK
                                         << COMMON_MVFR0_SINGLE_PRECISION_POS) |
                                (uint32)(COMMON_MVFR0_DOUBLE_PRECISION_MASK
                                         << COMMON_MVFR0_DOUBLE_PRECISION_POS)));
    if (COMMON_MVFR0_SINGLE_PRECISION_VALUE == Temp)
    {
        Result = 0x01U;
    }
    else
    {
        Result = 0x00U;
    }

    return (Result);
}

/**
 * @brief      Set MPU region number register.
 *
 * @param[in]  RegionNum: Region number of the target region.
 *                        An error would return if the region number is greater than or equal to 8.
 *
 * @return     Common_ResultStatusType: Status of set mpu region number
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: error happens
 *
 * @note      The MPU Region Number Register(RNR) is used to select the region number of the target
 *            region. Before setting each area, writing to this register can select the area to be
 *            programmed.
 *
 */
Common_ResultStatusType Common_SetMpuRegionNum(const uint32 RegionNum)
{
    Common_ResultStatusType Result = COMMON_SUCC;

    if (MPU_HW_REGION_NUM <= RegionNum)
    {
        Result = COMMON_ERR;
    }
    else
    {
        Z20MpuRegPtr->RNR = RegionNum;
    }

    return Result;
}

/**
 * @brief      Set MPU region base address register attributes.
 *
 * @param[in]  BaseAddr: Base address of the target region. The base address should be 32B aligned
 *                       since the minimum size of region supported is 32B. Otherwise this function
 *                       cuts it to be 32B aligned.
 * @param[in]  RegionNum: Region number of the target region. An error would return if the region
 *                        number is greater than or equal to 8.
 * @param[in]  UseRbarRegion: Indicates if the configuration is using REGION field in MPU_RBAR that
 *                            ignores the value of the MPU_RNR. If UseRbarRegion is set to false,
 *                            user must first set RNR region in MPU_RNR before setting MPU_RBAR.
 *
 * @return     Common_ResultStatusType: Status of set mpu region base address
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: error happens
 *
 * @note      The MPU Region Base Address Register(RBAR) is used to select the base address of every
 *            region.This register can be used to skip the step of setting the MPU area number
 *            register.
 *
 */
Common_ResultStatusType Common_SetMpuRegionBaseAddr(const uint32 BaseAddr, const uint32 RegionNum,
                                                    const boolean UseRbarRegion)
{
    Common_ResultStatusType Result = COMMON_SUCC;
    uint32                  RbarValue;

    if (MPU_HW_REGION_NUM <= RegionNum)
    {
        Result = COMMON_ERR;
    }
    else
    {
        if ((boolean)TRUE == UseRbarRegion)
        {
            RbarValue = (BaseAddr & MPU_RBAR_ADDR_MASK) | MPU_RBAR_VALID_MASK | RegionNum;
        }
        else
        {
            RbarValue = (BaseAddr & MPU_RBAR_ADDR_MASK);
        }

        Z20MpuRegPtr->RBAR = RbarValue;
    }

    return Result;
}

/**
 * @brief      Disable MPU specific region.
 *
 * @param[in]  RegionNum: Region number of the target region.
 *                        An error would return if the region number is greater than or equal to 8.
 *
 * @return     Common_ResultStatusType: Status of disable mpu region
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR: error happens
 *
 * @note      The MPU Region Attribute and Size Register(RASR) is used to set the attributes and
 * size.
 *
 */
Common_ResultStatusType Common_DisableMpuRegion(const uint32 RegionNum)
{
    Common_ResultStatusType Result = COMMON_SUCC;
    uint32                  Tmp;

    if (MPU_HW_REGION_NUM <= RegionNum)
    {
        Result = COMMON_ERR;
    }
    else
    {
        Z20MpuRegPtr->RNR = RegionNum;
        Tmp = Z20MpuRegPtr->RASR;
        Tmp &= (~MPU_RASR_ENABLE_MASK);
        Z20MpuRegPtr->RASR = Tmp;
    }

    return Result;
}

/** @} end of group Common_Public_FunctionDefinition */

/** @} end of group COMMON */

/** @} end of group Z20K148MS_Peripheral_Driver */
