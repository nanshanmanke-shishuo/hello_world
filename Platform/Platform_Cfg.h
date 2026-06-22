/**************************************************************************************************/
/**
 * @file      : Platform_Cfg.h
 * @brief     : Z20K148MS platform config header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef PLATFORM_CFG_H
#define PLATFORM_CFG_H

/**
 *  @brief Timeout configuration parameter
 */
#define FLASH_CMD_FUNC_IN_RAM 1U                   /* Flash cmd functions are RAM functions */

#define CAN_TIMEOUT_WAIT_CNT_1 5000000U            /* CAN timeout value1*/
#define CAN_TIMEOUT_WAIT_CNT_2 10000U              /* CAN timeout value2*/
#define CAN_TIMEOUT_WAIT_CNT_3 1000000U            /* CAN timeout value3*/
#define CAN_WAIT_MB_NOT_BUSY 1U                    /* If enabled, the CAN_GetMsgBuff will wait \
                                                        until MB is not busy before reading data. \
                                                        Otherwise, if MB code is busy(CODE[0]=1), \
                                                        the current message may have data \
                                                        consistency issue and should be discarded.*/

#define CAN_TIMEOUT_WAIT_MB_NOT_BUSY 0U            /* CAN wait MB not busy timeout value. This \
                                                        default value is 0, which means if MB is \
                                                        busy then do nothing and the MB will be \
                                                        serviced in the next ISR. For the maximum \
                                                        hardware timeout duration, please refer to \
                                                        the RM. */


#define FLASH_TIMEOUT_WAIT_CNT           1440000U  /* Flash timeout value*/
#define FLASH_TIMEOUT_WAIT_CNT_ERASE_ALL 72000000U /* Flash erase timeout value*/
#define FLASH_TIMEOUT_ABORT_WAIT_CNT     300U      /* Flash abort timeout value*/

#define XSPI_TIMEOUT_WAIT_CNT           1440000U  /* Xspi timeout value*/

#define CLK_TIMEOUT_WAIT_CNT 50000U                /* Clock timeout value, this default value      \
                                                      is about 22.501ms waiting for clocks         \
                                                      besides of OSC32K to be ready*/
#define CLK_TIMEOUT_WAIT_CNT_OSC32K 6000000U       /* OSC32K timeout value, this default           \
                                                      value is about 2.500s waiting for OSC32K     \
                                                      clock to be ready*/
#define WDOG_WAITCONFIG_GOING_CNT 0xFFFFFU         /* WDOG config timeout value*/

#define ADC_TIMEOUT_WAIT_CNT_SWRST 10U             /* ADC timeout value for software reset */
#define ADC_TIMEOUT_GROUP_ABORT    10000U          /* ADC timeout value for group abortion */

#define TDG_TIMEOUT_WAIT_CNT 10000U                /* TDG timeout value */

#define RTC_TIMEOUT_WAIT_CNT 11500U                /* RTC software reset timeout waiting value.    \
                                                      This default value is about 1 ms. */

#define AES_TIMEOUT_WAIT_CNT 50U                   /* AES operation timeout value,\
                                                      is about 17us waiting for one AES      \
                                                      operation complete. */

#define TRNG_TIMEOUT_WAIT_CNT 40000U               /* TRNG operation timeout value when reseed     \
                                                      successfully, this default value is about    \
                                                      6.7ms waiting for random data generation */

#define HMAC_TIMEOUT_WAIT_CNT 300U                 /* HMAC operation timeout value,\
                                                      is about 60us waiting for one 1024bit block      \
                                                      calculation complete. */

#define KMU_TIMEOUT_WAIT_CNT 10000000U             /* KMU timeout value, \
                                                      is about 4.4s waiting for sector program \
                                                      besides of OSC32K to be ready. */

#define PKC_RSA_TIMEOUT_WAIT_CNT 80000000U         /* PKC RSA operation timeout value */
#define PKC_ECC_TIMEOUT_WAIT_CNT 800000U           /* PKC ECC operation timeout value */

#define SCM_SRAM_INIT_TIMEOUT_WAIT_CNT 1000U       /*SRAM init done timeout waitting value*/

#define SCM_SRAM_INIT_DONE_CLEARED_WAIT_CNT 4U     /* SRAM init done cleared wait counter*/

#define DFLASH_PROGRAM_VERIFICATION_ENABLED     1   /* Flash program verification enable.\
                                                       If DFLASH_PROGRAM_VERIFICATION_ENABLED is 1,\
                                                       Flash_Compare shall be called to verify the \
                                                       correctness of the written data.\
                                                       If not, the correctness of programmed data\
                                                       needs to be ensured by users.*/
#define DFLASH_ERASE_VERIFICATION_ENABLED       1   /* Flash erase verification enable.\
                                                       If DFLASH_ERASE_VERIFICATION_ENABLED is 1,\
                                                       Flash_SectorBlankCheck shall be called to \
                                                       verify the blankness of the erased area.\
                                                       If not, the blankness of erased flash array \
                                                       needs to be ensured by users.*/

#define PFLASH_PROGRAM_VERIFICATION_ENABLED     1   /* Flash program verification enable.\
                                                       If PFLASH_PROGRAM_VERIFICATION_ENABLED is 1,\
                                                       Flash_Compare shall be called to verify the \
                                                       correctness of the written data.\
                                                       If not, the correctness of programmed data\
                                                       needs to be ensured by users.*/
#define PFLASH_ERASE_VERIFICATION_ENABLED       1   /* Flash erase verification enable.\
                                                       If PFLASH_ERASE_VERIFICATION_ENABLED is 1,\
                                                       Flash_SectorBlankCheck shall be called to \
                                                       verify the blankness of the erased area.\
                                                       If not, the blankness of erased flash array \
                                                       needs to be ensured by users.*/

static inline void Assert(void)
{
    /* Do nothing */
    for (;;)
    {
        /*User or application must add logic code to tackle this situation.*/
    }
}

#endif /* PLATFORM_CFG_H */
