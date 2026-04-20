/* Int Hint : File from cycurHSM at : hsm_host\hsm_proxy\tc27x\hsm_proxy_mcal.c*/
/* $Id$ */
/**
 * @file
 ***********************************************************************************************
 * @brief Functions and data structures for the host communication with the HSM Bridge Registers
 *

 ***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

#include "ecy_hsm_host_mcal.h"
/* To avoid the Guam specific file includes*/
#if defined(GUAM)
#include "ecy_hsm_general.h"
#else
#include "ecy_hsm_general_pubcfg.h"
#endif
#include "ecy_hsm_ipcdrv.h"

ecy_hsm_Csai_ErrorT ecy_hsm_HsmMCAL_ClockConfigure( uint32 divider )
{
    ecy_hsm_Csai_ErrorT errorCode = ecy_hsm_CSAI_SUCCESS;

    ecy_hsm_IpcDrv_SetStatus( ALL_FLAGS_ON, divider );

    /* Write the required divider value into the HT2HSM status register */
    /* 0 means /1, 1 means /2, 2 means /4   */
    if( (divider == 1UL) || (divider == 2UL) || (divider == 4UL) )
    {
        /* Request the HSM to update its divider, flags bits can only be set, not cleared    */
        ecy_hsm_IpcDrv_SendEvents( HT2HSMF_CLOCK_CONFIG );
    }
    else
    {
        errorCode = ecy_hsm_CSAI_ERR_INVALID_PARAM;
    }
    return (errorCode);
}
