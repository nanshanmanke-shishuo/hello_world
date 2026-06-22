/* ---------------------------------------------------------                             */
/* @file      : Z20K148MB_startup.s                                                      */
/* @brief     : Z20K148MB Device Vector Table Source File.                               */
/* @version   : 1.0.0                                                                    */
/*              - Platform: Z20K148MB                                                    */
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
    .long   Reserved4_IrqHandler           /* irq 4 : Reserved IRQHandler*/
    .long   Reserved5_IrqHandler           /* irq 5 : Reserved IRQHandler*/
    .long   Reserved6_IrqHandler           /* irq 6 : Reserved IRQHandler*/
    .long   Reserved7_IrqHandler           /* irq 7 : Reserved IRQHandler*/
    .long   Reserved8_IrqHandler           /* irq 8 : Reserved IRQHandler*/
    .long   Reserved9_IrqHandler           /* irq 9 : Reserved IRQHandler*/
    .long   Reserved10_IrqHandler          /* irq 10 : Reserved IRQHandler*/
    .long   Reserved11_IrqHandler          /* irq 11 : Reserved IRQHandler*/
    .long   Reserved12_IrqHandler          /* irq 12 : Reserved IRQHandler*/
    .long   Reserved13_IrqHandler          /* irq 13 : Reserved IRQHandler*/
    .long   Reserved14_IrqHandler          /* irq 14 : Reserved IRQHandler*/
    .long   Reserved15_IrqHandler          /* irq 15 : Reserved IRQHandler*/
    .long   Dma_Err_IrqHandler             /* irq 16 : Dma channel error IrqHandler*/
    .long   Dflash_CmdComplete_IrqHandler   /* irq 17 : Dflash command complete IrqHandler*/
    .long   Dflash_Ecc_IrqHandler           /* irq 18 : Dflash double-bit Ecc IrqHandler*/
    .long   Pmu_IrqHandler                 /* irq 19 : PMU LVD/LVW IrqHandler*/
    .long   Wdog_IrqHandler                /* irq 20 : watchdog IrqHandler*/
    .long   Reserved21_IrqHandler          /* irq 21 : Reserved IRQHandler*/
    .long   Srmc_IrqHandler                /* irq 22 : system reset and mode control IrqHandler*/
    .long   I2c0_IrqHandler                /* irq 23 : I2C 0 IrqHandler*/
    .long   Reserved24_IrqHandler          /* irq 24 : Reserved IRQHandler*/
    .long   Spi0_Txae_IrqHandler           /* irq 25 : Spi 0 TX FIFO almost empty IrqHandler*/
    .long   Spi0_Txo_IrqHandler            /* irq 26 : Spi 0 TX FIFO overflow IrqHandler*/
    .long   Spi0_Rxaf_IrqHandler           /* irq 27 : Spi 0 RX FIFO almost full IrqHandler*/
    .long   Spi0_Rxu_IrqHandler            /* irq 28 : Spi 0 RX FIFO underflow IrqHandler*/
    .long   Spi0_Eoj_IrqHandler            /* irq 29 : Spi 0 end of job IrqHandler*/
    .long   Spi0_Err_IrqHandler            /* irq 30 : Spi 0 error IrqHandler*/
    .long   Spi1_Txae_IrqHandler           /* irq 31 : Spi 1 TX FIFO almost empty IrqHandler*/
    .long   Spi1_Txo_IrqHandler            /* irq 32 : Spi 1 TX FIFO overflow IrqHandler*/
    .long   Spi1_Rxaf_IrqHandler           /* irq 33 : Spi 1 RX FIFO almost full IrqHandler*/
    .long   Spi1_Rxu_IrqHandler            /* irq 34 : Spi 1 RX FIFO underflow IrqHandler*/
    .long   Spi1_Eoj_IrqHandler            /* irq 35 : Spi 1 end of job IrqHandler*/
    .long   Spi1_Err_IrqHandler            /* irq 36 : Spi 1 error IrqHandler*/
    .long   Reserved37_IrqHandler          /* irq 37 : Reserved IRQHandler*/
    .long   Reserved38_IrqHandler          /* irq 38 : Reserved IRQHandler*/
    .long   Reserved39_IrqHandler          /* irq 39 : Reserved IRQHandler*/
    .long   Reserved40_IrqHandler          /* irq 40 : Reserved IRQHandler*/
    .long   Reserved41_IrqHandler          /* irq 41 : Reserved IRQHandler*/
    .long   Reserved42_IrqHandler          /* irq 42 : Reserved IRQHandler*/
    .long   Reserved43_IrqHandler          /* irq 43 : Reserved IRQHandler*/
    .long   Reserved44_IrqHandler          /* irq 44 : Reserved IRQHandler*/
    .long   Reserved45_IrqHandler          /* irq 45 : Reserved IRQHandler*/
    .long   Reserved46_IrqHandler          /* irq 46 : Reserved IRQHandler*/
    .long   Reserved47_IrqHandler          /* irq 47 : Reserved IRQHandler*/
    .long   Reserved48_IrqHandler          /* irq 48 : Reserved IRQHandler*/
    .long   Uart0_IrqHandler               /* irq 49 : Uart 0 IrqHandler*/
    .long   Uart1_IrqHandler               /* irq 50 : Uart 1 IrqHandler*/
    .long   Reserved51_IrqHandler          /* irq 51 : Reserved IRQHandler*/
    .long   Reserved52_IrqHandler          /* irq 52 : Reserved IRQHandler*/
    .long   Reserved53_IrqHandler          /* irq 53 : Reserved IRQHandler*/
    .long   Reserved54_IrqHandler          /* irq 54 : Reserved IRQHandler*/
    .long   Pflash_CmdComplete_IrqHandler  /* irq 55 : Program flash command complete IRQHandler*/
    .long   Pflash_Ecc_IrqHandler          /* irq 56 : Program flash double-bit Ecc IRQHandler*/
    .long   Can0_Erf_IrqHandler            /* irq 57 : CAN 0 enhanced RX FIFO IRQHandler*/
    .long   Can0_BusOff_IrqHandler         /* irq 58 : CAN 0 bus off IRQHandler*/
    .long   Can0_Err_IrqHandler            /* irq 59 : CAN 0 error IRQHandler*/
    .long   Can0_PnWake_IrqHandler         /* irq 60 : CAN 0 wakeup IRQHandler*/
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
    .long   Can1_Erf_IrqHandler            /* irq 71 : CAN 1 enhanced RX FIFO IRQHandler*/
    .long   Can1_BusOff_IrqHandler         /* irq 72 : CAN 1 bus off IRQHandler*/
    .long   Can1_Err_IrqHandler            /* irq 73 : CAN 1 error IRQHandler*/
    .long   Can1_PnWake_IrqHandler         /* irq 74 : CAN 1 wakeup IRQHandler*/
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
    .long   Reserved85_IrqHandler          /* irq 85 : Reserved IRQHandler*/
    .long   Reserved86_IrqHandler          /* irq 86 : Reserved IRQHandler*/
    .long   Reserved87_IrqHandler          /* irq 87 : Reserved IRQHandler*/
    .long   Reserved88_IrqHandler          /* irq 88 : Reserved IRQHandler*/
    .long   Reserved89_IrqHandler          /* irq 89 : Reserved IRQHandler*/
    .long   Reserved90_IrqHandler          /* irq 90 : Reserved IRQHandler*/
    .long   Reserved91_IrqHandler          /* irq 91 : Reserved IRQHandler*/
    .long   Reserved92_IrqHandler          /* irq 92 : Reserved IRQHandler*/
    .long   Reserved93_IrqHandler          /* irq 93 : Reserved IRQHandler*/
    .long   Reserved94_IrqHandler          /* irq 94 : Reserved IRQHandler*/
    .long   Reserved95_IrqHandler          /* irq 95 : Reserved IRQHandler*/
    .long   Reserved96_IrqHandler          /* irq 96 : Reserved IRQHandler*/
    .long   Reserved97_IrqHandler          /* irq 97 : Reserved IRQHandler*/
    .long   Reserved98_IrqHandler          /* irq 98 : Reserved IRQHandler*/
    .long   Reserved99_IrqHandler          /* irq 99 : Reserved IRQHandler*/
    .long   Reserved100_IrqHandler         /* irq 100 : Reserved IRQHandler*/
    .long   Reserved101_IrqHandler         /* irq 101 : Reserved IRQHandler*/
    .long   Reserved102_IrqHandler         /* irq 102 : Reserved IRQHandler*/
    .long   Reserved103_IrqHandler         /* irq 103 : Reserved IRQHandler*/
    .long   Reserved104_IrqHandler         /* irq 104 : Reserved IRQHandler*/
    .long   Reserved105_IrqHandler         /* irq 105 : Reserved IRQHandler*/
    .long   Reserved106_IrqHandler         /* irq 106 : Reserved IRQHandler*/
    .long   Reserved107_IrqHandler         /* irq 107 : Reserved IRQHandler*/
    .long   Reserved108_IrqHandler         /* irq 108 : Reserved IRQHandler*/
    .long   Reserved109_IrqHandler         /* irq 109 : Reserved IRQHandler*/
    .long   Reserved110_IrqHandler         /* irq 110 : Reserved IRQHandler*/
    .long   Reserved111_IrqHandler         /* irq 111 : Reserved IRQHandler*/
    .long   Reserved112_IrqHandler         /* irq 112 : Reserved IRQHandler*/
    .long   Reserved113_IrqHandler         /* irq 113 : Reserved IRQHandler*/
    .long   Reserved114_IrqHandler         /* irq 114 : Reserved IRQHandler*/
    .long   Reserved115_IrqHandler         /* irq 115 : Reserved IRQHandler*/
    .long   Reserved116_IrqHandler         /* irq 116 : Reserved IRQHandler*/
    .long   Reserved117_IrqHandler         /* irq 117 : Reserved IRQHandler*/
    .long   Reserved118_IrqHandler         /* irq 118 : Reserved IRQHandler*/
    .long   Reserved119_IrqHandler         /* irq 119 : Reserved IRQHandler*/
    .long   Reserved120_IrqHandler         /* irq 120 : Reserved IRQHandler*/
    .long   Reserved121_IrqHandler         /* irq 121 : Reserved IRQHandler*/
    .long   Reserved122_IrqHandler         /* irq 122 : Reserved IRQHandler*/
    .long   Reserved123_IrqHandler         /* irq 123 : Reserved IRQHandler*/
    .long   Reserved124_IrqHandler         /* irq 124 : Reserved IRQHandler*/
    .long   Reserved125_IrqHandler         /* irq 125 : Reserved IRQHandler*/
    .long   Reserved126_IrqHandler         /* irq 126 : Reserved IRQHandler*/
    .long   Reserved127_IrqHandler         /* irq 127 : Reserved IRQHandler*/
    .long   Reserved128_IrqHandler         /* irq 128 : Reserved IRQHandler*/
    .long   Reserved129_IrqHandler         /* irq 129 : Reserved IRQHandler*/
    .long   Reserved130_IrqHandler         /* irq 130 : Reserved IRQHandler*/
    .long   Reserved131_IrqHandler         /* irq 131 : Reserved IRQHandler*/
    .long   Reserved132_IrqHandler         /* irq 132 : Reserved IRQHandler*/
    .long   Reserved133_IrqHandler         /* irq 133 : Reserved IRQHandler*/
    .long   Reserved134_IrqHandler         /* irq 134 : Reserved IRQHandler*/
    .long   Reserved135_IrqHandler         /* irq 135 : Reserved IRQHandler*/
    .long   Reserved136_IrqHandler         /* irq 136 : Reserved IRQHandler*/
    .long   Reserved137_IrqHandler         /* irq 137 : Reserved IRQHandler*/
    .long   Reserved138_IrqHandler         /* irq 138 : Reserved IRQHandler*/
    .long   Reserved139_IrqHandler         /* irq 139 : Reserved IRQHandler*/
    .long   Reserved140_IrqHandler         /* irq 140 : Reserved IRQHandler*/
    .long   Reserved141_IrqHandler         /* irq 141 : Reserved IRQHandler*/
    .long   Reserved142_IrqHandler         /* irq 142 : Reserved IRQHandler*/
    .long   Reserved143_IrqHandler         /* irq 143 : Reserved IRQHandler*/
    .long   Reserved144_IrqHandler         /* irq 144 : Reserved IRQHandler*/
    .long   Reserved145_IrqHandler         /* irq 145 : Reserved IRQHandler*/
    .long   Reserved146_IrqHandler         /* irq 146 : Reserved IRQHandler*/
    .long   Reserved147_IrqHandler         /* irq 147 : Reserved IRQHandler*/
    .long   Reserved148_IrqHandler         /* irq 148 : Reserved IRQHandler*/
    .long   Reserved149_IrqHandler         /* irq 149 : Reserved IRQHandler*/
    .long   Reserved150_IrqHandler         /* irq 150 : Reserved IRQHandler*/
    .long   Reserved151_IrqHandler         /* irq 151 : Reserved IRQHandler*/
    .long   Kmu_IrqHandler                 /* irq 152 : KMU IrqHandler*/
    .long   Kmu_Ecc_IrqHandler             /* irq 153 : KMU ECC IrqHandler*/
    .long   Tim0_Ch_IrqHandler             /* irq 154 : TIM0 channel IrqHandler*/
    .long   Tim0_Fault_IrqHandler          /* irq 155 : TIM0 fault IrqHandler*/
    .long   Tim0_Overflow_IrqHandler       /* irq 156 : TIM0 overflow IrqHandler*/
    .long   Tim0_Rlfl_IrqHandler           /* irq 157 : TIM0 reload IrqHandler*/
    .long   Tim1_Ch_IrqHandler             /* irq 158 : TIM1 channel IrqHandler*/
    .long   Tim1_Fault_IrqHandler          /* irq 159 : TIM1 fault IrqHandler*/
    .long   Tim1_Overflow_IrqHandler       /* irq 160 : TIM1 overflow IrqHandler*/
    .long   Tim1_Rlfl_IrqHandler           /* irq 161 : TIM1 reload IrqHandler*/
    .long   Tim2_Ch_IrqHandler             /* irq 162 : TIM2 channel IrqHandler*/
    .long   Tim2_Fault_IrqHandler          /* irq 163 : TIM2 fault IrqHandler*/
    .long   Tim2_Overflow_IrqHandler       /* irq 164 : TIM2 overflow IrqHandler*/
    .long   Tim2_Rlfl_IrqHandler           /* irq 165 : TIM2 reload IrqHandler*/
    .long   Reserved166_IrqHandler         /* irq 166 : Reserved IRQHandler*/
    .long   Reserved167_IrqHandler         /* irq 167 : Reserved IRQHandler*/
    .long   Reserved168_IrqHandler         /* irq 168 : Reserved IRQHandler*/
    .long   Reserved169_IrqHandler         /* irq 169 : Reserved IRQHandler*/
    .long   Tdg0_Tco_IrqHandler            /* irq 170 : Tdg0 channel IrqHandler*/
    .long   Tdg0_Err_IrqHandler            /* irq 171 : Tdg0 error IrqHandler*/
    .long   Reserved172_IrqHandler         /* irq 172 : Reserved IRQHandler*/
    .long   Reserved173_IrqHandler         /* irq 173 : Reserved IRQHandler*/
    .long   Reserved174_IrqHandler         /* irq 174 : Reserved IRQHandler*/
    .long   Reserved175_IrqHandler         /* irq 175 : Reserved IRQHandler*/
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
    .long   Reserved192_IrqHandler         /* irq 192 : Reserved IRQHandler*/
    .long   Reserved193_IrqHandler         /* irq 193 : Reserved IRQHandler*/
    .long   Reserved194_IrqHandler         /* irq 194 : Reserved IRQHandler*/
    .long   Reserved195_IrqHandler         /* irq 195 : Reserved IRQHandler*/
    .long   Reserved196_IrqHandler         /* irq 196 : Reserved IRQHandler*/
    .long   Reserved197_IrqHandler         /* irq 197 : Reserved IRQHandler*/
    .long   Reserved198_IrqHandler         /* irq 198 : Reserved IRQHandler*/
    .long   Reserved199_IrqHandler         /* irq 199 : Reserved IRQHandler*/
    .long   Adc0_IrqHandler                /* irq 200 : ADC0 IRQHandler*/
    .long   Reserved201_IrqHandler         /* irq 201 : Reserved IRQHandler*/
    .long   Reserved202_IrqHandler         /* irq 202 : Reserved IRQHandler*/
    .long   Scm_FpuErr_IrqHandler          /* irq 203 : FPU error IRQHandler*/
    .long   Scm_CacheErr_IrqHandler        /* irq 204 : Cache error IRQHandler*/
    .long   Hmac_IrqHandler                /* irq 205 : HMAC IRQHandler*/
    .long   Reserved206_IrqHandler         /* irq 206 : Reserved IRQHandler*/
    .long   Reserved207_IrqHandler         /* irq 207 : Reserved IRQHandler*/
    .long   Reserved208_IrqHandler         /* irq 208 : Reserved IRQHandler*/
    .long   Reserved209_IrqHandler         /* irq 209 : Reserved IRQHandler*/
    .long   Reserved210_IrqHandler         /* irq 210 : Reserved IRQHandler*/
    .long   Ctim_Overflow_IrqHandler       /* irq 211 : Ctim timer overflow IRQHandler*/
    .long   Ctim_Recf_IrqHandler           /* irq 212 : Ctim rising edge capture IRQHandler*/
    .long   Ctim_Fecf_IrqHandler           /* irq 213 : Ctim falling edge capture IRQHandler*/
    .long   Reserved214_IrqHandler         /* irq 214 : Reserved IRQHandler*/
    .long   Pkc_IrqHandler                 /* irq 215 : PKC IRQHandler*/
    .long   Pkc_Ecc_IrqHandler             /* irq 216 : PKC ECC IRQHandler*/
    .long   Stim_Ch1_IrqHandler            /* irq 217 : Stim Ch1 IRQHandler*/
    .long   Stim_Ch2_IrqHandler            /* irq 218 : Stim Ch2 IRQHandler*/
    .long   Stim_Ch3_IrqHandler            /* irq 219 : Stim Ch3 IRQHandler*/
    .long   Cmu3_IrqHandler                /* irq 220 : CMU3 IRQHandler*/
    .long   Reserved221_IrqHandler         /* irq 221 : Reserved IRQHandler*/
    .long   Reserved222_IrqHandler         /* irq 222 : Reserved IRQHandler*/
    .long   Reserved223_IrqHandler         /* irq 223 : Reserved IRQHandler*/
    .long   Reserved224_IrqHandler         /* irq 224 : Reserved IRQHandler*/
    .long   Reserved225_IrqHandler         /* irq 225 : Reserved IRQHandler*/
    .long   Reserved226_IrqHandler         /* irq 226 : Reserved IRQHandler*/
    .long   Reserved227_IrqHandler         /* irq 227 : Reserved IRQHandler*/
    .long   Reserved228_IrqHandler         /* irq 228 : Reserved IRQHandler*/
    .long   Reserved229_IrqHandler         /* irq 229 : Reserved IRQHandler*/
    .long   Reserved230_IrqHandler         /* irq 230 : Reserved IRQHandler*/
    .long   Reserved231_IrqHandler         /* irq 231 : Reserved IRQHandler*/
    .long   Reserved232_IrqHandler         /* irq 232 : Reserved IRQHandler*/
    .long   Reserved233_IrqHandler         /* irq 233 : Reserved IRQHandler*/
    .long   Reserved234_IrqHandler         /* irq 234 : Reserved IRQHandler*/
    .long   Reserved235_IrqHandler         /* irq 235 : Reserved IRQHandler*/
    .long   Reserved236_IrqHandler         /* irq 236 : Reserved IRQHandler*/
    .long   Reserved237_IrqHandler         /* irq 237 : Reserved IRQHandler*/
    .long   Reserved238_IrqHandler         /* irq 238 : Reserved IRQHandler*/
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
    .weak Adc0_IrqHandler
    .type Adc0_IrqHandler, %function
Adc0_IrqHandler:
    ldr   r0,=Adc0_DriverIrqHandler
    bx    r0
    .size Adc0_IrqHandler, . - Adc0_IrqHandler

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
    def_irq_handler    Reserved4_IrqHandler
    def_irq_handler    Reserved5_IrqHandler
    def_irq_handler    Reserved6_IrqHandler
    def_irq_handler    Reserved7_IrqHandler
    def_irq_handler    Reserved8_IrqHandler
    def_irq_handler    Reserved9_IrqHandler
    def_irq_handler    Reserved10_IrqHandler
    def_irq_handler    Reserved11_IrqHandler
    def_irq_handler    Reserved12_IrqHandler
    def_irq_handler    Reserved13_IrqHandler
    def_irq_handler    Reserved14_IrqHandler
    def_irq_handler    Reserved15_IrqHandler
    def_irq_handler    Dma_Err_DriverIrqHandler
    def_irq_handler    Dflash_CmdComplete_DriverIrqHandler
    def_irq_handler    Dflash_Ecc_DriverIrqHandler
    def_irq_handler    Pmu_DriverIrqHandler
    def_irq_handler    Wdog_DriverIrqHandler
    def_irq_handler    Reserved21_IrqHandler
    def_irq_handler    Srmc_DriverIrqHandler
    def_irq_handler    I2c0_DriverIrqHandler
    def_irq_handler    Reserved24_IrqHandler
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
    def_irq_handler    Reserved37_IrqHandler
    def_irq_handler    Reserved38_IrqHandler
    def_irq_handler    Reserved39_IrqHandler
    def_irq_handler    Reserved40_IrqHandler
    def_irq_handler    Reserved41_IrqHandler
    def_irq_handler    Reserved42_IrqHandler
    def_irq_handler    Reserved43_IrqHandler
    def_irq_handler    Reserved44_IrqHandler
    def_irq_handler    Reserved45_IrqHandler
    def_irq_handler    Reserved46_IrqHandler
    def_irq_handler    Reserved47_IrqHandler
    def_irq_handler    Reserved48_IrqHandler
    def_irq_handler    Uart0_DriverIrqHandler
    def_irq_handler    Uart1_DriverIrqHandler
    def_irq_handler    Reserved51_IrqHandler
    def_irq_handler    Reserved52_IrqHandler
    def_irq_handler    Reserved53_IrqHandler
    def_irq_handler    Reserved54_IrqHandler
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
    def_irq_handler    Reserved85_IrqHandler
    def_irq_handler    Reserved86_IrqHandler
    def_irq_handler    Reserved87_IrqHandler
    def_irq_handler    Reserved88_IrqHandler
    def_irq_handler    Reserved89_IrqHandler
    def_irq_handler    Reserved90_IrqHandler
    def_irq_handler    Reserved91_IrqHandler
    def_irq_handler    Reserved92_IrqHandler
    def_irq_handler    Reserved93_IrqHandler
    def_irq_handler    Reserved94_IrqHandler
    def_irq_handler    Reserved95_IrqHandler
    def_irq_handler    Reserved96_IrqHandler
    def_irq_handler    Reserved97_IrqHandler
    def_irq_handler    Reserved98_IrqHandler
    def_irq_handler    Reserved99_IrqHandler
    def_irq_handler    Reserved100_IrqHandler
    def_irq_handler    Reserved101_IrqHandler
    def_irq_handler    Reserved102_IrqHandler
    def_irq_handler    Reserved103_IrqHandler
    def_irq_handler    Reserved104_IrqHandler
    def_irq_handler    Reserved105_IrqHandler
    def_irq_handler    Reserved106_IrqHandler
    def_irq_handler    Reserved107_IrqHandler
    def_irq_handler    Reserved108_IrqHandler
    def_irq_handler    Reserved109_IrqHandler
    def_irq_handler    Reserved110_IrqHandler
    def_irq_handler    Reserved111_IrqHandler
    def_irq_handler    Reserved112_IrqHandler
    def_irq_handler    Reserved113_IrqHandler
    def_irq_handler    Reserved114_IrqHandler
    def_irq_handler    Reserved115_IrqHandler
    def_irq_handler    Reserved116_IrqHandler
    def_irq_handler    Reserved117_IrqHandler
    def_irq_handler    Reserved118_IrqHandler
    def_irq_handler    Reserved119_IrqHandler
    def_irq_handler    Reserved120_IrqHandler
    def_irq_handler    Reserved121_IrqHandler
    def_irq_handler    Reserved122_IrqHandler
    def_irq_handler    Reserved123_IrqHandler
    def_irq_handler    Reserved124_IrqHandler
    def_irq_handler    Reserved125_IrqHandler
    def_irq_handler    Reserved126_IrqHandler
    def_irq_handler    Reserved127_IrqHandler
    def_irq_handler    Reserved128_IrqHandler
    def_irq_handler    Reserved129_IrqHandler
    def_irq_handler    Reserved130_IrqHandler
    def_irq_handler    Reserved131_IrqHandler
    def_irq_handler    Reserved132_IrqHandler
    def_irq_handler    Reserved133_IrqHandler
    def_irq_handler    Reserved134_IrqHandler
    def_irq_handler    Reserved135_IrqHandler
    def_irq_handler    Reserved136_IrqHandler
    def_irq_handler    Reserved137_IrqHandler
    def_irq_handler    Reserved138_IrqHandler
    def_irq_handler    Reserved139_IrqHandler
    def_irq_handler    Reserved140_IrqHandler
    def_irq_handler    Reserved141_IrqHandler
    def_irq_handler    Reserved142_IrqHandler
    def_irq_handler    Reserved143_IrqHandler
    def_irq_handler    Reserved144_IrqHandler
    def_irq_handler    Reserved145_IrqHandler
    def_irq_handler    Reserved146_IrqHandler
    def_irq_handler    Reserved147_IrqHandler
    def_irq_handler    Reserved148_IrqHandler
    def_irq_handler    Reserved149_IrqHandler
    def_irq_handler    Reserved150_IrqHandler
    def_irq_handler    Reserved151_IrqHandler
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
    def_irq_handler    Reserved166_IrqHandler
    def_irq_handler    Reserved167_IrqHandler
    def_irq_handler    Reserved168_IrqHandler
    def_irq_handler    Reserved169_IrqHandler
    def_irq_handler    Tdg0_Tco_DriverIrqHandler
    def_irq_handler    Tdg0_Err_DriverIrqHandler
    def_irq_handler    Reserved172_IrqHandler
    def_irq_handler    Reserved173_IrqHandler
    def_irq_handler    Reserved174_IrqHandler
    def_irq_handler    Reserved175_IrqHandler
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
    def_irq_handler    Reserved192_IrqHandler
    def_irq_handler    Reserved193_IrqHandler
    def_irq_handler    Reserved194_IrqHandler
    def_irq_handler    Reserved195_IrqHandler
    def_irq_handler    Reserved196_IrqHandler
    def_irq_handler    Reserved197_IrqHandler
    def_irq_handler    Reserved198_IrqHandler
    def_irq_handler    Reserved199_IrqHandler
    def_irq_handler    Adc0_DriverIrqHandler
    def_irq_handler    Reserved201_IrqHandler
    def_irq_handler    Reserved202_IrqHandler
    def_irq_handler    Scm_FpuErr_DriverIrqHandler
    def_irq_handler    Scm_CacheErr_DriverIrqHandler
    def_irq_handler    Hmac_DriverIrqHandler
    def_irq_handler    Reserved206_IrqHandler
    def_irq_handler    Reserved207_IrqHandler
    def_irq_handler    Reserved208_IrqHandler
    def_irq_handler    Reserved209_IrqHandler
    def_irq_handler    Reserved210_IrqHandler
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
    def_irq_handler    Reserved221_IrqHandler
    def_irq_handler    Reserved222_IrqHandler
    def_irq_handler    Reserved223_IrqHandler
    def_irq_handler    Reserved224_IrqHandler
    def_irq_handler    Reserved225_IrqHandler
    def_irq_handler    Reserved226_IrqHandler
    def_irq_handler    Reserved227_IrqHandler
    def_irq_handler    Reserved228_IrqHandler
    def_irq_handler    Reserved229_IrqHandler
    def_irq_handler    Reserved230_IrqHandler
    def_irq_handler    Reserved231_IrqHandler
    def_irq_handler    Reserved232_IrqHandler
    def_irq_handler    Reserved233_IrqHandler
    def_irq_handler    Reserved234_IrqHandler
    def_irq_handler    Reserved235_IrqHandler
    def_irq_handler    Reserved236_IrqHandler
    def_irq_handler    Reserved237_IrqHandler
    def_irq_handler    Reserved238_IrqHandler
    def_irq_handler    Reserved239_IrqHandler


    .end
