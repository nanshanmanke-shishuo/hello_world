/**************************************************************************************************/
/**
 * @file      : Trng_Drv.h
 * @brief     : Trng driver module header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef TRNG_DRV_H
#define TRNG_DRV_H

#include "Common_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TRNG
 *  @{
 */

/** @defgroup Trng_Public_MacroDefinition
 *  @{
 */

/** @} end of group Trng_Public_MacroDefinition */

/** @defgroup Trng_Public_TypeDefinition
 *  @{
 */

/**
 * @brief TRNG status type definition
 */
typedef enum
{
    TRNG_IDLE = 0U, /*!< The TRNG IP is ready to accept a new operation */
    TRNG_BUSY       /*!< The TRNG IP is busy */
} Trng_StatusType;

/**
 * @brief TRNG interrupt type definition
 */
typedef enum
{
    TRNG_INT_SEEDGEN = 0U, /*!< Seed generation interrupt index */
    TRNG_INT_MONOBITFAIL,  /*!< Monobit test failure interrupt index */
    TRNG_INT_RUNFAIL,      /*!< Run test failure interrupt index */
    TRNG_INT_LONGRUNFAIL,  /*!< Long run test failure interrupt index */
    TRNG_INT_POKERFAIL,    /*!< Poker test failure interrupt index */
    TRNG_INT_ALL           /*!< All interrupt index */
} Trng_IntType;

/**
 * @brief Pseudorandom number generation configuration
 */
typedef struct
{
    uint8 FlyingTestType;          /*!< Flying test type: recommend 0x0fU (enable all tests)
                                        bit0: monobit test
                                        bit1: run test
                                        bit2: long run test
                                        bit3: poker test */
    uint32 PersonalizationString0; /*!< Personalization string0 */
    uint32 PersonalizationString1; /*!< Personalization string1 */
    uint32 AdditionalInput0;       /*!< Additional input string0 */
    uint32 AdditionalInput1;       /*!< Additional input string1 */
    uint8  ReseedInterval;         /*!< Reseed interval */
} Trng_ConfigType;

/** @} end of group Trng_Public_TypeDefinition */

/** @defgroup Trng_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Trng_Global_VariableDeclaration */

/** @defgroup Trng_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Get TRNG status
 *
 * @param[in]  none
 *
 * @return     Trng_StatusType: TRNG status type.
 * @retval     TRNG_IDLE: The TRNG IP is ready to accept a new operation.
 * @retval     TRNG_BUSY: The TRNG IP is busy.
 *
 */
Trng_StatusType Trng_GetStatus(void);

/**
 * @brief      TRNG configuration function
 *
 * @param[in]  ConfigPtr: Point to configuration structure.
 *
 * @return     Common_ResultStatusType: Result of TRNG configure operation.
 * @retval     COMMON_ERR: Failed to configure TRNG.
 * @retval     COMMON_SUCC: Succeed to configure TRNG.
 *
 * @note       1) If the TRNG is already working, the user needs to first call the
 *                Trng_Disable() to disable the TRNG.
 *             2) ConfigPtr->ReseedInterval is the number of outputs that are produced during
 *                a seed period. One output is equal to getting 128bit length random data.
 *                When set to 0, no random data will be generated.
 *             3) Recommended enable all flying tests.
 *                Users can pass into the combination of several flying tests.
 *
 */
Common_ResultStatusType Trng_Config(const Trng_ConfigType *const ConfigPtr);

/**
 * @brief      Slightly adjust the frequency of sampling from entropy source function
 *
 * @param[in]  Offset: Offset value.
 *
 * @return     none
 *
 * @note       1) The user needs to call this function only if the seed is difficult to
 *                pass the flying test.
 *             2) Adjust the time(function clock period) before Trng_Enable() and after
 *                Trng_Config().
 *
 */
void Trng_AdjustSampleFrequency(const uint8 Offset);

/**
 * @brief      Adjust the interval cycle of sampling from entropy source function
 *
 * @param[in]  Offset: Offset value.
 *
 * @return     none
 *
 * @note       1) Adjust the interval cycle between sampling 1 bit from entropy source.
 *             2) The adjustment value will not exceed 15.
 *             3) Call this API before Trng_Enable() and after Trng_Config().
 *
 */
void Trng_AdjustSampleDiv(const uint8 Offset);

/**
 * @brief      Enable TRNG function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_Enable(void);

/**
 * @brief      Disable TRNG function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_Disable(void);

/**
 * @brief      Manually update the seed function
 *
 * @param[in]  none
 *
 * @return     none
 *
 */
void Trng_Reseed(void);

/**
 * @brief      Get 16-bit random data function
 *
 * @param[out] RandomPtr: Point to the buffer holding random data.
 *
 * @return     Common_ResultStatusType: Result of getting CTR-DRBG random data.
 * @retval     COMMON_ERR: The CTR-DRBG random data is invalid or RandomPtr is NULL.
 * @retval     COMMON_SUCC: Get CTR-DRBG random data successfully.
 *
 */
Common_ResultStatusType Trng_GetRandom(uint16 *const RandomPtr);

/**
 * @brief      Get TRNG interrupt flag function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: Can not be imported because can not get all interrupts
 *                                      status at once
 *
 * @return     Common_IntStatusType: Whether an interrupt is asserted or not.
 * @retval     COMMON_RESET: Interrupt is not asserted.
 * @retval     COMMON_SET : Interrupt is asserted.
 *
 */
Common_IntStatusType Trng_GetIntStatus(const Trng_IntType IntType);

/**
 * @brief      Clear TRNG interrupt flag function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: All interrupts.
 *
 * @return     none
 *
 */
void Trng_ClearIntStatus(const Trng_IntType IntType);

/**
 * @brief      Set interrupt mask function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: All interrupts
 * @param[in]  IntMask: Interrupt mask:
 *                      - COMMON_UNMASK: Unmask
 *                      - COMMON_MASK: Mask
 *
 * @return     none
 *
 */
void Trng_IntMask(const Trng_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Install interrupt callback function
 *
 * @param[in]  IntType: Interrupt type:
 *                      - TRNG_INT_SEEDGEN: Seed generation interrupt
 *                      - TRNG_INT_MONOBITFAIL: Monobit test failure interrupt
 *                      - TRNG_INT_RUNFAIL: Run test failure interrupt
 *                      - TRNG_INT_LONGRUNFAIL: Long run test failure interrupt
 *                      - TRNG_INT_POKERFAIL: Poker test failure interrupt
 *                      - TRNG_INT_ALL: Can not be imported because can not install all interrupts
 *                                      callback functions at once
 * @param[in]  CallbackFuncPtr: Indicate callback function pointer.
 *
 * @return     Common_ResultStatusType: The result of installing interrupt callback function.
 * @retval     COMMON_ERR: Install failure.
 * @retval     COMMON_SUCC: Install successfully.
 *
 */
Common_ResultStatusType Trng_InstallCallBackFunc(const Trng_IntType    IntType,
                                                 Isr_CbFuncType *const CallbackFuncPtr);

/** @} end of group Trng_Public_FunctionDeclaration */

/** @} end of group TRNG */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* TRNG_DRV_H */
