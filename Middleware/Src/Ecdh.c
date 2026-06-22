/**************************************************************************************************/
/**
 * @file      : Ecdh.c
 * @brief     : ECDH module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Ecdh.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup ECDH
 *  @{
 */

/** @defgroup Ecdh_Private_MacroDefinition
 *  @{
 */

/** @} end of Ecdh_Private_MacroDefinition */

/** @defgroup Ecdh_Private_TypeDefinition
 *  @{
 */

/** @} end of group Ecdh_Private_TypeDefinition */

/** @defgroup Ecdh_Private_VariableDefinition
 *  @{
 */

/** @} end of group Ecdh_Private_VariableDefinition */

/** @defgroup Ecdh_Global_VariableDefinition
 *  @{
 */

/** @} end of group Ecdh_Global_VariableDefinition */

/** @defgroup Ecdh_Private_FunctionDeclaration
 *  @{
 */

static uint32 Ecdh_HandleErrorCode(const uint32 ErrorCode);

/** @} end of group Ecdh_Private_FunctionDeclaration */

/** @defgroup Ecdh_Private_FunctionDefinition
 *  @{
 */

/**
 * @brief     Ecdh_HandleErrorCode, translate PKC error code to ECDH error code.
 *
 * @param[in] ErrorCode: The input PKC error code.
 *
 * @return    uint32: Error code of ECDH.
 * @retval    ECDH_SUCCESS: The operation succeeds.
 * @retval    ECDH_ERR_INVALID_PARA: The input parameter is invalid.
 * @retval    ECDH_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval    ECDH_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval    ECDH_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval    ECDH_ERR_OPERATION_TIMEOUT: The operation is timeout.
 */
static uint32 Ecdh_HandleErrorCode(const uint32 ErrorCode)
{
    uint32 Res;

    switch (ErrorCode)
    {
        case PKC_ERR_INVALID_PARA:
            Res = ECDH_ERR_INVALID_PARA;
            break;
        case PKC_ERR_INVALID_KEY:
            Res = ECDH_ERR_INVALID_KEY;
            break;
        case PKC_ERR_ECC_SINGLE_BIT:
            Res = ECDH_ERR_ECC_SINGLE_BIT;
            break;
        case PKC_ERR_ECC_MULTI_BIT:
            Res = ECDH_ERR_ECC_MULTI_BIT;
            break;
        case PKC_ERR_OPERATION_TIMEOUT:
            Res = ECDH_ERR_OPERATION_TIMEOUT;
            break;
        default:
            Res = ECDH_SUCCESS;
            break;
    }

    return Res;
}
/** @} end of group Ecdh_Private_FunctionDefinition */

/** @defgroup Ecdh_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief     Ecdh_StartCalculateSharedKey, Start calculate shared key over elliptic curve defined
 *            in weierstrass on GF(p) finite field.
 *
 * @param[in] ParaPtr: The input ECDH parameters for calculate shared key.
 *
 * @return    uint32: Status of operation Ecdh_StartCalculateSharedKey.
 * @retval    ECDH_SUCCESS: The operation succeeds.
 * @retval    ECDH_ERR_INVALID_PARA: The parameter is invalid.
 * @retval    ECDH_ERR_INVALID_KEY: The ECC key is invalid.
 */
uint32 Ecdh_StartCalculateSharedKey(const Ecdh_ParaType *const ParaPtr)
{
    uint32                        Res;
    Common_ResultStatusType       Status;
    const Crypto_EccCurveGfpType *CurvePtr = NULL_PTR;
    uint32                        Px[CRYPTO_ECC_KEY_WORD_SIZE] = {0};
    uint32                        Py[CRYPTO_ECC_KEY_WORD_SIZE] = {0};
    uint32                        D[CRYPTO_ECC_KEY_WORD_SIZE] = {0};
    Pkc_MulPointParaType          MulPointPara;

    /* Check parameters */
    if ((NULL_PTR == ParaPtr) || (NULL_PTR == ParaPtr->DPtr) || (NULL_PTR == ParaPtr->QxPtr) ||
        (NULL_PTR == ParaPtr->QyPtr) || (CRYPTO_ECC_CURVE_ID_GM_SM2P256V1 == ParaPtr->CurveId))
    {
        Res = ECDH_ERR_INVALID_PARA;
    }
    else
    {
        /* Get Ecc Curve Parameters */
        Status = Crypto_GetEccCurve(ParaPtr->CurveId, &CurvePtr);
        if (COMMON_SUCC != Status)
        {
            Res = ECDH_ERR_INVALID_PARA;
        }
        else
        {
            /* Step 1: Compute the elliptic curve point P=(Px, Py)=Du*Qv */
            Crypto_OctetString2Integer(Px, ParaPtr->QxPtr, CRYPTO_ECC_KEY_BYTE_SIZE);
            Crypto_OctetString2Integer(Py, ParaPtr->QyPtr, CRYPTO_ECC_KEY_BYTE_SIZE);
            Crypto_OctetString2Integer(D, ParaPtr->DPtr, CRYPTO_ECC_KEY_BYTE_SIZE);
            MulPointPara.ParaReuse = PKC_DRV_KEY_NOT_REUSE;
            MulPointPara.PPtr = CurvePtr->PPtr;
            MulPointPara.APtr = CurvePtr->APtr;
            MulPointPara.PxPtr = Px;
            MulPointPara.PyPtr = Py;
            MulPointPara.KeyWordSize = CRYPTO_ECC_KEY_WORD_SIZE;
            MulPointPara.KPtr = D;
            MulPointPara.KWordSize = CRYPTO_ECC_KEY_WORD_SIZE;

            Res = Pkc_StartCalculationMulPoint(&MulPointPara);
            Res = Ecdh_HandleErrorCode(Res);
        }
    }

    return Res;
}

/**
 * @brief      Ecdh_ReadOutputSharedKey, read output shared key.
 *
 * @param[out] ZPtr: The output shared key (z = Px).
 * @param[in]  KeyByteSize: Size in byte of key.
 *
 * @return     uint32: Status of operation Ecdh_ReadOutputSharedKey.
 * @retval     ECDH_SUCCESS: The operation succeeds.
 * @retval     ECDH_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECDH_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECDH_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECDH_ERR_INVALID_INFINITY_POINT: The point is infinity point.
 */
uint32 Ecdh_ReadOutputSharedKey(uint8 *const ZPtr, const uint32 KeyByteSize)
{
    uint32  Res;
    boolean PxIsZeroPoint;
    boolean PyIsZeroPoint;
    uint32  Px[CRYPTO_ECC_KEY_MAX_WORD_SIZE] = {0};
    uint32  Py[CRYPTO_ECC_KEY_MAX_WORD_SIZE] = {0};

    /* Check parameters */
    if (NULL_PTR == ZPtr)
    {
        Res = ECDH_ERR_INVALID_PARA;
    }
    else
    {
        Pkc_ClearIntStatus(PKC_INT_OPERATION_DONE);

        /* Check memory ECC status */
        Res = Pkc_CheckEccStatus();
        if (PKC_SUCCESS == Res)
        {
            /* Read PKC mulpoint operation result */
            Pkc_ReadOutput(Px, PKC_DRV_ECC_KEY_WORD_SIZE);
            Pkc_ReadOutput(Py, PKC_DRV_ECC_KEY_WORD_SIZE);

            /* Step 2: Check if P = O */
            PxIsZeroPoint = Crypto_IsZeroNum((uint8 *)Px, KeyByteSize);
            PyIsZeroPoint = Crypto_IsZeroNum((uint8 *)Py, KeyByteSize);
            if ((TRUE == (uint32)PxIsZeroPoint) && (TRUE == (uint32)PyIsZeroPoint))
            {
                Res = ECDH_ERR_INVALID_INFINITY_POINT;
            }
            else
            {
                /* Step 3: Output z = Px as the shared secret field element */
                Crypto_Integer2OctetString(ZPtr, Px, PKC_DRV_ECC_KEY_WORD_SIZE);
            }
        }
        else
        {
            Res = Ecdh_HandleErrorCode(Res);
        }
    }

    return Res;
}

/**
 * @brief      Ecdh_CalculateSharedKey, calculate shared key over elliptic curve defined in
 *             weierstrass on GF(p) finite field.
 *
 * @param[in]  ParaPtr: The input ECDH parameters for calculate shared key.
 * @param[out] ZPtr: The output shared key (z = Px).
 *
 * @return     uint32: Status of operation Ecdh_CalculateSharedKey.
 * @retval     ECDH_SUCCESS: The operation succeeds.
 * @retval     ECDH_ERR_INVALID_PARA: The parameter is invalid.
 * @retval     ECDH_ERR_INVALID_KEY: The ECC key is invalid.
 * @retval     ECDH_ERR_ECC_SINGLE_BIT: The ECC single bit error.
 * @retval     ECDH_ERR_ECC_MULTI_BIT: The ECC multi bit error.
 * @retval     ECDH_ERR_OPERATION_TIMEOUT: The operation timeout error.
 * @retval     ECDH_ERR_INVALID_INFINITY_POINT: The point is infinity point.
 */
uint32 Ecdh_CalculateSharedKey(const Ecdh_ParaType *const ParaPtr, uint8 *const ZPtr)
{
    uint32                  Res;
    Common_ResultStatusType Ret;

    Res = Ecdh_StartCalculateSharedKey(ParaPtr);
    if (ECDH_SUCCESS == Res)
    {
        Ret = Pkc_WaitForOperationFinish(PKC_DRV_MULPOINT_ALG_MODE);
        if (COMMON_SUCC == Ret)
        {
            Res = Ecdh_ReadOutputSharedKey(ZPtr, ECDH_ECC_P256_KEY_BYTE_SIZE);
        }
        else
        {
            Res = ECDH_ERR_OPERATION_TIMEOUT;
        }
    }
    else
    {
        /* do nothing */
    }

    return Res;
}

/** @} end of group Ecdh_Public_FunctionDefinition */

/** @} end of group ECDH */

/** @} end of group Z20K148MS_Peripheral_Driver */
