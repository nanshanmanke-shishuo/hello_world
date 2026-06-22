/* ---------------------------------------------------------                             */
/* @file      : Z20K148MS_startup.s                                                      */
/* @brief     : Z20K148MS Device Vector Table Source File.                               */
/* @version   : 1.0.0                                                                    */
/*              - Platform: Z20K148MS                                                    */
/* @author    : Zhixin Semiconductor                                                     */
/* @note      : None                                                                     */
/*                                                                                       */
/* @copyright : Copyright (C) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.        */
/****************************************************************************/
    .syntax unified
    .arch armv7-m

    .section .isr_vector, "a"
    .align 2
    .globl __isr_vector
__isr_vector:
    .long   __StackTop              /* Stack */
    .long   Reset_Handler           /* POR Reset Entry*/
    .long   NMI_Handler             /* Non Maskable handler*/
    .long   HardFault_Handler       /* SV Hard Fault handler*/
    .long   MemManageFault_Handler  /* MemManage Fault Handler*/
    .long   BusFault_Handler        /* Bus Fault Handler*/
    .long   UsageFault_Handler      /* Usage Fault Handler*/
    .long   0
    .long   0
    .long   0
    .long   0
    .long   SVC_Handler              /* SV Call handler*/
    .long   DebugMonitor_Handler     /* debug monitor Handler*/
    .long   0
    .long   PendSV_Handler           /* Pend SV handler*/
    .long   SysTick_Handler          /* System Tick handler*/

    .long   Dma_Ch0_IrqHandler             /* irq 0 : Dma channel 0 transfer complete IrqHandler*/
    .long   Dma_Ch1_IrqHandler             /* irq 1 : Dma channel 1 transfer complete IrqHandler*/
    .long   Dma_Ch2_IrqHandler             /* irq 2 : Dma channel 2 transfer complete IrqHandler*/
    .long   Dma_Ch3_IrqHandler             /* irq 3 : Dma channel 3 transfer complete IrqHandler*/
    .long   Dma_Ch4_IrqHandler             /* irq 4 : Dma channel 4 transfer complete IrqHandler*/
    .long   Dma_Ch5_IrqHandler             /* irq 5 : Dma channel 5 transfer complete IrqHandler*/
    .long   Dma_Ch6_IrqHandler             /* irq 6 : Dma channel 6 transfer complete IrqHandler*/
    .long   Dma_Ch7_IrqHandler             /* irq 7 : Dma channel 7 transfer complete IrqHandler*/
    .long   Dma_Ch8_IrqHandler             /* irq 8 : Dma channel 8 transfer complete IrqHandler*/
    .long   Dma_Ch9_IrqHandler             /* irq 9 : Dma channel 9 transfer complete IrqHandler*/
    .long   Dma_Ch10_IrqHandler            /* irq 10 : Dma channel 10 transfer complete IrqHandler*/
    .long   Dma_Ch11_IrqHandler            /* irq 11 : Dma channel 11 transfer complete IrqHandler */
    .long   Dma_Ch12_IrqHandler            /* irq 12 : Dma channel 12 transfer complete IrqHandler*/
    .long   Dma_Ch13_IrqHandler            /* irq 13 : Dma channel 13 transfer complete IrqHandler*/
    .long   Dma_Ch14_IrqHandler            /* irq 14 : Dma channel 14 transfer complete IrqHandler*/
    .long   Dma_Ch15_IrqHandler            /* irq 15 : Dma channel 15 transfer complete IrqHandler*/
    .long   Dma_Err_IrqHandler             /* irq 16 : Dma channel 0-15 error IrqHandler*/
    .long   Dflash_CmdComplete_IrqHandler   /**/
    .long   Dflash_Ecc_IrqHandler           /* irq 18 : Data multi-bit or single-bit ECC IrqHandler*/
    .long   Pmu_IrqHandler                 /* irq 19 : PMU IrqHandler*/
    .long   Wdog_IrqHandler                /* irq 20 : watchdog IrqHandler*/
    .long   Ewdt_IrqHandler                /* irq 21 : external watchdog monitor IrqHandler*/
    .long   Srmc_IrqHandler                /* irq 22 : system reset and mode control IrqHandler*/
    .long   I2c0_IrqHandler                /* irq 23 : I2C 0 IrqHandler*/
    .long   I2c1_IrqHandler                /* irq 24 : I2C 1 IrqHandler*/
    .long   Spi0_Txae_IrqHandler           /* irq 25 : Spi 0 TXAE IrqHandler*/
    .long   Spi0_Txo_IrqHandler            /* irq 26 : Spi 0 TXO IrqHandler*/
    .long   Spi0_Rxaf_IrqHandler           /* irq 27 : Spi 0 RXAF IrqHandler*/
    .long   Spi0_Rxu_IrqHandler            /* irq 28 : Spi 0 RXU IrqHandler*/
    .long   Spi0_Eoj_IrqHandler            /* irq 29 : Spi 0 EOJ IrqHandler*/
    .long   Spi0_Err_IrqHandler            /* irq 30 : Spi 0 ERR IrqHandler*/
    .long   Spi1_Txae_IrqHandler           /* irq 31 : Spi 1 TXAE IrqHandler*/
    .long   Spi1_Txo_IrqHandler            /* irq 32 : Spi 1 TXO IrqHandler*/
    .long   Spi1_Rxaf_IrqHandler           /* irq 33 : Spi 1 RXAF IrqHandler*/
    .long   Spi1_Rxu_IrqHandler            /* irq 34 : Spi 1 RXU IrqHandler*/
    .long   Spi1_Eoj_IrqHandler            /* irq 35 : Spi 1 EOJ IrqHandler*/
    .long   Spi1_Err_IrqHandler            /* irq 36 : Spi 1 ERR IrqHandler*/
    .long   Spi2_Txae_IrqHandler           /* irq 37 : Spi 2 TXAE IrqHandler*/
    .long   Spi2_Txo_IrqHandler            /* irq 38 : Spi 2 TXO IrqHandler*/
    .long   Spi2_Rxaf_IrqHandler           /* irq 39 : Spi 2 RXAF IrqHandler*/
    .long   Spi2_Rxu_IrqHandler            /* irq 40 : Spi 2 RXU IrqHandler*/
    .long   Spi2_Eoj_IrqHandler            /* irq 41 : Spi 2 EOJ IrqHandler*/
    .long   Spi2_Err_IrqHandler            /* irq 42 : Spi 2 ERR IrqHandler*/
    .long   Spi3_Txae_IrqHandler           /* irq 43 : Spi 3 TXAE IrqHandler*/
    .long   Spi3_Txo_IrqHandler            /* irq 44 : Spi 3 TXO IrqHandler*/
    .long   Spi3_Rxaf_IrqHandler           /* irq 45 : Spi 3 RXAF IrqHandler*/
    .long   Spi3_Rxu_IrqHandler            /* irq 46 : Spi 3 RXU IrqHandler*/
    .long   Spi3_Eoj_IrqHandler            /* irq 47 : Spi 3 EOJ IrqHandler*/
    .long   Spi3_Err_IrqHandler            /* irq 48 : Spi 3 ERR IrqHandler*/
    .long   Uart0_IrqHandler               /* irq 49 : Uart 0 IrqHandler*/
    .long   Uart1_IrqHandler               /* irq 50 : Uart 1 IrqHandler*/
    .long   Uart2_IrqHandler               /* irq 51 : Uart 2 IrqHandler*/
    .long   Uart3_IrqHandler               /* irq 52 : Uart 3 IrqHandler*/
    .long   Uart4_IrqHandler               /* irq 53 : Uart 4 IrqHandler*/
    .long   Uart5_IrqHandler               /* irq 54 : Uart 5 IrqHandler*/
    .long   Pflash_CmdComplete_IrqHandler  /* irq 55 : Program flash command complete IRQHandler*/
    .long   Pflash_Ecc_IrqHandler          /* irq 56 : Program multi-bit or single-bit ECC IRQHandler*/
    .long   Can0_Erf_IrqHandler            /* irq 57 : CAN 0 erf IRQHandler*/
    .long   Can0_BusOff_IrqHandler         /* irq 58 : CAN 0 bus off/ bus off done IRQHandler*/
    .long   Can0_Err_IrqHandler            /* irq 59 : CAN 0 error IRQHandler*/
    .long   Can0_PnWake_IrqHandler         /* irq 60 : CAN 0 pretended network wakeup IRQHandler*/
    .long   Can0_Mb0_IrqHandler            /* irq 61 : CAN 0 message buffer 0 IRQHandler*/
    .long   Can0_Mb1_IrqHandler            /* irq 62 : CAN 0 message buffer 1 IRQHandler*/
    .long   Can0_Mb2To3_IrqHandler         /* irq 63 : CAN 0 message buffer 2-3 IRQHandler*/
    .long   Can0_Mb4To7_IrqHandler         /* irq 64 : CAN 0 message buffer 4-7 IRQHandler*/
    .long   Can0_Mb8To15_IrqHandler        /* irq 65 : CAN 0 message buffer 8-15 IRQHandler*/
    .long   Can0_Mb16To31_IrqHandler       /* irq 66 : CAN 0 message buffer 16-31 IRQHandler*/
    .long   Can0_Mb32To47_IrqHandler       /* irq 67 : CAN 0 message buffer 32-47 IRQHandler*/
    .long   Can0_Mb48To63_IrqHandler       /* irq 68 : CAN 0 message buffer 48-63 IRQHandler*/
    .long   Can0_Mb64To95_IrqHandler       /* irq 69 : CAN 0 message buffer 64-95 IRQHandler*/
    .long   Can0_Mb96To127_IrqHandler      /* irq 70 : CAN 0 message buffer 96-127 IRQHandler*/
    .long   Can1_Erf_IrqHandler            /* irq 71 : CAN 1 erf IRQHandler*/
    .long   Can1_BusOff_IrqHandler         /* irq 72 : CAN 1 bus off/ bus off done IRQHandler*/
    .long   Can1_Err_IrqHandler            /* irq 73 : CAN 1 error IRQHandler*/
    .long   Can1_PnWake_IrqHandler         /* irq 74 : CAN 1 pretended network wakeup IRQHandler*/
    .long   Can1_Mb0_IrqHandler            /* irq 75 : CAN 1 message buffer 0 IRQHandler*/
    .long   Can1_Mb1_IrqHandler            /* irq 76 : CAN 1 message buffer 1 IRQHandler*/
    .long   Can1_Mb2To3_IrqHandler         /* irq 77 : CAN 1 message buffer 2-3 IRQHandler*/
    .long   Can1_Mb4To7_IrqHandler         /* irq 78 : CAN 1 message buffer 4-7 IRQHandler*/
    .long   Can1_Mb8To15_IrqHandler        /* irq 79 : CAN 1 message buffer 8-15 IRQHandler*/
    .long   Can1_Mb16To31_IrqHandler       /* irq 80 : CAN 1 message buffer 16-31 IRQHandler*/
    .long   Can1_Mb32To47_IrqHandler       /* irq 81 : CAN 1 message buffer 32-47 IRQHandler*/
    .long   Can1_Mb48To63_IrqHandler       /* irq 82 : CAN 1 message buffer 48-63 IRQHandler*/
    .long   Can1_Mb64To95_IrqHandler       /* irq 83 : CAN 1 message buffer 64-95 IRQHandler*/
    .long   Can1_Mb96To127_IrqHandler      /* irq 84 : CAN 1 message buffer 96-127 IRQHandler*/
    .long   Can2_BusOff_IrqHandler         /* irq 85 : CAN 2 bus off/ bus off done IRQHandler*/
    .long   Can2_Err_IrqHandler            /* irq 86 : CAN 2 error IRQHandler*/
    .long   Can2_PnWake_IrqHandler         /* irq 87 : CAN 2 pretended network wakeup IRQHandler*/
    .long   Can2_Mb0_IrqHandler            /* irq 88 : CAN 2 message buffer 0 IRQHandler*/
    .long   Can2_Mb1_IrqHandler            /* irq 89 : CAN 2 message buffer 1 IRQHandler*/
    .long   Can2_Mb2To3_IrqHandler         /* irq 90 : CAN 2 message buffer 2-3 IRQHandler*/
    .long   Can2_Mb4To7_IrqHandler         /* irq 91 : CAN 2 message buffer 4-7 IRQHandler*/
    .long   Can2_Mb8To15_IrqHandler        /* irq 92 : CAN 2 message buffer 8-15 IRQHandler*/
    .long   Can2_Mb16To31_IrqHandler       /* irq 93 : CAN 2 message buffer 16-31 IRQHandler*/
    .long   Can2_Mb32To47_IrqHandler       /* irq 94 : CAN 2 message buffer 32-47 IRQHandler*/
    .long   Can2_Mb48To63_IrqHandler       /* irq 95 : CAN 2 message buffer 48-63 IRQHandler*/
    .long   Can3_BusOff_IrqHandler         /* irq 96 : CAN 3 bus off/ bus off done IRQHandler*/
    .long   Can3_Err_IrqHandler            /* irq 97 : CAN 3 error IRQHandler*/
    .long   Can3_PnWake_IrqHandler         /* irq 98 : CAN 3 pretended network wakeup IRQHandler*/
    .long   Can3_Mb0_IrqHandler            /* irq 99 : CAN 3 message buffer 0 IRQHandler*/
    .long   Can3_Mb1_IrqHandler            /* irq 100 : CAN 3 message buffer 1 IRQHandler*/
    .long   Can3_Mb2To3_IrqHandler         /* irq 101 : CAN 3 message buffer 2-3 IRQHandler*/
    .long   Can3_Mb4To7_IrqHandler         /* irq 102 : CAN 3 message buffer 4-7 IRQHandler*/
    .long   Can3_Mb8To15_IrqHandler        /* irq 103 : CAN 3 message buffer 8-15 IRQHandler*/
    .long   Can3_Mb16To31_IrqHandler       /* irq 104 : CAN 3 message buffer 16-31 IRQHandler*/
    .long   Can3_Mb32To47_IrqHandler       /* irq 105 : CAN 3 message buffer 32-47 IRQHandler*/
    .long   Can3_Mb48To63_IrqHandler       /* irq 106 : CAN 3 message buffer 48-63 IRQHandler*/
    .long   Can4_BusOff_IrqHandler         /* irq 107 : CAN 4 bus off/ bus off done IRQHandler*/
    .long   Can4_Err_IrqHandler            /* irq 108 : CAN 4 error IRQHandler*/
    .long   Can4_PnWake_IrqHandler         /* irq 109 : CAN 4 pretended network wakeup IRQHandler*/
    .long   Can4_Mb0_IrqHandler            /* irq 110 : CAN 4 message buffer 0 IRQHandler*/
    .long   Can4_Mb1_IrqHandler            /* irq 111 : CAN 4 message buffer 1 IRQHandler*/
    .long   Can4_Mb2To3_IrqHandler         /* irq 112 : CAN 4 message buffer 2-3 IRQHandler*/
    .long   Can4_Mb4To7_IrqHandler         /* irq 113 : CAN 4 message buffer 4-7 IRQHandler*/
    .long   Can4_Mb8To15_IrqHandler        /* irq 114 : CAN 4 message buffer 8-15 IRQHandler*/
    .long   Can4_Mb16To31_IrqHandler       /* irq 115 : CAN 4 message buffer 16-31 IRQHandler*/
    .long   Can4_Mb32To47_IrqHandler       /* irq 116 : CAN 4 message buffer 32-47 IRQHandler*/
    .long   Can4_Mb48To63_IrqHandler       /* irq 117 : CAN 4 message buffer 48-63 IRQHandler*/
    .long   Can5_BusOff_IrqHandler         /* irq 118 : CAN 5 bus off/ bus off done IRQHandler*/
    .long   Can5_Err_IrqHandler            /* irq 119 : CAN 5 error IRQHandler*/
    .long   Can5_PnWake_IrqHandler         /* irq 120 : CAN 5 pretended network wakeup IRQHandler*/
    .long   Can5_Mb0_IrqHandler            /* irq 121 : CAN 5 message buffer 0 IRQHandler*/
    .long   Can5_Mb1_IrqHandler            /* irq 122 : CAN 5 message buffer 1 IRQHandler*/
    .long   Can5_Mb2To3_IrqHandler         /* irq 123 : CAN 5 message buffer 2-3 IRQHandler*/
    .long   Can5_Mb4To7_IrqHandler         /* irq 124 : CAN 5 message buffer 4-7 IRQHandler*/
    .long   Can5_Mb8To15_IrqHandler        /* irq 125 : CAN 5 message buffer 8-15 IRQHandler*/
    .long   Can5_Mb16To31_IrqHandler       /* irq 126 : CAN 5 message buffer 16-31 IRQHandler*/
    .long   Can5_Mb32To47_IrqHandler       /* irq 127 : CAN 5 message buffer 32-47 IRQHandler*/
    .long   Can5_Mb48To63_IrqHandler       /* irq 128 : CAN 5 message buffer 48-63 IRQHandler*/
    .long   Can6_BusOff_IrqHandler         /* irq 129 : CAN 6 bus off/ bus off done IRQHandler*/
    .long   Can6_Err_IrqHandler            /* irq 130 : CAN 6 error IRQHandler*/
    .long   Can6_PnWake_IrqHandler         /* irq 131 : CAN 6 pretended network wakeup IRQHandler*/
    .long   Can6_Mb0_IrqHandler            /* irq 132 : CAN 6 message buffer 0 IRQHandler*/
    .long   Can6_Mb1_IrqHandler            /* irq 133 : CAN 6 message buffer 1 IRQHandler*/
    .long   Can6_Mb2To3_IrqHandler         /* irq 134 : CAN 6 message buffer 2-3 IRQHandler*/
    .long   Can6_Mb4To7_IrqHandler         /* irq 135 : CAN 6 message buffer 4-7 IRQHandler*/
    .long   Can6_Mb8To15_IrqHandler        /* irq 136 : CAN 6 message buffer 8-15 IRQHandler*/
    .long   Can6_Mb16To31_IrqHandler       /* irq 137 : CAN 6 message buffer 16-31 IRQHandler*/
    .long   Can6_Mb32To47_IrqHandler       /* irq 138 : CAN 6 message buffer 32-47 IRQHandler*/
    .long   Can6_Mb48To63_IrqHandler       /* irq 139 : CAN 6 message buffer 48-63 IRQHandler*/
    .long   Can7_BusOff_IrqHandler         /* irq 140 : CAN 7 bus off/ bus off done IRQHandler*/
    .long   Can7_Err_IrqHandler            /* irq 141 : CAN 7 error IRQHandler*/
    .long   Can7_PnWake_IrqHandler         /* irq 142 : CAN 7 network wakeup IRQHandler*/
    .long   Can7_Mb0_IrqHandler            /* irq 143 : CAN 7 message buffer 0 IRQHandler*/
    .long   Can7_Mb1_IrqHandler            /* irq 144 : CAN 7 message buffer 1 IRQHandler*/
    .long   Can7_Mb2To3_IrqHandler         /* irq 145 : CAN 7 message buffer 2-3 IRQHandler*/
    .long   Can7_Mb4To7_IrqHandler         /* irq 146 : CAN 7 message buffer 4-7 IRQHandler*/
    .long   Can7_Mb8To15_IrqHandler        /* irq 147 : CAN 7 message buffer 8-15 IRQHandler*/
    .long   Can7_Mb16To31_IrqHandler       /* irq 148 : CAN 7 message buffer 16-31 IRQHandler*/
    .long   Can7_Mb32To47_IrqHandler       /* irq 149 : CAN 7 message buffer 32-47 IRQHandler*/
    .long   Can7_Mb48To63_IrqHandler       /* irq 150 : CAN 7 message buffer 48-63 IRQHandler*/
    .long   Xspi_IrqHandler                /* irq 151 : XSPI IRQHandler*/
    .long   Kmu_IrqHandler                 /* irq 152 : KMU IRQHandler*/
    .long   Kmu_Ecc_IrqHandler             /* irq 153 : KMU ECC IRQHandler*/
    .long   Tim0_Ch_IrqHandler             /* irq 154 : TIM0 channel IRQHandler*/
    .long   Tim0_Fault_IrqHandler          /* irq 155 : TIM0 fault IRQHandler*/
    .long   Tim0_Overflow_IrqHandler       /* irq 156 : TIM0 overflow IRQHandler*/
    .long   Tim0_Rlfl_IrqHandler           /* irq 157 : TIM0 reload flag IRQHandler*/
    .long   Tim1_Ch_IrqHandler             /* irq 158 : TIM1 channel IRQHandler*/
    .long   Tim1_Fault_IrqHandler          /* irq 159 : TIM1 fault IRQHandler*/
    .long   Tim1_Overflow_IrqHandler       /* irq 160 : TIM1 overflow IRQHandler*/
    .long   Tim1_Rlfl_IrqHandler           /* irq 161 : TIM1 reload flag IRQHandler*/
    .long   Tim2_Ch_IrqHandler             /* irq 162 : TIM2 channel IRQHandler*/
    .long   Tim2_Fault_IrqHandler          /* irq 163 : TIM2 fault IRQHandler*/
    .long   Tim2_Overflow_IrqHandler       /* irq 164 : TIM2 overflow IRQHandler*/
    .long   Tim2_Rlfl_IrqHandler           /* irq 165 : TIM2 reload flag IRQHandler*/
    .long   Tim3_Ch_IrqHandler             /* irq 166 : TIM3 channel IRQHandler*/
    .long   Tim3_Fault_IrqHandler          /* irq 167 : TIM3 fault IRQHandler*/
    .long   Tim3_Overflow_IrqHandler       /* irq 168 : TIM3 overflow IRQHandler*/
    .long   Tim3_Rlfl_IrqHandler           /* irq 169 : TIM3 reload flag IRQHandler*/
    .long   Tdg0_Tco_IrqHandler            /* irq 170 : Tdg0 tcoint IRQHandler*/
    .long   Tdg0_Err_IrqHandler            /* irq 171 : Tdg0 errint error IRQHandler*/
    .long   Tdg1_Tco_IrqHandler            /* irq 172 : Tdg1 tcoint IRQHandler*/
    .long   Tdg1_Err_IrqHandler            /* irq 173 : Tdg1 errint error IRQHandler*/
    .long   I2s0_IrqHandler                /* irq 174 : I2S0 IRQHandler*/
    .long   I2s1_IrqHandler                /* irq 175 : I2S1 IRQHandler*/
    .long   PortA_IrqHandler               /* irq 176 : PortA IRQHandler*/
    .long   PortB_IrqHandler               /* irq 177 : PortB IRQHandler*/
    .long   PortC_IrqHandler               /* irq 178 : PortC IRQHandler*/
    .long   PortD_IrqHandler               /* irq 179 : PortD IRQHandler*/
    .long   PortE_IrqHandler               /* irq 180 : PortE IRQHandler*/
    .long   Stim_Ch0_IrqHandler            /* irq 181 : Stim channel 0 IRQHandler*/
    .long   Rtc_Alarm_IrqHandler           /* irq 182 : RTC alarm IRQHandler*/
    .long   Rtc_Second_IrqHandler          /* irq 183 : RTC second IRQHandler*/
    .long   Aes_IrqHandler                 /* irq 184 : AES IRQHandler*/
    .long   Trng_IrqHandler                /* irq 185 : TRNG IRQHandler*/
    .long   Cmu0_IrqHandler                /* irq 186 : CMU0 IRQHandler*/
    .long   Cmu1_IrqHandler                /* irq 187 : CMU1 IRQHandler*/
    .long   Cmu2_IrqHandler                /* irq 188 : CMU2 IRQHandler*/
    .long   Seru_ParityErr_IrqHandler      /* irq 189 : SERU parity error IRQHandler*/
    .long   Seru_ChErr_IrqHandler          /* irq 190 : SERU channel error IRQHandler*/
    .long   Scc_IrqHandler                 /* irq 191 : SCC IRQHandler*/
    .long   Mcpwm0_Ch_IrqHandler           /* irq 192 : MCPWM0 channel IRQHandler*/
    .long   Mcpwm0_Fault_IrqHandler        /* irq 193 : MCPWM0 fault IRQHandler*/
    .long   Mcpwm0_Overflow_IrqHandler     /* irq 194 : MCPWM0 overflow IRQHandler*/
    .long   Mcpwm0_Rlfl_IrqHandler         /* irq 195 : MCPWM0 reload flag IRQHandler*/
    .long   Mcpwm1_Ch_IrqHandler           /* irq 196 : MCPWM1 channel IRQHandler*/
    .long   Mcpwm1_Fault_IrqHandler        /* irq 197 : MCPWM1 fault IRQHandler*/
    .long   Mcpwm1_Overflow_IrqHandler     /* irq 198 : MCPWM1 overflow IRQHandler*/
    .long   Mcpwm1_Rlfl_IrqHandler         /* irq 199 : MCPWM1 reload flag IRQHandler*/
    .long   Adc0_IrqHandler                /* irq 200 : ADC0 IRQHandler*/
    .long   Adc1_IrqHandler                /* irq 201 : ADC1 IRQHandler*/
    .long   Cmp0_IrqHandler                /* irq 202 : CMP0 IRQHandler*/
    .long   Scm_FpuErr_IrqHandler          /* irq 203 : SCM FPU error IRQHandler*/
    .long   Scm_CacheErr_IrqHandler        /* irq 204 : SCM cache error IRQHandler*/
    .long   Hmac_IrqHandler                /* irq 205 : HMAC IRQHandler*/
    .long   Sent0_IrqHandler               /* irq 206 : SENT0 IRQHandler*/
    .long   Sent1_IrqHandler               /* irq 207 : SENT1 IRQHandler*/
    .long   Tdg2_Tco_IrqHandler            /* irq 208 : Tdg2 TCO IRQHandler*/
    .long   Tdg2_Err_IrqHandler            /* irq 209 : Tdg2 error IRQHandler*/
    .long   Adc2_IrqHandler                /* irq 210 : ADC2 IRQHandler*/
    .long   Ctim_Overflow_IrqHandler       /* irq 211 : Ctim overflow IRQHandler*/
    .long   Ctim_Recf_IrqHandler           /* irq 212 : Ctim recf IRQHandler*/
    .long   Ctim_Fecf_IrqHandler           /* irq 213 : Ctim fecf IRQHandler*/
    .long   Reserved214_IrqHandler         /* irq 214 : Reserved IRQHandler*/
    .long   Pkc_IrqHandler                 /* irq 215 : PKC IRQHandler*/
    .long   Pkc_Ecc_IrqHandler             /* irq 216 : PKC ECC IRQHandler*/
    .long   Stim_Ch1_IrqHandler            /* irq 217 : Stim Ch1 IRQHandler*/
    .long   Stim_Ch2_IrqHandler            /* irq 218 : Stim Ch2 IRQHandler*/
    .long   Stim_Ch3_IrqHandler            /* irq 219 : Stim Ch3 IRQHandler*/
    .long   Cmu3_IrqHandler                /* irq 220 : CMU3 IRQHandler*/
    .long   Spi4_Txae_IrqHandler           /* irq 221 : SPI4 TXAE IRQHandler*/
    .long   Spi4_Txo_IrqHandler            /* irq 222 : SPI4 TXO IRQHandler*/
    .long   Spi4_Rxaf_IrqHandler           /* irq 223 : SPI4 RXAF IRQHandler*/
    .long   Spi4_Rxu_IrqHandler            /* irq 224 : SPI4 RXU IRQHandler*/
    .long   Spi4_Eoj_IrqHandler            /* irq 225 : SPI4 EOJ IRQHandler*/
    .long   Spi4_Err_IrqHandler            /* irq 226 : SPI4 ERR IRQHandler*/
    .long   Spi5_Txae_IrqHandler           /* irq 227 : SPI5 TXAE IRQHandler*/
    .long   Spi5_Txo_IrqHandler            /* irq 228 : SPI5 TXO IRQHandler*/
    .long   Spi5_Rxaf_IrqHandler           /* irq 229 : SPI5 RXAF IRQHandler*/
    .long   Spi5_Rxu_IrqHandler            /* irq 230 : SPI5 RXU IRQHandler*/
    .long   Spi5_Eoj_IrqHandler            /* irq 231 : SPI5 EOJ IRQHandler*/
    .long   Spi5_Err_IrqHandler            /* irq 232 : SPI5 ERR IRQHandler*/
    .long   Mcpwm2_Ch_IrqHandler           /* irq 233 : MCPWM2 CH IRQHandler*/
    .long   Mcpwm2_Fault_IrqHandler        /* irq 234 : MCPWM2 FAULT IRQHandler*/
    .long   Mcpwm2_Overflow_IrqHandler     /* irq 235 : MCPWM2 OVERFLOW IRQHandler*/
    .long   Mcpwm2_Rlfl_IrqHandler         /* irq 236 : MCPWM2 RLFL IRQHandler*/
    .long   I2c2_IrqHandler                /* irq 237 : I2C2 IRQHandler*/
    .long   I2c3_IrqHandler                /* irq 238 : I2C3 IRQHandler*/
    .long   Reserved239_IrqHandler         /* irq 239 : Reserved IRQHandler*/

    .size    __isr_vector, . - __isr_vector

    .text
    .thumb

/* Reset_Handler Entry */
    .thumb_func
    .align 2
    .globl   Reset_Handler
    .weak    Reset_Handler
    .type    Reset_Handler, %function
Reset_Handler:
    cpsid   i               /* Mask interrupts */

    /* Init the registers */
    ldr     r0, =0
    ldr     r1, =0
    ldr     r2, =0
    ldr     r3, =0
    ldr     r4, =0
    ldr     r5, =0
    ldr     r6, =0
    ldr     r7, =0
    mov     r8, r7
    mov     r9, r7
    mov     r10, r7
    mov     r11, r7
    mov     r12, r7

    .equ    VTOR, 0xE000ED08
    ldr     r0, =VTOR
    ldr     r1, =__isr_vector
    str     r1, [r0]
    ldr     r2, [r1]
    msr     msp, r2

/* Enable FPU */
    ldr     r0, =0xE000ED88
    ldr     r1, [r0]
    ldr     r2, =(0xF << 20)
    orr     r1, r1, r2
    str     r1, [r0]
    dsb
    isb

/* unlock PMU */
    ldr     r0, =0x4007D000
    ldr     r1, =0x94730000
    str     r1, [r0]
    
/* enable PMU LVD in active/low power mode */
    ldr     r0, =0x4007D010
    ldr     r1, =0x00000003
    ldr     r2, [r0]
    ldr     r3, =0x001201C0
    bic     r2, r2, r3
    orr     r1, r1, r2
    str     r1, [r0]
    
/* lock pmu */
    ldr     r0, =0x4007D000
    ldr     r1, =0x80000000
    str     r1, [r0]

#ifndef START_FROM_SRAM
    /* Enable RAM Init */
    ldr     r1, =0x40048028
    ldr     r2, [r1]
    ldr     r3, =0x8
    orrs    r2, r2, r3
    str     r2, [r1]

    /* Unlock SCM_RAM_INIT */
    ldr     r1, =0x4004802C
    ldr     r2, =0x5B000000
    str     r2, [r1]

    /* Trigger SRAML/SRAMU init */
    ldr     r2, [r1]
    ldr     r3, =0x3
    orrs    r2, r2, r3
    str     r2, [r1]

    /* After trigger SRAM initialization,it shall wait for SRAM_INIT_DONE for 7 bus clk at least */
    ldr     r2, [r1]
    ldr     r2, [r1]
    ldr     r2, [r1]
    ldr     r2, [r1]
    isb

.SRAM_TRIGGER_DONE:
    /* Wait SRAML/SRAMU  Trigger done */
    ldr     r2, [r1]
    ldr     r3, =0x30000
    ands    r2, r3
    cmp     r2, r3
    bne     .SRAM_TRIGGER_DONE

    /* Clear SRAML/SRAMU Trigger */ 
    ldr     r2, [r1]
    ldr     r3, =0x3
    bics    r2, r2, r3
    str     r2, [r1]

    /* Lock SCM_RAM_INIT */
    ldr     r1, =0x4004802C
    ldr     r2, =0x3C000000
    str     r2, [r1]

    /* Disable RAM Init */
    ldr     r1, =0x40048028
    ldr     r2, [r1]
    ldr     r3, =0x8
    bics    r2, r2, r3
    str     r2, [r1]
#endif


    ldr    r1, =__DATA_ROM
    ldr    r2, =__data_start__
    ldr    r3, =__data_end__

/* Copy data from flash to SRAM.*/
.DATA_LOOP:
    cmp     r2, r3
    bge    .DATA_LOOP_DONE
    ldr     r0, [r1]
    adds    r1, #4
    str     r0, [r2]
    adds    r2, #4
    b       .DATA_LOOP

.DATA_LOOP_DONE:
/* Copy bss from flash to SRAM.*/
    ldr r1, =__bss_start__
    ldr r2, =__bss_end__

    movs    r0, 0
.BSS_LOOP:
    cmp     r1, r2
    bge    .BSS_LOOP_DONE
    str     r0, [r1]
    adds    r1, #4
    b      .BSS_LOOP

.BSS_LOOP_DONE:
    cpsie   i               /* Unmask interrupts */

    ldr   r0,=main
    bx    r0

    .pool
    .size Reset_Handler, . - Reset_Handler

    .align 1
    .thumb_func
    .weak JumpToSelf
    .type JumpToSelf, %function
JumpToSelf:
    b JumpToSelf
    .size JumpToSelf, . - JumpToSelf

    .align 1
    .thumb_func
    .weak NMI_Handler
    .type NMI_Handler, %function
NMI_Handler:
    b .
    .size NMI_Handler, . - NMI_Handler

    .align 1
    .thumb_func
    .weak HardFault_Handler
    .type HardFault_Handler, %function
HardFault_Handler:
    b .
    .size HardFault_Handler, . - HardFault_Handler

    .align 1
    .thumb_func
    .weak MemManageFault_Handler
    .type MemManageFault_Handler, %function
MemManageFault_Handler:
    b .
    .size MemManageFault_Handler, . - MemManageFault_Handler

    .align 1
    .thumb_func
    .weak BusFault_Handler
    .type BusFault_Handler, %function
BusFault_Handler:
    b .
    .size BusFault_Handler, . - BusFault_Handler

    .align 1
    .thumb_func
    .weak UsageFault_Handler
    .type UsageFault_Handler, %function
UsageFault_Handler:
    b .
    .size UsageFault_Handler, . - UsageFault_Handler

    .align 1
    .thumb_func
    .weak SVC_Handler
    .type SVC_Handler, %function
SVC_Handler:
    b .
    .size SVC_Handler, . - SVC_Handler

    .align 1
    .thumb_func
    .weak DebugMonitor_Handler
    .type DebugMonitor_Handler, %function
DebugMonitor_Handler:
    b .
    .size DebugMonitor_Handler, . - DebugMonitor_Handler

    .align 1
    .thumb_func
    .weak PendSV_Handler
    .type PendSV_Handler, %function
PendSV_Handler:
    b .
    .size PendSV_Handler, . - PendSV_Handler

    .align 1
    .thumb_func
    .weak SysTick_Handler
    .type SysTick_Handler, %function
SysTick_Handler:
    b .
    .size SysTick_Handler, . - SysTick_Handler

    .align 1
    .thumb_func
    .weak Dma_Ch0_IrqHandler
    .type Dma_Ch0_IrqHandler, %function
Dma_Ch0_IrqHandler:
    ldr   r0,=Dma_Ch0_DriverIrqHandler
    bx    r0
    .size Dma_Ch0_IrqHandler, . - Dma_Ch0_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch1_IrqHandler
    .type Dma_Ch1_IrqHandler, %function
Dma_Ch1_IrqHandler:
    ldr   r0,=Dma_Ch1_DriverIrqHandler
    bx    r0
    .size Dma_Ch1_IrqHandler, . - Dma_Ch1_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch2_IrqHandler
    .type Dma_Ch2_IrqHandler, %function
Dma_Ch2_IrqHandler:
    ldr   r0,=Dma_Ch2_DriverIrqHandler
    bx    r0
    .size Dma_Ch2_IrqHandler, . - Dma_Ch2_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch3_IrqHandler
    .type Dma_Ch3_IrqHandler, %function
Dma_Ch3_IrqHandler:
    ldr   r0,=Dma_Ch3_DriverIrqHandler
    bx    r0
    .size Dma_Ch3_IrqHandler, . - Dma_Ch3_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch4_IrqHandler
    .type Dma_Ch4_IrqHandler, %function
Dma_Ch4_IrqHandler:
    ldr   r0,=Dma_Ch4_DriverIrqHandler
    bx    r0
    .size Dma_Ch4_IrqHandler, . - Dma_Ch4_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch5_IrqHandler
    .type Dma_Ch5_IrqHandler, %function
Dma_Ch5_IrqHandler:
    ldr   r0,=Dma_Ch5_DriverIrqHandler
    bx    r0
    .size Dma_Ch5_IrqHandler, . - Dma_Ch5_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch6_IrqHandler
    .type Dma_Ch6_IrqHandler, %function
Dma_Ch6_IrqHandler:
    ldr   r0,=Dma_Ch6_DriverIrqHandler
    bx    r0
    .size Dma_Ch6_IrqHandler, . - Dma_Ch6_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch7_IrqHandler
    .type Dma_Ch7_IrqHandler, %function
Dma_Ch7_IrqHandler:
    ldr   r0,=Dma_Ch7_DriverIrqHandler
    bx    r0
    .size Dma_Ch7_IrqHandler, . - Dma_Ch7_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch8_IrqHandler
    .type Dma_Ch8_IrqHandler, %function
Dma_Ch8_IrqHandler:
    ldr   r0,=Dma_Ch8_DriverIrqHandler
    bx    r0
    .size Dma_Ch8_IrqHandler, . - Dma_Ch8_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch9_IrqHandler
    .type Dma_Ch9_IrqHandler, %function
Dma_Ch9_IrqHandler:
    ldr   r0,=Dma_Ch9_DriverIrqHandler
    bx    r0
    .size Dma_Ch9_IrqHandler, . - Dma_Ch9_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch10_IrqHandler
    .type Dma_Ch10_IrqHandler, %function
Dma_Ch10_IrqHandler:
    ldr   r0,=Dma_Ch10_DriverIrqHandler
    bx    r0
    .size Dma_Ch10_IrqHandler, . - Dma_Ch10_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch11_IrqHandler
    .type Dma_Ch11_IrqHandler, %function
Dma_Ch11_IrqHandler:
    ldr   r0,=Dma_Ch11_DriverIrqHandler
    bx    r0
    .size Dma_Ch11_IrqHandler, . - Dma_Ch11_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch12_IrqHandler
    .type Dma_Ch12_IrqHandler, %function
Dma_Ch12_IrqHandler:
    ldr   r0,=Dma_Ch12_DriverIrqHandler
    bx    r0
    .size Dma_Ch12_IrqHandler, . - Dma_Ch12_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch13_IrqHandler
    .type Dma_Ch13_IrqHandler, %function
Dma_Ch13_IrqHandler:
    ldr   r0,=Dma_Ch13_DriverIrqHandler
    bx    r0
    .size Dma_Ch13_IrqHandler, . - Dma_Ch13_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch14_IrqHandler
    .type Dma_Ch14_IrqHandler, %function
Dma_Ch14_IrqHandler:
    ldr   r0,=Dma_Ch14_DriverIrqHandler
    bx    r0
    .size Dma_Ch14_IrqHandler, . - Dma_Ch14_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Ch15_IrqHandler
    .type Dma_Ch15_IrqHandler, %function
Dma_Ch15_IrqHandler:
    ldr   r0,=Dma_Ch15_DriverIrqHandler
    bx    r0
    .size Dma_Ch15_IrqHandler, . - Dma_Ch15_IrqHandler

    .align 1
    .thumb_func
    .weak Dma_Err_IrqHandler
    .type Dma_Err_IrqHandler, %function
Dma_Err_IrqHandler:
    ldr   r0,=Dma_Err_DriverIrqHandler
    bx    r0
    .size Dma_Err_IrqHandler, . - Dma_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Dflash_CmdComplete_IrqHandler
    .type Dflash_CmdComplete_IrqHandler, %function
Dflash_CmdComplete_IrqHandler:
    ldr   r0,=Dflash_CmdComplete_DriverIrqHandler
    bx    r0
    .size Dflash_CmdComplete_IrqHandler, . - Dflash_CmdComplete_IrqHandler

    .align 1
    .thumb_func
    .weak Dflash_Ecc_IrqHandler
    .type Dflash_Ecc_IrqHandler, %function
Dflash_Ecc_IrqHandler:
    ldr   r0,=Dflash_Ecc_DriverIrqHandler
    bx    r0
    .size Dflash_Ecc_IrqHandler, . - Dflash_Ecc_IrqHandler

    .align 1
    .thumb_func
    .weak Pmu_IrqHandler
    .type Pmu_IrqHandler, %function
Pmu_IrqHandler:
    ldr   r0,=Pmu_DriverIrqHandler
    bx    r0
    .size Pmu_IrqHandler, . - Pmu_IrqHandler

    .align 1
    .thumb_func
    .weak Wdog_IrqHandler
    .type Wdog_IrqHandler, %function
Wdog_IrqHandler:
    ldr   r0,=Wdog_DriverIrqHandler
    bx    r0
    .size Wdog_IrqHandler, . - Wdog_IrqHandler

    .align 1
    .thumb_func
    .weak Ewdt_IrqHandler
    .type Ewdt_IrqHandler, %function
Ewdt_IrqHandler:
    ldr   r0,=Ewdt_DriverIrqHandler
    bx    r0
    .size Ewdt_IrqHandler, . - Ewdt_IrqHandler

    .align 1
    .thumb_func
    .weak Srmc_IrqHandler
    .type Srmc_IrqHandler, %function
Srmc_IrqHandler:
    ldr   r0,=Srmc_DriverIrqHandler
    bx    r0
    .size Srmc_IrqHandler, . - Srmc_IrqHandler

    .align 1
    .thumb_func
    .weak I2c0_IrqHandler
    .type I2c0_IrqHandler, %function
I2c0_IrqHandler:
    ldr   r0,=I2c0_DriverIrqHandler
    bx    r0
    .size I2c0_IrqHandler, . - I2c0_IrqHandler

    .align 1
    .thumb_func
    .weak I2c1_IrqHandler
    .type I2c1_IrqHandler, %function
I2c1_IrqHandler:
    ldr   r0,=I2c1_DriverIrqHandler
    bx    r0
    .size I2c1_IrqHandler, . - I2c1_IrqHandler

    .align 1
    .thumb_func
    .weak Spi0_Txae_IrqHandler
    .type Spi0_Txae_IrqHandler, %function
Spi0_Txae_IrqHandler:
    ldr   r0,=Spi0_Txae_DriverIrqHandler
    bx    r0
    .size Spi0_Txae_IrqHandler, . - Spi0_Txae_IrqHandler

    .align 1
    .thumb_func
    .weak Spi0_Txo_IrqHandler
    .type Spi0_Txo_IrqHandler, %function
Spi0_Txo_IrqHandler:
    ldr   r0,=Spi0_Txo_DriverIrqHandler
    bx    r0
    .size Spi0_Txo_IrqHandler, . - Spi0_Txo_IrqHandler

    .align 1
    .thumb_func
    .weak Spi0_Rxaf_IrqHandler
    .type Spi0_Rxaf_IrqHandler, %function
Spi0_Rxaf_IrqHandler:
    ldr   r0,=Spi0_Rxaf_DriverIrqHandler
    bx    r0
    .size Spi0_Rxaf_IrqHandler, . - Spi0_Rxaf_IrqHandler

    .align 1
    .thumb_func
    .weak Spi0_Rxu_IrqHandler
    .type Spi0_Rxu_IrqHandler, %function
Spi0_Rxu_IrqHandler:
    ldr   r0,=Spi0_Rxu_DriverIrqHandler
    bx    r0
    .size Spi0_Rxu_IrqHandler, . - Spi0_Rxu_IrqHandler

    .align 1
    .thumb_func
    .weak Spi0_Eoj_IrqHandler
    .type Spi0_Eoj_IrqHandler, %function
Spi0_Eoj_IrqHandler:
    ldr   r0,=Spi0_Eoj_DriverIrqHandler
    bx    r0
    .size Spi0_Eoj_IrqHandler, . - Spi0_Eoj_IrqHandler

    .align 1
    .thumb_func
    .weak Spi0_Err_IrqHandler
    .type Spi0_Err_IrqHandler, %function
Spi0_Err_IrqHandler:
    ldr   r0,=Spi0_Err_DriverIrqHandler
    bx    r0
    .size Spi0_Err_IrqHandler, . - Spi0_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Spi1_Txae_IrqHandler
    .type Spi1_Txae_IrqHandler, %function
Spi1_Txae_IrqHandler:
    ldr   r0,=Spi1_Txae_DriverIrqHandler
    bx    r0
    .size Spi1_Txae_IrqHandler, . - Spi1_Txae_IrqHandler

    .align 1
    .thumb_func
    .weak Spi1_Txo_IrqHandler
    .type Spi1_Txo_IrqHandler, %function
Spi1_Txo_IrqHandler:
    ldr   r0,=Spi1_Txo_DriverIrqHandler
    bx    r0
    .size Spi1_Txo_IrqHandler, . - Spi1_Txo_IrqHandler

    .align 1
    .thumb_func
    .weak Spi1_Rxaf_IrqHandler
    .type Spi1_Rxaf_IrqHandler, %function
Spi1_Rxaf_IrqHandler:
    ldr   r0,=Spi1_Rxaf_DriverIrqHandler
    bx    r0
    .size Spi1_Rxaf_IrqHandler, . - Spi1_Rxaf_IrqHandler

    .align 1
    .thumb_func
    .weak Spi1_Rxu_IrqHandler
    .type Spi1_Rxu_IrqHandler, %function
Spi1_Rxu_IrqHandler:
    ldr   r0,=Spi1_Rxu_DriverIrqHandler
    bx    r0
    .size Spi1_Rxu_IrqHandler, . - Spi1_Rxu_IrqHandler

    .align 1
    .thumb_func
    .weak Spi1_Eoj_IrqHandler
    .type Spi1_Eoj_IrqHandler, %function
Spi1_Eoj_IrqHandler:
    ldr   r0,=Spi1_Eoj_DriverIrqHandler
    bx    r0
    .size Spi1_Eoj_IrqHandler, . - Spi1_Eoj_IrqHandler

    .align 1
    .thumb_func
    .weak Spi1_Err_IrqHandler
    .type Spi1_Err_IrqHandler, %function
Spi1_Err_IrqHandler:
    ldr   r0,=Spi1_Err_DriverIrqHandler
    bx    r0
    .size Spi1_Err_IrqHandler, . - Spi1_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Spi2_Txae_IrqHandler
    .type Spi2_Txae_IrqHandler, %function
Spi2_Txae_IrqHandler:
    ldr   r0,=Spi2_Txae_DriverIrqHandler
    bx    r0
    .size Spi2_Txae_IrqHandler, . - Spi2_Txae_IrqHandler

    .align 1
    .thumb_func
    .weak Spi2_Txo_IrqHandler
    .type Spi2_Txo_IrqHandler, %function
Spi2_Txo_IrqHandler:
    ldr   r0,=Spi2_Txo_DriverIrqHandler
    bx    r0
    .size Spi2_Txo_IrqHandler, . - Spi2_Txo_IrqHandler

    .align 1
    .thumb_func
    .weak Spi2_Rxaf_IrqHandler
    .type Spi2_Rxaf_IrqHandler, %function
Spi2_Rxaf_IrqHandler:
    ldr   r0,=Spi2_Rxaf_DriverIrqHandler
    bx    r0
    .size Spi2_Rxaf_IrqHandler, . - Spi2_Rxaf_IrqHandler

    .align 1
    .thumb_func
    .weak Spi2_Rxu_IrqHandler
    .type Spi2_Rxu_IrqHandler, %function
Spi2_Rxu_IrqHandler:
    ldr   r0,=Spi2_Rxu_DriverIrqHandler
    bx    r0
    .size Spi2_Rxu_IrqHandler, . - Spi2_Rxu_IrqHandler

    .align 1
    .thumb_func
    .weak Spi2_Eoj_IrqHandler
    .type Spi2_Eoj_IrqHandler, %function
Spi2_Eoj_IrqHandler:
    ldr   r0,=Spi2_Eoj_DriverIrqHandler
    bx    r0
    .size Spi2_Eoj_IrqHandler, . - Spi2_Eoj_IrqHandler

    .align 1
    .thumb_func
    .weak Spi2_Err_IrqHandler
    .type Spi2_Err_IrqHandler, %function
Spi2_Err_IrqHandler:
    ldr   r0,=Spi2_Err_DriverIrqHandler
    bx    r0
    .size Spi2_Err_IrqHandler, . - Spi2_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Spi3_Txae_IrqHandler
    .type Spi3_Txae_IrqHandler, %function
Spi3_Txae_IrqHandler:
    ldr   r0,=Spi3_Txae_DriverIrqHandler
    bx    r0
    .size Spi3_Txae_IrqHandler, . - Spi3_Txae_IrqHandler

    .align 1
    .thumb_func
    .weak Spi3_Txo_IrqHandler
    .type Spi3_Txo_IrqHandler, %function
Spi3_Txo_IrqHandler:
    ldr   r0,=Spi3_Txo_DriverIrqHandler
    bx    r0
    .size Spi3_Txo_IrqHandler, . - Spi3_Txo_IrqHandler

    .align 1
    .thumb_func
    .weak Spi3_Rxaf_IrqHandler
    .type Spi3_Rxaf_IrqHandler, %function
Spi3_Rxaf_IrqHandler:
    ldr   r0,=Spi3_Rxaf_DriverIrqHandler
    bx    r0
    .size Spi3_Rxaf_IrqHandler, . - Spi3_Rxaf_IrqHandler

    .align 1
    .thumb_func
    .weak Spi3_Rxu_IrqHandler
    .type Spi3_Rxu_IrqHandler, %function
Spi3_Rxu_IrqHandler:
    ldr   r0,=Spi3_Rxu_DriverIrqHandler
    bx    r0
    .size Spi3_Rxu_IrqHandler, . - Spi3_Rxu_IrqHandler

    .align 1
    .thumb_func
    .weak Spi3_Eoj_IrqHandler
    .type Spi3_Eoj_IrqHandler, %function
Spi3_Eoj_IrqHandler:
    ldr   r0,=Spi3_Eoj_DriverIrqHandler
    bx    r0
    .size Spi3_Eoj_IrqHandler, . - Spi3_Eoj_IrqHandler

    .align 1
    .thumb_func
    .weak Spi3_Err_IrqHandler
    .type Spi3_Err_IrqHandler, %function
Spi3_Err_IrqHandler:
    ldr   r0,=Spi3_Err_DriverIrqHandler
    bx    r0
    .size Spi3_Err_IrqHandler, . - Spi3_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Uart0_IrqHandler
    .type Uart0_IrqHandler, %function
Uart0_IrqHandler:
    ldr   r0,=Uart0_DriverIrqHandler
    bx    r0
    .size Uart0_IrqHandler, . - Uart0_IrqHandler

    .align 1
    .thumb_func
    .weak Uart1_IrqHandler
    .type Uart1_IrqHandler, %function
Uart1_IrqHandler:
    ldr   r0,=Uart1_DriverIrqHandler
    bx    r0
    .size Uart1_IrqHandler, . - Uart1_IrqHandler

    .align 1
    .thumb_func
    .weak Uart2_IrqHandler
    .type Uart2_IrqHandler, %function
Uart2_IrqHandler:
    ldr   r0,=Uart2_DriverIrqHandler
    bx    r0
    .size Uart2_IrqHandler, . - Uart2_IrqHandler

    .align 1
    .thumb_func
    .weak Uart3_IrqHandler
    .type Uart3_IrqHandler, %function
Uart3_IrqHandler:
    ldr   r0,=Uart3_DriverIrqHandler
    bx    r0
    .size Uart3_IrqHandler, . - Uart3_IrqHandler

    .align 1
    .thumb_func
    .weak Uart4_IrqHandler
    .type Uart4_IrqHandler, %function
Uart4_IrqHandler:
    ldr   r0,=Uart4_DriverIrqHandler
    bx    r0
    .size Uart4_IrqHandler, . - Uart4_IrqHandler

    .align 1
    .thumb_func
    .weak Uart5_IrqHandler
    .type Uart5_IrqHandler, %function
Uart5_IrqHandler:
    ldr   r0,=Uart5_DriverIrqHandler
    bx    r0
    .size Uart5_IrqHandler, . - Uart5_IrqHandler

    .align 1
    .thumb_func
    .weak Pflash_CmdComplete_IrqHandler
    .type Pflash_CmdComplete_IrqHandler, %function
Pflash_CmdComplete_IrqHandler:
    ldr   r0,=Pflash_CmdComplete_DriverIrqHandler
    bx    r0
    .size Pflash_CmdComplete_IrqHandler, . - Pflash_CmdComplete_IrqHandler

    .align 1
    .thumb_func
    .weak Pflash_Ecc_IrqHandler
    .type Pflash_Ecc_IrqHandler, %function
Pflash_Ecc_IrqHandler:
    ldr   r0,=Pflash_Ecc_DriverIrqHandler
    bx    r0
    .size Pflash_Ecc_IrqHandler, . - Pflash_Ecc_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Erf_IrqHandler
    .type Can0_Erf_IrqHandler, %function
Can0_Erf_IrqHandler:
    ldr   r0,=Can0_Erf_DriverIrqHandler
    bx    r0
    .size Can0_Erf_IrqHandler, . - Can0_Erf_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_BusOff_IrqHandler
    .type Can0_BusOff_IrqHandler, %function
Can0_BusOff_IrqHandler:
    ldr   r0,=Can0_BusOff_DriverIrqHandler
    bx    r0
    .size Can0_BusOff_IrqHandler, . - Can0_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Err_IrqHandler
    .type Can0_Err_IrqHandler, %function
Can0_Err_IrqHandler:
    ldr   r0,=Can0_Err_DriverIrqHandler
    bx    r0
    .size Can0_Err_IrqHandler, . - Can0_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_PnWake_IrqHandler
    .type Can0_PnWake_IrqHandler, %function
Can0_PnWake_IrqHandler:
    ldr   r0,=Can0_PnWake_DriverIrqHandler
    bx    r0
    .size Can0_PnWake_IrqHandler, . - Can0_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb0_IrqHandler
    .type Can0_Mb0_IrqHandler, %function
Can0_Mb0_IrqHandler:
    ldr   r0,=Can0_Mb0_DriverIrqHandler
    bx    r0
    .size Can0_Mb0_IrqHandler, . - Can0_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb1_IrqHandler
    .type Can0_Mb1_IrqHandler, %function
Can0_Mb1_IrqHandler:
    ldr   r0,=Can0_Mb1_DriverIrqHandler
    bx    r0
    .size Can0_Mb1_IrqHandler, . - Can0_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb2To3_IrqHandler
    .type Can0_Mb2To3_IrqHandler, %function
Can0_Mb2To3_IrqHandler:
    ldr   r0,=Can0_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can0_Mb2To3_IrqHandler, . - Can0_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb4To7_IrqHandler
    .type Can0_Mb4To7_IrqHandler, %function
Can0_Mb4To7_IrqHandler:
    ldr   r0,=Can0_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can0_Mb4To7_IrqHandler, . - Can0_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb8To15_IrqHandler
    .type Can0_Mb8To15_IrqHandler, %function
Can0_Mb8To15_IrqHandler:
    ldr   r0,=Can0_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can0_Mb8To15_IrqHandler, . - Can0_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb16To31_IrqHandler
    .type Can0_Mb16To31_IrqHandler, %function
Can0_Mb16To31_IrqHandler:
    ldr   r0,=Can0_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can0_Mb16To31_IrqHandler, . - Can0_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb32To47_IrqHandler
    .type Can0_Mb32To47_IrqHandler, %function
Can0_Mb32To47_IrqHandler:
    ldr   r0,=Can0_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can0_Mb32To47_IrqHandler, . - Can0_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb48To63_IrqHandler
    .type Can0_Mb48To63_IrqHandler, %function
Can0_Mb48To63_IrqHandler:
    ldr   r0,=Can0_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can0_Mb48To63_IrqHandler, . - Can0_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb64To95_IrqHandler
    .type Can0_Mb64To95_IrqHandler, %function
Can0_Mb64To95_IrqHandler:
    ldr   r0,=Can0_Mb64To95_DriverIrqHandler
    bx    r0
    .size Can0_Mb64To95_IrqHandler, . - Can0_Mb64To95_IrqHandler

    .align 1
    .thumb_func
    .weak Can0_Mb96To127_IrqHandler
    .type Can0_Mb96To127_IrqHandler, %function
Can0_Mb96To127_IrqHandler:
    ldr   r0,=Can0_Mb96To127_DriverIrqHandler
    bx    r0
    .size Can0_Mb96To127_IrqHandler, . - Can0_Mb96To127_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Erf_IrqHandler
    .type Can1_Erf_IrqHandler, %function
Can1_Erf_IrqHandler:
    ldr   r0,=Can1_Erf_DriverIrqHandler
    bx    r0
    .size Can1_Erf_IrqHandler, . - Can1_Erf_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_BusOff_IrqHandler
    .type Can1_BusOff_IrqHandler, %function
Can1_BusOff_IrqHandler:
    ldr   r0,=Can1_BusOff_DriverIrqHandler
    bx    r0
    .size Can1_BusOff_IrqHandler, . - Can1_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Err_IrqHandler
    .type Can1_Err_IrqHandler, %function
Can1_Err_IrqHandler:
    ldr   r0,=Can1_Err_DriverIrqHandler
    bx    r0
    .size Can1_Err_IrqHandler, . - Can1_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_PnWake_IrqHandler
    .type Can1_PnWake_IrqHandler, %function
Can1_PnWake_IrqHandler:
    ldr   r0,=Can1_PnWake_DriverIrqHandler
    bx    r0
    .size Can1_PnWake_IrqHandler, . - Can1_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb0_IrqHandler
    .type Can1_Mb0_IrqHandler, %function
Can1_Mb0_IrqHandler:
    ldr   r0,=Can1_Mb0_DriverIrqHandler
    bx    r0
    .size Can1_Mb0_IrqHandler, . - Can1_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb1_IrqHandler
    .type Can1_Mb1_IrqHandler, %function
Can1_Mb1_IrqHandler:
    ldr   r0,=Can1_Mb1_DriverIrqHandler
    bx    r0
    .size Can1_Mb1_IrqHandler, . - Can1_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb2To3_IrqHandler
    .type Can1_Mb2To3_IrqHandler, %function
Can1_Mb2To3_IrqHandler:
    ldr   r0,=Can1_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can1_Mb2To3_IrqHandler, . - Can1_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb4To7_IrqHandler
    .type Can1_Mb4To7_IrqHandler, %function
Can1_Mb4To7_IrqHandler:
    ldr   r0,=Can1_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can1_Mb4To7_IrqHandler, . - Can1_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb8To15_IrqHandler
    .type Can1_Mb8To15_IrqHandler, %function
Can1_Mb8To15_IrqHandler:
    ldr   r0,=Can1_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can1_Mb8To15_IrqHandler, . - Can1_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb16To31_IrqHandler
    .type Can1_Mb16To31_IrqHandler, %function
Can1_Mb16To31_IrqHandler:
    ldr   r0,=Can1_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can1_Mb16To31_IrqHandler, . - Can1_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb32To47_IrqHandler
    .type Can1_Mb32To47_IrqHandler, %function
Can1_Mb32To47_IrqHandler:
    ldr   r0,=Can1_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can1_Mb32To47_IrqHandler, . - Can1_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb48To63_IrqHandler
    .type Can1_Mb48To63_IrqHandler, %function
Can1_Mb48To63_IrqHandler:
    ldr   r0,=Can1_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can1_Mb48To63_IrqHandler, . - Can1_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb64To95_IrqHandler
    .type Can1_Mb64To95_IrqHandler, %function
Can1_Mb64To95_IrqHandler:
    ldr   r0,=Can1_Mb64To95_DriverIrqHandler
    bx    r0
    .size Can1_Mb64To95_IrqHandler, . - Can1_Mb64To95_IrqHandler

    .align 1
    .thumb_func
    .weak Can1_Mb96To127_IrqHandler
    .type Can1_Mb96To127_IrqHandler, %function
Can1_Mb96To127_IrqHandler:
    ldr   r0,=Can1_Mb96To127_DriverIrqHandler
    bx    r0
    .size Can1_Mb96To127_IrqHandler, . - Can1_Mb96To127_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_BusOff_IrqHandler
    .type Can2_BusOff_IrqHandler, %function
Can2_BusOff_IrqHandler:
    ldr   r0,=Can2_BusOff_DriverIrqHandler
    bx    r0
    .size Can2_BusOff_IrqHandler, . - Can2_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Err_IrqHandler
    .type Can2_Err_IrqHandler, %function
Can2_Err_IrqHandler:
    ldr   r0,=Can2_Err_DriverIrqHandler
    bx    r0
    .size Can2_Err_IrqHandler, . - Can2_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_PnWake_IrqHandler
    .type Can2_PnWake_IrqHandler, %function
Can2_PnWake_IrqHandler:
    ldr   r0,=Can2_PnWake_DriverIrqHandler
    bx    r0
    .size Can2_PnWake_IrqHandler, . - Can2_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb0_IrqHandler
    .type Can2_Mb0_IrqHandler, %function
Can2_Mb0_IrqHandler:
    ldr   r0,=Can2_Mb0_DriverIrqHandler
    bx    r0
    .size Can2_Mb0_IrqHandler, . - Can2_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb1_IrqHandler
    .type Can2_Mb1_IrqHandler, %function
Can2_Mb1_IrqHandler:
    ldr   r0,=Can2_Mb1_DriverIrqHandler
    bx    r0
    .size Can2_Mb1_IrqHandler, . - Can2_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb2To3_IrqHandler
    .type Can2_Mb2To3_IrqHandler, %function
Can2_Mb2To3_IrqHandler:
    ldr   r0,=Can2_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can2_Mb2To3_IrqHandler, . - Can2_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb4To7_IrqHandler
    .type Can2_Mb4To7_IrqHandler, %function
Can2_Mb4To7_IrqHandler:
    ldr   r0,=Can2_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can2_Mb4To7_IrqHandler, . - Can2_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb8To15_IrqHandler
    .type Can2_Mb8To15_IrqHandler, %function
Can2_Mb8To15_IrqHandler:
    ldr   r0,=Can2_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can2_Mb8To15_IrqHandler, . - Can2_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb16To31_IrqHandler
    .type Can2_Mb16To31_IrqHandler, %function
Can2_Mb16To31_IrqHandler:
    ldr   r0,=Can2_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can2_Mb16To31_IrqHandler, . - Can2_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb32To47_IrqHandler
    .type Can2_Mb32To47_IrqHandler, %function
Can2_Mb32To47_IrqHandler:
    ldr   r0,=Can2_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can2_Mb32To47_IrqHandler, . - Can2_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can2_Mb48To63_IrqHandler
    .type Can2_Mb48To63_IrqHandler, %function
Can2_Mb48To63_IrqHandler:
    ldr   r0,=Can2_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can2_Mb48To63_IrqHandler, . - Can2_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_BusOff_IrqHandler
    .type Can3_BusOff_IrqHandler, %function
Can3_BusOff_IrqHandler:
    ldr   r0,=Can3_BusOff_DriverIrqHandler
    bx    r0
    .size Can3_BusOff_IrqHandler, . - Can3_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Err_IrqHandler
    .type Can3_Err_IrqHandler, %function
Can3_Err_IrqHandler:
    ldr   r0,=Can3_Err_DriverIrqHandler
    bx    r0
    .size Can3_Err_IrqHandler, . - Can3_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_PnWake_IrqHandler
    .type Can3_PnWake_IrqHandler, %function
Can3_PnWake_IrqHandler:
    ldr   r0,=Can3_PnWake_DriverIrqHandler
    bx    r0
    .size Can3_PnWake_IrqHandler, . - Can3_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb0_IrqHandler
    .type Can3_Mb0_IrqHandler, %function
Can3_Mb0_IrqHandler:
    ldr   r0,=Can3_Mb0_DriverIrqHandler
    bx    r0
    .size Can3_Mb0_IrqHandler, . - Can3_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb1_IrqHandler
    .type Can3_Mb1_IrqHandler, %function
Can3_Mb1_IrqHandler:
    ldr   r0,=Can3_Mb1_DriverIrqHandler
    bx    r0
    .size Can3_Mb1_IrqHandler, . - Can3_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb2To3_IrqHandler
    .type Can3_Mb2To3_IrqHandler, %function
Can3_Mb2To3_IrqHandler:
    ldr   r0,=Can3_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can3_Mb2To3_IrqHandler, . - Can3_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb4To7_IrqHandler
    .type Can3_Mb4To7_IrqHandler, %function
Can3_Mb4To7_IrqHandler:
    ldr   r0,=Can3_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can3_Mb4To7_IrqHandler, . - Can3_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb8To15_IrqHandler
    .type Can3_Mb8To15_IrqHandler, %function
Can3_Mb8To15_IrqHandler:
    ldr   r0,=Can3_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can3_Mb8To15_IrqHandler, . - Can3_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb16To31_IrqHandler
    .type Can3_Mb16To31_IrqHandler, %function
Can3_Mb16To31_IrqHandler:
    ldr   r0,=Can3_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can3_Mb16To31_IrqHandler, . - Can3_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb32To47_IrqHandler
    .type Can3_Mb32To47_IrqHandler, %function
Can3_Mb32To47_IrqHandler:
    ldr   r0,=Can3_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can3_Mb32To47_IrqHandler, . - Can3_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can3_Mb48To63_IrqHandler
    .type Can3_Mb48To63_IrqHandler, %function
Can3_Mb48To63_IrqHandler:
    ldr   r0,=Can3_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can3_Mb48To63_IrqHandler, . - Can3_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_BusOff_IrqHandler
    .type Can4_BusOff_IrqHandler, %function
Can4_BusOff_IrqHandler:
    ldr   r0,=Can4_BusOff_DriverIrqHandler
    bx    r0
    .size Can4_BusOff_IrqHandler, . - Can4_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Err_IrqHandler
    .type Can4_Err_IrqHandler, %function
Can4_Err_IrqHandler:
    ldr   r0,=Can4_Err_DriverIrqHandler
    bx    r0
    .size Can4_Err_IrqHandler, . - Can4_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_PnWake_IrqHandler
    .type Can4_PnWake_IrqHandler, %function
Can4_PnWake_IrqHandler:
    ldr   r0,=Can4_PnWake_DriverIrqHandler
    bx    r0
    .size Can4_PnWake_IrqHandler, . - Can4_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb0_IrqHandler
    .type Can4_Mb0_IrqHandler, %function
Can4_Mb0_IrqHandler:
    ldr   r0,=Can4_Mb0_DriverIrqHandler
    bx    r0
    .size Can4_Mb0_IrqHandler, . - Can4_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb1_IrqHandler
    .type Can4_Mb1_IrqHandler, %function
Can4_Mb1_IrqHandler:
    ldr   r0,=Can4_Mb1_DriverIrqHandler
    bx    r0
    .size Can4_Mb1_IrqHandler, . - Can4_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb2To3_IrqHandler
    .type Can4_Mb2To3_IrqHandler, %function
Can4_Mb2To3_IrqHandler:
    ldr   r0,=Can4_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can4_Mb2To3_IrqHandler, . - Can4_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb4To7_IrqHandler
    .type Can4_Mb4To7_IrqHandler, %function
Can4_Mb4To7_IrqHandler:
    ldr   r0,=Can4_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can4_Mb4To7_IrqHandler, . - Can4_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb8To15_IrqHandler
    .type Can4_Mb8To15_IrqHandler, %function
Can4_Mb8To15_IrqHandler:
    ldr   r0,=Can4_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can4_Mb8To15_IrqHandler, . - Can4_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb16To31_IrqHandler
    .type Can4_Mb16To31_IrqHandler, %function
Can4_Mb16To31_IrqHandler:
    ldr   r0,=Can4_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can4_Mb16To31_IrqHandler, . - Can4_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb32To47_IrqHandler
    .type Can4_Mb32To47_IrqHandler, %function
Can4_Mb32To47_IrqHandler:
    ldr   r0,=Can4_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can4_Mb32To47_IrqHandler, . - Can4_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can4_Mb48To63_IrqHandler
    .type Can4_Mb48To63_IrqHandler, %function
Can4_Mb48To63_IrqHandler:
    ldr   r0,=Can4_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can4_Mb48To63_IrqHandler, . - Can4_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_BusOff_IrqHandler
    .type Can5_BusOff_IrqHandler, %function
Can5_BusOff_IrqHandler:
    ldr   r0,=Can5_BusOff_DriverIrqHandler
    bx    r0
    .size Can5_BusOff_IrqHandler, . - Can5_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Err_IrqHandler
    .type Can5_Err_IrqHandler, %function
Can5_Err_IrqHandler:
    ldr   r0,=Can5_Err_DriverIrqHandler
    bx    r0
    .size Can5_Err_IrqHandler, . - Can5_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_PnWake_IrqHandler
    .type Can5_PnWake_IrqHandler, %function
Can5_PnWake_IrqHandler:
    ldr   r0,=Can5_PnWake_DriverIrqHandler
    bx    r0
    .size Can5_PnWake_IrqHandler, . - Can5_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb0_IrqHandler
    .type Can5_Mb0_IrqHandler, %function
Can5_Mb0_IrqHandler:
    ldr   r0,=Can5_Mb0_DriverIrqHandler
    bx    r0
    .size Can5_Mb0_IrqHandler, . - Can5_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb1_IrqHandler
    .type Can5_Mb1_IrqHandler, %function
Can5_Mb1_IrqHandler:
    ldr   r0,=Can5_Mb1_DriverIrqHandler
    bx    r0
    .size Can5_Mb1_IrqHandler, . - Can5_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb2To3_IrqHandler
    .type Can5_Mb2To3_IrqHandler, %function
Can5_Mb2To3_IrqHandler:
    ldr   r0,=Can5_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can5_Mb2To3_IrqHandler, . - Can5_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb4To7_IrqHandler
    .type Can5_Mb4To7_IrqHandler, %function
Can5_Mb4To7_IrqHandler:
    ldr   r0,=Can5_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can5_Mb4To7_IrqHandler, . - Can5_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb8To15_IrqHandler
    .type Can5_Mb8To15_IrqHandler, %function
Can5_Mb8To15_IrqHandler:
    ldr   r0,=Can5_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can5_Mb8To15_IrqHandler, . - Can5_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb16To31_IrqHandler
    .type Can5_Mb16To31_IrqHandler, %function
Can5_Mb16To31_IrqHandler:
    ldr   r0,=Can5_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can5_Mb16To31_IrqHandler, . - Can5_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb32To47_IrqHandler
    .type Can5_Mb32To47_IrqHandler, %function
Can5_Mb32To47_IrqHandler:
    ldr   r0,=Can5_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can5_Mb32To47_IrqHandler, . - Can5_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can5_Mb48To63_IrqHandler
    .type Can5_Mb48To63_IrqHandler, %function
Can5_Mb48To63_IrqHandler:
    ldr   r0,=Can5_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can5_Mb48To63_IrqHandler, . - Can5_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_BusOff_IrqHandler
    .type Can6_BusOff_IrqHandler, %function
Can6_BusOff_IrqHandler:
    ldr   r0,=Can6_BusOff_DriverIrqHandler
    bx    r0
    .size Can6_BusOff_IrqHandler, . - Can6_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Err_IrqHandler
    .type Can6_Err_IrqHandler, %function
Can6_Err_IrqHandler:
    ldr   r0,=Can6_Err_DriverIrqHandler
    bx    r0
    .size Can6_Err_IrqHandler, . - Can6_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_PnWake_IrqHandler
    .type Can6_PnWake_IrqHandler, %function
Can6_PnWake_IrqHandler:
    ldr   r0,=Can6_PnWake_DriverIrqHandler
    bx    r0
    .size Can6_PnWake_IrqHandler, . - Can6_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb0_IrqHandler
    .type Can6_Mb0_IrqHandler, %function
Can6_Mb0_IrqHandler:
    ldr   r0,=Can6_Mb0_DriverIrqHandler
    bx    r0
    .size Can6_Mb0_IrqHandler, . - Can6_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb1_IrqHandler
    .type Can6_Mb1_IrqHandler, %function
Can6_Mb1_IrqHandler:
    ldr   r0,=Can6_Mb1_DriverIrqHandler
    bx    r0
    .size Can6_Mb1_IrqHandler, . - Can6_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb2To3_IrqHandler
    .type Can6_Mb2To3_IrqHandler, %function
Can6_Mb2To3_IrqHandler:
    ldr   r0,=Can6_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can6_Mb2To3_IrqHandler, . - Can6_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb4To7_IrqHandler
    .type Can6_Mb4To7_IrqHandler, %function
Can6_Mb4To7_IrqHandler:
    ldr   r0,=Can6_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can6_Mb4To7_IrqHandler, . - Can6_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb8To15_IrqHandler
    .type Can6_Mb8To15_IrqHandler, %function
Can6_Mb8To15_IrqHandler:
    ldr   r0,=Can6_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can6_Mb8To15_IrqHandler, . - Can6_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb16To31_IrqHandler
    .type Can6_Mb16To31_IrqHandler, %function
Can6_Mb16To31_IrqHandler:
    ldr   r0,=Can6_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can6_Mb16To31_IrqHandler, . - Can6_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb32To47_IrqHandler
    .type Can6_Mb32To47_IrqHandler, %function
Can6_Mb32To47_IrqHandler:
    ldr   r0,=Can6_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can6_Mb32To47_IrqHandler, . - Can6_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can6_Mb48To63_IrqHandler
    .type Can6_Mb48To63_IrqHandler, %function
Can6_Mb48To63_IrqHandler:
    ldr   r0,=Can6_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can6_Mb48To63_IrqHandler, . - Can6_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_BusOff_IrqHandler
    .type Can7_BusOff_IrqHandler, %function
Can7_BusOff_IrqHandler:
    ldr   r0,=Can7_BusOff_DriverIrqHandler
    bx    r0
    .size Can7_BusOff_IrqHandler, . - Can7_BusOff_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Err_IrqHandler
    .type Can7_Err_IrqHandler, %function
Can7_Err_IrqHandler:
    ldr   r0,=Can7_Err_DriverIrqHandler
    bx    r0
    .size Can7_Err_IrqHandler, . - Can7_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_PnWake_IrqHandler
    .type Can7_PnWake_IrqHandler, %function
Can7_PnWake_IrqHandler:
    ldr   r0,=Can7_PnWake_DriverIrqHandler
    bx    r0
    .size Can7_PnWake_IrqHandler, . - Can7_PnWake_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb0_IrqHandler
    .type Can7_Mb0_IrqHandler, %function
Can7_Mb0_IrqHandler:
    ldr   r0,=Can7_Mb0_DriverIrqHandler
    bx    r0
    .size Can7_Mb0_IrqHandler, . - Can7_Mb0_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb1_IrqHandler
    .type Can7_Mb1_IrqHandler, %function
Can7_Mb1_IrqHandler:
    ldr   r0,=Can7_Mb1_DriverIrqHandler
    bx    r0
    .size Can7_Mb1_IrqHandler, . - Can7_Mb1_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb2To3_IrqHandler
    .type Can7_Mb2To3_IrqHandler, %function
Can7_Mb2To3_IrqHandler:
    ldr   r0,=Can7_Mb2To3_DriverIrqHandler
    bx    r0
    .size Can7_Mb2To3_IrqHandler, . - Can7_Mb2To3_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb4To7_IrqHandler
    .type Can7_Mb4To7_IrqHandler, %function
Can7_Mb4To7_IrqHandler:
    ldr   r0,=Can7_Mb4To7_DriverIrqHandler
    bx    r0
    .size Can7_Mb4To7_IrqHandler, . - Can7_Mb4To7_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb8To15_IrqHandler
    .type Can7_Mb8To15_IrqHandler, %function
Can7_Mb8To15_IrqHandler:
    ldr   r0,=Can7_Mb8To15_DriverIrqHandler
    bx    r0
    .size Can7_Mb8To15_IrqHandler, . - Can7_Mb8To15_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb16To31_IrqHandler
    .type Can7_Mb16To31_IrqHandler, %function
Can7_Mb16To31_IrqHandler:
    ldr   r0,=Can7_Mb16To31_DriverIrqHandler
    bx    r0
    .size Can7_Mb16To31_IrqHandler, . - Can7_Mb16To31_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb32To47_IrqHandler
    .type Can7_Mb32To47_IrqHandler, %function
Can7_Mb32To47_IrqHandler:
    ldr   r0,=Can7_Mb32To47_DriverIrqHandler
    bx    r0
    .size Can7_Mb32To47_IrqHandler, . - Can7_Mb32To47_IrqHandler

    .align 1
    .thumb_func
    .weak Can7_Mb48To63_IrqHandler
    .type Can7_Mb48To63_IrqHandler, %function
Can7_Mb48To63_IrqHandler:
    ldr   r0,=Can7_Mb48To63_DriverIrqHandler
    bx    r0
    .size Can7_Mb48To63_IrqHandler, . - Can7_Mb48To63_IrqHandler

    .align 1
    .thumb_func
    .weak Xspi_IrqHandler
    .type Xspi_IrqHandler, %function
Xspi_IrqHandler:
    ldr   r0,=Xspi_DriverIrqHandler
    bx    r0
    .size Xspi_IrqHandler, . - Xspi_IrqHandler

    .align 1
    .thumb_func
    .weak Kmu_IrqHandler
    .type Kmu_IrqHandler, %function
Kmu_IrqHandler:
    ldr   r0,=Kmu_DriverIrqHandler
    bx    r0
    .size Kmu_IrqHandler, . - Kmu_IrqHandler

    .align 1
    .thumb_func
    .weak Kmu_Ecc_IrqHandler
    .type Kmu_Ecc_IrqHandler, %function
Kmu_Ecc_IrqHandler:
    ldr   r0,=Kmu_Ecc_DriverIrqHandler
    bx    r0
    .size Kmu_Ecc_IrqHandler, . - Kmu_Ecc_IrqHandler

    .align 1
    .thumb_func
    .weak Tim0_Ch_IrqHandler
    .type Tim0_Ch_IrqHandler, %function
Tim0_Ch_IrqHandler:
    ldr   r0,=Tim0_Ch_DriverIrqHandler
    bx    r0
    .size Tim0_Ch_IrqHandler, . - Tim0_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Tim0_Fault_IrqHandler
    .type Tim0_Fault_IrqHandler, %function
Tim0_Fault_IrqHandler:
    ldr   r0,=Tim0_Fault_DriverIrqHandler
    bx    r0
    .size Tim0_Fault_IrqHandler, . - Tim0_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Tim0_Overflow_IrqHandler
    .type Tim0_Overflow_IrqHandler, %function
Tim0_Overflow_IrqHandler:
    ldr   r0,=Tim0_Overflow_DriverIrqHandler
    bx    r0
    .size Tim0_Overflow_IrqHandler, . - Tim0_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Tim0_Rlfl_IrqHandler
    .type Tim0_Rlfl_IrqHandler, %function
Tim0_Rlfl_IrqHandler:
    ldr   r0,=Tim0_Rlfl_DriverIrqHandler
    bx    r0
    .size Tim0_Rlfl_IrqHandler, . - Tim0_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak Tim1_Ch_IrqHandler
    .type Tim1_Ch_IrqHandler, %function
Tim1_Ch_IrqHandler:
    ldr   r0,=Tim1_Ch_DriverIrqHandler
    bx    r0
    .size Tim1_Ch_IrqHandler, . - Tim1_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Tim1_Fault_IrqHandler
    .type Tim1_Fault_IrqHandler, %function
Tim1_Fault_IrqHandler:
    ldr   r0,=Tim1_Fault_DriverIrqHandler
    bx    r0
    .size Tim1_Fault_IrqHandler, . - Tim1_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Tim1_Overflow_IrqHandler
    .type Tim1_Overflow_IrqHandler, %function
Tim1_Overflow_IrqHandler:
    ldr   r0,=Tim1_Overflow_DriverIrqHandler
    bx    r0
    .size Tim1_Overflow_IrqHandler, . - Tim1_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Tim1_Rlfl_IrqHandler
    .type Tim1_Rlfl_IrqHandler, %function
Tim1_Rlfl_IrqHandler:
    ldr   r0,=Tim1_Rlfl_DriverIrqHandler
    bx    r0
    .size Tim1_Rlfl_IrqHandler, . - Tim1_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak Tim2_Ch_IrqHandler
    .type Tim2_Ch_IrqHandler, %function
Tim2_Ch_IrqHandler:
    ldr   r0,=Tim2_Ch_DriverIrqHandler
    bx    r0
    .size Tim2_Ch_IrqHandler, . - Tim2_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Tim2_Fault_IrqHandler
    .type Tim2_Fault_IrqHandler, %function
Tim2_Fault_IrqHandler:
    ldr   r0,=Tim2_Fault_DriverIrqHandler
    bx    r0
    .size Tim2_Fault_IrqHandler, . - Tim2_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Tim2_Overflow_IrqHandler
    .type Tim2_Overflow_IrqHandler, %function
Tim2_Overflow_IrqHandler:
    ldr   r0,=Tim2_Overflow_DriverIrqHandler
    bx    r0
    .size Tim2_Overflow_IrqHandler, . - Tim2_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Tim2_Rlfl_IrqHandler
    .type Tim2_Rlfl_IrqHandler, %function
Tim2_Rlfl_IrqHandler:
    ldr   r0,=Tim2_Rlfl_DriverIrqHandler
    bx    r0
    .size Tim2_Rlfl_IrqHandler, . - Tim2_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak Tim3_Ch_IrqHandler
    .type Tim3_Ch_IrqHandler, %function
Tim3_Ch_IrqHandler:
    ldr   r0,=Tim3_Ch_DriverIrqHandler
    bx    r0
    .size Tim3_Ch_IrqHandler, . - Tim3_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Tim3_Fault_IrqHandler
    .type Tim3_Fault_IrqHandler, %function
Tim3_Fault_IrqHandler:
    ldr   r0,=Tim3_Fault_DriverIrqHandler
    bx    r0
    .size Tim3_Fault_IrqHandler, . - Tim3_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Tim3_Overflow_IrqHandler
    .type Tim3_Overflow_IrqHandler, %function
Tim3_Overflow_IrqHandler:
    ldr   r0,=Tim3_Overflow_DriverIrqHandler
    bx    r0
    .size Tim3_Overflow_IrqHandler, . - Tim3_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Tim3_Rlfl_IrqHandler
    .type Tim3_Rlfl_IrqHandler, %function
Tim3_Rlfl_IrqHandler:
    ldr   r0,=Tim3_Rlfl_DriverIrqHandler
    bx    r0
    .size Tim3_Rlfl_IrqHandler, . - Tim3_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak Tdg0_Tco_IrqHandler
    .type Tdg0_Tco_IrqHandler, %function
Tdg0_Tco_IrqHandler:
    ldr   r0,=Tdg0_Tco_DriverIrqHandler
    bx    r0
    .size Tdg0_Tco_IrqHandler, . - Tdg0_Tco_IrqHandler

    .align 1
    .thumb_func
    .weak Tdg0_Err_IrqHandler
    .type Tdg0_Err_IrqHandler, %function
Tdg0_Err_IrqHandler:
    ldr   r0,=Tdg0_Err_DriverIrqHandler
    bx    r0
    .size Tdg0_Err_IrqHandler, . - Tdg0_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Tdg1_Tco_IrqHandler
    .type Tdg1_Tco_IrqHandler, %function
Tdg1_Tco_IrqHandler:
    ldr   r0,=Tdg1_Tco_DriverIrqHandler
    bx    r0
    .size Tdg1_Tco_IrqHandler, . - Tdg1_Tco_IrqHandler

    .align 1
    .thumb_func
    .weak Tdg1_Err_IrqHandler
    .type Tdg1_Err_IrqHandler, %function
Tdg1_Err_IrqHandler:
    ldr   r0,=Tdg1_Err_DriverIrqHandler
    bx    r0
    .size Tdg1_Err_IrqHandler, . - Tdg1_Err_IrqHandler

    .align 1
    .thumb_func
    .weak I2s0_IrqHandler
    .type I2s0_IrqHandler, %function
I2s0_IrqHandler:
    ldr   r0,=I2s0_DriverIrqHandler
    bx    r0
    .size I2s0_IrqHandler, . - I2s0_IrqHandler

    .align 1
    .thumb_func
    .weak I2s1_IrqHandler
    .type I2s1_IrqHandler, %function
I2s1_IrqHandler:
    ldr   r0,=I2s1_DriverIrqHandler
    bx    r0
    .size I2s1_IrqHandler, . - I2s1_IrqHandler

    .align 1
    .thumb_func
    .weak PortA_IrqHandler
    .type PortA_IrqHandler, %function
PortA_IrqHandler:
    ldr   r0,=PortA_DriverIrqHandler
    bx    r0
    .size PortA_IrqHandler, . - PortA_IrqHandler

    .align 1
    .thumb_func
    .weak PortB_IrqHandler
    .type PortB_IrqHandler, %function
PortB_IrqHandler:
    ldr   r0,=PortB_DriverIrqHandler
    bx    r0
    .size PortB_IrqHandler, . - PortB_IrqHandler

    .align 1
    .thumb_func
    .weak PortC_IrqHandler
    .type PortC_IrqHandler, %function
PortC_IrqHandler:
    ldr   r0,=PortC_DriverIrqHandler
    bx    r0
    .size PortC_IrqHandler, . - PortC_IrqHandler

    .align 1
    .thumb_func
    .weak PortD_IrqHandler
    .type PortD_IrqHandler, %function
PortD_IrqHandler:
    ldr   r0,=PortD_DriverIrqHandler
    bx    r0
    .size PortD_IrqHandler, . - PortD_IrqHandler

    .align 1
    .thumb_func
    .weak PortE_IrqHandler
    .type PortE_IrqHandler, %function
PortE_IrqHandler:
    ldr   r0,=PortE_DriverIrqHandler
    bx    r0
    .size PortE_IrqHandler, . - PortE_IrqHandler

    .align 1
    .thumb_func
    .weak Stim_Ch0_IrqHandler
    .type Stim_Ch0_IrqHandler, %function
Stim_Ch0_IrqHandler:
    ldr   r0,=Stim_Ch0_DriverIrqHandler
    bx    r0
    .size Stim_Ch0_IrqHandler, . - Stim_Ch0_IrqHandler

    .align 1
    .thumb_func
    .weak Rtc_Alarm_IrqHandler
    .type Rtc_Alarm_IrqHandler, %function
Rtc_Alarm_IrqHandler:
    ldr   r0,=Rtc_Alarm_DriverIrqHandler
    bx    r0
    .size Rtc_Alarm_IrqHandler, . - Rtc_Alarm_IrqHandler

    .align 1
    .thumb_func
    .weak Rtc_Second_IrqHandler
    .type Rtc_Second_IrqHandler, %function
Rtc_Second_IrqHandler:
    ldr   r0,=Rtc_Second_DriverIrqHandler
    bx    r0
    .size Rtc_Second_IrqHandler, . - Rtc_Second_IrqHandler

    .align 1
    .thumb_func
    .weak Aes_IrqHandler
    .type Aes_IrqHandler, %function
Aes_IrqHandler:
    ldr   r0,=Aes_DriverIrqHandler
    bx    r0
    .size Aes_IrqHandler, . - Aes_IrqHandler

    .align 1
    .thumb_func
    .weak Trng_IrqHandler
    .type Trng_IrqHandler, %function
Trng_IrqHandler:
    ldr   r0,=Trng_DriverIrqHandler
    bx    r0
    .size Trng_IrqHandler, . - Trng_IrqHandler

    .align 1
    .thumb_func
    .weak Cmu0_IrqHandler
    .type Cmu0_IrqHandler, %function
Cmu0_IrqHandler:
    ldr   r0,=Cmu0_DriverIrqHandler
    bx    r0
    .size Cmu0_IrqHandler, . - Cmu0_IrqHandler

    .align 1
    .thumb_func
    .weak Cmu1_IrqHandler
    .type Cmu1_IrqHandler, %function
Cmu1_IrqHandler:
    ldr   r0,=Cmu1_DriverIrqHandler
    bx    r0
    .size Cmu1_IrqHandler, . - Cmu1_IrqHandler

    .align 1
    .thumb_func
    .weak Cmu2_IrqHandler
    .type Cmu2_IrqHandler, %function
Cmu2_IrqHandler:
    ldr   r0,=Cmu2_DriverIrqHandler
    bx    r0
    .size Cmu2_IrqHandler, . - Cmu2_IrqHandler

    .align 1
    .thumb_func
    .weak Seru_ParityErr_IrqHandler
    .type Seru_ParityErr_IrqHandler, %function
Seru_ParityErr_IrqHandler:
    ldr   r0,=Seru_ParityErr_DriverIrqHandler
    bx    r0
    .size Seru_ParityErr_IrqHandler, . - Seru_ParityErr_IrqHandler

    .align 1
    .thumb_func
    .weak Seru_ChErr_IrqHandler
    .type Seru_ChErr_IrqHandler, %function
Seru_ChErr_IrqHandler:
    ldr   r0,=Seru_ChErr_DriverIrqHandler
    bx    r0
    .size Seru_ChErr_IrqHandler, . - Seru_ChErr_IrqHandler

    .align 1
    .thumb_func
    .weak Scc_IrqHandler
    .type Scc_IrqHandler, %function
Scc_IrqHandler:
    ldr   r0,=Scc_DriverIrqHandler
    bx    r0
    .size Scc_IrqHandler, . - Scc_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm0_Ch_IrqHandler
    .type Mcpwm0_Ch_IrqHandler, %function
Mcpwm0_Ch_IrqHandler:
    ldr   r0,=Mcpwm0_Ch_DriverIrqHandler
    bx    r0
    .size Mcpwm0_Ch_IrqHandler, . - Mcpwm0_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm0_Fault_IrqHandler
    .type Mcpwm0_Fault_IrqHandler, %function
Mcpwm0_Fault_IrqHandler:
    ldr   r0,=Mcpwm0_Fault_DriverIrqHandler
    bx    r0
    .size Mcpwm0_Fault_IrqHandler, . - Mcpwm0_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm0_Overflow_IrqHandler
    .type Mcpwm0_Overflow_IrqHandler, %function
Mcpwm0_Overflow_IrqHandler:
    ldr   r0,=Mcpwm0_Overflow_DriverIrqHandler
    bx    r0
    .size Mcpwm0_Overflow_IrqHandler, . - Mcpwm0_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm0_Rlfl_IrqHandler
    .type Mcpwm0_Rlfl_IrqHandler, %function
Mcpwm0_Rlfl_IrqHandler:
    ldr   r0,=Mcpwm0_Rlfl_DriverIrqHandler
    bx    r0
    .size Mcpwm0_Rlfl_IrqHandler, . - Mcpwm0_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm1_Ch_IrqHandler
    .type Mcpwm1_Ch_IrqHandler, %function
Mcpwm1_Ch_IrqHandler:
    ldr   r0,=Mcpwm1_Ch_DriverIrqHandler
    bx    r0
    .size Mcpwm1_Ch_IrqHandler, . - Mcpwm1_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm1_Fault_IrqHandler
    .type Mcpwm1_Fault_IrqHandler, %function
Mcpwm1_Fault_IrqHandler:
    ldr   r0,=Mcpwm1_Fault_DriverIrqHandler
    bx    r0
    .size Mcpwm1_Fault_IrqHandler, . - Mcpwm1_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm1_Overflow_IrqHandler
    .type Mcpwm1_Overflow_IrqHandler, %function
Mcpwm1_Overflow_IrqHandler:
    ldr   r0,=Mcpwm1_Overflow_DriverIrqHandler
    bx    r0
    .size Mcpwm1_Overflow_IrqHandler, . - Mcpwm1_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm1_Rlfl_IrqHandler
    .type Mcpwm1_Rlfl_IrqHandler, %function
Mcpwm1_Rlfl_IrqHandler:
    ldr   r0,=Mcpwm1_Rlfl_DriverIrqHandler
    bx    r0
    .size Mcpwm1_Rlfl_IrqHandler, . - Mcpwm1_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak Adc0_IrqHandler
    .type Adc0_IrqHandler, %function
Adc0_IrqHandler:
    ldr   r0,=Adc0_DriverIrqHandler
    bx    r0
    .size Adc0_IrqHandler, . - Adc0_IrqHandler

    .align 1
    .thumb_func
    .weak Adc1_IrqHandler
    .type Adc1_IrqHandler, %function
Adc1_IrqHandler:
    ldr   r0,=Adc1_DriverIrqHandler
    bx    r0
    .size Adc1_IrqHandler, . - Adc1_IrqHandler

    .align 1
    .thumb_func
    .weak Cmp0_IrqHandler
    .type Cmp0_IrqHandler, %function
Cmp0_IrqHandler:
    ldr   r0,=Cmp0_DriverIrqHandler
    bx    r0
    .size Cmp0_IrqHandler, . - Cmp0_IrqHandler

    .align 1
    .thumb_func
    .weak Scm_FpuErr_IrqHandler
    .type Scm_FpuErr_IrqHandler, %function
Scm_FpuErr_IrqHandler:
    ldr   r0,=Scm_FpuErr_DriverIrqHandler
    bx    r0
    .size Scm_FpuErr_IrqHandler, . - Scm_FpuErr_IrqHandler

    .align 1
    .thumb_func
    .weak Scm_CacheErr_IrqHandler
    .type Scm_CacheErr_IrqHandler, %function
Scm_CacheErr_IrqHandler:
    ldr   r0,=Scm_CacheErr_DriverIrqHandler
    bx    r0
    .size Scm_CacheErr_IrqHandler, . - Scm_CacheErr_IrqHandler

    .align 1
    .thumb_func
    .weak Hmac_IrqHandler
    .type Hmac_IrqHandler, %function
Hmac_IrqHandler:
    ldr   r0,=Hmac_DriverIrqHandler
    bx    r0
    .size Hmac_IrqHandler, . - Hmac_IrqHandler

    .align 1
    .thumb_func
    .weak Sent0_IrqHandler
    .type Sent0_IrqHandler, %function
Sent0_IrqHandler:
    ldr   r0,=Sent0_DriverIrqHandler
    bx    r0
    .size Sent0_IrqHandler, . - Sent0_IrqHandler

    .align 1
    .thumb_func
    .weak Sent1_IrqHandler
    .type Sent1_IrqHandler, %function
Sent1_IrqHandler:
    ldr   r0,=Sent1_DriverIrqHandler
    bx    r0
    .size Sent1_IrqHandler, . - Sent1_IrqHandler

    .align 1
    .thumb_func
    .weak Tdg2_Tco_IrqHandler
    .type Tdg2_Tco_IrqHandler, %function
Tdg2_Tco_IrqHandler:
    ldr   r0,=Tdg2_Tco_DriverIrqHandler
    bx    r0
    .size Tdg2_Tco_IrqHandler, . - Tdg2_Tco_IrqHandler

    .align 1
    .thumb_func
    .weak Tdg2_Err_IrqHandler
    .type Tdg2_Err_IrqHandler, %function
Tdg2_Err_IrqHandler:
    ldr   r0,=Tdg2_Err_DriverIrqHandler
    bx    r0
    .size Tdg2_Err_IrqHandler, . - Tdg2_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Adc2_IrqHandler
    .type Adc2_IrqHandler, %function
Adc2_IrqHandler:
    ldr   r0,=Adc2_DriverIrqHandler
    bx    r0
    .size Adc2_IrqHandler, . - Adc2_IrqHandler

    .align 1
    .thumb_func
    .weak Ctim_Overflow_IrqHandler
    .type Ctim_Overflow_IrqHandler, %function
Ctim_Overflow_IrqHandler:
    ldr   r0,=Ctim_Overflow_DriverIrqHandler
    bx    r0
    .size Ctim_Overflow_IrqHandler, . - Ctim_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Ctim_Recf_IrqHandler
    .type Ctim_Recf_IrqHandler, %function
Ctim_Recf_IrqHandler:
    ldr   r0,=Ctim_Recf_DriverIrqHandler
    bx    r0
    .size Ctim_Recf_IrqHandler, . - Ctim_Recf_IrqHandler

    .align 1
    .thumb_func
    .weak Ctim_Fecf_IrqHandler
    .type Ctim_Fecf_IrqHandler, %function
Ctim_Fecf_IrqHandler:
    ldr   r0,=Ctim_Fecf_DriverIrqHandler
    bx    r0
    .size Ctim_Fecf_IrqHandler, . - Ctim_Fecf_IrqHandler

    .align 1
    .thumb_func
    .weak Pkc_IrqHandler
    .type Pkc_IrqHandler, %function
Pkc_IrqHandler:
    ldr   r0,=Pkc_DriverIrqHandler
    bx    r0
    .size Pkc_IrqHandler, . - Pkc_IrqHandler

    .align 1
    .thumb_func
    .weak Pkc_Ecc_IrqHandler
    .type Pkc_Ecc_IrqHandler, %function
Pkc_Ecc_IrqHandler:
    ldr   r0,=Pkc_Ecc_DriverIrqHandler
    bx    r0
    .size Pkc_Ecc_IrqHandler, . - Pkc_Ecc_IrqHandler

    .align 1
    .thumb_func
    .weak Stim_Ch1_IrqHandler
    .type Stim_Ch1_IrqHandler, %function
Stim_Ch1_IrqHandler:
    ldr   r0,=Stim_Ch1_DriverIrqHandler
    bx    r0
    .size Stim_Ch1_IrqHandler, . - Stim_Ch1_IrqHandler

    .align 1
    .thumb_func
    .weak Stim_Ch2_IrqHandler
    .type Stim_Ch2_IrqHandler, %function
Stim_Ch2_IrqHandler:
    ldr   r0,=Stim_Ch2_DriverIrqHandler
    bx    r0
    .size Stim_Ch2_IrqHandler, . - Stim_Ch2_IrqHandler

    .align 1
    .thumb_func
    .weak Stim_Ch3_IrqHandler
    .type Stim_Ch3_IrqHandler, %function
Stim_Ch3_IrqHandler:
    ldr   r0,=Stim_Ch3_DriverIrqHandler
    bx    r0
    .size Stim_Ch3_IrqHandler, . - Stim_Ch3_IrqHandler

    .align 1
    .thumb_func
    .weak Cmu3_IrqHandler
    .type Cmu3_IrqHandler, %function
Cmu3_IrqHandler:
    ldr   r0,=Cmu3_DriverIrqHandler
    bx    r0
    .size Cmu3_IrqHandler, . - Cmu3_IrqHandler

    .align 1
    .thumb_func
    .weak Spi4_Txae_IrqHandler
    .type Spi4_Txae_IrqHandler, %function
Spi4_Txae_IrqHandler:
    ldr   r0,=Spi4_Txae_DriverIrqHandler
    bx    r0
    .size Spi4_Txae_IrqHandler, . - Spi4_Txae_IrqHandler

    .align 1
    .thumb_func
    .weak Spi4_Txo_IrqHandler
    .type Spi4_Txo_IrqHandler, %function
Spi4_Txo_IrqHandler:
    ldr   r0,=Spi4_Txo_DriverIrqHandler
    bx    r0
    .size Spi4_Txo_IrqHandler, . - Spi4_Txo_IrqHandler

    .align 1
    .thumb_func
    .weak Spi4_Rxaf_IrqHandler
    .type Spi4_Rxaf_IrqHandler, %function
Spi4_Rxaf_IrqHandler:
    ldr   r0,=Spi4_Rxaf_DriverIrqHandler
    bx    r0
    .size Spi4_Rxaf_IrqHandler, . - Spi4_Rxaf_IrqHandler

    .align 1
    .thumb_func
    .weak Spi4_Rxu_IrqHandler
    .type Spi4_Rxu_IrqHandler, %function
Spi4_Rxu_IrqHandler:
    ldr   r0,=Spi4_Rxu_DriverIrqHandler
    bx    r0
    .size Spi4_Rxu_IrqHandler, . - Spi4_Rxu_IrqHandler

    .align 1
    .thumb_func
    .weak Spi4_Eoj_IrqHandler
    .type Spi4_Eoj_IrqHandler, %function
Spi4_Eoj_IrqHandler:
    ldr   r0,=Spi4_Eoj_DriverIrqHandler
    bx    r0
    .size Spi4_Eoj_IrqHandler, . - Spi4_Eoj_IrqHandler

    .align 1
    .thumb_func
    .weak Spi4_Err_IrqHandler
    .type Spi4_Err_IrqHandler, %function
Spi4_Err_IrqHandler:
    ldr   r0,=Spi4_Err_DriverIrqHandler
    bx    r0
    .size Spi4_Err_IrqHandler, . - Spi4_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Spi5_Txae_IrqHandler
    .type Spi5_Txae_IrqHandler, %function
Spi5_Txae_IrqHandler:
    ldr   r0,=Spi5_Txae_DriverIrqHandler
    bx    r0
    .size Spi5_Txae_IrqHandler, . - Spi5_Txae_IrqHandler

    .align 1
    .thumb_func
    .weak Spi5_Txo_IrqHandler
    .type Spi5_Txo_IrqHandler, %function
Spi5_Txo_IrqHandler:
    ldr   r0,=Spi5_Txo_DriverIrqHandler
    bx    r0
    .size Spi5_Txo_IrqHandler, . - Spi5_Txo_IrqHandler

    .align 1
    .thumb_func
    .weak Spi5_Rxaf_IrqHandler
    .type Spi5_Rxaf_IrqHandler, %function
Spi5_Rxaf_IrqHandler:
    ldr   r0,=Spi5_Rxaf_DriverIrqHandler
    bx    r0
    .size Spi5_Rxaf_IrqHandler, . - Spi5_Rxaf_IrqHandler

    .align 1
    .thumb_func
    .weak Spi5_Rxu_IrqHandler
    .type Spi5_Rxu_IrqHandler, %function
Spi5_Rxu_IrqHandler:
    ldr   r0,=Spi5_Rxu_DriverIrqHandler
    bx    r0
    .size Spi5_Rxu_IrqHandler, . - Spi5_Rxu_IrqHandler

    .align 1
    .thumb_func
    .weak Spi5_Eoj_IrqHandler
    .type Spi5_Eoj_IrqHandler, %function
Spi5_Eoj_IrqHandler:
    ldr   r0,=Spi5_Eoj_DriverIrqHandler
    bx    r0
    .size Spi5_Eoj_IrqHandler, . - Spi5_Eoj_IrqHandler

    .align 1
    .thumb_func
    .weak Spi5_Err_IrqHandler
    .type Spi5_Err_IrqHandler, %function
Spi5_Err_IrqHandler:
    ldr   r0,=Spi5_Err_DriverIrqHandler
    bx    r0
    .size Spi5_Err_IrqHandler, . - Spi5_Err_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm2_Ch_IrqHandler
    .type Mcpwm2_Ch_IrqHandler, %function
Mcpwm2_Ch_IrqHandler:
    ldr   r0,=Mcpwm2_Ch_DriverIrqHandler
    bx    r0
    .size Mcpwm2_Ch_IrqHandler, . - Mcpwm2_Ch_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm2_Fault_IrqHandler
    .type Mcpwm2_Fault_IrqHandler, %function
Mcpwm2_Fault_IrqHandler:
    ldr   r0,=Mcpwm2_Fault_DriverIrqHandler
    bx    r0
    .size Mcpwm2_Fault_IrqHandler, . - Mcpwm2_Fault_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm2_Overflow_IrqHandler
    .type Mcpwm2_Overflow_IrqHandler, %function
Mcpwm2_Overflow_IrqHandler:
    ldr   r0,=Mcpwm2_Overflow_DriverIrqHandler
    bx    r0
    .size Mcpwm2_Overflow_IrqHandler, . - Mcpwm2_Overflow_IrqHandler

    .align 1
    .thumb_func
    .weak Mcpwm2_Rlfl_IrqHandler
    .type Mcpwm2_Rlfl_IrqHandler, %function
Mcpwm2_Rlfl_IrqHandler:
    ldr   r0,=Mcpwm2_Rlfl_DriverIrqHandler
    bx    r0
    .size Mcpwm2_Rlfl_IrqHandler, . - Mcpwm2_Rlfl_IrqHandler

    .align 1
    .thumb_func
    .weak I2c2_IrqHandler
    .type I2c2_IrqHandler, %function
I2c2_IrqHandler:
    ldr   r0,=I2c2_DriverIrqHandler
    bx    r0
    .size I2c2_IrqHandler, . - I2c2_IrqHandler

    .align 1
    .thumb_func
    .weak I2c3_IrqHandler
    .type I2c3_IrqHandler, %function
I2c3_IrqHandler:
    ldr   r0,=I2c3_DriverIrqHandler
    bx    r0
    .size I2c3_IrqHandler, . - I2c3_IrqHandler

/* Define default handlers */
    .macro def_irq_handler  handler_name
    .weak \handler_name
    .set  \handler_name, JumpToSelf
    .endm

/* Zhixin specific interrupt */
    def_irq_handler    Dma_Ch0_DriverIrqHandler
    def_irq_handler    Dma_Ch1_DriverIrqHandler
    def_irq_handler    Dma_Ch2_DriverIrqHandler
    def_irq_handler    Dma_Ch3_DriverIrqHandler
    def_irq_handler    Dma_Ch4_DriverIrqHandler
    def_irq_handler    Dma_Ch5_DriverIrqHandler
    def_irq_handler    Dma_Ch6_DriverIrqHandler
    def_irq_handler    Dma_Ch7_DriverIrqHandler
    def_irq_handler    Dma_Ch8_DriverIrqHandler
    def_irq_handler    Dma_Ch9_DriverIrqHandler
    def_irq_handler    Dma_Ch10_DriverIrqHandler
    def_irq_handler    Dma_Ch11_DriverIrqHandler
    def_irq_handler    Dma_Ch12_DriverIrqHandler
    def_irq_handler    Dma_Ch13_DriverIrqHandler
    def_irq_handler    Dma_Ch14_DriverIrqHandler
    def_irq_handler    Dma_Ch15_DriverIrqHandler
    def_irq_handler    Dma_Err_DriverIrqHandler
    def_irq_handler    Dflash_CmdComplete_DriverIrqHandler
    def_irq_handler    Dflash_Ecc_DriverIrqHandler
    def_irq_handler    Pmu_DriverIrqHandler
    def_irq_handler    Wdog_DriverIrqHandler
    def_irq_handler    Ewdt_DriverIrqHandler
    def_irq_handler    Srmc_DriverIrqHandler
    def_irq_handler    I2c0_DriverIrqHandler
    def_irq_handler    I2c1_DriverIrqHandler
    def_irq_handler    Spi0_Txae_DriverIrqHandler
    def_irq_handler    Spi0_Txo_DriverIrqHandler
    def_irq_handler    Spi0_Rxaf_DriverIrqHandler
    def_irq_handler    Spi0_Rxu_DriverIrqHandler
    def_irq_handler    Spi0_Eoj_DriverIrqHandler
    def_irq_handler    Spi0_Err_DriverIrqHandler
    def_irq_handler    Spi1_Txae_DriverIrqHandler
    def_irq_handler    Spi1_Txo_DriverIrqHandler
    def_irq_handler    Spi1_Rxaf_DriverIrqHandler
    def_irq_handler    Spi1_Rxu_DriverIrqHandler
    def_irq_handler    Spi1_Eoj_DriverIrqHandler
    def_irq_handler    Spi1_Err_DriverIrqHandler
    def_irq_handler    Spi2_Txae_DriverIrqHandler
    def_irq_handler    Spi2_Txo_DriverIrqHandler
    def_irq_handler    Spi2_Rxaf_DriverIrqHandler
    def_irq_handler    Spi2_Rxu_DriverIrqHandler
    def_irq_handler    Spi2_Eoj_DriverIrqHandler
    def_irq_handler    Spi2_Err_DriverIrqHandler
    def_irq_handler    Spi3_Txae_DriverIrqHandler
    def_irq_handler    Spi3_Txo_DriverIrqHandler
    def_irq_handler    Spi3_Rxaf_DriverIrqHandler
    def_irq_handler    Spi3_Rxu_DriverIrqHandler
    def_irq_handler    Spi3_Eoj_DriverIrqHandler
    def_irq_handler    Spi3_Err_DriverIrqHandler
    def_irq_handler    Uart0_DriverIrqHandler
    def_irq_handler    Uart1_DriverIrqHandler
    def_irq_handler    Uart2_DriverIrqHandler
    def_irq_handler    Uart3_DriverIrqHandler
    def_irq_handler    Uart4_DriverIrqHandler
    def_irq_handler    Uart5_DriverIrqHandler
    def_irq_handler    Pflash_CmdComplete_DriverIrqHandler
    def_irq_handler    Pflash_Ecc_DriverIrqHandler
    def_irq_handler    Can0_Erf_DriverIrqHandler
    def_irq_handler    Can0_BusOff_DriverIrqHandler
    def_irq_handler    Can0_Err_DriverIrqHandler
    def_irq_handler    Can0_PnWake_DriverIrqHandler
    def_irq_handler    Can0_Mb0_DriverIrqHandler
    def_irq_handler    Can0_Mb1_DriverIrqHandler
    def_irq_handler    Can0_Mb2To3_DriverIrqHandler
    def_irq_handler    Can0_Mb4To7_DriverIrqHandler
    def_irq_handler    Can0_Mb8To15_DriverIrqHandler
    def_irq_handler    Can0_Mb16To31_DriverIrqHandler
    def_irq_handler    Can0_Mb32To47_DriverIrqHandler
    def_irq_handler    Can0_Mb48To63_DriverIrqHandler
    def_irq_handler    Can0_Mb64To95_DriverIrqHandler
    def_irq_handler    Can0_Mb96To127_DriverIrqHandler
    def_irq_handler    Can1_Erf_DriverIrqHandler
    def_irq_handler    Can1_BusOff_DriverIrqHandler
    def_irq_handler    Can1_Err_DriverIrqHandler
    def_irq_handler    Can1_PnWake_DriverIrqHandler
    def_irq_handler    Can1_Mb0_DriverIrqHandler
    def_irq_handler    Can1_Mb1_DriverIrqHandler
    def_irq_handler    Can1_Mb2To3_DriverIrqHandler
    def_irq_handler    Can1_Mb4To7_DriverIrqHandler
    def_irq_handler    Can1_Mb8To15_DriverIrqHandler
    def_irq_handler    Can1_Mb16To31_DriverIrqHandler
    def_irq_handler    Can1_Mb32To47_DriverIrqHandler
    def_irq_handler    Can1_Mb48To63_DriverIrqHandler
    def_irq_handler    Can1_Mb64To95_DriverIrqHandler
    def_irq_handler    Can1_Mb96To127_DriverIrqHandler
    def_irq_handler    Can2_BusOff_DriverIrqHandler
    def_irq_handler    Can2_Err_DriverIrqHandler
    def_irq_handler    Can2_PnWake_DriverIrqHandler
    def_irq_handler    Can2_Mb0_DriverIrqHandler
    def_irq_handler    Can2_Mb1_DriverIrqHandler
    def_irq_handler    Can2_Mb2To3_DriverIrqHandler
    def_irq_handler    Can2_Mb4To7_DriverIrqHandler
    def_irq_handler    Can2_Mb8To15_DriverIrqHandler
    def_irq_handler    Can2_Mb16To31_DriverIrqHandler
    def_irq_handler    Can2_Mb32To47_DriverIrqHandler
    def_irq_handler    Can2_Mb48To63_DriverIrqHandler
    def_irq_handler    Can3_BusOff_DriverIrqHandler
    def_irq_handler    Can3_Err_DriverIrqHandler
    def_irq_handler    Can3_PnWake_DriverIrqHandler
    def_irq_handler    Can3_Mb0_DriverIrqHandler
    def_irq_handler    Can3_Mb1_DriverIrqHandler
    def_irq_handler    Can3_Mb2To3_DriverIrqHandler
    def_irq_handler    Can3_Mb4To7_DriverIrqHandler
    def_irq_handler    Can3_Mb8To15_DriverIrqHandler
    def_irq_handler    Can3_Mb16To31_DriverIrqHandler
    def_irq_handler    Can3_Mb32To47_DriverIrqHandler
    def_irq_handler    Can3_Mb48To63_DriverIrqHandler
    def_irq_handler    Can4_BusOff_DriverIrqHandler
    def_irq_handler    Can4_Err_DriverIrqHandler
    def_irq_handler    Can4_PnWake_DriverIrqHandler
    def_irq_handler    Can4_Mb0_DriverIrqHandler
    def_irq_handler    Can4_Mb1_DriverIrqHandler
    def_irq_handler    Can4_Mb2To3_DriverIrqHandler
    def_irq_handler    Can4_Mb4To7_DriverIrqHandler
    def_irq_handler    Can4_Mb8To15_DriverIrqHandler
    def_irq_handler    Can4_Mb16To31_DriverIrqHandler
    def_irq_handler    Can4_Mb32To47_DriverIrqHandler
    def_irq_handler    Can4_Mb48To63_DriverIrqHandler
    def_irq_handler    Can5_BusOff_DriverIrqHandler
    def_irq_handler    Can5_Err_DriverIrqHandler
    def_irq_handler    Can5_PnWake_DriverIrqHandler
    def_irq_handler    Can5_Mb0_DriverIrqHandler
    def_irq_handler    Can5_Mb1_DriverIrqHandler
    def_irq_handler    Can5_Mb2To3_DriverIrqHandler
    def_irq_handler    Can5_Mb4To7_DriverIrqHandler
    def_irq_handler    Can5_Mb8To15_DriverIrqHandler
    def_irq_handler    Can5_Mb16To31_DriverIrqHandler
    def_irq_handler    Can5_Mb32To47_DriverIrqHandler
    def_irq_handler    Can5_Mb48To63_DriverIrqHandler
    def_irq_handler    Can6_BusOff_DriverIrqHandler
    def_irq_handler    Can6_Err_DriverIrqHandler
    def_irq_handler    Can6_PnWake_DriverIrqHandler
    def_irq_handler    Can6_Mb0_DriverIrqHandler
    def_irq_handler    Can6_Mb1_DriverIrqHandler
    def_irq_handler    Can6_Mb2To3_DriverIrqHandler
    def_irq_handler    Can6_Mb4To7_DriverIrqHandler
    def_irq_handler    Can6_Mb8To15_DriverIrqHandler
    def_irq_handler    Can6_Mb16To31_DriverIrqHandler
    def_irq_handler    Can6_Mb32To47_DriverIrqHandler
    def_irq_handler    Can6_Mb48To63_DriverIrqHandler
    def_irq_handler    Can7_BusOff_DriverIrqHandler
    def_irq_handler    Can7_Err_DriverIrqHandler
    def_irq_handler    Can7_PnWake_DriverIrqHandler
    def_irq_handler    Can7_Mb0_DriverIrqHandler
    def_irq_handler    Can7_Mb1_DriverIrqHandler
    def_irq_handler    Can7_Mb2To3_DriverIrqHandler
    def_irq_handler    Can7_Mb4To7_DriverIrqHandler
    def_irq_handler    Can7_Mb8To15_DriverIrqHandler
    def_irq_handler    Can7_Mb16To31_DriverIrqHandler
    def_irq_handler    Can7_Mb32To47_DriverIrqHandler
    def_irq_handler    Can7_Mb48To63_DriverIrqHandler
    def_irq_handler    Xspi_DriverIrqHandler
    def_irq_handler    Kmu_DriverIrqHandler
    def_irq_handler    Kmu_Ecc_DriverIrqHandler
    def_irq_handler    Tim0_Ch_DriverIrqHandler
    def_irq_handler    Tim0_Fault_DriverIrqHandler
    def_irq_handler    Tim0_Overflow_DriverIrqHandler
    def_irq_handler    Tim0_Rlfl_DriverIrqHandler
    def_irq_handler    Tim1_Ch_DriverIrqHandler
    def_irq_handler    Tim1_Fault_DriverIrqHandler
    def_irq_handler    Tim1_Overflow_DriverIrqHandler
    def_irq_handler    Tim1_Rlfl_DriverIrqHandler
    def_irq_handler    Tim2_Ch_DriverIrqHandler
    def_irq_handler    Tim2_Fault_DriverIrqHandler
    def_irq_handler    Tim2_Overflow_DriverIrqHandler
    def_irq_handler    Tim2_Rlfl_DriverIrqHandler
    def_irq_handler    Tim3_Ch_DriverIrqHandler
    def_irq_handler    Tim3_Fault_DriverIrqHandler
    def_irq_handler    Tim3_Overflow_DriverIrqHandler
    def_irq_handler    Tim3_Rlfl_DriverIrqHandler
    def_irq_handler    Tdg0_Tco_DriverIrqHandler
    def_irq_handler    Tdg0_Err_DriverIrqHandler
    def_irq_handler    Tdg1_Tco_DriverIrqHandler
    def_irq_handler    Tdg1_Err_DriverIrqHandler
    def_irq_handler    I2s0_DriverIrqHandler
    def_irq_handler    I2s1_DriverIrqHandler
    def_irq_handler    PortA_DriverIrqHandler
    def_irq_handler    PortB_DriverIrqHandler
    def_irq_handler    PortC_DriverIrqHandler
    def_irq_handler    PortD_DriverIrqHandler
    def_irq_handler    PortE_DriverIrqHandler
    def_irq_handler    Stim_Ch0_DriverIrqHandler
    def_irq_handler    Rtc_Alarm_DriverIrqHandler
    def_irq_handler    Rtc_Second_DriverIrqHandler
    def_irq_handler    Aes_DriverIrqHandler
    def_irq_handler    Trng_DriverIrqHandler
    def_irq_handler    Cmu0_DriverIrqHandler
    def_irq_handler    Cmu1_DriverIrqHandler
    def_irq_handler    Cmu2_DriverIrqHandler
    def_irq_handler    Seru_ParityErr_DriverIrqHandler
    def_irq_handler    Seru_ChErr_DriverIrqHandler
    def_irq_handler    Scc_DriverIrqHandler
    def_irq_handler    Mcpwm0_Ch_DriverIrqHandler
    def_irq_handler    Mcpwm0_Fault_DriverIrqHandler
    def_irq_handler    Mcpwm0_Overflow_DriverIrqHandler
    def_irq_handler    Mcpwm0_Rlfl_DriverIrqHandler
    def_irq_handler    Mcpwm1_Ch_DriverIrqHandler
    def_irq_handler    Mcpwm1_Fault_DriverIrqHandler
    def_irq_handler    Mcpwm1_Overflow_DriverIrqHandler
    def_irq_handler    Mcpwm1_Rlfl_DriverIrqHandler
    def_irq_handler    Adc0_DriverIrqHandler
    def_irq_handler    Adc1_DriverIrqHandler
    def_irq_handler    Cmp0_DriverIrqHandler
    def_irq_handler    Scm_FpuErr_DriverIrqHandler
    def_irq_handler    Scm_CacheErr_DriverIrqHandler
    def_irq_handler    Hmac_DriverIrqHandler
    def_irq_handler    Sent0_DriverIrqHandler
    def_irq_handler    Sent1_DriverIrqHandler
    def_irq_handler    Tdg2_Tco_DriverIrqHandler
    def_irq_handler    Tdg2_Err_DriverIrqHandler
    def_irq_handler    Adc2_DriverIrqHandler
    def_irq_handler    Ctim_Overflow_DriverIrqHandler
    def_irq_handler    Ctim_Recf_DriverIrqHandler
    def_irq_handler    Ctim_Fecf_DriverIrqHandler
    def_irq_handler    Reserved214_IrqHandler
    def_irq_handler    Pkc_DriverIrqHandler
    def_irq_handler    Pkc_Ecc_DriverIrqHandler
    def_irq_handler    Stim_Ch1_DriverIrqHandler
    def_irq_handler    Stim_Ch2_DriverIrqHandler
    def_irq_handler    Stim_Ch3_DriverIrqHandler
    def_irq_handler    Cmu3_DriverIrqHandler
    def_irq_handler    Spi4_Txae_DriverIrqHandler
    def_irq_handler    Spi4_Txo_DriverIrqHandler
    def_irq_handler    Spi4_Rxaf_DriverIrqHandler
    def_irq_handler    Spi4_Rxu_DriverIrqHandler
    def_irq_handler    Spi4_Eoj_DriverIrqHandler
    def_irq_handler    Spi4_Err_DriverIrqHandler
    def_irq_handler    Spi5_Txae_DriverIrqHandler
    def_irq_handler    Spi5_Txo_DriverIrqHandler
    def_irq_handler    Spi5_Rxaf_DriverIrqHandler
    def_irq_handler    Spi5_Rxu_DriverIrqHandler
    def_irq_handler    Spi5_Eoj_DriverIrqHandler
    def_irq_handler    Spi5_Err_DriverIrqHandler
    def_irq_handler    Mcpwm2_Ch_DriverIrqHandler
    def_irq_handler    Mcpwm2_Fault_DriverIrqHandler
    def_irq_handler    Mcpwm2_Overflow_DriverIrqHandler
    def_irq_handler    Mcpwm2_Rlfl_DriverIrqHandler
    def_irq_handler    I2c2_DriverIrqHandler
    def_irq_handler    I2c3_DriverIrqHandler
    def_irq_handler    Reserved239_IrqHandler


    .end
