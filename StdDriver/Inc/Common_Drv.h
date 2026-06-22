/**************************************************************************************************/
/**
 * @file      : Common_Drv.h
 * @brief     : COMMON module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef COMMON_DRV_H
#define COMMON_DRV_H

#include "Device_Regs.h"
#include "Platform_Cfg.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup COMMON
 *  @{
 */

/** @defgroup Common_Public_MacroDefinition
 *  @{
 */

/**
 * @brief Core Configuration
 */
#define CM4_REV           (0x0001U) /*!< core version */
#define FPU_PRESENT       (1U)      /*!< FPU present or not*/
#define INT_PRIO_BITS     (4U)      /*!< Number of Bits used for Priority Levels */
#define MPU_PRESENT       (1U)      /*!< Core MPU present */
#define MPU_HW_REGION_NUM (8U)      /*!< Number of MPU regions that hardware supports */

/**
 * @brief MPU Region size definition
 */
#define MPU_REGION_SIZE_32B   (0x04U) /*!< 32B */
#define MPU_REGION_SIZE_64B   (0x05U) /*!< 64B */
#define MPU_REGION_SIZE_128B  (0x06U) /*!< 128B */
#define MPU_REGION_SIZE_256B  (0x07U) /*!< 256B */
#define MPU_REGION_SIZE_512B  (0x08U) /*!< 512B */
#define MPU_REGION_SIZE_1KB   (0x09U) /*!< 1KB */
#define MPU_REGION_SIZE_2KB   (0x0AU) /*!< 2KB */
#define MPU_REGION_SIZE_4KB   (0x0BU) /*!< 4KB */
#define MPU_REGION_SIZE_8KB   (0x0CU) /*!< 8KB */
#define MPU_REGION_SIZE_16KB  (0x0DU) /*!< 16KB */
#define MPU_REGION_SIZE_32KB  (0x0EU) /*!< 32KB */
#define MPU_REGION_SIZE_64KB  (0x0FU) /*!< 64KB */
#define MPU_REGION_SIZE_128KB (0x10U) /*!< 128KB */
#define MPU_REGION_SIZE_256KB (0x11U) /*!< 256KB */
#define MPU_REGION_SIZE_512KB (0x12U) /*!< 512KB */
#define MPU_REGION_SIZE_1MB   (0x13U) /*!< 1MB */
#define MPU_REGION_SIZE_2MB   (0x14U) /*!< 2MB */
#define MPU_REGION_SIZE_4MB   (0x15U) /*!< 4MB */
#define MPU_REGION_SIZE_8MB   (0x16U) /*!< 8MB */
#define MPU_REGION_SIZE_16MB  (0x17U) /*!< 16MB */
#define MPU_REGION_SIZE_32MB  (0x18U) /*!< 32MB */
#define MPU_REGION_SIZE_64MB  (0x19U) /*!< 64MB */
#define MPU_REGION_SIZE_128MB (0x1AU) /*!< 128MB */
#define MPU_REGION_SIZE_256MB (0x1BU) /*!< 256MB */
#define MPU_REGION_SIZE_512MB (0x1CU) /*!< 512MB */
#define MPU_REGION_SIZE_1GB   (0x1DU) /*!< 1GB */
#define MPU_REGION_SIZE_2GB   (0x1EU) /*!< 2GB */
#define MPU_REGION_SIZE_4GB   (0x1FU) /*!< 4GB */

/**
 * @brief MPU access definition
 */
/*!< Any access generates a permission fault*/
#define MPU_AP_NO_ACCESS (0x00U)
/*!< Privileged access only */
#define MPU_AP_PRIVILEGE_ONLY (0x01U)
/*!< Any unprivileged write generates a permission fault*/
#define MPU_AP_UNPRIVILEGE_WRITE_FAULT (0x02U)
/*!< Full access */
#define MPU_AP_FULL_ACCESS (0x03U)
/*!< Privileged read-only */
#define MPU_AP_PRIVILEGE_READ_ONLY (0x05U)
/*!< Privileged or unprivileged read-only */
#define MPU_AP_PRIVILEGE_UNPRIVILEGE_READ_RO (0x06U)

/**
 * @brief MPU Type Register Definitions
 */
/*!< INSTRUCTION REGION Position */
#define MPU_TYPE_IREGION_POS (0x10U)
/*!< INSTRUCTION REGION Mask */
#define MPU_TYPE_IREGION_MASK ((uint32)0xFFU << MPU_TYPE_IREGION_POS)

/*!< DATA REGION Position */
#define MPU_TYPE_DREGION_POS (0x08U)
/*!< DATA REGION Mask */
#define MPU_TYPE_DREGION_MASK ((uint32)0xFFU << MPU_TYPE_DREGION_POS)

/*!< SEPARATE Position */
#define MPU_TYPE_SEPARATE_POS (0x00U)
/*!< SEPARATE Mask */
#define MPU_TYPE_SEPARATE_MASK (0x01U)

/**
 * @brief MPU Control Register Definitions
 */
/*!< PRIVDEFENA Position */
#define MPU_CTRL_PRIVDEFENA_POS (0x02U)
/*!< PRIVDEFENA Mask */
#define MPU_CTRL_PRIVDEFENA_MASK ((uint32)0x01U << MPU_CTRL_PRIVDEFENA_POS)

/*!< HFNMIENA Position */
#define MPU_CTRL_HFNMIENA_POS (0x01U)
/*!< HFNMIENA Mask */
#define MPU_CTRL_HFNMIENA_MASK ((uint32)0x01U << MPU_CTRL_HFNMIENA_POS)

/*!< ENABLE Position */
#define MPU_CTRL_ENABLE_POS (0x00U)
/*!< ENABLE Mask */
#define MPU_CTRL_ENABLE_MASK ((uint32)0x01U)

/**
 * @brief MPU Region Number Register Definitions
 */
/*!< REGION Position */
#define MPU_RNR_REGION_POS (0x00U)
/*!< REGION Mask */
#define MPU_RNR_REGION_MASK (0xFFU)

/**
 * @brief MPU Region Base Address Register Definitions
 */
/*!<ADDR Position */
#define MPU_RBAR_ADDR_POS (0x05U)
/*!< ADDR Mask */
#define MPU_RBAR_ADDR_MASK ((uint32)0x7FFFFFFU << MPU_RBAR_ADDR_POS)

/*!< VALID Position */
#define MPU_RBAR_VALID_POS (0x04U)
/*!< VALID Mask */
#define MPU_RBAR_VALID_MASK ((uint32)0x01U << MPU_RBAR_VALID_POS)

/**
 * @brief Region Attribute and Size Register Definitions
 */
/*!< MPU Region Attribute field Position */
#define MPU_RASR_ATTRS_POS (0x10U)
/*!< MPU Region Attribute field Mask */
#define MPU_RASR_ATTRS_MASK ((uint32)0xFFFFU << MPU_RASR_ATTRS_POS)

/*!< ATTRS.XN Position */
#define MPU_RASR_XN_POS (0x1CU)
/*!< ATTRS.XN Mask */
#define MPU_RASR_XN_MASK ((uint32)0x01U << MPU_RASR_XN_POS)

/*!< ATTRS.AP Position */
#define MPU_RASR_AP_POS (0x18U)
/*!< ATTRS.AP Mask */
#define MPU_RASR_AP_MASK ((uint32)0x07U << MPU_RASR_AP_POS)

/*!< ATTRS.TEX Position */
#define MPU_RASR_TEX_POS (0x13U)
/*!< ATTRS.TEX Mask */
#define MPU_RASR_TEX_MASK ((uint32)0x07U << MPU_RASR_TEX_POS)

/*!< ATTRS.S Position */
#define MPU_RASR_S_POS (0x12U)
/*!< ATTRS.S Mask */
#define MPU_RASR_S_MASK ((uint32)0x01U << MPU_RASR_S_POS)

/*!< ATTRS.C Position */
#define MPU_RASR_C_POS (0x11U)
/*!< ATTRS.C Mask */
#define MPU_RASR_C_MASK ((uint32)0x01U << MPU_RASR_C_POS)

/*!< ATTRS.B Position */
#define MPU_RASR_B_POS (0x10U)
/*!< ATTRS.B Mask */
#define MPU_RASR_B_MASK ((uint32)0x01U << MPU_RASR_B_POS)

/*!< Sub-Region Disable Position */
#define MPU_RASR_SRD_POS (0x08U)
/*!< Sub-Region Disable Mask */
#define MPU_RASR_SRD_MASK ((uint32)0xFFU << MPU_RASR_SRD_POS)

/*!< Region Size Field Position */
#define MPU_RASR_SIZE_POS (0x01U)
/*!< Region Size Field Mask */
#define MPU_RASR_SIZE_MASK ((uint32)0x1FU << MPU_RASR_SIZE_POS)

/*!< Region enable bit Position */
#define MPU_RASR_ENABLE_POS (0x00U)
/*!< Region enable bit Mask */
#define MPU_RASR_ENABLE_MASK ((uint32)0x01U)

#define COMMON_ARRAY_LEN_4 (0x04U)
/**
 * @brief Compiler specific basic keyword and ramsection configuration
 */
/**************************************** IAR *************************************************/
#if defined(__ICCARM__)
    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASM_KEYWORD __asm

    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASMV_KEYWORD __asm volatile

    /**
     * @brief Compiler abstraction for packed
     */
    #define PACKED __packed

    /**
     * @brief the INLINE define for abstraction of the keyword inline.
     */
    #define INLINE inline

    /**
     * @brief the LOCAL_INLINE define for abstraction of the keyword inline in functions with
     *        "static" scope
     */
    #define LOCAL_INLINE static inline

    /**
     * @brief the LOCAL_FORCEINLINE force define for abstraction of the keyword always inline in
     * functions with "static" scope, which with forced inline.
     */
    #define LOCAL_FORCEINLINE __attribute__((always_inline)) static inline

    /**
     * @brief Compiler abstraction for specifying an interrupt handler.
     */
    #define INTERRUPT_FUNC

    /*
     * @brief Compiler ramsection configuration.
     */
    #define START_FUNCTION_DECLARATION_RAMSECTION __ramfunc
    #define END_FUNCTION_DECLARATION_RAMSECTION   ;

    #define DISABLE_CHECK_RAMSECTION_FUNCTION_CALL _Pragma("diag_suppress=Ta022")
    #define ENABLE_CHECK_RAMSECTION_FUNCTION_CALL  _Pragma("diag_default=Ta022")

/**************************************** ARMCC *************************************************/
#elif defined(__ARMCC_VERSION)
    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASM_KEYWORD       __asm

    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASMV_KEYWORD      __asm volatile

    /**
     * @brief Compiler abstraction for packed
     */
    #define PACKED            __attribute__((__packed__))

    /**
     * @brief the INLINE define for abstraction of the keyword inline.
     */
    #define INLINE            inline

    /**
     * @brief the LOCAL_INLINE define for abstraction of the keyword inline in functions with
     *        "static" scope
     */
    #define LOCAL_INLINE      static inline

    /**
     * @brief the LOCAL_FORCEINLINE force define for abstraction of the keyword always inline in
     * functions with "static" scope, which with forced inline.
     */
    #define LOCAL_FORCEINLINE __attribute__((always_inline)) static __inline

    /**
     * @brief Compiler abstraction for specifying an interrupt handler.
     */
    #define INTERRUPT_FUNC

    /*
     * @brief Compiler ramsection configuration.
     */
    #define START_FUNCTION_DECLARATION_RAMSECTION
    #define END_FUNCTION_DECLARATION_RAMSECTION __attribute__((section(".code_ram")));

    #define DISABLE_CHECK_RAMSECTION_FUNCTION_CALL
    #define ENABLE_CHECK_RAMSECTION_FUNCTION_CALL

/**************************************** GCC *************************************************/
#elif defined(__GNUC__)
    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASM_KEYWORD       __asm

    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASMV_KEYWORD      __asm volatile

    /**
     * @brief Compiler abstraction for packed
     */
    #define PACKED            __attribute__((__packed__))

    /**
     * @brief the INLINE define for abstraction of the keyword inline.
     */
    #define INLINE            inline

    /**
     * @brief the LOCAL_INLINE define for abstraction of the keyword inline in functions with
     *        "static" scope
     */
    #define LOCAL_INLINE      static inline

    /**
     * @brief the LOCAL_FORCEINLINE force define for abstraction of the keyword always inline in
     * functions with "static" scope, which with forced inline.
     */
    #define LOCAL_FORCEINLINE __attribute__((always_inline)) static inline

    /**
     * @brief Compiler abstraction for specifying an interrupt handler.
     */
    #define INTERRUPT_FUNC

    /*
     * @brief Compiler ramsection configuration.
     */
    #define START_FUNCTION_DECLARATION_RAMSECTION
    #define END_FUNCTION_DECLARATION_RAMSECTION __attribute__((section(".code_ram")));

    #define DISABLE_CHECK_RAMSECTION_FUNCTION_CALL
    #define ENABLE_CHECK_RAMSECTION_FUNCTION_CALL

/************************************* Green Hills ******************************************/
#elif defined(__ghs__)
    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASM_KEYWORD       __asm

    /**
     * @brief Compiler abstraction for the asm keyword.
     */
    #define ASMV_KEYWORD      __asm volatile

    /**
     * @brief Compiler abstraction for packed
     */
    #define PACKED            __packed

    /**
     * @brief the INLINE define for abstraction of the keyword inline.
     */
    #define INLINE            __inline

    /**
     * @brief the LOCAL_INLINE define for abstraction of the keyword inline in functions with
     *        "static" scope
     */
    #define LOCAL_INLINE      static __inline

    /**
     * @brief the LOCAL_FORCEINLINE force define for abstraction of the keyword always inline in
     * functions with "static" scope, which with forced inline.
     */
    #define LOCAL_FORCEINLINE __attribute__((always_inline)) static __inline

    /**
     * @brief Compiler abstraction for specifying an interrupt handler.
     */
    #define INTERRUPT_FUNC

    /*
     * @brief Compiler ramsection configuration.
     */
    #define START_FUNCTION_DECLARATION_RAMSECTION _Pragma("ghs callmode=far")
    #define END_FUNCTION_DECLARATION_RAMSECTION                                                    \
        __attribute__((section(".code_ram")));                                                     \
        _Pragma("ghs callmode=default")

    #define DISABLE_CHECK_RAMSECTION_FUNCTION_CALL
    #define ENABLE_CHECK_RAMSECTION_FUNCTION_CALL
#else
    #error "Unsupported compiler."
#endif /* __ICCARM__ */

/**
 * @brief Core register mask
 */
#define SCB_SCR_SLEEPDEEP_POS  (2U)                           /*!< SCB SCR: SLEEPDEEP Position */
#define SCB_SCR_SLEEPDEEP_MASK (1UL << SCB_SCR_SLEEPDEEP_POS) /*!< SCB SCR: SLEEPDEEP Mask */

/** @} end of group Common_Public_MacroDefinition */

/** @defgroup Common_Public_TypeDefinition
 *  @{
 */

/**
 * @brief Control state type definition
 */
typedef enum
{
    COMMON_DISABLE = 0U, /*!< Disable state */
    COMMON_ENABLE = 1U   /*!< Enable state */
} Common_ControlStateType;

/**
 * @brief Result state type definition
 */
typedef enum
{
    COMMON_SUCC = 0U, /*!< Success state */
    COMMON_ERR = 1U,  /*!< Error state */
    COMMON_BUSY = 2U  /*!< Busy state */
} Common_ResultStatusType;

/**
 * @brief Flag/Int status type definition
 */
typedef enum
{
    COMMON_RESET = 0U, /*!< Reset state */
    COMMON_SET = 1U    /*!< Set state */
} Common_FlagStatusType, Common_IntStatusType;

/**
 * @brief Interrupt mask type definition
 */
typedef enum
{
    COMMON_UNMASK = 0U, /*!< Interrupt unmask */
    COMMON_MASK = 1U    /*!< Interrupt mask */
} Common_IntMaskType;

/**
 * @brief Level type definition
 */
typedef enum
{
    COMMON_LEVEL_LOW = 0U, /*!< Pad level low */
    COMMON_LEVEL_HIGH = 1U /*!< Pad level high */
} Common_LevelType;

/** @} end of group Common_Public_TypeDefinition  */

/** @defgroup Common_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Common_Global_VariableDeclaration */

/** @defgroup Common_Public_FunctionDeclaration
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
#if (0x01U == COMMON_DELAY_FUNC_IN_RAM)
START_FUNCTION_DECLARATION_RAMSECTION
void Common_Delay(const uint32 DelayCount) END_FUNCTION_DECLARATION_RAMSECTION
#else
void Common_Delay(const uint32 DelayCount);
#endif

/**
 * @brief      Convert 4 byte into a word. The first byte is the lowest byte in
 *             the word(little end).
 *
 * @param[in]  Bytes: it points to an array with 4 bytes.
 *
 * @return     Result: Word value
 *
 */
uint32 Common_ConvertBytesToWord(uint8 const Bytes[COMMON_ARRAY_LEN_4]);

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
void Common_SwResetSystem(void);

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
void Common_SetPrivilegeMode(const uint8 Mode);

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
uint32 Common_GetFpuType(void);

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
Common_ResultStatusType Common_SetMpuRegionNum(const uint32 RegionNum);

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
                                                    const boolean UseRbarRegion);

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
Common_ResultStatusType Common_DisableMpuRegion(const uint32 RegionNum);

/**
 * @brief      Data Synchronization Barrier instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_Dsb(void)
{
    ASMV_KEYWORD("DSB");
}

/**
 * @brief      Instruction Synchronization Barrier(ISB) instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_Isb(void)
{
    ASMV_KEYWORD("ISB");
}

/**
 * @brief      Data Memory Barrier(DMB) instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_Dmb(void)
{
    ASMV_KEYWORD("DMB");
}

/**
 * @brief      No Operation(NOP) instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_Nop(void)
{
    ASMV_KEYWORD("NOP");
}

/**
 * @brief      Wait For Interrupt(WFI) instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_Wfi(void)
{
    ASMV_KEYWORD("WFI");
}

/**
 * @brief      Wait For Event(WFE) instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_Wfe(void)
{
    ASMV_KEYWORD("WFE");
}

/**
 * @brief      Enable interrupts instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_EnableInterrupts(void)
{
    ASMV_KEYWORD("CPSIE I" : : : "memory");
}

/**
 * @brief      Disable interrupts instruction
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_DisableInterrupts(void)
{
    ASMV_KEYWORD("CPSID I" : : : "memory");
}

/**
 * @brief      Enable fault interrupt
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_EnableFaultInterrupt(void)
{
    ASMV_KEYWORD("CPSIE F" : : : "memory");
}

/**
 * @brief      Disable fault interrupt
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_DisableFaultInterrupt(void)
{
    ASMV_KEYWORD("CPSID F" : : : "memory");
}

/**
 * @brief      Get CONTROL register value
 *
 * @param[in]  None
 *
 * @return     uint32: CONTROL register value
 *
 * @note       The CONTROL register defines the stack pointer selection (main stack pointer/process
 *             stack pointer).Thread mode access level (privileged/non-privileged). In addition, for
 *             the Cortex-M4 processor with a floating point unit, there is a bit in the CONTROL
 *             register that indicates whether the current context (the code being executed) uses
 *             the floating point unit.
 *
 */
LOCAL_INLINE uint32 Common_GetControl(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, CONTROL" : "=r"(Result));

    return (Result);
}

/**
 * @brief      Get IPSR register value
 *
 * @param[in]  None
 *
 * @return     uint32: IPSR register value
 *
 * @note       Interrupt Program Status Register(IPSR): When the processor is executing an exception
 *             handler, holds the exception number of the exception being processed. Otherwise, the
 *             IPSR value is zero.
 *
 */
LOCAL_INLINE uint32 Common_GetIpsr(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, IPSR" : "=r"(Result));

    return (Result);
}

/**
 * @brief     Get APSR register value
 *
 * @param[in] None
 *
 * @return    uint32: APSR register value
 *
 * @note      APSR is the application status register in the program status register, which saves
 *            the status flag of the program calculation results.
 *
 */
LOCAL_INLINE uint32 Common_GetApsr(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, APSR" : "=r"(Result));

    return (Result);
}

/**
 * @brief     Get xPSR register value
 *
 * @param[in] None
 *
 * @return    uint32: xPSR register value
 *
 * @note      The xPSR register contains several status fields, including program status, interrupt
 *            or exception return status, and other system status.
 *
 */
LOCAL_INLINE uint32 Common_GetXpsr(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, XPSR" : "=r"(Result));

    return (Result);
}

/**
 * @brief     Set PSP register value
 *
 * @param[in] Value:  Process stack pointer value to set
 *
 * @return    None
 *
 */
LOCAL_FORCEINLINE void Common_SetPsp(const uint32 Value)
{
    ASMV_KEYWORD("MSR PSP, %0" : : "r"(Value) :);
    (void)Value;
}

/**
 * @brief     Set MSP register
 *
 * @param[in] Value:  Main stack pointer value to set
 *
 * @return    None
 *
 */
LOCAL_FORCEINLINE void Common_SetMsp(const uint32 Value)
{
    ASMV_KEYWORD("MSR MSP, %0" : : "r"(Value) :);
    (void)Value;
}

/**
 * @brief      Get the PRIMASK register value.
 *
 * @param[in]  None
 *
 * @return     uint32: PRIMASK value.
 *
 * @note       The PRIMASK register is used to disable all exceptions except NMI and HardFault. It
 *             actually changes the current priority to 0 (the highest programmable level).
 *
 */
LOCAL_INLINE uint32 Common_GetPrimask(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, PRIMASK " : "=r"(Result));

    return (Result);
}

/**
 * @brief      Set PRIMASK register
 *
 * @param[in]  Value:  Priority mask value to set
 *
 * @return     None
 *
 * @note       The PRIMASK register is used to disable all exceptions except NMI and HardFault. It
 *             actually changes the current priority to 0 (the highest programmable level).
 *
 */
LOCAL_INLINE void Common_SetPrimask(const uint32 Value)
{
    ASMV_KEYWORD("MSR PRIMASK, %0" : : "r"(Value) : "memory");
    (void)Value;
}

/**
 * @brief     Get BASEPRI register value
 *
 * @param[in] None
 *
 * @return    uint32: BASEPRI register value.
 *
 * @note      The BASEPRI register defines the minimum priority for exception processing.
 *
 */
LOCAL_INLINE uint32 Common_GetBasepri(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, BASEPRI" : "=r"(Result));

    return (Result);
}

/**
 * @brief     Set BASEPRI register
 *
 * @param[in] Value: BASEPRI value to set.
 *
 * @return    None
 *
 * @note      The BASEPRI register defines the minimum priority for exception processing.
 *
 */
LOCAL_INLINE void Common_SetBasepri(const uint32 Value)
{
    ASMV_KEYWORD("MSR BASEPRI, %0" : : "r"(Value) : "memory");
    (void)Value;
}

/**
 * @brief     Set BASEPRI_MAX register
 *
 * @param[in] Value: BASEPRI_MAX value to set.
 *
 * @return    None
 *
 * @note      The BASEPRI_MAX register defines the maximum priority for exception processing. But
 *            there is a limitation, that is, it will only work if the priority value written later
 *            is smaller than the current BASEPRI value, otherwise it will not work.
 *
 */
LOCAL_INLINE void Common_SetBasepriMax(const uint32 Value)
{
    ASMV_KEYWORD("MSR BASEPRI_MAX, %0" : : "r"(Value) : "memory");
    (void)Value;
}

/**
 * @brief     Get FAULTMASK register value
 *
 * @param[in] None
 *
 * @return    uint32: FAULTMASK register value
 *
 * @note      After setting to 1, all interrupts and exceptions, including HardFault exceptions, are
 *            turned off. Only NMI and Reset can be responded to.
 *
 */
LOCAL_INLINE uint32 Common_GetFaultmask(void)
{
    volatile uint32 Result;

    ASMV_KEYWORD("MRS %0, FAULTMASK" : "=r"(Result));

    return (Result);
}

/**
 * @brief     Set FAULTMASK register
 *
 * @param[in] Value: FAULTMASK value to set.
 *
 * @return    None
 *
 * @note      After setting to 1, all interrupts and exceptions, including HardFault exceptions, are
 *            turned off. Only NMI and Reset can be responded to.
 *
 */
LOCAL_INLINE void Common_SetFaultmask(const uint32 Value)
{
    ASMV_KEYWORD("MSR FAULTMASK, %0" : : "r"(Value) : "memory");
    (void)Value;
}

/**
 * @brief     Get FPSCR register value
 *
 * @param[in] None
 *
 * @return    uint32: Floating point status/control register value
 *
 */
LOCAL_INLINE uint32 Common_GetFpscr(void)
{
#if (FPU_PRESENT == 1U)

    volatile uint32 Result;

    ASMV_KEYWORD("VMRS %0, FPSCR" : "=r"(Result));

    return (Result);
#else
    return (0U);
#endif
}

/**
 * @brief     Enable the default memory map as a background region for privileged access.
 *
 * @param[in] None
 *
 * @return    None
 *
 */
LOCAL_INLINE void Common_EnablePrivilegedDefault(void)
{
    uint32 Tmp = Z20_MPU->CTRL;

    Tmp |= MPU_CTRL_PRIVDEFENA_MASK;
    Z20_MPU->CTRL = Tmp;
}

/**
 * @brief     Disable the default memory map as a background region for privileged access.
 *
 * @param[in] None
 *
 * @return    None
 *
 */
LOCAL_INLINE void Common_DisablePrivilegedDefault(void)
{
    uint32 Tmp = Z20_MPU->CTRL;

    Tmp &= (~MPU_CTRL_PRIVDEFENA_MASK);
    Z20_MPU->CTRL = Tmp;
}

/**
 * @brief     Enable the MPU for HardFaults and NMIs.
 *
 * @param[in] None
 *
 * @return    None
 *
 */
LOCAL_INLINE void Common_EnableHardFaultNmi(void)
{
    uint32 Tmp = Z20_MPU->CTRL;

    Tmp |= MPU_CTRL_HFNMIENA_MASK;
    Z20_MPU->CTRL = Tmp;
}

/**
 * @brief     Disable the MPU for HardFaults and NMIs.
 *
 * @param[in] None
 *
 * @return    None
 *
 */
LOCAL_INLINE void Common_DisableHardFaultNmi(void)
{
    uint32 Tmp = Z20_MPU->CTRL;

    Tmp &= (~MPU_CTRL_HFNMIENA_MASK);
    Z20_MPU->CTRL = Tmp;
}

/**
 * @brief     Enable the MPU.
 *
 * @param[in] None
 *
 * @return    None
 *
 */
LOCAL_INLINE void Common_EnableMpu(void)
{
    uint32 Tmp;
    Common_Dsb();
    Common_Isb();

    Tmp = Z20_MPU->CTRL;
    Tmp |= MPU_CTRL_ENABLE_MASK;
    Z20_MPU->CTRL = Tmp;
}

/**
 * @brief      Disable the MPU.
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_DisableMpu(void)
{
    uint32 Tmp;
    Common_Dsb();
    Common_Isb();

    Tmp = Z20_MPU->CTRL;
    Tmp &= (~MPU_CTRL_ENABLE_MASK);
    Z20_MPU->CTRL = Tmp;
}

/**
 * @brief      Set MPU region attributes.
 *
 * @param[in]  Rasr: RASR register value
 *
 * @return     None
 *
 */
LOCAL_INLINE void Common_SetMpuRegionAttr(const uint32 Rasr)
{
    Z20_MPU->RASR = Rasr;
}

#if defined(DEV_ERROR_DETECT)
/**
 * @brief     Detects error
 *
 * @param[in] Expression: Condition fulfillment
 * @param[in] File: current file
 * @param[in] Line: current line
 *
 * @return    None
 *
 */
LOCAL_INLINE void Common_Assert(const boolean Expression, const sint8 *const File,
                                const uint32 Line)
{
    if ((boolean)Expression == (boolean)TRUE)
    {
        /* Do nothing */
    }
    else
    {
        (void)File;
        (void)Line;
        /* definition in Platform_Cfg.h */
        Assert();
    }
}
    #define COMMON_ASSERT(X) Common_Assert((boolean)(X), __FILE__, __LINE__)
#else
    /* Assert macro does nothing */
    #define COMMON_ASSERT(X) ((void)0)
#endif
/** @} end of group Common_Public_FunctionDeclaration */

/** @} end of group COMMON */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* COMMON_DRV_H */
