/**
 * @file ecy_hsm_host_storage_internal.h
 ***********************************************************************************************
 * @brief This header file helper functions for internal use only on the host side implementation
 *        of CycurHSM.
 *
 * @remarks The types and functions declared here are not intended for the public API, but are
 *          required by to support the functionality of this module
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2019 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

#ifndef ECY_HSM_HOST_STORAGE_INTERNAL_H
#define ECY_HSM_HOST_STORAGE_INTERNAL_H

/**
 * @addtogroup GROUP_HSM_HOST_STORAGE_INTERNAL
 * @{
 */

/* *** includes *******************************************************************************/
#include "Std_Types.h"
#include "ecy_hsm_csai.h"
#include "ecy_hsm_service.h"
#include "ecy_hsm_host_storage_config.h"

/* *** defines ********************************************************************************/
#if defined(GUAM)
extern boolean HSM_HostStorage_InitTriggered;
extern uint8 HSM_HostStorage_sectionInitStatus[HSM_HOST_STORAGE_CACHE_IMAGE_SECTIONS];
#endif

/* *** function prototypes ********************************************************************/

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */
/**
 * @brief Accessor function to get the address of the host storage cache within shared memory.
 *
 * @return      volatile* ecy_hsm_HostStorage_GetCachePtr       Pointer to the host storage cache
 */
volatile HSM_HostStorageCacheT* ecy_hsm_HostStorage_GetCachePtr(void);

/* *INDENT-OFF* */
#ifdef __cplusplus
    } /* extern "C" */
#endif
/* *INDENT-ON* */

/**
 * @}
 */
#endif /* Multiple inclusion lock  */
