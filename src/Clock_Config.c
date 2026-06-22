/**************************************************************************************************/
/**
 * @file      : Clock_Config.c
 * @brief     : Example clock file.
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 *
 * @note      : This example contains sample code for customer evaluation purpose only. It is not
 * part of the production code deliverables. The example code is only tested under defined
 * environment with related context of the whole example project. Therefore, it is not guaranteed
 * that the example always works under user environment due to the diversity of hardware and
 * software environment. Do not use pieces copy of the example code without prior and separate
 * verification and validation in user environment.
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Clock_Config.h"
#include "Pflash_Drv.h"
#include "Dflash_Drv.h"

#define CLK_OSC_CLOCK_FREQ (40000000U)
#define CLK_PLL_MULTIPLIER_VALUE  (48U)
#define FLASH_WAITSTATE_96M_VALUE (2U)
#define FLASH_WAITSTATE_64M_VALUE (1U)
#define FLASH_WAITSTATE_MAX_VALUE (4U)

/* Board clock init function */
Common_ResultStatusType Ex_ClockInit(void)
{
    /* PLL parameter structure*/
    const Clk_PllConfigType Pll80M = {
        .PllPreDivider  = CLK_PLL_PRE_DIV_VALUE_4,   /* PLL pre divider value is 4 */
        .PllPostDivider = CLK_PLL_POST_DIV_VALUE_12, /* PLL post divider value is 12 */
        .PllMultiplier  = CLK_PLL_MULTIPLIER_VALUE,  /* PLL multiplier value is 48 */
        .PllRefClock    = CLK_PLL_REF_OSC,           /* PLL select OSC as reference clock */
        .PllPreScaler   = CLK_PLL_SCALER_VALUE_2,    /* PLL prescaler value is 2 */
    };
    Common_ResultStatusType RetVal = COMMON_SUCC;
    Common_ResultStatusType Status = COMMON_SUCC;
    Common_ResultStatusType RetStatus;
    Common_ResultStatusType PflashRetStatus;
    Common_ResultStatusType DflashRetStatus;

    /* Enable OSC40M */
    RetVal = Clk_EnableOsc(CLK_OSC_FREQ_HIGH, CLK_OSC_ITRIM_01, COMMON_ENABLE, CLK_OSC_XTAL);

    if (COMMON_SUCC == RetVal)
    {
        /* Init PLL as 80M */
        Clk_ConfigPll(&Pll80M);

        RetStatus = Clk_EnablePll(COMMON_ENABLE);
        if (COMMON_ERR == RetStatus)
        {
            Status = COMMON_ERR;
        }
        else
        {
            /* Before switching system clock frequency, Set Flash wait-state value to CORE clock <=160M mode 
               to ensure that the next possible operation on the flash is successful and no matter core 
               frequency switches from high to low or low to high  */
            Pflash_SetWaitState(FLASH_WAITSTATE_MAX_VALUE);
            Dflash_SetWaitState(FLASH_WAITSTATE_MAX_VALUE);
            /* Set Core clock */
            Clk_SetClkDivider(CLK_CORE, CLK_DIV_1);
            /* Set bus clock */
            Clk_SetClkDivider(CLK_BUS, CLK_DIV_2);

            RetStatus = Clk_SetSysClk(CLK_SYS_PLL,CLK_OSC_CLOCK_FREQ);
            /* Choose PLL as system clock */
            if (COMMON_ERR == RetStatus)
            {
                Status = COMMON_ERR;
            }
            else
            {
                /* According to the confirmed system clock frequency(based on the real work frequency is 80MHz), 
                   Set Flash wait-state value to CORE clock <=96M mode that is the best suited value 
                   to ensure optimal performance under normal function */
                Pflash_SetWaitState(FLASH_WAITSTATE_96M_VALUE);
                Dflash_SetWaitState(FLASH_WAITSTATE_96M_VALUE);
                /* Set Flash program/erase clock to 8M, please select SLOW clock source when using
                STOP mode function
                */
                Sysctrl_DisableModule(SYSCTRL_PFLASH);
                PflashRetStatus = Clk_SetModuleSrc(CLK_PFLASH, CLK_SRC_FRO64M);
                Sysctrl_DisableModule(SYSCTRL_DFLASH);
                DflashRetStatus = Clk_SetModuleSrc(CLK_DFLASH, CLK_SRC_FRO64M);
                if (COMMON_ERR == PflashRetStatus || COMMON_ERR == DflashRetStatus)
                {
                    Status = COMMON_ERR;
                }
                else
                {
                    Clk_SetClkDivider(CLK_PFLASH, CLK_DIV_8);
                    Sysctrl_EnableModule(SYSCTRL_PFLASH);
                    Clk_SetClkDivider(CLK_DFLASH, CLK_DIV_8);
                    Sysctrl_EnableModule(SYSCTRL_DFLASH);

                    PflashRetStatus = Pflash_Init();
                    DflashRetStatus = Dflash_Init();
                    if (COMMON_ERR == PflashRetStatus || COMMON_ERR == DflashRetStatus)
                    {
                        Status = COMMON_ERR;
                    }
                    else
                    {
                        /* Do nothing*/
                    }
                }
            }
        }
    }
    else
    {
        /* Enable FRO64M */
        RetStatus = Clk_EnableFro64m(COMMON_ENABLE);
        if (COMMON_ERR == RetStatus)
        {
            Status = COMMON_ERR;
        }
        else
        {
            /* Before switching system clock frequency, 
               Set Flash wait-state value to CORE clock <=160M mode 
               to ensure that the next possible operation on the flash is successful 
               and no matter core frequency switches from high to low or low to high  */
            Pflash_SetWaitState(FLASH_WAITSTATE_MAX_VALUE);
            Dflash_SetWaitState(FLASH_WAITSTATE_MAX_VALUE);
            /* Set Core clock */
            Clk_SetClkDivider(CLK_CORE, CLK_DIV_1);
            /* Set bus clock */
            Clk_SetClkDivider(CLK_BUS, CLK_DIV_1);
            /* Select FRO64M as system clock */
            RetStatus = Clk_SetSysClk(CLK_SYS_FRO64M,CLK_OSC_CLOCK_FREQ);
            if (COMMON_ERR == RetStatus)
            {
                Status = COMMON_ERR;
            }
            else
            {
                /* According to the confirmed system clock frequency(based on the FRO64M is 64MHz), 
                   Set Flash wait-state value to CORE clock <=64M mode that is the best suited value 
                   to ensure optimal performance under normal function */
                Pflash_SetWaitState(FLASH_WAITSTATE_64M_VALUE);
                Dflash_SetWaitState(FLASH_WAITSTATE_64M_VALUE);

                /* Set Flash program/erase clock to 8M, please select SLOW clock source when using
                STOP mode function
                */
                Sysctrl_DisableModule(SYSCTRL_PFLASH);
                PflashRetStatus = Clk_SetModuleSrc(CLK_PFLASH, CLK_SRC_FRO64M);
                Sysctrl_DisableModule(SYSCTRL_DFLASH);
                DflashRetStatus = Clk_SetModuleSrc(CLK_DFLASH, CLK_SRC_FRO64M);
                if (COMMON_ERR == PflashRetStatus || COMMON_ERR == DflashRetStatus)
                {
                    Status = COMMON_ERR;
                }
                else
                {
                    Clk_SetClkDivider(CLK_PFLASH, CLK_DIV_8);
                    Sysctrl_EnableModule(SYSCTRL_PFLASH);
                    Clk_SetClkDivider(CLK_DFLASH, CLK_DIV_8);
                    Sysctrl_EnableModule(SYSCTRL_DFLASH);

                    PflashRetStatus = Pflash_Init();
                    DflashRetStatus = Dflash_Init();
                    if (COMMON_ERR == PflashRetStatus || COMMON_ERR == DflashRetStatus)
                    {
                        Status = COMMON_ERR;
                    }
                    else
                    {
                        /* Do nothing*/
                    }
                }
            }
        }
    }
    return Status;
}
