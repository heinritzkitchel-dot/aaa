/**
 * @file
 ***********************************************************************************************
 * @brief This header file defines CycurHSM system constants for the core application.
 * CycurHSM System Constants.
 *

 ***********************************************************************************************
 * @copyright                     Copyright (c) 2019 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

#ifndef ECY_HSM_SESSIONS_PARAMS_CORE_H
#define ECY_HSM_SESSIONS_PARAMS_CORE_H

/* *** includes *******************************************************************************/

#if defined(GUAM)
#include "ecy_hsm_general.h"
#else
#include "ecy_hsm_general_pubcfg.h"
#include "ecy_hsm_csai_vms_pub_data.h"
#endif


/**
 * @addtogroup GROUP_CYCURHSM_SYSTEM_CONSTANTS
 * @{
 */

/* *** defines ********************************************************************************/

#if !defined(GUAM) || (BUILDING != HSM_BOOT_BUILD)
    /* Session parameters for external/delivery builds or internal/GUAM-specific Host and HSM Core builds */

    #ifndef CYCURHSM_SC_MAX_HOST_HSM_SESSIONS
        /** Define the maximum number of sessions that can be concurrently opened from the host to the HSM */
        #if ((ECY_HSM_VMS_FS_APPLET_SHE_CANCEL == ENABLED) && (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_IFX_TC3XX_TC3HX))
            #define ADDITIONAL_SHE_SESSION 1u
        #else
            #define ADDITIONAL_SHE_SESSION 0u
        #endif

        #if (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_IFX_TC2XX_TC23X)
            #define CYCURHSM_SC_MAX_HOST_HSM_SESSIONS                           (5u + ADDITIONAL_SHE_SESSION)
        #elif (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_POWER_MPC_MPC5748X)
            #define CYCURHSM_SC_MAX_HOST_HSM_SESSIONS                           (5u + ADDITIONAL_SHE_SESSION)
        /* The following targets can only accommodate VKMS with fewer sessions configured */
        #elif (((ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_POWER_SPC_SPC58EC84) /* Chorus4M */  \
             || (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_POWER_SPC_SPC58EG84) /* Chorus6M */  \
             || (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_IFX_TC2XX_TC27X)     /* TC27x    */  \
             || (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_RH850_V1_D3)         /* RH850_D3 */  \
             || (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_RH850_V2_D4)         /* RH850_D4 */  \
             || (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_RH850_V2_D5) )       /* RH850_D5 */  \
           && (ECY_HSM_VMS_FS_APPLETVKMS == ENABLED))
            #define CYCURHSM_SC_MAX_HOST_HSM_SESSIONS                           (5u + ADDITIONAL_SHE_SESSION)
        #else
            #define CYCURHSM_SC_MAX_HOST_HSM_SESSIONS                           (16u + ADDITIONAL_SHE_SESSION)
        #endif
    #endif /* #ifndef CYCURHSM_SC_MAX_HOST_HSM_SESSIONS */

    #ifndef CYCURHSM_SC_MAX_HSM_INTERNAL_SESSIONS
        /** Define the maximum number of sessions that can be concurrently opened from HSM internal applications    */
        /** @details The internal HSM sessions are numerically after the host sessions in the HSM_BridgePorts array */
        #define CYCURHSM_SC_MAX_HSM_INTERNAL_SESSIONS                           (1u)
    #endif /* #ifndef CYCURHSM_SC_MAX_HSM_INTERNAL_SESSIONS */

    #ifndef CYCURHSM_SC_MAX_SESSIONS
        /**
         * [$DD 1010]
         * Define the maximum number of sessions that can be concurrently opened in total
         * [$Satisfies $ARCH 322]
         **/
        #define CYCURHSM_SC_MAX_SESSIONS             (CYCURHSM_SC_MAX_HOST_HSM_SESSIONS + CYCURHSM_SC_MAX_HSM_INTERNAL_SESSIONS)
    #endif /* #ifndef CYCURHSM_SC_MAX_SESSIONS*/

    #ifndef CYCURHSM_SC_MAX_MSG_CHUNK_LENGTH
        /**
         * [$DD 1011]
         * Define the maximum number of bytes that can be processed in one chunk by the HSM.
         * [$Satisfies $ARCH 382]
         **/
        #if defined(CYCURHSM_PC_MAX_MSG_CHUNK_LENGTH)
            #define CYCURHSM_SC_MAX_MSG_CHUNK_LENGTH CYCURHSM_PC_MAX_MSG_CHUNK_LENGTH
        #else
            #define CYCURHSM_SC_MAX_MSG_CHUNK_LENGTH                            (32768u)
        #endif

    #endif /* #ifndef CYCURHSM_SC_MAX_MSG_CHUNK_LENGTH */

    /* The maximum number of host sessions in the bootloader mode as defined in "ecy_hsm_sessions_params_boot.h" */
#if (ECY_HSM_VMS_ARCH_TARGET == ECY_HSM_VMS_ARCH_TARGET_IFX_TC2XX_TC23X)
    /* The TC23x is a resource constrained target and a session reduction provides additional RAM for important boot features
     * such as boot cmac check, protections, and secure flashing. Due to the limited feature set, multisession usage is not required. */
    #define ECY_HSM_MAX_NUMBER_OF_HOST_HSM_SESSIONS_IN_BOOTLOADER_MODE                      1U
#else
    #define ECY_HSM_MAX_NUMBER_OF_HOST_HSM_SESSIONS_IN_BOOTLOADER_MODE                      2U
#endif

#else /* #if !defined(GUAM) || (BUILDING != HSM_BOOT_BUILD) */
    /* Session parameters for internal/GUAM-specific HSM bootloader builds */
    #error Wrong header file included. Use "ecy_hsm_sessions_params_boot.h" instead.
#endif

/* *** type declarations **********************************************************************/

/* *** global constants ***********************************************************************/

/* *** exported interfaces ********************************************************************/

/**
 * @}
 */

#endif /* ECY_HSM_SESSIONS_PARAMS_CORE_H */
