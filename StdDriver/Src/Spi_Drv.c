/**************************************************************************************************/
/**
 * @file      : Spi_Drv.c
 * @brief     : SPI module driver file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/
#include "Spi_Drv.h"
/** @addtogroup Z20K148MS_Peripheral_Driver
 *  @{
 */

/** @addtogroup SPI
 *  @{
 */

/** @defgroup Spi_Private_MacroDefinition
 *  @{
 */

#define SPI_ERROR_STATUS_CLEAR_MASK (0x00000134U)
#define SPI_ERROR_STATUS_FLAG_MASK  (0x00008980U)
#define SPI_UNLOCK_KEY              (0x5CEEACE5U)
#define SPI_FLEX_CONT_SHIFT         (26U)
#define SPI_FLEX_TRISTATE_SHIFT     (27U)
#define SPI_FLEX_CMDSEL_SHIFT       (28U)
#define SPI_MIN_FRAME_SIZE          (4U)
#define SPI_MAX_FRAME_SIZE          (32U)
#define SPI_MAX_ATT_DLY_NUM         (4U)
#define SPI_MAX_SAMPLE_DELAY_TIME   (31U)

/** @} end of group Spi_Private_MacroDefinition */

/** @defgroup Spi_Private_TypeDefinition
 *  @{
 */

/** @} end of group Spi_Private_TypeDefinition */

/** @defgroup Spi_Global_VariableDefinition
 *  @{
 */

/** @} end of group Spi_Global_VariableDefinition */

/** @defgroup Spi_Private_VariableDefinition
 *  @{
 */
/**
 *  @brief SPI ISR callback function pointer array
 */
static Isr_CbFuncType *Spi_IsrCb[SPI_INSTANCE_NUM][SPI_INT_ALL] = {
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#if (2U < SPI_INSTANCE_NUM)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
#if (4U < SPI_INSTANCE_NUM)
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR},
    {NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR}
#endif
#endif
};

/**
 *  @brief SPI0-SPI5 address array
 */
static Reg_Spi_BfType *const Spi_RegBfPtr[SPI_INSTANCE_NUM] = {
    (Reg_Spi_BfType *)SPI0_BASE_ADDR, /*!< SPI0 base address */
    (Reg_Spi_BfType *)SPI1_BASE_ADDR, /*!< SPI1 base address */
#if (2U < SPI_INSTANCE_NUM)
    (Reg_Spi_BfType *)SPI2_BASE_ADDR, /*!< SPI2 base address */
    (Reg_Spi_BfType *)SPI3_BASE_ADDR, /*!< SPI3 base address */
#if (4U < SPI_INSTANCE_NUM)
    (Reg_Spi_BfType *)SPI4_BASE_ADDR, /*!< SPI4 base address */
    (Reg_Spi_BfType *)SPI5_BASE_ADDR  /*!< SPI5 base address */
#endif
#endif
};

static Reg_Spi_WType *const Spi_RegWPtr[SPI_INSTANCE_NUM] = {
    (Reg_Spi_WType *)SPI0_BASE_ADDR, /*!< SPI0 base address */
    (Reg_Spi_WType *)SPI1_BASE_ADDR, /*!< SPI1 base address */
#if (2U < SPI_INSTANCE_NUM)
    (Reg_Spi_WType *)SPI2_BASE_ADDR, /*!< SPI2 base address */
    (Reg_Spi_WType *)SPI3_BASE_ADDR, /*!< SPI3 base address */
#if (4U < SPI_INSTANCE_NUM)
    (Reg_Spi_WType *)SPI4_BASE_ADDR, /*!< SPI4 base address */
    (Reg_Spi_WType *)SPI5_BASE_ADDR  /*!< SPI5 base address */
#endif
#endif
};

/**
 *  @brief SPI status clear array
 */
static const uint32 Spi_StatusClearTable[(uint32)SPI_STATUS_ALL + 1U] = {
    0x00000000U, /*!< Do nothing */
    0x00000000U, /*!< Do nothing */
    0x00000000U, /*!< Do nothing */
    0x00000000U, /*!< Do nothing */
    0x00000000U, /*!< Do nothing */
    0x00000040U, /*!< Clear end of transmit job flag */
    0x00000001U, /*!< Clear transmit FIFO overflow interrupt flag */
    0x00000010U, /*!< Clear transmit FIFO underflow flag */
    0x00000004U, /*!< Clear receive FIFO overflow interrupt flag */
    0x00000002U, /*!< Clear receive FIFO underflow interrupt flag */
    0x00000000U, /*!< Do nothing */
    0x00000020U, /*!< Clear SS line unintended active or inactive flag */
    0x00000000U, /*!< Do nothing */
    0x00000000U, /*!< Do nothing */
    0x00000080U, /*!< Clear calibration done flag */
    0x00000100U, /*!< Clear frame transmit error flag */
    0x00000000U, /*!< Do nothing, calibration error flag cannot be cleared independently
                        and is cleared when clearing calibration done flag */
    0x000001F7U  /*!< Clear all the status flags */
};

/** @} end of group Spi_Private_VariableDefinition */

/** @defgroup Spi_Private_FunctionDeclaration
 *  @{
 */
LOCAL_INLINE boolean Spi_UnlockRegAccess(const Spi_IdType SpiId);
LOCAL_INLINE void    Spi_LockRegAccess(const Spi_IdType SpiId, const boolean SavedUnlockResult);

static void Spi_Txae_IntHandler(const Spi_IdType SpiId);
static void Spi_Txo_IntHandler(const Spi_IdType SpiId);
static void Spi_Rxaf_IntHandler(const Spi_IdType SpiId);
static void Spi_Rxu_IntHandler(const Spi_IdType SpiId);
static void Spi_Eoj_IntHandler(const Spi_IdType SpiId);
static void Spi_Err_IntHandler(const Spi_IdType SpiId);

void Spi0_Txae_DriverIrqHandler(void);
void Spi0_Txo_DriverIrqHandler(void);
void Spi0_Rxaf_DriverIrqHandler(void);
void Spi0_Rxu_DriverIrqHandler(void);
void Spi0_Eoj_DriverIrqHandler(void);
void Spi0_Err_DriverIrqHandler(void);
void Spi1_Txae_DriverIrqHandler(void);
void Spi1_Txo_DriverIrqHandler(void);
void Spi1_Rxaf_DriverIrqHandler(void);
void Spi1_Rxu_DriverIrqHandler(void);
void Spi1_Eoj_DriverIrqHandler(void);
void Spi1_Err_DriverIrqHandler(void);
#if (2U < SPI_INSTANCE_NUM)
void Spi2_Txae_DriverIrqHandler(void);
void Spi2_Txo_DriverIrqHandler(void);
void Spi2_Rxaf_DriverIrqHandler(void);
void Spi2_Rxu_DriverIrqHandler(void);
void Spi2_Eoj_DriverIrqHandler(void);
void Spi2_Err_DriverIrqHandler(void);
void Spi3_Txae_DriverIrqHandler(void);
void Spi3_Txo_DriverIrqHandler(void);
void Spi3_Rxaf_DriverIrqHandler(void);
void Spi3_Rxu_DriverIrqHandler(void);
void Spi3_Eoj_DriverIrqHandler(void);
void Spi3_Err_DriverIrqHandler(void);
#if (4U < SPI_INSTANCE_NUM)
void Spi4_Txae_DriverIrqHandler(void);
void Spi4_Txo_DriverIrqHandler(void);
void Spi4_Rxaf_DriverIrqHandler(void);
void Spi4_Rxu_DriverIrqHandler(void);
void Spi4_Eoj_DriverIrqHandler(void);
void Spi4_Err_DriverIrqHandler(void);
void Spi5_Txae_DriverIrqHandler(void);
void Spi5_Txo_DriverIrqHandler(void);
void Spi5_Rxaf_DriverIrqHandler(void);
void Spi5_Rxu_DriverIrqHandler(void);
void Spi5_Eoj_DriverIrqHandler(void);
void Spi5_Err_DriverIrqHandler(void);
#endif
#endif

/** @} end of group Spi_Private_FunctionDeclaration */

/** @defgroup Spi_Private_FunctionDefinition
 *  @{
 */
/**
 * @brief     This function unlocks SPI registers if write access is not allowed.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return    boolean: unlock result
 * @retval    TRUE: unlock is executed successfully.
 * @retval    FALSE: unlock is not executed due to already unlocked.
 *
 */
LOCAL_INLINE boolean Spi_UnlockRegAccess(const Spi_IdType SpiId)
{
    boolean                     Ret = FALSE;
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];
    Reg_Spi_WType *const        SpiWPtr = Spi_RegWPtr[SpiId];

    /* check if write access of SPI register is locked or not */
    if (0U != (uint32)SpiBfPtr->SPI_WPR.LOCK)
    {
        /* unlock write access */
        SpiWPtr->SPI_WPR = SPI_UNLOCK_KEY;
        Ret = TRUE;
    }
    else
    {
        /* Do nothing */
    }
    return Ret;
}

/**
 * @brief     This function locks the write access of SPI registers.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in] SavedUnlockResult: Saved unlock result.
 *            TRUE: unlock is executed
 *            FALSE: unlock is not executed
 *
 * @return    None
 *
 */
LOCAL_INLINE void Spi_LockRegAccess(const Spi_IdType SpiId, const boolean SavedUnlockResult)
{
    Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];

    if (TRUE == (uint32)SavedUnlockResult)
    {
        /* lock write access */
        SpiBfPtr->SPI_WPR.LOCK = 1U;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SPI TXAE interrupt handler.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return none.
 *
 */
static void Spi_Txae_IntHandler(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];

    if (((uint32)SpiBfPtr->SPI_SR.TX_AEMPTY != 0U) && ((uint32)SpiBfPtr->SPI_IER.TXAEIE != 0U))
    {
        if (Spi_IsrCb[SpiId][SPI_INT_TXAE] != NULL_PTR)
        {
            Spi_IsrCb[SpiId][SPI_INT_TXAE]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SPI Txo interrupt handler.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return none.
 *
 */
static void Spi_Txo_IntHandler(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];
    Reg_Spi_WType *const        SpiWPtr = Spi_RegWPtr[SpiId];

    if (((uint32)SpiBfPtr->SPI_SR.TXO != 0U) && ((uint32)SpiBfPtr->SPI_IER.TXOIE != 0U))
    {
        /* Clear interrupt status flag */
        SpiWPtr->SPI_ICR = Spi_StatusClearTable[SPI_STATUS_TXO];

        if (Spi_IsrCb[SpiId][SPI_INT_TXO] != NULL_PTR)
        {
            Spi_IsrCb[SpiId][SPI_INT_TXO]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SPI RXAF interrupt handler.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return none.
 *
 */
static void Spi_Rxaf_IntHandler(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];

    if (((uint32)SpiBfPtr->SPI_SR.RX_AFULL != 0U) && ((uint32)SpiBfPtr->SPI_IER.RXAFIE != 0U))
    {
        if (Spi_IsrCb[SpiId][SPI_INT_RXAF] != NULL_PTR)
        {
            Spi_IsrCb[SpiId][SPI_INT_RXAF]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SPI Rxu interrupt handler.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return none.
 *
 */
static void Spi_Rxu_IntHandler(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];
    Reg_Spi_WType *const        SpiWPtr = Spi_RegWPtr[SpiId];

    if (((uint32)SpiBfPtr->SPI_SR.RXU != 0U) && ((uint32)SpiBfPtr->SPI_IER.RXUIE != 0U))
    {
        /* Clear interrupt status flag */
        SpiWPtr->SPI_ICR = Spi_StatusClearTable[SPI_STATUS_RXU];

        if (Spi_IsrCb[SpiId][SPI_INT_RXU] != NULL_PTR)
        {
            Spi_IsrCb[SpiId][SPI_INT_RXU]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SPI Eoj interrupt handler.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return none.
 *
 */
static void Spi_Eoj_IntHandler(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];
    Reg_Spi_WType *const        SpiWPtr = Spi_RegWPtr[SpiId];

    if (((uint32)SpiBfPtr->SPI_SR.EOJ != 0U) && ((uint32)SpiBfPtr->SPI_IER.EOJIE != 0U))
    {
        /* Clear interrupt status flag */
        SpiWPtr->SPI_ICR = Spi_StatusClearTable[SPI_STATUS_EOJ];

        if (Spi_IsrCb[SpiId][SPI_INT_EOJ] != NULL_PTR)
        {
            Spi_IsrCb[SpiId][SPI_INT_EOJ]();
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      SPI Err interrupt handler.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return none.
 *
 */
static void Spi_Err_IntHandler(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *const SpiBfPtr = Spi_RegBfPtr[SpiId];
    Reg_Spi_WType *const        SpiWPtr = Spi_RegWPtr[SpiId];

    if ((((uint32)SpiWPtr->SPI_SR & SPI_ERROR_STATUS_FLAG_MASK) != 0U) &&
        ((uint32)SpiBfPtr->SPI_IER.ERRIE != 0U))
    {
        if (Spi_IsrCb[SpiId][SPI_INT_ERR] != NULL_PTR)
        {
            Spi_IsrCb[SpiId][SPI_INT_ERR]();
        }
        else
        {
            /* Do nothing */
        }

        /* Clear all error interrupt flags after callback function.
           User can get specific error type in callback function */
        SpiWPtr->SPI_ICR = SPI_ERROR_STATUS_CLEAR_MASK;
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief  SPI0 TXAE interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi0_Txae_DriverIrqHandler(void)
{
    Spi_Txae_IntHandler(SPI_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI0 Txo interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi0_Txo_DriverIrqHandler(void)
{
    Spi_Txo_IntHandler(SPI_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI0 RXAF interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi0_Rxaf_DriverIrqHandler(void)
{
    Spi_Rxaf_IntHandler(SPI_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI0 Rxu interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi0_Rxu_DriverIrqHandler(void)
{
    Spi_Rxu_IntHandler(SPI_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI0 Eoj interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi0_Eoj_DriverIrqHandler(void)
{
    Spi_Eoj_IntHandler(SPI_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI0 Err interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi0_Err_DriverIrqHandler(void)
{
    Spi_Err_IntHandler(SPI_ID_0);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI1 TXAE interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi1_Txae_DriverIrqHandler(void)
{
    Spi_Txae_IntHandler(SPI_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI1 Txo interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi1_Txo_DriverIrqHandler(void)
{
    Spi_Txo_IntHandler(SPI_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI1 RXAF interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi1_Rxaf_DriverIrqHandler(void)
{
    Spi_Rxaf_IntHandler(SPI_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI1 Rxu interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi1_Rxu_DriverIrqHandler(void)
{
    Spi_Rxu_IntHandler(SPI_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI1 Eoj interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi1_Eoj_DriverIrqHandler(void)
{
    Spi_Eoj_IntHandler(SPI_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI1 Err interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi1_Err_DriverIrqHandler(void)
{
    Spi_Err_IntHandler(SPI_ID_1);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

#if (2U < SPI_INSTANCE_NUM)
/**
 * @brief  SPI2 TXAE interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi2_Txae_DriverIrqHandler(void)
{
    Spi_Txae_IntHandler(SPI_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI2 Txo interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi2_Txo_DriverIrqHandler(void)
{
    Spi_Txo_IntHandler(SPI_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI2 RXAF interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi2_Rxaf_DriverIrqHandler(void)
{
    Spi_Rxaf_IntHandler(SPI_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI2 Rxu interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi2_Rxu_DriverIrqHandler(void)
{
    Spi_Rxu_IntHandler(SPI_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI2 Eoj interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi2_Eoj_DriverIrqHandler(void)
{
    Spi_Eoj_IntHandler(SPI_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI2 Err interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi2_Err_DriverIrqHandler(void)
{
    Spi_Err_IntHandler(SPI_ID_2);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI3 TXAE interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi3_Txae_DriverIrqHandler(void)
{
    Spi_Txae_IntHandler(SPI_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI3 Txo interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi3_Txo_DriverIrqHandler(void)
{
    Spi_Txo_IntHandler(SPI_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI3 RXAF interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi3_Rxaf_DriverIrqHandler(void)
{
    Spi_Rxaf_IntHandler(SPI_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI3 Rxu interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi3_Rxu_DriverIrqHandler(void)
{
    Spi_Rxu_IntHandler(SPI_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI3 Eoj interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi3_Eoj_DriverIrqHandler(void)
{
    Spi_Eoj_IntHandler(SPI_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI3 Err interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi3_Err_DriverIrqHandler(void)
{
    Spi_Err_IntHandler(SPI_ID_3);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

#if (4U < SPI_INSTANCE_NUM)
/**
 * @brief  SPI4 TXAE interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi4_Txae_DriverIrqHandler(void)
{
    Spi_Txae_IntHandler(SPI_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI4 Txo interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi4_Txo_DriverIrqHandler(void)
{
    Spi_Txo_IntHandler(SPI_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI4 RXAF interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi4_Rxaf_DriverIrqHandler(void)
{
    Spi_Rxaf_IntHandler(SPI_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI4 Rxu interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi4_Rxu_DriverIrqHandler(void)
{
    Spi_Rxu_IntHandler(SPI_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI4 Eoj interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi4_Eoj_DriverIrqHandler(void)
{
    Spi_Eoj_IntHandler(SPI_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI4 Err interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi4_Err_DriverIrqHandler(void)
{
    Spi_Err_IntHandler(SPI_ID_4);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI5 TXAE interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi5_Txae_DriverIrqHandler(void)
{
    Spi_Txae_IntHandler(SPI_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI5 Txo interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi5_Txo_DriverIrqHandler(void)
{
    Spi_Txo_IntHandler(SPI_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI5 RXAF interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi5_Rxaf_DriverIrqHandler(void)
{
    Spi_Rxaf_IntHandler(SPI_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI5 Rxu interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi5_Rxu_DriverIrqHandler(void)
{
    Spi_Rxu_IntHandler(SPI_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI5 Eoj interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi5_Eoj_DriverIrqHandler(void)
{
    Spi_Eoj_IntHandler(SPI_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}

/**
 * @brief  SPI5 Err interrupt function.
 *
 * @param  None.
 *
 * @return None.
 *
 */
void Spi5_Err_DriverIrqHandler(void)
{
    Spi_Err_IntHandler(SPI_ID_5);

    /* Memory barrier used for ARM ERRATA-838869: Store immediate overlapping exception
    return operation might vector to incorrect interrupt. Cortex-M4, Cortex-M4F affected. */
    Common_Dsb();
}
#endif
#endif

/** @} end of group Spi_Private_FunctionDefinition */

/** @defgroup Spi_Public_FunctionDefinition
 *  @{
 */
/**
 * @brief      Initializes the SPI. This API can only be called when the SPI device is disabled.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  SpiConfig:  Pointer to a SPI configuration structure.
 *                         If NULL_PTR is passed, this function does nothing.
 *
 * @return     None.
 * @note   In typical mode, AttConfig[0] parameters is used.
 *
 */
void Spi_Init(const Spi_IdType SpiId, const Spi_ConfigType *const SpiConfig)
{
    boolean         GlobalUnlockResult;
    uint32          AttIndex;
    uint32          DataFrameSize;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    if (NULL_PTR != SpiConfig)
    {
        GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

        /* Set master mode or slave mode */
        SpiBfPtr->SPI_CTRLR0.MASTER_MODE = (uint32)SpiConfig->Mode;

        /* Set frame data mode */
        SpiBfPtr->SPI_CTRLR0.FRF = (uint32)SpiConfig->FrameDataMode;

        COMMON_ASSERT(SpiConfig->AttNumber <= SPI_ATT_CONFIG_NUM);

        for (AttIndex = 0U; AttIndex < SpiConfig->AttNumber; AttIndex++)
        {
            /* Select slave */
            SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXATTR.SLVSEL =
                (uint32)SpiConfig->AttConfig[AttIndex].Slave;

            /* Set data frame size */
            DataFrameSize = SpiConfig->AttConfig[AttIndex].DataSize;
            if ((DataFrameSize > (SPI_MIN_FRAME_SIZE - 1U)) &&
                (DataFrameSize <= SPI_MAX_FRAME_SIZE))
            {
                SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXATTR.DFS = DataFrameSize - 1U;
            }
            else
            {
                /* Do nothing */
            }

            /* Set serial clock phase */
            SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXATTR.SCPH =
                (uint32)SpiConfig->AttConfig[AttIndex].ClkPhase;

            /* Set clock polarity */
            SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXATTR.SCPOL =
                (uint32)SpiConfig->AttConfig[AttIndex].ClkPolarity;

            /* Set transfer direction */
            SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXATTR.TXDIR =
                (uint32)SpiConfig->AttConfig[AttIndex].TransDir;

            /* Set function clock prescaler */
            SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXDLYR.PRESC =
                SpiConfig->AttConfig[AttIndex].Prescaler;

            /* Set SPI clock divider */
            SpiBfPtr->SPI_DLY_AND_ATT[AttIndex].SPI_TXATTR.BAUD_RATE =
                SpiConfig->AttConfig[AttIndex].ClkDivider;
        }

        /* Set transmit FIFO threshold level */
        SpiBfPtr->SPI_FTLR.TXFTLR = SpiConfig->TransFifoThr;

        /* Set receive FIFO threshold level */
        SpiBfPtr->SPI_FTLR.RXFTLR = SpiConfig->RecvFifoThr;

        Spi_LockRegAccess(SpiId, GlobalUnlockResult);
    }
    else
    {
        /* Do nothing */
    }
}

/**
 * @brief      Configure the SPI DMA.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  DmaConfig:  Pointer to a SPI Master DMA configuration structure.
 *                         If NULL_PTR is passed, this function does nothing.
 *
 * @return     None.
 *
 */
void Spi_ConfigDma(const Spi_IdType SpiId, const Spi_DmaConfigType *const DmaConfig)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    if (NULL_PTR != DmaConfig)
    {
        /* Set transmit request level */
        SpiBfPtr->SPI_DMACR.DMATDL = DmaConfig->DmaTransReqLevel;

        /* Set receive request level */
        SpiBfPtr->SPI_DMACR.DMARDL = DmaConfig->DmaRecvReqLevel;

        /* Enable or disable transmit/receive DMA request */
        SpiBfPtr->SPI_DMACR.DMA_EN =
            (uint32)DmaConfig->TransDmaEn | ((uint32)DmaConfig->RecvDmaEn << 1U);
    }
    else
    {
        /* Do nothing */
    }

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Enable the SPI.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_Enable(const Spi_IdType SpiId)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    /* Enable the SPI */
    SpiBfPtr->SPI_CTRLR0.SPI_EN = 1U;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Disable the SPI.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_Disable(const Spi_IdType SpiId)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    /* Disable the SPI */
    SpiBfPtr->SPI_CTRLR0.SPI_EN = 0U;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Set transmit data frame number.
 *             The TX frame counter starts with "FrameNum" and decrements after one frame is
 *             transmitted and reloads with "FrameNum" when the counter value is 0.
 *             After the SS is inactive, the TX frame counter stops.
 *             When using tri-line half-duplex transfer, "FrameNum" cannot be set to 255.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  FrameNum: data frame number.
 *             - 0: No frame will be transmitted and no data will be pushed into TX FIFO.
 *             - 255: the field has no effect to frame transfer and the transfer starts or stops
 *                    according to receive data frame number.
 *             - 1-254: the transfer stops until the TX frame counter value equals to 0
 *                      if the TX FIFO is not empty.
 *
 * @return     None.
 *
 */
void Spi_SetTxDataFrameNum(const Spi_IdType SpiId, const uint8 FrameNum)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_TFNR.TX_FNUM = FrameNum;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Set receive data frame number.
 *             The RX frame counter starts with "FrameNum" and decrements after one frame is
 *             received and reloads with "FrameNum" when the counter value is 0.
 *             After the SS is inactive, the RX frame counter stops.
 *             When using tri-line half-duplex transfer, "FrameNum" cannot be set to 255.
 *
 * @param[in]  SpiId: Select the SPI id.
 * @param[in]  FrameNum: data frame number.
 *             - 0: No frame will be received and no data will be pushed into RX FIFO.
 *             - 255: the field has no effect to frame transfer and the transfer starts or stops
 *                    according to transmit data frame number.
 *             - 1-254: the transfer stops until the RX frame counter value equals to 0
 *                      if the RX FIFO is not empty.
 *
 * @return     None.
 *
 */
void Spi_SetRxDataFrameNum(const Spi_IdType SpiId, const uint8 FrameNum)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_TFNR.RX_FNUM = FrameNum;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Select data input and output pin, mux data input/output to TXD/RXD.
 *        This API can only be called when the SPI device is disabled.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] PinSel: data input and output pin
 *              - SPI_RXD_TXD: data input from RXD and output to TXD
 *              - SPI_TXD_RXD: data input from TXD and output to RXD
 *              - SPI_RXD_RXD: data input from RXD and output to RXD
 *              - SPI_TXD_TXD: data input from TXD and output to TXD
 *
 * @return None.
 */
void Spi_ConfigDataPinSelect(const Spi_IdType SpiId, const Spi_PinSelectType PinSel)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR0.PINSEL = (uint32)PinSel;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Configure SS line polarity.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] Slave: Select target SS line.
 *          - SPI_SS_PCS0
 *          - SPI_SS_PCS1
 *          - SPI_SS_PCS2: only valid for SPI0 and SPI1, invalid for SPI2 - SPI5
 *          - SPI_SS_PCS3: only valid for SPI0 and SPI1, invalid for SPI2 - SPI5
 * @param[in] PcsPolarity: SS line polarity select
 *          - SPI_PCS_ACTIVE_LOW: Active state of SS line is low
 *          - SPI_PCS_ACTIVE_HIGH: Active state of SS line is high
 *
 * @return None.
 */
void Spi_ConfigPcsPolarity(const Spi_IdType SpiId, const Spi_SelectSlaveType Slave,
                           const Spi_PcsPolarType PcsPolarity)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    if (SPI_PCS_ACTIVE_LOW == PcsPolarity)
    {
        SpiBfPtr->SPI_CTRLR0.PCSPOL = (uint32)SpiBfPtr->SPI_CTRLR0.PCSPOL & (~(uint32)Slave);
    }
    else
    {
        SpiBfPtr->SPI_CTRLR0.PCSPOL = (uint32)SpiBfPtr->SPI_CTRLR0.PCSPOL | (uint32)Slave;
    }

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Select the frame data mode. This API can only be called when the SPI device is disabled.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] FrameDataMode: the frame data mode
 *              - SPI_MODE_TYPICAL: typical mode
 *              - SPI_MODE_FLEXIBLE: flexible mode
 *
 * @return    None.
 */
void Spi_ConfigFrameDataMode(const Spi_IdType SpiId, const Spi_FrameDataModeType FrameDataMode)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR0.FRF = (uint32)FrameDataMode;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Enable or disable TXD line enter tri-state after frame transfer
 *        This API can only be called when the SPI device is disabled.
 *        This API only effects master typical mode and slave mode, because "TriStateEn" is
 *        designated on each transmission in flexible mode.
 *
 * @param[in] SpiId: Select the SPI id.
 * @param[in] TriStateEn: tri-state control
 *              - COMMON_ENABLE: enter tri-state after frame transfer
 *              - COMMON_DISABLE: output controlled by push-pull logic after frame transfer
 *
 * @return    None.
 */
void Spi_EnableTxdTriState(const Spi_IdType SpiId, const Common_ControlStateType TriStateEn)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR1.TRI_TXD = (uint32)TriStateEn;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Enable or disable continuous transferring several frames without SS line inactive.
 *        This API can only be called when the SPI device is disabled.
 *        This API only effects master typical mode and slave mode, because "ContinueEn" is
 *        designated on each transmission in flexible mode.
 *
 * @param[in]  SpiId: Select the SPI id.
 * @param[in]  ContinueEn: continue mode control
 *                  - COMMON_ENABLE: SS line is active between frames for master/slave device.
 *                  - COMMON_DISABLE: SS line is toggled between frames for master/slave device.
 * @return     None.
 *
 */
void Spi_EnableContinueMode(const Spi_IdType SpiId, const Common_ControlStateType ContinueEn)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR1.CONTI_MODE = (uint32)ContinueEn;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Configure baudrate and sample point calibration, only valid in master mode.
 *        This API can only be called when the SPI device is disabled.
 *
 * @param[in] SpiId: Select the SPI id.
 * @param[in] CalibrationMethod: select calibration method for master device
 *       - SPI_CALIBRATION_DISABLED: no calibration
 *       - SPI_CALIBRATION_FREE: free calibration.
 *       - SPI_CALIBRATION_DEFINED: defined calibration
 *
 * @return  None.
 *
 */
void Spi_ConfigCalibration(const Spi_IdType                SpiId,
                           const Spi_CalibrationMethodType CalibrationMethod)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    switch (CalibrationMethod)
    {
        case SPI_CALIBRATION_DISABLED:
            SpiBfPtr->SPI_CTRLR1.CALIB_EN = 0U;
            break;
        case SPI_CALIBRATION_FREE:
            SpiBfPtr->SPI_CTRLR1.CALIB_EN = 1U;
            SpiBfPtr->SPI_CTRLR1.CALIB_SEL = 0U;
            break;
        case SPI_CALIBRATION_DEFINED:
            SpiBfPtr->SPI_CTRLR1.CALIB_EN = 1U;
            SpiBfPtr->SPI_CTRLR1.CALIB_SEL = 1U;
            break;
        default:
            /* do nothing */
            break;
    }

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Enable or disable the continuous SCK output function even if SS line is inactive.
 *             For some special applications, the data frames are transferred during the SS is
 * active and the slave device uses the SCK clock to handle with data frames. This API can only be
 * called when the SPI device is disabled.
 * @param[in]  SpiId: Select the SPI id.
 * @param[in]  ContinueSckEn: continuous SCK output function control
 *                  - COMMON_ENABLE: Enable the continuous SCK output function.
 *                  - COMMON_DISABLE: Disable the continuous SCK output function.
 *
 * @return     None.
 */
void Spi_EnableContinuousSck(const Spi_IdType SpiId, const Common_ControlStateType ContinueSckEn)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR1.CONTI_SCK = (uint32)ContinueSckEn;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief Enable or disable trigger output to the TMU module when Tx/Rx frame transfer done.
 * @param[in] SpiId: Select the SPI id.
 * @param[in] Trigger: trigger source to enable
 *              - SPI_TRIGGER_DISABLED: No Tx or Rx trigger output
 *              - SPI_TRIGGER_TX: Tx trigger output when the frame is transmitted completely
 *              - SPI_TRIGGER_RX: Rx trigger output when the frame is received completely
 *              - SPI_TRIGGER_TXRX: both Tx and Rx trigger output
 *
 * @return    None.
 */
void Spi_ConfigTrigger(const Spi_IdType SpiId, const Spi_TriggerType Trigger)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR1.TRIGEN = (uint32)Trigger;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Select external master capture clock source to sample the Rxd line data bit.
 *             Note that clock source(SCK) is not changed, this API only changes sample clock
 * source. This is usually called if the IO delay the master device is unacceptable. For more
 * detailed information, please refer to reference manual. This API can only be called when the SPI
 * device is disabled.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  ExtSampleEn: External sample source control.
 *              - COMMON_ENABLE: Select external SCK(pad SCK) to capture the RXD line data bit.
 *              - COMMON_DISABLE: Select internal SCK to capture the RXD line data bit.
 *
 * @return     None.
 *
 */
void Spi_SelectExternalSampleSource(const Spi_IdType              SpiId,
                                    const Common_ControlStateType ExtSampleEn)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR1.CLKSRC = (uint32)ExtSampleEn;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Configure delay time parameters. For specific delay times, please refer to the RM.
 *             All delay counter is in unit of pre-scaled function clock period by "Prescaler".
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  DlyConfig: Pointer to array of delay time configuration structures.
 *                        NULL_PTR is invalid.
 * @param[in]  DlyNumber: Length of array DlyConfig, should <= 4. Recommend to be same as AttNumber.
 *
 * @return     None.
 *
 */
void Spi_ConfigDelayTime(const Spi_IdType SpiId, const Spi_DlyConfigType DlyConfig[],
                         const uint32 DlyNumber)
{
    boolean         GlobalUnlockResult;
    uint32          DlyIndex;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);
    COMMON_ASSERT(NULL_PTR != DlyConfig);
    COMMON_ASSERT(DlyNumber <= SPI_MAX_ATT_DLY_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    for (DlyIndex = 0U; DlyIndex < DlyNumber; DlyIndex++)
    {
        SpiBfPtr->SPI_DLY_AND_ATT[DlyIndex].SPI_TXDLYR.SS2CK = DlyConfig[DlyIndex].Ss2CkDelay;
        SpiBfPtr->SPI_DLY_AND_ATT[DlyIndex].SPI_TXDLYR.CK2SS = DlyConfig[DlyIndex].Ck2SsDelay;
        SpiBfPtr->SPI_DLY_AND_ATT[DlyIndex].SPI_TXDLYR.CK2CK = DlyConfig[DlyIndex].Ck2CkDelay;
        SpiBfPtr->SPI_DLY_AND_ATT[DlyIndex].SPI_TXDLYR.SS2SS = DlyConfig[DlyIndex].Ss2SsDelay;
    }

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Send data in master typical mode or slave mode.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  Data:  The data to be send.
 *
 * @return     None.
 *
 */
void Spi_SendData(const Spi_IdType SpiId, const uint32 Data)
{
    Reg_Spi_WType *SpiWPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiWPtr = Spi_RegWPtr[SpiId];

    /* Send data */
    SpiWPtr->SPI_TDR = Data;
}

/**
 * @brief      Send data in master flexible mode.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  Data:  The data to be send.
 * @param[in]  Cmd:   Flexible mode command.
 *
 * @return     None.
 *
 */
void Spi_SendFlexibleData(const Spi_IdType SpiId, const uint16 Data,
                          const Spi_FlexibleCmdType *const Cmd)
{
    uint32         RegVal = (uint32)Data;
    Reg_Spi_WType *SpiWPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);
    COMMON_ASSERT(NULL_PTR != Cmd);

    SpiWPtr = Spi_RegWPtr[SpiId];

    RegVal |= ((uint32)Cmd->ContinueMode << SPI_FLEX_CONT_SHIFT);
    RegVal |= ((uint32)Cmd->TriState << SPI_FLEX_TRISTATE_SHIFT);
    RegVal |= ((uint32)Cmd->AttDlySelect << SPI_FLEX_CMDSEL_SHIFT);

    /* Send data */
    SpiWPtr->SPI_TDR = RegVal;
}

/**
 * @brief      Configure Receive Data (rxd) Sample Delay. Note that the sample delay function does
 *             not work when pad SCLK works as capture clock(CLKSRC=1).
 *             This API can only be called when the SPI device is disabled.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  DelayTime: Value represents number of function cycles delayed on the sample
 *             of the rxd signal. There is no delay for capturing edge when DelayTime is zero.
 *             The maximum value of DelayTime should not be larger than half of selected baud_rate
 *             period, otherwise the captured data is the next SCK driving edge data.
 *
 * @return     None.
 *
 */
void Spi_ConfigRxdSampleDelay(const Spi_IdType SpiId, const uint32 DelayTime)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);
    COMMON_ASSERT(DelayTime <= SPI_MAX_SAMPLE_DELAY_TIME);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR1.SAMPLE_POINT = (uint32)DelayTime;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Receive data.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     uint32: The received data.
 *
 */
uint32 Spi_ReceiveData(const Spi_IdType SpiId)
{
    const Reg_Spi_WType *SpiWPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiWPtr = Spi_RegWPtr[SpiId];

    return ((uint32)SpiWPtr->SPI_RDR);
}

/**
 * @brief      Get transmit FIFO level.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     uint32: The number of valid data entries in the transmit FIFO memory.
 *
 */
uint32 Spi_GetTxFifoLevel(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    return (uint32)(SpiBfPtr->SPI_FTLR.TX_FIFO_COUNT);
}

/**
 * @brief      Get receive FIFO level.
 *
 * @param[in]  SpiId:  Select the SPI id.
 *
 * @return     uint32: The number of valid data entries in the receive FIFO memory.
 *
 */
uint32 Spi_GetRxFifoLevel(const Spi_IdType SpiId)
{
    const Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    return (uint32)(SpiBfPtr->SPI_FTLR.RX_FIFO_COUNT);
}

/**
 * @brief      Reset transmit FIFO.
 *
 * @param[in]  SpiId: Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_ResetTxFifo(const Spi_IdType SpiId)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR0.TXFCLR = 1U;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Reset receive FIFO.
 *
 * @param[in]  SpiId: Select the SPI id.
 *
 * @return     None.
 *
 */
void Spi_ResetRxFifo(const Spi_IdType SpiId)
{
    boolean         GlobalUnlockResult;
    Reg_Spi_BfType *SpiBfPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiBfPtr = Spi_RegBfPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiBfPtr->SPI_CTRLR0.RXFCLR = 1U;

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Check whether status flag is set or not for given status type.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  Status:  Specified status type. SPI_STATUS_ALL is invalid.
 *             - SPI_STATUS_BUSY
 *             - SPI_STATUS_TXF
 *             - SPI_STATUS_TXE
 *             - SPI_STATUS_RXE
 *             - SPI_STATUS_RXF
 *             - SPI_STATUS_EOJ
 *             - SPI_STATUS_TXO
 *             - SPI_STATUS_TXU
 *             - SPI_STATUS_RXO
 *             - SPI_STATUS_RXU
 *             - SPI_STATUS_SS_ERR
 *             - SPI_STATUS_TX_AEMPTY
 *             - SPI_STATUS_RX_AFULL
 *             - SPI_STATUS_CALIBDONE
 *             - SPI_STATUS_FRAME_TXERR
 *             - SPI_STATUS_CALIB_ERR
 *
 * @return     Common_FlagStatusType: The state value of SPI Status register.
 * @retval     COMMON_SET
 * @retval     COMMON_RESET
 *
 */
Common_FlagStatusType Spi_GetStatus(const Spi_IdType SpiId, const Spi_StatusType Status)
{
    const Reg_Spi_WType *SpiWPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);
    COMMON_ASSERT((uint32)Status < (uint32)SPI_STATUS_ALL);

    SpiWPtr = Spi_RegWPtr[SpiId];

    return (((SpiWPtr->SPI_SR) & ((uint32)1U << (uint32)Status)) != 0U) ? (COMMON_SET)
                                                                        : (COMMON_RESET);
}

/**
 * @brief      Mask/Unmask specified  interrupt type.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  IntType:  Specified interrupt type.
 *             - SPI_INT_TXAE
 *             - SPI_INT_RXAF
 *             - SPI_INT_TXO
 *             - SPI_INT_RXU
 *             - SPI_INT_ERR
 *             - SPI_INT_EOJ
 *             - SPI_INT_ALL
 * @param[in]  IntMask:  Interrupt mask/unmask type.
 *             - COMMON_UNMASK: Enable interrupt.
 *             - COMMON_MASK: Disable interrupt.
 *
 * @return     None.
 *
 */
void Spi_SetIntMask(const Spi_IdType SpiId, const Spi_IntType IntType,
                    const Common_IntMaskType IntMask)
{
    boolean        GlobalUnlockResult;
    Reg_Spi_WType *SpiWPtr;
    const uint32   Spi_IntMaskTable[(uint32)SPI_INT_ALL + 1U] = {
        0x00000001U, /*!< Transmit FIFO almost empty interrupt */
        0x00000002U, /*!< Receive FIFO almost full interrupt */
        0x00000004U, /*!< Transmit FIFO overflow interrupt */
        0x00000008U, /*!< Receive FIFO underflow interrupt */
        0x00000010U, /*!< Error interrupt(TXU/RXO/SS_ERR/FRAME_TXERR) */
        0x00000020U, /*!< End of job interrupt */
        0x0000003FU  /*!< All the interrupts */
    };

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);
    COMMON_ASSERT((uint32)IntType <= (uint32)SPI_INT_ALL);

    SpiWPtr = Spi_RegWPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    if (COMMON_MASK == IntMask)
    {
        SpiWPtr->SPI_IER &= (~Spi_IntMaskTable[IntType]);
    }
    else
    {
        SpiWPtr->SPI_IER |= Spi_IntMaskTable[IntType];
    }

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      Clear status flags, including clearable interrupt flags and non-interrupt flags.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  StatusType:  Specified status flag type.
 *             - SPI_STATUS_EOJ
 *             - SPI_STATUS_TXO
 *             - SPI_STATUS_TXU
 *             - SPI_STATUS_RXO
 *             - SPI_STATUS_RXU
 *             - SPI_STATUS_SS_ERR
 *             - SPI_STATUS_CALIBDONE
 *             - SPI_STATUS_FRAME_TXERR
 *             - SPI_STATUS_ALL
 *
 * @return     None.
 *
 * @note        The status flags that are not listed in the parameter "StatusType" are controlled
 *             by hardware automatically. So these types are invalid for parameter "StatusType".
 *             SPI_STATUS_ALL here means all interrupt flags except invalid ones.
 */
void Spi_ClearStatus(const Spi_IdType SpiId, const Spi_StatusType StatusType)
{
    boolean        GlobalUnlockResult;
    Reg_Spi_WType *SpiWPtr;

    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    SpiWPtr = Spi_RegWPtr[SpiId];

    GlobalUnlockResult = Spi_UnlockRegAccess(SpiId);

    SpiWPtr->SPI_ICR = Spi_StatusClearTable[StatusType];

    Spi_LockRegAccess(SpiId, GlobalUnlockResult);
}

/**
 * @brief      install call back function.
 *
 * @param[in]  SpiId:  Select the SPI id.
 * @param[in]  IntType:  Select the interrupt. SPI_INT_ALL is invalid.
 * @param[in]  CbFun:  Pointer to callback function.
 *
 * @return     None.
 *
 */
void Spi_InstallCallbackFunc(const Spi_IdType SpiId, const Spi_IntType IntType,
                             Isr_CbFuncType *const CbFun)
{
    COMMON_ASSERT((uint32)SpiId < SPI_INSTANCE_NUM);

    if (IntType < SPI_INT_ALL)
    {
        Spi_IsrCb[SpiId][IntType] = CbFun;
    }
    else
    {
        /* Do nothing */
    }
}

/** @} end of group Spi_Public_FunctionDefinition */

/** @} end of group SPI */

/** @} end of group Z20K148MS_Peripheral_Driver */
