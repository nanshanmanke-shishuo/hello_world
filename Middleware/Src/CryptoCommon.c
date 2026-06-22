/**************************************************************************************************/
/**
 * @file      : CryptoCommon.c
 * @brief     : CryptoCommon module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "Pkcs1.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CRYPTOCOMMON
 *  @{
 */

/** @defgroup CryptoCommon_Private_MacroDefinition
 *  @{
 */

/** @} end of CryptoCommon_Private_MacroDefinition */

/** @defgroup CryptoCommon_Private_TypeDefinition
 *  @{
 */

/** @} end of group CryptoCommon_Private_TypeDefinition */

/** @defgroup CryptoCommon_Private_VariableDefinition
 *  @{
 */

/* ECC NIST-P-256 Curve parameters, H(0x01U) */
static const uint32 Crypto_EccP256P[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000001U, 0xFFFFFFFFU};
static const uint32 Crypto_EccP256PPrime[CRYPTO_ECC_KEY_PRIME_WORD_SIZE] = {
    0x00000001U, 0x00000000U, 0x00000000U, 0x00000001U};
static const uint32 Crypto_EccP256A[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFFFFFFFCU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000001U, 0xFFFFFFFFU};
static const uint32 Crypto_EccP256B[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x27D2604BU, 0x3BCE3C3EU, 0xCC53B0F6U, 0x651D06B0U,
    0x769886BCU, 0xB3EBBD55U, 0xAA3A93E7U, 0x5AC635D8U};
static const uint32 Crypto_EccP256Px[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xD898C296U, 0xF4A13945U, 0x2DEB33A0U, 0x77037D81U,
    0x63A440F2U, 0xF8BCE6E5U, 0xE12C4247U, 0x6B17D1F2U};
static const uint32 Crypto_EccP256Py[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x37BF51F5U, 0xCBB64068U, 0x6B315ECEU, 0x2BCE3357U,
    0x7C0F9E16U, 0x8EE7EB4AU, 0xFE1A7F9BU, 0x4FE342E2U};
static const uint32 Crypto_EccP256N[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFC632551U, 0xF3B9CAC2U, 0xA7179E84U, 0xBCE6FAADU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0x00000000U, 0xFFFFFFFFU};

/**
 * @brief ECC P256 curve parameters definition.
 */
const Crypto_EccCurveGfpType Ecc_SecP256R1 = {.PPtr = Crypto_EccP256P,
                                              .PPrimePtr = Crypto_EccP256PPrime,
                                              .APtr = Crypto_EccP256A,
                                              .BPtr = Crypto_EccP256B,
                                              .PxPtr = Crypto_EccP256Px,
                                              .PyPtr = Crypto_EccP256Py,
                                              .NPtr = Crypto_EccP256N,
                                              .H = 0x01U,
                                              .ByteSize = CRYPTO_ECC_KEY_BYTE_SIZE,
                                              .WordSize = CRYPTO_ECC_KEY_WORD_SIZE,
                                              .NamePtr =
                                                  (sint8 *)"SECP256R1(NIST.SP800-186:P-256)"};

/* ECC SecP256k1 Curve parameters, H(0x01U) */
static const uint32 Crypto_EccSecP256P[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFFFFFC2FU, 0xFFFFFFFEU, 0xFFFFFFFFU, 0xFFFFFFFFU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU};
static const uint32 Crypto_EccSecP256PPrime[CRYPTO_ECC_KEY_PRIME_WORD_SIZE] = {
    0xD2253531U, 0xD838091DU, 0xDC24A059U, 0xBCB223FEU};
static const uint32 Crypto_EccSecP256A[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U};
static const uint32 Crypto_EccSecP256B[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x00000007U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U};
static const uint32 Crypto_EccSecP256Px[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x16F81798U, 0x59F2815BU, 0x2DCE28D9U, 0x029BFCDBU,
    0xCE870B07U, 0x55A06295U, 0xF9DCBBACU, 0x79BE667EU};
static const uint32 Crypto_EccSecP256Py[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFB10D4B8U, 0x9C47D08FU, 0xA6855419U, 0xFD17B448U,
    0x0E1108A8U, 0x5DA4FBFCU, 0x26A3C465U, 0x483ADA77U};
static const uint32 Crypto_EccSecP256N[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xD0364141U, 0xBFD25E8CU, 0xAF48A03BU, 0xBAAEDCE6U,
    0xFFFFFFFEU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU};

/**
 * @brief ECC SecP256k1 curve parameters definition.
 */
const Crypto_EccCurveGfpType Ecc_SecP256K1 = {.PPtr = Crypto_EccSecP256P,
                                              .PPrimePtr = Crypto_EccSecP256PPrime,
                                              .APtr = Crypto_EccSecP256A,
                                              .BPtr = Crypto_EccSecP256B,
                                              .PxPtr = Crypto_EccSecP256Px,
                                              .PyPtr = Crypto_EccSecP256Py,
                                              .NPtr = Crypto_EccSecP256N,
                                              .H = 0x01U,
                                              .ByteSize = CRYPTO_ECC_KEY_BYTE_SIZE,
                                              .WordSize = CRYPTO_ECC_KEY_WORD_SIZE,
                                              .NamePtr = (sint8 *)"SECP256K1"};

/* ECC BrainpoolP256R1 Curve parameters, H(0x01U) */
static const uint32 Crypto_EccBrainpoolP256P[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x1F6E5377U, 0x2013481DU, 0xD5262028U, 0x6E3BF623U,
    0x9D838D72U, 0x3E660A90U, 0xA1EEA9BCU, 0xA9FB57DBU};
static const uint32 Crypto_EccBrainpoolP256PPrime[CRYPTO_ECC_KEY_PRIME_WORD_SIZE] = {
    0xCEFD89B9U, 0xC6A75590U, 0x2773CA1FU, 0xDAB9E6A2U};
static const uint32 Crypto_EccBrainpoolP256A[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xF330B5D9U, 0xE94A4B44U, 0x26DC5C6CU, 0xFB8055C1U,
    0x417AFFE7U, 0xEEF67530U, 0xFC2C3057U, 0x7D5A0975U};
static const uint32 Crypto_EccBrainpoolP256B[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFF8C07B6U, 0x6BCCDC18U, 0x5CF7E1CEU, 0x95841629U,
    0xBBD77CBFU, 0xF330B5D9U, 0xE94A4B44U, 0x26DC5C6CU};
static const uint32 Crypto_EccBrainpoolP256Px[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x9ACE3262U, 0x3A4453BDU, 0xE3BD23C2U, 0xB9DE27E1U,
    0xFC81B7AFU, 0x2C4B482FU, 0xCB7E57CBU, 0x8BD2AEB9U};
static const uint32 Crypto_EccBrainpoolP256Py[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x2F046997U, 0x5C1D54C7U, 0x2DED8E54U, 0xC2774513U,
    0x14611DC9U, 0x97F8461AU, 0xC3DAC4FDU, 0x547EF835U};
static const uint32 Crypto_EccBrainpoolP256N[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x974856A7U, 0x901E0E82U, 0xB561A6f7U, 0x8C397AA3U,
    0x9D838D71U, 0x3E660A90U, 0xA1EEA9BCU, 0xA9FB57DBU};

/**
 * @brief ECC BrainpoolP256r1 curve parameters definition.
 */
const Crypto_EccCurveGfpType Ecc_BrainpoolP256R1 = {.PPtr = Crypto_EccBrainpoolP256P,
                                                    .PPrimePtr = Crypto_EccBrainpoolP256PPrime,
                                                    .APtr = Crypto_EccBrainpoolP256A,
                                                    .BPtr = Crypto_EccBrainpoolP256B,
                                                    .PxPtr = Crypto_EccBrainpoolP256Px,
                                                    .PyPtr = Crypto_EccBrainpoolP256Py,
                                                    .NPtr = Crypto_EccBrainpoolP256N,
                                                    .H = 0x01U,
                                                    .ByteSize = CRYPTO_ECC_KEY_BYTE_SIZE,
                                                    .WordSize = CRYPTO_ECC_KEY_WORD_SIZE,
                                                    .NamePtr =
                                                        (sint8 *)"IETF RFC5639 BrainpoolP256r1"};

/* SM2 Recommendation Curve parameter, H(0x01U) */
static const uint32 Crypto_Sm2P256P[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFFFFFFFFU, 0xFFFFFFFFU, 0x00000000U, 0xFFFFFFFFU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFEU};
static const uint32 Crypto_Sm2P256A[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xFFFFFFFCU, 0xFFFFFFFFU, 0x00000000U, 0xFFFFFFFFU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFEU};
static const uint32 Crypto_Sm2P256B[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x4D940E93U, 0xDDBCBD41U, 0x15AB8F92U, 0xF39789F5U,
    0xCF6509A7U, 0x4D5A9E4bU, 0x9D9F5E34U, 0x28E9FA9EU};
static const uint32 Crypto_Sm2P256Px[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x334C74C7U, 0x715A4589U, 0xF2660BE1U, 0x8FE30BBFU,
    0x6A39C994U, 0x5F990446U, 0x1F198119U, 0x32C4AE2CU};
static const uint32 Crypto_Sm2P256Py[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x2139F0A0U, 0x02DF32E5U, 0xC62A4740U, 0xD0A9877CU,
    0x6B692153U, 0x59BDCEE3U, 0xF4F6779CU, 0xBC3736A2U};
static const uint32 Crypto_Sm2P256N[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x39D54123U, 0x53BBF409U, 0x21C6052BU, 0x7203DF6BU,
    0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFFU, 0xFFFFFFFEU};

/**
 * @brief ECC SM2 P256 curve parameters definition.
 */
const Crypto_EccCurveGfpType Ecc_Sm2P256 = {.PPtr = Crypto_Sm2P256P,
                                            .PPrimePtr = NULL_PTR,
                                            .APtr = Crypto_Sm2P256A,
                                            .BPtr = Crypto_Sm2P256B,
                                            .PxPtr = Crypto_Sm2P256Px,
                                            .PyPtr = Crypto_Sm2P256Py,
                                            .NPtr = Crypto_Sm2P256N,
                                            .H = 0x01U,
                                            .ByteSize = CRYPTO_ECC_KEY_BYTE_SIZE,
                                            .WordSize = CRYPTO_ECC_KEY_WORD_SIZE,
                                            .NamePtr =
                                                (sint8 *)"China/GM SM2 Recommendation Curve"};

/* SM2 Test Curve parameter, H(0x01U) */
static const uint32 Crypto_Sm2P256PTest[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x08F1DFC3U, 0x722EDB8BU, 0x5C45517DU, 0x45728391U,
    0xBF6FF7DEU, 0xE8B92435U, 0x4C044F18U, 0x8542D69EU};
static const uint32 Crypto_Sm2P256ATest[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x3937E498U, 0xEC65228BU, 0x6831D7E0U, 0x2F3C848BU,
    0x73BBFEFFU, 0x2417842EU, 0xFA32C3FDU, 0x787968B4U};
static const uint32 Crypto_Sm2P256BTest[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x27C5249AU, 0x6E12D1DAU, 0xB16BA06EU, 0xF61D59A5U,
    0x484BFE48U, 0x9CF84241U, 0xB23B0C84U, 0x63E4C6D3U};
static const uint32 Crypto_Sm2P256PxTest[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0x7FEDD43DU, 0x4C4E6C14U, 0xADD50BDCU, 0x32220B3BU,
    0xC3CC315EU, 0x746434EBU, 0x1B62EAB6U, 0x421DEBD6U};
static const uint32 Crypto_Sm2P256PyTest[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xE46E09A2U, 0xA85841B9U, 0xBFA36EA1U, 0xE5D7FDFCU,
    0x153B70C4U, 0xD47349D2U, 0xCBB42C07U, 0x0680512BU};
static const uint32 Crypto_Sm2P256NTest[CRYPTO_ECC_KEY_WORD_SIZE] = {
    0xC32E79B7U, 0x5AE74EE7U, 0x0485628DU, 0x29772063U,
    0xBF6FF7DDU, 0xE8B92435U, 0x4C044F18U, 0x8542D69EU};

/**
 * @brief ECC SM2 P256 curve parameters definition.
 */
const Crypto_EccCurveGfpType Ecc_Sm2P256Test = {.PPtr = Crypto_Sm2P256PTest,
                                                .PPrimePtr = NULL_PTR,
                                                .APtr = Crypto_Sm2P256ATest,
                                                .BPtr = Crypto_Sm2P256BTest,
                                                .PxPtr = Crypto_Sm2P256PxTest,
                                                .PyPtr = Crypto_Sm2P256PyTest,
                                                .NPtr = Crypto_Sm2P256NTest,
                                                .H = 0x01U,
                                                .ByteSize = CRYPTO_ECC_KEY_BYTE_SIZE,
                                                .WordSize = CRYPTO_ECC_KEY_WORD_SIZE,
                                                .NamePtr = (sint8 *)"China/GM SM2 Test Curve"};
/** @} end of group CryptoCommon_Private_VariableDefinition */

/** @defgroup CryptoCommon_Global_VariableDefinition
 *  @{
 */

/** @} end of group CryptoCommon_Global_VariableDefinition */

/** @defgroup CryptoCommon_Private_FunctionDeclaration
 *  @{
 */

/** @} end of group CryptoCommon_Private_FunctionDeclaration */

/** @defgroup CryptoCommon_Private_FunctionDefinition
 *  @{
 */

/** @} end of group CryptoCommon_Private_FunctionDefinition */

/** @defgroup CryptoCommon_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Determines whether a number of any length is 0.
 *
 * @param[in]  NumPtr: the input number.
 *
 * @param[in]   NumByteSize: The length of a number, in bytes.
 *
 * @return     boolean type.
 * @retval:    TRUE: The num is zero.
 * @retval:    FALSE: The num is not zero.
 */
boolean Crypto_IsZeroNum(const uint8 *const NumPtr, const uint32 NumByteSize)
{
    boolean Result = TRUE;
    uint32  Index;

    if ((NULL_PTR != NumPtr) && (NumByteSize > 0U))
    {
        for (Index = 0U; Index < NumByteSize; Index++)
        {
            if ((uint32)(NumPtr[Index]) != 0U)
            {
                Result = FALSE;
                break;
            }
            else
            {
                /* do nothing */
            }
        }
    }
    else
    {
        Result = FALSE;
    }

    return Result;
}

/**
 * @brief      Set all values of the byte array to input value Data.
 *
 * @param[out] ArrPtr: Byte array.
 * @param[in]  Data: Input value.
 * @param[in]  ByteSize: The byte size of array ArrPtr.
 *
 * @return     None.
 */
void Crypto_SetMem(uint8 *const ArrPtr, const uint8 Data, const uint32 ByteSize)
{
    uint32 Index;

    if (NULL_PTR != ArrPtr)
    {
        for (Index = 0U; Index < ByteSize; Index++)
        {
            ArrPtr[Index] = Data;
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Copy data from source array to destination array.
 *
 * @param[out] DstPtr: The output destination byte array.
 * @param[in]  SrcPtr: The input source byte array.
 * @param[in]  ByteSize: The byte size of input source byte array.
 *
 * @return     None.
 */
void Crypto_CpyMem(uint8 *const DstPtr, const uint8 *const SrcPtr, const uint32 ByteSize)
{
    uint32 Index;

    if ((NULL_PTR != DstPtr) && (NULL_PTR != SrcPtr))
    {
        for (Index = 0U; Index < ByteSize; Index++)
        {
            DstPtr[Index] = SrcPtr[Index];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Compare two octet sting (big-endian) IntA and IntB.
 *
 * @param[in]  IntAPtr: The octet sting IntA.
 * @param[in]  IntBPtr: The octet sting IntB.
 * @param[in]  IntByteSize: Size in byte of compare integer.
 *
 * @return     sint32: Compare result.
 * @retval:    0: IntA == IntB.
 * @retval:    -1: IntA < IntB.
 * @retval:    1: IntA > IntB.
 */
sint32 Crypto_CmpOctetString(const uint8 *const IntAPtr, const uint8 *const IntBPtr,
                             const uint32 IntByteSize)
{
    sint32 Result = 0;
    uint32 Index;

    if ((NULL_PTR != IntAPtr) && (NULL_PTR != IntBPtr) && (0U != IntByteSize))
    {
        for (Index = 0U; Index < IntByteSize; Index++)
        {
            if (IntAPtr[Index] != IntBPtr[Index])
            {
                Result = (IntAPtr[Index] > IntBPtr[Index]) ? 1 : -1;
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Do nothing */
    }

    return Result;
}

/**
 * @brief      Compare two long integers (little-endian) IntA and IntB, in LSB.
 *
 * @param[in]  IntAPtr: The long integer IntA, in LSB.
 * @param[in]  IntBPtr: The long integer IntB, in LSB.
 * @param[in]  IntByteSize: Size in byte of compare integer.
 *
 * @return     sint32: Compare result.
 * @retval:    0: IntA == IntB.
 * @retval:    -1: IntA < IntB.
 * @retval:    1: IntA > IntB.
 */
sint32 Crypto_CmpLongInteger(const uint8 *const IntAPtr, const uint8 *const IntBPtr,
                             const uint32 IntByteSize)
{
    sint32 Result = 0;
    uint32 Index;

    if ((NULL_PTR != IntAPtr) && (NULL_PTR != IntBPtr) && (0U != IntByteSize))
    {
        Index = IntByteSize;
        do
        {
            Index--;
            if (IntAPtr[Index] != IntBPtr[Index])
            {
                Result = (IntAPtr[Index] > IntBPtr[Index]) ? 1 : -1;
                break;
            }
            else
            {
                /* Do nothing */
            }
        }
        while (Index > 0U);
    }
    else
    {
        /* Do nothing */
    }

    return Result;
}

/**
 * @brief      OS2IP, Octet-String-to-Integer primitive.
 *
 * @param[out] DstPtr: The output long integer array, in LSB.
 * @param[in]  SrcPtr: The input octet string array.
 * @param[in]  ByteSize: The byte size of input array SrcPtr. The ByteSize shall be less than or
 *             equal to CRYPTO_RSA_MAX_BYTE_SIZE.
 *
 * @return     None.
 */
void Crypto_OctetString2Integer(uint32 *const DstPtr, const uint8 *const SrcPtr,
                                const uint32 ByteSize)
{
    uint32 IndexWord;
    uint32 IndexByte;

    uint8 *const PtrLsb = (uint8 *)DstPtr;

    if ((NULL_PTR != DstPtr) && (NULL_PTR != SrcPtr) && (0U != ByteSize) &&
        (CRYPTO_RSA_MAX_BYTE_SIZE >= ByteSize))
    {
        /* Set to 0 the last word */
        IndexWord = (ByteSize - 1U) / CRYPTO_WORD_SIZE;
        for (IndexByte = 0U; IndexByte < CRYPTO_WORD_SIZE; IndexByte++)
        {
            PtrLsb[(IndexWord * CRYPTO_WORD_SIZE) + IndexByte] = 0U;
        }

        for (IndexByte = 0U; IndexByte < ByteSize; IndexByte++)
        {
            PtrLsb[IndexByte] = SrcPtr[ByteSize - IndexByte - 1U];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      I2OSP, Integer-to-Octet-String primitive.
 *
 * @param[out] DstPtr: Output octet string array.
 * @param[in]  SrcPtr: Long integer array.
 * @param[in]  WordSize: The word size of input array. The WordSize shall be less than or equal to
 *             CRYPTO_RSA_MAX_WORD_SIZE
 *
 * @return     None.
 */
void Crypto_Integer2OctetString(uint8 *const DstPtr, const uint32 *const SrcPtr,
                                const uint32 WordSize)
{
    uint32 Index;

    if ((NULL_PTR != DstPtr) && (NULL_PTR != SrcPtr) && (0U != WordSize) &&
        (CRYPTO_RSA_MAX_WORD_SIZE >= WordSize))
    {
        for (Index = 0U; Index < WordSize; Index++)
        {
            DstPtr[Index * CRYPTO_WORD_SIZE] =
                (uint8)(SrcPtr[WordSize - Index - 1U] >> CRYPTO_RIGHT_SHIFT_24_BIT);
            DstPtr[(Index * CRYPTO_WORD_SIZE) + 1U] =
                (uint8)((SrcPtr[WordSize - Index - 1U] >> CRYPTO_RIGHT_SHIFT_16_BIT) &
                        CRYPTO_MASK_VALUE_FF);
            DstPtr[(Index * CRYPTO_WORD_SIZE) + CRYPTO_OFFSET_2] =
                (uint8)((SrcPtr[WordSize - Index - 1U] >> CRYPTO_RIGHT_SHIFT_8_BIT) &
                        CRYPTO_MASK_VALUE_FF);
            DstPtr[(Index * CRYPTO_WORD_SIZE) + CRYPTO_OFFSET_3] =
                (uint8)(SrcPtr[WordSize - Index - 1U] & CRYPTO_MASK_VALUE_FF);
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Get the random values form the TRNG module.
 *
 * @param[out] BufferPtr: The output buffer of random data array.
 * @param[in]  ByteSize: The byte Size of trng random.
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC: The operation succeeds.
 * @retval    COMMON_ERR: The operation error.
 */
Common_ResultStatusType Crypto_GetTrngRandom(uint8 *const BufferPtr, const uint32 ByteSize)
{
    Common_ResultStatusType Res = COMMON_SUCC;
    uint16                  Random = 0U;
    uint32                  Index;

    if (NULL_PTR == BufferPtr)
    {
        Res = COMMON_ERR;
    }
    else
    {
        for (Index = 0U; Index < ByteSize; Index = Index + CRYPTO_OFFSET_2)
        {
            Res = Trng_GetRandom(&Random);
            if (COMMON_SUCC != Res)
            {
                break;
            }
            else
            {
                BufferPtr[Index] = (uint8)((uint32)Random & CRYPTO_MASK_VALUE_FF);

                if ((Index + 1U) < ByteSize)
                {
                    BufferPtr[Index + 1U] = (uint8)((uint32)Random >> CRYPTO_OFFSET_8);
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
 * @brief      Get a random key with a length of KeyLenByteSize bytes.
 *
 * @param[out] RandomKeyPtr: The output buffer of random key array, in OctetString format.
 * @param[in]  KeyLenByteSize: The byte Size of random key.
 * @param[in]  UpperBoundPtr: (optional)The Upper bound of random key, in OctetString format.
 * @param[in]  TryTimes: The number of attempts to internally generate a true random key less than
 * upper bound.
 *
 * @return    Common_ResultStatusType
 * @retval    COMMON_SUCC: The operation succeeds.
 * @retval    COMMON_ERR: The operation error.
 */
Common_ResultStatusType Crypto_GetRandomKey(uint8 *const RandomKeyPtr, const uint32 KeyLenByteSize,
                                            const uint8 *const UpperBoundPtr, const uint8 TryTimes)
{
    Common_ResultStatusType Res;
    uint32                  Index;
    uint8                   TryCnt = 0U;
    boolean                 ValidKeyFlag;

    if ((NULL_PTR == RandomKeyPtr) || (0U == KeyLenByteSize))
    {
        Res = COMMON_ERR;
    }
    else
    {
        do
        {
            TryCnt++;
            ValidKeyFlag = TRUE;

            /* Generate Random Key */
            Res = Crypto_GetTrngRandom(RandomKeyPtr, KeyLenByteSize);
            if (COMMON_SUCC != Res)
            {
                ValidKeyFlag = FALSE;
                break;
            }
            else
            {
                /* Check if the key is less than upper bound  */
                if (NULL_PTR != UpperBoundPtr)
                {
                    ValidKeyFlag = FALSE;
                    for (Index = 0U; Index < KeyLenByteSize; Index++)
                    {
                        if (RandomKeyPtr[Index] != UpperBoundPtr[Index])
                        {
                            if (RandomKeyPtr[Index] < UpperBoundPtr[Index])
                            {
                                ValidKeyFlag = TRUE;
                            }
                            else
                            {
                                /* do nothing */
                            }
                            break;
                        }
                        else
                        {
                            /* do nothing */
                        }
                    }
                }
                else
                {
                    /* do nothing */
                }
            }
        }
        while ((FALSE == (uint32)ValidKeyFlag) && (TryCnt < TryTimes));

        if (TRUE == (uint32)ValidKeyFlag)
        {
            Res = COMMON_SUCC;
        }
        else
        {
            Res = COMMON_ERR;
        }
    }

    return Res;
}

/**
 * @brief      Get elliptic curve parameters.
 *
 * @param[in]  CurveId: The id of ecc curve.
 * @param[out] CurveparaPtr: The output ecc curve parameter.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: The operation succeeds.
 * @retval     COMMON_ERR: The operation error.
 */
Common_ResultStatusType Crypto_GetEccCurve(const uint32                         CurveId,
                                           const Crypto_EccCurveGfpType **const CurveparaPtr)
{
    Common_ResultStatusType Res = COMMON_SUCC;

    switch (CurveId)
    {
        case CRYPTO_ECC_CURVE_ID_SECG_P256R1:
            *CurveparaPtr = (const Crypto_EccCurveGfpType *)&Ecc_SecP256R1;
            break;
        case CRYPTO_ECC_CURVE_ID_SECG_P256K1:
            *CurveparaPtr = (const Crypto_EccCurveGfpType *)&Ecc_SecP256K1;
            break;
        case CRYPTO_ECC_CURVE_ID_GM_SM2P256V1:
            *CurveparaPtr = (const Crypto_EccCurveGfpType *)&Ecc_Sm2P256;
            break;
        case CRYPTO_ECC_CURVE_ID_GM_SM2TEST:
            *CurveparaPtr = (const Crypto_EccCurveGfpType *)&Ecc_Sm2P256Test;
            break;
        case CRYPTO_ECC_CURVE_ID_IETF_BRAINPOOLP256R1:
            *CurveparaPtr = (const Crypto_EccCurveGfpType *)&Ecc_BrainpoolP256R1;
            break;

        default:
            Res = COMMON_ERR;
            break;
    }

    return Res;
}

/**
 * @brief       Xor two byte array A and array B.
 *
 * @param[inout] APtr: The input byte array A.
 * @param[in]    BPtr: The input byte array B.
 * @param[in]    ArrayByteSize: The size in bytes of input array.
 *
 * @return     None.
 */
void Crypto_XorByteArray(uint8 *const APtr, const uint8 *const BPtr, const uint32 ArrayByteSize)
{
    uint32 Index;

    if ((NULL_PTR != APtr) && (NULL_PTR != BPtr))
    {
        for (Index = 0U; Index < ArrayByteSize; Index++)
        {
            APtr[Index] = APtr[Index] ^ BPtr[Index];
        }
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Verify whether a ecc point is on a curve
 *
 * @param[in]  CurveId: The id of ecc curve.
 * @param[in]  QxPtr: The x-coordinate of the Ecc point.
 * @param[in]  QyPtr: The y-coordinate of the Ecc point.
 *
 * @return     boolean.
 * @retval     TRUE: the ecc point is on the curve.
 * @retval     FALSE: the ecc point is not on the curve.
 */
boolean Crypto_VerifyEccPointIsOnCurve(const uint32 CurveId, const uint32 *const QxPtr,
                                       const uint32 *const QyPtr)
{
    boolean                       VerifyRet = FALSE;
    boolean                       Flag1;
    boolean                       Flag2;
    Pkc_ReturnType                PkcRet;
    Common_ResultStatusType       Status;
    const Crypto_EccCurveGfpType *CurveparaPtr;
    Pkc_MulPointParaType          MulPointPara;
    uint32                        TempQx[CRYPTO_ECC_KEY_MAX_WORD_SIZE] = {0};
    uint32                        TempQy[CRYPTO_ECC_KEY_MAX_WORD_SIZE] = {0};

    Status = Crypto_GetEccCurve(CurveId, &CurveparaPtr);
    if (COMMON_SUCC == Status)
    {
        MulPointPara.ParaReuse = PKC_DRV_KEY_NOT_REUSE;
        MulPointPara.PPtr = CurveparaPtr->PPtr;
        MulPointPara.APtr = CurveparaPtr->APtr;
        MulPointPara.PxPtr = QxPtr;
        MulPointPara.PyPtr = QyPtr;
        MulPointPara.KeyWordSize = CurveparaPtr->WordSize;
        MulPointPara.KPtr = CurveparaPtr->NPtr;
        MulPointPara.KWordSize = CurveparaPtr->WordSize;

        Crypto_SetMem((uint8 *)TempQx, CRYPTO_MASK_VALUE_FF, CRYPTO_ECC_KEY_MAX_BYTE_SIZE);
        Crypto_SetMem((uint8 *)TempQy, CRYPTO_MASK_VALUE_FF, CRYPTO_ECC_KEY_MAX_BYTE_SIZE);
        PkcRet = Pkc_MulPoint(&MulPointPara, TempQx, TempQy);
        if (PKC_SUCCESS == PkcRet)
        {
            Flag1 = Crypto_IsZeroNum((uint8 *)TempQx, CRYPTO_ECC_KEY_BYTE_SIZE);
            Flag2 = Crypto_IsZeroNum((uint8 *)TempQy, CRYPTO_ECC_KEY_BYTE_SIZE);
            if ((TRUE == (uint32)Flag1) && (TRUE == (uint32)Flag2))
            {
                VerifyRet = TRUE;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
        }
    }
    else
    {
    }

    return VerifyRet;
}

/**
 * @brief      Get the hash digest byte size.
 *
 * @param[in]  HashMode: The HASH function work mode.
 *
 * @return    uint32: The hash digest byte size.
 */
uint32 Crypto_GetHashDigestSize(const Crypto_HashModeType HashMode)
{
    uint32 TempHashByteSize;

    /* Get hash digest byte size */
    switch (HashMode)
    {
        case CRYPTO_MODE_SHA2_256:
        case CRYPTO_MODE_SHA2_256_NONE:
            TempHashByteSize = CRYPTO_SHA256_DIGEST_BYTE_SIZE;
            break;
        case CRYPTO_MODE_SHA2_384:
        case CRYPTO_MODE_SHA2_384_NONE:
            TempHashByteSize = CRYPTO_SHA384_DIGEST_BYTE_SIZE;
            break;
        case CRYPTO_MODE_SHA2_512:
        case CRYPTO_MODE_SHA2_512_NONE:
            TempHashByteSize = CRYPTO_SHA512_DIGEST_BYTE_SIZE;
            break;
        case CRYPTO_MODE_SM3:
        case CRYPTO_MODE_SM3_NONE:
            TempHashByteSize = CRYPTO_SM3_DIGEST_BYTE_SIZE;
            break;
        default:
            TempHashByteSize = CRYPTO_SHA256_DIGEST_BYTE_SIZE;
            break;
    }

    return TempHashByteSize;
}

/**
 * @brief      Init Hmac configuration parameters function.
 *
 * @param[in]  HmacConfigPtr: The Hmac configuration parameters.
 *
 * @return     None.
 *
 */
void Crypto_InitHmacConfigPara(Hmac_ConfigType *const HmacConfigPtr)
{
    if (NULL_PTR != HmacConfigPtr)
    {
        HmacConfigPtr->Algorithm = HMAC_SHA256;

        /* Hash calculation type */
        HmacConfigPtr->CalculationType = FALSE;

        /* Big endian type */
        HmacConfigPtr->InputFormat = TRUE;
        HmacConfigPtr->OutputFormat = TRUE;

        HmacConfigPtr->KeyInfo.KeyUsageType = KMU_EXTERNAL_KEY;
        HmacConfigPtr->KeyInfo.CmdType = KMU_NORMAL_CMD;
        HmacConfigPtr->KeyInfo.KeyPtr = NULL_PTR;
        HmacConfigPtr->KeyInfo.KeyLen = 0U;
        HmacConfigPtr->KeyInfo.OpMode = KMU_ZHX_ENCRYPT;
        HmacConfigPtr->KeyInfo.KeyType = KMU_ZHX_AES;
        HmacConfigPtr->KeyInfo.KeyBank = 0U;
        HmacConfigPtr->KeyInfo.XtsDataKeyBank = 0U;
        HmacConfigPtr->KeyInfo.KeyId = 0U;
        HmacConfigPtr->KeyInfo.XtsDataKeyId = 0U;
    }
    else
    {
        /* do nothing */
    }
}

/**
 * @brief      Get hmac hash algorithm block size in bytes.
 *
 * @param[in]  Algo: The input hash algorithm type.
 *
 * @return     uint32: The block byte size in bytes.
 */
uint32 Crypto_GetHmacBlockByteSize(const Hmac_AlgorithmType Algo)
{
    uint32 BlockByteSize;

    switch (Algo)
    {
        case HMAC_SM3:
            BlockByteSize = CRYPTO_HMAC_SM3_BLOCK_BYTE_SIZE;
            break;
        case HMAC_SHA256:
            BlockByteSize = CRYPTO_HMAC_SHA256_BLOCK_BYTE_SIZE;
            break;
        case HMAC_SHA384:
            BlockByteSize = CRYPTO_HMAC_SHA384_BLOCK_BYTE_SIZE;
            break;
        case HMAC_SHA512:
            BlockByteSize = CRYPTO_HMAC_SHA512_BLOCK_BYTE_SIZE;
            break;
        default:
            BlockByteSize = CRYPTO_HMAC_SHA256_BLOCK_BYTE_SIZE;
            break;
    }

    return BlockByteSize;
}

/**
 * @brief      Crypto get hash normal mode function.
 *
 * @param[in]  HashMode: The input all hash mode, include normal mode and NONE mode.
 *
 * @return     Crypto_HashModeType
 * @retval     CRYPTO_MODE_SHA2_256: CRYPTO SHA2 256 mode.
 * @retval     CRYPTO_MODE_SHA2_384: CRYPTO SHA2 384 mode.
 * @retval     CRYPTO_MODE_SHA2_512: CRYPTO SHA2 512 mode.
 * @retval     CRYPTO_MODE_SM3: CRYPTO SM3 mode.
 *
 */
Crypto_HashModeType Crypto_GetHashNormalMode(const Crypto_HashModeType HashMode)
{
    Crypto_HashModeType HashNormalMode;

    switch (HashMode)
    {
        case CRYPTO_MODE_SHA2_256:
        case CRYPTO_MODE_SHA2_256_NONE:
            HashNormalMode = CRYPTO_MODE_SHA2_256;
            break;
        case CRYPTO_MODE_SHA2_384:
        case CRYPTO_MODE_SHA2_384_NONE:
            HashNormalMode = CRYPTO_MODE_SHA2_384;
            break;
        case CRYPTO_MODE_SHA2_512:
        case CRYPTO_MODE_SHA2_512_NONE:
            HashNormalMode = CRYPTO_MODE_SHA2_512;
            break;
        case CRYPTO_MODE_SM3:
        case CRYPTO_MODE_SM3_NONE:
            HashNormalMode = CRYPTO_MODE_SM3;
            break;
        default:
            HashNormalMode = CRYPTO_MODE_SHA2_256;
            break;
    }

    return HashNormalMode;
}

/**
 * @brief      Crypto generate hash digest for message function.
 *
 * @param[in]  HashMode: The input hash mode type.
 * @param[in]  MessagePtr: The data buffer holding the input message.
 * @param[in]  MessageByteSize: The message length in bytes.
 *             The length of the message shall be greater than 0.
 * @param[out] HashPtr: The output hash digest.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Successful.
 * @retval     COMMON_ERR: Failed.
 *
 */
Common_ResultStatusType Crypto_GenerateHash(const Crypto_HashModeType HashMode,
                                            const uint8 *const        MessagePtr,
                                            const uint32 MessageByteSize, uint8 *const HashPtr)
{
    Common_ResultStatusType Res = COMMON_SUCC;
    Hmac_ConfigType         HmacConfig;

    if (NULL_PTR == HashPtr)
    {
        Res = COMMON_ERR;
    }
    else
    {
        Crypto_InitHmacConfigPara(&HmacConfig);

        /* Init hmac config parameters */
        switch (HashMode)
        {
            case CRYPTO_MODE_SHA2_256:
                HmacConfig.Algorithm = HMAC_SHA256;
                break;
            case CRYPTO_MODE_SHA2_384:
                HmacConfig.Algorithm = HMAC_SHA384;
                break;
            case CRYPTO_MODE_SHA2_512:
                HmacConfig.Algorithm = HMAC_SHA512;
                break;
            case CRYPTO_MODE_SM3:
                HmacConfig.Algorithm = HMAC_SM3;
                break;
            default:
                Res = COMMON_ERR;
                break;
        }

        if (COMMON_SUCC == Res)
        {
            Res = Hmac_GenerateHmac(MessagePtr, HashPtr, MessageByteSize, &HmacConfig);
        }
        else
        {
            /* do nothing */
        }
    }

    return Res;
}

/** @} end of group CryptoCommon_Public_FunctionDefinition */

/** @} end of group CRYPTOCOMMON */

/** @} end of group Z20K148MS_Peripheral_Driver */
