/*********************************************************************************************************************
*
* Description:     BLSM module implementation 
* FileName:        BLSM_StayInBoot.c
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
UCN1HC          2020/11/09
**********************************************************************************************************************/
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/

#include "BLSM.h"
#ifdef DEVELOPMENT
#include "Dcm.h"
#include "CanSM_ComM.h"
#include "ComM.h"
#include "Os_TimeServices.h"
#include "EcuMgt.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define STAY_IN_BOOT_TIMEOUT   20


/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
static boolean StayInBoot_IsEnable = FALSE;
static boolean StayInBoot_IsIndicated = FALSE;

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
/* [$Satisfies $HME_FBL_DD_BLSM 110] */
void BLSM_StayInBootMonitorMainFunction(void)                                                                                       /* PRQA S 1503 */
{
    ComM_ModeType CurrComMode;
    Dcm_SesCtrlType currSession;
    static uint32 StayInBoot_Timer = 0u;    
    static boolean StayInBoot_IsActivated = FALSE;    
    
    if(TRUE == StayInBoot_IsEnable)
    {
        if(FALSE == StayInBoot_IsActivated)
        {
            if(E_OK == CanSM_GetCurrentComMode(ComMConf_ComMChannel_ComMChannel_H2CB, &CurrComMode))
            {
                if(CurrComMode == COMM_FULL_COMMUNICATION)
                {
                    StayInBoot_IsActivated = TRUE;
                    /*Start the Stayinboot timer*/
                    OS_Timer32_Start(&StayInBoot_Timer);
                }
            }
            else {/*Nothing*/}
        }
        else
        {
            /*Check if StayInBoot_IsIndicated is true or not*/
        	(void)Dcm_GetSesCtrlType(&currSession);
            if((TRUE == StayInBoot_IsIndicated) || (DCM_PROGRAMMING_SESSION == currSession))
            {
                /* Keep the Stay in bootloader up*/
                StayInBoot_IsEnable = FALSE;
            }
            else
            {
                /*Check if the timer has timed-out*/
                if(TRUE == OS_Timer32_IsElapsed(StayInBoot_Timer, STAY_IN_BOOT_TIMEOUT))
                {
                    Fbl_BootM_CheckForApplication();   
                }
                else {/*Nothing*/}
            }

        }
    }
    else {/*Nothing*/}
}

/* [$Satisfies $HME_FBL_DD_BLSM 111] */
void BLSM_EnableStayInBoot(void)                                                                                        /* PRQA S 1503 */
{
    StayInBoot_IsEnable = TRUE;
}

/* [$Satisfies $HME_FBL_DD_BLSM 112] */
void BLSM_IndicatedStayInBoot(void)                                                                                     /* PRQA S 1503 */
{
    StayInBoot_IsIndicated = TRUE;
}
#endif

