/**************************************************************************************************/
/**
 * @file      : Clk_Drv.h
 * @brief     : CLK module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef CLK_DRV_H
#define CLK_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CLK
 *  @{
 */

/** @defgroup Clk_Public_MacroDefinition
 *  @{
 */
#if (defined(DEV_Z20K148MS) || defined(DEV_Z20K146MS))
    #define CLK_DRV_RAW_OSC32K_EXIST (TRUE)
    #define CLK_DRV_EWDT_EXIST (TRUE)
    #define CLK_DRV_XSPI_EXIST (TRUE)
#else
    #define CLK_DRV_RAW_OSC32K_EXIST (FALSE)
    #define CLK_DRV_EWDT_EXIST (FALSE)
    #define CLK_DRV_XSPI_EXIST (FALSE)
#endif
/** @} end of group Clk_Public_MacroDefinition */

/** @defgroup Clk_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief Clock source option
 */
typedef enum
{
    CLK_SRC_NO = 0U,     /*!< None is selected */
    CLK_SRC_LPO32K = 1U, /*!< LPO32K */
    CLK_SRC_OSC32K = 2U, /*!< OSC32K. The clock comes from Raw OSC32K/RTC_CLKIN depended on
                            RTC_CSR[RTC_CKIN_EN] */
    CLK_SRC_FRO64M = 3U, /*!< FRO64M */
    CLK_SRC_OSC = 4U,    /*!< OSC */
    CLK_SRC_PLL = 5U,    /*!< PLL */
    CLK_SRC_SLOW = 6U,   /*!< SLOW CLOCK */
    CLK_SRC_BUS = 7U     /*!< BUS CLOCK */
} Clk_SrcType;

/**
 *  @brief System clock source option
 */
typedef enum
{
    CLK_SYS_FRO64M = 1U, /*!< FRO64M System Clock */
    CLK_SYS_OSC = 2U,    /*!< OSC System Clock */
    CLK_SYS_PLL = 3U     /*!< PLL System Clock */
} Clk_SystemSrcType;

/**
 *  @brief OSC mode option
 */
typedef enum
{
    CLK_OSC_XTAL = 0x0U,   /*!< OSC clock comes from a raw signal of a crystal oscillator. */
    CLK_OSC_EXT_SRC = 0x1U /*!< OSC clock comes from a square wave signal of a external source. */
} Clk_OscModeType;

/**
 *  @brief OSC mode option
 */
typedef enum
{
    CLK_OSC_FREQ_LOW = 0x0U, /*!< OSC clock low frequency mode: (8M,24M] */
    CLK_OSC_FREQ_HIGH = 0x1U /*!< OSC clock high frequency mode: (24M,40M] */
} Clk_OscFreqType;

/**
 *  @brief OSC mode option
 */
typedef enum
{
    CLK_OSC_ITRIM_00 = 0x0U, /*!< Current TRIM Selection 00b for:
                                  Frequency equal to 8MHz. */
    CLK_OSC_ITRIM_01 = 0x1U, /*!< Current TRIM Selection 01b for:
                                  Frequency in (8M,16M] or in (24M,40M] */
    CLK_OSC_ITRIM_10 = 0x2U  /*!< Current TRIM Selection 10b for:
                                  Frequency in (16M,24M] */
} Clk_OscItrimType;

/**
 *  @brief OSC32K clock source option
 */
typedef enum
{
#if CLK_DRV_RAW_OSC32K_EXIST
    CLK_OSC32_SRC_RAW_CST = 0x1U,   /*!< OSC32K configuration mask
                                         for a raw signal of a crystal oscillator */
    CLK_OSC32_SRC_RAW_EXT = 0x401U, /*!< OSC32K configuration mask
                                         for a square wave signal of a external source */
#endif
    CLK_OSC32_SRC_RTC_CLKIN = 0x4000U /*!< OSC32K configuration mask for RTC CLKIN */
} Clk_Osc32kSrcType;

/**
 *  @brief RTC module counter clock source option
 */
typedef enum
{
    CLK_RTC_CNT_OSC32K = 0U, /*!< OSC32K. The clock comes from Raw OSC32K/RTC_CLKIN depended on
                                RTC_CSR[RTC_CKIN_EN] */
    CLK_RTC_CNT_LPO32K = 1U  /*!< LPO32K */
} Clk_RtcCounterClkType;

/**
 *  @brief The action option if loss of clock is detected
 */
typedef enum
{
    CLK_MON_INT = 0U, /*!< Generate interrupt if loss of clock is detected */
    CLK_MON_RST = 1U  /*!< System reset if loss of clock is detected */
} Clk_MonitorActType;

/**
 *  @brief Clock divider option
 */
typedef enum
{
    CLK_DIV_1 = 0U,   /*!< clock divided by 1  */
    CLK_DIV_2 = 1U,   /*!< clock divided by 2  */
    CLK_DIV_3 = 2U,   /*!< clock divided by 3  */
    CLK_DIV_4 = 3U,   /*!< clock divided by 4  */
    CLK_DIV_5 = 4U,   /*!< clock divided by 5  */
    CLK_DIV_6 = 5U,   /*!< clock divided by 6  */
    CLK_DIV_7 = 6U,   /*!< clock divided by 7  */
    CLK_DIV_8 = 7U,   /*!< clock divided by 8  */
    CLK_DIV_9 = 8U,   /*!< clock divided by 9  */
    CLK_DIV_10 = 9U,  /*!< clock divided by 10 */
    CLK_DIV_11 = 10U, /*!< clock divided by 11 */
    CLK_DIV_12 = 11U, /*!< clock divided by 12 */
    CLK_DIV_13 = 12U, /*!< clock divided by 13 */
    CLK_DIV_14 = 13U, /*!< clock divided by 14 */
    CLK_DIV_15 = 14U, /*!< clock divided by 15 */
    CLK_DIV_16 = 15U  /*!< clock divided by 16 */
} Clk_DividerType;

/**
 *  @brief Output clock divider option
 */
typedef enum
{
    CLK_OUT_DIV_1 = 0U, /*!< clock divided by 1 */
    CLK_OUT_DIV_2 = 1U, /*!< clock divided by 2 */
    CLK_OUT_DIV_4 = 2U, /*!< clock divided by 4 */
    CLK_OUT_DIV_8 = 3U  /*!< clock divided by 8 */
} Clk_OutDivType;

/**
 *  @brief Trace clock divider option
 */
typedef enum
{
    CLK_TRACE_DIV_1 = 0U,   /*!< clock divided by 1 */
    CLK_TRACE_DIV_2 = 1U,   /*!< clock divided by 2 */
    CLK_TRACE_DIV_3 = 2U,   /*!< clock divided by 3 */
    CLK_TRACE_DIV_4 = 3U,   /*!< clock divided by 4 */
    CLK_TRACE_DIV_5 = 4U,   /*!< clock divided by 5 */
    CLK_TRACE_DIV_6 = 5U,   /*!< clock divided by 6 */
    CLK_TRACE_DIV_7 = 6U,   /*!< clock divided by 7 */
    CLK_TRACE_DIV_8 = 7U,   /*!< clock divided by 8 */
    CLK_TRACE_DIV_9 = 8U,   /*!< clock divided by 9 */
    CLK_TRACE_DIV_10 = 9U,  /*!< clock divided by 10 */
    CLK_TRACE_DIV_11 = 10U, /*!< clock divided by 11 */
    CLK_TRACE_DIV_12 = 11U, /*!< clock divided by 12 */
    CLK_TRACE_DIV_13 = 12U, /*!< clock divided by 13 */
    CLK_TRACE_DIV_14 = 13U, /*!< clock divided by 14 */
    CLK_TRACE_DIV_15 = 14U, /*!< clock divided by 15 */
    CLK_TRACE_DIV_16 = 15U, /*!< clock divided by 16 */
    CLK_TRACE_DIV_17 = 16U, /*!< clock divided by 17 */
    CLK_TRACE_DIV_18 = 17U, /*!< clock divided by 18 */
    CLK_TRACE_DIV_19 = 18U, /*!< clock divided by 19 */
    CLK_TRACE_DIV_20 = 19U, /*!< clock divided by 20 */
    CLK_TRACE_DIV_21 = 20U, /*!< clock divided by 21 */
    CLK_TRACE_DIV_22 = 21U, /*!< clock divided by 22 */
    CLK_TRACE_DIV_23 = 22U, /*!< clock divided by 23 */
    CLK_TRACE_DIV_24 = 23U, /*!< clock divided by 24 */
    CLK_TRACE_DIV_25 = 24U, /*!< clock divided by 25 */
    CLK_TRACE_DIV_26 = 25U, /*!< clock divided by 26 */
    CLK_TRACE_DIV_27 = 26U, /*!< clock divided by 27 */
    CLK_TRACE_DIV_28 = 27U, /*!< clock divided by 28 */
    CLK_TRACE_DIV_29 = 28U, /*!< clock divided by 29 */
    CLK_TRACE_DIV_30 = 29U, /*!< clock divided by 30 */
    CLK_TRACE_DIV_31 = 30U, /*!< clock divided by 31 */
    CLK_TRACE_DIV_32 = 31U  /*!< clock divided by 32 */
} Clk_TraceDivType;

/**
 *  @brief Output clock source option
 */
typedef enum
{
    CLK_OUT_DISABLE = 0U, /*!< Disable Clock Out From SCC */
    CLK_OUT_FRO64M = 1U,  /*!< FRO64M Clock */
    CLK_OUT_OSC = 2U,     /*!< OSC Clock */
    CLK_OUT_PLL = 3U,     /*!< PLL Clock    */
    CLK_OUT_SLOW = 8U,    /*!< SLOW Clock   */
    CLK_OUT_BUS = 9U,     /*!< BUS Clock    */
    CLK_OUT_CORE = 10U,   /*!< CORE Clock   */
    CLK_OUT_OSC32K = 17U, /*!< OSC32K. The clock comes from Raw OSC32K/RTC_CLKIN depended on
                             RTC_CSR[RTC_CKIN_EN] */
    CLK_OUT_LPO32K = 18U, /*!< LPO32K Clock */
    CLK_OUT_LPO64K = 19U  /*!< LPO64K Clock */
} Clk_OutSrcType;

/**
 *  @brief PLL reference clock selection
 */
typedef enum
{
    CLK_PLL_REF_FRO64M = 0U, /*!< PLL select FRO as reference clock */
    CLK_PLL_REF_OSC = 1U     /*!< PLL select OSC as reference clock */
} Clk_PllRefClkType;

/**
 *  @brief PLL pre-divider type definition
 */
typedef enum
{
    CLK_PLL_PRE_DIV_VALUE_1 = 0U, /*!< PLL pre divider value is 1 */
    CLK_PLL_PRE_DIV_VALUE_2 = 1U, /*!< PLL pre divider value is 2 */
    CLK_PLL_PRE_DIV_VALUE_4 = 2U, /*!< PLL pre divider value is 4 */
    CLK_PLL_PRE_DIV_VALUE_8 = 3U  /*!< PLL pre divider value is 8 */
} Clk_PllPreDivType;

/**
 *  @brief PLL post-divider type definition.
 */
typedef enum
{
    CLK_PLL_POST_DIV_VALUE_6 = 3U,  /*!< PLL post divider value is 6  */
    CLK_PLL_POST_DIV_VALUE_8 = 4U,  /*!< PLL post divider value is 8  */
    CLK_PLL_POST_DIV_VALUE_10 = 5U, /*!< PLL post divider value is 10 */
    CLK_PLL_POST_DIV_VALUE_12 = 6U, /*!< PLL post divider value is 12 */
    CLK_PLL_POST_DIV_VALUE_14 = 7U  /*!< PLL post divider value is 14 */
} Clk_PllPostDivType;

/**
 *  @brief PLL pre-scaler type definition
 */
typedef enum
{
    CLK_PLL_SCALER_VALUE_2 = 1U /*!< PLL pre-scaler value is 2 */
} Clk_PllPreScalerType;

/**
 *  @brief PLL configuration parameters definition
 */
typedef struct
{
    Clk_PllPreDivType    PllPreDivider;  /*!< PLL pre-divider */
    Clk_PllPostDivType   PllPostDivider; /*!< PLL post-divider */
    uint32               PllMultiplier;  /*!< PLL multiplier, range from 8 to 255 */
    Clk_PllRefClkType    PllRefClock;    /*!< PLL reference clock */
    Clk_PllPreScalerType PllPreScaler;   /*!< PLL pre-scaler */
} Clk_PllConfigType;

/**
 *  @brief Clock interrupt type definition
 */
typedef enum
{
    CLK_INT_OSCLOC = 0U,    /*!< OSC loss of clock interrupt */
    CLK_INT_FRO64MLOC = 1U, /*!< FRO64M loss of clock interrupt */
    CLK_INT_SPLLLOL = 2U,   /*!< PLL loss of lock interrupt */
    CLK_INT_ALL = 3U        /*!< all interrupt */
} Clk_IntType;

/**
 *  @brief Modules and system clocks type definition
 *  @note Module define: The definition, value of which is lower than CLK_SLOW,
 *            are only used in function Clk_SetClkDivider().
 *        Clk_Module = Address[15:8] + SourceList[7:0]
 *        SourceList: The lower 8 bits represent the clock source options. Each bit
 *            represents whether a clock source could be selected for the module.
 *            For example, bit 0 means clock source 0 and bit 6 means clock source 6
 *            (bit 7 is reserved). The bits' corresponding clock could be checked
 *            in enum Clk_SrcType.
 *        Address: The higher 8 bits represent the address offset of module's parcc
 *            register (from PARCC base address). More information could be checked
 *            in <Z20K144MS Reference Manual> Chapter 26: Peripheral Access & Reset
 *            & Clock Controller (PARCC).
 *
 *  @note System clock define: Only include CLK_SLOW, CLK_BUS, CLK_CORE.
 *        Clk_SysClk = Encoding[15:8] + Offset[7:0]
 *        Offset: The lower 8 bits represent the divider field offset in SCC_CFG:
 *            DIVSLOW = SCC_CFG[3:0], DIVBUS = SCC_CFG[7:4], DIVCORE = SCC_CFG[11:8]
 *        Encoding: The higher 8 bits are only used for encoding, having no meaning.
 */
typedef enum
{
#if CLK_DRV_EWDT_EXIST
    CLK_EWDT = 0x041FU, /*!< EWDT */
#endif
    CLK_STIM = 0x083FU, /*!< STIM */
    CLK_TIM0 = 0x0C3FU, /*!< TIM0 */
    CLK_TIM1 = 0x103FU, /*!< TIM1 */
    CLK_TIM2 = 0x143FU, /*!< TIM2 */
#if (3U < TIM_INSTANCE_NUM)
    CLK_TIM3 = 0x183FU, /*!< TIM3 */
#endif
#if (0U < MCPWM_INSTANCE_NUM)
    CLK_MCPWM0 = 0x1C3FU, /*!< MCPWM0 */
    CLK_MCPWM1 = 0x203FU, /*!< MCPWM1 */
#endif
#if (2U < MCPWM_INSTANCE_NUM)
    CLK_MCPWM2 = 0x243FU, /*!< MCPWM2 */
#endif
    CLK_TDG0 = 0x2839U, /*!< TDG0 */
#if (1U < TDG_INSTANCE_NUM)
    CLK_TDG1 = 0x2C39U, /*!< TDG1 */
    CLK_TDG2 = 0x3039U, /*!< TDG2 */
#endif
    CLK_CAN0 = 0x3439U, /*!< CAN0 */
    CLK_CAN1 = 0x3839U, /*!< CAN1 */
#if (2U < CAN_INSTANCE_NUM)
    CLK_CAN2 = 0x3C39U, /*!< CAN2 */
    CLK_CAN3 = 0x4039U, /*!< CAN3 */
    CLK_CAN4 = 0x4439U, /*!< CAN4 */
    CLK_CAN5 = 0x4839U, /*!< CAN5 */
#endif
#if (6U < CAN_INSTANCE_NUM)
    CLK_CAN6 = 0x4C39U, /*!< CAN6 */
    CLK_CAN7 = 0x5039U, /*!< CAN7 */
#endif
    CLK_UART0 = 0x5439U, /*!< UART0 */
    CLK_UART1 = 0x5839U, /*!< UART1 */
#if (2U < UART_INSTANCE_NUM)
    CLK_UART2 = 0x5C39U, /*!< UART2 */
    CLK_UART3 = 0x6039U, /*!< UART3 */
    CLK_UART4 = 0x6439U, /*!< UART4 */
    CLK_UART5 = 0x6839U, /*!< UART5 */
#endif
    CLK_SPI0 = 0x6C39U, /*!< SPI0 */
    CLK_SPI1 = 0x7039U, /*!< SPI1 */
#if (2U < SPI_INSTANCE_NUM)
    CLK_SPI2 = 0x7439U, /*!< SPI2 */
    CLK_SPI3 = 0x7839U, /*!< SPI3 */
#endif
#if (4U < SPI_INSTANCE_NUM)
    CLK_SPI4 = 0x7C39U, /*!< SPI4 */
    CLK_SPI5 = 0x8039U, /*!< SPI5 */
#endif
    CLK_I2C0 = 0x8439U, /*!< I2C0 */
#if (1U < I2C_INSTANCE_NUM)
    CLK_I2C1 = 0x8839U, /*!< I2C1 */
    CLK_I2C2 = 0x8C39U, /*!< I2C2 */
    CLK_I2C3 = 0x9039U, /*!< I2C3 */
#endif
#if (0U < I2S_INSTANCE_NUM)
    CLK_I2S0 = 0x9439U, /*!< I2S0 */
    CLK_I2S1 = 0x9839U, /*!< I2S1 */
#endif
    CLK_ADC0 = 0x9C39U, /*!< ADC0 */
#if (1U < ADC_INSTANCE_NUM)
    CLK_ADC1 = 0xA039U, /*!< ADC1 */
    CLK_ADC2 = 0xA439U, /*!< ADC2 */
#endif
    CLK_PFLASH = 0xB849U, /*!< PFLASH */
    CLK_DFLASH = 0xBC49U, /*!< DFLASH */
#if CLK_DRV_XSPI_EXIST
    CLK_XSPI = 0xC029U,   /*!< XSPI */
#endif
    CLK_PORTA = 0xCC99U,  /*!< PORTA */
    CLK_PORTB = 0xD099U,  /*!< PORTB */
    CLK_PORTC = 0xD499U,  /*!< PORTC */
    CLK_PORTD = 0xD899U,  /*!< PORTD */
    CLK_PORTE = 0xDC99U,  /*!< PORTE */
#if (0U < SENT_INSTANCE_NUM)
    CLK_SENT0 = 0xEC39U, /*!< SENT0 */
    CLK_SENT1 = 0xF039U, /*!< SENT1 */
#endif
    /* Below definations are only used for Clk_SetClkDivider() and Clk_GetClkFreq() */
    CLK_SLOW = 0xFF00U, /*!< Slow */
    CLK_BUS = 0xFF04U,  /*!< Bus  */
    CLK_CORE = 0xFF08U  /*!< Core */
} Clk_ModuleType;

/**
 *  @brief The SPLL dither strength type definition
 */
typedef enum
{
    CLK_DITHER_STRENGTH_00 = 0U, /*!< SPLL dither strength +-0.5% with 2 frequency points */
    CLK_DITHER_STRENGTH_01 = 1U, /*!< SPLL dither strength +-1.0% with 2 frequency points */
    CLK_DITHER_STRENGTH_10 = 2U, /*!< SPLL dither strength +-1.5% with 2 frequency points */
    CLK_DITHER_STRENGTH_11 = 3U  /*!< SPLL dither strength +-1.5% with 8 frequency points */
} Clk_PllDitherType;

/**
 *  @brief The Timer offset in register SCM_MISCCTL2 definition
 */
typedef enum
{
#if (0U < MCPWM_INSTANCE_NUM)
    CLK_TIMER_MCPWM0 = 8U,  /*!< MCPWM0 */
    CLK_TIMER_MCPWM1 = 10U, /*!< MCPWM1 */
#endif
    CLK_TIMER_TIM0 = 12U,   /*!< TIM0 */
    CLK_TIMER_TIM1 = 14U,   /*!< TIM1 */
    CLK_TIMER_TIM2 = 16U   /*!< TIM2 */
#if (3U < TIM_INSTANCE_NUM)
                        ,
    CLK_TIMER_TIM3 = 18U   /*!< TIM3 */
#endif
#if (2U < MCPWM_INSTANCE_NUM)
                        ,
    CLK_TIMER_MCPWM2 = 29U  /*!< MCPWM2 */
#endif
} Clk_TimerType;

/**
 *  @brief Timer clock source definition
 */
typedef enum
{
    CLK_TCLK_0 = 0U, /*!< Timer Clock source 0 */
    CLK_TCLK_1 = 1U, /*!< Timer Clock source 1 */
    CLK_TCLK_2 = 2U  /*!< Timer Clock source 2 */
} Clk_TimerClockSourceType;

/**
 *  @brief System clock divider logic fault flag definition
 */
typedef enum
{
    CLK_SYSDIV_FAULT0 = 0U, /*!< System clock divider logic fault flag0 */
    CLK_SYSDIV_FAULT1 = 1U  /*!< System clock divider logic fault flag1 */
} Clk_SysDivFaultType;

/** @} end of group Clk_Public_TypeDefinition*/

/** @defgroup Clk_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Clk_Global_VariableDeclaration */

/** @defgroup Clk_Public_FunctionDeclaration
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
Common_ResultStatusType Clk_EnableFro64m(const Common_ControlStateType StopModeEn);

/**
 * @brief      Config and enable PLL clock.
 *
 * @param[in]  StopModeEn:  Enable/Disable PLL in stop mode.
 *
 * @return     Common_ResultStatusType: Enable result.
 * @retval     COMMON_ERR:  some error
 * @retval     COMMON_SUCC: successful
 *
 */
Common_ResultStatusType Clk_EnablePll(const Common_ControlStateType StopModeEn);

/**
 * @brief      Config and enable OSC clock.
 *
 * @param[in]  Freq: select OSC frequency mode.
 * @param[in]  Itrim: select OSC I-TRIM setting.
 * @param[in]  StopModeEn: Enable/Disable OSC in stop mode.
 * @param[in]  Mode: select OSC work mode for different source type.
 *
 * @return     Common_ResultStatusType: Enable result
 * @retval     COMMON_ERR:  some error
 * @retval     COMMON_SUCC: successful
 *
 */
Common_ResultStatusType Clk_EnableOsc(const Clk_OscFreqType Freq, const Clk_OscItrimType Itrim,
                                      const Common_ControlStateType StopModeEn,
                                      const Clk_OscModeType         Mode);

/**
 * @brief      Enable/Disable OSC noise filter.
 *
 * @param[in]  Cmd: Select command from COMMON_ENABLE/COMMON_DISABLE.
 *
 * @return     none
 *
 */
void Clk_CtrlNoiseFilter(const Common_ControlStateType Cmd);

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
Common_ResultStatusType Clk_SetSysClk(const Clk_SystemSrcType Clk, const uint32 OscFreq);

/**
 * @brief      Get system clock source.
 *
 * @param[in]  none
 *
 * @return     Clk_SystemSrcType: Current system clock source.
 *
 */
Clk_SystemSrcType Clk_GetSysClk(void);

/**
 * @brief      Disable FRO64M clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableFro64m(void);

/**
 * @brief      Disable PLL clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisablePll(void);

/**
 * @brief      Select PLL reference clock.
 *
 * @param[in]  PllRefClk: PLL reference clock.
 *
 * @return     none
 *
 */
void Clk_SetPllRefClk(const Clk_PllRefClkType PllRefClk);

/**
 * @brief      Get PLL output frequency.
 *
 * @param[in]  OscFreq: oscillator frequency when PLL uses OSC as reference clock.
 *
 * @return     uint32: PLL output frequency.
 *
 */
uint32 Clk_GetPllFreq(const uint32 OscFreq);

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
void Clk_ConfigPll(const Clk_PllConfigType *const PllConfig);

/**
 * @brief      Disable OSC clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableOsc(void);

/**
 * @brief      Config and Enable OSC loss of clock monitor.
 *
 * @param[in]  Action: select the action when loss of clock is detected.
 *
 * @return     none
 *
 */
void Clk_EnableOscMonitor(const Clk_MonitorActType Action);

/**
 * @brief      Disable OSC loss of clock monitor.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableOscMonitor(void);

/**
 * @brief      Config and Enable FRO64M loss of clock monitor.
 *
 * @param[in]  Action: select the action when loss of clock is detected.
 *
 * @return     none
 *
 */
void Clk_EnableFro64mMonitor(const Clk_MonitorActType Action);

/**
 * @brief      Disable FRO64M loss of clock monitor.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableFro64mMonitor(void);

/**
 * @brief      Config PLL loss of lock monitor.
 *
 * @param[in]  Action: select the action when loss of lock is detected.
 *
 * @return     none
 *
 */
void Clk_ConfigPllMonitor(const Clk_MonitorActType Action);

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
Common_ResultStatusType Clk_EnableOsc32k(const Clk_Osc32kSrcType OscClk);

/**
 * @brief      Disable OSC32K clock.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableOsc32k(void);

/**
 * @brief      Select input clock for RTC module.
 *
 * @param[in]  RtcCnt: Rtc counter clock.
 *
 * @return     none
 *
 */
void Clk_SelectRtcCounterClk(const Clk_RtcCounterClkType RtcCnt);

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
void Clk_SetClkDivider(const Clk_ModuleType Module, const Clk_DividerType Divider);
/**
 * @brief      Select clock source for module.
 *
 * @param[in]  Module: Select which module to set clock source.
 * @note       Module = CLK_SLOW/CLK_BUS/CLK_CORE is invalid.
 * @param[in]  ClockSource: Select clock source.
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
Common_ResultStatusType Clk_SetModuleSrc(Clk_ModuleType const Module,
                                         Clk_SrcType const    ClockSource);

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
uint32 Clk_GetClkFreq(const Clk_ModuleType Module, const uint32 OscFreq);

/**
 * @brief      Get the clock source status.
 *
 * @param[in]  ClockSource: clock source.
 *
 * @return     Common_FlagStatusType: The clock source status.
 *
 */
Common_FlagStatusType Clk_GetClkStatus(const Clk_SrcType ClockSource);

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
Common_ResultStatusType Clk_WaitClkReady(const Clk_SrcType ClockSource);

/**
 * @brief      Config and Enable clock output.
 *
 * @param[in]  OutSrc:  Select the clock source to be output.
 * @param[in]  Divider: Output clock divider.
 *
 * @return     none
 *
 */
void Clk_EnableClkOut(const Clk_OutSrcType OutSrc, const Clk_OutDivType Divider);

/**
 * @brief      Disable clock output.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableClkOut(void);

/**
 * @brief      Config and Enable Trace Clock Output.
 *
 * @param[in]  Divider: trace clock divider.
 *
 * @return     none
 *
 */
void Clk_EnableTraceClk(const Clk_TraceDivType Divider);

/**
 * @brief      Disable Trace Clock Output.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisableTraceClk(void);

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
void Clk_InstallCallBackFunc(const Clk_IntType IntId, Isr_CbFuncType *const CallBackFunc);

/**
 * @brief      Clear Interrupt status.
 *
 * @param[in]  IntId: select the interrupt.
 * @note       IntId = CLK_INT_ALL is invalid.
 *
 * @return     none
 *
 */
void Clk_ClearIntFlag(const Clk_IntType IntId);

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
                             const Clk_TimerClockSourceType ClkSource);

/**
 * @brief      Configure out of time max wait count value.
 *
 * @param[in]  OotCount: Out of time count.
 * @note:      OotCount = 0 is invalid. The minimum input value is:
 *             200*(SCC_CST[DIVBUS]+1)*(SCC_CST[DIVCORE]+1)+4096.
 *
 * @return     None
 *
 */
void Clk_ConfigOutOfTimeCount(const uint16 OotCount);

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
void Clk_CtrlOutOfTimeReset(const Common_ControlStateType OotEn);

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
Common_FlagStatusType Clk_GetSysDivFaultFlag(const Clk_SysDivFaultType Fault);

/**
 * @brief      Clear System clock divider logic fault flag status.
 *
 * @param[in]  Fault: select the system clock divider logic fault flag.
 *
 * @return     none
 *
 */
void Clk_ClearSysDivFaultFlag(const Clk_SysDivFaultType Fault);

/**
 * @brief      Configure the SPLL dither strength and enable the dither.
 *
 * @param[in]  Dither: select the dither strength.
 *
 * @return     none
 *
 */
void Clk_EnablePllDither(const Clk_PllDitherType Dither);

/**
 * @brief      Disable the SPLL dither.
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Clk_DisablePllDither(void);

/** @} end of group Clk_Public_FunctionDeclaration */

/** @} end of group CLK */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* CLK_DRV_H */
