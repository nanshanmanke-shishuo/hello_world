; ---------------------------------------------------------------------------
; @file      : Z20K148MB_startup.s
; @brief     : Z20K148MB startup and Vector Table Source File for IAR.
;              - Platform: Z20K148MB
; @version   : 1.0.0
; @author    : Zhixin Semiconductor
; @note      : None
;
; @copyright : Copyright (C) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
;
; ---------------------------------------------------------------------------


        MODULE  ?cstartup

        ;; Forward declaration of sections.
        SECTION CSTACK:DATA:NOROOT(3)

        SECTION .intvec:CODE:ROOT(2)

        EXTERN  __iar_program_start
        PUBLIC  __vector_table
        PUBLIC  __Vectors_End
        PUBLIC  __Vectors_Size

        DATA

__vector_table
        DCD   sfe(CSTACK)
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


        DCD   Dma_Ch0_IrqHandler             ; irq 0 : Dma channel 0 transfer complete IrqHandler
        DCD   Dma_Ch1_IrqHandler             ; irq 1 : Dma channel 1 transfer complete IrqHandler
        DCD   Dma_Ch2_IrqHandler             ; irq 2 : Dma channel 2 transfer complete IrqHandler
        DCD   Dma_Ch3_IrqHandler             ; irq 3 : Dma channel 3 transfer complete IrqHandler
        DCD   Reserved4_IrqHandler           ; irq 4 : Reserved4 IRQHandler
        DCD   Reserved5_IrqHandler           ; irq 5 : Reserved5 IRQHandler
        DCD   Reserved6_IrqHandler           ; irq 6 : Reserved6 IRQHandler
        DCD   Reserved7_IrqHandler           ; irq 7 : Reserved7 IRQHandler
        DCD   Reserved8_IrqHandler           ; irq 8 : Reserved8 IRQHandler
        DCD   Reserved9_IrqHandler           ; irq 9 : Reserved9 IRQHandler
        DCD   Reserved10_IrqHandler          ; irq 10 : Reserved10 IRQHandler
        DCD   Reserved11_IrqHandler          ; irq 11 : Reserved11 IRQHandler
        DCD   Reserved12_IrqHandler          ; irq 12 : Reserved12 IRQHandler
        DCD   Reserved13_IrqHandler          ; irq 13 : Reserved13 IRQHandler
        DCD   Reserved14_IrqHandler          ; irq 14 : Reserved14 IRQHandler
        DCD   Reserved15_IrqHandler          ; irq 15 : Reserved15 IRQHandler
        DCD   Dma_Err_IrqHandler             ; irq 16 : Dma channel error IrqHandler
        DCD   Dflash_CmdComplete_IrqHandler  ; irq 17 : Dflash command complete IrqHandler
        DCD   Dflash_Ecc_IrqHandler          ; irq 18 : Dflash double-bit ECC IrqHandler
        DCD   Pmu_IrqHandler                 ; irq 19 : Pmu LVD/LVW IrqHandler
        DCD   Wdog_IrqHandler                ; irq 20 : Watchdog IrqHandler
        DCD   Reserved21_IrqHandler          ; irq 21 : Reserved21 IRQHandler
        DCD   Srmc_IrqHandler                ; irq 22 : System reset and mode control IrqHandler
        DCD   I2c0_IrqHandler                ; irq 23 : I2C 0 IrqHandler
        DCD   Reserved24_IrqHandler          ; irq 24 : Reserved24 IRQHandler
        DCD   Spi0_Txae_IrqHandler            ; irq 25 : Spi 0 TX FIFO almost empty IrqHandler
        DCD   Spi0_Txo_IrqHandler            ; irq 26 : Spi 0 TX FIFO overflow IrqHandler
        DCD   Spi0_Rxaf_IrqHandler            ; irq 27 : Spi 0 RX FIFO almost full IrqHandler
        DCD   Spi0_Rxu_IrqHandler            ; irq 28 : Spi 0 RX FIFO underflow IrqHandler
        DCD   Spi0_Eoj_IrqHandler            ; irq 29 : Spi 0 end of job IrqHandler
        DCD   Spi0_Err_IrqHandler            ; irq 30 : Spi 0 error IrqHandler
        DCD   Spi1_Txae_IrqHandler            ; irq 31 : Spi 1 TX FIFO almost empty IrqHandler
        DCD   Spi1_Txo_IrqHandler            ; irq 32 : Spi 1 TX FIFO overflow IrqHandler
        DCD   Spi1_Rxaf_IrqHandler            ; irq 33 : Spi 1 RX FIFO almost full IrqHandler
        DCD   Spi1_Rxu_IrqHandler            ; irq 34 : Spi 1 RX FIFO underflow IrqHandler
        DCD   Spi1_Eoj_IrqHandler            ; irq 35 : Spi 1 end of job IrqHandler
        DCD   Spi1_Err_IrqHandler            ; irq 36 : Spi 1 error IrqHandler
        DCD   Reserved37_IrqHandler          ; irq 37 : Reserved37 IRQHandler
        DCD   Reserved38_IrqHandler          ; irq 38 : Reserved38 IRQHandler
        DCD   Reserved39_IrqHandler          ; irq 39 : Reserved39 IRQHandler
        DCD   Reserved40_IrqHandler          ; irq 40 : Reserved40 IRQHandler
        DCD   Reserved41_IrqHandler          ; irq 41 : Reserved41 IRQHandler
        DCD   Reserved42_IrqHandler          ; irq 42 : Reserved42 IRQHandler
        DCD   Reserved43_IrqHandler          ; irq 43 : Reserved43 IRQHandler
        DCD   Reserved44_IrqHandler          ; irq 44 : Reserved44 IRQHandler
        DCD   Reserved45_IrqHandler          ; irq 45 : Reserved45 IRQHandler
        DCD   Reserved46_IrqHandler          ; irq 46 : Reserved46 IRQHandler
        DCD   Reserved47_IrqHandler          ; irq 47 : Reserved47 IRQHandler
        DCD   Reserved48_IrqHandler          ; irq 48 : Reserved48 IRQHandler
        DCD   Uart0_IrqHandler               ; irq 49 : Uart 0 IrqHandler
        DCD   Uart1_IrqHandler               ; irq 50 : Uart 1 IrqHandler
        DCD   Reserved51_IrqHandler          ; irq 51 : Reserved51 IRQHandler
        DCD   Reserved52_IrqHandler          ; irq 52 : Reserved52 IRQHandler
        DCD   Reserved53_IrqHandler          ; irq 53 : Reserved53 IRQHandler
        DCD   Reserved54_IrqHandler          ; irq 54 : Reserved54 IRQHandler
        DCD   Pflash_CmdComplete_IrqHandler  ; irq 55 : Pflash command complete IrqHandler
        DCD   Pflash_Ecc_IrqHandler          ; irq 56 : Pflash double-bit ECC IrqHandler
        DCD   Can0_Erf_IrqHandler            ; irq 57 : CAN 0 enhanced RX FIFO IrqHandler
        DCD   Can0_BusOff_IrqHandler         ; irq 58 : CAN 0 bus off IrqHandler
        DCD   Can0_Err_IrqHandler            ; irq 59 : CAN 0 error IrqHandler
        DCD   Can0_PnWake_IrqHandler         ; irq 60 : CAN 0 wakeup IrqHandler
        DCD   Can0_Mb0_IrqHandler            ; irq 61 : CAN 0 message buffer 0 IrqHandler
        DCD   Can0_Mb1_IrqHandler            ; irq 62 : CAN 0 message buffer 1 IrqHandler
        DCD   Can0_Mb2To3_IrqHandler         ; irq 63 : CAN 0 message buffer 2-3 IrqHandler
        DCD   Can0_Mb4To7_IrqHandler         ; irq 64 : CAN 0 message buffer 4-7 IrqHandler
        DCD   Can0_Mb8To15_IrqHandler        ; irq 65 : CAN 0 message buffer 8-15 IrqHandler
        DCD   Can0_Mb16To31_IrqHandler       ; irq 66 : CAN 0 message buffer 16-31 IrqHandler
        DCD   Can0_Mb32To47_IrqHandler       ; irq 67 : CAN 0 message buffer 32-47 IrqHandler
        DCD   Can0_Mb48To63_IrqHandler       ; irq 68 : CAN 0 message buffer 48-63 IrqHandler
        DCD   Can0_Mb64To95_IrqHandler       ; irq 69 : CAN 0 message buffer 64-95 IrqHandler
        DCD   Can0_Mb96To127_IrqHandler      ; irq 70 : CAN 0 message buffer 96-127 IrqHandler
        DCD   Can1_Erf_IrqHandler            ; irq 71 : CAN 1 enhanced RX FIFO IrqHandler
        DCD   Can1_BusOff_IrqHandler         ; irq 72 : CAN 1 bus off IrqHandler
        DCD   Can1_Err_IrqHandler            ; irq 73 : CAN 1 error IrqHandler
        DCD   Can1_PnWake_IrqHandler         ; irq 74 : CAN 1 wakeup IrqHandler
        DCD   Can1_Mb0_IrqHandler            ; irq 75 : CAN 1 message buffer 0 IrqHandler
        DCD   Can1_Mb1_IrqHandler            ; irq 76 : CAN 1 message buffer 1 IrqHandler
        DCD   Can1_Mb2To3_IrqHandler         ; irq 77 : CAN 1 message buffer 2-3 IrqHandler
        DCD   Can1_Mb4To7_IrqHandler         ; irq 78 : CAN 1 message buffer 4-7 IrqHandler
        DCD   Can1_Mb8To15_IrqHandler        ; irq 79 : CAN 1 message buffer 8-15 IrqHandler
        DCD   Can1_Mb16To31_IrqHandler       ; irq 80 : CAN 1 message buffer 16-31 IrqHandler
        DCD   Can1_Mb32To47_IrqHandler       ; irq 81 : CAN 1 message buffer 32-47 IrqHandler
        DCD   Can1_Mb48To63_IrqHandler       ; irq 82 : CAN 1 message buffer 48-63 IrqHandler
        DCD   Can1_Mb64To95_IrqHandler       ; irq 83 : CAN 1 message buffer 64-95 IrqHandler
        DCD   Can1_Mb96To127_IrqHandler      ; irq 84 : CAN 1 message buffer 96-127 IrqHandler
        DCD   Reserved85_IrqHandler          ; irq 85 : Reserved85 IRQHandler
        DCD   Reserved86_IrqHandler          ; irq 86 : Reserved86 IRQHandler
        DCD   Reserved87_IrqHandler          ; irq 87 : Reserved87 IRQHandler
        DCD   Reserved88_IrqHandler          ; irq 88 : Reserved88 IRQHandler
        DCD   Reserved89_IrqHandler          ; irq 89 : Reserved89 IRQHandler
        DCD   Reserved90_IrqHandler          ; irq 90 : Reserved90 IRQHandler
        DCD   Reserved91_IrqHandler          ; irq 91 : Reserved91 IRQHandler
        DCD   Reserved92_IrqHandler          ; irq 92 : Reserved92 IRQHandler
        DCD   Reserved93_IrqHandler          ; irq 93 : Reserved93 IRQHandler
        DCD   Reserved94_IrqHandler          ; irq 94 : Reserved94 IRQHandler
        DCD   Reserved95_IrqHandler          ; irq 95 : Reserved95 IRQHandler
        DCD   Reserved96_IrqHandler          ; irq 96 : Reserved96 IRQHandler
        DCD   Reserved97_IrqHandler          ; irq 97 : Reserved97 IRQHandler
        DCD   Reserved98_IrqHandler          ; irq 98 : Reserved98 IRQHandler
        DCD   Reserved99_IrqHandler          ; irq 99 : Reserved99 IRQHandler
        DCD   Reserved100_IrqHandler         ; irq 100 : Reserved100 IRQHandler
        DCD   Reserved101_IrqHandler         ; irq 101 : Reserved101 IRQHandler
        DCD   Reserved102_IrqHandler         ; irq 102 : Reserved102 IRQHandler
        DCD   Reserved103_IrqHandler         ; irq 103 : Reserved103 IRQHandler
        DCD   Reserved104_IrqHandler         ; irq 104 : Reserved104 IRQHandler
        DCD   Reserved105_IrqHandler         ; irq 105 : Reserved105 IRQHandler
        DCD   Reserved106_IrqHandler         ; irq 106 : Reserved106 IRQHandler
        DCD   Reserved107_IrqHandler         ; irq 107 : Reserved107 IRQHandler
        DCD   Reserved108_IrqHandler         ; irq 108 : Reserved108 IRQHandler
        DCD   Reserved109_IrqHandler         ; irq 109 : Reserved109 IRQHandler
        DCD   Reserved110_IrqHandler         ; irq 110 : Reserved110 IRQHandler
        DCD   Reserved111_IrqHandler         ; irq 111 : Reserved111 IRQHandler
        DCD   Reserved112_IrqHandler         ; irq 112 : Reserved112 IRQHandler
        DCD   Reserved113_IrqHandler         ; irq 113 : Reserved113 IRQHandler
        DCD   Reserved114_IrqHandler         ; irq 114 : Reserved114 IRQHandler
        DCD   Reserved115_IrqHandler         ; irq 115 : Reserved115 IRQHandler
        DCD   Reserved116_IrqHandler         ; irq 116 : Reserved116 IRQHandler
        DCD   Reserved117_IrqHandler         ; irq 117 : Reserved117 IRQHandler
        DCD   Reserved118_IrqHandler         ; irq 118 : Reserved118 IRQHandler
        DCD   Reserved119_IrqHandler         ; irq 119 : Reserved119 IRQHandler
        DCD   Reserved120_IrqHandler         ; irq 120 : Reserved120 IRQHandler
        DCD   Reserved121_IrqHandler         ; irq 121 : Reserved121 IRQHandler
        DCD   Reserved122_IrqHandler         ; irq 122 : Reserved122 IRQHandler
        DCD   Reserved123_IrqHandler         ; irq 123 : Reserved123 IRQHandler
        DCD   Reserved124_IrqHandler         ; irq 124 : Reserved124 IRQHandler
        DCD   Reserved125_IrqHandler         ; irq 125 : Reserved125 IRQHandler
        DCD   Reserved126_IrqHandler         ; irq 126 : Reserved126 IRQHandler
        DCD   Reserved127_IrqHandler         ; irq 127 : Reserved127 IRQHandler
        DCD   Reserved128_IrqHandler         ; irq 128 : Reserved128 IRQHandler
        DCD   Reserved129_IrqHandler         ; irq 129 : Reserved129 IRQHandler
        DCD   Reserved130_IrqHandler         ; irq 130 : Reserved130 IRQHandler
        DCD   Reserved131_IrqHandler         ; irq 131 : Reserved131 IRQHandler
        DCD   Reserved132_IrqHandler         ; irq 132 : Reserved132 IRQHandler
        DCD   Reserved133_IrqHandler         ; irq 133 : Reserved133 IRQHandler
        DCD   Reserved134_IrqHandler         ; irq 134 : Reserved134 IRQHandler
        DCD   Reserved135_IrqHandler         ; irq 135 : Reserved135 IRQHandler
        DCD   Reserved136_IrqHandler         ; irq 136 : Reserved136 IRQHandler
        DCD   Reserved137_IrqHandler         ; irq 137 : Reserved137 IRQHandler
        DCD   Reserved138_IrqHandler         ; irq 138 : Reserved138 IRQHandler
        DCD   Reserved139_IrqHandler         ; irq 139 : Reserved139 IRQHandler
        DCD   Reserved140_IrqHandler         ; irq 140 : Reserved140 IRQHandler
        DCD   Reserved141_IrqHandler         ; irq 141 : Reserved141 IRQHandler
        DCD   Reserved142_IrqHandler         ; irq 142 : Reserved142 IRQHandler
        DCD   Reserved143_IrqHandler         ; irq 143 : Reserved143 IRQHandler
        DCD   Reserved144_IrqHandler         ; irq 144 : Reserved144 IRQHandler
        DCD   Reserved145_IrqHandler         ; irq 145 : Reserved145 IRQHandler
        DCD   Reserved146_IrqHandler         ; irq 146 : Reserved146 IRQHandler
        DCD   Reserved147_IrqHandler         ; irq 147 : Reserved147 IRQHandler
        DCD   Reserved148_IrqHandler         ; irq 148 : Reserved148 IRQHandler
        DCD   Reserved149_IrqHandler         ; irq 149 : Reserved149 IRQHandler
        DCD   Reserved150_IrqHandler         ; irq 150 : Reserved150 IRQHandler
        DCD   Reserved151_IrqHandler         ; irq 151 : Reserved151 IRQHandler
        DCD   Kmu_IrqHandler                 ; irq 152 : Kmu IrqHandler
        DCD   Kmu_Ecc_IrqHandler             ; irq 153 : Kmu ECC IrqHandler
        DCD   Tim0_Ch_IrqHandler             ; irq 154 : Tim0 channel IrqHandler
        DCD   Tim0_Fault_IrqHandler          ; irq 155 : Tim0 fault IrqHandler
        DCD   Tim0_Overflow_IrqHandler       ; irq 156 : Tim0 overflow IrqHandler
        DCD   Tim0_Rlfl_IrqHandler           ; irq 157 : Tim0 reload IrqHandler
        DCD   Tim1_Ch_IrqHandler             ; irq 158 : Tim1 channel IrqHandler
        DCD   Tim1_Fault_IrqHandler          ; irq 159 : Tim1 fault IrqHandler
        DCD   Tim1_Overflow_IrqHandler       ; irq 160 : Tim1 overflow IrqHandler
        DCD   Tim1_Rlfl_IrqHandler           ; irq 161 : Tim1 reload IrqHandler
        DCD   Tim2_Ch_IrqHandler             ; irq 162 : Tim2 channel IrqHandler
        DCD   Tim2_Fault_IrqHandler          ; irq 163 : Tim2 fault IrqHandler
        DCD   Tim2_Overflow_IrqHandler       ; irq 164 : Tim2 overflow IrqHandler
        DCD   Tim2_Rlfl_IrqHandler           ; irq 165 : Tim2 reload IrqHandler
        DCD   Reserved166_IrqHandler         ; irq 166 : Reserved166 IRQHandler
        DCD   Reserved167_IrqHandler         ; irq 167 : Reserved167 IRQHandler
        DCD   Reserved168_IrqHandler         ; irq 168 : Reserved168 IRQHandler
        DCD   Reserved169_IrqHandler         ; irq 169 : Reserved169 IRQHandler
        DCD   Tdg0_Tco_IrqHandler            ; irq 170 : Tdg0 channel IrqHandler
        DCD   Tdg0_Err_IrqHandler            ; irq 171 : Tdg0 error IrqHandler
        DCD   Reserved172_IrqHandler         ; irq 172 : Reserved172 IRQHandler
        DCD   Reserved173_IrqHandler         ; irq 173 : Reserved173 IRQHandler
        DCD   Reserved174_IrqHandler         ; irq 174 : Reserved174 IRQHandler
        DCD   Reserved175_IrqHandler         ; irq 175 : Reserved175 IRQHandler
        DCD   PortA_IrqHandler               ; irq 176 : PortA IrqHandler
        DCD   PortB_IrqHandler               ; irq 177 : PortB IrqHandler
        DCD   PortC_IrqHandler               ; irq 178 : PortC IrqHandler
        DCD   PortD_IrqHandler               ; irq 179 : PortD IrqHandler
        DCD   PortE_IrqHandler               ; irq 180 : PortE IrqHandler
        DCD   Stim_Ch0_IrqHandler            ; irq 181 : Stim channel 0 IrqHandler
        DCD   Rtc_Alarm_IrqHandler           ; irq 182 : RTC alarm IrqHandler
        DCD   Rtc_Second_IrqHandler          ; irq 183 : RTC second IrqHandler
        DCD   Aes_IrqHandler                 ; irq 184 : AES IrqHandler
        DCD   Trng_IrqHandler                ; irq 185 : TRNG IrqHandler
        DCD   Cmu0_IrqHandler                ; irq 186 : CMU0 IrqHandler
        DCD   Cmu1_IrqHandler                ; irq 187 : CMU1 IrqHandler
        DCD   Cmu2_IrqHandler                ; irq 188 : CMU2 IrqHandler
        DCD   Seru_ParityErr_IrqHandler      ; irq 189 : Seru parity error IrqHandler
        DCD   Seru_ChErr_IrqHandler          ; irq 190 : Seru channel error IrqHandler
        DCD   Scc_IrqHandler                 ; irq 191 : SCC IrqHandler
        DCD   Reserved192_IrqHandler         ; irq 192 : Reserved192 IRQHandler
        DCD   Reserved193_IrqHandler         ; irq 193 : Reserved193 IRQHandler
        DCD   Reserved194_IrqHandler         ; irq 194 : Reserved194 IRQHandler
        DCD   Reserved195_IrqHandler         ; irq 195 : Reserved195 IRQHandler
        DCD   Reserved196_IrqHandler         ; irq 196 : Reserved196 IRQHandler
        DCD   Reserved197_IrqHandler         ; irq 197 : Reserved197 IRQHandler
        DCD   Reserved198_IrqHandler         ; irq 198 : Reserved198 IRQHandler
        DCD   Reserved199_IrqHandler         ; irq 199 : Reserved199 IRQHandler
        DCD   Adc0_IrqHandler                ; irq 200 : ADC0 IrqHandler
        DCD   Reserved201_IrqHandler         ; irq 201 : Reserved201 IRQHandler
        DCD   Reserved202_IrqHandler         ; irq 202 : Reserved202 IRQHandler
        DCD   Scm_FpuErr_IrqHandler             ; irq 203 : FPU error IrqHandler
        DCD   Scm_CacheErr_IrqHandler           ; irq 204 : Cache error IrqHandler
        DCD   Hmac_IrqHandler                ; irq 205 : HMAC IrqHandler
        DCD   Reserved206_IrqHandler         ; irq 206 : Reserved206 IRQHandler
        DCD   Reserved207_IrqHandler         ; irq 207 : Reserved207 IRQHandler
        DCD   Reserved208_IrqHandler         ; irq 208 : Reserved208 IRQHandler
        DCD   Reserved209_IrqHandler         ; irq 209 : Reserved209 IRQHandler
        DCD   Reserved210_IrqHandler         ; irq 210 : Reserved210 IRQHandler
        DCD   Ctim_Overflow_IrqHandler       ; irq 211 : Ctim timer overflow IrqHandler
        DCD   Ctim_Recf_IrqHandler           ; irq 212 : Ctim rising edge capture IrqHandler
        DCD   Ctim_Fecf_IrqHandler           ; irq 213 : Ctim falling edge capture IrqHandler
        DCD   Reserved214_IrqHandler         ; irq 214 : Reserved214 IRQHandler
        DCD   Pkc_IrqHandler                 ; irq 215 : PKC IrqHandler
        DCD   Pkc_Ecc_IrqHandler             ; irq 216 : PKC ECC IrqHandler
        DCD   Stim_Ch1_IrqHandler            ; irq 217 : Stim channel 1 IrqHandler
        DCD   Stim_Ch2_IrqHandler            ; irq 218 : Stim channel 2 IrqHandler
        DCD   Stim_Ch3_IrqHandler            ; irq 219 : Stim channel 3 IrqHandler
        DCD   Cmu3_IrqHandler                ; irq 220 : CMU3 IrqHandler
        DCD   Reserved221_IrqHandler         ; irq 221 : Reserved221 IRQHandler
        DCD   Reserved222_IrqHandler         ; irq 222 : Reserved222 IRQHandler
        DCD   Reserved223_IrqHandler         ; irq 223 : Reserved223 IRQHandler
        DCD   Reserved224_IrqHandler         ; irq 224 : Reserved224 IRQHandler
        DCD   Reserved225_IrqHandler         ; irq 225 : Reserved225 IRQHandler
        DCD   Reserved226_IrqHandler         ; irq 226 : Reserved226 IRQHandler
        DCD   Reserved227_IrqHandler         ; irq 227 : Reserved227 IRQHandler
        DCD   Reserved228_IrqHandler         ; irq 228 : Reserved228 IRQHandler
        DCD   Reserved229_IrqHandler         ; irq 229 : Reserved229 IRQHandler
        DCD   Reserved230_IrqHandler         ; irq 230 : Reserved230 IRQHandler
        DCD   Reserved231_IrqHandler         ; irq 231 : Reserved231 IRQHandler
        DCD   Reserved232_IrqHandler         ; irq 232 : Reserved232 IRQHandler
        DCD   Reserved233_IrqHandler         ; irq 233 : Reserved233 IRQHandler
        DCD   Reserved234_IrqHandler         ; irq 234 : Reserved234 IRQHandler
        DCD   Reserved235_IrqHandler         ; irq 235 : Reserved235 IRQHandler
        DCD   Reserved236_IrqHandler         ; irq 236 : Reserved236 IRQHandler
        DCD   Reserved237_IrqHandler         ; irq 237 : Reserved237 IRQHandler
        DCD   Reserved238_IrqHandler         ; irq 238 : Reserved238 IRQHandler
        DCD   Reserved239_IrqHandler         ; irq 239 : Reserved239 IRQHandler

__Vectors_End


__Vectors_Size  EQU   __Vectors_End - __vector_table


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Default interrupt handlers.
;;
        THUMB

        PUBWEAK Reset_Handler
        SECTION .text:CODE:REORDER:NOROOT(2)
Reset_Handler
        CPSID   I               ; Mask interrupts
        ;; Init the registers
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

        ; vector table relocation
        LDR     R0, =0xE000ED08
        LDR     R1, =__vector_table
        STR     R1, [R0]

        ; Unlock PMU
        LDR     R0, =0x4007D000
        LDR     R1, =0x94730000
        STR     R1, [R0]

        ; Enable PMU LVD in active/low power mode
        LDR     R0, =0x4007D010
        LDR     R1, =0x3
        LDR     R2, [R0]
        LDR     R3, =0x001201C0
        BIC     R2, R2, R3
        ORRS    R1, R1, R2
        STR     R1, [R0]

        ; Lock PMU
        LDR     R0, =0x4007D000
        LDR     R1, =0x80000000
        STR     R1, [R0]

#ifndef START_FROM_SRAM
        ;Enable RAM Init
        LDR     R1, =0x40048028
        LDR     R2, [R1]
        LDR     R3, =0x8
        ORRS    R2, R2, R3
        STR     R2, [R1]
        
        ;Unlock SCM_RAM_INIT
        LDR     R1, =0x4004802C
        LDR     R2, =0x5B000000
        STR     R2, [R1]

        ;Trigger SRAML/SRAMU Init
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

SRAM_TRIGGER_DONE:
        ;Wait SRAML/SRAMU  Trigger done
        LDR     R2, [R1]
        LDR     R3, =0x30000
        ANDS    R2, R3
        CMP     R2, R3
        BNE     SRAM_TRIGGER_DONE

        ;Clear SRAML/SRAMU Trigger
        LDR     R2, [R1]
        LDR     R3, =0x3
        BICS    R2, R2, R3
        STR     R2, [R1]

        ;Lock SCM_RAM_INIT
        LDR     R1, =0x4004802C
        LDR     R2, =0x3C000000
        STR     R2, [R1]

        ;Disable RAM Init
        LDR     R1, =0x40048028
        LDR     R2, [R1]
        LDR     R3, =0x8
        BICS    R2, R2, R3
        STR     R2, [R1]
#endif
        ;; Initialize the stack pointer
        LDR     R0, =sfe(CSTACK)
        MOV     R13,R0

        CPSIE   I               ; Unmask interrupts

        LDR     R0, =__iar_program_start
        BX      R0

JumpToSelf
        B   JumpToSelf

        PUBWEAK NMI_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
NMI_Handler
        B .

        PUBWEAK HardFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
HardFault_Handler
        B .

        PUBWEAK MemManageFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
MemManageFault_Handler
        B .

        PUBWEAK BusFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
BusFault_Handler
        B .

        PUBWEAK UsageFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
UsageFault_Handler
        B .

        PUBWEAK SVC_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
SVC_Handler
        B .

        PUBWEAK DebugMonitor_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
DebugMonitor_Handler
        B .

        PUBWEAK PendSV_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
PendSV_Handler
        B .

        PUBWEAK SysTick_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
SysTick_Handler
        B .

        PUBWEAK Dma_Ch0_IrqHandler
        PUBWEAK Dma_Ch0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch0_IrqHandler
        LDR     R0, =Dma_Ch0_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch1_IrqHandler
        PUBWEAK Dma_Ch1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch1_IrqHandler
        LDR     R0, =Dma_Ch1_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch2_IrqHandler
        PUBWEAK Dma_Ch2_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch2_IrqHandler
        LDR     R0, =Dma_Ch2_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch3_IrqHandler
        PUBWEAK Dma_Ch3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch3_IrqHandler
        LDR     R0, =Dma_Ch3_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved4_IrqHandler
        PUBWEAK Reserved5_IrqHandler
        PUBWEAK Reserved6_IrqHandler
        PUBWEAK Reserved7_IrqHandler
        PUBWEAK Reserved8_IrqHandler
        PUBWEAK Reserved9_IrqHandler
        PUBWEAK Reserved10_IrqHandler
        PUBWEAK Reserved11_IrqHandler
        PUBWEAK Reserved12_IrqHandler
        PUBWEAK Reserved13_IrqHandler
        PUBWEAK Reserved14_IrqHandler
        PUBWEAK Reserved15_IrqHandler
        PUBWEAK Dma_Err_IrqHandler
        PUBWEAK Dma_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Err_IrqHandler
        LDR     R0, =Dma_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Dflash_CmdComplete_IrqHandler
        PUBWEAK Dflash_CmdComplete_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dflash_CmdComplete_IrqHandler
        LDR     R0, =Dflash_CmdComplete_DriverIrqHandler
        BX      R0

        PUBWEAK Dflash_Ecc_IrqHandler
        PUBWEAK Dflash_Ecc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dflash_Ecc_IrqHandler
        LDR     R0, =Dflash_Ecc_DriverIrqHandler
        BX      R0

        PUBWEAK Pmu_IrqHandler
        PUBWEAK Pmu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Pmu_IrqHandler
        LDR     R0, =Pmu_DriverIrqHandler
        BX      R0

        PUBWEAK Wdog_IrqHandler
        PUBWEAK Wdog_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Wdog_IrqHandler
        LDR     R0, =Wdog_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved21_IrqHandler
        PUBWEAK Srmc_IrqHandler
        PUBWEAK Srmc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Srmc_IrqHandler
        LDR     R0, =Srmc_DriverIrqHandler
        BX      R0

        PUBWEAK I2c0_IrqHandler
        PUBWEAK I2c0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
I2c0_IrqHandler
        LDR     R0, =I2c0_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved24_IrqHandler
        PUBWEAK Spi0_Txae_IrqHandler
        PUBWEAK Spi0_Txae_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi0_Txae_IrqHandler
        LDR     R0, =Spi0_Txae_DriverIrqHandler
        BX      R0

        PUBWEAK Spi0_Txo_IrqHandler
        PUBWEAK Spi0_Txo_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi0_Txo_IrqHandler
        LDR     R0, =Spi0_Txo_DriverIrqHandler
        BX      R0

        PUBWEAK Spi0_Rxaf_IrqHandler
        PUBWEAK Spi0_Rxaf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi0_Rxaf_IrqHandler
        LDR     R0, =Spi0_Rxaf_DriverIrqHandler
        BX      R0

        PUBWEAK Spi0_Rxu_IrqHandler
        PUBWEAK Spi0_Rxu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi0_Rxu_IrqHandler
        LDR     R0, =Spi0_Rxu_DriverIrqHandler
        BX      R0

        PUBWEAK Spi0_Eoj_IrqHandler
        PUBWEAK Spi0_Eoj_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi0_Eoj_IrqHandler
        LDR     R0, =Spi0_Eoj_DriverIrqHandler
        BX      R0

        PUBWEAK Spi0_Err_IrqHandler
        PUBWEAK Spi0_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi0_Err_IrqHandler
        LDR     R0, =Spi0_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Spi1_Txae_IrqHandler
        PUBWEAK Spi1_Txae_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi1_Txae_IrqHandler
        LDR     R0, =Spi1_Txae_DriverIrqHandler
        BX      R0

        PUBWEAK Spi1_Txo_IrqHandler
        PUBWEAK Spi1_Txo_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi1_Txo_IrqHandler
        LDR     R0, =Spi1_Txo_DriverIrqHandler
        BX      R0

        PUBWEAK Spi1_Rxaf_IrqHandler
        PUBWEAK Spi1_Rxaf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi1_Rxaf_IrqHandler
        LDR     R0, =Spi1_Rxaf_DriverIrqHandler
        BX      R0

        PUBWEAK Spi1_Rxu_IrqHandler
        PUBWEAK Spi1_Rxu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi1_Rxu_IrqHandler
        LDR     R0, =Spi1_Rxu_DriverIrqHandler
        BX      R0

        PUBWEAK Spi1_Eoj_IrqHandler
        PUBWEAK Spi1_Eoj_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi1_Eoj_IrqHandler
        LDR     R0, =Spi1_Eoj_DriverIrqHandler
        BX      R0

        PUBWEAK Spi1_Err_IrqHandler
        PUBWEAK Spi1_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi1_Err_IrqHandler
        LDR     R0, =Spi1_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved37_IrqHandler
        PUBWEAK Reserved38_IrqHandler
        PUBWEAK Reserved39_IrqHandler
        PUBWEAK Reserved40_IrqHandler
        PUBWEAK Reserved41_IrqHandler
        PUBWEAK Reserved42_IrqHandler
        PUBWEAK Reserved43_IrqHandler
        PUBWEAK Reserved44_IrqHandler
        PUBWEAK Reserved45_IrqHandler
        PUBWEAK Reserved46_IrqHandler
        PUBWEAK Reserved47_IrqHandler
        PUBWEAK Reserved48_IrqHandler
        PUBWEAK Uart0_IrqHandler
        PUBWEAK Uart0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Uart0_IrqHandler
        LDR     R0, =Uart0_DriverIrqHandler
        BX      R0

        PUBWEAK Uart1_IrqHandler
        PUBWEAK Uart1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Uart1_IrqHandler
        LDR     R0, =Uart1_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved51_IrqHandler
        PUBWEAK Reserved52_IrqHandler
        PUBWEAK Reserved53_IrqHandler
        PUBWEAK Reserved54_IrqHandler
        PUBWEAK Pflash_CmdComplete_IrqHandler
        PUBWEAK Pflash_CmdComplete_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Pflash_CmdComplete_IrqHandler
        LDR     R0, =Pflash_CmdComplete_DriverIrqHandler
        BX      R0

        PUBWEAK Pflash_Ecc_IrqHandler
        PUBWEAK Pflash_Ecc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Pflash_Ecc_IrqHandler
        LDR     R0, =Pflash_Ecc_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Erf_IrqHandler
        PUBWEAK Can0_Erf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Erf_IrqHandler
        LDR     R0, =Can0_Erf_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_BusOff_IrqHandler
        PUBWEAK Can0_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_BusOff_IrqHandler
        LDR     R0, =Can0_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Err_IrqHandler
        PUBWEAK Can0_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Err_IrqHandler
        LDR     R0, =Can0_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_PnWake_IrqHandler
        PUBWEAK Can0_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_PnWake_IrqHandler
        LDR     R0, =Can0_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb0_IrqHandler
        PUBWEAK Can0_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb0_IrqHandler
        LDR     R0, =Can0_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb1_IrqHandler
        PUBWEAK Can0_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb1_IrqHandler
        LDR     R0, =Can0_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb2To3_IrqHandler
        PUBWEAK Can0_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb2To3_IrqHandler
        LDR     R0, =Can0_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb4To7_IrqHandler
        PUBWEAK Can0_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb4To7_IrqHandler
        LDR     R0, =Can0_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb8To15_IrqHandler
        PUBWEAK Can0_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb8To15_IrqHandler
        LDR     R0, =Can0_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb16To31_IrqHandler
        PUBWEAK Can0_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb16To31_IrqHandler
        LDR     R0, =Can0_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb32To47_IrqHandler
        PUBWEAK Can0_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb32To47_IrqHandler
        LDR     R0, =Can0_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb48To63_IrqHandler
        PUBWEAK Can0_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb48To63_IrqHandler
        LDR     R0, =Can0_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb64To95_IrqHandler
        PUBWEAK Can0_Mb64To95_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb64To95_IrqHandler
        LDR     R0, =Can0_Mb64To95_DriverIrqHandler
        BX      R0

        PUBWEAK Can0_Mb96To127_IrqHandler
        PUBWEAK Can0_Mb96To127_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can0_Mb96To127_IrqHandler
        LDR     R0, =Can0_Mb96To127_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Erf_IrqHandler
        PUBWEAK Can1_Erf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Erf_IrqHandler
        LDR     R0, =Can1_Erf_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_BusOff_IrqHandler
        PUBWEAK Can1_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_BusOff_IrqHandler
        LDR     R0, =Can1_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Err_IrqHandler
        PUBWEAK Can1_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Err_IrqHandler
        LDR     R0, =Can1_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_PnWake_IrqHandler
        PUBWEAK Can1_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_PnWake_IrqHandler
        LDR     R0, =Can1_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb0_IrqHandler
        PUBWEAK Can1_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb0_IrqHandler
        LDR     R0, =Can1_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb1_IrqHandler
        PUBWEAK Can1_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb1_IrqHandler
        LDR     R0, =Can1_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb2To3_IrqHandler
        PUBWEAK Can1_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb2To3_IrqHandler
        LDR     R0, =Can1_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb4To7_IrqHandler
        PUBWEAK Can1_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb4To7_IrqHandler
        LDR     R0, =Can1_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb8To15_IrqHandler
        PUBWEAK Can1_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb8To15_IrqHandler
        LDR     R0, =Can1_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb16To31_IrqHandler
        PUBWEAK Can1_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb16To31_IrqHandler
        LDR     R0, =Can1_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb32To47_IrqHandler
        PUBWEAK Can1_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb32To47_IrqHandler
        LDR     R0, =Can1_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb48To63_IrqHandler
        PUBWEAK Can1_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb48To63_IrqHandler
        LDR     R0, =Can1_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb64To95_IrqHandler
        PUBWEAK Can1_Mb64To95_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb64To95_IrqHandler
        LDR     R0, =Can1_Mb64To95_DriverIrqHandler
        BX      R0

        PUBWEAK Can1_Mb96To127_IrqHandler
        PUBWEAK Can1_Mb96To127_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can1_Mb96To127_IrqHandler
        LDR     R0, =Can1_Mb96To127_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved85_IrqHandler
        PUBWEAK Reserved86_IrqHandler
        PUBWEAK Reserved87_IrqHandler
        PUBWEAK Reserved88_IrqHandler
        PUBWEAK Reserved89_IrqHandler
        PUBWEAK Reserved90_IrqHandler
        PUBWEAK Reserved91_IrqHandler
        PUBWEAK Reserved92_IrqHandler
        PUBWEAK Reserved93_IrqHandler
        PUBWEAK Reserved94_IrqHandler
        PUBWEAK Reserved95_IrqHandler
        PUBWEAK Reserved96_IrqHandler
        PUBWEAK Reserved97_IrqHandler
        PUBWEAK Reserved98_IrqHandler
        PUBWEAK Reserved99_IrqHandler
        PUBWEAK Reserved100_IrqHandler
        PUBWEAK Reserved101_IrqHandler
        PUBWEAK Reserved102_IrqHandler
        PUBWEAK Reserved103_IrqHandler
        PUBWEAK Reserved104_IrqHandler
        PUBWEAK Reserved105_IrqHandler
        PUBWEAK Reserved106_IrqHandler
        PUBWEAK Reserved107_IrqHandler
        PUBWEAK Reserved108_IrqHandler
        PUBWEAK Reserved109_IrqHandler
        PUBWEAK Reserved110_IrqHandler
        PUBWEAK Reserved111_IrqHandler
        PUBWEAK Reserved112_IrqHandler
        PUBWEAK Reserved113_IrqHandler
        PUBWEAK Reserved114_IrqHandler
        PUBWEAK Reserved115_IrqHandler
        PUBWEAK Reserved116_IrqHandler
        PUBWEAK Reserved117_IrqHandler
        PUBWEAK Reserved118_IrqHandler
        PUBWEAK Reserved119_IrqHandler
        PUBWEAK Reserved120_IrqHandler
        PUBWEAK Reserved121_IrqHandler
        PUBWEAK Reserved122_IrqHandler
        PUBWEAK Reserved123_IrqHandler
        PUBWEAK Reserved124_IrqHandler
        PUBWEAK Reserved125_IrqHandler
        PUBWEAK Reserved126_IrqHandler
        PUBWEAK Reserved127_IrqHandler
        PUBWEAK Reserved128_IrqHandler
        PUBWEAK Reserved129_IrqHandler
        PUBWEAK Reserved130_IrqHandler
        PUBWEAK Reserved131_IrqHandler
        PUBWEAK Reserved132_IrqHandler
        PUBWEAK Reserved133_IrqHandler
        PUBWEAK Reserved134_IrqHandler
        PUBWEAK Reserved135_IrqHandler
        PUBWEAK Reserved136_IrqHandler
        PUBWEAK Reserved137_IrqHandler
        PUBWEAK Reserved138_IrqHandler
        PUBWEAK Reserved139_IrqHandler
        PUBWEAK Reserved140_IrqHandler
        PUBWEAK Reserved141_IrqHandler
        PUBWEAK Reserved142_IrqHandler
        PUBWEAK Reserved143_IrqHandler
        PUBWEAK Reserved144_IrqHandler
        PUBWEAK Reserved145_IrqHandler
        PUBWEAK Reserved146_IrqHandler
        PUBWEAK Reserved147_IrqHandler
        PUBWEAK Reserved148_IrqHandler
        PUBWEAK Reserved149_IrqHandler
        PUBWEAK Reserved150_IrqHandler
        PUBWEAK Reserved151_IrqHandler
        PUBWEAK Kmu_IrqHandler
        PUBWEAK Kmu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Kmu_IrqHandler
        LDR     R0, =Kmu_DriverIrqHandler
        BX      R0

        PUBWEAK Kmu_Ecc_IrqHandler
        PUBWEAK Kmu_Ecc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Kmu_Ecc_IrqHandler
        LDR     R0, =Kmu_Ecc_DriverIrqHandler
        BX      R0

        PUBWEAK Tim0_Ch_IrqHandler
        PUBWEAK Tim0_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim0_Ch_IrqHandler
        LDR     R0, =Tim0_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Tim0_Fault_IrqHandler
        PUBWEAK Tim0_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim0_Fault_IrqHandler
        LDR     R0, =Tim0_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Tim0_Overflow_IrqHandler
        PUBWEAK Tim0_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim0_Overflow_IrqHandler
        LDR     R0, =Tim0_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Tim0_Rlfl_IrqHandler
        PUBWEAK Tim0_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim0_Rlfl_IrqHandler
        LDR     R0, =Tim0_Rlfl_DriverIrqHandler
        BX      R0

        PUBWEAK Tim1_Ch_IrqHandler
        PUBWEAK Tim1_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim1_Ch_IrqHandler
        LDR     R0, =Tim1_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Tim1_Fault_IrqHandler
        PUBWEAK Tim1_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim1_Fault_IrqHandler
        LDR     R0, =Tim1_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Tim1_Overflow_IrqHandler
        PUBWEAK Tim1_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim1_Overflow_IrqHandler
        LDR     R0, =Tim1_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Tim1_Rlfl_IrqHandler
        PUBWEAK Tim1_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim1_Rlfl_IrqHandler
        LDR     R0, =Tim1_Rlfl_DriverIrqHandler
        BX      R0

        PUBWEAK Tim2_Ch_IrqHandler
        PUBWEAK Tim2_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim2_Ch_IrqHandler
        LDR     R0, =Tim2_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Tim2_Fault_IrqHandler
        PUBWEAK Tim2_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim2_Fault_IrqHandler
        LDR     R0, =Tim2_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Tim2_Overflow_IrqHandler
        PUBWEAK Tim2_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim2_Overflow_IrqHandler
        LDR     R0, =Tim2_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Tim2_Rlfl_IrqHandler
        PUBWEAK Tim2_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim2_Rlfl_IrqHandler
        LDR     R0, =Tim2_Rlfl_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved166_IrqHandler
        PUBWEAK Reserved167_IrqHandler
        PUBWEAK Reserved168_IrqHandler
        PUBWEAK Reserved169_IrqHandler
        PUBWEAK Tdg0_Tco_IrqHandler
        PUBWEAK Tdg0_Tco_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tdg0_Tco_IrqHandler
        LDR     R0, =Tdg0_Tco_DriverIrqHandler
        BX      R0

        PUBWEAK Tdg0_Err_IrqHandler
        PUBWEAK Tdg0_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tdg0_Err_IrqHandler
        LDR     R0, =Tdg0_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved172_IrqHandler
        PUBWEAK Reserved173_IrqHandler
        PUBWEAK Reserved174_IrqHandler
        PUBWEAK Reserved175_IrqHandler
        PUBWEAK PortA_IrqHandler
        PUBWEAK PortA_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
PortA_IrqHandler
        LDR     R0, =PortA_DriverIrqHandler
        BX      R0

        PUBWEAK PortB_IrqHandler
        PUBWEAK PortB_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
PortB_IrqHandler
        LDR     R0, =PortB_DriverIrqHandler
        BX      R0

        PUBWEAK PortC_IrqHandler
        PUBWEAK PortC_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
PortC_IrqHandler
        LDR     R0, =PortC_DriverIrqHandler
        BX      R0

        PUBWEAK PortD_IrqHandler
        PUBWEAK PortD_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
PortD_IrqHandler
        LDR     R0, =PortD_DriverIrqHandler
        BX      R0

        PUBWEAK PortE_IrqHandler
        PUBWEAK PortE_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
PortE_IrqHandler
        LDR     R0, =PortE_DriverIrqHandler
        BX      R0

        PUBWEAK Stim_Ch0_IrqHandler
        PUBWEAK Stim_Ch0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Stim_Ch0_IrqHandler
        LDR     R0, =Stim_Ch0_DriverIrqHandler
        BX      R0

        PUBWEAK Rtc_Alarm_IrqHandler
        PUBWEAK Rtc_Alarm_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Rtc_Alarm_IrqHandler
        LDR     R0, =Rtc_Alarm_DriverIrqHandler
        BX      R0

        PUBWEAK Rtc_Second_IrqHandler
        PUBWEAK Rtc_Second_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Rtc_Second_IrqHandler
        LDR     R0, =Rtc_Second_DriverIrqHandler
        BX      R0

        PUBWEAK Aes_IrqHandler
        PUBWEAK Aes_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Aes_IrqHandler
        LDR     R0, =Aes_DriverIrqHandler
        BX      R0

        PUBWEAK Trng_IrqHandler
        PUBWEAK Trng_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Trng_IrqHandler
        LDR     R0, =Trng_DriverIrqHandler
        BX      R0

        PUBWEAK Cmu0_IrqHandler
        PUBWEAK Cmu0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Cmu0_IrqHandler
        LDR     R0, =Cmu0_DriverIrqHandler
        BX      R0

        PUBWEAK Cmu1_IrqHandler
        PUBWEAK Cmu1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Cmu1_IrqHandler
        LDR     R0, =Cmu1_DriverIrqHandler
        BX      R0

        PUBWEAK Cmu2_IrqHandler
        PUBWEAK Cmu2_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Cmu2_IrqHandler
        LDR     R0, =Cmu2_DriverIrqHandler
        BX      R0

        PUBWEAK Seru_ParityErr_IrqHandler
        PUBWEAK Seru_ParityErr_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Seru_ParityErr_IrqHandler
        LDR     R0, =Seru_ParityErr_DriverIrqHandler
        BX      R0

        PUBWEAK Seru_ChErr_IrqHandler
        PUBWEAK Seru_ChErr_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Seru_ChErr_IrqHandler
        LDR     R0, =Seru_ChErr_DriverIrqHandler
        BX      R0

        PUBWEAK Scc_IrqHandler
        PUBWEAK Scc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Scc_IrqHandler
        LDR     R0, =Scc_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved192_IrqHandler
        PUBWEAK Reserved193_IrqHandler
        PUBWEAK Reserved194_IrqHandler
        PUBWEAK Reserved195_IrqHandler
        PUBWEAK Reserved196_IrqHandler
        PUBWEAK Reserved197_IrqHandler
        PUBWEAK Reserved198_IrqHandler
        PUBWEAK Reserved199_IrqHandler
        PUBWEAK Adc0_IrqHandler
        PUBWEAK Adc0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Adc0_IrqHandler
        LDR     R0, =Adc0_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved201_IrqHandler
        PUBWEAK Reserved202_IrqHandler
        PUBWEAK Scm_FpuErr_IrqHandler
        PUBWEAK Scm_FpuErr_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Scm_FpuErr_IrqHandler
        LDR     R0, =Scm_FpuErr_DriverIrqHandler
        BX      R0

        PUBWEAK Scm_CacheErr_IrqHandler
        PUBWEAK Scm_CacheErr_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Scm_CacheErr_IrqHandler
        LDR     R0, =Scm_CacheErr_DriverIrqHandler
        BX      R0

        PUBWEAK Hmac_IrqHandler
        PUBWEAK Hmac_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Hmac_IrqHandler
        LDR     R0, =Hmac_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved206_IrqHandler
        PUBWEAK Reserved207_IrqHandler
        PUBWEAK Reserved208_IrqHandler
        PUBWEAK Reserved209_IrqHandler
        PUBWEAK Reserved210_IrqHandler
        PUBWEAK Ctim_Overflow_IrqHandler
        PUBWEAK Ctim_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Ctim_Overflow_IrqHandler
        LDR     R0, =Ctim_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Ctim_Recf_IrqHandler
        PUBWEAK Ctim_Recf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Ctim_Recf_IrqHandler
        LDR     R0, =Ctim_Recf_DriverIrqHandler
        BX      R0

        PUBWEAK Ctim_Fecf_IrqHandler
        PUBWEAK Ctim_Fecf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Ctim_Fecf_IrqHandler
        LDR     R0, =Ctim_Fecf_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved214_IrqHandler
        PUBWEAK Pkc_IrqHandler
        PUBWEAK Pkc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Pkc_IrqHandler
        LDR     R0, =Pkc_DriverIrqHandler
        BX      R0

        PUBWEAK Pkc_Ecc_IrqHandler
        PUBWEAK Pkc_Ecc_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Pkc_Ecc_IrqHandler
        LDR     R0, =Pkc_Ecc_DriverIrqHandler
        BX      R0

        PUBWEAK Stim_Ch1_IrqHandler
        PUBWEAK Stim_Ch1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Stim_Ch1_IrqHandler
        LDR     R0, =Stim_Ch1_DriverIrqHandler
        BX      R0

        PUBWEAK Stim_Ch2_IrqHandler
        PUBWEAK Stim_Ch2_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Stim_Ch2_IrqHandler
        LDR     R0, =Stim_Ch2_DriverIrqHandler
        BX      R0

        PUBWEAK Stim_Ch3_IrqHandler
        PUBWEAK Stim_Ch3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Stim_Ch3_IrqHandler
        LDR     R0, =Stim_Ch3_DriverIrqHandler
        BX      R0

        PUBWEAK Cmu3_IrqHandler
        PUBWEAK Cmu3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Cmu3_IrqHandler
        LDR     R0, =Cmu3_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved221_IrqHandler
        PUBWEAK Reserved222_IrqHandler
        PUBWEAK Reserved223_IrqHandler
        PUBWEAK Reserved224_IrqHandler
        PUBWEAK Reserved225_IrqHandler
        PUBWEAK Reserved226_IrqHandler
        PUBWEAK Reserved227_IrqHandler
        PUBWEAK Reserved228_IrqHandler
        PUBWEAK Reserved229_IrqHandler
        PUBWEAK Reserved230_IrqHandler
        PUBWEAK Reserved231_IrqHandler
        PUBWEAK Reserved232_IrqHandler
        PUBWEAK Reserved233_IrqHandler
        PUBWEAK Reserved234_IrqHandler
        PUBWEAK Reserved235_IrqHandler
        PUBWEAK Reserved236_IrqHandler
        PUBWEAK Reserved237_IrqHandler
        PUBWEAK Reserved238_IrqHandler
        PUBWEAK Reserved239_IrqHandler
        PUBWEAK DefaultISR
        SECTION .text:CODE:REORDER:NOROOT(1)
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
DefaultISR
        B DefaultISR
        END
