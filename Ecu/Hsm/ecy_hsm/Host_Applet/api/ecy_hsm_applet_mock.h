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
 *
 * @brief Mock testing applet interface
 */

#ifndef APPLET_MOCK_H
#define APPLET_MOCK_H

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
 * Applet context data for MOCK testing applet
 * @ingroup APPLET_CONTEXT
 */
typedef struct ecy_hsm_Applet_MockCtx_tst {
    /* public */
    void *pHostCtx;                             /**< [in]: pointer to host side context (for synchronisation) */
    uint8 expectedState_u8;                     /**< [in]: the expected state */
    uint8 allowedFunc_u8;                       /**< [in]: the function the call is allowed for */
    uint32 isInitializeFunc_b;                  /**< [in]: is this a initialize call */
    uint32 isDestroyFunc_b;                     /**< [in]: is this a destroy call */
    uint16 initializeResult_u16;                /**< [in]: result of initialize */
    Applet_ReturnTypeT executeCheckResult_st;   /**< [in]: result of execute check */
    Applet_ReturnTypeT executeResult_st;        /**< [in]: result of execute */
    uint32 initializeCallCount_u32;             /**< [in][out]: increment counter for initialize calls */
    uint32 executeCheckCallCount_u32;           /**< [in][out]: execute check call counter */
    uint32 executeCallCount_u32;                /**< [in][out]: execute call counter */
    uint32 isValidFunctionCallCount_u32;        /**< [in][out]: is valid function call counter */
    uint32 destroyCallCount_u32;                /**< [in][out]: destroy call counter */
} ecy_hsm_Applet_MockCtx_tst;

/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by ecy_hsm_Applet_MockCtx_tst
 */
#define Applet_MockCtx_tst ecy_hsm_Applet_MockCtx_tst

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/** MOCK applet control structures */
extern const Applet_ts Applet_Mock_HSM;

/** @} */ // APPLET_IMPL

#endif // APPLET_MOCK_H
