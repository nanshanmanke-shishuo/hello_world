/**************************************************************************************************/
/**
 * @file      : Crc_Drv.c
 * @brief     : Crc module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Crc_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup CRC
 *  @{
 */

/** @defgroup Crc_Private_MacroDefinition
 *  @{
 */

/**
 * @brief Lock operation related macro
 */
#define CRC_WRITE_UNLOCK  (0x5c000000U)
#define CRC_WRITE_LOCK    (1U)
#define CRC_UNLOCK_STATUS (0U)

/**
 * @brief Writes to the CRC data register are data values
 */
#define CRC_WRITE_DATA (0U)

/**
 * @brief Writes to the CRC data register are seed values
 */
#define CRC_WRITE_SEED (1U)

/**
 * @brief Both bits in bytes and bytes are transposed
 */
#define CRC_WRITE_BIT_Y_BYTE_Y (2U)

/**
 * @brief Only bytes are transposed; no bits in a byte are transposed
 */
#define CRC_WRITE_BIT_N_BYTE_Y (3U)

/**
 * @brief Word length in bytes
 */
#define CRC_WORD_IN_BYTES (4U)

/**
 * @brief Shift bits constant
 */
#define CRC_SHIFT_BITS_8  (8U)
#define CRC_SHIFT_BITS_16 (16U)
#define CRC_SHIFT_BITS_24 (24U)

/**
 * @brief Index increasing constant
 */
#define CRC_ADD_1 (1U)
#define CRC_ADD_2 (2U)
#define CRC_ADD_3 (3U)
#define CRC_ADD_4 (4U)

/** @} end of Crc_Private_MacroDefinition */

/** @defgroup Crc_Private_TypeDefinition
 *  @{
 */

/** @} end of group Crc_Private_TypeDefinition */

/** @defgroup Crc_Global_VariableDefinition
 *  @{
 */

/** @} end of group Crc_Global_VariableDefinition */

/** @defgroup Crc_Private_VariableDefinition
 *  @{
 */

/**
 * @brief   CRC register pointer
 */
static Reg_Crc_WType *const Crc_RegWPtr = (Reg_Crc_WType *)CRC_BASE_ADDR;

static Reg_Crc_BfType *const Crc_RegBfPtr = (Reg_Crc_BfType *)CRC_BASE_ADDR;

/** @} end of group Crc_Private_VariableDefinition */

/** @defgroup Crc_Private_FunctionDeclaration
 *  @{
 */

LOCAL_INLINE boolean Crc_UnlockRegAccess(void);

LOCAL_INLINE void Crc_LockRegAccess(const boolean SavedUnlockResult);

/** @} end of group Crc_Private_FunctionDeclaration */

/** @defgroup Crc_Private_FunctionDefinition
 * @{
 */

/**
 * @brief     This function unlocks CRC registers if write access is not allowed.
 *
 * @param[in] None
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Crc_UnlockRegAccess(void)
{
    boolean Ret = FALSE;

    /* check if write access of CRC register is locked or not */
    if (CRC_UNLOCK_STATUS != (uint32)Crc_RegBfPtr->CRC_CTRL.LOCK)
    {
        /* unlock write access */
        Crc_RegWPtr->CRC_CTRL = CRC_WRITE_UNLOCK;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing. */
    }
    return Ret;
}

/**
 * @brief     This function locks the write access of CRC registers.
 *
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            -TRUE: unlock is executed
 *            -FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Crc_LockRegAccess(const boolean SavedUnlockResult)
{
    if ((boolean)TRUE == SavedUnlockResult)
    {
        /* lock write access */
        Crc_RegBfPtr->CRC_CTRL.LOCK = CRC_WRITE_LOCK;
    }
    else
    {
        /* Do nothing. */
    }
}

/** @} end of group Crc_Private_FunctionDefinition */

/** @defgroup Crc_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief        Initialization of CRC
 *
 * @param[in]    CrcConfigStructPtr: Point to a CRC configuration structure.
 *
 * @return       Common_ResultStatusType: The result of CRC configuration.
 * @retval       COMMON_ERR: Failed to configure CRC.
 * @retval       COMMON_SUCC: Configure CRC successfully.
 *
 * @note         1) In this version of the CRC, if user's configuration write type is CRC_WRITE_NO
 *                  (No Transposition), the actual configuration is bits not transposed, bytes
 *                  transposed. If user's configuration write type is CRC_WRITE_BIT_Y_BYTE_N
 *                  (bits in bytes transposed, bytes not transposed), the actual configuration
 *                  is both bits in bytes and bytes transposed.
 *               2) The CRC_CTRL register will be locked after calling Crc_Init().
 *
 */
Common_ResultStatusType Crc_Init(const Crc_ConfigType *const CrcConfigStructPtr)
{
    Common_ResultStatusType Ret = COMMON_ERR;
    if (NULL_PTR != CrcConfigStructPtr)
    {
        (void)Crc_UnlockRegAccess();
        Crc_RegBfPtr->CRC_CTRL.MODE = (uint32)(CrcConfigStructPtr->DataMode);
        Crc_RegBfPtr->CRC_CTRL.CR = (uint32)(CrcConfigStructPtr->CompRead);
        if ((uint32)CRC_MODE_16BIT == (uint32)Crc_RegBfPtr->CRC_CTRL.MODE)
        {
            Crc_RegBfPtr->CRC_POLY.LPHW = CrcConfigStructPtr->Poly;
        }
        else
        {
            Crc_RegWPtr->CRC_POLY = CrcConfigStructPtr->Poly;
        }

        if (CRC_WRITE_NO == CrcConfigStructPtr->WriteType)
        {
            Crc_RegBfPtr->CRC_CTRL.WT = CRC_WRITE_BIT_N_BYTE_Y;
        }
        else
        {
            Crc_RegBfPtr->CRC_CTRL.WT = CRC_WRITE_BIT_Y_BYTE_Y;
        }
        Crc_RegBfPtr->CRC_CTRL.RT = (uint32)(CrcConfigStructPtr->ReadType);
        Crc_RegBfPtr->CRC_CTRL.WS = CRC_WRITE_SEED;
        Crc_RegWPtr->CRC_DATA = CrcConfigStructPtr->SeedValue;
        Ret = COMMON_SUCC;
    }
    else
    {
        /* Do nothing */
    }
    Crc_LockRegAccess(TRUE);
    return Ret;
}

/**
 * @brief        CRC calculation in 16 bits mode
 *
 * @param[in]    DataValue: 8 bits input data array.
 * @param[in]    Length: The length of the input value array.
 * @param[in]    NewSeed: Sets new CRC calculations:
 *                        - COMMON_ENABLE: New seed sets and start a new calculation
 *                        - COMMON_DISABLE: Seed argument ignored, continues old calculation
 * @param[in]    SeedValue: New seed data if new seed is enabled, else ignored.
 *
 * @return       16-bit calculation results.
 *
 * @note         1) If want to start a new calculation must enable new seed.
 *               2) It can be multiply called if the input is subcontracting transferred.
 *
 */
uint16 Crc_Calc16Bit(const uint8 DataValue[], const uint32 Length,
                     const Common_ControlStateType NewSeed, const uint16 SeedValue)
{
    uint16        Ret;
    uint32        Index = 0U;
    uint32        Data32Bit, TempRet;
    const uint32  ReadTypeVal = (uint32)Crc_RegBfPtr->CRC_CTRL.RT;
    uint32        TempLen = Length;
    const boolean GlobalUnlockResult = Crc_UnlockRegAccess();
    if (COMMON_ENABLE == NewSeed)
    {
        Crc_RegBfPtr->CRC_CTRL.WS = CRC_WRITE_SEED;
        Crc_RegWPtr->CRC_DATA = (uint32)SeedValue;
    }
    else
    {
        /* Do nothing */
    }
    Crc_RegBfPtr->CRC_CTRL.WS = CRC_WRITE_DATA;
    while (TempLen >= CRC_WORD_IN_BYTES)
    {
        Data32Bit = ((uint32)DataValue[Index]);
        Data32Bit |= ((uint32)DataValue[Index + CRC_ADD_1] << CRC_SHIFT_BITS_8);
        Data32Bit |= ((uint32)DataValue[Index + CRC_ADD_2] << CRC_SHIFT_BITS_16);
        Data32Bit |= ((uint32)DataValue[Index + CRC_ADD_3] << CRC_SHIFT_BITS_24);
        Index = Index + CRC_ADD_4;
        *(volatile uint32 *)(&(Crc_RegWPtr->CRC_DATA)) = Data32Bit;
        TempLen = TempLen - CRC_WORD_IN_BYTES;
    }

    while (TempLen > 0U)
    {
        *(volatile uint8 *)&(Crc_RegWPtr->CRC_DATA) = DataValue[Index];
        TempLen = TempLen - 1U;
        Index = Index + 1U;
    }

    if (((uint32)CRC_READ_NO == ReadTypeVal) || ((uint32)CRC_READ_BIT_Y_BYTE_N == ReadTypeVal))
    {
        Ret = (uint16)(Crc_RegWPtr->CRC_DATA);
    }
    else
    {
        TempRet = Crc_RegWPtr->CRC_DATA;
        Ret = (uint16)(TempRet >> CRC_SHIFT_BITS_16);
    }
    Crc_LockRegAccess(GlobalUnlockResult);
    return Ret;
}

/**
 * @brief        CRC calculation in 32 bits mode
 *
 * @param[in]    DataValue: 8 bits input data array.
 * @param[in]    Length: The length of the input array.
 * @param[in]    NewSeed: Sets new CRC calculations:
 *                        - COMMON_ENABLE: New seed sets and start a new calculation
 *                        - COMMON_DISABLE: Seed argument ignored, continues old calculation
 * @param[in]    SeedValue: New seed data if new seed is enabled, else ignored.
 *
 * @return       32-bit calculation results.
 *
 * @note         1) If want to start a new calculation must enable new seed.
 *               2) It can be multiply called if the input is subcontracting transferred.
 *
 */
uint32 Crc_Calc32Bit(const uint8 DataValue[], const uint32 Length,
                     const Common_ControlStateType NewSeed, const uint32 SeedValue)
{
    uint32        Index = 0U;
    uint32        Data32Bit;
    uint32        TempLen = Length;
    const boolean GlobalUnlockResult = Crc_UnlockRegAccess();
    if (COMMON_ENABLE == NewSeed)
    {
        Crc_RegBfPtr->CRC_CTRL.WS = CRC_WRITE_SEED;
        Crc_RegWPtr->CRC_DATA = SeedValue;
    }
    else
    {
        /* Do nothing */
    }
    Crc_RegBfPtr->CRC_CTRL.WS = CRC_WRITE_DATA;
    while (TempLen >= CRC_WORD_IN_BYTES)
    {
        Data32Bit = ((uint32)DataValue[Index]);
        Data32Bit |= ((uint32)DataValue[Index + CRC_ADD_1] << CRC_SHIFT_BITS_8);
        Data32Bit |= ((uint32)DataValue[Index + CRC_ADD_2] << CRC_SHIFT_BITS_16);
        Data32Bit |= ((uint32)DataValue[Index + CRC_ADD_3] << CRC_SHIFT_BITS_24);
        Index = Index + CRC_ADD_4;
        *(volatile uint32 *)(&(Crc_RegWPtr->CRC_DATA)) = Data32Bit;
        TempLen = TempLen - CRC_WORD_IN_BYTES;
    }

    while (TempLen > 0U)
    {
        *(volatile uint8 *)&(Crc_RegWPtr->CRC_DATA) = DataValue[Index];
        TempLen = TempLen - 1U;
        Index = Index + 1U;
    }
    Crc_LockRegAccess(GlobalUnlockResult);
    return Crc_RegWPtr->CRC_DATA;
}

/** @} end of group Crc_Public_FunctionDefinition */

/** @} end of group CRC */

/** @} end of group Z20K148MS_Peripheral_Driver */
