/**************************************************************************************************/
/**
 * @file      : Pkc_Drv.h
 * @brief     : Pkc module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef PKC_DRV_H
#define PKC_DRV_H

#include "Common_Drv.h"
#include "Kmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PKC
 *  @{
 */

/** @defgroup Pkc_Public_MacroDefinition
 *  @{
 */

/**
 * @brief PKC reuse parameters macro definition
 */
#define PKC_DRV_KEY_NOT_REUSE 0U
#define PKC_DRV_KEY_REUSE     1U

/**
 * @brief PKC supports key size macro definition
 */
#define PKC_DRV_RSA_2048_WORD_SIZE 64U
#define PKC_DRV_RSA_3072_WORD_SIZE 96U
#define PKC_DRV_RSA_4096_WORD_SIZE 128U
#define PKC_DRV_ECC_KEY_WORD_SIZE  8U

/**
 * @brief PKC work mode type macro definition
 */
#define PKC_DRV_RSA_ALG_MODE      0U /*!< PKC RSA algorithm mode */
#define PKC_DRV_SM2_ALG_MODE      1U /*!< PKC SM2 algorithm mode */
#define PKC_DRV_ECC_ALG_MODE      2U /*!< PKC ECC algorithm mode */
#define PKC_DRV_MULPOINT_ALG_MODE 3U /*!< PKC MULPOINT algorithm mode */

/**
 * @brief PKC result status type definition
 */
#define PKC_SUCCESS               0U /*!< PKC success type */
#define PKC_ERR_INVALID_PARA      1U /*!< PKC parameter invalid error type */
#define PKC_ERR_INVALID_KEY       2U /*!< PKC key invalid error type */
#define PKC_ERR_ECC_SINGLE_BIT    3U /*!< PKC ECC single bit error type */
#define PKC_ERR_ECC_MULTI_BIT     4U /*!< PKC ECC multi bit error type */
#define PKC_ERR_OPERATION_TIMEOUT 5U /*!< PKC operation timeout error type  */
#define PKC_ERR_KMU_KEY_LOAD                                                                       \
    15U /*!< PKC load KMU key error type, compatible with Pkcs1 error                              \
             codes */

/** @} end of group Pkc_Public_MacroDefinition */

/** @defgroup Pkc_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief PKC driver API return type definition.
 */
typedef uint32 Pkc_ReturnType;

/**
 * @brief PKC RSA work mode type definition
 */
typedef enum
{
    PKC_DRV_MODE_RSA_2048 = 1U, /*!< PKC RSA 2048 work mode */
    PKC_DRV_MODE_RSA_3072 = 2U, /*!< PKC RSA 3072 work mode */
    PKC_DRV_MODE_RSA_4096 = 3U  /*!< PKC RSA 4096 work mode */
} Pkc_RsaWorkModeType;

/**
 * @brief PKC interrupt type definition
 */
typedef enum
{
    PKC_INT_OPERATION_DONE = 0U,   /*!< PKC operation done interrupt type */
    PKC_INT_MEM0_ECC_SINGLE = 1U,  /*!< PKC MEM0 single ECC interrupt type */
    PKC_INT_MEM0_ECC_DOUBLE = 2U,  /*!< PKC MEM0 double ECC interrupt type */
    PKC_INT_MEM1_ECC_SINGLE = 3U,  /*!< PKC MEM1 single ECC interrupt type */
    PKC_INT_MEM1_ECC_DOUBLE = 4U,  /*!< PKC MEM1 double ECC interrupt type */
    PKC_INT_MEM2_ECC_SINGLE = 5U,  /*!< PKC MEM2 single ECC interrupt type */
    PKC_INT_MEM2_ECC_DOUBLE = 6U,  /*!< PKC MEM2 double ECC interrupt type */
    PKC_INT_MEM3_ECC_SINGLE = 7U,  /*!< PKC MEM3 single ECC interrupt type */
    PKC_INT_MEM3_ECC_DOUBLE = 8U,  /*!< PKC MEM3 double ECC interrupt type */
    PKC_INT_MEM4_ECC_SINGLE = 9U,  /*!< PKC MEM4 single ECC interrupt type */
    PKC_INT_MEM4_ECC_DOUBLE = 10U, /*!< PKC MEM4 double ECC interrupt type */
    PKC_INT_MEM5_ECC_SINGLE = 11U, /*!< PKC MEM5 single ECC interrupt type */
    PKC_INT_MEM5_ECC_DOUBLE = 12U, /*!< PKC MEM5 double ECC interrupt type */
    PKC_INT_ALL = 13U              /*!< PKC interrupt all type */
} Pkc_IntType;

/**
 * @brief PKC RSA exponent struct type definition
 */
typedef struct
{
    const uint32    *NPtr;        /*!< Public modulus (n) */
    uint32           NWordSize;   /*!< Size in words of 32-bits length of public modulus */
    const uint32    *ExpPtr;      /*!< Exponent parameter (e or d) */
    uint32           ExpWordSize; /*!< Size in words of 32-bits length of exponent */
    Kmu_KeyInfoType *KeyInfoPtr;  /*!< The KMU key information */
} Pkc_ExponentType;

/**
 * @brief PKC signature parameters struct type definition
 */
typedef struct
{
    uint32                 AlgMode;     /*!< The algorithm mode of PKC */
    uint32                 ParaReuse;   /*!< Indicate parameters if reuse */
    const uint32          *PPtr;        /*!< The Ecc curve parameter (p) */
    const uint32          *APtr;        /*!< The Ecc curve parameter (a) */
    const uint32          *NPtr;        /*!< The Ecc curve parameter (n) */
    const uint32          *PxPtr;       /*!< The x-coordinate of Ecc curve base point (P) */
    const uint32          *PyPtr;       /*!< The y-coordinate of Ecc curve base point (P) */
    const uint32          *DPtr;        /*!< The Ecc private key (d) */
    uint32                 KeyWordSize; /*!< Size in word of key */
    const uint32          *EkPtr;       /*!< The input random value (ek) */
    uint32                 EkWordSize;  /*!< Size in word of random value (ek) */
    const Kmu_KeyInfoType *KeyInfoPtr;  /*!< The KMU key information */
} Pkc_SignParaType;

/**
 * @brief PKC signature verification parameters struct type definition
 */
typedef struct
{
    uint32        AlgMode;     /*!< The algorithm mode of PKC */
    uint32        ParaReuse;   /*!< Indicate parameters if reuse */
    const uint32 *PPtr;        /*!< The Ecc curve parameter (p) */
    const uint32 *APtr;        /*!< The Ecc curve parameter (a) */
    const uint32 *NPtr;        /*!< The Ecc curve parameter (n) */
    const uint32 *PxPtr;       /*!< The x-coordinate of Ecc curve base point (P) */
    const uint32 *PyPtr;       /*!< The y-coordinate of Ecc curve base point (P) */
    const uint32 *QxPtr;       /*!< The x-coordinate of Ecc public key (Q) */
    const uint32 *QyPtr;       /*!< The y-coordinate of Ecc public key (Q) */
    uint32        KeyWordSize; /*!< Size in word of key */
    uint32       *RPtr;        /*!< The input signature value (r) */
    uint32       *SPtr;        /*!< The input signature value (s) */
} Pkc_VerifyParaType;

/**
 * @brief PKC mulpoint parameters struct type definition
 */
typedef struct
{
    uint32        ParaReuse;   /*!< Indicate parameters if reuse */
    const uint32 *PPtr;        /*!< The Ecc curve parameter (p) */
    const uint32 *APtr;        /*!< The Ecc curve parameter (a) */
    const uint32 *PxPtr;       /*!< The x-coordinate of Ecc point (P) */
    const uint32 *PyPtr;       /*!< The y-coordinate of Ecc point (P) */
    uint32        KeyWordSize; /*!< Size in byte of key */
    const uint32 *KPtr;        /*!< The input long integer of mulpoint parameter (k) */
    uint32        KWordSize;   /*!< Size in byte of (k) */
} Pkc_MulPointParaType;

/** @} end of group Pkc_Public_TypeDefinition  */

/** @defgroup Pkc_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Pkc_Global_VariableDeclaration */

/** @defgroup Pkc_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Check PKC modulus N size.
 *
 * @param[in]  NWordSize: The word size of modulus N.
 *
 * @return     boolean: Check status.
 * @retval     TRUE: The size of modulus N is valid.
 * @retval     FALSE: The size of modulus N is invalid.
 */
boolean Pkc_CheckNValid(const uint32 NWordSize);

/**
 * @brief      Install PKC interrupt callback function.
 *             For IntType PKC_INT_ALL not support install callback function.
 *
 * @param[in]  IntType: PKC interrupt type.
 * @param[in]  CbFuncPtr: Indicate callback function.
 *
 * @return     None.
 *
 */
void Pkc_InstallCbFunc(const Pkc_IntType IntType, Isr_CbFuncType *const CbFuncPtr);

/**
 * @brief      Set PKC interrupt status, COMMON_RESET or COMMON_SET.
 *
 * @param[in]  IntType: PKC interrupt type.
 * @param[in]  IntMask: PKC interrupt mask type.
 *
 * @return     None.
 */
void Pkc_SetIntMask(const Pkc_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Get PKC interrupt status function.
 *
 * @param[in]  IntType: PKC interrupt type. PKC_INT_ALL is invalid, because can not get all
 *                      interrupts status at once.
 *
 * @return     Common_FlagStatusType: PKC interrupt status type.
 * @retval     COMMON_RESET: Reset status.
 * @retval     COMMON_SET: Set status.
 */
Common_FlagStatusType Pkc_GetIntStatus(const Pkc_IntType IntType);

/**
 * @brief      Clear PKC interrupt status.
 *
 * @param[in]  IntType: PKC interrupt type.
 *
 * @return     None.
 */
void Pkc_ClearIntStatus(const Pkc_IntType IntType);

/**
 * @brief      PKC hardware module initialization operation.
 *
 * @param[in]  None.
 *
 * @return     None.
 */
void Pkc_Init(void);

/**
 * @brief      PKC hardware module de-initialization operation.
 *
 * @param[in]  None.
 *
 * @return     None.
 */
void Pkc_DeInit(void);

/**
 * @brief      PKC RSA module start calculate exponent operation, requirement 0 < m < n.
 *             M^e (Mod N) = S.
 *
 * @param[in]  ExpPara: The input parameters of RSA exponent, in LSB.
 * @param[in]  ParaReuse: The parameter is reused, include public modulus N.
 * @param[in]  MPtr: Long integer corresponding to the message (m), in LSB.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The PKC RSA key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 */
Pkc_ReturnType Pkc_StartCalculationRsa(const Pkc_ExponentType *const ExpPara,
                                       const uint32 ParaReuse, const uint32 *const MPtr);

/**
 * @brief      PKC ECC start calculate signature operation.
 *
 * @param[in]  SignParaPtr: The input parameters of Ecc signature.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      The KMU only stores ECC/SM2 private key (d).
 *            This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_StartCalculationSignEcc(const Pkc_SignParaType *const SignParaPtr,
                                           const uint32 *const           MessagePtr,
                                           const uint32                  MessageWordSize);

/**
 * @brief      PKC ECC start calculate verification operation.
 *
 * @param[in]  VerifyParaPtr: The input parameters of Ecc signature verification.
 * @param[in]  MessagePtr: The input message, in LSB.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 *
 * @note      This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_StartCalculationVerifyEcc(const Pkc_VerifyParaType *const VerifyParaPtr,
                                             const uint32 *const             MessagePtr,
                                             const uint32                    MessageWordSize);

/**
 * @brief      PKC ECC start calculate mul-point operation.
 *
 * @param[in]  MulPointParaPtr: The input parameters of mulpoint.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 */
Pkc_ReturnType Pkc_StartCalculationMulPoint(const Pkc_MulPointParaType *const MulPointParaPtr);

/**
 * @brief      Wait for PKC module operation finish.
 *
 * @param[in]  AlgMode: PKC algorithm mode.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Success status.
 * @retval     COMMON_ERR: Error status.
 */
Common_ResultStatusType Pkc_WaitForOperationFinish(const uint32 AlgMode);

/**
 * @brief      Check PKC memory ECC status.
 *
 * @param[in]  None.
 *
 * @return Pkc_ReturnType
 * @retval PKC_SUCCESS: No ECC error.
 * @retval PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 */
Pkc_ReturnType Pkc_CheckEccStatus(void);

/**
 * @brief      Read PKC output values of the operation.
 *
 * @param[out] OutputPtr: The output value of the operation.
 * @param[in]  WordSize: The word size of output value.
 *
 * @return     None.
 */
void Pkc_ReadOutput(uint32 *const OutputPtr, const uint32 WordSize);

/**
 * @brief      PKC RSA module exponent operation, requirement 0 < m < n.
 *             M^e (Mod N) = S.
 *
 * @param[in]  ExpPara: The input parameters of RSA exponent.
 * @param[in]  ParaReuse: The parameter is reused, include public modulus N.
 * @param[in]  MPtr: Long integer corresponding to the message (m), in LSB.
 * @param[out] SPtr: Long integer corresponding to signature (s), in LSB.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The RSA key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_MEXP_TIMEOUT: RSA module exponent timeout error.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 */
Pkc_ReturnType Pkc_Mexp(const Pkc_ExponentType *const ExpPara, const uint32 ParaReuse,
                        const uint32 *const MPtr, uint32 *const SPtr);

/**
 * @brief      PKC ECC signature operation, requirement private key d.
 *
 * @param[in]  SignParaPtr: The input parameters of Ecc signature.
 * @param[in]  MessagePtr: The input message.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 * @param[out] RPtr: The first part of the signature.
 * @param[out] SPtr: The second part of the signature.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_OPERATION_TIMEOUT: PKC operation timeout error.
 * @retval    PKC_ERR_KMU_KEY_LOAD: The PKC load KMU key error.
 *
 * @note      This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_SignEcc(const Pkc_SignParaType *const SignParaPtr,
                           const uint32 *const MessagePtr, const uint32 MessageWordSize,
                           uint32 *const RPtr, uint32 *const SPtr);

/**
 * @brief      PKC ECC verification operation, requirement public key Q(Qx, Qy).
 *
 * @param[in]  VerifyParaPtr: The input parameters of Ecc signature verification.
 * @param[in]  MessagePtr: The input message.
 * @param[in]  MessageWordSize: The size in word of 32-bit length of the message.
 * @param[out] ResultPtr: The result(R') of ECC verify. Need to compare with the R of the signature,
 *             if it is equal, the signature verification pass, otherwise the verification fail.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_OPERATION_TIMEOUT: PKC operation timeout error.
 *
 * @note      This function supports PKC_DRV_ECC_ALG_MODE and PKC_DRV_SM2_ALG_MODE algorithm modes.
 */
Pkc_ReturnType Pkc_VerifyEcc(const Pkc_VerifyParaType *const VerifyParaPtr,
                             const uint32 *const MessagePtr, const uint32 MessageWordSize,
                             uint32 *const ResultPtr);

/**
 * @brief      PKC ECC mul-point operation, R(Rx,Ry) = k * P(Px, Py).
 *
 * @param[in]  MulPointParaPtr: The input parameters of ECC mulpoint.
 * @param[out] RxPtr: The x-coordinate of the mul-point operation.
 * @param[out] RyPtr: The y-coordinate of the mul-point operation.
 *
 * @return    Pkc_ReturnType
 * @retval    PKC_SUCCESS: The operation succeeds.
 * @retval    PKC_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    PKC_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    PKC_ERR_ECC_SINGLE_BIT: PKC ECC single bit error.
 * @retval    PKC_ERR_ECC_MULTI_BIT: PKC ECC multi bit error.
 * @retval    PKC_ERR_OPERATION_TIMEOUT: PKC operation timeout error.
 */
Pkc_ReturnType Pkc_MulPoint(const Pkc_MulPointParaType *const MulPointParaPtr, uint32 *const RxPtr,
                            uint32 *const RyPtr);

/** @} end of group Pkc_Public_FunctionDeclaration */

/** @} end of group PKC */

/** @} end of group Z20K148MS_Peripheral_Driver */

#endif /* PKC_DRV_H */
