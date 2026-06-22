/**************************************************************************************************/
/**
 * @file      : Wdog_Drv.c
 * @brief     : WDOG module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Wdog_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup WDOG
 *  @{
 */

/** @defgroup Wdog_Private_MacroDefinition
 *  @{
 */

#define WDOG_CS_INTF_MASK   (0x04000000U)
#define WDOG_CS_TSTM_MASK   (0x00070000U)
#define WDOG_CS_TICEN_MASK  (0x00001000U)
#define WDOG_CS_CLKS_MASK   (0x00000300U)
#define WDOG_CS_CFGUA_MASK  (0x00000040U)
#define WDOG_CS_WINE_MASK   (0x00000020U)
#define WDOG_CS_INTE_MASK   (0x00000010U)
#define WDOG_CS_STOPE_MASK  (0x00000008U)
#define WDOG_CS_WAITE_MASK  (0x00000004U)
#define WDOG_CS_DEBUGE_MASK (0x00000002U)
#define WDOG_CS_WDOGE_MASK  (0x00000001U)

#define WDOG_CS_INTF_SHIFT   (26U)
#define WDOG_CS_TSTM_SHIFT   (16U)
#define WDOG_CS_TICEN_SHIFT  (12U)
#define WDOG_CS_CLKS_SHIFT   (8U)
#define WDOG_CS_CFGUA_SHIFT  (6U)
#define WDOG_CS_WINE_SHIFT   (5U)
#define WDOG_CS_STOPE_SHIFT  (3U)
#define WDOG_CS_WAITE_SHIFT  (2U)
#define WDOG_CS_DEBUGE_SHIFT (1U)

#define WDOG_CS_TSTM_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_TSTM_SHIFT)) & WDOG_CS_TSTM_MASK)

#define WDOG_CS_TICEN_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_TICEN_SHIFT)) & WDOG_CS_TICEN_MASK)

#define WDOG_CS_CLKS_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_CLKS_SHIFT)) & WDOG_CS_CLKS_MASK)

#define WDOG_CS_CFGUA_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_CFGUA_SHIFT)) & WDOG_CS_CFGUA_MASK)

#define WDOG_CS_WINE_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_WINE_SHIFT)) & WDOG_CS_WINE_MASK)

#define WDOG_CS_STOPE_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_STOPE_SHIFT)) & WDOG_CS_STOPE_MASK)

#define WDOG_CS_WAITE_SET(X) (((uint32)(((uint32)(X)) << WDOG_CS_WAITE_SHIFT)) & WDOG_CS_WAITE_MASK)

#define WDOG_CS_DEBUGE_SET(X)                                                                      \
    (((uint32)(((uint32)(X)) << WDOG_CS_DEBUGE_SHIFT)) & WDOG_CS_DEBUGE_MASK)

#define WDOG_UNLOCK_CONFIG_VALUE1 (0xB0D9A1C4U)
#define WDOG_UNLOCK_CONFIG_VALUE2 (0x1A1E3B0FU)

#define WDOG_INT_MASK_TABLE_SIZE (2U)

/** @} end of group Wdog_Private_MacroDefinition */

/** @defgroup Wdog_Private_TypeDefinition
 *  @{
 */

/** @} end of group Wdog_Private_TypeDefinition*/
/** @defgroup Wdog_Global_VariableDefinition
 *  @{
 */

/** @} end of group Wdog_Global_VariableDefinition */
/** @defgroup Wdog_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief WDOG Register address array
 */
static Reg_Wdog_BfType * const Wdog_RegBfPtr = (Reg_Wdog_BfType *)WDOG_BASE_ADDR;
static Reg_Wdog_WType * const Wdog_RegWPtr   = (Reg_Wdog_WType *)WDOG_BASE_ADDR;

/**
 *  @brief WDOG int status flag mask array
 */
static const uint32 Wdog_IntFlagMaskTable[WDOG_INT_MASK_TABLE_SIZE] = {WDOG_CS_INTF_MASK,
                                                                       WDOG_CS_INTF_MASK};

/**
 *  @brief WDOG ISR callback function pointer
 */
static Isr_CbFuncType * Wdog_IsrCb[WDOG_INT_ALL] = {NULL_PTR};

/** @} end of group Wdog_Private_VariableDefinition */

/** @defgroup Wdog_Private_FunctionDeclaration
 *  @{
 */

LOCAL_INLINE Common_ResultStatusType Wdog_WaitConfigCompleted(void);

START_FUNCTION_DECLARATION_RAMSECTION
    static void Wdog_RefreshCount(void)
END_FUNCTION_DECLARATION_RAMSECTION

LOCAL_INLINE void Wdog_UnlockConfig(void);

START_FUNCTION_DECLARATION_RAMSECTION
    static void Wdog_ResetCount(void)
END_FUNCTION_DECLARATION_RAMSECTION

void Wdog_DriverIrqHandler(void);

/** @} end of group Wdog_Private_FunctionDeclaration */

/** @defgroup Wdog_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief      WDOG reset count. WDOG_CNT cannot be written directly, but a write sequence is
 *             allowed for reset the counter to zero.
 *
 * @param      None
 *
 * @return     None
 *
 */
static void Wdog_ResetCount(void)
{
    ASM_KEYWORD("PUSH  {R0, R1, R2}\n"
                "LDR   R0, =0x40052014\n"
                "LDR   R1, =0xA0C4B1D6\n"
                "LDR   R2, =0x1E0D0C7B\n"

                "STR   R1, [R0]\n"
                "STR   R2, [R0]\n"
                "POP  {R0, R1, R2}\n");
}

/**
 * @brief      Wait until configuration update is completed function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
LOCAL_INLINE Common_ResultStatusType Wdog_WaitConfigCompleted(void)
{
    volatile uint32 ULoop          = 0U;
    Common_ResultStatusType RetVal = COMMON_SUCC;
    while ((uint32)COMMON_SET != (uint32)Wdog_RegBfPtr->WDOG_CS.CFGUF)
    {
        if (ULoop > (uint32)WDOG_WAITCONFIG_GOING_CNT)
        {
            RetVal = COMMON_ERR;
            break;
        }
        else
        {
            /* Do nothing */
        }
        ULoop++;
    }

    return RetVal;
}

/**
 * @brief      Refresh WDOG count function.
 *
 * @param      None
 *
 * @return     None
 *
 */
static void Wdog_RefreshCount(void)
{
    uint32 Primask;
    ASMV_KEYWORD("MRS %0, PRIMASK " : "=r"(Primask));
    if (0U == Primask)
    {
        ASMV_KEYWORD("CPSID I" : : : "memory");
    }
    else
    {
        /* Do nothing */
    }
    Wdog_ResetCount();
    if (0U == Primask)
    {
        ASMV_KEYWORD("CPSIE I" : : : "memory");
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Unlock WDOG config update function.
 *
 * @param      None
 *
 * @return     None
 *
 */
LOCAL_INLINE void Wdog_UnlockConfig(void)
{
    __asm("PUSH  {R0, R1, R2}\n"
          "LDR   R0, =0x40052014\n"
          "LDR   R1, =0xB0D9A1C4\n"
          "LDR   R2, =0x1A1E3B0F\n"

          "STR   R1, [R0]\n"
          "STR   R2, [R0]\n"
          "POP  {R0, R1, R2}\n");
}

/**
 * @brief      WDOG interrupt function in vector.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Wdog_DriverIrqHandler(void)
{
    uint32 Primask;

    if (Wdog_IsrCb[WDOG_INT_BEFORERESET] != NULL_PTR)
    {
        Wdog_IsrCb[WDOG_INT_BEFORERESET]();
    }
    else
    {
        /* Do nothing */
    }

    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS |= Wdog_IntFlagMaskTable[WDOG_INT_BEFORERESET];
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/** @} end of group Wdog_Private_FunctionDefinition */

/** @defgroup Wdog_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      WDOG initializes function.
 *
 * @param[in]  InitConfigPtr: Pointer to a WDOG configuration structure.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout or the last configuration has not taken effect.
 *
 */
Common_ResultStatusType Wdog_Init(const Wdog_ConfigType * const InitConfigPtr)
{
    Common_ResultStatusType RetVal = COMMON_SUCC;
    uint32 CsValue                 = Wdog_RegWPtr->WDOG_CS;
    uint32 Primask;

    if (0U == (uint32)Wdog_RegBfPtr->WDOG_CS.CFGUA)
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    if ((COMMON_SUCC == RetVal) && (NULL_PTR != InitConfigPtr))
    {
        /* Clear the bits used for configuration */
        CsValue &=
            ~(WDOG_CS_TSTM_MASK | WDOG_CS_TICEN_MASK | WDOG_CS_CLKS_MASK | WDOG_CS_WINE_MASK |
              WDOG_CS_STOPE_MASK | WDOG_CS_WAITE_MASK | WDOG_CS_DEBUGE_MASK);

        /* Construct CS register new value */
        CsValue |= WDOG_CS_TSTM_SET(InitConfigPtr->TestMode);
        CsValue |= WDOG_CS_TICEN_SET(InitConfigPtr->Ticen);
        CsValue |= WDOG_CS_CLKS_SET(InitConfigPtr->ClkSource);
        CsValue |= WDOG_CS_WINE_SET(InitConfigPtr->WinEnable);
        CsValue |= WDOG_CS_STOPE_SET(InitConfigPtr->Stop);
        CsValue |= WDOG_CS_WAITE_SET(InitConfigPtr->Wait);
        CsValue |= WDOG_CS_DEBUGE_SET(InitConfigPtr->Debug);

        Primask = Common_GetPrimask();
        if (0U == Primask)
        {
            Common_DisableInterrupts();
        }
        else
        {
            /* Do nothing */
        }
        /* unlock config update */
        Wdog_UnlockConfig();
        Wdog_RegWPtr->WDOG_CS = CsValue;
        RetVal                = Wdog_WaitConfigCompleted();
        if (COMMON_SUCC == RetVal)
        {
            Wdog_UnlockConfig();
            Wdog_RegWPtr->WDOG_TMO = InitConfigPtr->TimeoutValue;
            RetVal                 = Wdog_WaitConfigCompleted();
            if (COMMON_SUCC == RetVal)
            {
                if (COMMON_ENABLE == InitConfigPtr->WinEnable)
                {
                    Wdog_UnlockConfig();
                    Wdog_RegWPtr->WDOG_WIN = InitConfigPtr->WindowValue;
                    RetVal                 = Wdog_WaitConfigCompleted();
                }
                else
                {
                    /* Do nothing */
                }
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* Do nothing */
        }
        if (0U == Primask)
        {
            Common_EnableInterrupts();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        RetVal = COMMON_ERR;
    }
    return RetVal;
}

/**
 * @brief      Enable WDOG count function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_Enable(void)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp |= WDOG_CS_WDOGE_MASK;
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }

    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Disable WDOG count function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_Disable(void)
{
    uint32 Primask;
    uint32 Temp;

    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_WDOGE_MASK;
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }

    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Refresh WDOG count function.
 *
 * @param      None
 *
 * @return     None
 *
 */
void Wdog_Refresh(void)
{
    Wdog_RefreshCount();
}

/**
 * @brief      Enable WDOG time interval check function.
 *
 * @param      None
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Operation successfully executed.
 * @retval     COMMON_ERR: Operation execution timeout.
 *
 */
Common_ResultStatusType Wdog_EnableTimeIntervalCheck(void)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp |= WDOG_CS_TICEN_MASK;
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Get WDOG config allow flag status function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: WDOG config allow update or not.
 * @retval     COMMON_SET: Update allowed.
 * @retval     COMMON_RESET: Update not allowed.
 *
 */
Common_FlagStatusType Wdog_GetConfigAllowStatus(void)
{
    return ((Common_FlagStatusType)Wdog_RegBfPtr->WDOG_CS.CFGUA);
}

/**
 * @brief      Set WDOG config allow flag function.
 *
 * @param[in]  Allow: config update control
 *                    - COMMON_ENABLE: enable config update
 *                    - COMMON_DISABLE: disable config update
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlConfigAllow(Common_ControlStateType const Allow)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_CFGUA_MASK;
    Temp |= WDOG_CS_CFGUA_SET((uint32)Allow);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Enable/disable WDOG window mode function.
 *
 * @param[in]  WinEnable: window mode control
 *                        - COMMON_ENABLE: enable window mode
 *                        - COMMON_DISABLE: disable window mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlWindowMode(Common_ControlStateType const WinEnable)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_WINE_MASK;
    Temp |= WDOG_CS_WINE_SET((uint32)WinEnable);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Set WDOG window value function.
 *
 * @param[in]  WindowValue: window value, 32 bits.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetWindowValue(uint32 const WindowValue)
{
    uint32 Primask;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_WIN = WindowValue;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Get WDOG window register value function.
 *
 * @param      None
 *
 * @return     uint32: Window register value.
 *
 */
uint32 Wdog_GetWindowValue(void)
{
    return ((uint32)Wdog_RegWPtr->WDOG_WIN);
}

/**
 * @brief      Set WDOG clock source function.
 *
 * @param[in]  ClkSource: clock source.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetClockSource(Wdog_ClkSourceType const ClkSource)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_CLKS_MASK;
    Temp |= WDOG_CS_CLKS_SET((uint32)ClkSource);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Set WDOG timeout value function.
 *
 * @param[in]  TimeoutValue: timeout value, 32 bits.
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetTimeoutValue(uint32 const TimeoutValue)
{
    uint32 Primask;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Wdog_RegWPtr->WDOG_CNT      = WDOG_UNLOCK_CONFIG_VALUE1;
    Wdog_RegWPtr->WDOG_CNT      = WDOG_UNLOCK_CONFIG_VALUE2;
    Wdog_RegBfPtr->WDOG_TMO.TMO = TimeoutValue;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Get WDOG timeout register value function.
 *
 * @param      None
 *
 * @return     uint32: Timeout register value.
 *
 */
uint32 Wdog_GetTimeoutValue(void)
{
    return ((uint32)Wdog_RegBfPtr->WDOG_TMO.TMO);
}

/**
 * @brief      Configure WDOG behavior in stop mode function.
 *
 * @param[in]  Cmd: stop mode control
 *                  - COMMON_ENABLE: counter continue in stop mode
 *                  - COMMON_DISABLE: counter halt in stop mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlStopMode(Common_ControlStateType const Cmd)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_STOPE_MASK;
    Temp |= WDOG_CS_STOPE_SET((uint32)Cmd);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Configure WDOG behavior in wait mode Function.
 *
 * @param[in]  Cmd: wait mode control
 *                  - COMMON_ENABLE: counter continue in wait mode
 *                  - COMMON_DISABLE: counter halt in wait mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlWaitMode(Common_ControlStateType const Cmd)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_WAITE_MASK;
    Temp |= WDOG_CS_WAITE_SET((uint32)Cmd);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Configure WDOG behavior in debug mode Function.
 *
 * @param[in]  Cmd: debug mode control
 *                  - COMMON_ENABLE: counter continue in debug mode
 *                  - COMMON_DISABLE: counter halt in debug mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ControlDebugMode(Common_ControlStateType const Cmd)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~(uint32)WDOG_CS_DEBUGE_MASK;
    Temp |= WDOG_CS_DEBUGE_SET((uint32)Cmd);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Set WDOG test mode function.
 *
 * @param[in]  TestMode: test mode select
 *                       - WDOG_TST_MODE0: test mode 0, only byte1 and byte0 is used
 *                       - WDOG_TST_MODE1: test mode 1, only byte2 and byte1 is used
 *                       - WDOG_TST_MODE2: test mode 2, only byte3 and byte2 is used
 *                       - WDOG_TST_MODE3: test mode 3, only byte3 is used
 *                       - WDOG_TST_NORMAL: normal mode
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetTestMode(Wdog_TestModeType const TestMode)
{
    uint32 Primask;
    uint32 Temp;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;
    Temp &= ~WDOG_CS_TSTM_MASK;
    Temp |= WDOG_CS_TSTM_SET((uint32)TestMode);
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Get WDOG test/normal mode function.
 *
 * @param      None
 *
 * @return     Wdog_TestModeType: WDOG test/normal mode.
 * @retval     WDOG_TST_MODE0: test mode 0, only byte1 and byte0 is used.
 * @retval     WDOG_TST_MODE1: test mode 1, only byte2 and byte1 is used.
 * @retval     WDOG_TST_MODE2: test mode 2, only byte3 and byte2 is used.
 * @retval     WDOG_TST_MODE3: test mode 3, only byte3 is used.
 * @retval     WDOG_TST_NORMAL: normal mode.
 *
 */
Wdog_TestModeType Wdog_GetTestMode(void)
{
    return ((Wdog_TestModeType)Wdog_RegBfPtr->WDOG_CS.TSTM);
}

/**
 * @brief      Get WDOG free-running counter function.
 *
 * @param      None
 *
 * @return     uint32: Free-running counter value.
 *
 */
uint32 Wdog_GetCounter(void)
{
    return ((uint32)Wdog_RegBfPtr->WDOG_CNT.CNT);
}

/**
 * @brief      Get flag indicates configuration update is completed function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: New configurations update is on-going or taken effect.
 * @retval     COMMON_SET: status set.
 * @retval     COMMON_RESET: status not set.
 *
 */
Common_FlagStatusType Wdog_GetConfigCompletedStatus(void)
{
    return ((Common_FlagStatusType)Wdog_RegBfPtr->WDOG_CS.CFGUF);
}

/**
 * @brief      Get flag indicates all registers are locked or unlocked function.
 *
 * @param      None
 *
 * @return     Common_FlagStatusType: Lock Status.
 * @retval     COMMON_SET: Locked.
 * @retval     COMMON_RESET: Unlocked.
 *
 */
Common_FlagStatusType Wdog_GetLockStatus(void)
{
    return ((1U == (uint32)Wdog_RegBfPtr->WDOG_CS.UNLKF) ? COMMON_RESET : COMMON_SET);
}

/**
 * @brief      Get WDOG int flag function.
 *
 * @param[in]  IntType: int type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: all int type
 *
 * @return     Common_IntStatusType: Interrupt occurred or not.
 * @retval     COMMON_SET: Interrupt occurred.
 * @retval     COMMON_RESET: No interrupt occurred.
 *
 */
Common_IntStatusType Wdog_GetIntStatus(Wdog_IntType const IntType)
{
    return ((Common_IntStatusType)((
        uint32)((Wdog_RegWPtr->WDOG_CS & Wdog_IntFlagMaskTable[IntType]) >> WDOG_CS_INTF_SHIFT)));
}

/**
 * @brief      Clear WDOG int flag function.
 *
 * @param[in]  IntType: int type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: all int type
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_ClearIntStatus(Wdog_IntType const IntType)
{
    uint32 Primask;
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS |= Wdog_IntFlagMaskTable[IntType];
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Set WDOG int mask function.
 *
 * @param[in]  IntType: int type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: all int type
 * @param[in]  IntMask: int mask
 *                      - COMMON_UNMASK: int unmask
 *                      - COMMON_MASK: int mask
 *
 * @return     Common_ResultStatusType: Operation status.
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution timeout.
 *
 */
Common_ResultStatusType Wdog_SetIntMask(Wdog_IntType const IntType,
                                        Common_IntMaskType const IntMask)
{
    uint32 Primask;
    uint32 Temp;
    const uint32 Wdog_IntMaskTable[WDOG_INT_MASK_TABLE_SIZE] = {WDOG_CS_INTE_MASK,
                                                                WDOG_CS_INTE_MASK};

    Temp  = Wdog_RegWPtr->WDOG_CS;
    Temp &= ~WDOG_CS_INTF_MASK;

    if (COMMON_UNMASK == IntMask)
    {
        Temp |= Wdog_IntMaskTable[IntType];
    }
    else
    {
        Temp &= ~Wdog_IntMaskTable[IntType];
    }
    Primask = Common_GetPrimask();
    if (0U == Primask)
    {
        Common_DisableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    /* unlock config update */
    Wdog_UnlockConfig();
    Wdog_RegWPtr->WDOG_CS = Temp;
    if (0U == Primask)
    {
        Common_EnableInterrupts();
    }
    else
    {
        /* Do nothing */
    }
    return (Wdog_WaitConfigCompleted());
}

/**
 * @brief      Install callback function.
 *
 * @param[in]  IntType: select interrupt type
 *                      - WDOG_INT_BEFORERESET: int before reset
 *                      - WDOG_INT_ALL: invalid input
 * @param[in]  CbFun: indicate callback function.
 *
 * @return     None
 *
 */
void Wdog_InstallCallBackFunc(Wdog_IntType const IntType, Isr_CbFuncType * const CbFun)
{
    if (IntType < WDOG_INT_ALL)
    {
        Wdog_IsrCb[IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Wdog_Public_FunctionDefinition */

/** @} end of group WDOG */

/** @} end of group Z20K148MS_Peripheral_Driver */
