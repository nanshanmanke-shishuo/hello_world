; ---------------------------------------------------------------------------
; @file      : Z20K148MS_startup.s
; @brief     : Z20K148MS startup and Vector Table Source File for ARM Compiler
;              - Platform: Z20K148MS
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
        DCD   Dflash_CmdComplete_IrqHandler  ; irq 17 : Dflash command complete IRQHandler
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

Dma_Ch4_IrqHandler\
                PROC
                EXPORT  Dma_Ch4_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch4_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch5_IrqHandler\
                PROC
                EXPORT  Dma_Ch5_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch5_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch6_IrqHandler\
                PROC
                EXPORT  Dma_Ch6_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch6_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch7_IrqHandler\
                PROC
                EXPORT  Dma_Ch7_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch7_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch8_IrqHandler\
                PROC
                EXPORT  Dma_Ch8_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch8_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch9_IrqHandler\
                PROC
                EXPORT  Dma_Ch9_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch9_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch10_IrqHandler\
                PROC
                EXPORT  Dma_Ch10_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch10_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch11_IrqHandler\
                PROC
                EXPORT  Dma_Ch11_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch11_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch12_IrqHandler\
                PROC
                EXPORT  Dma_Ch12_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch12_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch13_IrqHandler\
                PROC
                EXPORT  Dma_Ch13_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch13_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch14_IrqHandler\
                PROC
                EXPORT  Dma_Ch14_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch14_DriverIrqHandler
                BX      R0
                ENDP

Dma_Ch15_IrqHandler\
                PROC
                EXPORT  Dma_Ch15_IrqHandler         [WEAK]
                LDR     R0, =Dma_Ch15_DriverIrqHandler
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

Ewdt_IrqHandler\
                PROC
                EXPORT  Ewdt_IrqHandler         [WEAK]
                LDR     R0, =Ewdt_DriverIrqHandler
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

I2c1_IrqHandler\
                PROC
                EXPORT  I2c1_IrqHandler         [WEAK]
                LDR     R0, =I2c1_DriverIrqHandler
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

Spi2_Txae_IrqHandler\
                PROC
                EXPORT  Spi2_Txae_IrqHandler         [WEAK]
                LDR     R0, =Spi2_Txae_DriverIrqHandler
                BX      R0
                ENDP

Spi2_Txo_IrqHandler\
                PROC
                EXPORT  Spi2_Txo_IrqHandler         [WEAK]
                LDR     R0, =Spi2_Txo_DriverIrqHandler
                BX      R0
                ENDP

Spi2_Rxaf_IrqHandler\
                PROC
                EXPORT  Spi2_Rxaf_IrqHandler         [WEAK]
                LDR     R0, =Spi2_Rxaf_DriverIrqHandler
                BX      R0
                ENDP

Spi2_Rxu_IrqHandler\
                PROC
                EXPORT  Spi2_Rxu_IrqHandler         [WEAK]
                LDR     R0, =Spi2_Rxu_DriverIrqHandler
                BX      R0
                ENDP

Spi2_Eoj_IrqHandler\
                PROC
                EXPORT  Spi2_Eoj_IrqHandler         [WEAK]
                LDR     R0, =Spi2_Eoj_DriverIrqHandler
                BX      R0
                ENDP

Spi2_Err_IrqHandler\
                PROC
                EXPORT  Spi2_Err_IrqHandler         [WEAK]
                LDR     R0, =Spi2_Err_DriverIrqHandler
                BX      R0
                ENDP

Spi3_Txae_IrqHandler\
                PROC
                EXPORT  Spi3_Txae_IrqHandler         [WEAK]
                LDR     R0, =Spi3_Txae_DriverIrqHandler
                BX      R0
                ENDP

Spi3_Txo_IrqHandler\
                PROC
                EXPORT  Spi3_Txo_IrqHandler         [WEAK]
                LDR     R0, =Spi3_Txo_DriverIrqHandler
                BX      R0
                ENDP

Spi3_Rxaf_IrqHandler\
                PROC
                EXPORT  Spi3_Rxaf_IrqHandler         [WEAK]
                LDR     R0, =Spi3_Rxaf_DriverIrqHandler
                BX      R0
                ENDP

Spi3_Rxu_IrqHandler\
                PROC
                EXPORT  Spi3_Rxu_IrqHandler         [WEAK]
                LDR     R0, =Spi3_Rxu_DriverIrqHandler
                BX      R0
                ENDP

Spi3_Eoj_IrqHandler\
                PROC
                EXPORT  Spi3_Eoj_IrqHandler         [WEAK]
                LDR     R0, =Spi3_Eoj_DriverIrqHandler
                BX      R0
                ENDP

Spi3_Err_IrqHandler\
                PROC
                EXPORT  Spi3_Err_IrqHandler         [WEAK]
                LDR     R0, =Spi3_Err_DriverIrqHandler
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

Uart2_IrqHandler\
                PROC
                EXPORT  Uart2_IrqHandler         [WEAK]
                LDR     R0, =Uart2_DriverIrqHandler
                BX      R0
                ENDP

Uart3_IrqHandler\
                PROC
                EXPORT  Uart3_IrqHandler         [WEAK]
                LDR     R0, =Uart3_DriverIrqHandler
                BX      R0
                ENDP

Uart4_IrqHandler\
                PROC
                EXPORT  Uart4_IrqHandler         [WEAK]
                LDR     R0, =Uart4_DriverIrqHandler
                BX      R0
                ENDP

Uart5_IrqHandler\
                PROC
                EXPORT  Uart5_IrqHandler         [WEAK]
                LDR     R0, =Uart5_DriverIrqHandler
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

Can2_BusOff_IrqHandler\
                PROC
                EXPORT  Can2_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can2_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can2_Err_IrqHandler\
                PROC
                EXPORT  Can2_Err_IrqHandler         [WEAK]
                LDR     R0, =Can2_Err_DriverIrqHandler
                BX      R0
                ENDP

Can2_PnWake_IrqHandler\
                PROC
                EXPORT  Can2_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can2_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb0_IrqHandler\
                PROC
                EXPORT  Can2_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb1_IrqHandler\
                PROC
                EXPORT  Can2_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can2_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can2_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can2_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can2_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can2_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can2_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can2_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can2_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can3_BusOff_IrqHandler\
                PROC
                EXPORT  Can3_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can3_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can3_Err_IrqHandler\
                PROC
                EXPORT  Can3_Err_IrqHandler         [WEAK]
                LDR     R0, =Can3_Err_DriverIrqHandler
                BX      R0
                ENDP

Can3_PnWake_IrqHandler\
                PROC
                EXPORT  Can3_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can3_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb0_IrqHandler\
                PROC
                EXPORT  Can3_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb1_IrqHandler\
                PROC
                EXPORT  Can3_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can3_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can3_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can3_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can3_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can3_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can3_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can3_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can3_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can4_BusOff_IrqHandler\
                PROC
                EXPORT  Can4_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can4_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can4_Err_IrqHandler\
                PROC
                EXPORT  Can4_Err_IrqHandler         [WEAK]
                LDR     R0, =Can4_Err_DriverIrqHandler
                BX      R0
                ENDP

Can4_PnWake_IrqHandler\
                PROC
                EXPORT  Can4_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can4_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb0_IrqHandler\
                PROC
                EXPORT  Can4_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb1_IrqHandler\
                PROC
                EXPORT  Can4_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can4_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can4_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can4_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can4_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can4_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can4_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can4_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can4_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can5_BusOff_IrqHandler\
                PROC
                EXPORT  Can5_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can5_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can5_Err_IrqHandler\
                PROC
                EXPORT  Can5_Err_IrqHandler         [WEAK]
                LDR     R0, =Can5_Err_DriverIrqHandler
                BX      R0
                ENDP

Can5_PnWake_IrqHandler\
                PROC
                EXPORT  Can5_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can5_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb0_IrqHandler\
                PROC
                EXPORT  Can5_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb1_IrqHandler\
                PROC
                EXPORT  Can5_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can5_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can5_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can5_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can5_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can5_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can5_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can5_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can5_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can6_BusOff_IrqHandler\
                PROC
                EXPORT  Can6_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can6_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can6_Err_IrqHandler\
                PROC
                EXPORT  Can6_Err_IrqHandler         [WEAK]
                LDR     R0, =Can6_Err_DriverIrqHandler
                BX      R0
                ENDP

Can6_PnWake_IrqHandler\
                PROC
                EXPORT  Can6_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can6_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb0_IrqHandler\
                PROC
                EXPORT  Can6_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb1_IrqHandler\
                PROC
                EXPORT  Can6_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can6_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can6_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can6_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can6_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can6_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can6_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can6_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can6_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Can7_BusOff_IrqHandler\
                PROC
                EXPORT  Can7_BusOff_IrqHandler         [WEAK]
                LDR     R0, =Can7_BusOff_DriverIrqHandler
                BX      R0
                ENDP

Can7_Err_IrqHandler\
                PROC
                EXPORT  Can7_Err_IrqHandler         [WEAK]
                LDR     R0, =Can7_Err_DriverIrqHandler
                BX      R0
                ENDP

Can7_PnWake_IrqHandler\
                PROC
                EXPORT  Can7_PnWake_IrqHandler         [WEAK]
                LDR     R0, =Can7_PnWake_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb0_IrqHandler\
                PROC
                EXPORT  Can7_Mb0_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb0_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb1_IrqHandler\
                PROC
                EXPORT  Can7_Mb1_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb1_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb2To3_IrqHandler\
                PROC
                EXPORT  Can7_Mb2To3_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb2To3_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb4To7_IrqHandler\
                PROC
                EXPORT  Can7_Mb4To7_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb4To7_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb8To15_IrqHandler\
                PROC
                EXPORT  Can7_Mb8To15_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb8To15_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb16To31_IrqHandler\
                PROC
                EXPORT  Can7_Mb16To31_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb16To31_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb32To47_IrqHandler\
                PROC
                EXPORT  Can7_Mb32To47_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb32To47_DriverIrqHandler
                BX      R0
                ENDP

Can7_Mb48To63_IrqHandler\
                PROC
                EXPORT  Can7_Mb48To63_IrqHandler         [WEAK]
                LDR     R0, =Can7_Mb48To63_DriverIrqHandler
                BX      R0
                ENDP

Xspi_IrqHandler\
                PROC
                EXPORT  Xspi_IrqHandler         [WEAK]
                LDR     R0, =Xspi_DriverIrqHandler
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

Tim3_Ch_IrqHandler\
                PROC
                EXPORT  Tim3_Ch_IrqHandler         [WEAK]
                LDR     R0, =Tim3_Ch_DriverIrqHandler
                BX      R0
                ENDP

Tim3_Fault_IrqHandler\
                PROC
                EXPORT  Tim3_Fault_IrqHandler         [WEAK]
                LDR     R0, =Tim3_Fault_DriverIrqHandler
                BX      R0
                ENDP

Tim3_Overflow_IrqHandler\
                PROC
                EXPORT  Tim3_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Tim3_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Tim3_Rlfl_IrqHandler\
                PROC
                EXPORT  Tim3_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Tim3_Rlfl_DriverIrqHandler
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

Tdg1_Tco_IrqHandler\
                PROC
                EXPORT  Tdg1_Tco_IrqHandler         [WEAK]
                LDR     R0, =Tdg1_Tco_DriverIrqHandler
                BX      R0
                ENDP

Tdg1_Err_IrqHandler\
                PROC
                EXPORT  Tdg1_Err_IrqHandler         [WEAK]
                LDR     R0, =Tdg1_Err_DriverIrqHandler
                BX      R0
                ENDP

I2s0_IrqHandler\
                PROC
                EXPORT  I2s0_IrqHandler         [WEAK]
                LDR     R0, =I2s0_DriverIrqHandler
                BX      R0
                ENDP

I2s1_IrqHandler\
                PROC
                EXPORT  I2s1_IrqHandler         [WEAK]
                LDR     R0, =I2s1_DriverIrqHandler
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

Mcpwm0_Ch_IrqHandler\
                PROC
                EXPORT  Mcpwm0_Ch_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm0_Ch_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm0_Fault_IrqHandler\
                PROC
                EXPORT  Mcpwm0_Fault_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm0_Fault_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm0_Overflow_IrqHandler\
                PROC
                EXPORT  Mcpwm0_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm0_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm0_Rlfl_IrqHandler\
                PROC
                EXPORT  Mcpwm0_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm0_Rlfl_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm1_Ch_IrqHandler\
                PROC
                EXPORT  Mcpwm1_Ch_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm1_Ch_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm1_Fault_IrqHandler\
                PROC
                EXPORT  Mcpwm1_Fault_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm1_Fault_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm1_Overflow_IrqHandler\
                PROC
                EXPORT  Mcpwm1_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm1_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm1_Rlfl_IrqHandler\
                PROC
                EXPORT  Mcpwm1_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm1_Rlfl_DriverIrqHandler
                BX      R0
                ENDP

Adc0_IrqHandler\
                PROC
                EXPORT  Adc0_IrqHandler         [WEAK]
                LDR     R0, =Adc0_DriverIrqHandler
                BX      R0
                ENDP

Adc1_IrqHandler\
                PROC
                EXPORT  Adc1_IrqHandler         [WEAK]
                LDR     R0, =Adc1_DriverIrqHandler
                BX      R0
                ENDP

Cmp0_IrqHandler\
                PROC
                EXPORT  Cmp0_IrqHandler         [WEAK]
                LDR     R0, =Cmp0_DriverIrqHandler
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

Sent0_IrqHandler\
                PROC
                EXPORT  Sent0_IrqHandler         [WEAK]
                LDR     R0, =Sent0_DriverIrqHandler
                BX      R0
                ENDP

Sent1_IrqHandler\
                PROC
                EXPORT  Sent1_IrqHandler         [WEAK]
                LDR     R0, =Sent1_DriverIrqHandler
                BX      R0
                ENDP

Tdg2_Tco_IrqHandler\
                PROC
                EXPORT  Tdg2_Tco_IrqHandler         [WEAK]
                LDR     R0, =Tdg2_Tco_DriverIrqHandler
                BX      R0
                ENDP

Tdg2_Err_IrqHandler\
                PROC
                EXPORT  Tdg2_Err_IrqHandler         [WEAK]
                LDR     R0, =Tdg2_Err_DriverIrqHandler
                BX      R0
                ENDP

Adc2_IrqHandler\
                PROC
                EXPORT  Adc2_IrqHandler         [WEAK]
                LDR     R0, =Adc2_DriverIrqHandler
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

Spi4_Txae_IrqHandler\
                PROC
                EXPORT  Spi4_Txae_IrqHandler         [WEAK]
                LDR     R0, =Spi4_Txae_DriverIrqHandler
                BX      R0
                ENDP

Spi4_Txo_IrqHandler\
                PROC
                EXPORT  Spi4_Txo_IrqHandler         [WEAK]
                LDR     R0, =Spi4_Txo_DriverIrqHandler
                BX      R0
                ENDP

Spi4_Rxaf_IrqHandler\
                PROC
                EXPORT  Spi4_Rxaf_IrqHandler         [WEAK]
                LDR     R0, =Spi4_Rxaf_DriverIrqHandler
                BX      R0
                ENDP

Spi4_Rxu_IrqHandler\
                PROC
                EXPORT  Spi4_Rxu_IrqHandler         [WEAK]
                LDR     R0, =Spi4_Rxu_DriverIrqHandler
                BX      R0
                ENDP

Spi4_Eoj_IrqHandler\
                PROC
                EXPORT  Spi4_Eoj_IrqHandler         [WEAK]
                LDR     R0, =Spi4_Eoj_DriverIrqHandler
                BX      R0
                ENDP

Spi4_Err_IrqHandler\
                PROC
                EXPORT  Spi4_Err_IrqHandler         [WEAK]
                LDR     R0, =Spi4_Err_DriverIrqHandler
                BX      R0
                ENDP

Spi5_Txae_IrqHandler\
                PROC
                EXPORT  Spi5_Txae_IrqHandler         [WEAK]
                LDR     R0, =Spi5_Txae_DriverIrqHandler
                BX      R0
                ENDP

Spi5_Txo_IrqHandler\
                PROC
                EXPORT  Spi5_Txo_IrqHandler         [WEAK]
                LDR     R0, =Spi5_Txo_DriverIrqHandler
                BX      R0
                ENDP

Spi5_Rxaf_IrqHandler\
                PROC
                EXPORT  Spi5_Rxaf_IrqHandler         [WEAK]
                LDR     R0, =Spi5_Rxaf_DriverIrqHandler
                BX      R0
                ENDP

Spi5_Rxu_IrqHandler\
                PROC
                EXPORT  Spi5_Rxu_IrqHandler         [WEAK]
                LDR     R0, =Spi5_Rxu_DriverIrqHandler
                BX      R0
                ENDP

Spi5_Eoj_IrqHandler\
                PROC
                EXPORT  Spi5_Eoj_IrqHandler         [WEAK]
                LDR     R0, =Spi5_Eoj_DriverIrqHandler
                BX      R0
                ENDP

Spi5_Err_IrqHandler\
                PROC
                EXPORT  Spi5_Err_IrqHandler         [WEAK]
                LDR     R0, =Spi5_Err_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm2_Ch_IrqHandler\
                PROC
                EXPORT  Mcpwm2_Ch_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm2_Ch_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm2_Fault_IrqHandler\
                PROC
                EXPORT  Mcpwm2_Fault_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm2_Fault_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm2_Overflow_IrqHandler\
                PROC
                EXPORT  Mcpwm2_Overflow_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm2_Overflow_DriverIrqHandler
                BX      R0
                ENDP

Mcpwm2_Rlfl_IrqHandler\
                PROC
                EXPORT  Mcpwm2_Rlfl_IrqHandler         [WEAK]
                LDR     R0, =Mcpwm2_Rlfl_DriverIrqHandler
                BX      R0
                ENDP

I2c2_IrqHandler\
                PROC
                EXPORT  I2c2_IrqHandler         [WEAK]
                LDR     R0, =I2c2_DriverIrqHandler
                BX      R0
                ENDP

I2c3_IrqHandler\
                PROC
                EXPORT  I2c3_IrqHandler         [WEAK]
                LDR     R0, =I2c3_DriverIrqHandler
                BX      R0
                ENDP

Default_Handler PROC
                EXPORT  Dma_Ch0_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch1_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch2_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch3_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch4_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch5_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch6_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch7_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch8_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch9_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch10_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch11_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch12_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch13_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch14_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Ch15_DriverIrqHandler         [WEAK]
                EXPORT  Dma_Err_DriverIrqHandler         [WEAK]
                EXPORT  Dflash_CmdComplete_DriverIrqHandler         [WEAK]
                EXPORT  Dflash_Ecc_DriverIrqHandler         [WEAK]
                EXPORT  Pmu_DriverIrqHandler         [WEAK]
                EXPORT  Wdog_DriverIrqHandler         [WEAK]
                EXPORT  Ewdt_DriverIrqHandler         [WEAK]
                EXPORT  Srmc_DriverIrqHandler         [WEAK]
                EXPORT  I2c0_DriverIrqHandler         [WEAK]
                EXPORT  I2c1_DriverIrqHandler         [WEAK]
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
                EXPORT  Spi2_Txae_DriverIrqHandler         [WEAK]
                EXPORT  Spi2_Txo_DriverIrqHandler         [WEAK]
                EXPORT  Spi2_Rxaf_DriverIrqHandler         [WEAK]
                EXPORT  Spi2_Rxu_DriverIrqHandler         [WEAK]
                EXPORT  Spi2_Eoj_DriverIrqHandler         [WEAK]
                EXPORT  Spi2_Err_DriverIrqHandler         [WEAK]
                EXPORT  Spi3_Txae_DriverIrqHandler         [WEAK]
                EXPORT  Spi3_Txo_DriverIrqHandler         [WEAK]
                EXPORT  Spi3_Rxaf_DriverIrqHandler         [WEAK]
                EXPORT  Spi3_Rxu_DriverIrqHandler         [WEAK]
                EXPORT  Spi3_Eoj_DriverIrqHandler         [WEAK]
                EXPORT  Spi3_Err_DriverIrqHandler         [WEAK]
                EXPORT  Uart0_DriverIrqHandler         [WEAK]
                EXPORT  Uart1_DriverIrqHandler         [WEAK]
                EXPORT  Uart2_DriverIrqHandler         [WEAK]
                EXPORT  Uart3_DriverIrqHandler         [WEAK]
                EXPORT  Uart4_DriverIrqHandler         [WEAK]
                EXPORT  Uart5_DriverIrqHandler         [WEAK]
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
                EXPORT  Can2_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can2_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can2_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can3_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can3_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can3_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can4_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can4_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can4_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can5_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can5_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can5_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can6_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can6_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can6_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Can7_BusOff_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Err_DriverIrqHandler         [WEAK]
                EXPORT  Can7_PnWake_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb0_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb1_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb2To3_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb4To7_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb8To15_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb16To31_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb32To47_DriverIrqHandler         [WEAK]
                EXPORT  Can7_Mb48To63_DriverIrqHandler         [WEAK]
                EXPORT  Xspi_DriverIrqHandler         [WEAK]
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
                EXPORT  Tim3_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Tim3_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Tim3_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Tim3_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  Tdg0_Tco_DriverIrqHandler         [WEAK]
                EXPORT  Tdg0_Err_DriverIrqHandler         [WEAK]
                EXPORT  Tdg1_Tco_DriverIrqHandler         [WEAK]
                EXPORT  Tdg1_Err_DriverIrqHandler         [WEAK]
                EXPORT  I2s0_DriverIrqHandler         [WEAK]
                EXPORT  I2s1_DriverIrqHandler         [WEAK]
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
                EXPORT  Mcpwm0_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm0_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm0_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm0_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm1_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm1_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm1_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm1_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  Adc0_DriverIrqHandler         [WEAK]
                EXPORT  Adc1_DriverIrqHandler         [WEAK]
                EXPORT  Cmp0_DriverIrqHandler         [WEAK]
                EXPORT  Scm_FpuErr_DriverIrqHandler         [WEAK]
                EXPORT  Scm_CacheErr_DriverIrqHandler         [WEAK]
                EXPORT  Hmac_DriverIrqHandler         [WEAK]
                EXPORT  Sent0_DriverIrqHandler         [WEAK]
                EXPORT  Sent1_DriverIrqHandler         [WEAK]
                EXPORT  Tdg2_Tco_DriverIrqHandler         [WEAK]
                EXPORT  Tdg2_Err_DriverIrqHandler         [WEAK]
                EXPORT  Adc2_DriverIrqHandler         [WEAK]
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
                EXPORT  Spi4_Txae_DriverIrqHandler         [WEAK]
                EXPORT  Spi4_Txo_DriverIrqHandler         [WEAK]
                EXPORT  Spi4_Rxaf_DriverIrqHandler         [WEAK]
                EXPORT  Spi4_Rxu_DriverIrqHandler         [WEAK]
                EXPORT  Spi4_Eoj_DriverIrqHandler         [WEAK]
                EXPORT  Spi4_Err_DriverIrqHandler         [WEAK]
                EXPORT  Spi5_Txae_DriverIrqHandler         [WEAK]
                EXPORT  Spi5_Txo_DriverIrqHandler         [WEAK]
                EXPORT  Spi5_Rxaf_DriverIrqHandler         [WEAK]
                EXPORT  Spi5_Rxu_DriverIrqHandler         [WEAK]
                EXPORT  Spi5_Eoj_DriverIrqHandler         [WEAK]
                EXPORT  Spi5_Err_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm2_Ch_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm2_Fault_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm2_Overflow_DriverIrqHandler         [WEAK]
                EXPORT  Mcpwm2_Rlfl_DriverIrqHandler         [WEAK]
                EXPORT  I2c2_DriverIrqHandler         [WEAK]
                EXPORT  I2c3_DriverIrqHandler         [WEAK]
                EXPORT  Reserved239_IrqHandler         [WEAK]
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
        B .
        ENDP
        ALIGN
        END
