/**************************************************************************************************/
/**
 * @file      : Tmu_Drv.c
 * @brief     : TMU module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Tmu_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup TMU
 *  @{
 */

/** @defgroup Tmu_Private_MacroDefinition
 *  @{
 */
#define TMU_KEY_UNLOCK_TMU (0x5B000000U) /* TMU unlock sequence for TMU registers */
/** @} end of group Tmu_Private_MacroDefinition*/

/** @defgroup Tmu_Private_TypeDefinition
 *  @{
 */

/** @} end of group Tmu_Private_TypeDefinition */

/** @defgroup Tmu_Global_VariableDefinition
 *  @{
 */

/** @} end of group Tmu_Global_VariableDefinition */

/** @defgroup Tmu_Private_VariableDefinition
 *  @{
 */
static Reg_Tmu_BfType *const Tmu_RegBfPtr = (Reg_Tmu_BfType *)TMU_BASE_ADDR;
static Reg_Tmu_WType *const  Tmu_RegWPtr = (Reg_Tmu_WType *)TMU_BASE_ADDR;

/** @} end of group Tmu_Private_VariableDefinition */

/** @defgroup Tmu_Private_FunctionDeclaration
 *  @{
 */

/** @} end of group Tmu_Private_FunctionDeclaration */

/** @defgroup Tmu_Private_FunctionDefinition
 *  @{
 */

/** @} end of group Tmu_Private_FunctionDefinition */

/** @defgroup Tmu_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Set source for TMU target module.
 *
 * @param[in]  Source: Selects one of the TMU sources
 * @param[in]  Module: Selects target module of the TMU modules
 *
 * @return     none
 *
 */
void Tmu_SetSourceForModule(const Tmu_SourceType Source, const Tmu_ModuleType Module)
{
    boolean      LocalUnlockResult = FALSE;
    const uint32 Tmp = (uint32)Tmu_RegBfPtr->TMU_CFG[Module].LOCK;

    if (Tmp != 0U)
    {
        /* unlock this register */
        Tmu_RegWPtr->TMU_CFG[Module] = TMU_KEY_UNLOCK_TMU;
        LocalUnlockResult = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    Tmu_RegBfPtr->TMU_CFG[Module].SEL = (uint32)Source;

    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* lock */
        Tmu_RegBfPtr->TMU_CFG[Module].LOCK = 0x01U;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Get source for TMU target module.
 *
 * @param[in]  module: Selects target module of the TMU modules
 *
 * @return     Tmu_SourceType: The selected source for target module.
 *
 */
Tmu_SourceType Tmu_GetSourceOfModule(const Tmu_ModuleType Module)
{
    uint32 tmuSource;

    tmuSource = Tmu_RegBfPtr->TMU_CFG[Module].SEL;

    return (Tmu_SourceType)tmuSource;
}

/**
 * @brief      Enable/Disable target module in TMU modules.
 *
 * @param[in]  Module: Selects target module of the TMU modules
 * @param[in]  Cmd:  TMU Module Control:
 *                   - COMMON_ENABLE;
 *                   - COMMON_DISABLE.
 *
 * @return     none
 *
 */
void Tmu_ModuleCmd(const Tmu_ModuleType Module, const Common_ControlStateType Cmd)
{
    boolean      LocalUnlockResult = FALSE;
    const uint32 Tmp = (uint32)Tmu_RegBfPtr->TMU_CFG[Module].LOCK;

    if (Tmp != 0U)
    {
        /* unlock this register */
        Tmu_RegWPtr->TMU_CFG[Module] = TMU_KEY_UNLOCK_TMU;
        LocalUnlockResult = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    Tmu_RegBfPtr->TMU_CFG[Module].EN = (uint32)Cmd;

    if ((boolean)TRUE == LocalUnlockResult)
    {
        /* lock */
        Tmu_RegBfPtr->TMU_CFG[Module].LOCK = 0x01U;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Tmu_Public_FunctionDefinition */

/** @} end of group TMU */

/** @} end of group Z20K148MS_Peripheral_Driver */
