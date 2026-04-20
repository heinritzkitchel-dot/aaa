/**
 * @file ecy_hsm_general_host_cfg.h
 ***********************************************************************************************
 * @brief CycurHSM HOST configuration file
 * Header containing macros used in the host driver
 *
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2020 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

#ifndef ECY_HSM_GENERAL_HOST_CFG_H
#define ECY_HSM_GENERAL_HOST_CFG_H

#include "ecy_hsm_csai_vms_pub_data.h"

/* Default Qualified value : ecy_hsm_QUICK_ROUTE = ENABLED */
#ifndef ecy_hsm_QUICK_ROUTE
    /**
     * Enable / disable QuickRoute operations
     */
    #define ecy_hsm_QUICK_ROUTE                                     (ENABLED)
#endif

/**
 * The macro is by default set to ECY_HSM_VMS_FS_HOST_NO_WAIT_MODE whose value comes from the VMS configuration.
 *  This can be changed by user to set appropriate bridge mode
 */
#define ecy_hsm_CSAI_FS_NO_WAIT_MODE                          ECY_HSM_VMS_FS_HOST_NO_WAIT_MODE

/* NOTE : When ecy_HSM_STARTUP_DELAY is used as input for ecy_HSM_WaitForMode() API, the time scale resolution switch to microsecond/millisecond for this input timeout value
 * based on configuration is already handled in ecy_HSM_WaitForMode(), so ecy_HSM_STARTUP_DELAY need not be scaled again using ecy_hsm_COUNTER_VALUE_TIMEBASE here
 */

#define ecy_HSM_STARTUP_DELAY        (1000u)   /**< @deprecated: Number of milliseconds to wait for the HSM to start - only takes this long when booting with erased data EEPROM */

/* Default value described in the user guide is the qualified value and if it is changed from that
   then it must be qualified in the project side. */
# if(ECY_HSM_VMS_ARCH_FAMILY == ECY_HSM_VMS_ARCH_FAMILY_RH850)
/* @deprecated: Only required for backwards compatibility. */
#define ecy_HSM_PROXY_DELAY          (6u*ecy_hsm_COUNTER_VALUE_TIMEBASE)      /**< [$DD 1012] Number of milliseconds to wait for simple HSM functions [$Satisfies $ARCH 115]*/
# else
#define ecy_HSM_PROXY_DELAY          (5u*ecy_hsm_COUNTER_VALUE_TIMEBASE)      /**< [$DD 1214] Number of milliseconds to wait for simple HSM functions [$Satisfies $ARCH 115]*/
# endif /* if(ECY_HSM_VMS_ARCH_FAMILY == ECY_HSM_VMS_ARCH_FAMILY_RH850) */

/* Check for valid configurations of ecy_HSM_PROXY_DELAY in case ecy_hsm_USE_US_TIMEBASE is ENABLED.
 * NOTE : If other timing values are to be tested, remove the below warning but take note that its not qualified.
 */
#if (ecy_hsm_USE_US_TIMEBASE == ENABLED)
#  if (   ((ECY_HSM_VMS_ARCH_FAMILY == ECY_HSM_VMS_ARCH_FAMILY_RH850) && (ecy_HSM_PROXY_DELAY != 6000)) \
       || ((ECY_HSM_VMS_ARCH_FAMILY != ECY_HSM_VMS_ARCH_FAMILY_RH850) && (ecy_HSM_PROXY_DELAY != 5000)) )

     /* PRQA S 3115 1 */ /*< Deviation: rule_20.13_3115 */
#    warning  not configured with the default value as suggested by vendors
#  endif
#endif

/* Below mentioned definitions are required only when ecy_hsm_CSAI_FS_NO_WAIT_MODE == ENABLED */
#if (ecy_hsm_CSAI_FS_NO_WAIT_MODE == ENABLED)
#if (ecy_hsm_USE_US_TIMEBASE == ENABLED)
    #ifndef ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION_DELAY
        /**
        ** The host driver will wait the configured ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION_DELAY in microsecond(us) before returning ecy_hsm_CSAI_FC_BUSY if ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION is enabled.
        */
        #define ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION_DELAY   120u
    #endif
    #ifndef ecy_hsm_NOWAIT_MODE_TRANSMIT_CHECK_DELAY
        /**
        * Number of us to wait to get transmission buffer
        */
        #define ecy_hsm_NOWAIT_MODE_TRANSMIT_CHECK_DELAY              120u    /* Number of us to wait to get transmission buffer */
    #endif
#else
    /* Waitloop in Milliseconds will lead in a task timeout!*/
    #ifndef ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION_DELAY
        /**
         *The host driver will wait the configured ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION_DELAY in millisecond(ms) before returning ecy_hsm_CSAI_FC_BUSY if ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION is enabled.
         */
        #define ecy_hsm_NOWAIT_MODE_WAIT_WHEN_IN_TRANSMISSION_DELAY   2u
    #endif
    #ifndef ecy_hsm_NOWAIT_MODE_TRANSMIT_CHECK_DELAY
        /**
         * Number of us to wait to get transmission buffer
         */
        #define ecy_hsm_NOWAIT_MODE_TRANSMIT_CHECK_DELAY              2u      /* Number of ms to wait to get transmission buffer */
    #endif
#endif /* (ecy_hsm_USE_US_TIMEBASE == ENABLED) */
#endif /* #if (ecy_hsm_CSAI_FS_NO_WAIT_MODE == ENABLED) */
#endif /* ECY_HSM_GENERAL_HOST_CFG_H */

