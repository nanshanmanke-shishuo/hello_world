/**************************************************************************************************/
/**
 * @file      : Xspi_Drv.h
 * @brief     : XSPI module driver header file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef XSPI_DRV_H
#define XSPI_DRV_H

#include "Common_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup XSPI
 *  @{
 */

/** @defgroup Xspi_Public_MacroDefinition
 *  @{
 */
#define XSPI_MAX_OPCODE_LENGTH ((uint32)2U)
#define XSPI_MAX_RDATA_LENGTH  ((uint32)2U)
/** @} end of group Xspi_Public_MacroDefinition */

/** @defgroup Xspi_Public_TypeDefinition
 *  @{
 */
/**
 *  @brief Standard SPI clock polarity type definition
 */
typedef enum
{
    XSPI_INACTIVE_LOW = 0U, /*!< Inactive state of line is low */
    XSPI_INACTIVE_HIGH      /*!< Inactive state of line is high */
} Xspi_PolarityType;

/**
 *  @brief XSPI serial clock phase type definition
 */
typedef enum
{
    XSPI_CLK_PHASE_FIRST = 0U, /*!< Captures data at the even clock serial edge */
    XSPI_CLK_PHASE_SECOND      /*!< Captures data at the odd clock serial edge */
} Xspi_ClkPhaseType;

/**
 *  @brief XSPI RWDS polarity for data mask type definition
 */
typedef enum
{
    XSPI_DATA_MASK_RWDS_LOW = 0U, /*!< RWDS mask data when RWDS pin acts low */
    XSPI_DATA_MASK_RWDS_HIGH      /*!< RWDS mask data when RWDS pin acts high */
} Xspi_RwdsPolarityType;

/**
 *  @brief XSPI Octal or HyperBus flash control mode support type definition
 */
typedef enum
{
    XSPI_OCTAL_CONTROL_MODE = 0U, /*!< Support Octal flash control mode */
    XSPI_HYPERBUS_CONTROL_MODE,   /*!< Support HyperBus flash control mode */
    XSPI_QUAD_CONTROL_MODE        /*!< Support Single/Dual/Quad flash control mode */
} Xspi_FlashControlModeType;

/**
 *  @brief XSPI chip select mode type definition
 */
typedef enum
{
    XSPI_ONE_CHIP_SEL = 0U, /*!< Only one chip select active at a time */
    XSPI_MULTI_CHIP_SEL     /*!< Device chip directly equal DEV_SS_SEL[3:0] */
} Xspi_ChipModeType;

/**
 *  @brief XSPI chip select type definition
 */
typedef enum
{
    XSPI_CHIP0_SEL = 14U, /*!< Chip0 is selected */
    XSPI_CHIP1_SEL = 13U, /*!< Chip1 is selected */
    XSPI_CHIP2_SEL = 11U, /*!< Chip2 is selected */
    XSPI_CHIP3_SEL = 7U   /*!< Chip3 is selected */
} Xspi_ChipSelectType;

/**
 *  @brief XSPI work mode definition
 *
 *  @note  When XSPI work in communication mode, any AHB bus access operation
 *         are direct work internal TX/RX-FIFO
 */
typedef enum
{
    XSPI_FLASH_CONTROL_MODE = 0U, /*!< XSPI work in flash controller mode */
    XSPI_COMMU_MODE               /*!< XSPI work in communication mode */
} Xspi_ModeType;

/**
 *  @brief XSPI FIFOs type definition
 */
typedef enum
{
    XSPI_TXFIFO = 0U, /*!< TX-FIFO */
    XSPI_RXFIFO       /*!< RX-FIFO */
} Xspi_FifoType;

/**
 *  @brief XSPI interrupt definition
 */
typedef enum
{
    XSPI_INT_TXFIFO_WR_FULL      = 0U,  /*!< TX-FIFO is full */
    XSPI_INT_TXFIFO_WR_NOT_FULL  = 1U,  /*!< TX-FIFO is not full, less than threshold */
    XSPI_INT_TXFIFO_WR_OVERFLOW  = 2U,  /*!< TX-FIFO is full but a data write to TX-FIFO is made */
    XSPI_INT_TXFIFO_RD_UNDERFLOW = 3U,  /*!< TX-FIFO is empty but a data transfer is made */
    XSPI_INT_RXFIFO_WR_FULL      = 4U,  /*!< RX-FIFO is full */
    XSPI_INT_RXFIFO_RD_NOT_EMPTY = 5U,  /*!< RX-FIFO hold value is not empty, more than threshold */
    XSPI_INT_RXFIFO_WR_OVERFLOW  = 6U,  /*!< RX-FIFO is full but a data push to RX-FIFO is made */
    XSPI_INT_RXFIFO_RD_UNDERFLOW = 7U,  /*!< RX-FIFO is empty but a data read from RX-FIFO is made */
    XSPI_INT_AHB_ACCESS_ERR      = 12U, /*!< Illegal AHB access happened */
    XSPI_INT_WP_AREA_HIT         = 13U, /*!< A write operation to flash protected area */
    XSPI_INT_STATUS_READ_CYC_EXPIRED =
        14U,                            /*!< Maximum number of programmed polls cycles is expired */
    XSPI_INT_CONFIG_ERR          = 15U, /*!< Register configuration error flag */
    XSPI_INT_ALL                 = 16U  /*!< All interrupts */
} Xspi_IntType;

/**
 *  @brief XSPI flash transfer type definition
 */
typedef enum
{
    XSPI_SINGLE_LINE = 0U, /*!< Sent to flash through mo0, single line */
    XSPI_DUAL_LINE,        /*!< Sent to flash through mo0~mo1, dual line */
    XSPI_QUAD_LINE,        /*!< Sent to flash through mo0~mo3, quad line */
    XSPI_OCTAL_LINE        /*!< Sent to flash through mo0~mo7, octal line */
} Xspi_TransferType;

/**
 *  @brief XSPI chip select device type definition
 */
typedef enum
{
    XSPI_CS0_DEV = 0U, /*!< XSPI chip select device 0 */
    XSPI_CS1_DEV,      /*!< XSPI chip select device 1 */
    XSPI_CS2_DEV,      /*!< XSPI chip select device 2 */
    XSPI_CS3_DEV       /*!< XSPI chip select device 3 */
} Xspi_ChipSelectDeviceType;

/**
 *  @brief XSPI CS device size type definition
 */
typedef enum
{
    XSPI_SIZE_128MB = 0U, /*!< 128Mb */
    XSPI_SIZE_256MB,      /*!< 256Mb */
    XSPI_SIZE_512MB,      /*!< 512Mb */
    XSPI_SIZE_1GB         /*!< 1Gb */
} Xspi_CsDeviceSizeType;

/**
 *  @brief XSPI number of address bytes sent to flash type definition
 */
typedef enum
{
    XSPI_ADDR_1_BYTE = 0U, /*!< 1 address byte */
    XSPI_ADDR_2_BYTE,      /*!< 2 address bytes */
    XSPI_ADDR_3_BYTE,      /*!< 3 address bytes */
    XSPI_ADDR_4_BYTE       /*!< 4 address bytes */
} Xspi_AddressBytesNumType;

/**
 *  @brief XSPI number of bytes per flash page type definition
 */
typedef enum
{
    XSPI_1_BTYE_PER_PAGE    = 0x1U,   /*!< 1 byte per page */
    XSPI_2_BTYE_PER_PAGE    = 0x2U,   /*!< 2 bytes per page */
    XSPI_4_BTYE_PER_PAGE    = 0x4U,   /*!< 4 bytes per page */
    XSPI_8_BTYE_PER_PAGE    = 0x8U,   /*!< 8 bytes per page */
    XSPI_16_BTYE_PER_PAGE   = 0x10U,  /*!< 16 bytes per page */
    XSPI_32_BTYE_PER_PAGE   = 0x20U,  /*!< 32 bytes per page */
    XSPI_64_BTYE_PER_PAGE   = 0x40U,  /*!< 64 bytes per page */
    XSPI_128_BTYE_PER_PAGE  = 0x80U,  /*!< 128 bytes per page */
    XSPI_256_BTYE_PER_PAGE  = 0x100U, /*!< 256 bytes per page */
    XSPI_512_BTYE_PER_PAGE  = 0x200U, /*!< 512 bytes per page */
    XSPI_1024_BTYE_PER_PAGE = 0x400U, /*!< 1024 bytes per page */
    XSPI_2048_BTYE_PER_PAGE = 0x800U  /*!< 2048 bytes per page */
} Xspi_BytesNumPerPageType;

/**
 *  @brief XSPI number of bytes per flash block type definition
 */
typedef enum
{
    XSPI_1_BTYE_PER_BLOCK = 0U, /*!< 1 byte per block */
    XSPI_2_BTYE_PER_BLOCK,      /*!< 2 bytes per block */
    XSPI_4_BTYE_PER_BLOCK,      /*!< 4 bytes per block */
    XSPI_8_BTYE_PER_BLOCK,      /*!< 8 bytes per block */
    XSPI_16_BTYE_PER_BLOCK,     /*!< 16 bytes per block */
    XSPI_32_BTYE_PER_BLOCK,     /*!< 32 bytes per block */
    XSPI_64_BTYE_PER_BLOCK,     /*!< 64 bytes per block */
    XSPI_128_BTYE_PER_BLOCK,    /*!< 128 bytes per block */
    XSPI_256_BTYE_PER_BLOCK,    /*!< 256 bytes per block */
    XSPI_512_BTYE_PER_BLOCK,    /*!< 512 bytes per block */
    XSPI_1024_BTYE_PER_BLOCK,   /*!< 1024 bytes per block */
    XSPI_2048_BTYE_PER_BLOCK,   /*!< 2048 bytes per block */
    XSPI_4096_BTYE_PER_BLOCK,   /*!< 4096 bytes per block */
    XSPI_8192_BTYE_PER_BLOCK,   /*!< 8192 bytes per block */
    XSPI_16384_BTYE_PER_BLOCK,  /*!< 16384 bytes per block */
    XSPI_32768_BTYE_PER_BLOCK,  /*!< 32768 bytes per block */
    XSPI_65536_BTYE_PER_BLOCK   /*!< 65536 bytes per block */
} Xspi_BytesNumPerBlockType;

/**
 *  @brief XSPI number of data bytes read or write in STIAC mode type definition
 */
typedef enum
{
    XSPI_1_DATA_BYTE = 0U, /*!< 1 data byte */
    XSPI_2_DATA_BYTE,      /*!< 2 data bytes */
    XSPI_3_DATA_BYTE,      /*!< 3 data bytes */
    XSPI_4_DATA_BYTE,      /*!< 4 data bytes */
    XSPI_5_DATA_BYTE,      /*!< 5 data bytes */
    XSPI_6_DATA_BYTE,      /*!< 6 data bytes */
    XSPI_7_DATA_BYTE,      /*!< 7 data bytes */
    XSPI_8_DATA_BYTE       /*!< 8 data bytes */
} Xspi_DataBytesNumType;

/**
 *  @brief XSPI user actions when execute a STIAC command type definition
 */
typedef enum
{
    XSPI_CMD_ACT_WAIT = 0U, /*!< Wait until a command is completed */
    XSPI_CMD_ACT_TRIGGER    /*!< Only trigger the command but not wait for command to complete */
} Xspi_CmdActType;

/**
 *   @brief Call back function pointer type definition
 */
typedef void (*Xspi_CbType)(void);

/**
 *  @brief XSPI configuration structure type definition
 */
typedef struct
{
    /*!< XSPI work mode
     - XSPI_FLASH_CONTROL_MODE(0): XSPI work in flash controller mode
     - XSPI_COMMU_MODE: (1): XSPI work in communication mode */
    Xspi_ModeType WorkMode;

    /*!< Enable/disable opcode field 2-byte
     - COMMON_DISABLE (0): Flash opcode field operation as 1 byte
     - COMMON_ENABLE  (1): Flash opcode field operation as 2 bytes */
    Common_ControlStateType Opcode2BytesEn;

    /*!< Enable/disable serial clock different output
     - COMMON_DISABLE (0): Serial clock output as single
     - COMMON_ENABLE  (1): Serial clock output as differential */
    Common_ControlStateType ScklDiffOutEn;

    /*!< XSPI support Octal or HyperBus flash control mode
    - XSPI_OCTAL_CONTROL_MODE   (0): Support Octal flash control mode
    - XSPI_HYPERBUS_CONTROL_MODE(1): Support HyperBus flash control mode */
    Xspi_FlashControlModeType SupportControlMode;
} Xspi_ConfigType;

/**
 * @brief Xspi basic configuration for transferring type definition
 */
typedef struct
{
    /*!< Disable/enable DDR transfer mode
     - COMMON_DISABLE(0): Disable xSPI DDR transfer mode
     - COMMON_ENABLE (1): Enable xSPI DDR transfer mode, all commands transfer in DDR mode */
    Common_ControlStateType AllDdrModeEn;

    /*!< Disable/enable DTR transfer mode
     - COMMON_DISABLE(0): Disable xSPI DTR transfer mode
     - COMMON_ENABLE (1): Enable xSPI DTR transfer mode, commands transfer in SDR mode, others
     transfer in DDR */
    Common_ControlStateType DtrModeEn;

    /*!< Disable flash device write protection pin, only working on single and dual port mode
     - COMMON_DISABLE(0): Disable flash write protection
     - COMMON_ENABLE (1): Enable flash write protection */
    Common_ControlStateType FlashPinWriteProtectEn;

} Xspi_BasicTransConfigType;

/**
 *  @brief XSPI clock configuration structure type definition
 */
typedef struct
{
    /*!< XSPI clock baud rate, range of 0 ~ 15, BD = 2*(BaudRate + 1)
     - 0U: BD = 2
     - 1U: BD = 4
     - 2U: BD = 6
     - ***
     - 15U: BD = 32 */
    uint8 BaudRate;

    /*!< XSPI serial clock polarity
     - XSPI_INACTIVE_LOW (0): Inactive state of line is low
     - XSPI_INACTIVE_HIGH(1): Inactive state of line is high */
    Xspi_PolarityType ClkPolarity;

    /*!< XSPI clock phase, should be 0 in DDR mode
     - XSPI_CLK_PHASE_FIRST  (0): Captures data at the even clock serial edge
     - XSPI_CLK_PHASE_SECOND (1): Captures data at the odd clock serial edge */
    Xspi_ClkPhaseType ClkPhase;

    /*!< Enable/disable serial clock loopback function
     - COMMON_DISABLE (0): Disable
     - COMMON_ENABLE  (1): Enable, loopback xSPI serial clock from pad for data capture */
    Common_ControlStateType ClkLoopbackEn;

    /*!< Serial clock loopback delay, range of 0 ~ 15
     - 0: No delay
     - 1: Delay ~0.5ns(10 delay buffer cells)
     - ***
     - 15: Delay ~7.5ns(150 delay buffer cells) */
    uint8 ClkLoopbackDelay;

    /*!< Read data capture delay clock cycles, range of 0 ~ 15
     - 0: No delay
     - 1: 1 function clock delay
     - ***
     - 15: 15 function clock delay */
    uint8 RxDataCaptureDelay;

    /*!< Transfer data send delay clock cycles, range of 0 ~ 7
     - 0: No delay
     - 1: 1 function clock delay
     - ***
     - 7: 7 function clock delay */
    uint8 TxDataSendDelay;

} Xspi_BasicAccessConfigType;

/**
 *  @brief XSPI transfer signal delay type definition
 */
typedef struct
{
    /*!< Chip select assert and data transfer start delay
    - The delay time is X function clock */
    uint8 CsStartDelay;

    /*!< Chip select de-assert and data transfer end delay
    - The delay time is X function clock */
    uint8 CsEndDelay;

    /*!< Chip select de-assert delay between each data transfer
    - The delay time is 1 serial clock + X function clock */
    uint8 SingleCsDelay;

    /*!< Chip select de-assert delay between different slaves transfer
    - The delay time is 1 serial clock + 2 function clock + X function clock */
    uint8 DiffDevCsDelay;
} Xspi_TransSignalDelayType;

/**
 *  @brief XSPI RWDS function configuration type definition
 */
typedef struct
{
    /*!< RWDS used for receiving data capture function or not
     - COMMON_DISABLE (0): Disable RWDS used for data capture function
     - COMMON_ENABLE  (1): Enable RWDS used for data capture function */
    Common_ControlStateType RwdsDataCaptureEn;

    /*!< RWDS used for data mask function or not
     - COMMON_DISABLE (0): Disable RWDS used for data mask function
     - COMMON_ENABLE  (1): Enable RWDS used for data mask function */
    Common_ControlStateType RwdsDataMaskEn;

    /*!< RWDS polarity for data pin mask function
    XSPI_DATA_MASK_RWDS_LOW (0): RWDS mask data when RWDS pin acts low
    XSPI_DATA_MASK_RWDS_HIGH(1): RWDS mask data when RWDS pin acts high */
    Xspi_RwdsPolarityType RwdsDataMaskPolarity;
} Xspi_RwdsType;

/**
 * @brief Xspi device direct write access configuration type definition
 */
typedef struct
{
    /*!< Number of bytes per flash page, used for flash writes up to and across page boundaries */
    Xspi_BytesNumPerPageType PageSize;

    /*!< Number of address bytes sent to flash */
    Xspi_AddressBytesNumType AddrBytesNum;

    /*!< Disable/enable flash access mode bits
     - COMMON_DISABLE(0): disable flash access mode bits
     - COMMON_ENABLE (1): enable flash access mode bits */
    Common_ControlStateType ModeBitsEn;

    /*!< Flash access mode bits sent following address bytes */
    uint8 DfacModeBits;

    /*!< Write opcode to be used in DFAC mode */
    uint8 WriteOpcode[XSPI_MAX_OPCODE_LENGTH];

    /*!< Flash access command transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Command sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Command sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Command sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Command sent to flash through mo0~mo7 */
    Xspi_TransferType CmdTransType;

    /*!< Flash write access address transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Command sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Command sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Command sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Command sent to flash through mo0~mo7 */
    Xspi_TransferType AddrTransType;

    /*!< Flash write access data transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Data sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Data sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Data sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Data sent to flash through mo0~mo7 */
    Xspi_TransferType DataTransType;

    /*!< Data ports whether are input or output in send dummy clock
     - COMMON_DISABLE(0): Data ports act as output when in send dummy clock
     - COMMON_ENABLE (1): Data ports act as input when in send dummy clock */
    Common_ControlStateType DummyDataInputEn;

    /*!< Flash write access number of dummy clock cycles, range of 0 ~ 31
         required by the flash device for write command
     - 0: Do not send dummy clock cycle
     - 1: Send 1 dummy clock cycle
     - ***
     - 31: Send 31 dummy clock cycles */
    uint8 DummyClockCycles;

    /*!< Enable/disable additional dummy clock
     - COMMON_DISABLE (0): Do not add additional dummy clock
     - COMMON_ENABLE  (1): Add additional dummy clock */
    Common_ControlStateType AddiDummyClockEn;

} Xspi_DfacWriteAccessConfigType;

/**
 * @brief Xspi device direct read access configuration type definition
 */
typedef struct
{
    /*!< Number of address bytes sent to flash */
    Xspi_AddressBytesNumType AddrBytesNum;

    /*!< Disable/enable DDR transfer
     - COMMON_DISABLE(0): disable flash access mode bits
     - COMMON_ENABLE (1): enable flash access mode bits */
    Common_ControlStateType ModeBitsEn;

    /*!< Flash access mode bits sent following address bytes */
    uint8 DfacModeBits;

    /*!< Read opcode to be used in DFAC mode */
    uint8 ReadOpcode[XSPI_MAX_OPCODE_LENGTH];

    /*!< Flash access command transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Command sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Command sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Command sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Command sent to flash through mo0~mo7 */
    Xspi_TransferType CmdTransType;

    /*!< Flash read access address transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Command sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Command sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Command sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Command sent to flash through mo0~mo7 */
    Xspi_TransferType AddrTransType;

    /*!< Flash read access data transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Data sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Data sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Data sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Data sent to flash through mo0~mo7 */
    Xspi_TransferType DataTransType;

    /*!< Data ports whether are input or output in send dummy clock
     - COMMON_DISABLE(0): Data ports act as output when in send dummy clock
     - COMMON_ENABLE (1): Data ports act as input when in send dummy clock */
    Common_ControlStateType DummyDataInputEn;

    /*!< Flash read access number of dummy clock cycles, range of 0 ~ 31
         required by the flash device for read command
     - 0: Do not send dummy clock cycle
     - 1: Send 1 dummy clock cycle
     - ***
     - 31: Send 31 dummy clock cycles */
    uint8 DummyClockCycles;

    /*!< Enable/disable additional dummy clock
     - COMMON_DISABLE (0): Do not add additional dummy clock
     - COMMON_ENABLE  (1): Add additional dummy clock */
    Common_ControlStateType AddiDummyClockEn;

} Xspi_DfacReadAccessConfigType;

/**
 *  @brief XSPI flash write command completion status read configuration structure definition
 */
typedef struct
{
    /*!< Flash busy status read opcode */
    uint8 StatReadOpCode;

    /*!< The bit index indicates flash busy status position, range of 0 ~ 7
     - 0: Means bit0 is the flash busy status position
     - ***
     - 7: Means bit7 is the flash busy status position*/
    uint8 StatReadIndex;

    /*!< The busy bit flag polarity
     - COMMON_LEVEL_LOW(0) : Write command completes when the polled bit is 0
     - COMMON_LEVEL_HIGH(1): Write command completes when the polled bit is 1*/
    Common_LevelType StatReadPolarity;

    /*!< Enable/disable flash busy status automatic polling
     - COMMON_DISABLE (0): Enable flash status automatic polling, only support 1/2/4 line transfer
     - COMMON_ENABLE  (1): Disable flash status automatic polling when flash device not support */
    Common_ControlStateType StatReadDis;

    /*!< The number of read times XSPI expects to see as a true busy flag, range of 1 ~ 255 */
    uint8 StatReadTrueNum;

    /*!< Additional delay to maintain chip select de-asserted during auto-polling phase */
    uint8 StatReadCsDelay;

    /*!< Max polling cycle number of status read to generate an interrupt */
    uint32 StatReadMaxCycle;
} Xspi_CmdCompleteStatusReadConfigType;

/**
 *  @brief XSPI flash write protect configuration structure definition
 */
typedef struct
{
    /*!< Disable/enable flash write protection
     - COMMON_DISABLE (0): Disable flash write protection
     - COMMON_ENABLE  (1): Enable flash write protection */
    Common_ControlStateType WpEnable;

    /*!< Number of bytes per flash block */
    Xspi_BytesNumPerBlockType BlockBytes;

    /*!< Disable/enable flash protection region invert
     - COMMON_DISABLE (0): Do not invert, protection region is between
                        XSPI_FLASH_PROT_LOW and XSPI_FLASH_PROT_HIGH
     - COMMON_ENABLE  (1): Invert, protection region is outside
                        XSPI_FLASH_PROT_LOW and XSPI_FLASH_PROT_HIGH */
    Common_ControlStateType WpInversion;

    /*!< The lower block number for the write protection range */
    uint32 WpLowerBlock;

    /*!< The upper block number for the write protection range */
    uint32 WpUpperBlock;
} Xspi_WriteProtectConfigType;

/**
 * @brief XSPI flash read command configuration in STIAC mode type definition
 */
typedef struct
{
    /*!< Flash command opcode to be executed in STIAC mode */
    uint8 CmdOpCode[XSPI_MAX_OPCODE_LENGTH];

    /*!< Flash access command transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Command sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Command sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Command sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Command sent to flash through mo0~mo7 */
    Xspi_TransferType CmdTransType;

    /*!< Disable/enable send flash command access address
     - COMMON_DISABLE(0): STIAC operation do not need send address
     - COMMON_ENABLE (1): STIAC operation need send address */
    Common_ControlStateType CmdAddrEn;

    /*!< Number of flash command access address */
    Xspi_AddressBytesNumType CmdAddrBytesNum;

    /*!< Flash command access address */
    uint32 CmdAddr;

    /*!< Disable/enable send flash access mode bits
     - COMMON_DISABLE(0): STIAC operation do not need send mode bits
     - COMMON_ENABLE (1): STIAC operation need send mode bits */
    Common_ControlStateType ModeBitsEn;

    /*!< Flash access mode bits sent following address bytes */
    uint8 StiacModeBits;

    /*!< Data ports whether are input or output in send dummy clock
     - COMMON_DISABLE(0): Data ports act as output when in send dummy clock
     - COMMON_ENABLE (1): Data ports act as input when in send dummy clock */
    Common_ControlStateType DummyDataInputEn;

    /*!< Number of dummy bytes, range of 0 ~ 63
         STIAC_ADDR_EN should be set to 1 when send dummy bytes
     - 0: No dummy bytes need to send for STIAC
     - 1: 1 dummy bytes need to send for STIAC
     - ***
     - 63: 63 dummy bytes need to send for STIAC */
    uint8 DummyBytes;

    /*!< Enable/disable additional dummy clock
     - COMMON_DISABLE (0): Do not add additional dummy clock
     - COMMON_ENABLE  (1): Add additional dummy clock */
    Common_ControlStateType AddiDummyClockEn;

    /*!< Disable/enable STIAC read data from flash
     - COMMON_DISABLE(0): Disable STIAC read data
     - COMMON_ENABLE (1): Enable STIAC read data */
    Common_ControlStateType ReadDataEn;

    /*!< Number of data bytes to be read */
    Xspi_DataBytesNumType ReadDataNum;

    /*!< Callback function during command execution */
    Xspi_CbType CallBack;

    /*!< Define the actions when the command is executing */
    Xspi_CmdActType Act;
} Xspi_StiacReadType;

/**
 * @brief XSPI flash write command configuration in STIAC mode type definition
 */
typedef struct
{
    /*!< Flash command opcode to be executed in STIAC mode */
    uint8 CmdOpCode[XSPI_MAX_OPCODE_LENGTH];

    /*!< Flash access command transfer type, cannot be set to 3
       when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled
     - XSPI_SINGLE_LINE(0): Command sent to flash through mo0
     - XSPI_DUAL_LINE(1)  : Command sent to flash through mo0~mo1
     - XSPI_QUAD_LINE(2)  : Command sent to flash through mo0~mo3
     - XSPI_OCTAL_LINE(3) : Command sent to flash through mo0~mo7 */
    Xspi_TransferType CmdTransType;

    /*!< Disable/enable send flash command access address
     - COMMON_DISABLE(0): STIAC operation do not need send address
     - COMMON_ENABLE (1): STIAC operation need send address */
    Common_ControlStateType CmdAddrEn;

    /*!< Number of flash command access address */
    Xspi_AddressBytesNumType CmdAddrBytesNum;

    /*!< Flash command access address */
    uint32 CmdAddr;

    /*!< Disable/enable send flash access mode bits
     - COMMON_DISABLE(0): STIAC operation do not need send mode bits
     - COMMON_ENABLE (1): STIAC operation need send mode bits */
    Common_ControlStateType ModeBitsEn;

    /*!< Flash access mode bits sent following address bytes */
    uint8 StiacModeBits;

    /*!< Data ports whether are input or output in send dummy clock
     - COMMON_DISABLE(0): Data ports act as output when in send dummy clock
     - COMMON_ENABLE (1): Data ports act as input when in send dummy clock */
    Common_ControlStateType DummyDataInputEn;

    /*!< Number of dummy bytes, range of 0 ~ 63
         STIAC_ADDR_EN should be set to 1 when send dummy bytes
     - 0: No dummy bytes need to send for STIAC
     - 1: 1 dummy bytes need to send for STIAC
     - ***
     - 63: 63 dummy bytes need to send for STIAC */
    uint8 DummyBytes;

    /*!< Enable/disable additional dummy clock
     - COMMON_DISABLE (0): Do not add additional dummy clock
     - COMMON_ENABLE  (1): Add additional dummy clock */
    Common_ControlStateType AddiDummyClockEn;

    /*!< Disable/enable STIAC write data to flash
     - COMMON_DISABLE(0): Disable STIAC write data
     - COMMON_ENABLE (1): Enable STIAC write data */
    Common_ControlStateType WriteDataEn;

    /*!< Number of data bytes to write */
    Xspi_DataBytesNumType WriteDataNum;

    /*!< The lower 4 bytes data to be written */
    uint32 WriteDataLower;

    /*!< The upper 4 bytes data to be written */
    uint32 WriteDataUpper;

    /*!< Callback function during command execution */
    Xspi_CbType CallBack;

    /*!< Define the actions when the command is executing */
    Xspi_CmdActType Act;
} Xspi_StiacWriteType;
/** @} end of group Xspi_Public_TypeDefinition */

/** @defgroup Xspi_Global_VariableDeclaration
 *  @{
 */

/** @} end of group Xspi_Global_VariableDeclaration */

/** @defgroup Xspi_Public_FunctionDeclaration
 *  @{
 */
/**
 * @brief      Initializes the XSPI module
 *
 * @param[in]  ConfigPtr:  Pointer to a XSPI configuration structure.
 *
 * @return     None
 *
 */
void Xspi_Init(const Xspi_ConfigType *const ConfigPtr);

/**
 * @brief      Set XSPI controller enable or disable state
 *
 * @param[in]  NewStatus:  enable/disable XSPI controller
 *                          - COMMON_DISABLE: Disable xSPI controller
 *                          - COMMON_ENABLE : Enable xSPI controller
 *
 * @return     None
 *
 * @note       The XSPI_ENABLE_CFG register should be written after
 *             some basic config register already be configured.
 *             When xSPI is disabled, all xSPI input pins are input status.
 */
void Xspi_SetXspiEnable(const Common_ControlStateType NewStatus);

/**
 * @brief      Config XSPI work mode
 *
 * @param[in]  WorkMode: XSPI work mode
 *              - XSPI_FLASH_CONTROL_MODE: XSPI work in flash controller mode
 *              - XSPI_COMMU_MODE: XSPI work in communication mode
 *
 * @return     None
 *
 */
void Xspi_ConfigWorkMode(const Xspi_ModeType WorkMode);

/**
 * @brief      Get XSPI work mode
 *
 * @param[in]  None
 *
 * @return     Xspi_ModeType
 * @retval     XSPI_FLASH_CONTROL_MODE: XSPI work in flash controller mode
 * @retval     XSPI_COMMU_MODE: XSPI work in communication mode
 *
 */
Xspi_ModeType Xspi_GetWorkMode(void);

/**
 * @brief      XSPI get controller idle flag status
 *
 * @param[in]  none
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET : XSPI controller is not idle.
 * @retval     COMMON_SET : XSPI controller is idle.
 *
 * @note       It is recommended to wait at least 4 cycles of
 *             function clock between getting the XSPI_IDLE_FLAG
 *             bit asserted and switching any configuration field.
 *
 */
Common_FlagStatusType Xspi_GetIdleFlagStatus(void);

/**
 * @brief      Implements basic configuration for accessing flash device
 *
 * @param[in]  ConfigPtr:  pointer to store basic access configuration
 *
 * @return     None
 *
 * @note       When XSPI_BASE_CFG[BAUD_RATE] is set to 0, XSPI_RDATA_CAP_CFG[RDATA_CAP_DLY]
 *             should be set to 1.
 *             When loopback mode is enabled, XSPI clock polarity and phase should be set to 0.
 *             The XSPI clock phase should be set to 0 when xSPI controller works on DDR mode.
 *
 */
void Xspi_ConfigBasicAccess(const Xspi_BasicAccessConfigType *const ConfigPtr);

/**
 * @brief      Implements basic configuration for flash device transferring
 *
 * @param[in]  ConfigPtr:  pointer to store basic transfer configuration
 *
 * @return     none
 *
 * @note       Command transfer type cannot be set to XSPI_OCTAL_LINE
 *             when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled.
 *
 */
void Xspi_ConfigBasicTransfer(const Xspi_BasicTransConfigType *const ConfigPtr);

/**
 * @brief      Config all transfer signal delay
 *
 * @param[in]  SignalDelayPtr: all transfer signal delay
 *
 * @return     None
 *
 */
void Xspi_ConfigTransSignalDelay(const Xspi_TransSignalDelayType *const SignalDelayPtr);

/**
 * @brief      Config RWDS function control for oSPI or HyperBus case
 *
 * @param[in]  ConfigPtr: pointer to store RWDS function control configuration
 *
 * @return     None
 *
 */
void Xspi_ConfigRwds(const Xspi_RwdsType *const ConfigPtr);

/**
 * @brief      Reset XSPI flash device chip select configuration
 *
 * @param[in]  none
 *
 * @return     None
 *
 */
void Xspi_ResetDevChipSelect(void);

/**
 * @brief      Configure XSPI flash device chip select mode
 *
 * @param[in]  ChipMode: flash chip select mode
 *              - XSPI_ONE_CHIP_SEL: Only one chip select active at a time
 *              - XSPI_MULTI_CHIP_SEL: Device chip directly equal DEV_SS_SEL[3:0]
 *
 * @return     None
 *
 * @note       The flash device chip selection shall be reset after calling this function.
 *             Since flash chip select mode switch shall directly affect chip select status,
 *             which means the latest configuration will produce unexpected results.
 */
void Xspi_ConfigDevChipSelectMode(const Xspi_ChipModeType ChipMode);

/**
 * @brief      Configure XSPI flash device chip select in one-chip mode
 *
 * @param[in]  ChipSel: flash device chip to configure
 *
 * @return     None
 *
 */
void Xspi_ConfigDevOneChipSelect(const Xspi_ChipSelectType ChipSel);

/**
 * @brief      Configure XSPI flash device chip select in multi-chip mode
 *
 * @param[in]  ChipSelection: flash device chip to configure in multi-chip mode
 *                            range of 0 ~ 15
 *
 * @return     None
 *
 * @note       Specific chip is selected if corresponding bit is set to 0.
 *             For example, 12(1100b) means chip0 and chip1 are both selected.
 *
 */
void Xspi_ConfigDevMultiChipSelect(const uint8 ChipSelection);

/**
 * @brief      Implements chip select device size configuration
 *
 * @param[in]  CsDevice: chip select device to configure size
 * @param[in]  DevSize:  device size
 *
 * @return     Only used for AHB address decode
 *
 */
void Xspi_ConfigCsDevSize(const Xspi_ChipSelectDeviceType CsDevice,
                          const Xspi_CsDeviceSizeType     DevSize);

/**
 * @brief      Set flash write across page boundary break enable/disable state
 *
 * @param[in]  NewStatus:  flash page boundary break enable When flash writes across page boundary
 *                  - COMMON_DISABLE: continue current sequential write
 *                  - COMMON_ENABLE: break current sequential write
 *
 * @return     None
 *
 */
void Xspi_SetPageBreakEnable(const Common_ControlStateType NewStatus);

/**
 * @brief      Implements flash write protect configuration
 *
 * @param[in]  ConfigPtr: Pointer to store write protect configuration
 *
 * @return     None
 *
 */
void Xspi_ConfigWriteProtect(const Xspi_WriteProtectConfigType *const ConfigPtr);

/**
 * @brief      Implements configuration for direct write access
 *
 * @param[in]  ConfigPtr: Pointer to the DFAC write access configuration type.
 *
 * @return     Address and data transfer type cannot be set to XSPI_OCTAL_LINE
 *             when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled.
 *
 */
void Xspi_ConfigDfacWrite(const Xspi_DfacWriteAccessConfigType *const ConfigPtr);

/**
 * @brief      Executes a flash write operation in DFAC mode
 *
 * @param[in]  FlashAddr: Flash address where data will be written to.
 * @param[in]  Len: Length of data to be written in bytes.
 * @param[in]  DataPtr: Pointer to the buffer where the write data are stored in.
 * @param[in]  CallBack: Callback function to execute during write access.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Direct write access executes successfully.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 */
Common_ResultStatusType Xspi_DfacWrite(const uint32 FlashAddr, const uint32 Len,
                                       const uint8 *const DataPtr, const Xspi_CbType CallBack);

/**
 * @brief      Implements configuration for direct read access
 *
 * @param[in]  ConfigPtr: Pointer to the DFAC read access configuration type.
 *
 * @return     Address and data transfer type cannot be set to XSPI_OCTAL_LINE
 *             when XSPI_HYPERRAM_CFG[OSPI_MODE_EN] is disabled.
 *
 */
void Xspi_ConfigDfacRead(const Xspi_DfacReadAccessConfigType *const ConfigPtr);

/**
 * @brief      Executes a flash read operation in DFAC mode
 *
 * @param[in]  FlashAddr: Flash address where data will be read from.
 * @param[in]  Len: Length of data to be read in bytes.
 * @param[in]  DataPtr: Pointer to the buffer where the read data will be stored in.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Direct read access executes successfully.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 */
Common_ResultStatusType Xspi_DfacRead(const uint32 FlashAddr, const uint32 Len,
                                      uint8 *const DataPtr);

/**
 * @brief      Set DFAC mode enable or disable state
 *
 * @param[in]  NewStatus:  Set DFAC mode enable/disable
 *                  - COMMON_DISABLE: Disable direct flash access control
 *                  - COMMON_ENABLE : Enable direct flash access control
 *
 * @return     None
 *
 */
void Xspi_SetDfacEnable(const Common_ControlStateType NewStatus);
/**
 * @brief      Implements AHB remap enable state and address configuration in DFAC mode
 *
 * @param[in]  NewStatus: Disable/enable AHB address remap
 * @param[in]  RemapOffset: Address offset of AHB address remap
 *
 * @return     None
 *
 * @note       The AHB address is remapped to (address+RemapOffset). Config size
 *             can not bigger than XSPI memory map size.
 */
void Xspi_ConfigAhbRemap(const Common_ControlStateType NewStatus, const uint32 RemapOffset);

/**
 * @brief      Set AHB decode enable or disable state in DFAC mode
 *
 * @param[in]  NewStatus:  AHB decode enable
 *                       - COMMON_DISABLE: chip select controlled by DEV_SS_SEL
 *                       - COMMON_ENABLE: chip select controlled by AHB address decode
 *
 * @return     None
 *
 */
void Xspi_SetAhbDecodeEnable(const Common_ControlStateType NewStatus);

/**
 * @brief      Implements automatic write enable latch (WEL) and opcode configuration
 *
 * @param[in]  NewStatus: disable/enable WEL command
 *                  - COMMON_DISABLE: enable automatic WEL, controller will
 *                                    automatically send WEL command to flash
 *                                    before write flash operation (in DFAC mode).
 *                  - COMMON_ENABLE: disable automatic WEL
 * @param[in]  WelOpcode: WEL opcode array, refer to flash write enable opcode configuration
 *
 * @return     None
 *
 * @note       If XSPI_HYPERRAM_CFG[OPCODE_2BYTES_EN] is not set, WelOpcode[1] shall not be used.
 *
 */
void Xspi_ConfigAutoWriteEnableLatch(const Common_ControlStateType NewStatus,
                                     const uint8 WelOpcode[XSPI_MAX_OPCODE_LENGTH]);

/**
 * @brief      Set XIP mode enable or disable state
 *
 * @param[in]  NewStatus: XIP mode enable control
 *                      - COMMON_DISABLE: Disable XIP mode
 *                      - COMMON_ENABLE : Enable XIP mode, and enter XIP mode directly
 *
 * @return     None
 *
 */
void Xspi_SetXipModeEnable(const Common_ControlStateType NewStatus);

/**
 * @brief      Implements read command configuration and command execution in STIAC mode
 *
 * @param[in]  ConfigPtr: Pointer to the flash command configuration.
 *
 * @param[out] DataPtr: Pointer to store data to read only in XSPI_CMD_ACT_WAIT action.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed or triggered.
 * @retval     COMMON_ERR: Command execution timeout.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 * @note       For XSPI_CMD_ACT_TRIGGER action mode, user could get the read value through
 *             function Xspi_GetStiacReadData or directly accessing registers XSPI_STIAC_RDATA_LOWER
 *             and XSPI_STIAC_RDATA_UPPER after read command execution completes, which can be
 *             queried by calling function Xspi_GetStiacOngoingStatus.
 */
Common_ResultStatusType Xspi_StiacRead(const Xspi_StiacReadType *const ConfigPtr,
                                       uint32 DataPtr[XSPI_MAX_RDATA_LENGTH]);

/**
 * @brief      Implements write command configuration and command execution in STIAC mode
 *
 * @param[in]  ConfigPtr: Pointer to the flash write command configuration.
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Command successfully executed or triggered.
 * @retval     COMMON_ERR: Command execution timeout.
 * @retval     COMMON_BUSY: XSPI controller is in busy state.
 *
 */
Common_ResultStatusType Xspi_StiacWrite(const Xspi_StiacWriteType *const ConfigPtr);

/**
 * @brief      Get data read from flash in STIAC mode
 *
 * @param[out]  DataPtr: Pointer to store data to read.
 *
 * @return     None
 *
 */
void Xspi_GetStiacReadData(uint32 DataPtr[XSPI_MAX_RDATA_LENGTH]);

/**
 * @brief      Get STIAC on-going flag status
 *
 * @param[in]  none
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: not on-going
 * @retval     COMMON_SET: on-going
 *
 */
Common_FlagStatusType Xspi_GetStiacOngoingStatus(void);

/**
 * @brief      Implements flash write command completion status polling configuration
 *
 * @param[in]  ConfigPtr: Pointer to store flash busy polling configuration
 *
 * @return     None
 *
 */
void Xspi_ConfigCmdCompletionStatusRead(
    const Xspi_CmdCompleteStatusReadConfigType *const ConfigPtr);

/**
 * @brief      Implements DMA enable/disable configuration
 *
 * @param[in]  NewStatus: Enable/disable DMA request
 *                   - COMMON_DISABLE: Disable DMA request
 *                   - COMMON_ENABLE : Enable DMA request
 * @return     None
 *
 */
void Xspi_ConfigDma(const Common_ControlStateType NewStatus);

/**
 * @brief      Implements FIFO threshold configuration
 *
 * @param[in]  TxFullThreshold: TXFIFO full threshold to generate a TXFIFO not full flag,
 *                              range of 0 ~ 31
 * @param[in]  RxEmptyThreshold: RXFIFO empty threshold to generate a RXFIFO not empty flag,
 *                              range of 0 ~ 31
 *
 * @return     None
 *
 * @note       This function is used to config FIFOs threshold in order to generate
 *             a not full flag and a not empty flag(used for interrupt or DMA request).
 *             This is only used for Communication mode.
 */
void Xspi_ConfigFIFOThreshold(const uint8 TxFullThreshold, const uint8 RxEmptyThreshold);

/**
 * @brief      Get RX/TX-FIFO data fill level
 *
 * @param[in]  FifoType: FIFO type to get fill level
 *
 * @return     uint8
 * @retval     0: XSPI RX/TX-FIFO contains no data.
 * @retval     1: XSPI RX/TX-FIFO contains 1 byte data.
 * @retval     ***
 * @retval     32: XSPI RX/TX-FIFO contains 32 bytes data.
 *
 */
uint8 Xspi_GetFifoFillLevel(const Xspi_FifoType FifoType);

/**
 * @brief      Mask/Unmask specific interrupt type
 *
 * @param[in]  IntType:  Specific interrupt type to mask/unmask
 * @param[in]  IntMask:  Interrupt mask/unmask control
 *
 * @return     None
 *
 */
void Xspi_SetIntMask(const Xspi_IntType IntType, const Common_IntMaskType IntMask);

/**
 * @brief      Clear specific interrupt flag
 *
 * @param[in]  IntType:  Specific interrupt to clear flag
 *
 * @return     Common_ResultStatusType
 * @retval     COMMON_SUCC: Clear specific interrupt flag successfully.
 * @retval     COMMON_ERR : Some error, the selected interrupt flag are not W1C.
 *
 * @note       Some of the XSPI interrupts(XSPI_INT_TXFIFO_WR_FULL,XSPI_INT_TXFIFO_WR_NOT_FULL
 *             XSPI_INT_RXFIFO_WR_FULL,XSPI_INT_RXFIFO_RD_NOT_EMPTY) cannot be cleared by
 *             writing 1 to its flag filed.
 *             Those interrupt flags shall only be automatically cleared after
 *             the specific triggering conditions disappear.
 *
 */
Common_ResultStatusType Xspi_ClearIntFlag(const Xspi_IntType IntType);

/**
 * @brief      Get specific interrupt flag status
 *
 * @param[in]  IntType:  Specific interrupt type to get status.
 *
 * @return     Common_FlagStatusType
 * @retval     COMMON_RESET: Specific interrupt flag is not set.
 * @retval     COMMON_SET  : Specific interrupt flag is set.
 *
 * @note       If the parameter IntType is passed with XSPI_INT_ALL, when no
 *             interrupt flag is set, this function shall return with COMMON_RESET.
 *             If at least one interrupt flag is set, the function shall return
 *             with COMMON_SET.
 *
 */
Common_FlagStatusType Xspi_GetIntStatus(const Xspi_IntType IntType);

/**
 * @brief      Install interrupt call back function
 *
 * @param[in]  IntType: Select interrupt type.
 * @param[in]  CbFun:  Pointer to callback function.
 *
 * @return     None
 *
 * @note       The parameter IntType should not be passed with XSPI_INT_ALL.
 *
 */
void Xspi_InstallCallbackFunc(const Xspi_IntType IntType, Isr_CbFuncType *const CbFun);
/** @} end of group Xspi_Public_FunctionDeclaration */

/** @} end of group XSPI */

/** @} end of group Z20K148MS_Peripheral_Driver */
#endif /* EIRU_DRV_H */
