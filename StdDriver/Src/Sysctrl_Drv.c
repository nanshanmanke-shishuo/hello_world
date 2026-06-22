/**************************************************************************************************/
/**
 * @file      : Sysctrl_Drv.c
 * @brief     : Sysctrl module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#include "Sysctrl_Drv.h"

/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SYSCTRL
 *  @{
 */

/** @defgroup Sysctrl_Private_MacroDefinition
 *  @{
 */
#define SYSCTRL_PARCC_UNLOCK_VALUE                (0x5B000000U)
#define SYSCTRL_PERIPHERAL_CLOCK_MODE_OFF_ON_STOP (0x2U)
/** @} end of group Sysctrl_Private_MacroDefinition*/

/** @defgroup Sysctrl_Private_TypeDefinition
 *  @{
 */
typedef volatile union {
    struct
    {
        uint32 PCKMD : HF_BITS_2;      /* [1:0]          r/w        */
        uint32 RSVD_3_2 : HF_BITS_2;   /* [3:2]          r          */
        uint32 CLKMUX : HF_BITS_3;     /* [6:4]          r/w        */
        uint32 RSVD_7 : HF_BITS_1;     /* [7]            r          */
        uint32 CLKDIV : HF_BITS_4;     /* [11:8]         r/w        */
        uint32 RSVD_15_12 : HF_BITS_4; /* [15:12]        r          */
        uint32 PWLK : HF_BITS_1;       /* [16]           r/w        */
        uint32 RSVD_19_17 : HF_BITS_3; /* [19:17]        r          */
        uint32 PSUPVACEN : HF_BITS_1;  /* [20]           r/w        */
        uint32 PRSTB : HF_BITS_1;      /* [21]           r/w        */
        uint32 RSVD_23_22 : HF_BITS_2; /* [23:22]        r          */
        uint32 PPR : HF_BITS_1;        /* [24]           r/w        */
        uint32 PCLKMUXPR : HF_BITS_1;  /* [25]           r/w        */
        uint32 PCLKDIVPR : HF_BITS_1;  /* [26]           r/w        */
        uint32 PSUPVACPR : HF_BITS_1;  /* [27]           r/w        */
        uint32 RSVD_30_28 : HF_BITS_3; /* [30:28]        r          */
        uint32 LOCK : HF_BITS_1;       /* [31]           r/w        */
    } BF;
    uint32 WORDVAL;
} Sysctrl_ModuleRegType;

/** @} end of group Sysctrl_Private_TypeDefinition */

/** @defgroup Sysctrl_Global_VariableDefinition
 *  @{
 */

/** @} end of group Sysctrl_Global_VariableDefinition */

/** @defgroup Sysctrl_Private_VariableDefinition
 *  @{
 */

/** @} end of group Sysctrl_Private_VariableDefinition */

/** @defgroup Sysctrl_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean Sysctrl_UnlockRegAccess(const Sysctrl_ModuleType Module);
LOCAL_INLINE void    Sysctrl_LockRegAccess(const Sysctrl_ModuleType Module,
                                           const boolean            SavedLockResult);
/** @} end of group Sysctrl_Private_FunctionDeclaration */

/** @defgroup Sysctrl_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief      Unlock PARCC module register lock.
 *
 * @param[in]  Module: PARCC module ID.
 *
 * @return boolean: PARCC module register lock status.
 *
 */
LOCAL_INLINE boolean Sysctrl_UnlockRegAccess(const Sysctrl_ModuleType Module)
{
    boolean                      Ret = FALSE;
    const uint32                 Mod = (uint32)Module;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    if ((uint32)ModuleRegPtr->BF.LOCK != 0U)
    {
        /* unlock this register */
        ModuleRegPtr->WORDVAL = SYSCTRL_PARCC_UNLOCK_VALUE;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }

    return Ret;
}

/**
 * @brief      Lock PARCC module register.
 *
 * @param[in]  Module: PARCC module ID.
 * @param[in]  SavedLockResult: The saved PARCC module register lock status
 *
 * @return none
 *
 */
LOCAL_INLINE void Sysctrl_LockRegAccess(const Sysctrl_ModuleType Module,
                                        const boolean            SavedLockResult)
{
    const uint32                 Mod = (uint32)Module;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    if ((uint32)SavedLockResult == TRUE)
    {
        /*lock register*/
        ModuleRegPtr->BF.LOCK = 0x1U;
    }
    else
    {
        /* Do nothing */
    }
}
/** @} end of group Sysctrl_Private_FunctionDefinition */

/** @defgroup Sysctrl_Public_FunctionDefinition
 *  @{
 */

/**
 * @brief      Reset module
 *
 * @param[in]  Module: Select which module to reset.
 *                     The valid value is defined in enum.SYSCTRL_Module_t.
 *                     If type SYSCTRL_WDOG,SYSCTRL_DFLASH,SYSCTRL_PFLASH,SYSCTRL_SMPU,
 *                     SYSCTRL_DMA are used as input parameters for the function,
 *                     the function will take no effect.
 *
 * @return     none
 *
 */
void Sysctrl_ResetModule(const Sysctrl_ModuleType Module)
{
    const uint32                 Mod = (uint32)Module;
    boolean                      UnlockResult;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    UnlockResult = Sysctrl_UnlockRegAccess(Module);
    ModuleRegPtr->BF.PRSTB = 0U;
    ModuleRegPtr->BF.PRSTB = 0x1U;
    Sysctrl_LockRegAccess(Module, UnlockResult);
}

/**
 * @brief      Enable module. The module is enabled in normal/wait/stop modes.
 *
 * @param[in]  Module: Select which module to enable..
 *
 * @return     none
 *
 */
void Sysctrl_EnableModule(const Sysctrl_ModuleType Module)
{
    const uint32                 Mod = (uint32)Module;
    boolean                      UnlockResult;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    UnlockResult = Sysctrl_UnlockRegAccess(Module);
    ModuleRegPtr->BF.PCKMD = 0x1U;
    ModuleRegPtr->BF.PRSTB = 0x1U;
    Sysctrl_LockRegAccess(Module, UnlockResult);
}

/**
 * @brief      Enable module but the module is off in stop mode.
 *
 * @param[in]  Module: Select which module to enable.
 *                     The valid value is defined in enum.SYSCTRL_Module_t.
 *                     If type SYSCTRL_WDOG is used as input parameters for the function,
 *                     the function will take no effect.
 *
 * @return     none
 *
 */
void Sysctrl_EnableModuleWithOffInStopMode(const Sysctrl_ModuleType Module)
{
    const uint32                 Mod = (uint32)Module;
    boolean                      UnlockResult;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    UnlockResult = Sysctrl_UnlockRegAccess(Module);
    ModuleRegPtr->BF.PCKMD = SYSCTRL_PERIPHERAL_CLOCK_MODE_OFF_ON_STOP;
    ModuleRegPtr->BF.PRSTB = 0x1U;
    Sysctrl_LockRegAccess(Module, UnlockResult);
}

/**
 * @brief      Disable module
 *
 * @param[in]  Module: Select which module to disable.
 *
 * @return     none
 *
 */
void Sysctrl_DisableModule(const Sysctrl_ModuleType Module)
{
    const uint32                 Mod = (uint32)Module;
    boolean                      UnlockResult;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    UnlockResult = Sysctrl_UnlockRegAccess(Module);
    ModuleRegPtr->BF.PCKMD = 0U;
    ModuleRegPtr->BF.PRSTB = 0U;
    Sysctrl_LockRegAccess(Module, UnlockResult);
}

/**
 * @brief      Config the module write access limits
 *
 * @param[in]  Module: Select which module to enable.
 *                     The valid value is defined in enum.SYSCTRL_Module_t.
 *                     If type PARCC_DFLASH, PARCC_PFLASH, PARCC_PFLASH is used as input parameters
 *                     for the function, the function will take no effect.
 * @param[in]  WriteLock: write lock
 *                        - COMMON_ENABLE: Peripheral register write is denied
 *                        - COMMON_DISABLE:  Peripheral register write is allowed
 * @param[in]  SupervisorEn: supervisor enable
 *                        - COMMON_ENABLE: Peripheral register write is allowed in
 *                                  supervisor mode,but denied in user mode
 *                        - COMMON_DISABLE:  Peripheral register write is allowed in
 *                                   both supervisor and user mode
 *
 * @return     none
 *
 */
void Sysctrl_ModuleWriteControl(const Sysctrl_ModuleType      Module,
                                const Common_ControlStateType WriteLock,
                                const Common_ControlStateType SupervisorEn)
{
    const uint32                 Mod = (uint32)Module;
    boolean                      UnlockResult;
    Sysctrl_ModuleRegType *const ModuleRegPtr =
        (Sysctrl_ModuleRegType *)(PARCC_BASE_ADDR + (uint32)Mod);

    UnlockResult = Sysctrl_UnlockRegAccess(Module);
    ModuleRegPtr->BF.PWLK = (uint32)WriteLock;
    ModuleRegPtr->BF.PSUPVACEN = (uint32)SupervisorEn;
    Sysctrl_LockRegAccess(Module, UnlockResult);
}

/** @} end of group Sysctrl_Public_FunctionDefinition */

/** @} end of group SYSCTRL */

/** @} end of group Z20K148MS_Peripheral_Driver */
