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
 ***********************************************************************************************
 * @brief Applet manager implementation (HOST side)
 * @details Applet manager handles user job requests using applet controls
 *

 **********************************************************************************************/

#include "ecy_hsm_applet_manager.h"
#include "ecy_hsm_applet_cfg.h"
#include "ecy_hsm_proxy.h"
#include "ecy_hsm_sessions_params.h"

/*
 **********************************************************************************************************************
 * Function implementations
 **********************************************************************************************************************
 */
/* PRQA S 2889 3 */ /* Justification: Functions which have many error checks need to return immediately in case of an error */
/* PRQA S 3673 6 */ /* Justification: Function fits a generic interface, pointer to const not always feasible */
/* PRQA S 0759 3 */ /* Deviation: usage of union is appropriate here */
Applet_ReturnTypeT Applet_Function( Applet_SessionT           hSession,
                                    ecy_hsm_Csai_JobPriorityT priority,
                                    Applet_FunctionT          appFunc,
                                    uint32                    paramBlockSize,
                                    void *const               pParamBlock )
{
    Applet_ReturnTypeT result_st;
    Applet_JobHandleT  hJob = hSession;

    if(hSession >= CYCURHSM_SC_MAX_HOST_HSM_SESSIONS)
    {
        result_st.stJob = HSM_STATUS_COMPLETE;
        result_st.stError = ecy_hsm_CSAI_ERR_INVALID_HANDLE;
        return result_st;
    }

    result_st = Applet_GetOpStatus( hSession );

    /* if there is not a previous error, or if any previous error has already been acknowledged (=> status == IDLE) */
    if ((APPLET_SUCCESS  == (result_st.stError & ecy_hsm_CSAI_ERR_FLAG_ERROR)) ||
        (HSM_STATUS_IDLE ==  result_st.stJob))
    {
        // request HSM operation
        /* PRQA S 4342 2 */ /* <Deviation: conversion of uint8 to enum (uint32) does not affect functionality */
        result_st.stError = ecy_HSM_OpRequest_NoJobHandle( hSession,
                                                           priority,
                                                           appFunc.HSM_FuncId,
                                                           paramBlockSize,
                                                           pParamBlock,
                                                           &hJob );
    }
    else
    {
        // otherwise mark result as error from previous operation
        result_st.stError |= ecy_hsm_CSAI_ERR_FLAG_PREVIOUS_OP;
    }
    return result_st;
    /* PRQA S 6010 1 */ /* <Deviation: Early returns in case of error handling is accepted */
}

/* PRQA S 1503 2 */ /* Deviation: rule_2.1_1503_Proxy */
/* PRQA S 1505 1 */ /* <Deviation: This function is part of the HSM Applet API and can therefore not be declared static. */
Applet_ReturnTypeT Applet_GetOpStatus( Applet_SessionT  hSession )
{
    /* default return code */
    Applet_ReturnTypeT result_st = { HSM_STATUS_IDLE, APPLET_SUCCESS };

    result_st.stError = ecy_HSM_ReadOpStatus(hSession, &result_st.stJob, ecy_hsm_OPT_STAT_IDLE);

    return result_st;

}

