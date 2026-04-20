/*********************************************************************************************************************
*
* Description:     BLSM module implementation 
* FileName:        BLSM_CallOuts.c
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
UCN1HC          07/07/2019
**********************************************************************************************************************/
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "PduR.h"
#include "CanIf.h"
#include "CanTp.h"
#include "CanSM.h"
#include "NvM.h"
#include "Fee.h"
#include "MemIf.h"
#include "Dcm.h"
#include "CanTrcv.h"
#include "FBL_BootM.h"
#include "BLSM.h"
#include "EcuMgt.h"
#include "Sleep.h"
#include "DataM_MetaDataInfos.h"
#include "Pwm_17_GtmCcu6.h"
#include "Pwm_17_GtmCcu6_PBcfg.h"
#include "Dma_PBcfg.h"
#include "Dma.h"
#include "BSW_PwrMng.h"
#include "CanTrcv_Cfg.h"
#include "Can_GeneralTypes.h"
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
* Exported Functions Implementation
*********************************************************************************************************************/

/***********************************************************************************************************************
 *  Fbl_BLSM_InitOne
 **********************************************************************************************************************/
/*! \brief       the first initialization of BLSM which is to initialise low level of MCU.
 *  \details     
 **********************************************************************************************************************/
void Fbl_BLSM_InitOne (void)
{
    NvM_Rb_StatusType NvM_ReadAllStatusflag;
    MemIf_StatusType stMemIf_en;
	
	/*Dma_Init*/
	(void)Dma_Init(&Dma_Config);
    /*EcuMgr Initialization*/
    EcuMgt_Init();

	 /*Initialize Pwm module*/
	(void)Pwm_17_GtmCcu6_Init(&Pwm_17_GtmCcu6_Config);

                    				
    /*Fee_Init*/
    (void)Fee_Init(NULL_PTR);
    (void)Fee_Rb_EndInit();
    /*Nvm initialization */
    NvM_Init();
    /*DataM Init */
    Fbl_DataM_Init();
	/*Close 30V��PS,PS_ISC,ASCEn,ASCEn are low*/
    PwrMng_Init();
	/*Close WWD,FWD ,ERR,go to normal*/	
	SBC_Fbl_Init();
    /*Non-volatile memory read */
    NvM_ReadAll();
    do
    {
        NvM_MainFunction();
        MemIf_Rb_MainFunction();
        (void)NvM_Rb_GetStatus(&NvM_ReadAllStatusflag);
        stMemIf_en = MemIf_Rb_GetStatus();
    } while ((NvM_ReadAllStatusflag == NVM_RB_STATUS_BUSY) || (stMemIf_en == MEMIF_BUSY));
    /*Check the Ecu State.*/
	
	
#ifndef DEVELOPMENT
	Fbl_BootM_CheckForApplication();   
#endif

#ifdef DEVELOPMENT
    BLSM_EnableStayInBoot();
#endif
}
/***********************************************************************************************************************
 *  Fbl_BLSM_InitOne
 **********************************************************************************************************************/
/*! \brief       the second initialization of BLSM which is to initialise the communication and its routine.
 *  \details     
 **********************************************************************************************************************/
void Fbl_BLSM_InitTwo (void)
{
    /*Intitialize CanTrcv */
    CanTrcv_Init(NULL_PTR);
    /*Initialize CanIf */
    CanIf_Init(NULL_PTR);
    /*Initialize CanSM */
    CanSM_Init(NULL_PTR);
    /*Initailize CanTp */
    CanTp_Init(NULL_PTR);
    /*Initialize PduR */
    PduR_Init(&PduR_Config);
    /*Initialize DCM module*/
    Dcm_Init(NULL_PTR);    
    CanTrcv_SetOpMode(CanTrcvConf_CanTrcvChannel_CanTrcvChannel_H2CanFD,CANTRCV_TRCVMODE_NORMAL);
    CanTrcv_SetOpMode(CanTrcvConf_CanTrcvChannel_CanTrcvChannel_PCBCanFD,CANTRCV_TRCVMODE_NORMAL);
}
/***********************************************************************************************************************
 *  Fbl_BLSM_InitOne
 **********************************************************************************************************************/
/*! \brief       the third initialization of BLSM which is to initialise UDS service and its dependencies.
 *  \details     
 **********************************************************************************************************************/
void Fbl_BLSM_InitThree (void)
{
    /*Start the sleep timer*/
    Sleep_StartStopTimer();
}
/***********************************************************************************************************************
 *  Fbl_BLSM_Initialize_App
 **********************************************************************************************************************/
/*! \brief       initialise bootloader Application.
 *  \details     
 **********************************************************************************************************************/
void Fbl_BLSM_Initialize_App (void)
{
    Fbl_BootM_Init();
}
