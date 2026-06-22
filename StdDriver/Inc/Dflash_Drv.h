/**************************************************************************************************/
/**
 * @file      : Dflash_Drv.h
 * @brief     : DFLASH module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef DFLASH_DRV_H
#define DFLASH_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup DFLASH
 *  @{
 */

/** @defgroup Dflash_Public_MacroDefinition
 *  @{
 */
#define DFLASH_IGNORE_ADDR_NUM    ((uint32)2U)
#define DFLASH_FDATA_32BIT_LENGTH ((uint32)4U)
#define DFLASH_FDATA_8BIT_LENGTH  ((uint32)16U)
/** @} end of group Dflash_Public_MacroDefinition */

/** @defgroup Dflash_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief DFLASH status type definition
 */
typedef enum
{
    DFLASH_STATUS_FAIL = 0U,            /*!< Command Fail: an error is detected
                                            during execution of a flash command
                                            or during flash initialization */
    DFLASH_STATUS_CMDABT = 2U,          /*!< Command Abort: Command is aborted
                                            during execution */
    DFLASH_STATUS_ACCERR = 5U,          /*!< Access Error */
    DFLASH_STATUS_PREABT = 6U,          /*!< Write Sequence Abort: a request to
                                            abort a command write sequence prior
                                            to command launch has been granted */
    DFLASH_STATUS_CCIF = 7U,            /*!< Command Complete: a flash command has
                                            completed */
    DFLASH_STATUS_CMDWRF = 11U,         /*!< Flash command registers written:
                                            It is set by writing FCMD/FADDR/FDATA
                                            registers or command launching. And it
                                            is cleared after command execution */
    DFLASH_STATUS_DFDIF = 16U,          /*!< Multi-bit ECC fault was detected during
                                            a valid flash read */
    DFLASH_STATUS_SFDIF = 17U,          /*!< Single-bit ECC fault was detected during
                                            a valid flash read */
    DFLASH_STATUS_DBG_ERSALL_DIS = 30U, /*!< Debug Erase All Request Disable:
                                            - COMMON_SET: debug erase all request
                                                         cannot erase flash
                                            - COMMON_RESET: debug erase all request
                                                          is allowed to erase flash */
    DFLASH_STATUS_FSEC = 31U            /*!< Flash secure:
                                           - COMMON_SET: flash is secure
                                           - COMMON_RESET: flash is not secure */
} Dflash_StatusType;

/**
 *  @brief DFLASH interrupt type definition
 */
typedef enum
{
    DFLASH_INT_CCIF = 0U, /*!< command complete */
    DFLASH_INT_DFDIF,     /*!< multi-bit ECC fault */
    DFLASH_INT_SFDIF,     /*!< single-bit ECC fault */
    DFLASH_INT_ALL        /*!< all interrupt */
} Dflash_IntType;

/**
 *  @brief DFLASH user actions when execute a command type definition
 */
typedef enum
{
    DFLASH_CMD_ACT_WAIT = 0U, /*!< wait until a command is completed */
    DFLASH_CMD_ACT_INT        /*!< enable interrupt and use interrupt to inform
                                     when the command is completed */
} Dflash_CmdActType;

/**
 *  @brief DFLASH abort command result type definition
 */
typedef enum
{
    DFLASH_ABORT_OK = 0U,  /*!< abort flash command succeeded */
    DFLASH_ABORT_FINISHED, /*!< abort failed, but flash command has been finished */
    DFLASH_ABORT_TIMEOUT   /*!< abort flash command timeout */
} Dflash_AbortResultType;

/**
 *   @brief Call back function pointer data type
 *   If using callback in the application, any code reachable from this function
 *   must not be placed in a Flash block targeted for a program/erase operation.
 *   Functions can be placed in RAM section.
 */
typedef void (*Dflash_CbType)(void);

/**
 * @brief Flash command Configuration Structure
 */
typedef struct
{
    Dflash_CmdActType Act;  /*!< define the actions when the command is executing
                             - DFLASH_CMD_ACT_WAIT: wait until a command is completed
                             - DFLASH_CMD_ACT_INT: enable interrupt and use interrupt to inform
                                   when the command is completed */
    Dflash_CbType CallBack; /*!< Call back function to service the time critical
                              events. Any code reachable from this function
                              must not be placed in a Flash block targeted for
                              a program/erase operation. if "act" parameter is
                              set to DFLASH_CMD_ACT_WAIT, this CallBack is called
                              when waiting for the completion of command. If
                              DFLASH_CMD_ACT_INT is selected, this parameter can
                              be ignored a interrupt call back function can be
                              installed through Dflash_InstallCallBackFunc() */
} Dflash_CmdConfigType;

/**
 * @brief Flash ECC state Structure
 */
typedef struct
{
    Common_FlagStatusType EccFlag; /*!< It reflects if an single/multi bit ECC error is
                               detected
                             - COMMON_RESET: no ECC error
                             - COMMON_SET: ECC error is detected */
    Common_FlagStatusType Overrun; /*!< It reflects if single/multi bit ECC error is
                               overrun
                             - COMMON_RESET: no overrun
                             - COMMON_SET: ECC error is overrun */
    uint32 Addr;                   /*!< If an ECC error is detected, it indicates the
                                          address where ECC error happens */

} Dflash_EccStateType;

/** @} end of group Dflash_Public_TypeDefinition */

/** @defgroup Dflash_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Dflash_Global_VariableDeclaration */

/** @defgroup Dflash_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Configure a range of DFlash to not generate bus error when
 *             multi-bit ECC error happens.
 *
 * @param[in]  StartAddr: The start address of flash to ignore bus error. It
 *                        should be 16-byte aligned, the lowest 4 bits of
 *                        StartAddr shall always be 0.
 * @param[in]  EndAddr: The end address of flash to ignore bus error. It
 *                        should be 16-byte aligned, the lowest 4 bits of
 *                        EndAddr shall always be 0.
 *
 * @return     None
 *
 */
void Dflash_IgnoreBusErrorConfig(const uint32 StartAddr[DFLASH_IGNORE_ADDR_NUM],
                                 const uint32 EndAddr[DFLASH_IGNORE_ADDR_NUM]);

/**
 * @brief      Verify all flash and IFR space are in the erased state
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyAll(const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash block is erased
 *
 * @param[in]  Addr: block start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyBlock(const uint32                      Addr,
                                           const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash sector is erased
 *
 * @param[in]  Addr: sector start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       if Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifySector(const uint32                      Addr,
                                            const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash page is erased
 *
 * @param[in]  Addr: page start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyPage(const uint32                      Addr,
                                          const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash phrase is erased
 *
 * @param[in]  Addr: phrase start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyPhrase(const uint32                      Addr,
                                            const Dflash_CmdConfigType *const Config);

/**
 * @brief      Generate MISR signature for flash pages
 *
 * @param[in]  StartAddr: page start address
 * @param[in]  EndAddr: Ending phrase address. It must be the last phrase in a page.
 * @param[in]  Seed: the pointer that points to the 4-word seed
 * @param[in]  Signature: the pointer that points the memory that the 128-bit
 *                        signature result that will be stored through this function.
 *                        it is only valid when Config->Act == DFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == DFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     DFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If DFLASH_CMD_ACT_INT is selected, the result
 *                     is not selected. user can get the result in the interrupt
 *                     call back function
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_PagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                  const uint32 Seed[DFLASH_FDATA_32BIT_LENGTH],
                                                  uint32       Signature[DFLASH_FDATA_32BIT_LENGTH],
                                                  const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash IFR sector is erased
 *
 * @param[in]  Addr: sector start address.
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyIfrSector(const uint32                      Addr,
                                               const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash IFR page is erased
 *
 * @param[in]  Addr: IFR page start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyIfrPage(const uint32                      Addr,
                                             const Dflash_CmdConfigType *const Config);

/**
 * @brief      Verify that a flash IFR phrase is erased
 *
 * @param[in]  Addr: IFR phrase start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *             Due to the lack of correction for ECC errors, this interface's result
 *             may be different from the verification after erase sector operation.
 *
 */
Common_ResultStatusType Dflash_VerifyIfrPhrase(const uint32                      Addr,
                                               const Dflash_CmdConfigType *const Config);

/**
 * @brief      Generate MISR signature for flash IFR pages
 *
 * @param[in]  StartAddr: page start address
 * @param[in]  EndAddr: Ending phrase address. It must be the last phrase in a page.
 * @param[in]  Seed: the pointer that points to the 4-word seed
 * @param[in]  Signature: the pointer that points the memory that the 128-bit
 *                        signature result that will be stored through this function.
 *                        it is only valid when Config->Act == DFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == DFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     DFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature. If DFLASH_CMD_ACT_INT is selected, the result
 *                     is not selected. user can get the result in the interrupt
 *                     call back function
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_IfrPagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                     const uint32 Seed[DFLASH_FDATA_32BIT_LENGTH],
                                                     uint32 Signature[DFLASH_FDATA_32BIT_LENGTH],
                                                     const Dflash_CmdConfigType *const Config);

/**
 * @brief      Program a flash phrase
 *
 * @param[in]  FlashAddr: phrase start address to be programmed
 * @param[in]  DataPtr: points to data to be programmed into flash
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_ProgramPhrase(const uint32 FlashAddr, const uint8 *const DataPtr,
                                             const Dflash_CmdConfigType *const Config);

/**
 * @brief      Program flash memory
 *
 * @param[in] FlashAddr: start address of flash memory. It is the start address of
 *                   a phrase. This address should be aligned to 4 words(16 bytes)
 * @param[in] Len: length in byte to be programmed.
 *                 This length should be aligned to 4 words(16 bytes).
 * @param[in] DataPtr: points to the source buffer from which data is taken
 *                     for program operation.
 * @param[in] CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_Program(const uint32 FlashAddr, const uint32 Len,
                                       const uint8 *const DataPtr, const Dflash_CbType CallBack);

/**
 * @brief      Erase all flash and IFR space
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_EraseAll(const Dflash_CmdConfigType *const Config);

/**
 * @brief      Erase a flash sector
 *
 * @param[in]  Addr: sector start address
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_EraseSector(const uint32                      Addr,
                                           const Dflash_CmdConfigType *const Config);

/**
 * @brief      Flash enters security mode. In this mode, debug Port is prevented
 *             to read any AHB-AP memory-map addresses
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_EnterSecurityMode(const Dflash_CmdConfigType *const Config);

/**
 * @brief      Disable debug erase all request to erase all flash memory
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing.
 *
 */
Common_ResultStatusType Dflash_SetDebugEraseAllDisable(const Dflash_CmdConfigType *const Config);

/**
 * @brief      Query if the key entered is correct. If it is correct, exit
 *             secure mode
 *
 * @param[in]  Key: it points to the 128-bit key to be entered.
 *
 * @return     None
 *
 */
void Dflash_QueryKey(const uint8 Key[DFLASH_FDATA_8BIT_LENGTH]);

/**
 * @brief      Enable otp protection for KMU reserved sectors
 *
 * @param[in]  Config: Config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Operation successfully executed.
 * @retval     COMMON_ERR: Some error, program operation failed.
 * @retval     COMMON_BUSY: Other flash command execution is ongoing.
 *
 * @note       if Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing
 *             in.
 *
 */
Common_ResultStatusType Dflash_EnableKmuOtpProtection(const Dflash_CmdConfigType *const Config);

/**
 * @brief      Set wait state. If the system clock frequency is higher than
 *             flash clock, some wait-states are required to be added to wait
 *             for flash data ready.
 *
 * @param[in]  Cycle: number of additional wait-state is added.
 *
 * @return     None
 *
 * @note       The range of Cycle is 0-15.
 *
 */
void Dflash_SetWaitState(const uint8 Cycle);

/**
 * @brief      Get DFLASH single-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Dflash_GetSingleBitEccState(Dflash_EccStateType *const State);

/**
 * @brief      Get DFLASH multi-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Dflash_GetMultiBitEccState(Dflash_EccStateType *const State);

/**
 * @brief      Clear DFLASH single-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_ClearSingleBitEccState(void);

/**
 * @brief      Clear DFLASH multi-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_ClearMultiBitEccState(void);

/**
 * @brief      Inject ECC error into DFLASH
 *
 * @param[in]  Addr: the address at which Ecc will be injected. It should be
 *                   16-byte aligned.
 * @param[in]  EccBits: It indicates which bits in 9-bit Ecc part will be
 *                      injected error. Only bit 0-9 in EccBits is
 *                      valid. If one bit is 0, no error is injected into this
 *                      bit; if one bit is 1, this bit will be inverted on
 *                      reading.
 * @param[in]  DataBits: It indicates which bits in 128-bit data part will be
 *                       injected error. If one bit is 0, no error is injected
 *                       into this bit; if one bit is 1, this bit will be
 *                       inverted on reading. It points to an array with
 *                       4 elements, each element is 32-bit.
 *                       DataBits[0] : data bit 0 - data bit31
 *                       DataBits[1] : data bit 32 - data bit63
 *                       DataBits[2] : data bit 64 - data bit95
 *                       DataBits[3] : data bit 96 - data bit127
 *
 * @return     None
 *
 */
void Dflash_InjectEcc(const uint32 Addr, const uint32 EccBits,
                      const uint32 DataBits[DFLASH_FDATA_32BIT_LENGTH]);

/**
 * @brief      Disable ECC error injection into DFLASH
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Dflash_DisableEccInjection(void);

/**
 * @brief      Get DFLASH controller status
 *
 * @param[in]  Stat: the status to be get
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: The status is not set.
 * @retval     COMMON_SET: The status is set.
 *
 */
Common_FlagStatusType Dflash_GetStatus(const Dflash_StatusType Stat);

/**
 * @brief      Request to abort a command write sequence
 *
 * @param[in]  None
 *
 * @return     Flash_AbortResultType
 * @retval     DFLASH_ABORT_OK: Abort flash command succeeded.
 * @retval     DFLASH_ABORT_FINISHED: Abort failed, but flash command has been finished.
 * @retval     DFLASH_ABORT_TIMEOUT: Abort flash command timeout.
 *
 */
Dflash_AbortResultType Dflash_AbortCommand(void);

/**
 * @brief      Mask/Unmask interrupt
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  IntMask: interrupt mask control
 *
 * @return     None
 *
 */
void Dflash_SetIntMask(const Dflash_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Clear interrupt
 *
 * @param[in]  IntType: select interrupt type
 *
 * @return     None
 *
 * @note       This function will disable command complete interrupt
 *             if user wants to clear the CCIF interrupt flag.
 *             Since clearing the CCIF flag will execute a new flash command,
 *             instead of just clearing the register CCIF flag, this interrupt
 *             will be disabled to prevent Irq handler from being triggered again.
 *             User must take care of this and re-enable interrupt when executing
 *             the next command if interrupt needed.
 *
 */
void Dflash_ClearIntFlag(const Dflash_IntType IntType);

/**
 * @brief      Install DFLASH callback function
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     None
 *
 * @note       The parameter IntType should not be passed with DFLASH_INT_ALL.
 *
 */
void Dflash_InstallCallBackFunc(const Dflash_IntType IntType, Isr_CbFuncType *const CbFun);

/**
 * @brief      DFlash initialize
 *
 * @param[in]  None
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Initialization succeeded.
 * @retval     COMMON_ERR: Initialization failed.
 *
 */
Common_ResultStatusType Dflash_Init(void);

/** @} end of group Dflash_Public_FunctionDeclaration */

/** @} end of group DFLASH */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* DFLASH_DRV_H */
