/**************************************************************************************************/
/**
 * @file      : EccKeyPair.c
 * @brief     : EccKeyPair module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "EccKeyPair.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECCKEYPAIR
 *  @{
 */

/** @defgroup EccKeyPair_Private_MacroDefinition
 *  @{
 */

/** @} end of EccKeyPair_Private_MacroDefinition */

/** @defgroup EccKeyPair_Private_TypeDefinition
 *  @{
 */

/** @} end of group EccKeyPair_Private_TypeDefinition */

/** @defgroup EccKeyPair_Private_VariableDefinition
 *  @{
 */

/** @} end of group EccKeyPair_Private_VariableDefinition */

/** @defgroup EccKeyPair_Global_VariableDefinition
 *  @
 */

/** @} end of group EccKeyPair_Global_VariableDefinition */

/** @defgroup EccKeyPair_Private_FunctionDeclaration
 *  @{
 */
static uint32 EccKeyPair_HandleErrorCode(const uint32 ErrorCode);

/** @} end of group EccKeyPair_Private_FunctionDeclaration */

/** @defgroup EccKeyPair_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     EccKeyPair_HandleErrorCode, translate PKC error code to EccKeyPair error code.
 *
 * @param[in] ErrorCode: The input PKC error code.
 *
 * @return    uint32: Error code of EccKeyPair.
 * @retval    ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval    ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    ECC_KEY_PAIR_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval    ECC_KEY_PAIR_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 */
static uint32 EccKeyPair_HandleErrorCode(const uint32 ErrorCode)
{
    uint32 Res;

    switch (ErrorCode)
    {
        case PKC_ERR_INVALID_PARA:
            Res = ECC_KEY_PAIR_ERR_INVALID_PARA;
            break;
        case PKC_ERR_INVALID_KEY:
            Res = ECC_KEY_PAIR_ERR_INVALID_KEY;
            break;
        case PKC_ERR_ECC_SINGLE_BIT:
            Res = ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT;
            break;
        case PKC_ERR_ECC_MULTI_BIT:
            Res = ECC_KEY_PAIR_ERR_ECC_MULTI_BIT;
            break;

        default:
            Res = ECC_KEY_PAIR_SUCCESS;
            break;
    }

    return Res;
}

/** @} end of group EccKeyPair_Private_FunctionDefinition */

/** @defgroup EccKeyPair_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Start to generate Ecc key pair over elliptic curve defined in weierstrass on GF(p)
 *             finite field. Generate private key (d) from trng.
 *
 * @param[in]  CurveId: The id of ECC curve.
 * @param[in]  KeyByteSize: The size in bytes of ECC key.
 * @param[out] DPtr: The output private key (d).
 *
 * @return     uint32.
 * @retval     ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval     ECC_KEY_PAIR_ERR_TRNG: The trng error.
 */
uint32 EccKeyPair_StartCalculate(const uint32 CurveId, const uint32 KeyByteSize, uint8 *const DPtr)
{
    uint32                        Res;
    Common_ResultStatusType       Status;
    const Crypto_EccCurveGfpType *CurvePtr = NULL_PTR;
    uint32                        DInt[CRYPTO_ECC_KEY_WORD_SIZE] = {0};
    Pkc_MulPointParaType          MulPointPara;
    uint8                         NBuf[CRYPTO_ECC_KEY_BYTE_SIZE] = {0};

    /* Check parameters */
    if ((NULL_PTR == DPtr) || (CRYPTO_ECC_KEY_BYTE_SIZE != KeyByteSize))
    {
        Res = ECC_KEY_PAIR_ERR_INVALID_PARA;
    }
    else
    {
        /* Get Ecc Curve Parameters */
        Status = Crypto_GetEccCurve(CurveId, &CurvePtr);
        if (COMMON_SUCC != Status)
        {
            Res = ECC_KEY_PAIR_ERR_INVALID_PARA;
        }
        else
        {
            /* Step 1: Generate integer d in the interval [1, n-1] */
            Crypto_Integer2OctetString(NBuf, CurvePtr->NPtr, CRYPTO_ECC_KEY_WORD_SIZE);
            Status = Crypto_GetRandomKey(DPtr, KeyByteSize, NBuf, CRYPTO_GEN_RANDOM_KEY_TRY_TIMES);
            if (COMMON_SUCC != Status)
            {
                Res = ECC_KEY_PAIR_ERR_TRNG;
            }
            else
            {
                /* Step 2: Compute Q = dG */
                Crypto_OctetString2Integer(DInt, DPtr, KeyByteSize);

                MulPointPara.ParaReuse = PKC_DRV_KEY_NOT_REUSE;
                MulPointPara.PPtr = CurvePtr->PPtr;
                MulPointPara.APtr = CurvePtr->APtr;
                MulPointPara.PxPtr = CurvePtr->PxPtr;
                MulPointPara.PyPtr = CurvePtr->PyPtr;
                MulPointPara.KeyWordSize = CRYPTO_ECC_KEY_WORD_SIZE;
                MulPointPara.KPtr = DInt;
                MulPointPara.KWordSize = CRYPTO_ECC_KEY_WORD_SIZE;
                Res = Pkc_StartCalculationMulPoint(&MulPointPara);
                if (ECC_KEY_PAIR_SUCCESS != Res)
                {
                    Res = EccKeyPair_HandleErrorCode(Res);
                }
                else
                {
                    /* do nothing */
                }
            }
        }
    }

    return Res;
}

/**
 * @brief      Read output generated Ecc key pair.
 *
 * @param[in]  KeyByteSize: The size in bytes of ECC key.
 * @param[out] QxPtr: The output x-coordinate of generated public key (Q).
 * @param[out] QyPtr: The output y-coordinate of generated public key (Q).
 *
 * @return     uint32.
 * @retval     ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval     ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECC_KEY_PAIR_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECC_KEY_PAIR_ERR_INFINITY_POINT: The point is infinity point.
 */
uint32 EccKeyPair_ReadOutputGenerate(const uint32 KeyByteSize, uint8 *const QxPtr,
                                     uint8 *const QyPtr)
{
    uint32       Res;
    boolean      Flag1;
    boolean      Flag2;
    uint32       QxInt[CRYPTO_ECC_KEY_MAX_WORD_SIZE] = {0};
    uint32       QyInt[CRYPTO_ECC_KEY_MAX_WORD_SIZE] = {0};
    const uint32 EccKeyWordSize = KeyByteSize >> CRYPTO_OFFSET_2;

    /* Check parameters */
    if ((NULL_PTR == QxPtr) || (NULL_PTR == QyPtr) || (CRYPTO_ECC_KEY_BYTE_SIZE != KeyByteSize))
    {
        Res = ECC_KEY_PAIR_ERR_INVALID_PARA;
    }
    else
    {
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        /* Check memory ECC status */
        Res = Pkc_CheckEccStatus();
        if (PKC_SUCCESS == Res)
        {
            /* Read PKC mulpoint operation result */
            Pkc_ReadOutput(QxInt, EccKeyWordSize);
            Pkc_ReadOutput(QyInt, EccKeyWordSize);
            Crypto_Integer2OctetString(QxPtr, QxInt, EccKeyWordSize);
            Crypto_Integer2OctetString(QyPtr, QyInt, EccKeyWordSize);
            /* Step 2: Check if P = O */
            Flag1 = Crypto_IsZeroNum(QxPtr, KeyByteSize);
            Flag2 = Crypto_IsZeroNum(QyPtr, KeyByteSize);
            if ((TRUE == (uint32)Flag1) && (TRUE == (uint32)Flag2))
            {
                Res = ECC_KEY_PAIR_ERR_INFINITY_POINT;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            Res = EccKeyPair_HandleErrorCode(Res);
        }
    }

    return Res;
}

/**
 * @brief      Generate Ecc key pair over elliptic curve defined in Weierstrass on GF(p) finite
 *             field.
 *
 * @param[in]  CurveId: The id of ECC curve.
 * @param[in]  KeyByteSize: The size in bytes of ECC key.
 * @param[out] DPtr: The output private key (d).
 * @param[out] QxPtr: The output x-coordinate of generated public key (Q).
 * @param[out] QyPtr: The output y-coordinate of generated public key (Q).
 *
 * @return     uint32.
 * @retval     ECC_KEY_PAIR_SUCCESS: The operation succeeds.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval     ECC_KEY_PAIR_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval     ECC_KEY_PAIR_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECC_KEY_PAIR_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECC_KEY_PAIR_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval     ECC_KEY_PAIR_ERR_TRNG: The trng error.
 * @retval     ECC_KEY_PAIR_ERR_INFINITY_POINT: The curve point is infinity point.
 */
uint32 EccKeyPair_Generate(const uint32 CurveId, const uint32 KeyByteSize, uint8 *const DPtr,
                           uint8 *const QxPtr, uint8 *const QyPtr)
{
    uint32                  Res;
    Common_ResultStatusType Status;

    Res = EccKeyPair_StartCalculate(CurveId, KeyByteSize, DPtr);
    if (ECC_KEY_PAIR_SUCCESS == Res)
    {
        Status = Pkc_WaitForOperationFinish(PKC_DRV_MULPOINT_ALG_MODE);
        if (COMMON_SUCC == Status)
        {
            Res = EccKeyPair_ReadOutputGenerate(KeyByteSize, QxPtr, QyPtr);
        }
        else
        {
            Res = ECC_KEY_PAIR_ERR_OPERATION_TIMEOUT;
        }
    }
    else
    {
        /* do nothing */
    }

    return Res;
}

/** @} end of group EccKeyPair_Public_FunctionDefinition */

/** @} end of group ECCKEYPAIR */

/** @} end of group Z20K148MS_Peripheral_Driver */
