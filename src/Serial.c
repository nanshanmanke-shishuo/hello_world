/**************************************************************************************************/
/**
 * @file      : Serial.c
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
#include "Serial.h"

Common_ResultStatusType Ex_BoardUartInit(void)
{
    /* UART configuration*/
    const Uart_ConfigType UartConfig = {
        .BaudRate        = 9600,             /* UART baud rate: 9600 */
        .DataBits        = UART_DATABITS_8,  /* UART data bits length: 8 bits */
        .Parity          = UART_PARITY_NONE, /* UART parity: none */
        .StopBits        = UART_STOPBITS_1,  /* UART stop bits length: 1 bit */
        .AutoFlowControl = COMMON_DISABLE,   /* UART flow control: disable */
        .OscFreq         = 40000000          /* UART function clock freq: 40000000 */
    };

    /* UART FIFO configuration */
    const Uart_FifoConfigType FifoConfig = {
        .FifoEnable = COMMON_ENABLE,     /* Enable FIFO function*/
        .TxFifoReset = COMMON_ENABLE,    /* Enable reset tx FIFO */
        .RxFifoReset = COMMON_ENABLE,    /* Enable reset rx FIFO */
        .FifoTet = 16U,                  /* TX Empty trigger level */
        .FifoRt = 0U                     /* RCVR trigger level */
    };

    Common_ResultStatusType Status = COMMON_SUCC;
    Common_ResultStatusType RetStatus;

    /* 1. Disable UART */
    Sysctrl_DisableModule(SYSCTRL_UART1);
    /* 2. Reset UART */
    Sysctrl_ResetModule(SYSCTRL_UART1);

    /* 3. Set and enable UART clock */
    RetStatus = Clk_SetModuleSrc(CLK_UART1, CLK_SRC_OSC);
    if (COMMON_ERR == RetStatus)
    {
        Status = COMMON_ERR;
    }
    else
    {
        Clk_SetClkDivider(CLK_UART1, CLK_DIV_1);
        Sysctrl_EnableModule(SYSCTRL_UART1);

        /* 4. Initialize UART and enable it */
        Uart_Init(UART1_ID, &UartConfig);
        Uart_ConfigFifo(UART1_ID, &FifoConfig);
        Uart_Enable(UART1_ID, COMMON_ENABLE);

        /* Set and enable PORT clock */
        RetStatus = Clk_SetModuleSrc(CLK_PORTC, CLK_SRC_OSC);
        if (COMMON_ERR == RetStatus)
        {
            Status = COMMON_ERR;
        }
        else
        {
            Sysctrl_EnableModule(SYSCTRL_PORTC);

            /* Set port pin for UART */
            Port_ConfigPinmux(PORT_C, GPIO_6, PTC6_UART1_RX);
            Port_ConfigPinmux(PORT_C, GPIO_7, PTC7_UART1_TX);
        }
    }

    /*Set printf not buffered*/
#if defined(__GNUC__) | defined(__ghs__)
    setbuf(stdout, NULL);
#endif
    return Status;
}

#if defined(__ICCARM__)
int fputc(int ch, FILE * f)
{
    /* Wait until FIFO is empty */
    while (COMMON_RESET == Uart_GetLineStatus(UART1_ID, UART_LINESTA_TEMT))
    {
        /*User or application must add logic code to tackle this situation.*/
    }

    /* Send data */
    Uart_SendByte(UART1_ID, (uint8)ch);
    return ch;
}

int fgetc(FILE * f)
{
    /* Wait until FIFO is ready */
    while (COMMON_RESET == Uart_GetLineStatus(UART1_ID, UART_LINESTA_DR))
    {
        /*User or application must add logic code to tackle this situation.*/
    }

    return (int)Uart_ReceiveByte(UART1_ID);
}

#elif defined(__ARMCC_VERSION)
__asm(".global __use_no_semihosting");

FILE __stdout;
FILE __stdin;
FILE __stderr;

int fputc(int ch, FILE * f)
{
    (void)(f);
    /* Wait until FIFO is empty */
    while (COMMON_RESET == Uart_GetLineStatus(UART1_ID, UART_LINESTA_TEMT))
    {
        /*User or application must add logic code to tackle this situation.*/
    }

    /* Send data */
    Uart_SendByte(UART1_ID, ch);
    return ch;
}

int fgetc(FILE * f)
{
    (void)(f);
    /* Wait until FIFO is ready */
    while (COMMON_RESET == Uart_GetLineStatus(UART1_ID, UART_LINESTA_DR))
    {
        /*User or application must add logic code to tackle this situation.*/
    }
    return Uart_ReceiveByte(UART1_ID);
}

void _sys_exit(int return_code)
{
label:
    goto label; /* endless loop */
}

#elif defined(__GNUC__) | defined(__ghs__)
int _write(int file, char * ptr, int len)
{
    uint32 idx = 0;
    int ch     = 0;

    for (idx = 0; idx < len; idx++)
    {
        ch = *(ptr + idx);
        /* Wait until FIFO is empty */
        while (COMMON_RESET == Uart_GetLineStatus(UART1_ID, UART_LINESTA_TEMT))
        {
            /*User or application must add logic code to tackle this situation.*/
        }

        /* Send data */
        Uart_SendByte(UART1_ID, ch);
    }

    return len;
}
#endif
