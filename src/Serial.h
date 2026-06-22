/**************************************************************************************************/
/**
 * @file      : Serial.h
 * @brief     : Example serial file.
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

#ifndef SERIAL_H
#define SERIAL_H

#include "Gpio_Drv.h"
#include "Uart_Drv.h"
#include "Clk_Drv.h"
#include "Sysctrl_Drv.h"
#include <stdio.h>

/* Example print function*/
#define Ex_Print printf

/* UART init for board*/
Common_ResultStatusType Ex_BoardUartInit(void);
#endif /* SERIAL_H */
