/* Int Hint : New file created in Guam*/
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Copyright (c) ESCRYPT GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 **********************************************************************************************************************
</BASDKey>*/

/**
 * @file
 * @brief Rnging applet interface
 */

#ifndef ECY_HSM_APPLET_DH_H
#define ECY_HSM_APPLET_DH_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ecy_hsm_applet.h"

/**
 * @addtogroup APPLET_IMPL
 * @{
 */
/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
/**
 * @brief Possible states for ECC-DHing applet
 * @details
 * @section APPLET_DH ECC-DH functions applet
 *
 * @subsection APPLET_DH_STATES Applet states
 *
 * @image html ./states_rng.png "State diagram of applet: rng" width=15cm
 * @image rtf  ./states_rng.png "State diagram of applet: Rng" width=15cm
 */
typedef enum ecy_hsm_Applet_EccDh_StateT
{
    ecy_hsm_APPLET_DH_FUNC_PUBLIC_KEY_GENERATE,   /**!< state for function ecy_hsm_Csai_DhPublicKeyGenerate */
    ecy_hsm_APPLET_DH_FUNC_SHARED_SECRET_COMPUTE, /**!< state for function ecy_hsm_Csai_DhSharedSecretCompute */
                                          /* This needs to be the final entry */
    ecy_hsm_APPLET_DH_NUMSTATES                   /**!< number of states */
} ecy_hsm_Applet_EccDh_StateT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_APPLET_DH_FUNC_PUBLIC_KEY_GENERATE
 */
#define APPLET_DH_FUNC_PUBLIC_KEY_GENERATE ecy_hsm_APPLET_DH_FUNC_PUBLIC_KEY_GENERATE
/**
 * @deprecated by @ref ecy_hsm_APPLET_DH_FUNC_SHARED_SECRET_COMPUTE
 */
#define APPLET_DH_FUNC_SHARED_SECRET_COMPUTE ecy_hsm_APPLET_DH_FUNC_SHARED_SECRET_COMPUTE
/**
 * @deprecated by @ref ecy_hsm_APPLET_DH_NUMSTATES
 */
#define APPLET_DH_NUMSTATES ecy_hsm_APPLET_DH_NUMSTATES
/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_Applet_EccDh_StateT
 */
#define Applet_EccDh_StateT ecy_hsm_Applet_EccDh_StateT

/**
 * Applet context data for DH testing applet
 * @ingroup APPLET_CONTEXT
 */
typedef HSM_EccDhParamT Applet_EccDhCtx_tst;

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief DH applet control structures
 */
extern const Applet_ts Applet_EccDh_HSM;

/**
 * @}
 */
#endif // ECY_HSM_APPLET_DH_H
