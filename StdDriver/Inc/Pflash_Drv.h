/**************************************************************************************************/
/**
 * @file      : Pflash_Drv.h
 * @brief     : PFLASH module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#ifndef PFLASH_DRV_H
#define PFLASH_DRV_H

#include "Common_Drv.h"
#include "Dflash_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup PFLASH
 *  @{
 */

/** @defgroup Pflash_Public_MacroDefinition
 *  @{
 */
#define PFLASH_IGNORE_ADDR_NUM    ((uint32)2U)
#define PFLASH_FDATA_32BIT_LENGTH ((uint32)4U)
#define PFLASH_16_BYTE_SIZE       ((uint32)16U)
/** @} end of group Pflash_Public_MacroDefinition */

/** @defgroup Pflash_Public_TypeDefinition
 *  @{
 */

/**
 *  @brief PFLASH status type definition
 */
typedef enum
{
    PFLASH_STATUS_FAIL = 0U,    /*!< Command Fail: an error is detected
                                   during execution of a flash command
                                   or during flash initialization */
    PFLASH_STATUS_CMDABT = 2U,  /*!< Command Abort: Command is aborted
                                   during execution */
    PFLASH_STATUS_ACCERR = 5U,  /*!< Access Error */
    PFLASH_STATUS_PREABT = 6U,  /*!< Write Sequence Abort: a request to
                                   abort a command write sequence prior
                                   to command launch has been granted */
    PFLASH_STATUS_CCIF = 7U,    /*!< Command Complete: a flash command has
                                   completed */
    PFLASH_STATUS_CMDWRF = 11U, /*!< Flash command registers written:
                                  It is set by writing FCMD/FADDR/FDATA
                                  registers or command launching. And it
                                  is cleared after command execution */
    PFLASH_STATUS_DFDIF = 16U,  /*!< Multi-bit ECC fault was detected during
                                   a valid flash read */
    PFLASH_STATUS_SFDIF = 17U   /*!< Single-bit ECC fault was detected during
                                   a valid flash read */
} Pflash_StatusType;

/**
 *  @brief PFLASH interrupt type definition
 */
typedef enum
{
    PFLASH_INT_CCIF = 0U, /*!< command complete */
    PFLASH_INT_DFDIF,     /*!< multi-bit ECC fault */
    PFLASH_INT_SFDIF,     /*!< single-bit ECC fault */
    PFLASH_INT_ALL        /*!< all interrupt */
} Pflash_IntType;

/**
 *  @brief PFLASH user actions when execute a command type definition
 */
typedef enum
{
    PFLASH_CMD_ACT_WAIT = 0U, /*!< wait until a command is completed */
    PFLASH_CMD_ACT_INT        /*!< enable interrupt and use interrupt to inform
                                      when the command is completed */
} Pflash_CmdActType;

/**
 *  @brief PFLASH abort command result type definition
 */
typedef enum
{
    PFLASH_ABORT_OK = 0U,  /*!< abort flash command succeeded */
    PFLASH_ABORT_FINISHED, /*!< abort failed, but flash command has been finished */
    PFLASH_ABORT_TIMEOUT   /*!< abort flash command timeout */
} Pflash_AbortResultType;

/**
 *  @brief PFLASH type definition
 */
typedef enum
{
    PFLASH_0 = 0U, /*!< p-flash0 */
    PFLASH_1       /*!< p-flash1 */
} Pflash_FlashType;

/**
 *  @brief PFLASH AB switch error type definition
 */
typedef enum
{
    PFLASH_ABS_OK = 0U, /*!< AB switch logic is ok */
    PFLASH_ABS_ERR      /*!< AB switch logic has error */
} Pflash_AbsErrType;

/**
 *   @brief Call back function pointer data type
 *   If using callback in the application, any code reachable from this function
 *   must not be placed in a Flash block targeted for a program/erase operation.
 *   Functions can be placed in RAM section.
 */
typedef void (*Pflash_CbType)(void);

/**
 * @brief Flash command Configuration Structure
 */
typedef struct
{
    Pflash_CmdActType Act;  /*!< define the actions when the command is executing
                             - PFLASH_CMD_ACT_WAIT: wait until a command is completed
                             - PFLASH_CMD_ACT_INT: enable interrupt and use interrupt to inform
                                   when the command is completed */
    Pflash_CbType CallBack; /*!< Call back function to service the time critical
                              events. Any code reachable from this function
                              must not be placed in a Flash block targeted for
                              a program/erase operation. if "act" parameter is
                              set to PFLASH_CMD_ACT_WAIT, this CallBack is called
                              when waiting for the completion of command. If
                              PFLASH_CMD_ACT_INT is selected, this parameter can
                              be ignored a interrupt call back function can be
                              installed through Pflash_InstallCallBackFunc() */
} Pflash_CmdConfigType;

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

} Pflash_EccStateType;

/** @} end of group Pflash_Public_TypeDefinition */

/** @defgroup Pflash_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Pflash_Global_VariableDeclaration */

/** @defgroup Pflash_Public_FunctionDeclaration
 *  @{
 */

/**
 * @brief      Configure a range of PFlash to not generate bus error when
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
void Pflash_IgnoreBusErrorConfig(const uint32 StartAddr[PFLASH_IGNORE_ADDR_NUM],
                                 const uint32 EndAddr[PFLASH_IGNORE_ADDR_NUM]);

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
Common_ResultStatusType Pflash_VerifyAll(const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifyBlock(const uint32                      Addr,
                                           const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifySector(const uint32                      Addr,
                                            const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifyPage(const uint32                      Addr,
                                          const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifyPhrase(const uint32                      Addr,
                                            const Pflash_CmdConfigType *const Config);

/**
 * @brief      Generate MISR signature for flash pages
 *
 * @param[in]  StartAddr: page start address
 * @param[in]  EndAddr: Ending phrase address. It must be the last phrase in a page.
 * @param[in]  Seed: the pointer that points to the 4-word seed
 * @param[in]  Signature: the pointer that points the memory that the 128-bit
 *                        signature result that will be stored through this function.
 *                        it is only valid when Config->Act == PFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == PFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     PFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If PFLASH_CMD_ACT_INT is selected, the result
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
Common_ResultStatusType Pflash_PagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                  const uint32 Seed[PFLASH_FDATA_32BIT_LENGTH],
                                                  uint32       Signature[PFLASH_FDATA_32BIT_LENGTH],
                                                  const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifyIfrSector(const uint32                      Addr,
                                               const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifyIfrPage(const uint32                      Addr,
                                             const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_VerifyIfrPhrase(const uint32                      Addr,
                                               const Pflash_CmdConfigType *const Config);

/**
 * @brief      Generate MISR signature for flash IFR pages
 *
 * @param[in]  StartAddr: page start address
 * @param[in]  EndAddr: Ending phrase address. It must be the last phrase in a page.
 * @param[in]  Seed: the pointer that points to the 4-word seed
 * @param[in]  Signature: the pointer that points the memory that the 128-bit
 *                        signature result that will be stored through this function.
 *                        it is only valid when Config->Act == PFLASH_CMD_ACT_WAIT.
 *                       If Config->Act == PFLASH_CMD_ACT_WAIT, the result is not stored
 * @param[in]  Config: Config the action when the command is executing. If
 *                     PFLASH_CMD_ACT_WAIT is selected, the result is stored in
 *                     Signature[4]. If PFLASH_CMD_ACT_INT is selected, the result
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
Common_ResultStatusType Pflash_IfrPagesMisrSignature(const uint32 StartAddr, const uint32 EndAddr,
                                                     const uint32 Seed[PFLASH_FDATA_32BIT_LENGTH],
                                                     uint32 Signature[PFLASH_FDATA_32BIT_LENGTH],
                                                     const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_ProgramPhrase(const uint32 FlashAddr, const uint8 *const DataPtr,
                                             const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_Program(const uint32 FlashAddr, const uint32 Len,
                                       const uint8 *const DataPtr, const Pflash_CbType CallBack);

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
Common_ResultStatusType Pflash_EraseAll(const Pflash_CmdConfigType *const Config);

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
Common_ResultStatusType Pflash_EraseSector(const uint32                      Addr,
                                           const Pflash_CmdConfigType *const Config);

/**
 * @brief      Config protection for flash write
 *
 * @param[in]  ProtCtrl: points to data to be programmed into flash
 * @param[in]  CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error, timeout or the address to be
 *                        programmed is not erased before.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       FLASH_PROTECT0_ADDR is at IFR0_MEM[512], SOC address 0x02202000,
 *             FLASH_PROTECT1_ADDR is at IFR0_MEM[513], SOC address 0x02202010.
 *             Before calling this function, user shall ensure that the above
 *             address, a total of 32 bytes, has been cleared already. Otherwise,
 *             this function will return with COMMON_ERR.
 *             Total 256bits above is for 2M pflash array protection control.
 *             One bit map to one sector in main array of pflash If user wants
 *             to protect the sector, just program the related bit from 1 to 0.
 *             After program, a read operation of both addresses is needed to
 *             make the protection valid.
 *             If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 */
Common_ResultStatusType Pflash_ConfigWriteProtection(const uint8 *const  ProtCtrl,
                                                     const Dflash_CbType CallBack);

/**
 * @brief      Config write protection key value
 *
 * @param[in]  Key: pointer to 16-bytes correct key value
 * @param[in]  CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             This function shall erase the sector where the FLASH_PROTECT_KEY_ADDR,
 *             SOC address 0x02202020 is located.
 *
 */
Common_ResultStatusType Pflash_ConfigWriteProtectionKeyValue(const uint8 Key[PFLASH_16_BYTE_SIZE],
                                                             const Dflash_CbType CallBack);

/**
 * @brief      Unlock write protection
 *
 * @param[in]  Key: pointer to the 128 bits key value
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 */
Common_ResultStatusType Pflash_UnlockWriteProtection(const uint32 Key[PFLASH_FDATA_32BIT_LENGTH]);

/**
 * @brief      Config otp protection
 *
 * @param[in]  OtpCtrl: points to 256-bit data to be programmed into flash
 * @param[in]  CallBack: the CallBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             FLASH_OTP0_CTRL_ADDR is at IFR0_MEM[1025], SOC address 0x02204010
 *             Total 128bits is to protect lower 1M flash space from
 *             0x00000000~0x000FFFFF, one bit map to one sector in main array
 *             of pflash.
 *             FLASH_OTP1_CTRL_ADDR is at IFR0_MEM[1026], SOC address 0x02204020
 *             Total 128bits is to protect higher 1M flash space from
 *             0x00100000~0x001FFFFF, one bit map to one sector in main array
 *             of pflash.
 *             If user wants to make the sector OTP(one time program), just
 *             program the related bit from 1 to 0.
 *             This function shall erase the sector where the FLASH_OTP0_CTRL_ADDR,
 *             SOC address 0x02202020 is located.
 *
 */
Common_ResultStatusType Pflash_ConfigOtpProtection(const uint8 *const  OtpCtrl,
                                                   const Dflash_CbType CallBack);

/**
 * @brief      Enable otp protection
 *
 * @param[in]  Config: config the action when the command is executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error, timeout or the address to be
 *                        programmed is not erased before.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       FLASH_OTP_CODE_ADDR is at IFR0_MEM[1024], SOC address 0x02204000
 *             Before calling this function, user shall ensure that the above
 *             address, a total of 16 bytes, has been cleared already. Otherwise,
 *             this function will return with COMMON_ERR.
 *             When program with 0xC0DEC0DE, the OTP control bit will be valid.
 *             After 0xC0DEC0DE is programmed, the IFR0 sector2(stores pflash
 *             OTP control bits)is written protect, program or erase this sector
 *             will lead to an access error.
 *             if Config->CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *
 */
Common_ResultStatusType Pflash_EnableOtpProtection(const Dflash_CmdConfigType *const Config);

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
void Pflash_SetWaitState(const uint8 Cycle);

/**
 * @brief      Get PFLASH single-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Pflash_GetSingleBitEccState(Pflash_EccStateType *const State);

/**
 * @brief      Get PFLASH multi-bit ECC error state
 *
 * @param[out] State: it points to a struct where the Ecc state will be stored
 *
 * @return     None
 *
 */
void Pflash_GetMultiBitEccState(Pflash_EccStateType *const State);

/**
 * @brief      Clear PFLASH single-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_ClearSingleBitEccState(void);

/**
 * @brief      Clear PFLASH multi-bit ECC error state
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_ClearMultiBitEccState(void);

/**
 * @brief      Inject ECC error into PFLASH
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
void Pflash_InjectEcc(const uint32 Addr, const uint32 EccBits,
                      const uint32 DataBits[PFLASH_FDATA_32BIT_LENGTH]);

/**
 * @brief      Disable ECC error injection into PFLASH
 *
 * @param[in]  None
 *
 * @return     None
 *
 */
void Pflash_DisableEccInjection(void);

/**
 * @brief      Get PFLASH controller status
 *
 * @param[in]  Stat: the status to be get
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: The status is not set.
 * @retval     COMMON_SET: The status is set.
 *
 */
Common_FlagStatusType Pflash_GetStatus(const Pflash_StatusType Stat);

/**
 * @brief      Request to abort a command write sequence
 *
 * @param[in]  None
 *
 * @return     Flash_AbortResultType
 * @retval     PFLASH_ABORT_OK: Abort flash command succeeded.
 * @retval     PFLASH_ABORT_FINISHED: Abort failed, but flash command has been finished.
 * @retval     PFLASH_ABORT_TIMEOUT: Abort flash command timeout.
 *
 */
Pflash_AbortResultType Pflash_AbortCommand(void);

/**
 * @brief      Write version value to 0x02000000~0x02007FFF
 *
 * @param[in]  OtpCtrl: points to data to be programmed into flash
 * @param[in]  CallBack: the callBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             The hardware will read out all the version data in pflash0 and
 *             pflash1(three AB switch address),and do tree vote check to get
 *             the final ABS version information. After that, the result of the
 *             version compare between pflash0 and pflash1 will decide which
 *             flash maps to the active bank: 0x0000_0000~0x000F_FFFF.
 *
 */
Common_ResultStatusType Pflash_WriteLowerVersionValue(const uint8 *const  OtpCtrl,
                                                      const Pflash_CbType CallBack);

/**
 * @brief      Write version value to 0x02008000~0x0200FFFF
 *
 * @param[in]  OtpCtrl: points to data to be programmed into flash
 * @param[in]  CallBack: the callBack function when waiting for command executing
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed.
 * @retval     COMMON_ERR: Command execution error or timeout.
 * @retval     COMMON_BUSY: Flash is executing last command. It can not execute this
 *                       new command now.
 *
 * @note       If CallBack is not NULL_PTR, it has to point to a function
 *             that is not in the flash memory that flash commands is executing in.
 *             The hardware will read out all the version data in pflash0 and
 *             pflash1(three AB switch address),and do tree vote check to get
 *             the final ABS version information. After that, the result of the
 *             version compare between pflash0 and pflash1 will decide which
 *             flash maps to the active bank: 0x0000_0000~0x000F_FFFF.
 */
Common_ResultStatusType Pflash_WriteUpperVersionValue(const uint8 *const  OtpCtrl,
                                                      const Pflash_CbType CallBack);

/**
 * @brief      Get active bank indicator status
 *
 * @param[in]  None
 *
 * @return     Pflash_FlashType
 * @retval     PFLASH_0: pflash0 map to 0x0000_0000-0x000F_FFFF
 *                        pflash1 map to 0x0010_0000-0x001F_FFFF
 * @retval     PFLASH_1: pflash1 map to 0x0000_0000-0x000F_FFFF
 *                        pflash0 map to 0x0010_0000-0x001F_FFFF
 *
 * @note       This function will get the status of which bank is active bank
 *             when AB switch is used.
 *
 */
Pflash_FlashType Pflash_GetActBankStatus(void);

/**
 * @brief      Get AB switch compare error status
 *
 * @param[in]  None
 *
 * @return     Pflash_AbsErrType:P-flash AB switch compare error type
 * @retval     PFLASH_ABS_OK: AB switch logic is ok
 * @retval     PFLASH_ABS_ERR: AB switch logic has error
 *
 * @note       This function will get the AB switch compare error when AB
 *             switch enable.
 *
 */
Pflash_AbsErrType Pflash_GetAbsErrStatus(void);

/**
 * @brief      Mask/Unmask interrupt
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  IntMask: interrupt mask control
 *
 * @return     None
 *
 */
void Pflash_SetIntMask(const Pflash_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Clear interrupt flag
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
void Pflash_ClearIntFlag(const Pflash_IntType IntType);

/**
 * @brief      Install PFLASH callback function
 *
 * @param[in]  IntType: select interrupt type
 * @param[in]  CbFun: indicate callback function
 *
 * @return     None
 *
 * @note       The parameter IntType should not be passed with PFLASH_INT_ALL.
 *
 */
void Pflash_InstallCallBackFunc(const Pflash_IntType IntType, Isr_CbFuncType *const CbFun);

/**
 * @brief      PFlash initialize
 *
 * @param[in]  None
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Initialization succeeded.
 * @retval     COMMON_ERR: Initialization failed.
 *
 */
Common_ResultStatusType Pflash_Init(void);

/** @} end of group Pflash_Public_FunctionDeclaration */

/** @} end of group PFLASH */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* PFLASH_DRV_H */
