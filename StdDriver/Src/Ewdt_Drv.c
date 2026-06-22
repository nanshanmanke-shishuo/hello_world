/**************************************************************************************************/
/**
 * @file      : Ewdt_Drv.c
 * @brief     : EWDT module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Ewdt_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup EWDT
 *  @{
 */

/** @defgroup Ewdt_Private_MacroDefinition
 *  @{
 */

#define EWDT_CS_INTF_MASK   (0x01000000U)
#define EWDT_CS_TICEN_MASK  (0x00001000U)
#define EWDT_CS_INPUT_MASK  (0x00000060U)
#define EWDT_CS_INTE_MASK   (0x00000010U)
#define EWDT_CS_WAITE_MASK  (0x00000004U)
#define EWDT_CS_DEBUGE_MASK (0x00000002U)
#define EWDT_CS_EWDTE_MASK  (0x00000001U)

#define EWDT_CS_INTF_SHIFT   (24U)
#define EWDT_CS_TICEN_SHIFT  (12U)
#define EWDT_CS_INPE_SHIFT   (5U)
#define EWDT_CS_WAITE_SHIFT  (2U)
#define EWDT_CS_DEBUGE_SHIFT (1U)

#define EWDT_CS_INPUT_STATUS_SET(X)                                                                \
    (((uint32)(((uint32)(X)) << EWDT_CS_INPE_SHIFT)) & EWDT_CS_INPUT_MASK)

#define EWDT_CS_WAITE_SET(X) (((uint32)(((uint32)(X)) << EWDT_CS_WAITE_SHIFT)) & EWDT_CS_WAITE_MASK)

#define EWDT_CS_DEBUGE_SET(X)                                                                      \
    (((uint32)(((uint32)(X)) << EWDT_CS_DEBUGE_SHIFT)) & EWDT_CS_DEBUGE_MASK)

#define EWDT_CS_EWDTE_SET(X) (((uint32)((uint32)(X))) & EWDT_CS_EWDTE_MASK)

#define EWDT_CS_TICEN_SET(X) (((uint32)(((uint32)(X)) << EWDT_CS_TICEN_SHIFT)) & EWDT_CS_TICEN_MASK)

/** @} end of group Ewdt_Private_MacroDefinition */

/** @defgroup Ewdt_Private_TypeDefinition
 *  @{
 */

/** @} end of group Ewdt_Private_TypeDefinition*/

/** @defgroup Ewdt_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief EWDT Register address array
 */
static Reg_Ewdt_BfType * const Ewdt_RegBfPtr = (Reg_Ewdt_BfType *)EWDT_BASE_ADDR;
static Reg_Ewdt_WType * const Ewdt_RegWPtr   = (Reg_Ewdt_WType *)EWDT_BASE_ADDR;

/**
 *  @brief EWDT int status flag mask array
 */
static const uint32 Ewdt_IntFlagMask[HF_SIZE_2] = {EWDT_CS_INTF_MASK, EWDT_CS_INTF_MASK};

/**
 *  @brief EWDT int status mask array
 */
static const uint32 Ewdt_IntMask[HF_SIZE_2] = {EWDT_CS_INTE_MASK, EWDT_CS_INTE_MASK};

/**
 *  @brief EWDT ISR callback function pointer
 */
static Isr_CbFuncType * Ewdt_IsrCb[EWDT_INT_ALL] = {NULL_PTR};

/** @} end of group Ewdt_Private_VariableDefinition */

/** @defgroup Ewdt_Global_VariableDefinition
 *  @{
 */

/** @} end of group Ewdt_Global_VariableDefinition */

/** @defgroup Ewdt_Private_FunctionDeclaration
 *  @{
 */

START_FUNCTION_DECLARATION_RAMSECTION
    static void Ewdt_RefreshCount(void)
END_FUNCTION_DECLARATION_RAMSECTION

START_FUNCTION_DECLARATION_RAMSECTION
    static void Ewdt_ResetCount(void)
END_FUNCTION_DECLARATION_RAMSECTION

static void Ewdt_IntHandler(void);
void Ewdt_DriverIrqHandler(void);
/** @} end of group Ewdt_Private_FunctionDeclaration */

/** @defgroup Ewdt_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      EWDT reset count. EWDT_CNT cannot be written directly, but a write sequence is
 *             allowed for reset the counter to zero.
 *
 * @param      None
 *
 * @return     None
 *
 */
static void Ewdt_ResetCount(void)
{
    ASM_KEYWORD("PUSH  {R0, R1, R2}\n"
                "LDR   R0, =0x40061014\n"
                "LDR   R1, =0xB2C5D3A8\n"
                "LDR   R2, =0x1D7E4C5F\n"

                "STR   R1, [R0]\n"
                "STR   R2, [R0]\n"
                "POP  {R0, R1, R2}\n");
}

/**
 * @brief      EWDT refresh count.
 *
 * @param      None
 *
 * @return     None
 *
 */
static void Ewdt_RefreshCount(void)
{
    uint32 Primask;
    ASMV_KEYWORD("MRS %0, PRIMASK " : "=r"(Primask));
    if (0U == Primask)
    {
        ASMV_KEYWORD("CPSID I" : : : "memory");
    }
    else
    {
        /* Do nothing*/
    }
    Ewdt_ResetCount();
    if (0U == Primask)
    {
        ASMV_KEYWORD("CPSIE I" : : : "memory");
    }
    else
    {
        /* Do nothing*/
    }
}

/**
 * @brief      EWDT interrupt handle.
 *
 * @param      None
 *
 * @return     None
 *
 */
static void Ewdt_IntHandler(void)
{
    if ((Ewdt_RegWPtr->EWDT_CS & Ewdt_IntFlagMask[EWDT_INT_OUTPUTASSERT]) != 0U)
    {
        Ewdt_RegBfPtr->EWDT_CS.INTF = 1U;

        if (Ewdt_IsrCb[EWDT_INT_OUTPUTASSERT] != NULL_PTR)
        {
            Ewdt_IsrCb[EWDT_INT_OUTPUTASSERT]();
        }
        else
        {
            /* Do nothing. */
        }
    }
    else
    {
        /* Do nothing. */
    }
}

/**
 * @brief      EWDT interrupt function in vector.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Ewdt_DriverIrqHandler(void)
{
    Ewdt_IntHandler();
}

/** @} end of group Ewdt_Private_FunctionDefinition */

/** @defgroup Ewdt_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      EWDT initializes function.
 *
 * @param[in]  InitConfigPtr: Pointer to a EWDT configuration structure.
 *
 * @return     Common_ResultStatusType: The result of EWDT configuration.
 * @retval     COMMON_ERR: Failed to config EWDT.
 * @retval     COMMON_SUCC: Config EWDT successfully.
 *
 */
Common_ResultStatusType Ewdt_Init(const Ewdt_ConfigType * const InitConfigPtr)
{
    Common_ResultStatusType RetVal = COMMON_ERR;
    uint32 CsValue;
    if (NULL_PTR != InitConfigPtr)
    {
        /* Construct CS register new value */
        CsValue = EWDT_CS_INPUT_STATUS_SET(InitConfigPtr->Input);
        /* When the mask is off, WDOG_CS.INTE shoule be set 1 which means interrupt is enable, */
        if (COMMON_UNMASK == InitConfigPtr->IntMask)
        {
            CsValue |= EWDT_CS_INTE_MASK;
        }
        else
        {
            /* Do nothing */
        }
        CsValue |= EWDT_CS_WAITE_SET(InitConfigPtr->OpMode.Wait);
        CsValue |= EWDT_CS_DEBUGE_SET(InitConfigPtr->OpMode.Debug);
        CsValue |= EWDT_CS_EWDTE_SET(InitConfigPtr->Enable);
        CsValue |= EWDT_CS_TICEN_SET(InitConfigPtr->Ticen);

        /* config timeout value and window value */
        Ewdt_RegWPtr->EWDT_COMPH = InitConfigPtr->CmpHighValue;
        Ewdt_RegWPtr->EWDT_COMPL = InitConfigPtr->CmpLowValue;
        Ewdt_RegWPtr->EWDT_CS    = CsValue;
        RetVal                   = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Refresh EWDT count function.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Ewdt_Refresh(void)
{
    Ewdt_RefreshCount();
}

/**
 * @brief      Get EWDT input pin assertion config function.
 *
 * @param      None
 *
 * @return     Ewdt_InputStatusType: Input pin assertion config status.
 * @retval     EWDT_INPUT_DISABLED: Input pin disabled.
 * @retval     EWDT_INPUT_ASSERT_LOW: Input pin asserts when on low level.
 * @retval     EWDT_INPUT_ASSERT_HIGH: Input pin asserts when on high level.
 *
 */
Ewdt_InputStatusType Ewdt_GetInputAssertConfig(void)
{
    return ((Ewdt_InputStatusType)((uint32)((Ewdt_RegWPtr->EWDT_CS & EWDT_CS_INPUT_MASK) >>
                                            EWDT_CS_INPE_SHIFT)));
}

/**
 * @brief      Get EWDT compare low reg value function.
 *
 * @param      None
 *
 * @return     uint32: Compare low reg value.
 *
 */
uint32 Ewdt_GetCompareLowValue(void)
{
    return ((uint32)Ewdt_RegBfPtr->EWDT_COMPL.COMPL);
}

/**
 * @brief      Get EWDT compare high reg value function.
 *
 * @param      None
 *
 * @return     uint32: Compare high reg value.
 *
 */
uint32 Ewdt_GetCompareHighValue(void)
{
    return ((uint32)Ewdt_RegBfPtr->EWDT_COMPH.COMPH);
}

/**
 * @brief      Get EWDT counter current value function.
 *
 * @param      None
 *
 * @return     uint32: Current counter count value.
 *
 */
uint32 Ewdt_GetCounter(void)
{
    return ((uint32)Ewdt_RegBfPtr->EWDT_CNT.CNT);
}

/**
 * @brief      Get flag indicates EWDT is enable/disable function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: EWDT enable status.
 * @retval     COMMON_RESET: EWDT is disabled.
 * @retval     COMMON_SET: EWDT is enabled.
 *
 */
Common_FlagStatusType Ewdt_GetEnableStatus(void)
{
    return ((Common_FlagStatusType)Ewdt_RegBfPtr->EWDT_CS.EWDTE);
}

/**
 * @brief      Get interrupt mask function.
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: all int type
 *
 * @return     Common_IntMaskType: Interrupt mask type.
 * @retval     COMMON_UNMASK: Interrupt unmask.
 * @retval     COMMON_MASK: Interrupt mask.
 *
 */
Common_IntMaskType Ewdt_GetIntMaskStatus(const Ewdt_IntType IntType)
{
    return (((Ewdt_RegWPtr->EWDT_CS & Ewdt_IntMask[IntType]) != 0U) ? COMMON_UNMASK : COMMON_MASK);
}

/**
 * @brief      Clear EWDT interrupt flag function.
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: all int type
 *
 * @return     None
 *
 */
void Ewdt_ClearIntStatus(const Ewdt_IntType IntType)
{
    uint32 IntStatus       = Ewdt_RegWPtr->EWDT_CS;
    IntStatus             |= Ewdt_IntMask[IntType];
    Ewdt_RegWPtr->EWDT_CS  = IntStatus;
}

/**
 * @brief      Get EWDT int flag function
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: all int type
 *
 * @return     Common_IntStatusType: Whether an int is occurred or not.
 * @return     COMMON_RESET: No interrupt occurred.
 * @return     COMMON_SET: Interrupt occurred.
 *
 */
Common_IntStatusType Ewdt_GetIntStatus(const Ewdt_IntType IntType)
{
    return ((Common_IntStatusType)((uint32)((Ewdt_RegWPtr->EWDT_CS & Ewdt_IntFlagMask[IntType]) >>
                                            EWDT_CS_INTF_SHIFT)));
}

/**
 * @brief      Install callback function.
 *
 * @param[in]  IntType: int type
 *                      - EWDT_INT_OUTPUTASSERT: EWDT out assert int
 *                      - EWDT_INT_ALL: invalid input
 * @param[in]  CbFun: indicate callback function.
 *
 * @return     None
 *
 */
void Ewdt_InstallCallBackFunc(const Ewdt_IntType IntType, Isr_CbFuncType * const CbFun)
{
    if (IntType < EWDT_INT_ALL)
    {
        Ewdt_IsrCb[IntType] = CbFun;
    }
    else
    {
        /* Do nothing. */
    }
}

/** @} end of group Ewdt_Public_FunctionDefinition */

/** @} end of group EWDT */

/** @} end of group Z20K148MS_Peripheral_Driver */
