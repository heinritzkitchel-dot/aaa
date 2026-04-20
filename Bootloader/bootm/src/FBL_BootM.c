/*********************************************************************************************************************
*
* Description:     BootM module implementation
* FileName:        FBL_BootM.c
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
*/
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "FBL_BootM.h"
#include "CanSM_ComM.h"
#include "Dcm.h"
#include "Crc.h"
#include "EcuMgt.h"
#include "BLSM.h"
#include "ImageM.h"
#include "ImageM_Config.h"
#include "SAIC_SecM_SWDL.h"
#include "SAIC_SecM_Startup.h"
#include "SAIC_SecM_Common.h"
#include "Can_GeneralTypes.h"
#include "ImageM_ImageDualBank.h"
#include "Can_17_McmCan_Cfg.h"
#include "Irq.h"
#include "SAIC_Special_Boot_DID.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/
typedef enum
{
    FBL_BOOTM_CMPSTATE_NOT_INIT,
    FBL_BOOTM_CMPSTATE_INIT
} Fbl_BootM_CmpStateType;

typedef enum
{
    FBL_BOOTM_SYSTEM_STATE_RUNNING,
    FBL_BOOTM_SYSTEM_STATE_PRE_RUNNING
} Fbl_BootM_SystemStateType;

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
/* Component status */
static Fbl_BootM_CmpStateType Fbl_BootM_CmpState = FBL_BOOTM_CMPSTATE_NOT_INIT;
/* Main function state variables */
static Fbl_BootM_SystemStateType Fbl_BootM_CurrentSystemState = FBL_BOOTM_SYSTEM_STATE_PRE_RUNNING;
static boolean Fbl_BootM_DefaultSessionSwitched = FALSE;
/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/
uint32 ApplIntJmpTable[] = {APP_START_ADDR, FBL_START_ADDR};

#pragma section ".FBL_SW_REFNUM" a
/** \brief ECU Bootloader Software Reference Number, total 32 bytes, used 10 bytes, others reserved as 0xFF */
const uint8 Bootloader_Software_Reference_Number[FBL_SW_NUM_LENGTH] = {0x32,0x35,0x30,0x36,0x4C,0x49,0x4E,0x31,0x2E,0x34,\
                                                                 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
#pragma section  

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/
static void Fbl_BootM_DcmSessionMonitor(void);
static Std_ReturnType Fbl_BootM_ClearReprogrammingRequestFlag(void);
/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
 *  Fbl_BootM_DcmSessionMonitor
 ********************************************************************************************************************/
/*! \brief      Implement Bootloader Session transition in accordance with ISO14229
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
static void Fbl_BootM_DcmSessionMonitor(void)
{
    Dcm_SesCtrlType currSession;
    Fbl_BootM_ReprogRequestType reprogrammingRequestFlagState;
    static Dcm_SesCtrlType Fbl_BootM_PreviousSession = DCM_DEFAULT_SESSION;
    
    (void) FBL_DataM_ReadNvmReprogrammingRequestFlag((uint8 *)&reprogrammingRequestFlagState);
    /* There is no need to check the return value because Dcm_GetSesCtrlType always returns E_OK*/
    (void)Dcm_GetSesCtrlType(&currSession);

    if (((currSession != DCM_PROGRAMMING_SESSION) && (Fbl_BootM_PreviousSession == DCM_PROGRAMMING_SESSION)) ||
        ((currSession == DCM_DEFAULT_SESSION) && (Fbl_BootM_DefaultSessionSwitched == TRUE)))
    {
        /*Reset ECu when non-default session has been timeout or after a ROLLBACK process has done!*/
        EcuMgt_PerformReset();
    }

    if (FBL_BOOTM_PROG_REQUEST_CAN == reprogrammingRequestFlagState)
    {
        (void)Fbl_BootM_ClearReprogrammingRequestFlag();
    }
    Fbl_BootM_DefaultSessionSwitched = FALSE;
    Fbl_BootM_PreviousSession = currSession;
}

/*********************************************************************************************************************
 *  Fbl_BootM_ClearReprogrammingRequestFlag
 ********************************************************************************************************************/
/*! \brief      clear the reporgramming flag. It will change this flag to FBL_BOOTM_PROG_REQUEST_CLR
 *  \pre        
 *  \param[in]  
 *  \return     E_OK - succeeded.       
 *              E_NOT_OK - Failed.
 ********************************************************************************************************************/
static Std_ReturnType Fbl_BootM_ClearReprogrammingRequestFlag(void)
{
    Std_ReturnType ret = E_NOT_OK;
    Fbl_BootM_ReprogRequestType flag = FBL_BOOTM_PROG_REQUEST_CLR;
    ret = FBL_DataM_WriteNvmReprogrammingRequestFlag((const uint8 *)&flag);
    return ret;
}
/*********************************************************************************************************************
 *  Fbl_BootM_Init
 ********************************************************************************************************************/
/*! \brief      Initialize bootM component
 *  \pre        
 *  \param[in]  
 *  \return     None
 ********************************************************************************************************************/
void Fbl_BootM_Init(void) 
{
    Fbl_BootM_CmpState = FBL_BOOTM_CMPSTATE_INIT;
    Fbl_BootM_CurrentSystemState = FBL_BOOTM_SYSTEM_STATE_PRE_RUNNING;
}
/*********************************************************************************************************************
 *  Fbl_BootM_DeInit
 ********************************************************************************************************************/
/*! \brief      De-initialize BootM component
 *  \pre        
 *  \param[in]  
 *  \return     None
 ********************************************************************************************************************/
void Fbl_BootM_DeInit(void) 
{
    Fbl_BootM_CmpState = FBL_BOOTM_CMPSTATE_NOT_INIT;
}
/*********************************************************************************************************************
 *  Fbl_BootM_MainFunction
 ********************************************************************************************************************/
/*! \brief      Service is monitor bootloader sesstion transition.
 *  \pre        
 *  \param[in]  
 *  \return     None
 ********************************************************************************************************************/
void Fbl_BootM_MainFunction(void)
{
    ComM_ModeType commStatus;
    Std_ReturnType opResult;
    if (Fbl_BootM_CmpState == FBL_BOOTM_CMPSTATE_INIT)
    {
        switch (Fbl_BootM_CurrentSystemState)
        {
            case FBL_BOOTM_SYSTEM_STATE_PRE_RUNNING:
                opResult = CanSM_GetCurrentComMode(ComMConf_ComMChannel_ComMChannel_H2CB, &commStatus);
                if ((opResult == E_OK) && (COMM_FULL_COMMUNICATION == commStatus))
                {
                    /*BootM transition state to FBL_BOOTM_SYSTEM_STATE_RUNNING */
                    Fbl_BootM_CurrentSystemState = FBL_BOOTM_SYSTEM_STATE_RUNNING;
                }
                break;
            case FBL_BOOTM_SYSTEM_STATE_RUNNING:
                /*Call session monitor service*/
                Fbl_BootM_DcmSessionMonitor();
                break;
            default:
                break;
        }
    }
}
/*********************************************************************************************************************
 *  DcmAppl_Switch_DcmDiagnosticSessionControl
 ********************************************************************************************************************/
/*! \brief      Callback from DCM to notify whenever the session change.
 *  \pre        
 *  \param[in]  
 *  \return     None
 ********************************************************************************************************************/
FUNC(void, DCM_APPL_CODE)DcmAppl_Switch_DcmDiagnosticSessionControl(VAR(Dcm_SesCtrlType, AUTOMATIC) SessionMode)
{
    static boolean Fbl_BootM_FirstEntrySession = TRUE;
    if (TRUE == Fbl_BootM_FirstEntrySession)
    {
        Fbl_BootM_FirstEntrySession = FALSE;
        Fbl_BootM_DefaultSessionSwitched = FALSE;
    }
    else
    {
        if (SessionMode == DCM_DEFAULT_SESSION)
        {
            Fbl_BootM_DefaultSessionSwitched = TRUE;
        }
    }
}
/***********************************************************************************************************************
 *  Fbl_BootM_ExtProgRequest
 **********************************************************************************************************************/
/*! \brief       Function is called on power-on reset to check if an external programming request exists.
 *  \details     If the flag is set, the flag is cleared and the function returns kProgRequest.
 *  \return      kProgRequest = external programming request, kNoProgRequest = programming request flag not set
 **********************************************************************************************************************/
void Fbl_BootM_ExtProgRequest(void)   
{
    (void) Fbl_SecM_Hsm_Init();

    // Fbl_Set_SBITicketValid(SBA_SIGNATURE_INVALID);

    // Fbl_SecM_SbaTickets_Verification();

}
/***********************************************************************************************************************
 *  Fbl_BootM_ExtProgRequestXcp
 **********************************************************************************************************************/
/*! \brief       Function is called on power-on reset to check if an external programming request exists.
 *  \details     If the flag is set, the flag is cleared and the function returns kProgRequest.
 *  \return      kProgRequest = external programming request, kNoProgRequest = programming request flag not set
 **********************************************************************************************************************/
void Fbl_BootM_ExtProgRequestXcp(void)   
{
    /*Not Support yet*/
}
/***********************************************************************************************************************
 *  Fbl_BootM_ExtProgRequestEth
 **********************************************************************************************************************/
/*! \brief       Function is called on power-on reset to check if an external programming request exists.
 *  \details     If the flag is set, the flag is cleared and the function returns kProgRequest.
 *  \return      kProgRequest = external programming request, kNoProgRequest = programming request flag not set
 **********************************************************************************************************************/
void Fbl_BootM_ExtProgRequestEth(void)   
{
    /*Not Support yet*/
}
/***********************************************************************************************************************
 *  Fbl_BootM_IsAppValid
 **********************************************************************************************************************/
/*! \brief       Function is called on power-up to check if the application is successfully validated or not.
 *  \details     Returns E_OK if application is valid (all mandatory blocks available) and application start is
 *               allowed. Otherwise it returns E_NOT_OK.
 **********************************************************************************************************************/
Std_ReturnType Fbl_BootM_IsAppValid(void)
{
    Std_ReturnType RetValue=E_NOT_OK;
    eSwValidFlagStatusTypes SwIntegrityStatus = 0x00;
    uint8 * DataPtr = NULL_PTR;
    uint32 Size = 0;

    uint8 byte0 = HW_READ_U8(0x803F0000UL);
    uint8 byte1 = HW_READ_U8(0x803F0001UL);

    uint16 rawPsiBE = (uint16)((uint16)byte0 << 8u) | (uint16)byte1;
    /*Checking Integrity of Application */
    if(E_NOT_OK == RetValue)
    {
        (void) Fbl_SecM_SWDL_ReadSwIntegrityStatus(Get_ActiveBank,&SwIntegrityStatus);

        if(rawPsiBE == PSI_RAW_VAL_VALID)//if(SwIntegrityStatus == VALIDFLAG_APP_CAL_VALID && (rawPsiBE == PSI_RAW_VAL_VALID))
        {
            RetValue = E_OK;
        }
        else
        {
            RetValue = E_NOT_OK;
        }
    }
    //RetValue = E_OK;

    return RetValue;

}
/***********************************************************************************************************************
 *  Fbl_BootM_SwSVNVerify
 **********************************************************************************************************************/
/*! \brief       This function is called for leaving bootloader and enter application software.
 *  \pre         Only call if application is present and valid
 **********************************************************************************************************************/
void Fbl_BootM_SwSVNVerify(void)
{
    // uint16 crc=0;
    // uint8  SVIF[NVM_CFG_NV_BLOCK_LENGTH_NvM_SVIF_BankA];

    // (void) DataM_MDInfos_ReadSVIF(Get_ActiveBank,&SVIF[0]);
    // if(MEM_CMP8(&SVIF[0],&SVIF_DefaultValue[0],NVM_CFG_NV_BLOCK_LENGTH_NvM_SVIF_BankA))
    // {
    //     crc = Crc_CalculateCRC16(((const uint8 *)(IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_START_ADDRESS)), IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_SIZE, 0xFFFF, TRUE);
    //     SVIF[0] = 0x01;                                 /*NumberOfModules*/
    //     SVIF[1] = CALC_SVN_APP_MODID;                   /*Module ID*/
    //     SVIF[2] = 0x00;                                 /*SVN byte #1*/
    //     SVIF[3] = 0x00;                                 /*SVN byte #2*/
    //     SVIF[4] = (uint8)((crc&0xFF00)>>8);             /*SVN byte #3*/
    //     SVIF[5] = (uint8)( crc&0x00FF);                 /*SVN byte #4*/
    //     //(void)MEM_SET(&SVIF[6],0xFF,5);

    //     DataM_MdInfos_WriteSVIF(Get_ActiveBank,&SVIF[0]);
    // }
}

/***********************************************************************************************************************
 *  Fbl_BootM_CheckForApplication
 **********************************************************************************************************************/
/*! \brief       This function is called for leaving bootloader and enter application software.
 *  \pre         Only call if application is present and valid
 **********************************************************************************************************************/
void Fbl_BootM_CheckForApplication(void)
{
    Std_ReturnType RetValue = E_NOT_OK;

    Fbl_BootM_ReprogRequestType ExtProgRequest;

    /* Check if application software should be started */
    (void) FBL_DataM_ReadNvmReprogrammingRequestFlag((uint8 *)&ExtProgRequest);
    switch (ExtProgRequest)
    {
        case (FBL_BOOTM_PROG_REQUEST_CAN) :
            Fbl_BootM_ExtProgRequest();
            break;
        default:
            /* Check for valid application */
            RetValue = Fbl_BootM_IsAppValid();
            if(E_OK == RetValue)
            {
                /*Software verification shall be executed automatically when ECU is running in bootloader before it transits to the Application, 
                  and not all the SVNs have been stored. Only the software module those SVN has not been stored shall be verified automaticlly*/

                Can_17_McmCan_DeInit();
				Irq_ClearAllInterruptFlags();
                DISABLE();				
                JSR_APPL();
            }
            Fbl_BootM_ExtProgRequest();
            break;  
    }
}

