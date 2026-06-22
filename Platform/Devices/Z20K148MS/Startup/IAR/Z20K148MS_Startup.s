; ---------------------------------------------------------------------------
; @file      : Z20K148MS_startup.s
; @brief     : Z20K148MS startup and Vector Table Source File for IAR.
;              - Platform: Z20K148MS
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
        DCD   Dma_Ch4_IrqHandler             ; irq 4 : Dma channel 4 transfer complete IrqHandler
        DCD   Dma_Ch5_IrqHandler             ; irq 5 : Dma channel 5 transfer complete IrqHandler
        DCD   Dma_Ch6_IrqHandler             ; irq 6 : Dma channel 6 transfer complete IrqHandler
        DCD   Dma_Ch7_IrqHandler             ; irq 7 : Dma channel 7 transfer complete IrqHandler
        DCD   Dma_Ch8_IrqHandler             ; irq 8 : Dma channel 8 transfer complete IrqHandler
        DCD   Dma_Ch9_IrqHandler             ; irq 9 : Dma channel 9 transfer complete IrqHandler
        DCD   Dma_Ch10_IrqHandler            ; irq 10 : Dma channel 10 transfer complete IrqHandler
        DCD   Dma_Ch11_IrqHandler            ; irq 11 : Dma channel 11 transfer complete IrqHandler 
        DCD   Dma_Ch12_IrqHandler            ; irq 12 : Dma channel 12 transfer complete IrqHandler
        DCD   Dma_Ch13_IrqHandler            ; irq 13 : Dma channel 13 transfer complete IrqHandler
        DCD   Dma_Ch14_IrqHandler            ; irq 14 : Dma channel 14 transfer complete IrqHandler
        DCD   Dma_Ch15_IrqHandler            ; irq 15 : Dma channel 15 transfer complete IrqHandler
        DCD   Dma_Err_IrqHandler             ; irq 16 : Dma channel 0-15 error IrqHandler
        DCD   Dflash_CmdComplete_IrqHandler  ; irq 17 : DFLASH COMMAND COMPLETE INTERRUPT
        DCD   Dflash_Ecc_IrqHandler          ; irq 18 : Data multi-bit or single-bit ECC IrqHandler
        DCD   Pmu_IrqHandler                 ; irq 19 : PMU IrqHandler
        DCD   Wdog_IrqHandler                ; irq 20 : watchdog IrqHandler
        DCD   Ewdt_IrqHandler                ; irq 21 : external watchdog monitor IrqHandler
        DCD   Srmc_IrqHandler                ; irq 22 : system reset and mode control IrqHandler
        DCD   I2c0_IrqHandler                ; irq 23 : I2C 0 IrqHandler
        DCD   I2c1_IrqHandler                ; irq 24 : I2C 1 IrqHandler
        DCD   Spi0_Txae_IrqHandler           ; irq 25 : Spi 0 TXAE IrqHandler
        DCD   Spi0_Txo_IrqHandler            ; irq 26 : Spi 0 TXO IrqHandler
        DCD   Spi0_Rxaf_IrqHandler           ; irq 27 : Spi 0 RXAF IrqHandler
        DCD   Spi0_Rxu_IrqHandler            ; irq 28 : Spi 0 RXU IrqHandler
        DCD   Spi0_Eoj_IrqHandler            ; irq 29 : Spi 0 EOJ IrqHandler
        DCD   Spi0_Err_IrqHandler            ; irq 30 : Spi 0 ERR IrqHandler
        DCD   Spi1_Txae_IrqHandler           ; irq 31 : Spi 1 TXAE IrqHandler
        DCD   Spi1_Txo_IrqHandler            ; irq 32 : Spi 1 TXO IrqHandler
        DCD   Spi1_Rxaf_IrqHandler           ; irq 33 : Spi 1 RXAF IrqHandler
        DCD   Spi1_Rxu_IrqHandler            ; irq 34 : Spi 1 RXU IrqHandler
        DCD   Spi1_Eoj_IrqHandler            ; irq 35 : Spi 1 EOJ IrqHandler
        DCD   Spi1_Err_IrqHandler            ; irq 36 : Spi 1 ERR IrqHandler
        DCD   Spi2_Txae_IrqHandler           ; irq 37 : Spi 2 TXAE IrqHandler
        DCD   Spi2_Txo_IrqHandler            ; irq 38 : Spi 2 TXO IrqHandler
        DCD   Spi2_Rxaf_IrqHandler           ; irq 39 : Spi 2 RXAF IrqHandler
        DCD   Spi2_Rxu_IrqHandler            ; irq 40 : Spi 2 RXU IrqHandler
        DCD   Spi2_Eoj_IrqHandler            ; irq 41 : Spi 2 EOJ IrqHandler
        DCD   Spi2_Err_IrqHandler            ; irq 42 : Spi 2 ERR IrqHandler
        DCD   Spi3_Txae_IrqHandler           ; irq 43 : Spi 3 TXAE IrqHandler
        DCD   Spi3_Txo_IrqHandler            ; irq 44 : Spi 3 TXO IrqHandler
        DCD   Spi3_Rxaf_IrqHandler           ; irq 45 : Spi 3 RXAF IrqHandler
        DCD   Spi3_Rxu_IrqHandler            ; irq 46 : Spi 3 RXU IrqHandler
        DCD   Spi3_Eoj_IrqHandler            ; irq 47 : Spi 3 EOJ IrqHandler
        DCD   Spi3_Err_IrqHandler            ; irq 48 : Spi 3 ERR IrqHandler
        DCD   Uart0_IrqHandler               ; irq 49 : Uart 0 IrqHandler
        DCD   Uart1_IrqHandler               ; irq 50 : Uart 1 IrqHandler
        DCD   Uart2_IrqHandler               ; irq 51 : Uart 2 IrqHandler
        DCD   Uart3_IrqHandler               ; irq 52 : Uart 3 IrqHandler
        DCD   Uart4_IrqHandler               ; irq 53 : Uart 4 IrqHandler
        DCD   Uart5_IrqHandler               ; irq 54 : Uart 5 IrqHandler
        DCD   Pflash_CmdComplete_IrqHandler  ; irq 55 : Program flash command complete IRQHandler
        DCD   Pflash_Ecc_IrqHandler          ; irq 56 : Program multi-bit or single-bit ECC IRQHandler
        DCD   Can0_Erf_IrqHandler            ; irq 57 : CAN 0 erf IRQHandler
        DCD   Can0_BusOff_IrqHandler         ; irq 58 : CAN 0 bus off/ bus off done IRQHandler
        DCD   Can0_Err_IrqHandler            ; irq 59 : CAN 0 error IRQHandler
        DCD   Can0_PnWake_IrqHandler         ; irq 60 : CAN 0 pretended network wakeup IRQHandler
        DCD   Can0_Mb0_IrqHandler            ; irq 61 : CAN 0 message buffer 0 IRQHandler
        DCD   Can0_Mb1_IrqHandler            ; irq 62 : CAN 0 message buffer 1 IRQHandler
        DCD   Can0_Mb2To3_IrqHandler         ; irq 63 : CAN 0 message buffer 2-3 IRQHandler
        DCD   Can0_Mb4To7_IrqHandler         ; irq 64 : CAN 0 message buffer 4-7 IRQHandler
        DCD   Can0_Mb8To15_IrqHandler        ; irq 65 : CAN 0 message buffer 8-15 IRQHandler
        DCD   Can0_Mb16To31_IrqHandler       ; irq 66 : CAN 0 message buffer 16-31 IRQHandler
        DCD   Can0_Mb32To47_IrqHandler       ; irq 67 : CAN 0 message buffer 32-47 IRQHandler
        DCD   Can0_Mb48To63_IrqHandler       ; irq 68 : CAN 0 message buffer 48-63 IRQHandler
        DCD   Can0_Mb64To95_IrqHandler       ; irq 69 : CAN 0 message buffer 64-95 IRQHandler
        DCD   Can0_Mb96To127_IrqHandler      ; irq 70 : CAN 0 message buffer 96-127 IRQHandler
        DCD   Can1_Erf_IrqHandler            ; irq 71 : CAN 1 erf IRQHandler
        DCD   Can1_BusOff_IrqHandler         ; irq 72 : CAN 1 bus off/ bus off done IRQHandler
        DCD   Can1_Err_IrqHandler            ; irq 73 : CAN 1 error IRQHandler
        DCD   Can1_PnWake_IrqHandler         ; irq 74 : CAN 1 pretended network wakeup IRQHandler
        DCD   Can1_Mb0_IrqHandler            ; irq 75 : CAN 1 message buffer 0 IRQHandler
        DCD   Can1_Mb1_IrqHandler            ; irq 76 : CAN 1 message buffer 1 IRQHandler
        DCD   Can1_Mb2To3_IrqHandler         ; irq 77 : CAN 1 message buffer 2-3 IRQHandler
        DCD   Can1_Mb4To7_IrqHandler         ; irq 78 : CAN 1 message buffer 4-7 IRQHandler
        DCD   Can1_Mb8To15_IrqHandler        ; irq 79 : CAN 1 message buffer 8-15 IRQHandler
        DCD   Can1_Mb16To31_IrqHandler       ; irq 80 : CAN 1 message buffer 16-31 IRQHandler
        DCD   Can1_Mb32To47_IrqHandler       ; irq 81 : CAN 1 message buffer 32-47 IRQHandler
        DCD   Can1_Mb48To63_IrqHandler       ; irq 82 : CAN 1 message buffer 48-63 IRQHandler
        DCD   Can1_Mb64To95_IrqHandler       ; irq 83 : CAN 1 message buffer 64-95 IRQHandler
        DCD   Can1_Mb96To127_IrqHandler      ; irq 84 : CAN 1 message buffer 96-127 IRQHandler
        DCD   Can2_BusOff_IrqHandler         ; irq 85 : CAN 2 bus off/ bus off done IRQHandler
        DCD   Can2_Err_IrqHandler            ; irq 86 : CAN 2 error IRQHandler
        DCD   Can2_PnWake_IrqHandler         ; irq 87 : CAN 2 pretended network wakeup IRQHandler
        DCD   Can2_Mb0_IrqHandler            ; irq 88 : CAN 2 message buffer 0 IRQHandler
        DCD   Can2_Mb1_IrqHandler            ; irq 89 : CAN 2 message buffer 1 IRQHandler
        DCD   Can2_Mb2To3_IrqHandler         ; irq 90 : CAN 2 message buffer 2-3 IRQHandler
        DCD   Can2_Mb4To7_IrqHandler         ; irq 91 : CAN 2 message buffer 4-7 IRQHandler
        DCD   Can2_Mb8To15_IrqHandler        ; irq 92 : CAN 2 message buffer 8-15 IRQHandler
        DCD   Can2_Mb16To31_IrqHandler       ; irq 93 : CAN 2 message buffer 16-31 IRQHandler
        DCD   Can2_Mb32To47_IrqHandler       ; irq 94 : CAN 2 message buffer 32-47 IRQHandler
        DCD   Can2_Mb48To63_IrqHandler       ; irq 95 : CAN 2 message buffer 48-63 IRQHandler
        DCD   Can3_BusOff_IrqHandler         ; irq 96 : CAN 3 bus off/ bus off done IRQHandler
        DCD   Can3_Err_IrqHandler            ; irq 97 : CAN 3 error IRQHandler
        DCD   Can3_PnWake_IrqHandler         ; irq 98 : CAN 3 pretended network wakeup IRQHandler
        DCD   Can3_Mb0_IrqHandler            ; irq 99 : CAN 3 message buffer 0 IRQHandler
        DCD   Can3_Mb1_IrqHandler            ; irq 100 : CAN 3 message buffer 1 IRQHandler
        DCD   Can3_Mb2To3_IrqHandler         ; irq 101 : CAN 3 message buffer 2-3 IRQHandler
        DCD   Can3_Mb4To7_IrqHandler         ; irq 102 : CAN 3 message buffer 4-7 IRQHandler
        DCD   Can3_Mb8To15_IrqHandler        ; irq 103 : CAN 3 message buffer 8-15 IRQHandler
        DCD   Can3_Mb16To31_IrqHandler       ; irq 104 : CAN 3 message buffer 16-31 IRQHandler
        DCD   Can3_Mb32To47_IrqHandler       ; irq 105 : CAN 3 message buffer 32-47 IRQHandler
        DCD   Can3_Mb48To63_IrqHandler       ; irq 106 : CAN 3 message buffer 48-63 IRQHandler
        DCD   Can4_BusOff_IrqHandler         ; irq 107 : CAN 4 bus off/ bus off done IRQHandler
        DCD   Can4_Err_IrqHandler            ; irq 108 : CAN 4 error IRQHandler
        DCD   Can4_PnWake_IrqHandler         ; irq 109 : CAN 4 pretended network wakeup IRQHandler
        DCD   Can4_Mb0_IrqHandler            ; irq 110 : CAN 4 message buffer 0 IRQHandler
        DCD   Can4_Mb1_IrqHandler            ; irq 111 : CAN 4 message buffer 1 IRQHandler
        DCD   Can4_Mb2To3_IrqHandler         ; irq 112 : CAN 4 message buffer 2-3 IRQHandler
        DCD   Can4_Mb4To7_IrqHandler         ; irq 113 : CAN 4 message buffer 4-7 IRQHandler
        DCD   Can4_Mb8To15_IrqHandler        ; irq 114 : CAN 4 message buffer 8-15 IRQHandler
        DCD   Can4_Mb16To31_IrqHandler       ; irq 115 : CAN 4 message buffer 16-31 IRQHandler
        DCD   Can4_Mb32To47_IrqHandler       ; irq 116 : CAN 4 message buffer 32-47 IRQHandler
        DCD   Can4_Mb48To63_IrqHandler       ; irq 117 : CAN 4 message buffer 48-63 IRQHandler
        DCD   Can5_BusOff_IrqHandler         ; irq 118 : CAN 5 bus off/ bus off done IRQHandler
        DCD   Can5_Err_IrqHandler            ; irq 119 : CAN 5 error IRQHandler
        DCD   Can5_PnWake_IrqHandler         ; irq 120 : CAN 5 pretended network wakeup IRQHandler
        DCD   Can5_Mb0_IrqHandler            ; irq 121 : CAN 5 message buffer 0 IRQHandler
        DCD   Can5_Mb1_IrqHandler            ; irq 122 : CAN 5 message buffer 1 IRQHandler
        DCD   Can5_Mb2To3_IrqHandler         ; irq 123 : CAN 5 message buffer 2-3 IRQHandler
        DCD   Can5_Mb4To7_IrqHandler         ; irq 124 : CAN 5 message buffer 4-7 IRQHandler
        DCD   Can5_Mb8To15_IrqHandler        ; irq 125 : CAN 5 message buffer 8-15 IRQHandler
        DCD   Can5_Mb16To31_IrqHandler       ; irq 126 : CAN 5 message buffer 16-31 IRQHandler
        DCD   Can5_Mb32To47_IrqHandler       ; irq 127 : CAN 5 message buffer 32-47 IRQHandler
        DCD   Can5_Mb48To63_IrqHandler       ; irq 128 : CAN 5 message buffer 48-63 IRQHandler
        DCD   Can6_BusOff_IrqHandler         ; irq 129 : CAN 6 bus off/ bus off done IRQHandler
        DCD   Can6_Err_IrqHandler            ; irq 130 : CAN 6 error IRQHandler
        DCD   Can6_PnWake_IrqHandler         ; irq 131 : CAN 6 pretended network wakeup IRQHandler
        DCD   Can6_Mb0_IrqHandler            ; irq 132 : CAN 6 message buffer 0 IRQHandler
        DCD   Can6_Mb1_IrqHandler            ; irq 133 : CAN 6 message buffer 1 IRQHandler
        DCD   Can6_Mb2To3_IrqHandler         ; irq 134 : CAN 6 message buffer 2-3 IRQHandler
        DCD   Can6_Mb4To7_IrqHandler         ; irq 135 : CAN 6 message buffer 4-7 IRQHandler
        DCD   Can6_Mb8To15_IrqHandler        ; irq 136 : CAN 6 message buffer 8-15 IRQHandler
        DCD   Can6_Mb16To31_IrqHandler       ; irq 137 : CAN 6 message buffer 16-31 IRQHandler
        DCD   Can6_Mb32To47_IrqHandler       ; irq 138 : CAN 6 message buffer 32-47 IRQHandler
        DCD   Can6_Mb48To63_IrqHandler       ; irq 139 : CAN 6 message buffer 48-63 IRQHandler
        DCD   Can7_BusOff_IrqHandler         ; irq 140 : CAN 7 bus off/ bus off done IRQHandler
        DCD   Can7_Err_IrqHandler            ; irq 141 : CAN 7 error IRQHandler
        DCD   Can7_PnWake_IrqHandler         ; irq 142 : CAN 7 pretended network wakeup IRQHandler
        DCD   Can7_Mb0_IrqHandler            ; irq 143 : CAN 7 message buffer 0 IRQHandler
        DCD   Can7_Mb1_IrqHandler            ; irq 144 : CAN 7 message buffer 1 IRQHandler
        DCD   Can7_Mb2To3_IrqHandler         ; irq 145 : CAN 7 message buffer 2-3 IRQHandler
        DCD   Can7_Mb4To7_IrqHandler         ; irq 146 : CAN 7 message buffer 4-7 IRQHandler
        DCD   Can7_Mb8To15_IrqHandler        ; irq 147 : CAN 7 message buffer 8-15 IRQHandler
        DCD   Can7_Mb16To31_IrqHandler       ; irq 148 : CAN 7 message buffer 16-31 IRQHandler
        DCD   Can7_Mb32To47_IrqHandler       ; irq 149 : CAN 7 message buffer 32-47 IRQHandler
        DCD   Can7_Mb48To63_IrqHandler       ; irq 150 : CAN 7 message buffer 48-63 IRQHandler
        DCD   Xspi_IrqHandler                ; irq 151 : XSPI IRQHandler
        DCD   Kmu_IrqHandler                 ; irq 152 : Kmu IRQHandler
        DCD   Kmu_Ecc_IrqHandler             ; irq 153 : Kmu ECC IRQHandler
        DCD   Tim0_Ch_IrqHandler             ; irq 154 : Timer0 channel IRQHandler
        DCD   Tim0_Fault_IrqHandler          ; irq 155 : Timer0 fault IRQHandler
        DCD   Tim0_Overflow_IrqHandler       ; irq 156 : Timer0 overflow IRQHandler
        DCD   Tim0_Rlfl_IrqHandler           ; irq 157 : Timer0 reload flag IRQHandler
        DCD   Tim1_Ch_IrqHandler             ; irq 158 : Timer1 channel IRQHandler
        DCD   Tim1_Fault_IrqHandler          ; irq 159 : Timer1 fault IRQHandler
        DCD   Tim1_Overflow_IrqHandler       ; irq 160 : Timer1 overflow IRQHandler
        DCD   Tim1_Rlfl_IrqHandler           ; irq 161 : Timer1 reload flag IRQHandler
        DCD   Tim2_Ch_IrqHandler             ; irq 162 : Timer2 channel IRQHandler
        DCD   Tim2_Fault_IrqHandler          ; irq 163 : Timer2 fault IRQHandler
        DCD   Tim2_Overflow_IrqHandler       ; irq 164 : Timer2 overflow IRQHandler
        DCD   Tim2_Rlfl_IrqHandler           ; irq 165 : Timer2 reload flag IRQHandler
        DCD   Tim3_Ch_IrqHandler             ; irq 166 : Timer3 channel IRQHandler
        DCD   Tim3_Fault_IrqHandler          ; irq 167 : Timer3 fault IRQHandler
        DCD   Tim3_Overflow_IrqHandler       ; irq 168 : Timer3 overflow IRQHandler
        DCD   Tim3_Rlfl_IrqHandler           ; irq 169 : Timer3 reload flag IRQHandler
        DCD   Tdg0_Tco_IrqHandler            ; irq 170 : Tdg0 tcoint IRQHandler
        DCD   Tdg0_Err_IrqHandler            ; irq 171 : Tdg0 errint error IRQHandler
        DCD   Tdg1_Tco_IrqHandler            ; irq 172 : Tdg1 tcoint counter overflow IRQHandler
        DCD   Tdg1_Err_IrqHandler            ; irq 173 : Tdg1 errint error IRQ
        DCD   I2s0_IrqHandler                ; irq 174 : I2S0 IRQHandler
        DCD   I2s1_IrqHandler                ; irq 175 : I2S1 IRQHandler
        DCD   PortA_IrqHandler               ; irq 176 : PortA IRQHandler
        DCD   PortB_IrqHandler               ; irq 177 : PortB IRQHandler
        DCD   PortC_IrqHandler               ; irq 178 : PortC IRQHandler
        DCD   PortD_IrqHandler               ; irq 179 : PortD IRQHandler
        DCD   PortE_IrqHandler               ; irq 180 : PortE IRQHandler
        DCD   Stim_Ch0_IrqHandler            ; irq 181 : Stim channel 0 IRQHandler
        DCD   Rtc_Alarm_IrqHandler           ; irq 182 : RTC alarm IRQHandler
        DCD   Rtc_Second_IrqHandler          ; irq 183 : RTC second IRQHandler
        DCD   Aes_IrqHandler                 ; irq 184 : AES IRQHandler
        DCD   Trng_IrqHandler                ; irq 185 : TRNG IRQHandler
        DCD   Cmu0_IrqHandler                ; irq 186 : CMU0 IRQHandler
        DCD   Cmu1_IrqHandler                ; irq 187 : CMU1 IRQHandler
        DCD   Cmu2_IrqHandler                ; irq 188 : CMU2 IRQHandler
        DCD   Seru_ParityErr_IrqHandler      ; irq 189 : Seru parity error IRQHandler
        DCD   Seru_ChErr_IrqHandler          ; irq 190 : Seru channel error IRQHandler
        DCD   Scc_IrqHandler                 ; irq 191 : SCC IRQHandler
        DCD   Mcpwm0_Ch_IrqHandler           ; irq 192 : MCPWM0 channel IRQHandler
        DCD   Mcpwm0_Fault_IrqHandler        ; irq 193 : MCPWM0 fault IRQHandler
        DCD   Mcpwm0_Overflow_IrqHandler     ; irq 194 : MCPWM0 overflow IRQHandler
        DCD   Mcpwm0_Rlfl_IrqHandler         ; irq 195 : MCPWM0 RLFL IRQHandler
        DCD   Mcpwm1_Ch_IrqHandler           ; irq 196 : MCPWM1 channel IRQHandler
        DCD   Mcpwm1_Fault_IrqHandler        ; irq 197 : MCPWM1 fault IRQHandler
        DCD   Mcpwm1_Overflow_IrqHandler     ; irq 198 : MCPWM1 overflow IRQHandler
        DCD   Mcpwm1_Rlfl_IrqHandler         ; irq 199 : MCPWM1 RLFL IRQHandler
        DCD   Adc0_IrqHandler                ; irq 200 : ADC0 IRQHandler
        DCD   Adc1_IrqHandler                ; irq 201 : ADC1 IRQHandler
        DCD   Cmp0_IrqHandler                ; irq 202 : CMP0 IRQHandler
        DCD   Scm_FpuErr_IrqHandler          ; irq 203 : FPU error IRQHandler
        DCD   Scm_CacheErr_IrqHandler        ; irq 204 : Cache error IRQHandler
        DCD   Hmac_IrqHandler                ; irq 205 : HMAC IRQHandler
        DCD   Sent0_IrqHandler               ; irq 206 : SENT0 IRQHandler
        DCD   Sent1_IrqHandler               ; irq 207 : SENT1 IRQHandler
        DCD   Tdg2_Tco_IrqHandler            ; irq 208 : Tdg2 TCO IRQHandler
        DCD   Tdg2_Err_IrqHandler            ; irq 209 : Tdg2 error IRQHandler
        DCD   Adc2_IrqHandler                ; irq 210 : ADC2 IRQHandler
        DCD   Ctim_Overflow_IrqHandler       ; irq 211 : Ctim overflow IRQHandler
        DCD   Ctim_Recf_IrqHandler           ; irq 212 : Ctim recf IRQHandler
        DCD   Ctim_Fecf_IrqHandler           ; irq 213 : Ctim fecf IRQHandler
        DCD   Reserved214_IrqHandler         ; irq 214 : Reserved214 IRQHandler
        DCD   Pkc_IrqHandler                 ; irq 215 : PKC IRQHandler
        DCD   Pkc_Ecc_IrqHandler             ; irq 216 : PKC ECC IRQHandler
        DCD   Stim_Ch1_IrqHandler            ; irq 217 : Stim Ch1 IRQHandler
        DCD   Stim_Ch2_IrqHandler            ; irq 218 : Stim Ch2 IRQHandler
        DCD   Stim_Ch3_IrqHandler            ; irq 219 : Stim Ch3 IRQHandler
        DCD   Cmu3_IrqHandler                ; irq 220 : CMU3 IRQHandler
        DCD   Spi4_Txae_IrqHandler           ; irq 221 : SPI4 TXAE IRQHandler
        DCD   Spi4_Txo_IrqHandler            ; irq 222 : SPI4 TXO IRQHandler
        DCD   Spi4_Rxaf_IrqHandler           ; irq 223 : SPI4 RXAF IRQHandler
        DCD   Spi4_Rxu_IrqHandler            ; irq 224 : SPI4 RXU IRQHandler
        DCD   Spi4_Eoj_IrqHandler            ; irq 225 : SPI4 EOJ IRQHandler
        DCD   Spi4_Err_IrqHandler            ; irq 226 : SPI4 ERR IRQHandler
        DCD   Spi5_Txae_IrqHandler           ; irq 227 : SPI5 TXAE IRQHandler
        DCD   Spi5_Txo_IrqHandler            ; irq 228 : SPI5 TXO IRQHandler
        DCD   Spi5_Rxaf_IrqHandler           ; irq 229 : SPI5 RXAF IRQHandler
        DCD   Spi5_Rxu_IrqHandler            ; irq 230 : SPI5 RXU IRQHandler
        DCD   Spi5_Eoj_IrqHandler            ; irq 231 : SPI5 EOJ IRQHandler
        DCD   Spi5_Err_IrqHandler            ; irq 232 : SPI5 ERR IRQHandler
        DCD   Mcpwm2_Ch_IrqHandler           ; irq 233 : MCPWM2 CH IRQHandler
        DCD   Mcpwm2_Fault_IrqHandler        ; irq 234 : MCPWM2 FAULT IRQHandler
        DCD   Mcpwm2_Overflow_IrqHandler     ; irq 235 : MCPWM2 OVERFLOW IRQHandler
        DCD   Mcpwm2_Rlfl_IrqHandler         ; irq 236 : MCPWM2 RLFL IRQHandler
        DCD   I2c2_IrqHandler                ; irq 237 : I2C2 IRQHandler
        DCD   I2c3_IrqHandler                ; irq 238 : I2C3 IRQHandler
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

        PUBWEAK Dma_Ch4_IrqHandler
        PUBWEAK Dma_Ch4_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch4_IrqHandler
        LDR     R0, =Dma_Ch4_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch5_IrqHandler
        PUBWEAK Dma_Ch5_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch5_IrqHandler
        LDR     R0, =Dma_Ch5_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch6_IrqHandler
        PUBWEAK Dma_Ch6_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch6_IrqHandler
        LDR     R0, =Dma_Ch6_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch7_IrqHandler
        PUBWEAK Dma_Ch7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch7_IrqHandler
        LDR     R0, =Dma_Ch7_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch8_IrqHandler
        PUBWEAK Dma_Ch8_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch8_IrqHandler
        LDR     R0, =Dma_Ch8_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch9_IrqHandler
        PUBWEAK Dma_Ch9_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch9_IrqHandler
        LDR     R0, =Dma_Ch9_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch10_IrqHandler
        PUBWEAK Dma_Ch10_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch10_IrqHandler
        LDR     R0, =Dma_Ch10_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch11_IrqHandler
        PUBWEAK Dma_Ch11_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch11_IrqHandler
        LDR     R0, =Dma_Ch11_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch12_IrqHandler
        PUBWEAK Dma_Ch12_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch12_IrqHandler
        LDR     R0, =Dma_Ch12_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch13_IrqHandler
        PUBWEAK Dma_Ch13_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch13_IrqHandler
        LDR     R0, =Dma_Ch13_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch14_IrqHandler
        PUBWEAK Dma_Ch14_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch14_IrqHandler
        LDR     R0, =Dma_Ch14_DriverIrqHandler
        BX      R0

        PUBWEAK Dma_Ch15_IrqHandler
        PUBWEAK Dma_Ch15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Dma_Ch15_IrqHandler
        LDR     R0, =Dma_Ch15_DriverIrqHandler
        BX      R0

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

        PUBWEAK Ewdt_IrqHandler
        PUBWEAK Ewdt_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Ewdt_IrqHandler
        LDR     R0, =Ewdt_DriverIrqHandler
        BX      R0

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

        PUBWEAK I2c1_IrqHandler
        PUBWEAK I2c1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
I2c1_IrqHandler
        LDR     R0, =I2c1_DriverIrqHandler
        BX      R0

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

        PUBWEAK Spi2_Txae_IrqHandler
        PUBWEAK Spi2_Txae_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi2_Txae_IrqHandler
        LDR     R0, =Spi2_Txae_DriverIrqHandler
        BX      R0

        PUBWEAK Spi2_Txo_IrqHandler
        PUBWEAK Spi2_Txo_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi2_Txo_IrqHandler
        LDR     R0, =Spi2_Txo_DriverIrqHandler
        BX      R0

        PUBWEAK Spi2_Rxaf_IrqHandler
        PUBWEAK Spi2_Rxaf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi2_Rxaf_IrqHandler
        LDR     R0, =Spi2_Rxaf_DriverIrqHandler
        BX      R0

        PUBWEAK Spi2_Rxu_IrqHandler
        PUBWEAK Spi2_Rxu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi2_Rxu_IrqHandler
        LDR     R0, =Spi2_Rxu_DriverIrqHandler
        BX      R0

        PUBWEAK Spi2_Eoj_IrqHandler
        PUBWEAK Spi2_Eoj_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi2_Eoj_IrqHandler
        LDR     R0, =Spi2_Eoj_DriverIrqHandler
        BX      R0

        PUBWEAK Spi2_Err_IrqHandler
        PUBWEAK Spi2_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi2_Err_IrqHandler
        LDR     R0, =Spi2_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Spi3_Txae_IrqHandler
        PUBWEAK Spi3_Txae_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi3_Txae_IrqHandler
        LDR     R0, =Spi3_Txae_DriverIrqHandler
        BX      R0

        PUBWEAK Spi3_Txo_IrqHandler
        PUBWEAK Spi3_Txo_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi3_Txo_IrqHandler
        LDR     R0, =Spi3_Txo_DriverIrqHandler
        BX      R0

        PUBWEAK Spi3_Rxaf_IrqHandler
        PUBWEAK Spi3_Rxaf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi3_Rxaf_IrqHandler
        LDR     R0, =Spi3_Rxaf_DriverIrqHandler
        BX      R0

        PUBWEAK Spi3_Rxu_IrqHandler
        PUBWEAK Spi3_Rxu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi3_Rxu_IrqHandler
        LDR     R0, =Spi3_Rxu_DriverIrqHandler
        BX      R0

        PUBWEAK Spi3_Eoj_IrqHandler
        PUBWEAK Spi3_Eoj_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi3_Eoj_IrqHandler
        LDR     R0, =Spi3_Eoj_DriverIrqHandler
        BX      R0

        PUBWEAK Spi3_Err_IrqHandler
        PUBWEAK Spi3_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi3_Err_IrqHandler
        LDR     R0, =Spi3_Err_DriverIrqHandler
        BX      R0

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

        PUBWEAK Uart2_IrqHandler
        PUBWEAK Uart2_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Uart2_IrqHandler
        LDR     R0, =Uart2_DriverIrqHandler
        BX      R0

        PUBWEAK Uart3_IrqHandler
        PUBWEAK Uart3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Uart3_IrqHandler
        LDR     R0, =Uart3_DriverIrqHandler
        BX      R0

        PUBWEAK Uart4_IrqHandler
        PUBWEAK Uart4_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Uart4_IrqHandler
        LDR     R0, =Uart4_DriverIrqHandler
        BX      R0

        PUBWEAK Uart5_IrqHandler
        PUBWEAK Uart5_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Uart5_IrqHandler
        LDR     R0, =Uart5_DriverIrqHandler
        BX      R0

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

        PUBWEAK Can2_BusOff_IrqHandler
        PUBWEAK Can2_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_BusOff_IrqHandler
        LDR     R0, =Can2_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Err_IrqHandler
        PUBWEAK Can2_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Err_IrqHandler
        LDR     R0, =Can2_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_PnWake_IrqHandler
        PUBWEAK Can2_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_PnWake_IrqHandler
        LDR     R0, =Can2_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb0_IrqHandler
        PUBWEAK Can2_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb0_IrqHandler
        LDR     R0, =Can2_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb1_IrqHandler
        PUBWEAK Can2_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb1_IrqHandler
        LDR     R0, =Can2_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb2To3_IrqHandler
        PUBWEAK Can2_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb2To3_IrqHandler
        LDR     R0, =Can2_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb4To7_IrqHandler
        PUBWEAK Can2_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb4To7_IrqHandler
        LDR     R0, =Can2_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb8To15_IrqHandler
        PUBWEAK Can2_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb8To15_IrqHandler
        LDR     R0, =Can2_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb16To31_IrqHandler
        PUBWEAK Can2_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb16To31_IrqHandler
        LDR     R0, =Can2_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb32To47_IrqHandler
        PUBWEAK Can2_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb32To47_IrqHandler
        LDR     R0, =Can2_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can2_Mb48To63_IrqHandler
        PUBWEAK Can2_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can2_Mb48To63_IrqHandler
        LDR     R0, =Can2_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_BusOff_IrqHandler
        PUBWEAK Can3_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_BusOff_IrqHandler
        LDR     R0, =Can3_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Err_IrqHandler
        PUBWEAK Can3_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Err_IrqHandler
        LDR     R0, =Can3_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_PnWake_IrqHandler
        PUBWEAK Can3_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_PnWake_IrqHandler
        LDR     R0, =Can3_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb0_IrqHandler
        PUBWEAK Can3_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb0_IrqHandler
        LDR     R0, =Can3_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb1_IrqHandler
        PUBWEAK Can3_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb1_IrqHandler
        LDR     R0, =Can3_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb2To3_IrqHandler
        PUBWEAK Can3_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb2To3_IrqHandler
        LDR     R0, =Can3_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb4To7_IrqHandler
        PUBWEAK Can3_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb4To7_IrqHandler
        LDR     R0, =Can3_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb8To15_IrqHandler
        PUBWEAK Can3_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb8To15_IrqHandler
        LDR     R0, =Can3_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb16To31_IrqHandler
        PUBWEAK Can3_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb16To31_IrqHandler
        LDR     R0, =Can3_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb32To47_IrqHandler
        PUBWEAK Can3_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb32To47_IrqHandler
        LDR     R0, =Can3_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can3_Mb48To63_IrqHandler
        PUBWEAK Can3_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can3_Mb48To63_IrqHandler
        LDR     R0, =Can3_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_BusOff_IrqHandler
        PUBWEAK Can4_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_BusOff_IrqHandler
        LDR     R0, =Can4_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Err_IrqHandler
        PUBWEAK Can4_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Err_IrqHandler
        LDR     R0, =Can4_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_PnWake_IrqHandler
        PUBWEAK Can4_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_PnWake_IrqHandler
        LDR     R0, =Can4_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb0_IrqHandler
        PUBWEAK Can4_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb0_IrqHandler
        LDR     R0, =Can4_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb1_IrqHandler
        PUBWEAK Can4_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb1_IrqHandler
        LDR     R0, =Can4_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb2To3_IrqHandler
        PUBWEAK Can4_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb2To3_IrqHandler
        LDR     R0, =Can4_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb4To7_IrqHandler
        PUBWEAK Can4_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb4To7_IrqHandler
        LDR     R0, =Can4_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb8To15_IrqHandler
        PUBWEAK Can4_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb8To15_IrqHandler
        LDR     R0, =Can4_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb16To31_IrqHandler
        PUBWEAK Can4_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb16To31_IrqHandler
        LDR     R0, =Can4_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb32To47_IrqHandler
        PUBWEAK Can4_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb32To47_IrqHandler
        LDR     R0, =Can4_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can4_Mb48To63_IrqHandler
        PUBWEAK Can4_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can4_Mb48To63_IrqHandler
        LDR     R0, =Can4_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_BusOff_IrqHandler
        PUBWEAK Can5_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_BusOff_IrqHandler
        LDR     R0, =Can5_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Err_IrqHandler
        PUBWEAK Can5_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Err_IrqHandler
        LDR     R0, =Can5_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_PnWake_IrqHandler
        PUBWEAK Can5_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_PnWake_IrqHandler
        LDR     R0, =Can5_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb0_IrqHandler
        PUBWEAK Can5_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb0_IrqHandler
        LDR     R0, =Can5_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb1_IrqHandler
        PUBWEAK Can5_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb1_IrqHandler
        LDR     R0, =Can5_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb2To3_IrqHandler
        PUBWEAK Can5_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb2To3_IrqHandler
        LDR     R0, =Can5_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb4To7_IrqHandler
        PUBWEAK Can5_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb4To7_IrqHandler
        LDR     R0, =Can5_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb8To15_IrqHandler
        PUBWEAK Can5_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb8To15_IrqHandler
        LDR     R0, =Can5_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb16To31_IrqHandler
        PUBWEAK Can5_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb16To31_IrqHandler
        LDR     R0, =Can5_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb32To47_IrqHandler
        PUBWEAK Can5_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb32To47_IrqHandler
        LDR     R0, =Can5_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can5_Mb48To63_IrqHandler
        PUBWEAK Can5_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can5_Mb48To63_IrqHandler
        LDR     R0, =Can5_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_BusOff_IrqHandler
        PUBWEAK Can6_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_BusOff_IrqHandler
        LDR     R0, =Can6_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Err_IrqHandler
        PUBWEAK Can6_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Err_IrqHandler
        LDR     R0, =Can6_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_PnWake_IrqHandler
        PUBWEAK Can6_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_PnWake_IrqHandler
        LDR     R0, =Can6_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb0_IrqHandler
        PUBWEAK Can6_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb0_IrqHandler
        LDR     R0, =Can6_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb1_IrqHandler
        PUBWEAK Can6_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb1_IrqHandler
        LDR     R0, =Can6_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb2To3_IrqHandler
        PUBWEAK Can6_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb2To3_IrqHandler
        LDR     R0, =Can6_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb4To7_IrqHandler
        PUBWEAK Can6_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb4To7_IrqHandler
        LDR     R0, =Can6_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb8To15_IrqHandler
        PUBWEAK Can6_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb8To15_IrqHandler
        LDR     R0, =Can6_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb16To31_IrqHandler
        PUBWEAK Can6_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb16To31_IrqHandler
        LDR     R0, =Can6_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb32To47_IrqHandler
        PUBWEAK Can6_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb32To47_IrqHandler
        LDR     R0, =Can6_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can6_Mb48To63_IrqHandler
        PUBWEAK Can6_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can6_Mb48To63_IrqHandler
        LDR     R0, =Can6_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_BusOff_IrqHandler
        PUBWEAK Can7_BusOff_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_BusOff_IrqHandler
        LDR     R0, =Can7_BusOff_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Err_IrqHandler
        PUBWEAK Can7_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Err_IrqHandler
        LDR     R0, =Can7_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_PnWake_IrqHandler
        PUBWEAK Can7_PnWake_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_PnWake_IrqHandler
        LDR     R0, =Can7_PnWake_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb0_IrqHandler
        PUBWEAK Can7_Mb0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb0_IrqHandler
        LDR     R0, =Can7_Mb0_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb1_IrqHandler
        PUBWEAK Can7_Mb1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb1_IrqHandler
        LDR     R0, =Can7_Mb1_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb2To3_IrqHandler
        PUBWEAK Can7_Mb2To3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb2To3_IrqHandler
        LDR     R0, =Can7_Mb2To3_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb4To7_IrqHandler
        PUBWEAK Can7_Mb4To7_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb4To7_IrqHandler
        LDR     R0, =Can7_Mb4To7_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb8To15_IrqHandler
        PUBWEAK Can7_Mb8To15_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb8To15_IrqHandler
        LDR     R0, =Can7_Mb8To15_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb16To31_IrqHandler
        PUBWEAK Can7_Mb16To31_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb16To31_IrqHandler
        LDR     R0, =Can7_Mb16To31_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb32To47_IrqHandler
        PUBWEAK Can7_Mb32To47_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb32To47_IrqHandler
        LDR     R0, =Can7_Mb32To47_DriverIrqHandler
        BX      R0

        PUBWEAK Can7_Mb48To63_IrqHandler
        PUBWEAK Can7_Mb48To63_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Can7_Mb48To63_IrqHandler
        LDR     R0, =Can7_Mb48To63_DriverIrqHandler
        BX      R0

        PUBWEAK Xspi_IrqHandler
        PUBWEAK Xspi_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Xspi_IrqHandler
        LDR     R0, =Xspi_DriverIrqHandler
        BX      R0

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

        PUBWEAK Tim3_Ch_IrqHandler
        PUBWEAK Tim3_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim3_Ch_IrqHandler
        LDR     R0, =Tim3_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Tim3_Fault_IrqHandler
        PUBWEAK Tim3_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim3_Fault_IrqHandler
        LDR     R0, =Tim3_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Tim3_Overflow_IrqHandler
        PUBWEAK Tim3_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim3_Overflow_IrqHandler
        LDR     R0, =Tim3_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Tim3_Rlfl_IrqHandler
        PUBWEAK Tim3_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tim3_Rlfl_IrqHandler
        LDR     R0, =Tim3_Rlfl_DriverIrqHandler
        BX      R0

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

        PUBWEAK Tdg1_Tco_IrqHandler
        PUBWEAK Tdg1_Tco_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tdg1_Tco_IrqHandler
        LDR     R0, =Tdg1_Tco_DriverIrqHandler
        BX      R0

        PUBWEAK Tdg1_Err_IrqHandler
        PUBWEAK Tdg1_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tdg1_Err_IrqHandler
        LDR     R0, =Tdg1_Err_DriverIrqHandler
        BX      R0

        PUBWEAK I2s0_IrqHandler
        PUBWEAK I2s0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
I2s0_IrqHandler
        LDR     R0, =I2s0_DriverIrqHandler
        BX      R0

        PUBWEAK I2s1_IrqHandler
        PUBWEAK I2s1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
I2s1_IrqHandler
        LDR     R0, =I2s1_DriverIrqHandler
        BX      R0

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

        PUBWEAK Mcpwm0_Ch_IrqHandler
        PUBWEAK Mcpwm0_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm0_Ch_IrqHandler
        LDR     R0, =Mcpwm0_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm0_Fault_IrqHandler
        PUBWEAK Mcpwm0_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm0_Fault_IrqHandler
        LDR     R0, =Mcpwm0_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm0_Overflow_IrqHandler
        PUBWEAK Mcpwm0_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm0_Overflow_IrqHandler
        LDR     R0, =Mcpwm0_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm0_Rlfl_IrqHandler
        PUBWEAK Mcpwm0_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm0_Rlfl_IrqHandler
        LDR     R0, =Mcpwm0_Rlfl_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm1_Ch_IrqHandler
        PUBWEAK Mcpwm1_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm1_Ch_IrqHandler
        LDR     R0, =Mcpwm1_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm1_Fault_IrqHandler
        PUBWEAK Mcpwm1_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm1_Fault_IrqHandler
        LDR     R0, =Mcpwm1_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm1_Overflow_IrqHandler
        PUBWEAK Mcpwm1_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm1_Overflow_IrqHandler
        LDR     R0, =Mcpwm1_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm1_Rlfl_IrqHandler
        PUBWEAK Mcpwm1_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm1_Rlfl_IrqHandler
        LDR     R0, =Mcpwm1_Rlfl_DriverIrqHandler
        BX      R0

        PUBWEAK Adc0_IrqHandler
        PUBWEAK Adc0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Adc0_IrqHandler
        LDR     R0, =Adc0_DriverIrqHandler
        BX      R0

        PUBWEAK Adc1_IrqHandler
        PUBWEAK Adc1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Adc1_IrqHandler
        LDR     R0, =Adc1_DriverIrqHandler
        BX      R0

        PUBWEAK Cmp0_IrqHandler
        PUBWEAK Cmp0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Cmp0_IrqHandler
        LDR     R0, =Cmp0_DriverIrqHandler
        BX      R0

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

        PUBWEAK Sent0_IrqHandler
        PUBWEAK Sent0_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Sent0_IrqHandler
        LDR     R0, =Sent0_DriverIrqHandler
        BX      R0

        PUBWEAK Sent1_IrqHandler
        PUBWEAK Sent1_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Sent1_IrqHandler
        LDR     R0, =Sent1_DriverIrqHandler
        BX      R0

        PUBWEAK Tdg2_Tco_IrqHandler
        PUBWEAK Tdg2_Tco_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tdg2_Tco_IrqHandler
        LDR     R0, =Tdg2_Tco_DriverIrqHandler
        BX      R0

        PUBWEAK Tdg2_Err_IrqHandler
        PUBWEAK Tdg2_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Tdg2_Err_IrqHandler
        LDR     R0, =Tdg2_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Adc2_IrqHandler
        PUBWEAK Adc2_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Adc2_IrqHandler
        LDR     R0, =Adc2_DriverIrqHandler
        BX      R0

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

        PUBWEAK Spi4_Txae_IrqHandler
        PUBWEAK Spi4_Txae_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi4_Txae_IrqHandler
        LDR     R0, =Spi4_Txae_DriverIrqHandler
        BX      R0

        PUBWEAK Spi4_Txo_IrqHandler
        PUBWEAK Spi4_Txo_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi4_Txo_IrqHandler
        LDR     R0, =Spi4_Txo_DriverIrqHandler
        BX      R0

        PUBWEAK Spi4_Rxaf_IrqHandler
        PUBWEAK Spi4_Rxaf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi4_Rxaf_IrqHandler
        LDR     R0, =Spi4_Rxaf_DriverIrqHandler
        BX      R0

        PUBWEAK Spi4_Rxu_IrqHandler
        PUBWEAK Spi4_Rxu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi4_Rxu_IrqHandler
        LDR     R0, =Spi4_Rxu_DriverIrqHandler
        BX      R0

        PUBWEAK Spi4_Eoj_IrqHandler
        PUBWEAK Spi4_Eoj_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi4_Eoj_IrqHandler
        LDR     R0, =Spi4_Eoj_DriverIrqHandler
        BX      R0

        PUBWEAK Spi4_Err_IrqHandler
        PUBWEAK Spi4_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi4_Err_IrqHandler
        LDR     R0, =Spi4_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Spi5_Txae_IrqHandler
        PUBWEAK Spi5_Txae_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi5_Txae_IrqHandler
        LDR     R0, =Spi5_Txae_DriverIrqHandler
        BX      R0

        PUBWEAK Spi5_Txo_IrqHandler
        PUBWEAK Spi5_Txo_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi5_Txo_IrqHandler
        LDR     R0, =Spi5_Txo_DriverIrqHandler
        BX      R0

        PUBWEAK Spi5_Rxaf_IrqHandler
        PUBWEAK Spi5_Rxaf_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi5_Rxaf_IrqHandler
        LDR     R0, =Spi5_Rxaf_DriverIrqHandler
        BX      R0

        PUBWEAK Spi5_Rxu_IrqHandler
        PUBWEAK Spi5_Rxu_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi5_Rxu_IrqHandler
        LDR     R0, =Spi5_Rxu_DriverIrqHandler
        BX      R0

        PUBWEAK Spi5_Eoj_IrqHandler
        PUBWEAK Spi5_Eoj_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi5_Eoj_IrqHandler
        LDR     R0, =Spi5_Eoj_DriverIrqHandler
        BX      R0

        PUBWEAK Spi5_Err_IrqHandler
        PUBWEAK Spi5_Err_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Spi5_Err_IrqHandler
        LDR     R0, =Spi5_Err_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm2_Ch_IrqHandler
        PUBWEAK Mcpwm2_Ch_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm2_Ch_IrqHandler
        LDR     R0, =Mcpwm2_Ch_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm2_Fault_IrqHandler
        PUBWEAK Mcpwm2_Fault_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm2_Fault_IrqHandler
        LDR     R0, =Mcpwm2_Fault_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm2_Overflow_IrqHandler
        PUBWEAK Mcpwm2_Overflow_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm2_Overflow_IrqHandler
        LDR     R0, =Mcpwm2_Overflow_DriverIrqHandler
        BX      R0

        PUBWEAK Mcpwm2_Rlfl_IrqHandler
        PUBWEAK Mcpwm2_Rlfl_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
Mcpwm2_Rlfl_IrqHandler
        LDR     R0, =Mcpwm2_Rlfl_DriverIrqHandler
        BX      R0

        PUBWEAK I2c2_IrqHandler
        PUBWEAK I2c2_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
I2c2_IrqHandler
        LDR     R0, =I2c2_DriverIrqHandler
        BX      R0

        PUBWEAK I2c3_IrqHandler
        PUBWEAK I2c3_DriverIrqHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
I2c3_IrqHandler
        LDR     R0, =I2c3_DriverIrqHandler
        BX      R0

        PUBWEAK Reserved239_IrqHandler
        PUBWEAK DefaultISR
        SECTION .text:CODE:REORDER:NOROOT(1)
Dma_Ch0_DriverIrqHandler
Dma_Ch1_DriverIrqHandler
Dma_Ch2_DriverIrqHandler
Dma_Ch3_DriverIrqHandler
Dma_Ch4_DriverIrqHandler
Dma_Ch5_DriverIrqHandler
Dma_Ch6_DriverIrqHandler
Dma_Ch7_DriverIrqHandler
Dma_Ch8_DriverIrqHandler
Dma_Ch9_DriverIrqHandler
Dma_Ch10_DriverIrqHandler
Dma_Ch11_DriverIrqHandler
Dma_Ch12_DriverIrqHandler
Dma_Ch13_DriverIrqHandler
Dma_Ch14_DriverIrqHandler
Dma_Ch15_DriverIrqHandler
Dma_Err_DriverIrqHandler
Dflash_CmdComplete_DriverIrqHandler
Dflash_Ecc_DriverIrqHandler
Pmu_DriverIrqHandler
Wdog_DriverIrqHandler
Ewdt_DriverIrqHandler
Srmc_DriverIrqHandler
I2c0_DriverIrqHandler
I2c1_DriverIrqHandler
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
Spi2_Txae_DriverIrqHandler
Spi2_Txo_DriverIrqHandler
Spi2_Rxaf_DriverIrqHandler
Spi2_Rxu_DriverIrqHandler
Spi2_Eoj_DriverIrqHandler
Spi2_Err_DriverIrqHandler
Spi3_Txae_DriverIrqHandler
Spi3_Txo_DriverIrqHandler
Spi3_Rxaf_DriverIrqHandler
Spi3_Rxu_DriverIrqHandler
Spi3_Eoj_DriverIrqHandler
Spi3_Err_DriverIrqHandler
Uart0_DriverIrqHandler
Uart1_DriverIrqHandler
Uart2_DriverIrqHandler
Uart3_DriverIrqHandler
Uart4_DriverIrqHandler
Uart5_DriverIrqHandler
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
Can2_BusOff_DriverIrqHandler
Can2_Err_DriverIrqHandler
Can2_PnWake_DriverIrqHandler
Can2_Mb0_DriverIrqHandler
Can2_Mb1_DriverIrqHandler
Can2_Mb2To3_DriverIrqHandler
Can2_Mb4To7_DriverIrqHandler
Can2_Mb8To15_DriverIrqHandler
Can2_Mb16To31_DriverIrqHandler
Can2_Mb32To47_DriverIrqHandler
Can2_Mb48To63_DriverIrqHandler
Can3_BusOff_DriverIrqHandler
Can3_Err_DriverIrqHandler
Can3_PnWake_DriverIrqHandler
Can3_Mb0_DriverIrqHandler
Can3_Mb1_DriverIrqHandler
Can3_Mb2To3_DriverIrqHandler
Can3_Mb4To7_DriverIrqHandler
Can3_Mb8To15_DriverIrqHandler
Can3_Mb16To31_DriverIrqHandler
Can3_Mb32To47_DriverIrqHandler
Can3_Mb48To63_DriverIrqHandler
Can4_BusOff_DriverIrqHandler
Can4_Err_DriverIrqHandler
Can4_PnWake_DriverIrqHandler
Can4_Mb0_DriverIrqHandler
Can4_Mb1_DriverIrqHandler
Can4_Mb2To3_DriverIrqHandler
Can4_Mb4To7_DriverIrqHandler
Can4_Mb8To15_DriverIrqHandler
Can4_Mb16To31_DriverIrqHandler
Can4_Mb32To47_DriverIrqHandler
Can4_Mb48To63_DriverIrqHandler
Can5_BusOff_DriverIrqHandler
Can5_Err_DriverIrqHandler
Can5_PnWake_DriverIrqHandler
Can5_Mb0_DriverIrqHandler
Can5_Mb1_DriverIrqHandler
Can5_Mb2To3_DriverIrqHandler
Can5_Mb4To7_DriverIrqHandler
Can5_Mb8To15_DriverIrqHandler
Can5_Mb16To31_DriverIrqHandler
Can5_Mb32To47_DriverIrqHandler
Can5_Mb48To63_DriverIrqHandler
Can6_BusOff_DriverIrqHandler
Can6_Err_DriverIrqHandler
Can6_PnWake_DriverIrqHandler
Can6_Mb0_DriverIrqHandler
Can6_Mb1_DriverIrqHandler
Can6_Mb2To3_DriverIrqHandler
Can6_Mb4To7_DriverIrqHandler
Can6_Mb8To15_DriverIrqHandler
Can6_Mb16To31_DriverIrqHandler
Can6_Mb32To47_DriverIrqHandler
Can6_Mb48To63_DriverIrqHandler
Can7_BusOff_DriverIrqHandler
Can7_Err_DriverIrqHandler
Can7_PnWake_DriverIrqHandler
Can7_Mb0_DriverIrqHandler
Can7_Mb1_DriverIrqHandler
Can7_Mb2To3_DriverIrqHandler
Can7_Mb4To7_DriverIrqHandler
Can7_Mb8To15_DriverIrqHandler
Can7_Mb16To31_DriverIrqHandler
Can7_Mb32To47_DriverIrqHandler
Can7_Mb48To63_DriverIrqHandler
Xspi_DriverIrqHandler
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
Tim3_Ch_DriverIrqHandler
Tim3_Fault_DriverIrqHandler
Tim3_Overflow_DriverIrqHandler
Tim3_Rlfl_DriverIrqHandler
Tdg0_Tco_DriverIrqHandler
Tdg0_Err_DriverIrqHandler
Tdg1_Tco_DriverIrqHandler
Tdg1_Err_DriverIrqHandler
I2s0_DriverIrqHandler
I2s1_DriverIrqHandler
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
Mcpwm0_Ch_DriverIrqHandler
Mcpwm0_Fault_DriverIrqHandler
Mcpwm0_Overflow_DriverIrqHandler
Mcpwm0_Rlfl_DriverIrqHandler
Mcpwm1_Ch_DriverIrqHandler
Mcpwm1_Fault_DriverIrqHandler
Mcpwm1_Overflow_DriverIrqHandler
Mcpwm1_Rlfl_DriverIrqHandler
Adc0_DriverIrqHandler
Adc1_DriverIrqHandler
Cmp0_DriverIrqHandler
Scm_FpuErr_DriverIrqHandler
Scm_CacheErr_DriverIrqHandler
Hmac_DriverIrqHandler
Sent0_DriverIrqHandler
Sent1_DriverIrqHandler
Tdg2_Tco_DriverIrqHandler
Tdg2_Err_DriverIrqHandler
Adc2_DriverIrqHandler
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
Spi4_Txae_DriverIrqHandler
Spi4_Txo_DriverIrqHandler
Spi4_Rxaf_DriverIrqHandler
Spi4_Rxu_DriverIrqHandler
Spi4_Eoj_DriverIrqHandler
Spi4_Err_DriverIrqHandler
Spi5_Txae_DriverIrqHandler
Spi5_Txo_DriverIrqHandler
Spi5_Rxaf_DriverIrqHandler
Spi5_Rxu_DriverIrqHandler
Spi5_Eoj_DriverIrqHandler
Spi5_Err_DriverIrqHandler
Mcpwm2_Ch_DriverIrqHandler
Mcpwm2_Fault_DriverIrqHandler
Mcpwm2_Overflow_DriverIrqHandler
Mcpwm2_Rlfl_DriverIrqHandler
I2c2_DriverIrqHandler
I2c3_DriverIrqHandler
Reserved239_IrqHandler
DefaultISR
        B DefaultISR
        END
