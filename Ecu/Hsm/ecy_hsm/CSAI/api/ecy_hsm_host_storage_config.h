/**
 * @file ecy_hsm_host_storage_config.h
 ***********************************************************************************************
 * @brief Configuration file for the CycurHSM host storage service.
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2019 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/**
 * @addtogroup GROUP_HSM_HOST_STORAGE_API
 * @{
 */

#ifndef HSM_HOST_STORAGE_CACHE_IMAGE_SECTIONS
    /** Host storage configuration macro for the number of cache image sections */
    #define HSM_HOST_STORAGE_CACHE_IMAGE_SECTIONS           40U
#endif

#ifndef HSM_HOST_STORAGE_CACHE_BYTES_PER_SECTION
    /** Host storage configuration macro for the number of bytes per cache image section */
    #define HSM_HOST_STORAGE_CACHE_BYTES_PER_SECTION        256U
#endif

/**
 * @}
 */
