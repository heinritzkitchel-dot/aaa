/*********************************************************************************************************************
*
* Description:     BLSM module implementation for Port FBL
* FileName:        BLSM_Main.c
* Company:         ETAS GmbH (www.etas.com)
*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Copyright ETAS GmbH 2019. All rights reserved, also regarding any disposal,
* exploitation, reproduction, editing, distribution, as well as in the event of applications
* for industrial property rights.
*
**********************************************************************************************************************
* History:
**********************************************************************************************************************
* Author        Date            Comment
**********************************************************************************************************************
UCN1HC          07/07/2019      modified
**********************************************************************************************************************/
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/

#include "BLSM.h"
#include "BLSM.h"
#include "ComM.h"
#include "CanSM_ComM.h"
#include "CanSM.h"
#include "Dcm_Cbk.h"
#include "FBL_BootM.h"
#include "Os_TimeServices.h"
#include "EcuMgt.h"
#include "Os.h"
#include "Ifx_Ssw_Infra.h"

/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
static Fbl_BLSM_CmpStateType Fbl_BLSM_CurrentState = FBL_BLSM_CMPSTATE_INIT;

static boolean FBL_BLSM_NvmReadAllEnd = FALSE;

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/

/***********************************************************************************************************************
 *  Fbl_BLSM_Init
 **********************************************************************************************************************/
/*! \brief       Initializes bootloader state machine component. This is also the entry main function.
 *  \details     
 **********************************************************************************************************************/
Fbl_BLSM_Init
{
    Fbl_BLSM_CurrentState = FBL_BLSM_CMPSTATE_STARTUP;
    /*  init list One */
    Fbl_BLSM_InitOne();
    /* Start Os */
    Os_Start();
    Fbl_BLSM_InitTwo();
    /* This fucntion never return */
    Os_MainFunction();
}
/***********************************************************************************************************************
 *  Fbl_BLSM_MainFunction
 **********************************************************************************************************************/
/*! \brief       The BLSM_MainFunction manage the state transaction of FBL system.
 *  \details     
 **********************************************************************************************************************/
void Fbl_BLSM_MainFunction(void)
{
	static Fbl_BLSM_CmpStateType Fbl_BLSM_PrevState    = FBL_BLSM_CMPSTATE_INIT;
	ComM_ModeType CurrComMode;
    switch (Fbl_BLSM_CurrentState)
    {
        case FBL_BLSM_CMPSTATE_STARTUP:
        {
            if (FBL_BLSM_CMPSTATE_INIT == Fbl_BLSM_PrevState)
            {
                /* Stay in current state */
                Fbl_BLSM_PrevState = FBL_BLSM_CMPSTATE_STARTUP;
                /*Initialize bootloader application*/
                Fbl_BLSM_Initialize_App();
            } else {/* do nothing */}
                    /* Get the current Com mode*/
            if(E_OK == CanSM_GetCurrentComMode(ComMConf_ComMChannel_ComMChannel_H2CB, &CurrComMode))
            {
                if((TRUE == FBL_BLSM_NvmReadAllEnd) && (COMM_NO_COMMUNICATION == CurrComMode))
                {
                    /* Once the NvM has been all read, we can initialise
                    the full communication and the DCM and go into the running
                    state */
                    //CanSM_RequestComMode(ComMConf_ComMChannel_ComMChannel_Can_Network_Channel, COMM_FULL_COMMUNICATION);    /* PRQA S 3200 */ /* MISRA DEVIATION: Don't need return value because there is nothing we can do with it anyway. */
                    CanSM_RequestComMode(ComMConf_ComMChannel_ComMChannel_H2CB, COMM_FULL_COMMUNICATION);
                    /* Init Driver list three*/
                    Fbl_BLSM_InitThree();

                    Fbl_BLSM_CurrentState = FBL_BLSM_CMPSTATE_RUN;
                }
            }
            break;
        }

        case FBL_BLSM_CMPSTATE_RUN:
        {
            /*Stay in boot only supports during development time*/
#ifdef DEVELOPMENT
            BLSM_StayInBootMonitorMainFunction();
#endif
            break;
        }
        default:
        {
        	break;
        }
    }
}
/***********************************************************************************************************************
 *  ComM_BusSM_ModeIndication
 **********************************************************************************************************************/
/*! \brief       
 *  \details     
 **********************************************************************************************************************/
FUNC(void,COMM_CODE) ComM_BusSM_ModeIndication(VAR(NetworkHandleType,AUTOMATIC ) Channel,P2VAR(ComM_ModeType,AUTOMATIC,COMM_APPL_DATA) ComMode)
{
    if (*ComMode == COMM_FULL_COMMUNICATION)
    {
        Dcm_ComM_FullComModeEntered(Channel);
    }
    else if (*ComMode == COMM_SILENT_COMMUNICATION)
    {
        Dcm_ComM_SilentComModeEntered(Channel);
    }
    else if (*ComMode == COMM_NO_COMMUNICATION)
    {
        Dcm_ComM_NoComModeEntered(Channel);
    }
    else
    {
    	/* Do nothing */
    }
}
/***********************************************************************************************************************
 *  Fbl_BLSM_NfyDataMJobEnd
 **********************************************************************************************************************/
/*! \brief       Callback function of the NVM which is called whenever Fbl_DataM_MultiBlockJobEndNotification
 *  @param       ServiceId Service ID of the NvM
 *  @param       JobResult Job result
 *  @return      None
 **********************************************************************************************************************/
void Fbl_BLSM_NfyDataMJobEnd (uint8 ServiceId, NvM_RequestResultType JobResult) 
{
    if((NVM_SERVICE_ID_READ_ALL == ServiceId) && ((NvM_RequestResultType)NVM_REQ_OK == JobResult))
    {
        FBL_BLSM_NvmReadAllEnd = TRUE;
    }
}
/***********************************************************************************************************************
 *  Fbl_BLSM_StayInBootCallback
 **********************************************************************************************************************/
/*! \brief       A stay in boot service routine. This will be activated if the data of reception is Data = 04 31 01 F5 18 xx xx xx
 *  @param       
 **********************************************************************************************************************/
FUNC(Std_ReturnType, DCM_APPL_CODE) Fbl_BLSM_StayInBootCallback(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                                                                P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) ErrorCode)
{
    Std_ReturnType ret = E_OK;
    *ErrorCode = E_OK;
#ifdef DEVELOPMENT
    BLSM_IndicatedStayInBoot();
#endif
    return ret;
}
