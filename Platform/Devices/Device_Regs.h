/**************************************************************************************************/
/**
 * @file      : device_regs.h
 * @brief     : Z20K148MS device file.
 *              - Platform: Z20K148MS
 * @version   : 1.0.0
 * @author    : Zhixin Semiconductor
 * @note      : None
 *
 * @copyright : Copyright (c) 2025-2026 Zhixin Semiconductor Ltd. All rights reserved.
 **************************************************************************************************/

#ifndef DEVICE_REGS_H
#define DEVICE_REGS_H

#if (defined(DEV_Z20K148MS))
    #include "Z20K148MS.h"
#elif (defined(DEV_Z20K146MS))
    #include "Z20K146MS.h"
#elif (defined(DEV_Z20K148MB))
    #include "Z20K148MB.h"
#elif (defined(DEV_Z20K146MB))
    #include "Z20K146MB.h"
#else
    #error "No valid device defined!"
#endif

#endif /* DEVICE_REGS_H */
