/**************************************************************************************************/
/**
 * @file      : Clock_Config.h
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

#ifndef CLOCK_CONFIG_H
#define CLOCK_CONFIG_H

#include "Sysctrl_Drv.h"
#include "Clk_Drv.h"

/* Board clock init function */
Common_ResultStatusType Ex_ClockInit(void);

#endif /* CLOCK_CONFIG_H */
