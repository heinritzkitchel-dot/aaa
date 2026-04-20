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

/**********************************************************************************************************************
 * @file
 * Applet configuration framework for HOST
 *********************************************************************************************************************/
/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "ecy_hsm_applet_cfg.h"

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
 */

/* Indexed List of all registered applets */
Applet_ts const * const ecy_hsm_AppletList_cas[APPLET_ID_MAXNUM_APPLETS] =
{
     // no host applets
     NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR // 5
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR // 10
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR // 15
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR // 20
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR // 25
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR
    ,NULL_PTR // 30
    ,NULL_PTR
    ,NULL_PTR
};
