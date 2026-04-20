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
 * @brief Read and set Lifecycle applet interface
 */

#ifndef ECY_HSM_APPLET_LIFECYCLE_H
#define ECY_HSM_APPLET_LIFECYCLE_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ecy_hsm_applet.h"
#include "ecy_hsm_csai_lifecycle.h"
#include "ecy_hsm_service.h"

/**
 * @addtogroup APPLET_IMPL
 * @{
 */

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
typedef enum ecy_hsm_Applet_Lifecycle_StateT
{
    ecy_hsm_APPLET_LIFECYCLE_READ_STATE_E,        //!< lifecycle state<
    ecy_hsm_APPLET_LIFECYCLE_UPDATE_STATE_E,      //!< lifecycle update request
    ecy_hsm_APPLET_LIFECYCLE_NUMSTATES_E          //!< number of states
} ecy_hsm_Applet_Lifecycle_StateT;

typedef enum ecy_hsm_Lifecycle_StateT
{
    ecy_hsm_LIFECYCLE_STATE_INIT_E,       //!< lifecycle init
    ecy_hsm_LIFECYCLE_STATE_UPDATE_E,     //!< lifecycle update
    ecy_hsm_LIFECYCLE_STATE_FINAL_E,      //!< lifecycle final
    ecy_hsm_LIFECYCLE_STATE_CANCEL_E,     //!< lifecycle cancel
    /* This needs to be the final entry */
    ecy_hsm_LIFECYCLE_STATE_NUMSTATES_E    //!< number of states
} ecy_hsm_Lifecycle_StateT;

/**
 * Applet parameter data for lifecycle applet
 */
typedef struct ecy_hsm_LifecycleParamT {
    uint32 nextState;      /**< next lifecycle state */
    uint32 *pCurState;     /**< current lifecycle state */
    uint32 *pHwState;      /**< current hardware state */
} ecy_hsm_LifecycleParamT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by ecy_hsm_APPLET_LIFECYCLE_READ_STATE_E
 */
#define APPLET_LIFECYCLE_READ_STATE_E ecy_hsm_APPLET_LIFECYCLE_READ_STATE_E
/**
 * @deprecated by ecy_hsm_APPLET_LIFECYCLE_UPDATE_STATE_E
 */
#define APPLET_LIFECYCLE_UPDATE_STATE_E ecy_hsm_APPLET_LIFECYCLE_UPDATE_STATE_E
/**
 * @deprecated by ecy_hsm_APPLET_LIFECYCLE_NUMSTATES_E
 */
#define APPLET_LIFECYCLE_NUMSTATES_E ecy_hsm_APPLET_LIFECYCLE_NUMSTATES_E
/**
 * @deprecated by ecy_hsm_LIFECYCLE_STATE_INIT_E
 */
#define LIFECYCLE_STATE_INIT_E ecy_hsm_LIFECYCLE_STATE_INIT_E
/**
 * @deprecated by ecy_hsm_LIFECYCLE_STATE_UPDATE_E
 */
#define LIFECYCLE_STATE_UPDATE_E ecy_hsm_LIFECYCLE_STATE_UPDATE_E
/**
 * @deprecated by ecy_hsm_LIFECYCLE_STATE_FINAL_E
 */
#define LIFECYCLE_STATE_FINAL_E ecy_hsm_LIFECYCLE_STATE_FINAL_E
/**
 * @deprecated by ecy_hsm_LIFECYCLE_STATE_CANCEL_E
 */
#define LIFECYCLE_STATE_CANCEL_E ecy_hsm_LIFECYCLE_STATE_CANCEL_E
/**
 * @deprecated by ecy_hsm_LIFECYCLE_STATE_NUMSTATES_E
 */
#define LIFECYCLE_STATE_NUMSTATES_E ecy_hsm_LIFECYCLE_STATE_NUMSTATES_E
/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by ecy_hsm_Applet_Lifecycle_StateT
 */
#define Applet_Lifecycle_StateT ecy_hsm_Applet_Lifecycle_StateT
/**
 * @deprecated by ecy_hsm_Lifecycle_StateT
 */
#define Lifecycle_StateT ecy_hsm_Lifecycle_StateT
/**
 * @deprecated by ecy_hsm_LifecycleParamT
 */
#define HSM_LifecycleParamT ecy_hsm_LifecycleParamT
/**
 * Applet context data for lifecycle applet
 * @ingroup APPLET_CONTEXT
 */
typedef HSM_LifecycleParamT   Applet_LifecycleCtx_tst;

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief LIFECYCLE applet control structures
 */
extern const Applet_ts Applet_Lifecycle_HSM;

/**
 * @}
 */
#endif // _APPLET_LIFECYCLE_H_
