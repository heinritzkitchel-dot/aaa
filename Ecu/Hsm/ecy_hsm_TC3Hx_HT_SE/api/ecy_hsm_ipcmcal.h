/* Int Hint : New file created in Guam*/
/**
 * @file
 ***********************************************************************************************
 * @brief
 *  Inter processor communication mcal driver implementation for IFX devices (TC3xx)
 * [$Satisfies $ARCH 8][$Satisfies $ARCH 9]
 *
 * @details
 * Hardware specific routines to control communication between HSM and HOST controller, specific to
 * IFX devices (TC3xx)
 *
 **********************************************************************************************/
 /***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/
/*
 *************************************************************************************************
 * Includes
 *************************************************************************************************
 */
#ifndef ECY_HSM_IPCMCAL_H
#define ECY_HSM_IPCMCAL_H


/* To avoid the Guam specific file includes*/
#if defined(GUAM)
#include "arch.h"
#else
#include "ecy_hsm_general_pubcfg.h"
#endif
#include "ecy_hsm_ipcmcal_if.h"

/**
 * @addtogroup IPCMCAL
 * @{
 */
#define HOST_BRIDGE_RESET_VALUE      0x00UL

/*
 ******************************************************************************
 * Inline Implementations
 ******************************************************************************
 */

/*
 * If NOT stubbed by UTEST ...
 */
#ifndef TEST_IPC_MCAL_STUBBED

/*  [$Satisfies $DD 111] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE void ecy_hsm_IpcMcal_Initialize( void )
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        /* Disable HSM bridge interrupts */
        HOST_BRIDGE_HSM2HTIE = 0x00000000UL;

        /* HOST status is cleared */
        HOST_BRIDGE_HT2HSMS  = 0x00000000UL;

        /* All HSM-to-host events SHALL be acknowledged */
        HOST_BRIDGE_HSM2HTF = 0x00000000UL;
    }
}

/* [$Satisfies $DD 112] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE uint32 ecy_hsm_IpcMcal_GetIrqStates( void )
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        return HOST_BRIDGE_HSM2HTIE;
    }
    else
    {
        return HOST_BRIDGE_RESET_VALUE;
    }

}

/* [$Satisfies $DD 113] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE void ecy_hsm_IpcMcal_ConfigureIrqs(uint32 hsmEventMask, uint32 hsmEventValue)
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        HOST_BRIDGE_HSM2HTIE =  (HOST_BRIDGE_HSM2HTIE & ~hsmEventMask) | (hsmEventValue & hsmEventMask);
    }
}

/* [$Satisfies $DD 114] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE uint32 ecy_hsm_IpcMcal_GetHostEvents( void )
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        return HOST_BRIDGE_HT2HSMF;
    }
    else
    {
        return HOST_BRIDGE_RESET_VALUE;
    }

}

/* [$Satisfies $DD 116] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE uint32 ecy_hsm_IpcMcal_GetHsmEvents( void )
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        return HOST_BRIDGE_HSM2HTF;
    }
    else
    {
        return HOST_BRIDGE_RESET_VALUE;
    }

}

/* [$Satisfies $DD 118] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE uint32 ecy_hsm_IpcMcal_GetHostStatus( void )
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        return HOST_BRIDGE_HT2HSMS;
    }
    else
    {
        return HOST_BRIDGE_RESET_VALUE;
    }

}

/* [$Satisfies $DD 120] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE uint32 ecy_hsm_IpcMcal_GetHsmStatus( void )
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        return HOST_BRIDGE_HSM2HTS;
    }
    else
    {
        return HOST_BRIDGE_RESET_VALUE;
    }
}

/* [$Satisfies $DD 117] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE void ecy_hsm_IpcMcal_SendEvents(uint32 hsmEventMask)
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        HOST_BRIDGE_HT2HSMF = hsmEventMask;
    }
}

/* [$Satisfies $DD 115] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE void ecy_hsm_IpcMcal_AcknowledgeEvents(uint32 hostEventMask)
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        HOST_BRIDGE_HSM2HTF = hostEventMask;
    }
}

/* [$Satisfies $DD 119] */
/* PRQA S 1532 1 */ /*  non optimal reference of this function is tested and does not hinder functionality */
LOCAL_INLINE void ecy_hsm_IpcMcal_SetStatus(uint32 dataMask,uint32 dataValue)
{
    if( IS_HSM_BRIDGE_ACCESSIBLE() )
    {
        HOST_BRIDGE_HT2HSMS = (HOST_BRIDGE_HT2HSMS & ~dataMask) | (dataValue & dataMask);
    }
}

#endif /* TEST_IPC_MCAL_STUBBED */

/**
 * @}
 */

#endif /* ECY_HSM_IPCMCAL_H */
