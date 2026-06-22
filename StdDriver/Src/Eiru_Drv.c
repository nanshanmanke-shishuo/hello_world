/**************************************************************************************************/
/**
 * @file      : Eiru_Drv.c
 * @brief     : EIRU module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Eiru_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup EIRU
 *  @{
 */

/** @defgroup Eiru_Private_MacroDefinition
 *  @{
 */
#define EIRU_REG_NUM               ((uint32)2U)
#define EIRU_ECC_BIT_NUM           ((uint32)7U)
#define EIRU_DATA_BIT_NUM          ((uint32)32U)
#define EIRU_UNLOCK_KEY            ((uint32)0x5C000000U)
#define EIRU_ACC_TYPE_MASK         ((uint32)0x00000001U)
#define EIRU_ACC_MODE_MASK         ((uint32)0x00000002U)
#define EIRU_BUFFERABLE_MASK       ((uint32)0x00000004U)
#define EIRU_CACHEABLE_MASK        ((uint32)0x00000008U)
#define EIRU_CACHE_FAULT_ADDR_MASK ((uint32)0x00007FFFU)
/** @} end of group Eiru_Private_MacroDefinition */

/** @defgroup Eiru_Private_TypeDefinition
 *  @{
 */

/** @} end of group Eiru_Private_TypeDefinition */

/** @defgroup Eiru_Global_VariableDefinition
 *  @{
 */

/** @} end of group Eiru_Global_VariableDefinition */

/** @defgroup Eiru_Private_VariableDefinition
 *  @{
 */

/*!< EIRU Register */
static Reg_Eiru_BfType *const Eiru_RegBfPtr[EIRU_REG_NUM] = {
    (Reg_Eiru_BfType *)EIRU_BASE_ADDR, (Reg_Eiru_BfType *)EIRU_RET_BASE_ADDR
};
/*!< EIRU word Register */
static Reg_Eiru_WType *const Eiru_RegWPtr[EIRU_REG_NUM] = {
    (Reg_Eiru_WType *)EIRU_BASE_ADDR, (Reg_Eiru_WType *)EIRU_RET_BASE_ADDR
};

/**
 *  @brief Data bit mask array
 */
static const uint32 Eiru_DataBitMask[EIRU_DATA_BIT_NUM + 1U] = {
    0x00000001U, /*!< Data bit 0 mask */
    0x00000002U, /*!< Data bit 1 mask */
    0x00000004U, /*!< Data bit 2 mask */
    0x00000008U, /*!< Data bit 3 mask */
    0x00000010U, /*!< Data bit 4 mask */
    0x00000020U, /*!< Data bit 5 mask */
    0x00000040U, /*!< Data bit 6 mask */
    0x00000080U, /*!< Data bit 7 mask */
    0x00000100U, /*!< Data bit 8 mask */
    0x00000200U, /*!< Data bit 9 mask */
    0x00000400U, /*!< Data bit 10 mask */
    0x00000800U, /*!< Data bit 11 mask */
    0x00001000U, /*!< Data bit 12 mask */
    0x00002000U, /*!< Data bit 13 mask */
    0x00004000U, /*!< Data bit 14 mask */
    0x00008000U, /*!< Data bit 15 mask */
    0x00010000U, /*!< Data bit 16 mask */
    0x00020000U, /*!< Data bit 17 mask */
    0x00040000U, /*!< Data bit 18 mask */
    0x00080000U, /*!< Data bit 19 mask */
    0x00100000U, /*!< Data bit 20 mask */
    0x00200000U, /*!< Data bit 21 mask */
    0x00400000U, /*!< Data bit 22 mask */
    0x00800000U, /*!< Data bit 23 mask */
    0x01000000U, /*!< Data bit 24 mask */
    0x02000000U, /*!< Data bit 25 mask */
    0x04000000U, /*!< Data bit 26 mask */
    0x08000000U, /*!< Data bit 27 mask */
    0x10000000U, /*!< Data bit 28 mask */
    0x20000000U, /*!< Data bit 29 mask */
    0x40000000U, /*!< Data bit 30 mask */
    0x80000000U, /*!< Data bit 31 mask */
    0xFFFFFFFFU  /*!< Data all bits */
};

/** @} end of group Eiru_Private_VariableDefinition */

/** @defgroup Eiru_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE Common_FlagStatusType Eiru_UnlockCtrlReg(const Eiru_RetentionType RetentionType);
LOCAL_INLINE void                  Eiru_LockCtrlReg(const Common_FlagStatusType RegLockFlag,
                                                    const Eiru_RetentionType    RetentionType);
/** @} end of group Eiru_Private_FunctionDeclaration */

/** @defgroup Eiru_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief      Unlock EIRU_CR register.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: Original status is unlocked.
 * @retval     COMMON_SET: Original status is locked.
 *
 */
LOCAL_INLINE Common_FlagStatusType Eiru_UnlockCtrlReg(const Eiru_RetentionType RetentionType)
{
    Common_FlagStatusType RegLockFlag = COMMON_RESET;
    if ((uint32)(Eiru_RegBfPtr[RetentionType]->EIRU_CR.LOCK) != 0U)
    {
        /* unlock */
        Eiru_RegWPtr[RetentionType]->EIRU_CR = EIRU_UNLOCK_KEY;
        RegLockFlag = COMMON_SET;
    }
    else
    {
        /* do nothing */
    }

    return RegLockFlag;
}

/**
 * @brief      Lock EIRU_CR register.
 *
 * @param[in]  RegLockFlag: Original register lock/unlock status.
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 *
 * @return     None
 *
 */
LOCAL_INLINE void Eiru_LockCtrlReg(const Common_FlagStatusType RegLockFlag,
                                   const Eiru_RetentionType    RetentionType)
{
    if (COMMON_SET == RegLockFlag)
    {
        Eiru_RegBfPtr[RetentionType]->EIRU_CR.LOCK = 1U;
    }
    else
    {
        /* do nothing */
    }
}
/** @} end of group Eiru_Private_FunctionDefinition */

/** @defgroup Eiru_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Sets the ecc configuration structure to default values.
 *
 * @param[out] ConfigPtr: A pointer to the ecc configuration structure.
 *
 * @return     None
 *
 * @note       The parameter EccConfig should not be passed with NULL_PTR.
 *
 */
void Eiru_GetEccDefaultConfig(Eiru_ConfigType *const ConfigPtr)
{
    COMMON_ASSERT(ConfigPtr != NULL_PTR);
    /* By default the ecc error injection address is 0xffffffff*/
    ConfigPtr->EccErrInjectEnable   = COMMON_DISABLE;
    ConfigPtr->EeiAddress           = 0x0U;
    ConfigPtr->ReadEccDisable       = COMMON_DISABLE;
    ConfigPtr->WriteEccDisable      = COMMON_DISABLE;
    ConfigPtr->SingleBitDisable     = COMMON_DISABLE;
    ConfigPtr->MultiBitDisable      = COMMON_DISABLE;
    ConfigPtr->PrtErrDisCacheEnable = COMMON_DISABLE;
    ConfigPtr->PrtErrReportEnable   = COMMON_DISABLE;
}

/**
 * @brief      Config SRAM ECC. SRAM ECC is enabled by default. ECC config can
 *             be changed through this function.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  ConfigPtr: points to the struct that stores the parameters.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       The parameter ConfigPtr should not be passed with NULL_PTR.
 *             If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_Init(const Eiru_RetentionType RetentionType, const Eiru_SramType Sram,
                                  const Eiru_ConfigType *const ConfigPtr)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    Common_FlagStatusType   RegLockStat0;
    Common_FlagStatusType   RegLockStat1;
    COMMON_ASSERT(ConfigPtr != NULL_PTR);
    RegLockStat0 = Eiru_UnlockCtrlReg(RetentionType);

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        RegLockStat1 = Eiru_UnlockCtrlReg(EIRU_NON_RETENTION);

        Eiru_RegBfPtr[EIRU_NON_RETENTION]->EIRU_CR.CACHE_ERR_EN =
            (uint32)ConfigPtr->PrtErrReportEnable;
        Eiru_RegBfPtr[EIRU_NON_RETENTION]->EIRU_CR.CACHE_DIS_EN =
            (uint32)ConfigPtr->PrtErrDisCacheEnable;

        Eiru_LockCtrlReg(RegLockStat1, EIRU_NON_RETENTION);

        Eiru_RegWPtr[RetentionType]->EIRU_EEIADDR = ConfigPtr->EeiAddress;
        if (EIRU_SRAM_0 == Sram)
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_ER_DIS = (uint32)ConfigPtr->ReadEccDisable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_EW_DIS = (uint32)ConfigPtr->WriteEccDisable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_EEI_EN =
                (uint32)ConfigPtr->EccErrInjectEnable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_ESB_DIS =
                (uint32)ConfigPtr->SingleBitDisable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_EMB_DIS =
                (uint32)ConfigPtr->MultiBitDisable;
        }
        else /* EIRU_SRAM_1 == Sram */
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_ER_DIS = (uint32)ConfigPtr->ReadEccDisable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_EW_DIS = (uint32)ConfigPtr->WriteEccDisable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_EEI_EN =
                (uint32)ConfigPtr->EccErrInjectEnable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_ESB_DIS =
                (uint32)ConfigPtr->SingleBitDisable;
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_EMB_DIS =
                (uint32)ConfigPtr->MultiBitDisable;
        }
    }

    Eiru_LockCtrlReg(RegLockStat0, RetentionType);
    return RetValue;
}

/**
 * @brief      Set ECC error injection address
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  EeiAddress: ECC error injection address.
 *
 * @return     None
 *
 * @note       Only bit[31:2] of the address takes affect as [1:0] are reserved.
 *             Refer to RM for more information.
 *
 */
void Eiru_SetErrInjectAddress(const Eiru_RetentionType RetentionType, const uint32 EeiAddress)
{
    Eiru_RegWPtr[RetentionType]->EIRU_EEIADDR = EeiAddress;
}

/**
 * @brief      Sram ECC read control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC read status :
 *                   - COMMON_ENABLE: Sram ECC read disable
 *                   - COMMON_DISABLE: Sram ECC read enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetReadDisable(const Eiru_RetentionType      RetentionType,
                                            const Eiru_SramType           Sram,
                                            const Common_ControlStateType NewStatus)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    Common_FlagStatusType   RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(RetentionType);

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_SRAM_0 == Sram)
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_ER_DIS = (uint32)NewStatus;
        }
        else /* EIRU_SRAM_1 == sram */
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_ER_DIS = (uint32)NewStatus;
        }
    }

    Eiru_LockCtrlReg(RegLockStat, RetentionType);
    return RetValue;
}

/**
 * @brief      Sram ECC write control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC write status:
 *                 - COMMON_ENABLE: Sram ECC write disable
 *                 - COMMON_DISABLE: Sram ECC write enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetWriteDisable(const Eiru_RetentionType      RetentionType,
                                             const Eiru_SramType           Sram,
                                             const Common_ControlStateType NewStatus)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    Common_FlagStatusType   RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(RetentionType);

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_SRAM_0 == Sram)
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_EW_DIS = (uint32)NewStatus;
        }
        else /* EIRU_SRAM_1 == sram */
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_EW_DIS = (uint32)NewStatus;
        }
    }

    Eiru_LockCtrlReg(RegLockStat, RetentionType);
    return RetValue;
}

/**
 * @brief      Sram ECC single bit control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC single bit status :
 *                 - COMMON_ENABLE: Sram ECC single bit disable
 *                 - COMMON_DISABLE: Sram ECC single bit enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetSingleBitDisable(const Eiru_RetentionType      RetentionType,
                                                 const Eiru_SramType           Sram,
                                                 const Common_ControlStateType NewStatus)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    Common_FlagStatusType   RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(RetentionType);

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_SRAM_0 == Sram)
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_ESB_DIS = (uint32)NewStatus;
        }
        else /*EIRU_SRAM_1 == sram*/
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_ESB_DIS = (uint32)NewStatus;
        }
    }

    Eiru_LockCtrlReg(RegLockStat, RetentionType);
    return RetValue;
}

/**
 * @brief      Sram ECC multi bit control.
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC multi bit status :
 *                 - COMMON_ENABLE: Sram ECC multi bit disable
 *                 - COMMON_DISABLE: Sram ECC multi bit enable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetMultiBitDisable(const Eiru_RetentionType      RetentionType,
                                                const Eiru_SramType           Sram,
                                                const Common_ControlStateType NewStatus)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    Common_FlagStatusType   RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(RetentionType);

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_SRAM_0 == Sram)
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_EMB_DIS = (uint32)NewStatus;
        }
        else /* EIRU_SRAM_1 == sram */
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_EMB_DIS = (uint32)NewStatus;
        }
    }

    Eiru_LockCtrlReg(RegLockStat, RetentionType);
    return RetValue;
}

/**
 * @brief      ECC error injection enable
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  NewStatus: Sram ECC err injection enable :
 *                 - COMMON_ENABLE: ECC err injection enable
 *                 - COMMON_DISABLE: ECC err injection disable
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetErrInjectEnable(const Eiru_RetentionType      RetentionType,
                                                const Eiru_SramType           Sram,
                                                const Common_ControlStateType NewStatus)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    Common_FlagStatusType   RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(RetentionType);

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_SRAM_0 == Sram)
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM0_EEI_EN = (uint32)NewStatus;
        }
        else /* EIRU_SRAM_1 == sram */
        {
            Eiru_RegBfPtr[RetentionType]->EIRU_CR.SRAM1_EEI_EN = (uint32)NewStatus;
        }
    }

    Eiru_LockCtrlReg(RegLockStat, RetentionType);
    return RetValue;
}

/**
 * @brief      Set ECC Injection Bit
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  EccBit: set the error injection bit
 * @param[in]  EccBitMask: Mask/Unmask error injection bit
                     - EIRU_INJECTION_MASK
                     - EIRU_INJECTION_UNMASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetEccInjectBit(const Eiru_RetentionType     RetentionType,
                                             const Eiru_SramType          Sram,
                                             const Eiru_EccMaskBitType    EccBit,
                                             const Eiru_InjectionMaskType EccBitMask)
{
    /**
     *  @brief ECC bit mask array
     */
    const uint32            Eiru_EccBitMask[EIRU_ECC_BIT_NUM + 1U] = {
        0x00000001U, /*!< ECC bit 0 mask */
        0x00000002U, /*!< ECC bit 1 mask */
        0x00000004U, /*!< ECC bit 2 mask */
        0x00000008U, /*!< ECC bit 3 mask */
        0x00000010U, /*!< ECC bit 4 mask */
        0x00000020U, /*!< ECC bit 5 mask */
        0x00000040U, /*!< ECC bit 6 mask */
        0x0000007FU  /*!< ECC all bits */
    };
    Common_ResultStatusType RetValue = COMMON_SUCC;

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_INJECTION_MASK == EccBitMask)
        {
            if (EIRU_SRAM_0 == Sram)
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_ECCMASK &= (~Eiru_EccBitMask[EccBit]);
            }
            else
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_ECCMASK &= (~Eiru_EccBitMask[EccBit]);
            }
        }
        else /* EIRU_INJECTION_UNMASK == eccBitMask */
        {
            if (EIRU_SRAM_0 == Sram)
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_ECCMASK |= Eiru_EccBitMask[EccBit];
            }
            else
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_ECCMASK |= Eiru_EccBitMask[EccBit];
            }
        }
    }

    return RetValue;
}

/**
 * @brief      Clear All ECC Mask Bits
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_ClearEccInjectBits(const Eiru_RetentionType RetentionType,
                                                const Eiru_SramType      Sram)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else if (EIRU_SRAM_0 == Sram)
    {
        Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_ECCMASK = 0x0U;
    }
    else /* EIRU_SRAM_1 == sram */
    {
        Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_ECCMASK = 0x0U;
    }

    return RetValue;
}

/**
 * @brief      Set ECC data injection bit
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  DataBit: set the data injection bit
 * @param[in]  DataBitMask: Mask/Unmask data injection bit
                     - EIRU_INJECTION_MASK
                     - EIRU_INJECTION_UNMASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_SetDataInjectBit(const Eiru_RetentionType     RetentionType,
                                              const Eiru_SramType          Sram,
                                              const Eiru_DataBitMaskType   DataBit,
                                              const Eiru_InjectionMaskType DataBitMask)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else
    {
        if (EIRU_INJECTION_MASK == DataBitMask)
        {
            if (EIRU_SRAM_0 == Sram)
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_DATAMASK &= (~Eiru_DataBitMask[DataBit]);
            }
            else
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_DATAMASK &= (~Eiru_DataBitMask[DataBit]);
            }
        }
        else /* EIRU_INJECTION_UNMASK == dataBitMask*/
        {
            if (EIRU_SRAM_0 == Sram)
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_DATAMASK |= Eiru_DataBitMask[DataBit];
            }
            else
            {
                Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_DATAMASK |= Eiru_DataBitMask[DataBit];
            }
        }
    }

    return RetValue;
}

/**
 * @brief      Clear All Data Mask Bits
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_ClearDataInjectBits(const Eiru_RetentionType RetentionType,
                                                 const Eiru_SramType      Sram)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else if (EIRU_SRAM_0 == Sram)
    {
        Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_DATAMASK = 0x0U;
    }
    else /* EIRU_SRAM_1 == sram */
    {
        Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_DATAMASK = 0x0U;
    }

    return RetValue;
}

/**
 * @brief      Get SRAM ECC error cause
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[out] Cause: the cause of SRAM COMMON_ERR error will be stored in the struct
 *                    that is pointed by this parameter.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       The parameter Cause should not be passed with NULL_PTR.
 *             If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_GetSramEccErrCause(const Eiru_RetentionType        RetentionType,
                                                const Eiru_SramType             Sram,
                                                Eiru_SramEccErrCauseType *const Cause)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    COMMON_ASSERT((Cause != NULL_PTR));

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else if (EIRU_SRAM_0 == Sram)
    {
        Cause->ErrFaultAddr = Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_FADDR;
        Cause->ErrFaultData = Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_FDATA;
        Cause->ErrFaultMaster =
            (Eiru_MasterType)(Eiru_RegBfPtr[RetentionType]->EIRU_SRAM0_EESR.EFMST);
        Cause->ErrFaultSize =
            (Eiru_AccessSizeType)(Eiru_RegBfPtr[RetentionType]->EIRU_SRAM0_EESR.EFSIZE);
        Cause->AccessType =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_EESR) & EIRU_ACC_TYPE_MASK) == 0U)
                ? EIRU_ACC_TYPE_OPCODE
                : EIRU_ACC_TYPE_DATA;
        Cause->AccessMode =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_EESR) & EIRU_ACC_MODE_MASK) == 0U)
                ? EIRU_ACC_MODE_USER
                : EIRU_ACC_MODE_PRIVIL;
        Cause->BufferableStatus =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_EESR) & EIRU_BUFFERABLE_MASK) == 0U)
                ? EIRU_NON_BUFFERABLE
                : EIRU_BUFFERABLE;
        Cause->CacheableStatus =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_EESR) & EIRU_CACHEABLE_MASK) == 0U)
                ? EIRU_NON_CACHEABLE
                : EIRU_CACHEABAL;
    }
    else /* EIRU_SRAM_1 == sram */
    {
        Cause->ErrFaultAddr = Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_FADDR;
        Cause->ErrFaultData = Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_FDATA;
        Cause->ErrFaultMaster =
            (Eiru_MasterType)(Eiru_RegBfPtr[RetentionType]->EIRU_SRAM1_EESR.EFMST);
        Cause->ErrFaultSize =
            (Eiru_AccessSizeType)(Eiru_RegBfPtr[RetentionType]->EIRU_SRAM1_EESR.EFSIZE);
        Cause->AccessType =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_EESR) & EIRU_ACC_TYPE_MASK) == 0U)
                ? EIRU_ACC_TYPE_OPCODE
                : EIRU_ACC_TYPE_DATA;
        Cause->AccessMode =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_EESR) & EIRU_ACC_MODE_MASK) == 0U)
                ? EIRU_ACC_MODE_USER
                : EIRU_ACC_MODE_PRIVIL;
        Cause->BufferableStatus =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_EESR) & EIRU_BUFFERABLE_MASK) == 0U)
                ? EIRU_NON_BUFFERABLE
                : EIRU_BUFFERABLE;
        Cause->CacheableStatus =
            (((Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_EESR) & EIRU_CACHEABLE_MASK) == 0U)
                ? EIRU_NON_CACHEABLE
                : EIRU_CACHEABAL;
    }
    return RetValue;
}

/**
 * @brief      Get SRAM ECC error status
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  ErrMask: select the mask of error to get :
 *               - EIRU_SRAM_ECC_ERR_SINGLEBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_MULTIBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_OVERRUN_MASK
 *               - EIRU_SRAM_ECC_ERR_ALL_MASK
 *
 * @param[out] ErrStat: pointer to store error status
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       The parameter ErrStat should not be passed with NULL_PTR.
 *             If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_GetSramEccErrStatus(const Eiru_RetentionType RetentionType,
                                                 const Eiru_SramType Sram, const uint32 ErrMask,
                                                 Common_FlagStatusType *const ErrStat)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;
    COMMON_ASSERT((ErrStat != NULL_PTR));
    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else if (EIRU_SRAM_0 == Sram)
    {
        *ErrStat = ((Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_EESR & (uint32)ErrMask) != 0U)
                       ? COMMON_SET
                       : COMMON_RESET;
    }
    else /* EIRU_SRAM_1 == sram */
    {
        *ErrStat = ((Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_EESR & (uint32)ErrMask) != 0U)
                       ? COMMON_SET
                       : COMMON_RESET;
    }

    return RetValue;
}

/**
 * @brief      Clear SRAM ECC error status
 *
 * @param[in]  RetentionType: select retention SRAM or not
                     - EIRU_NON_RETENTION
                     - EIRU_RETENTION
 * @param[in]  Sram: select which SRAM to config:
                     - EIRU_SRAM_0(not available for DEV_Z20K146MB)
                     - EIRU_SRAM_1
 * @param[in]  ErrMask: select the mask of error to clear :
 *               - EIRU_SRAM_ECC_ERR_SINGLEBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_MULTIBIT_MASK
 *               - EIRU_SRAM_ECC_ERR_ALL_MASK
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Execute operation successfully.
 * @retval     COMMON_ERR: Some error, retention sram register is invalid.
 *
 * @note       If user wants to control retention SRAM, only the SRAM0 field
 *             of retention EIRU register is valid. If parameter Sram is passed
 *             with EIRU_SRAM_1, the function returns with COMMON_ERR.
 *
 */
Common_ResultStatusType Eiru_ClearSramEccErrStatus(const Eiru_RetentionType RetentionType,
                                                   const Eiru_SramType Sram, const uint32 ErrMask)
{
    Common_ResultStatusType RetValue = COMMON_SUCC;

    if ((EIRU_RETENTION == RetentionType) && (Sram != EIRU_SRAM_0))
    {
        RetValue = COMMON_ERR;
    }
#ifdef DEV_Z20K146MB
    else if ((EIRU_NON_RETENTION == RetentionType) && (Sram != EIRU_SRAM_1))
    {
        RetValue = COMMON_ERR;
    }
#endif
    else if (EIRU_SRAM_0 == Sram)
    {
        Eiru_RegWPtr[RetentionType]->EIRU_SRAM0_EESR = (uint32)ErrMask;
    }
    else
    {
        Eiru_RegWPtr[RetentionType]->EIRU_SRAM1_EESR = (uint32)ErrMask;
    }

    return RetValue;
}

/**
 * @brief      Cache error report control.
 *
 * @param[in]  NewStatus: Sram ECC multi bit status :
 *                 - COMMON_ENABLE: Cache error report disable
 *                 - COMMON_DISABLE: Cache error report enable
 *
 * @return     None
 *
 */
void Eiru_SetCacheErrReportEnable(const Common_ControlStateType NewStatus)
{
    Common_FlagStatusType RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(EIRU_NON_RETENTION);

    Eiru_RegBfPtr[EIRU_NON_RETENTION]->EIRU_CR.CACHE_ERR_EN = (uint32)NewStatus;

    Eiru_LockCtrlReg(RegLockStat, EIRU_NON_RETENTION);
}

/**
 * @brief      Disable CACHE when a parity error occurs.
 *
 * @param[in]  NewStatus: Parity error disable cache control :
 *                 - COMMON_ENABLE: disable CACHE when a parity error occurs
 *                 - COMMON_DISABLE: CACHE works normally when a parity error occurs
 *
 * @return     None
 *
 */
void Eiru_SetDisableCacheWhenParityErr(const Common_ControlStateType NewStatus)
{
    Common_FlagStatusType RegLockStat;
    RegLockStat = Eiru_UnlockCtrlReg(EIRU_NON_RETENTION);

    Eiru_RegBfPtr[EIRU_NON_RETENTION]->EIRU_CR.CACHE_DIS_EN = (uint32)NewStatus;

    Eiru_LockCtrlReg(RegLockStat, EIRU_NON_RETENTION);
}

/**
 * @brief      Get CACHE parity error address
 *
 * @param[out] ErrAddr: pointer to store fault address
 *
 * @return     None
 *
 */
void Eiru_GetCacheParityErrAddr(uint32 *const ErrAddr)
{
    COMMON_ASSERT(ErrAddr != NULL_PTR);
    *ErrAddr =
        (uint32)Eiru_RegWPtr[EIRU_NON_RETENTION]->EIRU_CACHE_FSR & EIRU_CACHE_FAULT_ADDR_MASK;
}

/**
 * @brief      Get CACHE parity error status
 *
 * @param[in]  PrtErrMask: select the mask of error status to get :
 *               - EIRU_CACHE_PRT_ERR_FLAG_MASK: CACHE parity error flag
 *               - EIRU_CACHE_PRT_ERR_OVERRUN_MASK: CACHE parity error overrun
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_SET: Specific error status is set.
 * @retval     COMMON_RESET: Specific error status is not set.
 *
 */
Common_FlagStatusType Eiru_GetCacheParityErrStatus(const Eiru_CacheParityErrMaskType PrtErrMask)
{
    return ((uint32)((Eiru_RegWPtr[EIRU_NON_RETENTION]->EIRU_CACHE_FSR) &
                     (1UL << (uint32)PrtErrMask)) != 0U)
               ? COMMON_SET
               : COMMON_RESET;
}

/**
 * @brief      Clear CACHE parity error status
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Eiru_ClearCacheParityErrStatus(void)
{
    Eiru_RegWPtr[EIRU_NON_RETENTION]->EIRU_CACHE_FSR =
        (1UL << (uint32)EIRU_CACHE_PRT_ERR_FLAG_MASK);
}

/** @} end of group Eiru_Public_FunctionDefinition */

/** @} end of group EIRU */

/** @} end of group Z20K148MS_Peripheral_Driver */
