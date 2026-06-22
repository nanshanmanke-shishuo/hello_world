; ---------------------------------------------------------------------------
; @file      : Z20K146MB_startup.s
; @brief     : Z20K146MB startup and Vector Table Source File for ARM Compiler
;              - Platform: Z20K146MB
; @version:  : 1.0.0
; @author    : Zhixin Semiconductor
; @note      : None
; 
; @copyright : Copyright (C) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
; ---------------------------------------------------------------------------


                PRESERVE8
                THUMB


                AREA    |.text|, CODE, READONLY
                EXPORT  __vector_table
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size

                IMPORT  __main

                IMPORT  |Image$$ARM_LIB_STACK$$ZI$$Limit|


                IF :LNOT: :DEF:START_FROM_SRAM
                IMPORT  |Image$$RAM_START$$Base|
__RAM_START DCD |Image$$RAM_START$$Base|
__RAM_END   DCD |Image$$ARM_LIB_STACK$$ZI$$Limit|
                ENDIF


                AREA    |.intvec|, DATA, READONLY
__vector_table
        DCD   |Image$$ARM_LIB_STACK$$ZI$$Limit| ; Top of Stack
        DCD   Reset_Handler           ; POR Reset Entry
        DCD   NMI_Handler             ; Non Maskable handler
        DCD   HardFault_Handler       ; SV Hard Fault handler
        DCD   MemManageFault_Handler  ; MemManage Fault Handler
        DCD   BusFault_Handler        ; Bus Fault Handler
        DCD   UsageFault_Handler      ; Usage Fault Handler
        DCD   0
        DCD   0
        DCD   0
        DCD   0
        DCD   SVC_Handler              ; SV Call handler
        DCD   DebugMonitor_Handler     ; debug monitor Handler
        DCD   0
        DCD   PendSV_Handler           ; Pend SV handler
        DCD   SysTick_Handler          ; System Tick handler


        DCD   Dma_Ch0_IrqHandler             ; irq 0 : DMA CHANNEL 0 TRANSFER COMPLETE INTERRUPT
        DCD   Dma_Ch1_IrqHandler             ; irq 1 : DMA CHANNEL 1 TRANSFER COMPLETE INTERRUPT
        DCD   Dma_Ch2_IrqHandler             ; irq 2 : DMA CHANNEL 2 TRANSFER COMPLETE INTERRUPT
        DCD   Dma_Ch3_IrqHandler             ; irq 3 : DMA CHANNEL 3 TRANSFER COMPLETE INTERRUPT
        DCD   Reserved4_IrqHandler           ; irq 4 : RESERVED INTERRUPT
        DCD   Reserved5_IrqHandler           ; irq 5 : RESERVED INTERRUPT
        DCD   Reserved6_IrqHandler           ; irq 6 : RESERVED INTERRUPT
        DCD   Reserved7_IrqHandler           ; irq 7 : RESERVED INTERRUPT
        DCD   Reserved8_IrqHandler           ; irq 8 : RESERVED INTERRUPT
        DCD   Reserved9_IrqHandler           ; irq 9 : RESERVED INTERRUPT
        DCD   Reserved10_IrqHandler          ; irq 10 : RESERVED INTERRUPT
        DCD   Reserved11_IrqHandler          ; irq 11 : RESERVED INTERRUPT
        DCD   Reserved12_IrqHandler          ; irq 12 : RESERVED INTERRUPT
        DCD   Reserved13_IrqHandler          ; irq 13 : RESERVED INTERRUPT
        DCD   Reserved14_IrqHandler          ; irq 14 : RESERVED INTERRUPT
        DCD   Reserved15_IrqHandler          ; irq 15 : RESERVED INTERRUPT
        DCD   Dma_Err_IrqHandler             ; irq 16 : DMA CHANNEL ERROR INTERRUPT
        DCD   Dflash_CmdComplete_IrqHandler  ; irq 17 : DFLASH COMMAND COMPLETE INTERRUPT
        DCD   Dflash_Ecc_IrqHandler          ; irq 18 : DFLASH DOUBLE-BIT ECC INTERRUPT
        DCD   Pmu_IrqHandler                 ; irq 19 : PMU LVD/LVW INTERRUPT
        DCD   Wdog_IrqHandler                ; irq 20 : WATCHDOG INTERRUPT
        DCD   Reserved21_IrqHandler          ; irq 21 : RESERVED INTERRUPT
        DCD   Srmc_IrqHandler                ; irq 22 : SYSTEM RESET AND MODE CONTROL INTERRUPT
        DCD   I2c0_IrqHandler                ; irq 23 : I2C 0 INTERRUPT
        DCD   Reserved24_IrqHandler          ; irq 24 : RESERVED INTERRUPT
        DCD   Spi0_Txae_IrqHandler           ; irq 25 : SPI 0 TX FIFO ALMOST EMPTY INTERRUPT
        DCD   Spi0_Txo_IrqHandler            ; irq 26 : SPI 0 TX FIFO OVERFLOW INTERRUPT
        DCD   Spi0_Rxaf_IrqHandler           ; irq 27 : SPI 0 RX FIFO ALMOST FULL INTERRUPT
        DCD   Spi0_Rxu_IrqHandler            ; irq 28 : SPI 0 RX FIFO UNDERFLOW INTERRUPT
        DCD   Spi0_Eoj_IrqHandler            ; irq 29 : SPI 0 END OF JOB INTERRUPT
        DCD   Spi0_Err_IrqHandler            ; irq 30 : SPI 0 ERROR INTERRUPT
        DCD   Spi1_Txae_IrqHandler           ; irq 31 : SPI 1 TX FIFO ALMOST EMPTY INTERRUPT
        DCD   Spi1_Txo_IrqHandler            ; irq 32 : SPI 1 TX FIFO OVERFLOW INTERRUPT
        DCD   Spi1_Rxaf_IrqHandler           ; irq 33 : SPI 1 RX FIFO ALMOST FULL INTERRUPT
        DCD   Spi1_Rxu_IrqHandler            ; irq 34 : SPI 1 RX FIFO UNDERFLOW INTERRUPT
        DCD   Spi1_Eoj_IrqHandler            ; irq 35 : SPI 1 END OF JOB INTERRUPT
        DCD   Spi1_Err_IrqHandler            ; irq 36 : SPI 1 ERROR INTERRUPT
        DCD   Reserved37_IrqHandler          ; irq 37 : RESERVED INTERRUPT
        DCD   Reserved38_IrqHandler          ; irq 38 : RESERVED INTERRUPT
        DCD   Reserved39_IrqHandler          ; irq 39 : RESERVED INTERRUPT
        DCD   Reserved40_IrqHandler          ; irq 40 : RESERVED INTERRUPT
        DCD   Reserved41_IrqHandler          ; irq 41 : RESERVED INTERRUPT
        DCD   Reserved42_IrqHandler          ; irq 42 : RESERVED INTERRUPT
        DCD   Reserved43_IrqHandler          ; irq 43 : RESERVED INTERRUPT
        DCD   Reserved44_IrqHandler          ; irq 44 : RESERVED INTERRUPT
        DCD   Reserved45_IrqHandler          ; irq 45 : RESERVED INTERRUPT
        DCD   Reserved46_IrqHandler          ; irq 46 : RESERVED INTERRUPT
        DCD   Reserved47_IrqHandler          ; irq 47 : RESERVED INTERRUPT
        DCD   Reserved48_IrqHandler          ; irq 48 : RESERVED INTERRUPT
        DCD   Uart0_IrqHandler               ; irq 49 : UART 0 INTERRUPT
        DCD   Uart1_IrqHandler               ; irq 50 : UART 1 INTERRUPT
        DCD   Reserved51_IrqHandler          ; irq 51 : RESERVED INTERRUPT
        DCD   Reserved52_IrqHandler          ; irq 52 : RESERVED INTERRUPT
        DCD   Reserved53_IrqHandler          ; irq 53 : RESERVED INTERRUPT
        DCD   Reserved54_IrqHandler          ; irq 54 : RESERVED INTERRUPT
        DCD   Pflash_CmdComplete_IrqHandler  ; irq 55 : PFLASH COMMAND COMPLETE INTERRUPT
        DCD   Pflash_Ecc_IrqHandler          ; irq 56 : PFLASH DOUBLE-BIT ECC INTERRUPT
        DCD   Can0_Erf_IrqHandler            ; irq 57 : CAN 0 ENHANCED RX FIFO INTERRUPT
        DCD   Can0_BusOff_IrqHandler         ; irq 58 : CAN 0 BUS OFF INTERRUPT
        DCD   Can0_Err_IrqHandler            ; irq 59 : CAN 0 ERROR INTERRUPT
        DCD   Can0_PnWake_IrqHandler         ; irq 60 : CAN 0 WAKEUP INTERRUPT
        DCD   Can0_Mb0_IrqHandler            ; irq 61 : CAN 0 MESSAGE BUFFER 0 INTERRUPT
        DCD   Can0_Mb1_IrqHandler            ; irq 62 : CAN 0 MESSAGE BUFFER 1 INTERRUPT
        DCD   Can0_Mb2To3_IrqHandler         ; irq 63 : CAN 0 MESSAGE BUFFER 2-3 INTERRUPT
        DCD   Can0_Mb4To7_IrqHandler         ; irq 64 : CAN 0 MESSAGE BUFFER 4-7 INTERRUPT
        DCD   Can0_Mb8To15_IrqHandler        ; irq 65 : CAN 0 MESSAGE BUFFER 8-15 INTERRUPT
        DCD   Can0_Mb16To31_IrqHandler       ; irq 66 : CAN 0 MESSAGE BUFFER 16-31 INTERRUPT
        DCD   Can0_Mb32To47_IrqHandler       ; irq 67 : CAN 0 MESSAGE BUFFER 32-47 INTERRUPT
        DCD   Can0_Mb48To63_IrqHandler       ; irq 68 : CAN 0 MESSAGE BUFFER 48-63 INTERRUPT
        DCD   Can0_Mb64To95_IrqHandler       ; irq 69 : CAN 0 MESSAGE BUFFER 64-95 INTERRUPT
        DCD   Can0_Mb96To127_IrqHandler      ; irq 70 : CAN 0 MESSAGE BUFFER 96-127 INTERRUPT
        DCD   Can1_Erf_IrqHandler            ; irq 71 : CAN 1 ENHANCED RX FIFO INTERRUPT
        DCD   Can1_BusOff_IrqHandler         ; irq 72 : CAN 1 BUS OFF INTERRUPT
        DCD   Can1_Err_IrqHandler            ; irq 73 : CAN 1 ERROR INTERRUPT
        DCD   Can1_PnWake_IrqHandler         ; irq 74 : CAN 1 WAKEUP INTERRUPT
        DCD   Can1_Mb0_IrqHandler            ; irq 75 : CAN 1 MESSAGE BUFFER 0 INTERRUPT
        DCD   Can1_Mb1_IrqHandler            ; irq 76 : CAN 1 MESSAGE BUFFER 1 INTERRUPT
        DCD   Can1_Mb2To3_IrqHandler         ; irq 77 : CAN 1 MESSAGE BUFFER 2-3 INTERRUPT
        DCD   Can1_Mb4To7_IrqHandler         ; irq 78 : CAN 1 MESSAGE BUFFER 4-7 INTERRUPT
        DCD   Can1_Mb8To15_IrqHandler        ; irq 79 : CAN 1 MESSAGE BUFFER 8-15 INTERRUPT
        DCD   Can1_Mb16To31_IrqHandler       ; irq 80 : CAN 1 MESSAGE BUFFER 16-31 INTERRUPT
        DCD   Can1_Mb32To47_IrqHandler       ; irq 81 : CAN 1 MESSAGE BUFFER 32-47 INTERRUPT
        DCD   Can1_Mb48To63_IrqHandler       ; irq 82 : CAN 1 MESSAGE BUFFER 48-63 INTERRUPT
        DCD   Can1_Mb64To95_IrqHandler       ; irq 83 : CAN 1 MESSAGE BUFFER 64-95 INTERRUPT
        DCD   Can1_Mb96To127_IrqHandler      ; irq 84 : CAN 1 MESSAGE BUFFER 96-127 INTERRUPT
        DCD   Reserved85_IrqHandler          ; irq 85 : RESERVED INTERRUPT
        DCD   Reserved86_IrqHandler          ; irq 86 : RESERVED INTERRUPT
        DCD   Reserved87_IrqHandler          ; irq 87 : RESERVED INTERRUPT
        DCD   Reserved88_IrqHandler          ; irq 88 : RESERVED INTERRUPT
        DCD   Reserved89_IrqHandler          ; irq 89 : RESERVED INTERRUPT
        DCD   Reserved90_IrqHandler          ; irq 90 : RESERVED INTERRUPT
        DCD   Reserved91_IrqHandler          ; irq 91 : RESERVED INTERRUPT
        DCD   Reserved92_IrqHandler          ; irq 92 : RESERVED INTERRUPT
        DCD   Reserved93_IrqHandler          ; irq 93 : RESERVED INTERRUPT
        DCD   Reserved94_IrqHandler          ; irq 94 : RESERVED INTERRUPT
        DCD   Reserved95_IrqHandler          ; irq 95 : RESERVED INTERRUPT
        DCD   Reserved96_IrqHandler          ; irq 96 : RESERVED INTERRUPT
        DCD   Reserved97_IrqHandler          ; irq 97 : RESERVED INTERRUPT
        DCD   Reserved98_IrqHandler          ; irq 98 : RESERVED INTERRUPT
        DCD   Reserved99_IrqHandler          ; irq 99 : RESERVED INTERRUPT
        DCD   Reserved100_IrqHandler         ; irq 100 : RESERVED INTERRUPT
        DCD   Reserved101_IrqHandler         ; irq 101 : RESERVED INTERRUPT
        DCD   Reserved102_IrqHandler         ; irq 102 : RESERVED INTERRUPT
        DCD   Reserved103_IrqHandler         ; irq 103 : RESERVED INTERRUPT
        DCD   Reserved104_IrqHandler         ; irq 104 : RESERVED INTERRUPT
        DCD   Reserved105_IrqHandler         ; irq 105 : RESERVED INTERRUPT
        DCD   Reserved106_IrqHandler         ; irq 106 : RESERVED INTERRUPT
        DCD   Reserved107_IrqHandler         ; irq 107 : RESERVED INTERRUPT
        DCD   Reserved108_IrqHandler         ; irq 108 : RESERVED INTERRUPT
        DCD   Reserved109_IrqHandler         ; irq 109 : RESERVED INTERRUPT
        DCD   Reserved110_IrqHandler         ; irq 110 : RESERVED INTERRUPT
        DCD   Reserved111_IrqHandler         ; irq 111 : RESERVED INTERRUPT
        DCD   Reserved112_IrqHandler         ; irq 112 : RESERVED INTERRUPT
        DCD   Reserved113_IrqHandler         ; irq 113 : RESERVED INTERRUPT
        DCD   Reserved114_IrqHandler         ; irq 114 : RESERVED INTERRUPT
        DCD   Reserved115_IrqHandler         ; irq 115 : RESERVED INTERRUPT
        DCD   Reserved116_IrqHandler         ; irq 116 : RESERVED INTERRUPT
        DCD   Reserved117_IrqHandler         ; irq 117 : RESERVED INTERRUPT
        DCD   Reserved118_IrqHandler         ; irq 118 : RESERVED INTERRUPT
        DCD   Reserved119_IrqHandler         ; irq 119 : RESERVED INTERRUPT
        DCD   Reserved120_IrqHandler         ; irq 120 : RESERVED INTERRUPT
        DCD   Reserved121_IrqHandler         ; irq 121 : RESERVED INTERRUPT
        DCD   Reserved122_IrqHandler         ; irq 122 : RESERVED INTERRUPT
        DCD   Reserved123_IrqHandler         ; irq 123 : RESERVED INTERRUPT
        DCD   Reserved124_IrqHandler         ; irq 124 : RESERVED INTERRUPT
        DCD   Reserved125_IrqHandler         ; irq 125 : RESERVED INTERRUPT
        DCD   Reserved126_IrqHandler         ; irq 126 : RESERVED INTERRUPT
        DCD   Reserved127_IrqHandler         ; irq 127 : RESERVED INTERRUPT
        DCD   Reserved128_IrqHandler         ; irq 128 : RESERVED INTERRUPT
        DCD   Reserved129_IrqHandler         ; irq 129 : RESERVED INTERRUPT
        DCD   Reserved130_IrqHandler         ; irq 130 : RESERVED INTERRUPT
        DCD   Reserved131_IrqHandler         ; irq 131 : RESERVED INTERRUPT
        DCD   Reserved132_IrqHandler         ; irq 132 : RESERVED INTERRUPT
        DCD   Reserved133_IrqHandler         ; irq 133 : RESERVED INTERRUPT
        DCD   Reserved134_IrqHandler         ; irq 134 : RESERVED INTERRUPT
        DCD   Reserved135_IrqHandler         ; irq 135 : RESERVED INTERRUPT
        DCD   Reserved136_IrqHandler         ; irq 136 : RESERVED INTERRUPT
        DCD   Reserved137_IrqHandler         ; irq 137 : RESERVED INTERRUPT
        DCD   Reserved138_IrqHandler         ; irq 138 : RESERVED INTERRUPT
        DCD   Reserved139_IrqHandler         ; irq 139 : RESERVED INTERRUPT
        DCD   Reserved140_IrqHandler         ; irq 140 : RESERVED INTERRUPT
        DCD   Reserved141_IrqHandler         ; irq 141 : RESERVED INTERRUPT
        DCD   Reserved142_IrqHandler         ; irq 142 : RESERVED INTERRUPT
        DCD   Reserved143_IrqHandler         ; irq 143 : RESERVED INTERRUPT
        DCD   Reserved144_IrqHandler         ; irq 144 : RESERVED INTERRUPT
        DCD   Reserved145_IrqHandler         ; irq 145 : RESERVED INTERRUPT
        DCD   Reserved146_IrqHandler         ; irq 146 : RESERVED INTERRUPT
        DCD   Reserved147_IrqHandler         ; irq 147 : RESERVED INTERRUPT
        DCD   Reserved148_IrqHandler         ; irq 148 : RESERVED INTERRUPT
        DCD   Reserved149_IrqHandler         ; irq 149 : RESERVED INTERRUPT
        DCD   Reserved150_IrqHandler         ; irq 150 : RESERVED INTERRUPT
        DCD   Reserved151_IrqHandler         ; irq 151 : RESERVED INTERRUPT
        DCD   Kmu_IrqHandler                 ; irq 152 : KMU INTERRUPT
        DCD   Kmu_Ecc_IrqHandler             ; irq 153 : KMU ECC INTERRUPT
        DCD   Tim0_Ch_IrqHandler             ; irq 154 : TIM0 CHANNEL INTERRUPT
        DCD   Tim0_Fault_IrqHandler          ; irq 155 : TIM0 FAULT INTERRUPT
        DCD   Tim0_Overflow_IrqHandler       ; irq 156 : TIM0 OVERFLOW INTERRUPT
        DCD   Tim0_Rlfl_IrqHandler           ; irq 157 : TIM0 RELOAD INTERRUPT
        DCD   Tim1_Ch_IrqHandler             ; irq 158 : TIM1 CHANNEL INTERRUPT
        DCD   Tim1_Fault_IrqHandler          ; irq 159 : TIM1 FAULT INTERRUPT
        DCD   Tim1_Overflow_IrqHandler       ; irq 160 : TIM1 OVERFLOW INTERRUPT
        DCD   Tim1_Rlfl_IrqHandler           ; irq 161 : TIM1 RELOAD INTERRUPT
        DCD   Tim2_Ch_IrqHandler             ; irq 162 : TIM2 CHANNEL INTERRUPT
        DCD   Tim2_Fault_IrqHandler          ; irq 163 : TIM2 FAULT INTERRUPT
        DCD   Tim2_Overflow_IrqHandler       ; irq 164 : TIM2 OVERFLOW INTERRUPT
        DCD   Tim2_Rlfl_IrqHandler           ; irq 165 : TIM2 RELOAD INTERRUPT
        DCD   Reserved166_IrqHandler         ; irq 166 : RESERVED INTERRUPT
        DCD   Reserved167_IrqHandler         ; irq 167 : RESERVED INTERRUPT
        DCD   Reserved168_IrqHandler         ; irq 168 : RESERVED INTERRUPT
        DCD   Reserved169_IrqHandler         ; irq 169 : RESERVED INTERRUPT
        DCD   Tdg0_Tco_IrqHandler            ; irq 170 : TDG0 CHANNEL INTERRUPT
        DCD   Tdg0_Err_IrqHandler            ; irq 171 : TDG0 ERROR INTERRUPT
        DCD   Reserved172_IrqHandler         ; irq 172 : RESERVED INTERRUPT
        DCD   Reserved173_IrqHandler         ; irq 173 : RESERVED INTERRUPT
        DCD   Reserved174_IrqHandler         ; irq 174 : RESERVED INTERRUPT
        DCD   Reserved175_IrqHandler         ; irq 175 : RESERVED INTERRUPT
        DCD   PortA_IrqHandler               ; irq 176 : PORT A INTERRUPT
        DCD   PortB_IrqHandler               ; irq 177 : PORT B INTERRUPT
        DCD   PortC_IrqHandler               ; irq 178 : PORT C INTERRUPT
        DCD   PortD_IrqHandler               ; irq 179 : PORT D INTERRUPT
        DCD   PortE_IrqHandler               ; irq 180 : PORT E INTERRUPT
        DCD   Stim_Ch0_IrqHandler            ; irq 181 : STIM CHANNEL 0 INTERRUPT
        DCD   Rtc_Alarm_IrqHandler           ; irq 182 : RTC ALARM INTERRUPT
        DCD   Rtc_Second_IrqHandler          ; irq 183 : RTC SECOND INTERRUPT
        DCD   Aes_IrqHandler                 ; irq 184 : AES INTERRUPT
        DCD   Trng_IrqHandler                ; irq 185 : TRNG INTERRUPT
        DCD   Cmu0_IrqHandler                ; irq 186 : CMU0 INTERRUPT
        DCD   Cmu1_IrqHandler                ; irq 187 : CMU1 INTERRUPT
        DCD   Cmu2_IrqHandler                ; irq 188 : CMU2 INTERRUPT
        DCD   Seru_ParityErr_IrqHandler      ; irq 189 : SERU PARITY ERROR INTERRUPT
        DCD   Seru_ChErr_IrqHandler          ; irq 190 : SERU CHANNEL ERROR INTERRUPT
        DCD   Scc_IrqHandler                 ; irq 191 : SCC INTERRUPT
        DCD   Reserved192_IrqHandler         ; irq 192 : RESERVED INTERRUPT
        DCD   Reserved193_IrqHandler         ; irq 193 : RESERVED INTERRUPT
        DCD   Reserved194_IrqHandler         ; irq 194 : RESERVED INTERRUPT
        DCD   Reserved195_IrqHandler         ; irq 195 : RESERVED INTERRUPT
        DCD   Reserved196_IrqHandler         ; irq 196 : RESERVED INTERRUPT
        DCD   Reserved197_IrqHandler         ; irq 197 : RESERVED INTERRUPT
        DCD   Reserved198_IrqHandler         ; irq 198 : RESERVED INTERRUPT
        DCD   Reserved199_IrqHandler         ; irq 199 : RESERVED INTERRUPT
        DCD   Adc0_IrqHandler                ; irq 200 : ADC0 INTERRUPT
        DCD   Reserved201_IrqHandler         ; irq 201 : RESERVED INTERRUPT
        DCD   Reserved202_IrqHandler         ; irq 202 : RESERVED INTERRUPT
        DCD   Scm_FpuErr_IrqHandler          ; irq 203 : FPU ERROR INTERRUPT
        DCD   Scm_CacheErr_IrqHandler        ; irq 204 : CACHE ERROR INTERRUPT
        DCD   Hmac_IrqHandler                ; irq 205 : HMAC INTERRUPT
        DCD   Reserved206_IrqHandler         ; irq 206 : RESERVED INTERRUPT
        DCD   Reserved207_IrqHandler         ; irq 207 : RESERVED INTERRUPT
        DCD   Reserved208_IrqHandler         ; irq 208 : RESERVED INTERRUPT
        DCD   Reserved209_IrqHandler         ; irq 209 : RESERVED INTERRUPT
        DCD   Reserved210_IrqHandler         ; irq 210 : RESERVED INTERRUPT
        DCD   Ctim_Overflow_IrqHandler       ; irq 211 : CTIM TIMER OVERFLOW INTERRUPT
        DCD   Ctim_Recf_IrqHandler           ; irq 212 : CTIM RISING EDGE CAPTURE INTERRUPT
        DCD   Ctim_Fecf_IrqHandler           ; irq 213 : CTIM FALLING EDGE CAPTURE INTERRUPT
        DCD   Reserved214_IrqHandler         ; irq 214 : RESERVED INTERRUPT
        DCD   Pkc_IrqHandler                 ; irq 215 : PKC INTERRUPT
        DCD   Pkc_Ecc_IrqHandler             ; irq 216 : PKC ECC INTERRUPT
        DCD   Stim_Ch1_IrqHandler            ; irq 217 : STIM CHANNEL 1 INTERRUPT
        DCD   Stim_Ch2_IrqHandler            ; irq 218 : STIM CHANNEL 2 INTERRUPT
        DCD   Stim_Ch3_IrqHandler            ; irq 219 : STIM CHANNEL 3 INTERRUPT
        DCD   Cmu3_IrqHandler                ; irq 220 : CMU3 INTERRUPT
        DCD   Reserved221_IrqHandler         ; irq 221 : RESERVED INTERRUPT
        DCD   Reserved222_IrqHandler         ; irq 222 : RESERVED INTERRUPT
        DCD   Reserved223_IrqHandler         ; irq 223 : RESERVED INTERRUPT
        DCD   Reserved224_IrqHandler         ; irq 224 : RESERVED INTERRUPT
        DCD   Reserved225_IrqHandler         ; irq 225 : RESERVED INTERRUPT
        DCD   Reserved226_IrqHandler         ; irq 226 : RESERVED INTERRUPT
        DCD   Reserved227_IrqHandler         ; irq 227 : RESERVED INTERRUPT
        DCD   Reserved228_IrqHandler         ; irq 228 : RESERVED INTERRUPT
        DCD   Reserved229_IrqHandler         ; irq 229 : RESERVED INTERRUPT
        DCD   Reserved230_IrqHandler         ; irq 230 : RESERVED INTERRUPT
        DCD   Reserved231_IrqHandler         ; irq 231 : RESERVED INTERRUPT
        DCD   Reserved232_IrqHandler         ; irq 232 : RESERVED INTERRUPT
        DCD   Reserved233_IrqHandler         ; irq 233 : RESERVED INTERRUPT
        DCD   Reserved234_IrqHandler         ; irq 234 : RESERVED INTERRUPT
        DCD   Reserved235_IrqHandler         ; irq 235 : RESERVED INTERRUPT
        DCD   Reserved236_IrqHandler         ; irq 236 : RESERVED INTERRUPT
        DCD   Reserved237_IrqHandler         ; irq 237 : RESERVED INTERRUPT
        DCD   Reserved238_IrqHandler         ; irq 238 : RESERVED INTERRUPT
        DCD   Reserved239_IrqHandler         ; irq 239 : RESERVED INTERRUPT

__Vectors_End

__Vectors_Size  EQU   __Vectors_End - __vector_table


                AREA    |.text|, CODE, READONLY

Reset_Handler   PROC
                ALIGN   4
                EXPORT  Reset_Handler             [WEAK]

                CPSID   I               ; Mask interrupts

                ; Init the registers
                LDR     R0,=0
                LDR     R1,=0
                LDR     R2,=0
                LDR     R3,=0
                LDR     R4,=0
                LDR     R5,=0
                LDR     R6,=0
                LDR     R7,=0
                MOV     R8,R7
                MOV     R9,R7
                MOV     R10,R7
                MOV     R11,R7
                MOV     R12,R7

                LDR     R0, =0xE000ED08
                LDR     R1, =__vector_table
                STR     R1, [R0]
                LDR     R2, [R1]
                MSR     MSP, R2

                ; Enable FPU
                LDR     R0, =0xE000ED88
                LDR     R1, [R0]
                ORR     R1, R1, #(0xF << 20)
                STR     R1, [R0]
                DSB
                ISB
		
		; unlock PMU
                LDR     R0, =0x4007D000
                LDR     R1, =0x94730000
                STR     R1, [R0]

                ; enable PMU LVD in active/low power mode
                LDR     R0, =0x4007D010
                LDR     R1, =0x00000003
                LDR     R2, [R0]
                LDR     R3, =0x001201C0
                BIC     R2, R2, R3
                ORR     R1, R1, R2
                STR     R1, [R0]

                ; lock pmu
                LDR     R0, =0x4007D000
                LDR     R1, =0x80000000
                STR     R1, [R0]

                IF :DEF:START_FROM_SRAM
                B ENTER_MAIN
                ALIGN   4
                LTORG
                ENDIF

                IF :LNOT: :DEF:START_FROM_SRAM
                ; Enable RAM Init
                LDR     R1, = 0x40048028
                LDR     R2, [R1]
                LDR     R3, =0x8
                ORRS    R2, R2, R3
                STR     R2, [R1]

                ; Unlock SCM_RAM_INIT
                LDR     R1, =0x4004802C
                LDR     R2, =0x5B000000
                STR     R2, [R1]

                ; Trigger SRAML/SRAMU init
                LDR     R2, [R1]
                LDR     R3, =0x3
                ORRS    R2, R2, R3
                STR     R2, [R1]

                ;After trigger SRAM initialization,it shall wait for SRAM_INIT_DONE for 
                ;7 bus clk at least
                LDR     R2, [R1]
                LDR     R2, [R1]
                LDR     R2, [R1]
                LDR     R2, [R1]
                ISB
                B SRAM_TRIGGER_DONE
                ALIGN   4
                LTORG

SRAM_TRIGGER_DONE
                ; Wait SRAML/SRAMU  Trigger done
                LDR     R2, [R1]
                LDR     R3, =0x30000
                ANDS    R2, R3
                CMP     R2, R3
                BNE     SRAM_TRIGGER_DONE

                ; Clear SRAML/SRAMU Trigger
                LDR     R2, [R1]
                LDR     R3, =0x3
                BICS    R2, R2, R3
                STR     R2, [R1]

                ; Lock SCM_RAM_INIT
                LDR     R1, =0x4004802C
                LDR     R2, =0x3C000000
                STR     R2, [R1]

                ; Disable RAM Init
                LDR     R1, =0x40048028
                LDR     R2, [R1]
                LDR     R3, =0x8
                BICS    R2, R2, R3
                STR     R2, [R1]

                ENDIF

ENTER_MAIN
                CPSIE   i               ; Unmask interrupts
                LDR     R0, =__main
                BLX     R0
                ENDP

NMI_Handler\
                PROC
                EXPORT  NMI_Handler   [WEAK]
                B       .
                ENDP
HardFault_Handler\
                PROC
                EXPORT  HardFault_Handler   [WEAK]
                B       .
                ENDP
MemManageFault_Handler\
                PROC
                EXPORT  MemManageFault_Handler   [WEAK]
                B       .
                ENDP
BusFault_Handler\
                PROC
                EXPORT  BusFault_Handler   [WEAK]
                B       .
                ENDP
UsageFault_Handler\
                PROC
                EXPORT  UsageFault_Handler   [WEAK]
                B       .
                ENDP
SVC_Handler\
                PROC
                EXPORT  SVC_Handler   [WEAK]
                B       .
                ENDP
DebugMonitor_Handler\
                PROC
                EXPORT  DebugMonitor_Handler   [WEAK]
                B       .
                ENDP
PendSV_Handler\
                PROC
                EXPORT  PendSV_Handler   [WEAK]
                B       .
                ENDP
SysTick_Handler\
                PROC
                EXPORT  SysTick_Handler   [WEAK]
                B       .
                ENDP

Dma_Ch0_IrqHandler\
                PROC
                EXPORT  Dma_Ch0_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch0_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch1_IrqHandler\
                PROC
                EXPORT  Dma_Ch1_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch1_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch2_IrqHandler\
                PROC
                EXPORT  Dma_Ch2_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch2_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch3_IrqHandler\
                PROC
                EXPORT  Dma_Ch3_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch3_DriverIrqHandler
                BX      R0
                ENDP

Dma_Err_IrqHandler\
                PROC
                EXPORT  Dma_Err_IrqHandler         [WEAK]
                LDR     R0, =Dma_Err_DriverIrqHandler
                BX      R0
                ENDP

Dflash_CmdComplete_IrqHandler\
                PROC
                EXPORT  Dflash_CmdComplete_IrqHandler         [WEAK]
                LDR     R0, =Dflash_CmdComplete_DriverIrqHandler
                BX      R0
                ENDP

Dflash_Ecc_IrqHandler\
                PROC
                EXPORT  Dflash_Ecc_IrqHandler         [WEAK]
                LDR     R0, =Dflash_Ecc_DriverIrqHandler
                BX      R0
                ENDP

Pmu_IrqHandler\
                PROC
                EXPORT  Pmu_IrqHandler         [WEAK]
                LDR     R0, =Pmu_DriverIrqHandler
                BX      R0
                ENDP

Wdog_IrqHandler\
                PROC
                EXPORT  Wdog_IrqHandler         [WEAK]
                LDR     R0, =Wdog_DriverIrqHandler
                BX      R0
                ENDP

Srmc_IrqHandler\
                PROC
                EXPORT  Srmc_IrqHandler         [WEAK]
                LDR     R0, =Srmc_DriverIrqHandler
                BX      R0
                ENDP

I2c0_IrqHandler\
                PROC
                EXPORT  I2c0_IrqHandler         [WEAK]
                LDR     R0, =I2c0_DriverIrqHandler
                BX      R0
                ENDP

Spi0_Txae_IrqHandler\
                PROC
                EXPORT  Spi0_Txae_IrqHandler         [WEAK]
                LDR     R0, =Spi0_Txae_DriverIrqHandler
                BX      R0
                ENDP

Spi0_Txo_IrqHandler\
                PROC
                EXPORT  Spi0_Txo_IrqHandler         [WEAK]
                LDR     R0, =Spi0_Txo_DriverIrqHandler
                BX      R0
                ENDP

Spi0_Rxaf_IrqHandler\
                PROC
                EXPORT  Spi0_Rxaf_IrqHandler         [WEAK]
                LDR     R0, =Spi0_Rxaf_DriverIrqHandler
                BX      R0
                ENDP

Spi0_Rxu_IrqHandler\
                PROC
                EXPORT  Spi0_Rxu_IrqHandler         [WEAK]
                LDR     R0, =Spi0_Rxu_DriverIrqHandler
                BX      R0
                ENDP

Spi0_Eoj_IrqHandler\
                PROC
                EXPORT  Spi0_Eoj_IrqHandler         [WEAK]
                LDR     R0, =Spi0_Eoj_DriverIrqHandler
                BX      R0
                ENDP

Spi0_Err_IrqHandler\
                PROC
                EXPORT  Spi0_Err_IrqHandler         [WEAK]
                LDR     R0, =Spi0_Err_DriverIrqHandler
                BX      R0
                ENDP

Spi1_Txae_IrqHandler\
                PROC
                EXPORT  Spi1_Txae_IrqHandler         [WEAK]
                LDR     R0, =Spi1_Txae_DriverIrqHandler
                BX      R0
                ENDP

Spi1_Txo_IrqHandler\
                PROC
                EXPORT  Spi1_Txo_IrqHandler         [WEAK]
                LDR     R0, =Spi1_Txo_DriverIrqHandler
                BX      R0
                ENDP

Spi1_Rxaf_IrqHandler\
                PROC
                EXPORT  Spi1_Rxaf_IrqHandler         [WEAK]
                LDR     R0, =Spi1_Rxaf_DriverIrqHandler
                BX      R0
                ENDP

Spi1_Rxu_IrqHandler\
                PROC
                EXPORT  Spi1_Rxu_IrqHandler         [WEAK]
                LDR     R0, =Spi1_Rxu_DriverIrqHandler
                BX      R0
                ENDP

Spi1_Eoj_IrqHandler\
                PROC
                EXPORT  Spi1_Eoj_IrqHandler         [WEAK]
                LDR     R0, =Spi1_Eoj_DriverIrqHandler
                BX      R0
                ENDP

Spi1_Err_IrqHandler\
                PROC
                EXPORT  Spi1_Err_IrqHandler         [WEAK]
                LDR     R0, =Spi1_Err_DriverIrqHandler
                BX      R0
                ENDP

Uart0_IrqHandler\
                PROC
                EXPORT  Uart0_IrqHandler         [WEAK]
                LDR     R0, =Uart0_DriverIrqHandler
                BX      R0
                ENDP

Uart1_IrqHandler\
                PROC
                EXPORT  Uart1_IrqHandler         [WEAK]
                LDR     R0, =Uart1_DriverIrqHandler
                BX      R0
                ENDP

Pflash_CmdComplete_IrqHandler\
                PROC
                EXPORT  Pflash_CmdComplete_IrqHandler         [WEAK]
                LDR     R0, =Pflash_CmdComplete_DriverIrqHandler
                BX      R0
                ENDP

Pflash_Ecc_IrqHandler\
                PROC
                EXPORT  Pflash_Ecc_IrqHandler         [WEAK]
                LDR     R0, =Pflash_Ecc_DriverIrqHandler
                BX      R0
                ENDP

Can0_Erf_IrqHandler\
                PROC
                EXPORT  Can0_Erf_IrqHandler         [WEAK]
                LDR     R0, =Can0_Erf_DriverIrqHandler
                BX      R0
                ENDP

Can0_BusOff_IrqHandler\
                PROC
                EXPORT  Can0_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can0_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can0_Err_IrqHandler\
                PROC
                EXPORT  Can0_Err_IrqHandler         [WEAK]
                LDR     R0, =Can0_Err_DriverIrqHandler
                BX      R0
                ENDP

Can0_PnWake_IrqHandler\
                PROC
                EXPORT  Can0_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can0_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb0_IrqHandler\
                PROC
                EXPORT  Can0_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb1_IrqHandler\
                PROC
                EXPORT  Can0_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can0_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can0_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can0_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can0_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can0_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can0_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb64To95_IrqHandler\
                PROC
                EXPORT  Can0_Mb64To95_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb64To95_DriverIrqHandler
                BX      R0
                ENDP

Can0_Mb96To127_IrqHandler\
                PROC
                EXPORT  Can0_Mb96To127_IrqHandler         [WEAK]
                LDR     R0, =Can0_Mb96To127_DriverIrqHandler
                BX      R0
                ENDP

Can1_Erf_IrqHandler\
                PROC
                EXPORT  Can1_Erf_IrqHandler         [WEAK]
                LDR     R0, =Can1_Erf_DriverIrqHandler
                BX      R0
                ENDP

Can1_BusOff_IrqHandler\
                PROC
                EXPORT  Can1_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can1_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can1_Err_IrqHandler\
                PROC
                EXPORT  Can1_Err_IrqHandler         [WEAK]
                LDR     R0, =Can1_Err_DriverIrqHandler
                BX      R0
                ENDP

Can1_PnWake_IrqHandler\
                PROC
                EXPORT  Can1_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can1_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb0_IrqHandler\
                PROC
                EXPORT  Can1_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb1_IrqHandler\
                PROC
                EXPORT  Can1_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can1_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can1_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can1_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can1_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can1_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can1_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb64To95_IrqHandler\
                PROC
                EXPORT  Can1_Mb64To95_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb64To95_DriverIrqHandler
                BX      R0
                ENDP

Can1_Mb96To127_IrqHandler\
                PROC
                EXPORT  Can1_Mb96To127_IrqHandler         [WEAK]
                LDR     R0, =Can1_Mb96To127_DriverIrqHandler
                BX      R0
                ENDP

Kmu_IrqHandler\
                PROC
                EXPORT  Kmu_IrqHandler         [WEAK]
                LDR     R0, =Kmu_DriverIrqHandler
                BX      R0
                ENDP

Kmu_Ecc_IrqHandler\
                PROC
                EXPORT  Kmu_Ecc_IrqHandler         [WEAK]
                LDR     R0, =Kmu_Ecc_DriverIrqHandler
                BX      R0
                ENDP

Tim0_Ch_IrqHandler\
                PROC
                EXPORT  Tim0_Ch_IrqHandler         [WEAK]
                LDR     R0, =Tim0_Ch_DriverIrqHandler
                BX      R0
                ENDP

Tim0_Fault_IrqHandler\
                PROC
                EXPORT  Tim0_Fault_IrqHandler         [WEAK]
                LDR     R0, =Tim0_Fault_DriverIrqHandler
                BX      R0
                ENDP

Tim0_Overflow_IrqHandler\
                PROC
                EXPORT  Tim0_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Tim0_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Tim0_Rlfl_IrqHandler\
                PROC
                EXPORT  Tim0_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Tim0_Rlfl_DriverIrqHandler
                BX      R0
                ENDP

Tim1_Ch_IrqHandler\
                PROC
                EXPORT  Tim1_Ch_IrqHandler         [WEAK]
                LDR     R0, =Tim1_Ch_DriverIrqHandler
                BX      R0
                ENDP

Tim1_Fault_IrqHandler\
                PROC
                EXPORT  Tim1_Fault_IrqHandler         [WEAK]
                LDR     R0, =Tim1_Fault_DriverIrqHandler
                BX      R0
                ENDP

Tim1_Overflow_IrqHandler\
                PROC
                EXPORT  Tim1_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Tim1_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Tim1_Rlfl_IrqHandler\
                PROC
                EXPORT  Tim1_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Tim1_Rlfl_DriverIrqHandler
                BX      R0
                ENDP

Tim2_Ch_IrqHandler\
                PROC
                EXPORT  Tim2_Ch_IrqHandler         [WEAK]
                LDR     R0, =Tim2_Ch_DriverIrqHandler
                BX      R0
                ENDP

Tim2_Fault_IrqHandler\
                PROC
                EXPORT  Tim2_Fault_IrqHandler         [WEAK]
                LDR     R0, =Tim2_Fault_DriverIrqHandler
                BX      R0
                ENDP

Tim2_Overflow_IrqHandler\
                PROC
                EXPORT  Tim2_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Tim2_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Tim2_Rlfl_IrqHandler\
                PROC
                EXPORT  Tim2_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Tim2_Rlfl_DriverIrqHandler
                BX      R0
                ENDP

Tdg0_Tco_IrqHandler\
                PROC
                EXPORT  Tdg0_Tco_IrqHandler         [WEAK]
                LDR     R0, =Tdg0_Tco_DriverIrqHandler
                BX      R0
                ENDP

Tdg0_Err_IrqHandler\
                PROC
                EXPORT  Tdg0_Err_IrqHandler         [WEAK]
                LDR     R0, =Tdg0_Err_DriverIrqHandler
                BX      R0
                ENDP

PortA_IrqHandler\
                PROC
                EXPORT  PortA_IrqHandler         [WEAK]
                LDR     R0, =PortA_DriverIrqHandler
                BX      R0
                ENDP

PortB_IrqHandler\
                PROC
                EXPORT  PortB_IrqHandler         [WEAK]
                LDR     R0, =PortB_DriverIrqHandler
                BX      R0
                ENDP

PortC_IrqHandler\
                PROC
                EXPORT  PortC_IrqHandler         [WEAK]
                LDR     R0, =PortC_DriverIrqHandler
                BX      R0
                ENDP

PortD_IrqHandler\
                PROC
                EXPORT  PortD_IrqHandler         [WEAK]
                LDR     R0, =PortD_DriverIrqHandler
                BX      R0
                ENDP

PortE_IrqHandler\
                PROC
                EXPORT  PortE_IrqHandler         [WEAK]
                LDR     R0, =PortE_DriverIrqHandler
                BX      R0
                ENDP

Stim_Ch0_IrqHandler\
                PROC
                EXPORT  Stim_Ch0_IrqHandler         [WEAK]
                LDR     R0, =Stim_Ch0_DriverIrqHandler
                BX      R0
                ENDP

Rtc_Alarm_IrqHandler\
                PROC
                EXPORT  Rtc_Alarm_IrqHandler         [WEAK]
                LDR     R0, =Rtc_Alarm_DriverIrqHandler
                BX      R0
                ENDP

Rtc_Second_IrqHandler\
                PROC
                EXPORT  Rtc_Second_IrqHandler         [WEAK]
                LDR     R0, =Rtc_Second_DriverIrqHandler
                BX      R0
                ENDP

Aes_IrqHandler\
                PROC
                EXPORT  Aes_IrqHandler         [WEAK]
                LDR     R0, =Aes_DriverIrqHandler
                BX      R0
                ENDP

Trng_IrqHandler\
                PROC
                EXPORT  Trng_IrqHandler         [WEAK]
                LDR     R0, =Trng_DriverIrqHandler
                BX      R0
                ENDP

Cmu0_IrqHandler\
                PROC
                EXPORT  Cmu0_IrqHandler         [WEAK]
                LDR     R0, =Cmu0_DriverIrqHandler
                BX      R0
                ENDP

Cmu1_IrqHandler\
                PROC
                EXPORT  Cmu1_IrqHandler         [WEAK]
                LDR     R0, =Cmu1_DriverIrqHandler
                BX      R0
                ENDP

Cmu2_IrqHandler\
                PROC
                EXPORT  Cmu2_IrqHandler         [WEAK]
                LDR     R0, =Cmu2_DriverIrqHandler
                BX      R0
                ENDP

Seru_ParityErr_IrqHandler\
                PROC
                EXPORT  Seru_ParityErr_IrqHandler         [WEAK]
                LDR     R0, =Seru_ParityErr_DriverIrqHandler
                BX      R0
                ENDP

Seru_ChErr_IrqHandler\
                PROC
                EXPORT  Seru_ChErr_IrqHandler         [WEAK]
                LDR     R0, =Seru_ChErr_DriverIrqHandler
                BX      R0
                ENDP

Scc_IrqHandler\
                PROC
                EXPORT  Scc_IrqHandler         [WEAK]
                LDR     R0, =Scc_DriverIrqHandler
                BX      R0
                ENDP

Adc0_IrqHandler\
                PROC
                EXPORT  Adc0_IrqHandler         [WEAK]
                LDR     R0, =Adc0_DriverIrqHandler
                BX      R0
                ENDP

Scm_FpuErr_IrqHandler\
                PROC
                EXPORT  Scm_FpuErr_IrqHandler         [WEAK]
                LDR     R0, =Scm_FpuErr_DriverIrqHandler
                BX      R0
                ENDP

Scm_CacheErr_IrqHandler\
                PROC
                EXPORT  Scm_CacheErr_IrqHandler         [WEAK]
                LDR     R0, =Scm_CacheErr_DriverIrqHandler
                BX      R0
                ENDP

Hmac_IrqHandler\
                PROC
                EXPORT  Hmac_IrqHandler         [WEAK]
                LDR     R0, =Hmac_DriverIrqHandler
                BX      R0
                ENDP

Ctim_Overflow_IrqHandler\
                PROC
                EXPORT  Ctim_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Ctim_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Ctim_Recf_IrqHandler\
                PROC
                EXPORT  Ctim_Recf_IrqHandler         [WEAK]
                LDR     R0, =Ctim_Recf_DriverIrqHandler
                BX      R0
                ENDP

Ctim_Fecf_IrqHandler\
                PROC
                EXPORT  Ctim_Fecf_IrqHandler         [WEAK]
                LDR     R0, =Ctim_Fecf_DriverIrqHandler
                BX      R0
                ENDP

Pkc_IrqHandler\
                PROC
                EXPORT  Pkc_IrqHandler         [WEAK]
                LDR     R0, =Pkc_DriverIrqHandler
                BX      R0
                ENDP

Pkc_Ecc_IrqHandler\
                PROC
                EXPORT  Pkc_Ecc_IrqHandler         [WEAK]
                LDR     R0, =Pkc_Ecc_DriverIrqHandler
                BX      R0
                ENDP

Stim_Ch1_IrqHandler\
                PROC
                EXPORT  Stim_Ch1_IrqHandler         [WEAK]
                LDR     R0, =Stim_Ch1_DriverIrqHandler
                BX      R0
                ENDP

Stim_Ch2_IrqHandler\
                PROC
                EXPORT  Stim_Ch2_IrqHandler         [WEAK]
                LDR     R0, =Stim_Ch2_DriverIrqHandler
                BX      R0
                ENDP

Stim_Ch3_IrqHandler\
                PROC
                EXPORT  Stim_Ch3_IrqHandler         [WEAK]
                LDR     R0, =Stim_Ch3_DriverIrqHandler
                BX      R0
                ENDP

Cmu3_IrqHandler\
                PROC
                EXPORT  Cmu3_IrqHandler         [WEAK]
                LDR     R0, =Cmu3_DriverIrqHandler
                BX      R0
                ENDP

Default_Handler PROC
                EXPORT  Dma_Ch0_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch1_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch2_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch3_DriverIrqHandler         [WEAK]
                EXPORT  Reserved4_IrqHandler         [WEAK]
                EXPORT  Reserved5_IrqHandler         [WEAK]
                EXPORT  Reserved6_IrqHandler         [WEAK]
                EXPORT  Reserved7_IrqHandler         [WEAK]
                EXPORT  Reserved8_IrqHandler         [WEAK]
                EXPORT  Reserved9_IrqHandler         [WEAK]
                EXPORT  Reserved10_IrqHandler         [WEAK]
                EXPORT  Reserved11_IrqHandler         [WEAK]
                EXPORT  Reserved12_IrqHandler         [WEAK]
                EXPORT  Reserved13_IrqHandler         [WEAK]
                EXPORT  Reserved14_IrqHandler         [WEAK]
                EXPORT  Reserved15_IrqHandler         [WEAK]
                EXPORT  Dma_Err_DriverIrqHandler         [WEAK]
                EXPORT  Dflash_CmdComplete_DriverIrqHandler         [WEAK]
                EXPORT  Dflash_Ecc_DriverIrqHandler         [WEAK]
                EXPORT  Pmu_DriverIrqHandler         [WEAK]
                EXPORT  Wdog_DriverIrqHandler         [WEAK]
                EXPORT  Reserved21_IrqHandler         [WEAK]
                EXPORT  Srmc_DriverIrqHandler         [WEAK]
                EXPORT  I2c0_DriverIrqHandler         [WEAK]
                EXPORT  Reserved24_IrqHandler         [WEAK]
                EXPORT  Spi0_Txae_DriverIrqHandler         [WEAK]
                EXPORT  Spi0_Txo_DriverIrqHandler         [WEAK]
                EXPORT  Spi0_Rxaf_DriverIrqHandler         [WEAK]
                EXPORT  Spi0_Rxu_DriverIrqHandler         [WEAK]
                EXPORT  Spi0_Eoj_DriverIrqHandler         [WEAK]
                EXPORT  Spi0_Err_DriverIrqHandler         [WEAK]
                EXPORT  Spi1_Txae_DriverIrqHandler         [WEAK]
                EXPORT  Spi1_Txo_DriverIrqHandler         [WEAK]
                EXPORT  Spi1_Rxaf_DriverIrqHandler         [WEAK]
                EXPORT  Spi1_Rxu_DriverIrqHandler         [WEAK]
                EXPORT  Spi1_Eoj_DriverIrqHandler         [WEAK]
                EXPORT  Spi1_Err_DriverIrqHandler         [WEAK]
                EXPORT  Reserved37_IrqHandler         [WEAK]
                EXPORT  Reserved38_IrqHandler         [WEAK]
                EXPORT  Reserved39_IrqHandler         [WEAK]
                EXPORT  Reserved40_IrqHandler         [WEAK]
                EXPORT  Reserved41_IrqHandler         [WEAK]
                EXPORT  Reserved42_IrqHandler         [WEAK]
                EXPORT  Reserved43_IrqHandler         [WEAK]
                EXPORT  Reserved44_IrqHandler         [WEAK]
                EXPORT  Reserved45_IrqHandler         [WEAK]
                EXPORT  Reserved46_IrqHandler         [WEAK]
                EXPORT  Reserved47_IrqHandler         [WEAK]
                EXPORT  Reserved48_IrqHandler         [WEAK]
                EXPORT  Uart0_DriverIrqHandler         [WEAK]
                EXPORT  Uart1_DriverIrqHandler         [WEAK]
                EXPORT  Reserved51_IrqHandler         [WEAK]
                EXPORT  Reserved52_IrqHandler         [WEAK]
                EXPORT  Reserved53_IrqHandler         [WEAK]
                EXPORT  Reserved54_IrqHandler         [WEAK]
                EXPORT  Pflash_CmdComplete_DriverIrqHandler         [WEAK]
                EXPORT  Pflash_Ecc_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Erf_DriverIrqHandler         [WEAK]
                EXPORT  Can0_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can0_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb64To95_DriverIrqHandler         [WEAK]
                EXPORT  Can0_Mb96To127_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Erf_DriverIrqHandler         [WEAK]
                EXPORT  Can1_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can1_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb64To95_DriverIrqHandler         [WEAK]
                EXPORT  Can1_Mb96To127_DriverIrqHandler         [WEAK]
                EXPORT  Reserved85_IrqHandler         [WEAK]
                EXPORT  Reserved86_IrqHandler         [WEAK]
                EXPORT  Reserved87_IrqHandler         [WEAK]
                EXPORT  Reserved88_IrqHandler         [WEAK]
                EXPORT  Reserved89_IrqHandler         [WEAK]
                EXPORT  Reserved90_IrqHandler         [WEAK]
                EXPORT  Reserved91_IrqHandler         [WEAK]
                EXPORT  Reserved92_IrqHandler         [WEAK]
                EXPORT  Reserved93_IrqHandler         [WEAK]
                EXPORT  Reserved94_IrqHandler         [WEAK]
                EXPORT  Reserved95_IrqHandler         [WEAK]
                EXPORT  Reserved96_IrqHandler         [WEAK]
                EXPORT  Reserved97_IrqHandler         [WEAK]
                EXPORT  Reserved98_IrqHandler         [WEAK]
                EXPORT  Reserved99_IrqHandler         [WEAK]
                EXPORT  Reserved100_IrqHandler         [WEAK]
                EXPORT  Reserved101_IrqHandler         [WEAK]
                EXPORT  Reserved102_IrqHandler         [WEAK]
                EXPORT  Reserved103_IrqHandler         [WEAK]
                EXPORT  Reserved104_IrqHandler         [WEAK]
                EXPORT  Reserved105_IrqHandler         [WEAK]
                EXPORT  Reserved106_IrqHandler         [WEAK]
                EXPORT  Reserved107_IrqHandler         [WEAK]
                EXPORT  Reserved108_IrqHandler         [WEAK]
                EXPORT  Reserved109_IrqHandler         [WEAK]
                EXPORT  Reserved110_IrqHandler         [WEAK]
                EXPORT  Reserved111_IrqHandler         [WEAK]
                EXPORT  Reserved112_IrqHandler         [WEAK]
                EXPORT  Reserved113_IrqHandler         [WEAK]
                EXPORT  Reserved114_IrqHandler         [WEAK]
                EXPORT  Reserved115_IrqHandler         [WEAK]
                EXPORT  Reserved116_IrqHandler         [WEAK]
                EXPORT  Reserved117_IrqHandler         [WEAK]
                EXPORT  Reserved118_IrqHandler         [WEAK]
                EXPORT  Reserved119_IrqHandler         [WEAK]
                EXPORT  Reserved120_IrqHandler         [WEAK]
                EXPORT  Reserved121_IrqHandler         [WEAK]
                EXPORT  Reserved122_IrqHandler         [WEAK]
                EXPORT  Reserved123_IrqHandler         [WEAK]
                EXPORT  Reserved124_IrqHandler         [WEAK]
                EXPORT  Reserved125_IrqHandler         [WEAK]
                EXPORT  Reserved126_IrqHandler         [WEAK]
                EXPORT  Reserved127_IrqHandler         [WEAK]
                EXPORT  Reserved128_IrqHandler         [WEAK]
                EXPORT  Reserved129_IrqHandler         [WEAK]
                EXPORT  Reserved130_IrqHandler         [WEAK]
                EXPORT  Reserved131_IrqHandler         [WEAK]
                EXPORT  Reserved132_IrqHandler         [WEAK]
                EXPORT  Reserved133_IrqHandler         [WEAK]
                EXPORT  Reserved134_IrqHandler         [WEAK]
                EXPORT  Reserved135_IrqHandler         [WEAK]
                EXPORT  Reserved136_IrqHandler         [WEAK]
                EXPORT  Reserved137_IrqHandler         [WEAK]
                EXPORT  Reserved138_IrqHandler         [WEAK]
                EXPORT  Reserved139_IrqHandler         [WEAK]
                EXPORT  Reserved140_IrqHandler         [WEAK]
                EXPORT  Reserved141_IrqHandler         [WEAK]
                EXPORT  Reserved142_IrqHandler         [WEAK]
                EXPORT  Reserved143_IrqHandler         [WEAK]
                EXPORT  Reserved144_IrqHandler         [WEAK]
                EXPORT  Reserved145_IrqHandler         [WEAK]
                EXPORT  Reserved146_IrqHandler         [WEAK]
                EXPORT  Reserved147_IrqHandler         [WEAK]
                EXPORT  Reserved148_IrqHandler         [WEAK]
                EXPORT  Reserved149_IrqHandler         [WEAK]
                EXPORT  Reserved150_IrqHandler         [WEAK]
                EXPORT  Reserved151_IrqHandler         [WEAK]
                EXPORT  Kmu_DriverIrqHandler         [WEAK]
                EXPORT  Kmu_Ecc_DriverIrqHandler         [WEAK]
                EXPORT  Tim0_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Tim0_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Tim0_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Tim0_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  Tim1_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Tim1_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Tim1_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Tim1_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  Tim2_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Tim2_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Tim2_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Tim2_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  Reserved166_IrqHandler         [WEAK]
                EXPORT  Reserved167_IrqHandler         [WEAK]
                EXPORT  Reserved168_IrqHandler         [WEAK]
                EXPORT  Reserved169_IrqHandler         [WEAK]
                EXPORT  Tdg0_Tco_DriverIrqHandler         [WEAK]
                EXPORT  Tdg0_Err_DriverIrqHandler         [WEAK]
                EXPORT  Reserved172_IrqHandler         [WEAK]
                EXPORT  Reserved173_IrqHandler         [WEAK]
                EXPORT  Reserved174_IrqHandler         [WEAK]
                EXPORT  Reserved175_IrqHandler         [WEAK]
                EXPORT  PortA_DriverIrqHandler         [WEAK]
                EXPORT  PortB_DriverIrqHandler         [WEAK]
                EXPORT  PortC_DriverIrqHandler         [WEAK]
                EXPORT  PortD_DriverIrqHandler         [WEAK]
                EXPORT  PortE_DriverIrqHandler         [WEAK]
                EXPORT  Stim_Ch0_DriverIrqHandler         [WEAK]
                EXPORT  Rtc_Alarm_DriverIrqHandler         [WEAK]
                EXPORT  Rtc_Second_DriverIrqHandler         [WEAK]
                EXPORT  Aes_DriverIrqHandler         [WEAK]
                EXPORT  Trng_DriverIrqHandler         [WEAK]
                EXPORT  Cmu0_DriverIrqHandler         [WEAK]
                EXPORT  Cmu1_DriverIrqHandler         [WEAK]
                EXPORT  Cmu2_DriverIrqHandler         [WEAK]
                EXPORT  Seru_ParityErr_DriverIrqHandler         [WEAK]
                EXPORT  Seru_ChErr_DriverIrqHandler         [WEAK]
                EXPORT  Scc_DriverIrqHandler         [WEAK]
                EXPORT  Reserved192_IrqHandler         [WEAK]
                EXPORT  Reserved193_IrqHandler         [WEAK]
                EXPORT  Reserved194_IrqHandler         [WEAK]
                EXPORT  Reserved195_IrqHandler         [WEAK]
                EXPORT  Reserved196_IrqHandler         [WEAK]
                EXPORT  Reserved197_IrqHandler         [WEAK]
                EXPORT  Reserved198_IrqHandler         [WEAK]
                EXPORT  Reserved199_IrqHandler         [WEAK]
                EXPORT  Adc0_DriverIrqHandler         [WEAK]
                EXPORT  Reserved201_IrqHandler         [WEAK]
                EXPORT  Reserved202_IrqHandler         [WEAK]
                EXPORT  Scm_FpuErr_DriverIrqHandler         [WEAK]
                EXPORT  Scm_CacheErr_DriverIrqHandler         [WEAK]
                EXPORT  Hmac_DriverIrqHandler         [WEAK]
                EXPORT  Reserved206_IrqHandler         [WEAK]
                EXPORT  Reserved207_IrqHandler         [WEAK]
                EXPORT  Reserved208_IrqHandler         [WEAK]
                EXPORT  Reserved209_IrqHandler         [WEAK]
                EXPORT  Reserved210_IrqHandler         [WEAK]
                EXPORT  Ctim_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Ctim_Recf_DriverIrqHandler         [WEAK]
                EXPORT  Ctim_Fecf_DriverIrqHandler         [WEAK]
                EXPORT  Reserved214_IrqHandler         [WEAK]
                EXPORT  Pkc_DriverIrqHandler         [WEAK]
                EXPORT  Pkc_Ecc_DriverIrqHandler         [WEAK]
                EXPORT  Stim_Ch1_DriverIrqHandler         [WEAK]
                EXPORT  Stim_Ch2_DriverIrqHandler         [WEAK]
                EXPORT  Stim_Ch3_DriverIrqHandler         [WEAK]
                EXPORT  Cmu3_DriverIrqHandler         [WEAK]
                EXPORT  Reserved221_IrqHandler         [WEAK]
                EXPORT  Reserved222_IrqHandler         [WEAK]
                EXPORT  Reserved223_IrqHandler         [WEAK]
                EXPORT  Reserved224_IrqHandler         [WEAK]
                EXPORT  Reserved225_IrqHandler         [WEAK]
                EXPORT  Reserved226_IrqHandler         [WEAK]
                EXPORT  Reserved227_IrqHandler         [WEAK]
                EXPORT  Reserved228_IrqHandler         [WEAK]
                EXPORT  Reserved229_IrqHandler         [WEAK]
                EXPORT  Reserved230_IrqHandler         [WEAK]
                EXPORT  Reserved231_IrqHandler         [WEAK]
                EXPORT  Reserved232_IrqHandler         [WEAK]
                EXPORT  Reserved233_IrqHandler         [WEAK]
                EXPORT  Reserved234_IrqHandler         [WEAK]
                EXPORT  Reserved235_IrqHandler         [WEAK]
                EXPORT  Reserved236_IrqHandler         [WEAK]
                EXPORT  Reserved237_IrqHandler         [WEAK]
                EXPORT  Reserved238_IrqHandler         [WEAK]
                EXPORT  Reserved239_IrqHandler         [WEAK]
Dma_Ch0_DriverIrqHandler
Dma_Ch1_DriverIrqHandler
Dma_Ch2_DriverIrqHandler
Dma_Ch3_DriverIrqHandler
Reserved4_IrqHandler
Reserved5_IrqHandler
Reserved6_IrqHandler
Reserved7_IrqHandler
Reserved8_IrqHandler
Reserved9_IrqHandler
Reserved10_IrqHandler
Reserved11_IrqHandler
Reserved12_IrqHandler
Reserved13_IrqHandler
Reserved14_IrqHandler
Reserved15_IrqHandler
Dma_Err_DriverIrqHandler
Dflash_CmdComplete_DriverIrqHandler
Dflash_Ecc_DriverIrqHandler
Pmu_DriverIrqHandler
Wdog_DriverIrqHandler
Reserved21_IrqHandler
Srmc_DriverIrqHandler
I2c0_DriverIrqHandler
Reserved24_IrqHandler
Spi0_Txae_DriverIrqHandler
Spi0_Txo_DriverIrqHandler
Spi0_Rxaf_DriverIrqHandler
Spi0_Rxu_DriverIrqHandler
Spi0_Eoj_DriverIrqHandler
Spi0_Err_DriverIrqHandler
Spi1_Txae_DriverIrqHandler
Spi1_Txo_DriverIrqHandler
Spi1_Rxaf_DriverIrqHandler
Spi1_Rxu_DriverIrqHandler
Spi1_Eoj_DriverIrqHandler
Spi1_Err_DriverIrqHandler
Reserved37_IrqHandler
Reserved38_IrqHandler
Reserved39_IrqHandler
Reserved40_IrqHandler
Reserved41_IrqHandler
Reserved42_IrqHandler
Reserved43_IrqHandler
Reserved44_IrqHandler
Reserved45_IrqHandler
Reserved46_IrqHandler
Reserved47_IrqHandler
Reserved48_IrqHandler
Uart0_DriverIrqHandler
Uart1_DriverIrqHandler
Reserved51_IrqHandler
Reserved52_IrqHandler
Reserved53_IrqHandler
Reserved54_IrqHandler
Pflash_CmdComplete_DriverIrqHandler
Pflash_Ecc_DriverIrqHandler
Can0_Erf_DriverIrqHandler
Can0_BusOff_DriverIrqHandler
Can0_Err_DriverIrqHandler
Can0_PnWake_DriverIrqHandler
Can0_Mb0_DriverIrqHandler
Can0_Mb1_DriverIrqHandler
Can0_Mb2To3_DriverIrqHandler
Can0_Mb4To7_DriverIrqHandler
Can0_Mb8To15_DriverIrqHandler
Can0_Mb16To31_DriverIrqHandler
Can0_Mb32To47_DriverIrqHandler
Can0_Mb48To63_DriverIrqHandler
Can0_Mb64To95_DriverIrqHandler
Can0_Mb96To127_DriverIrqHandler
Can1_Erf_DriverIrqHandler
Can1_BusOff_DriverIrqHandler
Can1_Err_DriverIrqHandler
Can1_PnWake_DriverIrqHandler
Can1_Mb0_DriverIrqHandler
Can1_Mb1_DriverIrqHandler
Can1_Mb2To3_DriverIrqHandler
Can1_Mb4To7_DriverIrqHandler
Can1_Mb8To15_DriverIrqHandler
Can1_Mb16To31_DriverIrqHandler
Can1_Mb32To47_DriverIrqHandler
Can1_Mb48To63_DriverIrqHandler
Can1_Mb64To95_DriverIrqHandler
Can1_Mb96To127_DriverIrqHandler
Reserved85_IrqHandler
Reserved86_IrqHandler
Reserved87_IrqHandler
Reserved88_IrqHandler
Reserved89_IrqHandler
Reserved90_IrqHandler
Reserved91_IrqHandler
Reserved92_IrqHandler
Reserved93_IrqHandler
Reserved94_IrqHandler
Reserved95_IrqHandler
Reserved96_IrqHandler
Reserved97_IrqHandler
Reserved98_IrqHandler
Reserved99_IrqHandler
Reserved100_IrqHandler
Reserved101_IrqHandler
Reserved102_IrqHandler
Reserved103_IrqHandler
Reserved104_IrqHandler
Reserved105_IrqHandler
Reserved106_IrqHandler
Reserved107_IrqHandler
Reserved108_IrqHandler
Reserved109_IrqHandler
Reserved110_IrqHandler
Reserved111_IrqHandler
Reserved112_IrqHandler
Reserved113_IrqHandler
Reserved114_IrqHandler
Reserved115_IrqHandler
Reserved116_IrqHandler
Reserved117_IrqHandler
Reserved118_IrqHandler
Reserved119_IrqHandler
Reserved120_IrqHandler
Reserved121_IrqHandler
Reserved122_IrqHandler
Reserved123_IrqHandler
Reserved124_IrqHandler
Reserved125_IrqHandler
Reserved126_IrqHandler
Reserved127_IrqHandler
Reserved128_IrqHandler
Reserved129_IrqHandler
Reserved130_IrqHandler
Reserved131_IrqHandler
Reserved132_IrqHandler
Reserved133_IrqHandler
Reserved134_IrqHandler
Reserved135_IrqHandler
Reserved136_IrqHandler
Reserved137_IrqHandler
Reserved138_IrqHandler
Reserved139_IrqHandler
Reserved140_IrqHandler
Reserved141_IrqHandler
Reserved142_IrqHandler
Reserved143_IrqHandler
Reserved144_IrqHandler
Reserved145_IrqHandler
Reserved146_IrqHandler
Reserved147_IrqHandler
Reserved148_IrqHandler
Reserved149_IrqHandler
Reserved150_IrqHandler
Reserved151_IrqHandler
Kmu_DriverIrqHandler
Kmu_Ecc_DriverIrqHandler
Tim0_Ch_DriverIrqHandler
Tim0_Fault_DriverIrqHandler
Tim0_Overflow_DriverIrqHandler
Tim0_Rlfl_DriverIrqHandler
Tim1_Ch_DriverIrqHandler
Tim1_Fault_DriverIrqHandler
Tim1_Overflow_DriverIrqHandler
Tim1_Rlfl_DriverIrqHandler
Tim2_Ch_DriverIrqHandler
Tim2_Fault_DriverIrqHandler
Tim2_Overflow_DriverIrqHandler
Tim2_Rlfl_DriverIrqHandler
Reserved166_IrqHandler
Reserved167_IrqHandler
Reserved168_IrqHandler
Reserved169_IrqHandler
Tdg0_Tco_DriverIrqHandler
Tdg0_Err_DriverIrqHandler
Reserved172_IrqHandler
Reserved173_IrqHandler
Reserved174_IrqHandler
Reserved175_IrqHandler
PortA_DriverIrqHandler
PortB_DriverIrqHandler
PortC_DriverIrqHandler
PortD_DriverIrqHandler
PortE_DriverIrqHandler
Stim_Ch0_DriverIrqHandler
Rtc_Alarm_DriverIrqHandler
Rtc_Second_DriverIrqHandler
Aes_DriverIrqHandler
Trng_DriverIrqHandler
Cmu0_DriverIrqHandler
Cmu1_DriverIrqHandler
Cmu2_DriverIrqHandler
Seru_ParityErr_DriverIrqHandler
Seru_ChErr_DriverIrqHandler
Scc_DriverIrqHandler
Reserved192_IrqHandler
Reserved193_IrqHandler
Reserved194_IrqHandler
Reserved195_IrqHandler
Reserved196_IrqHandler
Reserved197_IrqHandler
Reserved198_IrqHandler
Reserved199_IrqHandler
Adc0_DriverIrqHandler
Reserved201_IrqHandler
Reserved202_IrqHandler
Scm_FpuErr_DriverIrqHandler
Scm_CacheErr_DriverIrqHandler
Hmac_DriverIrqHandler
Reserved206_IrqHandler
Reserved207_IrqHandler
Reserved208_IrqHandler
Reserved209_IrqHandler
Reserved210_IrqHandler
Ctim_Overflow_DriverIrqHandler
Ctim_Recf_DriverIrqHandler
Ctim_Fecf_DriverIrqHandler
Reserved214_IrqHandler
Pkc_DriverIrqHandler
Pkc_Ecc_DriverIrqHandler
Stim_Ch1_DriverIrqHandler
Stim_Ch2_DriverIrqHandler
Stim_Ch3_DriverIrqHandler
Cmu3_DriverIrqHandler
Reserved221_IrqHandler
Reserved222_IrqHandler
Reserved223_IrqHandler
Reserved224_IrqHandler
Reserved225_IrqHandler
Reserved226_IrqHandler
Reserved227_IrqHandler
Reserved228_IrqHandler
Reserved229_IrqHandler
Reserved230_IrqHandler
Reserved231_IrqHandler
Reserved232_IrqHandler
Reserved233_IrqHandler
Reserved234_IrqHandler
Reserved235_IrqHandler
Reserved236_IrqHandler
Reserved237_IrqHandler
Reserved238_IrqHandler
Reserved239_IrqHandler
        B .
        ENDP
        ALIGN
        END
