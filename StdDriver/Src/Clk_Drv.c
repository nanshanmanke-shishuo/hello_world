/**************************************************************************************************/
/**
 * @file      : Clk_Drv.c
 * @brief     : CLK module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Clk_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CLK
 *  @{
 */

/** @defgroup Clk_Private_MacroDefinition
 *  @{
 */

#define CLK_NUM_FREQ_LPO32K     (32000U)    /* Frequency of LPO32K */
#define CLK_NUM_FREQ_OSC32K     (32768U)    /* Frequency of OSC32K */
#define CLK_NUM_FREQ_FRO64M     (64000000U) /* Frequency of FRO64M */
#define CLK_NUM_RWSC_SUBTRACTOR (1U)        /* The subtracted value while calculating RWSC value */
#define CLK_NUM_RWSC_DIVIDER    (32000000U) /* The divider value while calculating RWSC value */

#define CLK_VALUE_RWSC_AHB160M (4U)    /* The RWSC value for AHB clock <= 160M */
#define CLK_VALUE_OOT_MIN      (4096U) /* The minimum value for out of time counter */
#define CLK_VALUE_OOT_MULTI    (200U)  /* The multiple value for out of time counter */

#define CLK_KEY_UNLOCK_RTC (0x98670000U) /* RTC unlock sequence for register RTC_LOCKR */
#define CLK_KEY_UNLOCK_SCC (0x5B000000U) /* SCC unlock sequence for SCC registers */
#define CLK_KEY_LOCK_SCC   (0x80000000U) /* SCC lock sequence for SCC registers */

#define CLK_MASK_RTC_INTFLAG        (0x2800UL)    /* RTC interrupt flag mask for register RTC_CSR */
#define CLK_MASK_SCC_INTFLAG        (0x40000UL)   /* SCC interrupt flag mask for SCC registers */
#define CLK_MASK_SCCSM_INTFLAG      (0x03000000U) /* SCC interrupt flag mask for SCC_SM register */
#define CLK_MASK_PLL_LOLINT         (0x200UL)     /* PLL loss of lock interrupt bit mask */
#define CLK_MASK_STOP_EN            (0x2UL)       /* Stop mode enable bit mask of clocks */
#define CLK_MASK_CLOCK_EN           (0x1UL)       /* Clock enable bit mask of clocks */
#define CLK_MASK_SYS_CLOCK          (0x70000UL)   /* System clock mask in SCC_CFG */
#define CLK_MASK_MONITOR_ACT        (0x400UL)     /* Monitor action mask for monitors */
#define CLK_MASK_MONITOR_EN         (0x200UL)     /* Monitor enable mask for monitors */
#define CLK_MASK_MONITOR_INTEN      (0x10UL)      /* Monitor interrupt enable mask for monitors */
#define CLK_MASK_OSC32K_SRC         (0x4401UL)    /* OSC32K reference clock mask */
#define CLK_MASK_RTC_CNT            (0x2UL)       /* RTC counter clock mask */
#define CLK_MASK_SYS_DIVIDER        (0xFUL)       /* System divider mask in SCC_CFG */
#define CLK_MASK_MODULE_TYPE_SRC    (0xFUL)       /* Clk_ModuleType module source list mask */
#define CLK_MASK_PLL_BYPASS         (0x2000000UL) /* PLL bypass mode mask in SCC_SPLLCS */
#define CLK_MASK_PLL_LOCKWIN        (0x7000UL)    /* PLL phase lock window mask in SCC_SPLLCS */
#define CLK_MASK_CLKOUT_LOWFREQ     (0x3U) /* The clock output source mask for OSC32K,LPO32K */
#define CLK_MASK_TIMER_CLK          (3UL) /* The timer clock source mask for register SCM_MISCCTL2*/
#define CLK_MASK_ADDRESS_OSCCS      (0x40064040U) /* Address of SCC_OSCCS */
#define CLK_MASK_ADDRESS_FROCS      (0x40064080U) /* Address of SCC_FRO64MCS */
#define CLK_MASK_ADDRESS_PLLCS      (0x400640C0U) /* Address of SCC_SPLLCS */
#define CLK_MASK_ADDRESS_SM         (0x40064014U) /* Address of SCC_SM */
#define CLK_MASK_OOT_CNT            (0xFFFFUL)    /* Mask of SCC_SM[OOT_CNTVAL] */
#define CLK_MASK_OOT_RST            (0x10000UL)   /* Mask of SCC_SM[OOT_RESET_EN] */
#define CLK_MASK_SYSDIV_FAULT       (0x01000000U) /* System div fault flag start bit in SCC_SM */
#define CLK_SHIFT_LEFT_STOP_EN      (1U)          /* Stop mode enable left shift of clocks */
#define CLK_SHIFT_LEFT_SYS_CLOCK    (16U)         /* System clock left shift in SCC_CFG */
#define CLK_SHIFT_LEFT_MONITOR_ACT  (10U)         /* Monitor action left shift for monitors */
#define CLK_SHIFT_LEFT_RTC_CNT      (1U)          /* RTC counter clock field left shift */
#define CLK_SHIFT_LEFT_OOT_RST      (16U)         /* Out of time reset enable left shift of SCC_SM*/
#define CLK_SHIFT_RIGHT_MODULE_TYPE (8U)          /* Clk_ModuleType module address right shift */

/** @} end of group Clk_Private_MacroDefinition*/

/** @defgroup Clk_Private_TypeDefinition
 *  @{
 */

/** @defgroup Clock_Private_Type
 *  @{
 */
typedef volatile union {
    struct
    {
        uint32 PCKMD : HF_BITS_2;      /* [1:0]          r/w        */
        uint32 RSVD_3_2 : HF_BITS_2;   /* [3:2]          r          */
        uint32 CLKMUX : HF_BITS_3;     /* [6:4]          r/w        */
        uint32 RSVD_7 : HF_BITS_1;     /* [7]            r          */
        uint32 CLKDIV : HF_BITS_4;     /* [11:8]         r/w        */
        uint32 RSVD_15_12 : HF_BITS_4; /* [15:12]        r          */
        uint32 PWLK : HF_BITS_1;       /* [16]           r/w        */
        uint32 RSVD_19_17 : HF_BITS_3; /* [19:17]        r          */
        uint32 PSUPVACEN : HF_BITS_1;  /* [20]           r/w        */
        uint32 PRSTB : HF_BITS_1;      /* [21]           r/w        */
        uint32 RSVD_23_22 : HF_BITS_2; /* [23:22]        r          */
        uint32 PPR : HF_BITS_1;        /* [24]           r/w        */
        uint32 PCLKMUXPR : HF_BITS_1;  /* [25]           r          */
        uint32 PCLKDIVPR : HF_BITS_1;  /* [26]           r          */
        uint32 PSUPVACPR : HF_BITS_1;  /* [27]           r          */
        uint32 RSVD_30_28 : HF_BITS_3; /* [30:28]        r          */
        uint32 LOCK : HF_BITS_1;       /* [31]           r/w        */
    } BF;
    uint32 WORDVAL;
} Clk_ParccRegType;

/** @} end of group Clk_Private_TypeDefinition */

/** @defgroup Clk_Global_VariableDefinition
 *  @{
 */

/** @} end of group Clk_Global_VariableDefinition */

/** @defgroup Clk_Private_VariableDefinition
 *  @{
 */

/**
 *  @brief RTC Register address array
 */
static const Reg_Rtc_BfType *const Clk_RtcRegBfPtr = (Reg_Rtc_BfType *)RTC_BASE_ADDR;
static Reg_Rtc_WType *const        Clk_RtcRegWPtr = (Reg_Rtc_WType *)RTC_BASE_ADDR;

/**
 *  @brief SCM Register address array
 */
static Reg_Scm_BfType *const Clk_ScmRegBfPtr = (Reg_Scm_BfType *)SCM_BASE_ADDR;

/**
 *  @brief SCC Register address array
 */
static Reg_Scc_BfType *const Clk_SccRegBfPtr = (Reg_Scc_BfType *)SCC_BASE_ADDR;
static Reg_Scc_WType *const  Clk_SccRegWPtr = (Reg_Scc_WType *)SCC_BASE_ADDR;

/**
 *  @brief PMU Register address array
 */
static const Reg_Pmu_BfType *const Clk_PmuRegBfPtr = (Reg_Pmu_BfType *)PMU_BASE_ADDR;

/**
 *  @brief SCC ISR callback function pointer array
 */
static Isr_CbFuncType *Clk_SccIsrCbFuncPtr[CLK_INT_ALL] = {NULL_PTR, NULL_PTR, NULL_PTR};

/** @} end of group Clk_Private_VariableDefinition */

/** @defgroup Clk_Private_FunctionDeclaration
 *  @{
 */

LOCAL_INLINE boolean Clk_UnlockRtcRegAccess(void);

LOCAL_INLINE void Clk_LockRtcRegAccess(const boolean SavedUnlockResult);

LOCAL_INLINE boolean Clk_UnlockReg(volatile uint32 *const RegAddress);

LOCAL_INLINE void Clk_LockReg(volatile uint32 *const RegAddress, const boolean SavedUnlockResult);

void Scc_DriverIrqHandler(void);

static uint32 Clk_GetSysClkFreq(const uint32 OscFreq);

static void Clk_BypassPllFilter(void);

/** @} end of group Clk_Private_FunctionDeclaration */

/** @defgroup Clk_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     This function unlocks RTC registers if write access is not allowed.
 *
 * @param[in] None
 *
 * @return    boolean: unlock result.
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Clk_UnlockRtcRegAccess(void)
{
    boolean Ret = FALSE;

    /* Check whether write access of RTC registers is locked */
    if (0U != ((uint32)Clk_RtcRegBfPtr->RTC_LOCKR.LOCK))
    {
        /* Unlock write access */
        Clk_RtcRegWPtr->RTC_LOCKR = CLK_KEY_UNLOCK_RTC;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }
    /* Return whether unlock process is executed */
    return Ret;
}

/**
 * @brief     This function locks the write access of RTC registers.
 *
 * @param[in] SavedUnlockResult: Last unlock process executed result.
 *
 * @return    None
 *
 */
LOCAL_INLINE void Clk_LockRtcRegAccess(const boolean SavedUnlockResult)
{
    /* Lock the write access only when last unlock process executed successfully */
    if (TRUE == SavedUnlockResult)
    {
        /* Lock write access */
        Clk_RtcRegWPtr->RTC_LOCKR = CLK_KEY_LOCK_SCC;
    }
    else
    {
        /* Do nothing */
    }
}
/**
 * @brief     This function unlocks SCC,PARCC registers if write access is not allowed.
 *
 * @param[in] RegAddress: The target register address.
 *
 * @return    boolean: unlock result.
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Clk_UnlockReg(volatile uint32 *const RegAddress)
{
    boolean Ret = FALSE;
    COMMON_ASSERT(NULL_PTR != RegAddress);
    /* Check whether write access of SCC,PARCC registers is locked */
    if (0U != ((*RegAddress) & CLK_KEY_LOCK_SCC))
    {
        /* Unlock write access */
        *RegAddress = CLK_KEY_UNLOCK_SCC;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }
    /* Return whether unlock process is executed */
    return Ret;
}

/**
 * @brief     This function locks the write access of SCC,PARCC registers only if last unlock
 *            process executed successfully.
 *
 * @param[in] RegAddress: The target register address.
 * @param[in] SavedUnlockResult: Last unlock process executed result.
 *
 * @return    None
 *
 */
LOCAL_INLINE void Clk_LockReg(volatile uint32 *const RegAddress, const boolean SavedUnlockResult)
{
    uint32 RegValue;
    COMMON_ASSERT(NULL_PTR != RegAddress);
    /* Lock the write access only when last unlock process executed successfully */
    if (TRUE == SavedUnlockResult)
    {
        RegValue = *RegAddress;
        switch ((uint32)RegAddress)
        {
            case CLK_MASK_ADDRESS_OSCCS:
            case CLK_MASK_ADDRESS_FROCS:
            case CLK_MASK_ADDRESS_PLLCS:
                RegValue &= (~CLK_MASK_SCC_INTFLAG);
                break;
            case CLK_MASK_ADDRESS_SM:
                RegValue &= (~CLK_MASK_SCCSM_INTFLAG);
                break;
            default:
                /* Do nothing */
                break;
        }
        /* Lock write access */
        *RegAddress = (RegValue | CLK_KEY_LOCK_SCC);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief  SCC IRQHandler function
 *
 * @param  none
 *
 * @return none
 *
 */
void Scc_DriverIrqHandler(void)
{
    boolean RegUnlocked;
    /* Handle SCC OSC loss of clock interrupt */
    if (((uint32)COMMON_RESET) != ((uint32)Clk_SccRegBfPtr->SCC_OSCCS.OSCLOC))
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS));
        /* Clear the interrupt flag status */
        Clk_SccRegBfPtr->SCC_OSCCS.OSCLOC = 1U;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS), RegUnlocked);
        /* Calling the callback function of the OSC loss of clock interrupt */
        if (Clk_SccIsrCbFuncPtr[CLK_INT_OSCLOC] != NULL_PTR)
        {
            Clk_SccIsrCbFuncPtr[CLK_INT_OSCLOC]();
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

    /* Handle SCC FRO64M loss of clock interrupt */
    if (((uint32)COMMON_RESET) != ((uint32)Clk_SccRegBfPtr->SCC_FRO64MCS.FRO64MLOC))
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS));
        /* Clear the interrupt flag status */
        Clk_SccRegBfPtr->SCC_FRO64MCS.FRO64MLOC = 1U;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS), RegUnlocked);
        /* Calling the callback function of the FRO64M loss of clock interrupt */
        if (NULL_PTR != Clk_SccIsrCbFuncPtr[CLK_INT_FRO64MLOC])
        {
            Clk_SccIsrCbFuncPtr[CLK_INT_FRO64MLOC]();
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

    /* Handle SCC PLL loss of lock interrupt */
    if (((uint32)COMMON_RESET) != ((uint32)Clk_SccRegBfPtr->SCC_SPLLCS.LOL))
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS));
        /* Clear the interrupt flag status */
        Clk_SccRegBfPtr->SCC_SPLLCS.LOL = 1U;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS), RegUnlocked);
        /* Calling the callback function of the PLL loss of lock interrupt */
        if (NULL_PTR != Clk_SccIsrCbFuncPtr[CLK_INT_SPLLLOL])
        {
            Clk_SccIsrCbFuncPtr[CLK_INT_SPLLLOL]();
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

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief      Get system clock frequency before divider.
 *
 * @param[in]  OscFreq: frequency of the OSC clock.
 *
 * @return     RetVal: the clock frequency. If return 0, there is some error.
 *
 */
static uint32 Clk_GetSysClkFreq(const uint32 OscFreq)
{
    uint32 RetVal = 0U;

    if (((uint32)CLK_SYS_OSC) == ((uint32)Clk_SccRegBfPtr->SCC_CST.SCS))
    {
        RetVal = OscFreq;
    }
    else if (((uint32)CLK_SYS_FRO64M) == ((uint32)Clk_SccRegBfPtr->SCC_CST.SCS))
    {
        RetVal = CLK_NUM_FREQ_FRO64M;
    }
    else if (((uint32)CLK_SYS_PLL) == ((uint32)Clk_SccRegBfPtr->SCC_CST.SCS))
    {
        RetVal = Clk_GetPllFreq(OscFreq);
    }
    else
    {
        /* Do nothing */
    }
    return RetVal;
}

/**
 * @brief      Bypass the SPLL Filter.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
static void Clk_BypassPllFilter(void)
{
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLFILTER));
    /* Bypass the SPLL filter */
    Clk_SccRegBfPtr->SCC_SPLLFILTER.FILTER_BYPASS = 1U;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLFILTER), RegUnlocked);
}
/** @} end of group Clk_Private_FunctionDefinition */

/** @defgroup Clk_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Config and enable FRO64M clock.
 *
 * @param[in]  StopModeEn:  Enable/Disable FRO64M in stop mode.
 *
 * @return     Common_ResultStatusType: Enable result.
 * @retval     COMMON_ERR:  some error
 * @retval     COMMON_SUCC: successful
 *
 */
Common_ResultStatusType Clk_EnableFro64m(const Common_ControlStateType StopModeEn)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_FRO64MCS & ~CLK_MASK_SCC_INTFLAG);
    /* Set the stop mode enable status and Enable FRO64M clock */
    RegVal &= (~CLK_MASK_STOP_EN);
    RegVal |= (((uint32)StopModeEn << CLK_SHIFT_LEFT_STOP_EN) | CLK_MASK_CLOCK_EN);
    Clk_SccRegWPtr->SCC_FRO64MCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS), RegUnlocked);
    /* Wait for clock ready */
    return Clk_WaitClkReady(CLK_SRC_FRO64M);
}

/**
 * @brief      Config and enable PLL clock.
 *
 * @param[in]  StopModeEn:  Enable/Disable PLL in stop mode.
 *
 * @return     Common_ResultStatusType: Enable result
 * @retval     COMMON_ERR:  some error
 * @retval     COMMON_SUCC: successful
 *
 */
Common_ResultStatusType Clk_EnablePll(const Common_ControlStateType StopModeEn)
{
    uint32                  RegVal;
    Common_ResultStatusType RetVal;
    boolean                 RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_SPLLCS & ~CLK_MASK_SCC_INTFLAG);
    /* Set the LOCKWIN to 7U */
    RegVal |= (CLK_MASK_PLL_LOCKWIN);
    /* Disable PLL bypass mode */
    RegVal &= (~CLK_MASK_PLL_BYPASS);
    /* Enable loss of lock detector */
    RegVal |= (CLK_MASK_PLL_LOLINT);
    Clk_SccRegWPtr->SCC_SPLLCS = RegVal;
    /* Bypass the PLL filter */
    Clk_BypassPllFilter();
    /* Set the stop mode enable status and Enable PLL clock */
    RegVal &= (~CLK_MASK_STOP_EN);
    RegVal |= (((uint32)StopModeEn << CLK_SHIFT_LEFT_STOP_EN) | CLK_MASK_CLOCK_EN);
    Clk_SccRegWPtr->SCC_SPLLCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS), RegUnlocked);
    /* Wait for clock ready */
    RetVal = Clk_WaitClkReady(CLK_SRC_PLL);
    /* Clear initial loss of lock flag */
    Clk_ClearIntFlag(CLK_INT_SPLLLOL);
    /* Check loss of lock flag status */
    if ((uint32)COMMON_RESET != (Clk_SccRegWPtr->SCC_SPLLCS & CLK_MASK_SCC_INTFLAG))
    {
        RetVal = COMMON_ERR;
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Config and enable OSC clock.
 *
 * @param[in]  Freq: select OSC frequency mode.
 * @param[in]  Itrim: select OSC I-TRIM setting.
 * @param[in]  StopModeEn: Enable/Disable OSC in stop mode.
 * @param[in]  Mode: select OSC work mode for different source type.
 *
 * @return     Common_ResultStatusType: Enable result.
 * @retval     COMMON_ERR:  some error
 * @retval     COMMON_SUCC: successful
 *
 */
Common_ResultStatusType Clk_EnableOsc(const Clk_OscFreqType Freq, const Clk_OscItrimType Itrim,
                                      const Common_ControlStateType StopModeEn,
                                      const Clk_OscModeType         Mode)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCFG));
    Clk_SccRegBfPtr->SCC_OSCCFG.EXCLKS = (uint32)Mode;
    Clk_SccRegBfPtr->SCC_OSCCFG.HFEN = (uint32)Freq;
    Clk_SccRegBfPtr->SCC_OSCCFG.ITRIM = (uint32)Itrim;
    Clk_SccRegBfPtr->SCC_OSCCFG.OLMEN = 1U;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCFG), RegUnlocked);
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_OSCCS & ~CLK_MASK_SCC_INTFLAG);
    /* Set stop mode enable status and Enable OSC clock */
    RegVal &= (~CLK_MASK_STOP_EN);
    RegVal |= (((uint32)StopModeEn << CLK_SHIFT_LEFT_STOP_EN) | CLK_MASK_CLOCK_EN);
    Clk_SccRegWPtr->SCC_OSCCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS), RegUnlocked);
    /* Wait for clock ready */
    return Clk_WaitClkReady(CLK_SRC_OSC);
}

/**
 * @brief      Enable/Disable OSC noise filter.
 *
 * @param[in]  Cmd: Select command from COMMON_ENABLE/COMMON_DISABLE.
 *
 * @return     none
 *
 */
void Clk_CtrlNoiseFilter(const Common_ControlStateType Cmd)
{
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCFG));
    /* Configure the noise filter */
    Clk_SccRegBfPtr->SCC_OSCCFG.NFEN = (uint32)Cmd;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCFG), RegUnlocked);
}

/**
 * @brief      Select system clock.
 *
 * @param[in]  Clk: select the clock source.
 * @param[in]  OscFreq: frequency of the OSC clock.
 *
 * @return  Common_ResultStatusType: select result.
 * @retval  COMMON_SUCC: the system clock is selected successfully
 * @retval  COMMON_ERR:  selecting failure
 * @note    The selected clock source has to be ready
 *          before call this function.
 * @note    Core divider shall be set before calling this function.
 *          This function will set PFLASH_FCTRL[RWSC] and DFLASH_FCTRL[RWSC] to
 *          an appropriate value.
 *          If the core divider needed to be modified after calling this function,
 *          PFLASH_FCTRL[RWSC] and DFLASH_FCTRL[RWSC] shall be set to 0x4U before
 *          the modification, and they shall be set to an appropriate value after
 *          the modification. Functions Dflash_SetWaitState() and Pflash_SetWaitState()
 *          may help.
 *
 */
Common_ResultStatusType Clk_SetSysClk(const Clk_SystemSrcType Clk, const uint32 OscFreq)
{
    Reg_Dflash_BfType *const ClkDflashRegBfPtr = (Reg_Dflash_BfType *)DFLASH_BASE_ADDR;
    Reg_Pflash_BfType *const ClkPflashRegBfPtr = (Reg_Pflash_BfType *)PFLASH_BASE_ADDR;
    Common_ResultStatusType  RetVal = COMMON_ERR;
    uint32                   TargetFreq, RegValue;
    boolean                  RegUnlocked;
    /* Check whether the selected clock source is ready.
     * Return error status when input clock source is not ready or invalid */
    switch (Clk)
    {
        case CLK_SYS_FRO64M:
            RetVal = Clk_WaitClkReady(CLK_SRC_FRO64M);
            TargetFreq = CLK_NUM_FREQ_FRO64M;
            break;

        case CLK_SYS_OSC:
            RetVal = Clk_WaitClkReady(CLK_SRC_OSC);
            TargetFreq = OscFreq;
            break;

        case CLK_SYS_PLL:
            RetVal = Clk_WaitClkReady(CLK_SRC_PLL);
            TargetFreq = Clk_GetPllFreq(OscFreq);
            break;

        default:
            /* Do nothing */
            break;
    }

    /* Configure the selected clock source as system clock */
    if (COMMON_SUCC == RetVal)
    {
        /* Set the RWSC to a high value before switching */
        ClkDflashRegBfPtr->DFLASH_FCTRL.RWSC = CLK_VALUE_RWSC_AHB160M;
        ClkPflashRegBfPtr->PFLASH_FCTRL.RWSC = CLK_VALUE_RWSC_AHB160M;
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_CFG));
        /* Select system clock source */
        RegValue = (Clk_SccRegWPtr->SCC_CFG & (~CLK_MASK_SYS_CLOCK)) |
                   ((uint32)Clk << CLK_SHIFT_LEFT_SYS_CLOCK);
        Clk_SccRegWPtr->SCC_CFG = RegValue;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_CFG), RegUnlocked);
        /* Set the RWSC to an appropriate value */
        TargetFreq /= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVCORE + 1U);
        TargetFreq += (0U == TargetFreq) ? 1U : 0U;
        ClkDflashRegBfPtr->DFLASH_FCTRL.RWSC =
            ((TargetFreq - CLK_NUM_RWSC_SUBTRACTOR) / CLK_NUM_RWSC_DIVIDER);
        ClkPflashRegBfPtr->PFLASH_FCTRL.RWSC =
            ((TargetFreq - CLK_NUM_RWSC_SUBTRACTOR) / CLK_NUM_RWSC_DIVIDER);
    }
    else
    {
        /* Do nothing */
    }

    return RetVal;
}

/**
 * @brief      Get system clock source.
 *
 * @param[in]  none
 *
 * @return     Clk_SystemSrcType: Current system clock source.
 *
 */
Clk_SystemSrcType Clk_GetSysClk(void)
{
    /* Get the current system clock source */
    const uint32 RetVal = Clk_SccRegBfPtr->SCC_CST.SCS;
    return (Clk_SystemSrcType)RetVal;
}

/**
 * @brief      Disable FRO64M clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableFro64m(void)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_FRO64MCS & ~CLK_MASK_SCC_INTFLAG);
    /* Disable FRO64M clock */
    RegVal &= (~CLK_MASK_CLOCK_EN);
    Clk_SccRegWPtr->SCC_FRO64MCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS), RegUnlocked);
}

/**
 * @brief      Disable PLL clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisablePll(void)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_SPLLCS & ~CLK_MASK_SCC_INTFLAG);
    /* Disable PLL clock */
    RegVal &= (~CLK_MASK_CLOCK_EN);
    Clk_SccRegWPtr->SCC_SPLLCS = RegVal;
    /* Disable PLL loss of lock detector */
    RegVal &= (~CLK_MASK_PLL_LOLINT);
    Clk_SccRegWPtr->SCC_SPLLCS = RegVal;
    /* Clear initial loss of lock flag */
    Clk_ClearIntFlag(CLK_INT_SPLLLOL);
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS), RegUnlocked);
}

/**
 * @brief      Select PLL reference clock.
 *
 * @param[in]  PllRefClk: PLL reference clock.
 *
 * @return     none
 *
 */
void Clk_SetPllRefClk(const Clk_PllRefClkType PllRefClk)
{
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1));
    /*Select OSC or FRO64M as PLL reference clock*/
    Clk_SccRegBfPtr->SCC_SPLLCFG1.REFCKS = (uint32)PllRefClk;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1), RegUnlocked);
}

/**
 * @brief      Get PLL output frequency
 *
 * @param[in]  OscFreq: oscillator frequency when PLL uses OSC as reference clock.
 *
 * @return     uint32: PLL output frequency.
 *
 */
uint32 Clk_GetPllFreq(const uint32 OscFreq)
{
    const uint32 PostDiv = ((uint32)Clk_SccRegBfPtr->SCC_SPLLCFG1.POSTDIV);
    const uint32 PreDiv = ((uint32)Clk_SccRegBfPtr->SCC_SPLLCFG1.PREDIV);
    const uint32 PreScaler = ((uint32)Clk_SccRegBfPtr->SCC_SPLLCFG1.FBPRESEN + 1U);
    const uint32 Mult = ((uint32)Clk_SccRegBfPtr->SCC_SPLLCFG1.MULT);
    const uint32 PllRefClk = ((uint32)Clk_SccRegBfPtr->SCC_SPLLCFG1.REFCKS);
    const uint64 PllOutFreq = ((((PllRefClk * ((uint64)OscFreq)) +
                                 ((1U - (uint64)PllRefClk) * ((uint64)CLK_NUM_FREQ_FRO64M))) *
                                Mult * PreScaler) /
                               ((2ULL * PostDiv) * (1ULL << PreDiv)));
    return (uint32)PllOutFreq;
}

/**
 * @brief      Set PLL output clock configuration.
 *
 * @param[in]  PllConfig: pointer to the PLL configure struct.
 *
 * @return     none
 *
 * @note       According to the following formula to configure the desired PLL out frequency:
 *
 *             PllOutFreq = refClock * Mult * PreScaler / (postDivEnum*preDivEnum)
 *
 *             1. 80M PLL output configuration(use 40M OSC as clock reference)
 *                Clk_PllConfigType PLLOSC40MSet80M =
 *                {
 *                    .PllPreDivider = CLK_PLL_PRE_DIV_VALUE_4,
 *                    .PllPostDivider = CLK_PLL_POST_DIV_VALUE_12,
 *                    .PllMultiplier = 48,
 *                    .PllRefClock = CLK_PLL_REF_OSC,
 *                    .PllPreScaler = CLK_PLL_SCALER_VALUE_2,
 *                };
 *
 *             2. 120M PLL output configuration(use 40M OSC as clock reference)
 *                Clk_PllConfigType PLLOSC40MSet120M =
 *                {
 *                    .PllPreDivider = CLK_PLL_PRE_DIV_VALUE_4,
 *                    .PllPostDivider = CLK_PLL_POST_DIV_VALUE_8,
 *                    .PllMultiplier = 48,
 *                    .PllRefClock = CLK_PLL_REF_OSC,
 *                    .PllPreScaler = CLK_PLL_SCALER_VALUE_2,
 *                };
 *
 */
void Clk_ConfigPll(const Clk_PllConfigType *const PllConfig)
{
    boolean RegUnlocked;
    COMMON_ASSERT(NULL_PTR != PllConfig);
    COMMON_ASSERT(CLK_PLL_SCALER_VALUE_2 == PllConfig->PllPreScaler);
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1));
    /*Set up the PLL configuration register*/
    Clk_SccRegBfPtr->SCC_SPLLCFG1.POSTDIV = (uint32)(PllConfig->PllPostDivider);
    Clk_SccRegBfPtr->SCC_SPLLCFG1.PREDIV = (uint32)(PllConfig->PllPreDivider);
    Clk_SccRegBfPtr->SCC_SPLLCFG1.MULT = PllConfig->PllMultiplier;
    Clk_SccRegBfPtr->SCC_SPLLCFG1.FBPRESEN = (uint32)(PllConfig->PllPreScaler);
    Clk_SccRegBfPtr->SCC_SPLLCFG1.REFCKS = (uint32)(PllConfig->PllRefClock);
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1), RegUnlocked);
}

/**
 * @brief      Disable OSC clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableOsc(void)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_OSCCS & ~CLK_MASK_SCC_INTFLAG);
    /* Disable OSC clock */
    RegVal &= (~CLK_MASK_CLOCK_EN);
    Clk_SccRegWPtr->SCC_OSCCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS), RegUnlocked);
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCFG));
    Clk_SccRegBfPtr->SCC_OSCCFG.OLMEN = 0U;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCFG), RegUnlocked);
}

/**
 * @brief      Config and Enable OSC loss of clock monitor.
 *
 * @param[in]  Action: select the action when loss of clock is detected.
 *
 * @return     none
 *
 */
void Clk_EnableOscMonitor(const Clk_MonitorActType Action)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_OSCCS & ~CLK_MASK_SCC_INTFLAG);
    /* Set action when Loss of clock detected and enable OSC monitor */
    RegVal &= (~CLK_MASK_MONITOR_ACT);
    RegVal |= (((uint32)Action << CLK_SHIFT_LEFT_MONITOR_ACT) | CLK_MASK_MONITOR_EN |
               CLK_MASK_MONITOR_INTEN);
    Clk_SccRegWPtr->SCC_OSCCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS), RegUnlocked);
}

/**
 * @brief      Disable OSC loss of clock monitor.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableOscMonitor(void)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_OSCCS & ~CLK_MASK_SCC_INTFLAG);
    /* Disable OSC monitor */
    RegVal &= (~CLK_MASK_MONITOR_EN);
    Clk_SccRegWPtr->SCC_OSCCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS), RegUnlocked);
}

/**
 * @brief      Config and Enable FRO64M loss of clock monitor.
 *
 * @param[in]  Action: select the action when loss of clock is detected.
 *
 * @return     none
 *
 */
void Clk_EnableFro64mMonitor(const Clk_MonitorActType Action)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_FRO64MCS & ~CLK_MASK_SCC_INTFLAG);
    /* Set action when Loss of clock detected and enable FRO64M monitor */
    RegVal &= (~CLK_MASK_MONITOR_ACT);
    RegVal |= (((uint32)Action << CLK_SHIFT_LEFT_MONITOR_ACT) | CLK_MASK_MONITOR_EN |
               CLK_MASK_MONITOR_INTEN);
    Clk_SccRegWPtr->SCC_FRO64MCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS), RegUnlocked);
}

/**
 * @brief      Disable FRO64M loss of clock monitor.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableFro64mMonitor(void)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_FRO64MCS & ~CLK_MASK_SCC_INTFLAG);
    /* Disable FRO64M monitor */
    RegVal &= (~CLK_MASK_MONITOR_EN);
    Clk_SccRegWPtr->SCC_FRO64MCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS), RegUnlocked);
}

/**
 * @brief      Config PLL loss of lock monitor.
 *
 * @param[in]  Action: select the action when loss of lock is detected.
 *
 * @return     none
 *
 */
void Clk_ConfigPllMonitor(const Clk_MonitorActType Action)
{
    uint32  RegVal;
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS));
    /* Mask flag bits */
    RegVal = (Clk_SccRegWPtr->SCC_SPLLCS & ~CLK_MASK_SCC_INTFLAG);
    /* Set action when Loss of lock detected */
    RegVal &= (~CLK_MASK_MONITOR_ACT);
    RegVal |= (((uint32)Action << CLK_SHIFT_LEFT_MONITOR_ACT) | CLK_MASK_MONITOR_INTEN);
    Clk_SccRegWPtr->SCC_SPLLCS = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS), RegUnlocked);
}

/**
 * @brief      Config and Enable OSC32K clock.
 *
 * @param[in]  OscClk:  Select internal/external mode.
 *
 * @return     Common_ResultStatusType: enable status
 * @retval     COMMON_ERR:  some error
 * @retval     COMMON_SUCC: successful
 *
 */
Common_ResultStatusType Clk_EnableOsc32k(const Clk_Osc32kSrcType OscClk)
{
    uint32  RegVal;
    boolean RtcUnlocked;
    /* Unlock RTC global write lock */
    RtcUnlocked = Clk_UnlockRtcRegAccess();
    /* Mask flag bits */
    RegVal = (Clk_RtcRegWPtr->RTC_CSR & ~CLK_MASK_RTC_INTFLAG);
    /* Select the OSC32K source */
    RegVal &= (~CLK_MASK_OSC32K_SRC);
    RegVal |= ((uint32)OscClk);
    Clk_RtcRegWPtr->RTC_CSR = RegVal;
    /* Lock the register */
    Clk_LockRtcRegAccess(RtcUnlocked);

    return Clk_WaitClkReady(CLK_SRC_OSC32K);
}

/**
 * @brief      Disable OSC32K clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableOsc32k(void)
{
    uint32  RegVal;
    boolean RtcUnlocked;
    /* Unlock RTC global write lock */
    RtcUnlocked = Clk_UnlockRtcRegAccess();
    /* Mask flag bits */
    RegVal = (Clk_RtcRegWPtr->RTC_CSR & ~CLK_MASK_RTC_INTFLAG);
    /* Disable OSC32K */
    RegVal &= (~CLK_MASK_OSC32K_SRC);
    Clk_RtcRegWPtr->RTC_CSR = RegVal;
    /* Lock the register */
    Clk_LockRtcRegAccess(RtcUnlocked);
}

/**
 * @brief      Select input clock for RTC module.
 *
 * @param[in]  RtcCnt: Rtc counter clock.
 *
 * @return     none
 *
 */
void Clk_SelectRtcCounterClk(const Clk_RtcCounterClkType RtcCnt)
{
    uint32  RegVal;
    boolean RtcUnlocked;
    /* Unlock RTC global write lock */
    RtcUnlocked = Clk_UnlockRtcRegAccess();
    /* Mask flag bits */
    RegVal = (Clk_RtcRegWPtr->RTC_CSR & ~CLK_MASK_RTC_INTFLAG);
    /* Select RTC counter clock source */
    RegVal &= (~CLK_MASK_RTC_CNT);
    RegVal |= (((uint32)RtcCnt) << CLK_SHIFT_LEFT_RTC_CNT);
    Clk_RtcRegWPtr->RTC_CSR = RegVal;
    /* Lock the register */
    Clk_LockRtcRegAccess(RtcUnlocked);
}

/**
 * @brief      Set clock divider.
 *
 * @param[in]  Module: select the module or the system clock node.
 * @param[in]  Divider: Select the clock divider: CLK_DIV_1...CLK_DIV_16.
 *
 * @return     none
 *
 * @note       This function will use registers of PARCC module, which are also
 *             used in SystemCtrl driver. User needs to add mutually-exclusive logic
 *             for this function and SystemCtrl functions:
 *             - Sysctrl_ResetModule()
 *             - Sysctrl_EnableModule()
 *             - Sysctrl_EnableModuleWithOffInStopMode()
 *             - Sysctrl_DisableModule()
 *             - Sysctrl_ModuleWriteControl()
 *
 */
void Clk_SetClkDivider(const Clk_ModuleType Module, const Clk_DividerType Divider)
{
    Clk_ParccRegType *const ClkParccRegPtr =
        (Clk_ParccRegType *)(PARCC_BASE_ADDR + ((uint32)Module >> CLK_SHIFT_RIGHT_MODULE_TYPE));
    boolean RegUnlocked;
    uint32  RegValue;
    if (Module < CLK_SLOW)
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(ClkParccRegPtr->WORDVAL));
        /* Set the divider and lock the register */
        ClkParccRegPtr->BF.CLKDIV = (uint32)Divider;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(ClkParccRegPtr->WORDVAL), RegUnlocked);
    }
    else
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_CFG));
        /* Set the divider and lock the register */
        RegValue = Clk_SccRegWPtr->SCC_CFG;
        RegValue &= ~(CLK_MASK_SYS_DIVIDER << ((uint32)Module & CLK_MASK_MODULE_TYPE_SRC));
        RegValue |= ((uint32)Divider << ((uint32)Module & CLK_MASK_MODULE_TYPE_SRC));
        Clk_SccRegWPtr->SCC_CFG = RegValue;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_CFG), RegUnlocked);
    }
}

/**
 * @brief      Select clock source for module.
 *
 * @param[in]  Module: select which module to set clock source.
 * @note       Module = CLK_SLOW/CLK_BUS/CLK_CORE is invalid.
 * @param[in]  ClockSource: select clock source.
 *
 * @return     Common_ResultStatusType: select result
 * @retval     COMMON_SUCC: successful
 * @retval     COMMON_ERR:  the input parameter is unreasonable
 *
 * @note       This function will use registers of PARCC module, which are also
 *             used in SystemCtrl driver. User needs to add mutually-exclusive logic
 *             for this function and SystemCtrl functions:
 *             - Sysctrl_ResetModule()
 *             - Sysctrl_EnableModule()
 *             - Sysctrl_EnableModuleWithOffInStopMode()
 *             - Sysctrl_DisableModule()
 *             - Sysctrl_ModuleWriteControl()
 *
 */
Common_ResultStatusType Clk_SetModuleSrc(const Clk_ModuleType Module, const Clk_SrcType ClockSource)
{
    Clk_ParccRegType *const ClkParccRegPtr =
        (Clk_ParccRegType *)(PARCC_BASE_ADDR + ((uint32)Module >> CLK_SHIFT_RIGHT_MODULE_TYPE));
    Common_ResultStatusType RetVal = COMMON_SUCC;
    boolean                 RegUnlocked;
    COMMON_ASSERT(Module < CLK_SLOW);
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(ClkParccRegPtr->WORDVAL));
    /* Select the clock source if that source is valid for the module.
     * Details could be found in enum Clk_ModuleType. */
    if (((uint32)Module & (1UL << (uint32)ClockSource)) != 0U)
    {
        ClkParccRegPtr->BF.CLKMUX = (uint32)ClockSource;
    }
    else
    {
        RetVal = COMMON_ERR;
    }
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(ClkParccRegPtr->WORDVAL), RegUnlocked);

    return RetVal;
}

/**
 * @brief      Get the frequency of a module functional clock or a system clock node.
 *
 * @param[in]  Module: select the module or the system clock node.
 * @param[in]  OscFreq: frequency of the OSC clock.
 *
 * @return     uint32: The clock frequency.
 * @note       If return value is 0, there is some error.
 *
 */
uint32 Clk_GetClkFreq(const Clk_ModuleType Module, const uint32 OscFreq)
{
    const Clk_ParccRegType *const ClkParccRegPtr =
        (Clk_ParccRegType *)(PARCC_BASE_ADDR + ((uint32)Module >> CLK_SHIFT_RIGHT_MODULE_TYPE));

    uint32 Freq = 0U;
    uint32 Divider;

    /* Get the frequency of module nodes */
    if (Module < CLK_SLOW)
    {
        Divider = (((uint32)ClkParccRegPtr->BF.CLKDIV) + 1U);
        switch ((uint32)ClkParccRegPtr->BF.CLKMUX)
        {
            case ((uint32)CLK_SRC_LPO32K):
                Freq = CLK_NUM_FREQ_LPO32K;
                break;

            case ((uint32)CLK_SRC_OSC32K):
                Freq = CLK_NUM_FREQ_OSC32K;
                break;

            case ((uint32)CLK_SRC_FRO64M):
                Freq = CLK_NUM_FREQ_FRO64M;
                break;

            case ((uint32)CLK_SRC_OSC):
                Freq = OscFreq;
                break;

            case ((uint32)CLK_SRC_PLL):
                Freq = Clk_GetPllFreq(OscFreq);
                break;

            case ((uint32)CLK_SRC_SLOW):
                Divider *= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVCORE + 1U);
                Divider *= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVSLOW + 1U);
                Freq = Clk_GetSysClkFreq(OscFreq);
                break;

            case ((uint32)CLK_SRC_BUS):
                Divider *= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVCORE + 1U);
                Divider *= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVBUS + 1U);
                Freq = Clk_GetSysClkFreq(OscFreq);
                break;

            default:
                /* Do nothing */
                break;
        }
    }
    /* Get the frequency of system nodes */
    else
    {
        Divider = ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVCORE + 1U);
        Freq = Clk_GetSysClkFreq(OscFreq);
        if (CLK_SLOW == Module)
        {
            Divider *= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVSLOW + 1U);
        }
        else if (CLK_BUS == Module)
        {
            Divider *= ((uint32)Clk_SccRegBfPtr->SCC_CST.DIVBUS + 1U);
        }
        else
        {
            /* Do nothing */
        }
    }

    return (Freq / Divider);
}

/**
 * @brief      Get the clock source status.
 *
 * @param[in]  ClockSource: clock source.
 *
 * @return     Common_FlagStatusType: The clock source status.
 *
 */
Common_FlagStatusType Clk_GetClkStatus(const Clk_SrcType ClockSource)
{
    uint32 Status = ((uint32)COMMON_RESET);
    switch (ClockSource)
    {
        case CLK_SRC_LPO32K:
            Status = (uint32)Clk_PmuRegBfPtr->PMU_LPO_32K_CFG.LPO_CLK_READY;
            break;

        case CLK_SRC_FRO64M:
            Status = (uint32)Clk_SccRegBfPtr->SCC_FRO64MCS.FRO64MRDY;
            break;

        case CLK_SRC_OSC32K:
            /* Get ready status of OSC32K */
            if (0U == ((uint32)Clk_RtcRegBfPtr->RTC_CSR.RTC_CKIN_EN))
            {
#if CLK_DRV_RAW_OSC32K_EXIST
                Status = (uint32)Clk_RtcRegBfPtr->RTC_CSR.OSC_RDY;
#else
                /* RAW OSC32K not existed. Do nothing */
#endif
            }
            /* Get ready status of OSC32K from RTC clock in source */
            else
            {
                Status = (uint32)Clk_RtcRegBfPtr->RTC_CSR.RTC_CLKIN_RDY;
            }
            break;

        case CLK_SRC_OSC:
            Status = (uint32)Clk_SccRegBfPtr->SCC_OSCCS.OSCRDY;
            break;

        case CLK_SRC_PLL:
            Status = (uint32)Clk_SccRegBfPtr->SCC_SPLLCS.SPLLRDY;
            break;

        default:
            /* Do nothing */
            break;
    }

    return (Common_FlagStatusType)Status;
}

/**
 * @brief      Wait the clock source status until it is ready.
 *
 * @param[in]  ClockSource: the clock source to be waited.
 *
 * @return     Common_ResultStatusType: clock ready status
 * @retval     COMMON_SUCC: the clock is ready
 * @retval     COMMON_ERR: clock wait time out
 *
 */
Common_ResultStatusType Clk_WaitClkReady(const Clk_SrcType ClockSource)
{
    volatile uint32         localCnt = 0U;
    Common_ResultStatusType retVal = COMMON_SUCC;
    /* Wait the selected clock to be ready. If the clock is ready before max waiting time,
     * the function will stop waiting and return success status. Otherwise, the function
     * will return error status. */
    switch (ClockSource)
    {
        case CLK_SRC_LPO32K:
            while (0U == ((uint32)Clk_PmuRegBfPtr->PMU_LPO_32K_CFG.LPO_CLK_READY))
            {
                if (localCnt > CLK_TIMEOUT_WAIT_CNT)
                {
                    retVal = COMMON_ERR;
                    break;
                }
                else
                {
                    localCnt++;
                }
            }
            break;

        case CLK_SRC_FRO64M:
            while (0U == ((uint32)Clk_SccRegBfPtr->SCC_FRO64MCS.FRO64MRDY))
            {
                if (localCnt > CLK_TIMEOUT_WAIT_CNT)
                {
                    retVal = COMMON_ERR;
                    break;
                }
                else
                {
                    localCnt++;
                }
            }
            break;

        case CLK_SRC_OSC32K:
            if (0U == ((uint32)Clk_RtcRegBfPtr->RTC_CSR.RTC_CKIN_EN))
            {
#if CLK_DRV_RAW_OSC32K_EXIST
                while (0U == ((uint32)Clk_RtcRegBfPtr->RTC_CSR.OSC_RDY))
                {
                    if (localCnt > CLK_TIMEOUT_WAIT_CNT_OSC32K)
                    {
                        retVal = COMMON_ERR;
                        break;
                    }
                    else
                    {
                        localCnt++;
                    }
                }
#else
                retVal = COMMON_ERR;
#endif
            }
            else
            {
                while (0U == ((uint32)Clk_RtcRegBfPtr->RTC_CSR.RTC_CLKIN_RDY))
                {
                    if (localCnt > CLK_TIMEOUT_WAIT_CNT)
                    {
                        retVal = COMMON_ERR;
                        break;
                    }
                    else
                    {
                        localCnt++;
                    }
                }
            }
            break;

        case CLK_SRC_OSC:
            while (0UL == ((uint32)Clk_SccRegBfPtr->SCC_OSCCS.OSCRDY))
            {
                if (localCnt > CLK_TIMEOUT_WAIT_CNT)
                {
                    retVal = COMMON_ERR;
                    break;
                }
                else
                {
                    localCnt++;
                }
            }
            break;

        case CLK_SRC_PLL:
            while (0U == ((uint32)Clk_SccRegBfPtr->SCC_SPLLCS.SPLLRDY))
            {
                if (localCnt > CLK_TIMEOUT_WAIT_CNT)
                {
                    retVal = COMMON_ERR;
                    break;
                }
                else
                {
                    localCnt++;
                }
            }
            break;

        default:
            /* Return error status when input clock source is invalid */
            retVal = COMMON_ERR;
            break;
    }
    return retVal;
}

/**
 * @brief      Config and Enable clock output.
 *
 * @param[in]  OutSrc:  Select the clock source to be output.
 * @param[in]  Divider: Output clock divider.
 *
 * @return     none
 *
 */
void Clk_EnableClkOut(const Clk_OutSrcType OutSrc, const Clk_OutDivType Divider)
{
    /* Disable clock out before configuration */
    Clk_ScmRegBfPtr->SCM_CHIPCTL.CLKOUTEN = 0U;
    /* Configure the selected clock source as clock out source */
    if (OutSrc <= CLK_OUT_CORE)
    {
        Clk_ScmRegBfPtr->SCM_CHIPCTL.CLKOUTSEL = 0U;
        Clk_SccRegBfPtr->SCC_CLKOUTCFG.CLKOUTSEL = (uint32)OutSrc;
    }
    else
    {
        Clk_ScmRegBfPtr->SCM_CHIPCTL.CLKOUTSEL = (uint32)OutSrc & CLK_MASK_CLKOUT_LOWFREQ;
    }

    Clk_ScmRegBfPtr->SCM_CHIPCTL.CLKOUTDIV = (uint32)Divider;

    /* Enable clock out */
    Clk_ScmRegBfPtr->SCM_CHIPCTL.CLKOUTEN = 1U;
}

/**
 * @brief      Disable clock output.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableClkOut(void)
{
    Clk_ScmRegBfPtr->SCM_CHIPCTL.CLKOUTEN = 0U;
}

/**
 * @brief      Config and Enable Trace Clock Output.
 *
 * @param[in]  Divider: trace clock divider.
 *
 * @return     none
 *
 */
void Clk_EnableTraceClk(const Clk_TraceDivType Divider)
{
    Clk_ScmRegBfPtr->SCM_MISCCTL1.TRACE_CLK_DIV = (uint32)Divider;
    Clk_ScmRegBfPtr->SCM_MISCCTL1.TRACE_CLK_EN = 1U;
}

/**
 * @brief      Disable Trace Clock Output.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableTraceClk(void)
{
    Clk_ScmRegBfPtr->SCM_MISCCTL1.TRACE_CLK_EN = 0U;
}

/**
 * @brief      Install call back function.
 *
 * @param[in]  IntId: select the interrupt.
 * @note       IntId = CLK_INT_ALL is invalid.
 * @param[in]  CallBackFunc: pointer to callback function.
 *
 * @return     none
 *
 */
void Clk_InstallCallBackFunc(const Clk_IntType IntId, Isr_CbFuncType *const CallBackFunc)
{
    COMMON_ASSERT(NULL_PTR != CallBackFunc);
    /* Make sure the interrupt type is valid */
    if (IntId < CLK_INT_ALL)
    {
        Clk_SccIsrCbFuncPtr[IntId] = CallBackFunc;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Clear Interrupt status.
 *
 * @param[in]  IntId: select the interrupt.
 * @note       IntId = CLK_INT_ALL is invalid.
 *
 * @return     none
 *
 */
void Clk_ClearIntFlag(const Clk_IntType IntId)
{
    boolean RegUnlocked;
    if (CLK_INT_OSCLOC == IntId)
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS));
        /* Clear the interrupt flag status */
        Clk_SccRegBfPtr->SCC_OSCCS.OSCLOC = 1U;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_OSCCS), RegUnlocked);
    }
    else if (CLK_INT_FRO64MLOC == IntId)
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS));
        /* Clear the interrupt flag status */
        Clk_SccRegBfPtr->SCC_FRO64MCS.FRO64MLOC = 1U;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_FRO64MCS), RegUnlocked);
    }
    else if (CLK_INT_SPLLLOL == IntId)
    {
        /* Unlock the register */
        RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS));
        /* Clear the interrupt flag status */
        Clk_SccRegBfPtr->SCC_SPLLCS.LOL = 1U;
        /* Lock the register */
        Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCS), RegUnlocked);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Select clock source for Timer input
 *
 * @param[in]  TimerType: Select timer type
 * @param[in]  ClkSource: Select timer clock source
 *
 * @return     None
 *
 * @note       This function will use registers of SCM module, which are also
 *             used in SCM driver. User needs to add mutually-exclusive logic
 *             for this function and SCM functions:
 *             - Scm_SetTim2Ch1Selection()
 *             - Scm_SramInitControl()
 */
void Clk_SelectTimerClockSrc(const Clk_TimerType            TimerOffset,
                             const Clk_TimerClockSourceType ClkSource)
{
    Reg_Scm_WType *const ClkScmRegWPtr = (Reg_Scm_WType *)SCM_BASE_ADDR;
    ClkScmRegWPtr->SCM_MISCCTL2 &= (~(CLK_MASK_TIMER_CLK << (uint32)TimerOffset));
    ClkScmRegWPtr->SCM_MISCCTL2 |= ((uint32)ClkSource << (uint32)TimerOffset);
}

/**
 * @brief      Configure out of time max wait count value.
 *
 * @param[in]  OotCount: Out of time count.
 * @note:      OotCount = 0 is invalid. The minimum input value is:
 *             200*(SCC_CST[DIVBUS]+1)*(SCC_CST[DIVCORE]+1)+4096.
 *
 * @return     None
 *
 *
 */
void Clk_ConfigOutOfTimeCount(const uint16 OotCount)
{
    boolean RegUnlocked;
    uint32  RegVal;
#if defined(DEV_ERROR_DETECT)
    const uint16 DivBus = Clk_SccRegBfPtr->SCC_CST.DIVBUS;
    const uint16 DivCore = Clk_SccRegBfPtr->SCC_CST.DIVCORE;
    const uint16 MinOotValue =
        CLK_VALUE_OOT_MIN + (CLK_VALUE_OOT_MULTI * (DivBus + 1U) * (DivCore + 1U));
    COMMON_ASSERT(MinOotValue <= OotCount);
#endif
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SM));
    /* Configure the out of time max wait count value */
    RegVal = Clk_SccRegWPtr->SCC_SM & (~CLK_MASK_SCCSM_INTFLAG);
    RegVal &= (~CLK_MASK_OOT_CNT);
    RegVal |= (uint32)OotCount;
    Clk_SccRegWPtr->SCC_SM = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SM), RegUnlocked);
}

/**
 * @brief      Control the enable status of the out of time reset.
 *
 * @param[in]  OotCount: Out of time enablement.
 *                     - COMMON_ENABLE
 *                     - COMMON_DISABLE
 *
 * @return     None
 *
 * @note       Before enable the out of time reset. Make sure out of time max wait count value
 *             is not 0U (default value is 0x1F00U and could be configured by function
 *             Clk_ConfigOutOfTimeCount), or it will cause reset immediately.
 */
void Clk_CtrlOutOfTimeReset(const Common_ControlStateType OotEn)
{
    boolean RegUnlocked;
    uint32  RegVal;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SM));
    /* Control the enable status of the out of time reset */
    RegVal = Clk_SccRegWPtr->SCC_SM & (~CLK_MASK_SCCSM_INTFLAG);
    RegVal &= (~CLK_MASK_OOT_RST);
    RegVal |= ((uint32)OotEn) << CLK_SHIFT_LEFT_OOT_RST;
    Clk_SccRegWPtr->SCC_SM = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SM), RegUnlocked);
}

/**
 * @brief      Get System clock divider logic fault flag status.
 *
 * @param[in]  Fault: select the system clock divider logic fault flag.
 *
 * @return     The fault flag status.
 * @retval     COMMON_SET: the selected logic fault flag asserted.
 * @retval     COMMON_RESET: the selected logic fault flag not asserted.
 *
 */
Common_FlagStatusType Clk_GetSysDivFaultFlag(const Clk_SysDivFaultType Fault)
{
    Common_FlagStatusType RegStatus;
    if (0UL == (Clk_SccRegWPtr->SCC_SM & (CLK_MASK_SYSDIV_FAULT << ((uint32)Fault))))
    {
        RegStatus = COMMON_RESET;
    }
    else
    {
        RegStatus = COMMON_SET;
    }

    return RegStatus;
}

/**
 * @brief      Clear System clock divider logic fault flag status.
 *
 * @param[in]  Fault: select the system clock divider logic fault flag.
 *
 * @return     none
 *
 */
void Clk_ClearSysDivFaultFlag(const Clk_SysDivFaultType Fault)
{
    boolean RegUnlocked;
    uint32  RegVal;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SM));
    /* Clear the selected fault flag */
    RegVal = Clk_SccRegWPtr->SCC_SM & (~CLK_MASK_SCCSM_INTFLAG);
    RegVal |= (CLK_MASK_SYSDIV_FAULT << ((uint32)Fault));
    Clk_SccRegWPtr->SCC_SM = RegVal;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SM), RegUnlocked);
}

/**
 * @brief      Configure the SPLL dither strength and enable the dither.
 *
 * @param[in]  Dither: select the dither strength.
 *
 * @return     none
 *
 */
void Clk_EnablePllDither(const Clk_PllDitherType Dither)
{
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1));
    /* Configure the SPLL dither strength and enable */
    Clk_SccRegBfPtr->SCC_SPLLCFG1.DITHER = (uint32)Dither;
    Clk_SccRegBfPtr->SCC_SPLLCFG1.DITHER_BYPASS = 0U;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1), RegUnlocked);
}

/**
 * @brief      Disable the SPLL dither.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisablePllDither(void)
{
    boolean RegUnlocked;
    /* Unlock the register */
    RegUnlocked = Clk_UnlockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1));
    /* Disable the SPLL dither */
    Clk_SccRegBfPtr->SCC_SPLLCFG1.DITHER_BYPASS = 1U;
    /* Lock the register */
    Clk_LockReg((volatile uint32 *)&(Clk_SccRegWPtr->SCC_SPLLCFG1), RegUnlocked);
}

/** @} end of group Clk_Public_FunctionDefinition */

/** @} end of group CLK */

/** @} end of group Z20K148MS_Peripheral_Driver */
