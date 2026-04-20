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

#ifndef ECY_HSM_APPLET_RNG_H
#define ECY_HSM_APPLET_RNG_H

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
 * @brief Possible states for rnging applet
 * @details
 * @section APPLET_RNG Random number generation applet
 *
 * @subsection APPLET_RNG_STATES Applet states
 *
 * @image html ./states_rng.png "State diagram of applet: rng" width=15cm
 * @image rtf  ./states_rng.png "State diagram of applet: Rng" width=15cm
 */
typedef enum ecy_hsm_Applet_Rng_StateT
{
    ecy_hsm_APPLET_RNG_FUNC_RANDOM_GENERATE,        //!< state for function random generate
    ecy_hsm_APPLET_RNG_FUNC_TRUE_RANDOM_GENERATE,   //!< state for function true random generate
    ecy_hsm_APPLET_RNG_FUNC_SEED_EXTEND,            //!< state for function seed extend
    /* This needs to be the final entry */
    ecy_hsm_APPLET_RNG_NUMSTATES    //!< number of states
} ecy_hsm_Applet_Rng_StateT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by ecy_hsm_APPLET_RNG_FUNC_RANDOM_GENERATE
 */
#define APPLET_RNG_FUNC_RANDOM_GENERATE ecy_hsm_APPLET_RNG_FUNC_RANDOM_GENERATE
/**
 * @deprecated by ecy_hsm_APPLET_RNG_FUNC_TRUE_RANDOM_GENERATE
 */
#define APPLET_RNG_FUNC_TRUE_RANDOM_GENERATE ecy_hsm_APPLET_RNG_FUNC_TRUE_RANDOM_GENERATE
/**
 * @deprecated by ecy_hsm_APPLET_RNG_FUNC_SEED_EXTEND
 */
#define APPLET_RNG_FUNC_SEED_EXTEND ecy_hsm_APPLET_RNG_FUNC_SEED_EXTEND
/**
 * @deprecated by ecy_hsm_APPLET_RNG_NUMSTATES
 */
#define APPLET_RNG_NUMSTATES ecy_hsm_APPLET_RNG_NUMSTATES

/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by ecy_hsm_Applet_Rng_StateT
 */
#define Applet_Rng_StateT ecy_hsm_Applet_Rng_StateT

/**
 * Applet context data for RNG testing applet
 * @ingroup APPLET_CONTEXT
 */
typedef HSM_RngParamT Applet_RngCtx_tst;

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief RNG applet control structures
 */
extern const Applet_ts Applet_Rng_HSM;

/**
 * @}
 */
#endif // ECY_HSM_APPLET_RNG_H
