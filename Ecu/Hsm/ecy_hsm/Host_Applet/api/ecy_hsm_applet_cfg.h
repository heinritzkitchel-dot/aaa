/* Int Hint : New file created in Guam */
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
 ***********************************************************************************************
 * @brief Applet configuration interface
 * @details Interface for applet manager to:
 * - register a list of applets based on configuration
 * - select specified applet control data from this list
 *

 **********************************************************************************************/

#ifndef ECY_HSM_APPLET_CFG_H
#define ECY_HSM_APPLET_CFG_H

/*
 * Includes
 */

#include "ecy_hsm_applet.h"

/**
 * @addtogroup APPLET_CONFIG
 * @{
 */
/*
 * type definitions
 */

/*
 * macros / defines
 */

/*
 * external declarations
 */
/**
 * [$DD 1030]
 * @brief Indexed List of all registered applets
 * [$Satisfies $ARCH 246]
 *
 * This list contains a slot for each known applet in @ref Applet_Id.
 * If an applet is NOT registered, the corresponding slot contains a @c NULL_PTR.
 * @see Applet_Id
 */
extern Applet_ts const * const ecy_hsm_AppletList_cas[APPLET_ID_MAXNUM_APPLETS];

/*
 * function prototypes & inlines
 */

/** @} */

#endif /* ECY_HSM_APPLET_CFG_H */
