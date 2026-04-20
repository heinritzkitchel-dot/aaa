/*********************************************************************************************************************
*
* Description:     
* FileName:        SWDL_CheckConditionsForEnteringProgrammingSession_0x0215.c
* Company:         ETAS GmbH (www.etas.com)
*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Copyright ETAS GmbH 2021. All rights reserved, also regarding any disposal,
* exploitation, reproduction, editing, distribution, as well as in the event of applications
* for industrial property rights.
*
**********************************************************************************************************************
* History:
**********************************************************************************************************************
* Author        Date            Comment
**********************************************************************************************************************
UCN1HC          2021/25/12      initial commit
**********************************************************************************************************************/


/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Dcm.h"
#include "ImageM.h"
#include "ImageM_ImageContext.h"
#include "ImageM_Config.h"
#include "D_PJ_SAIC_SBL.h"
#include "SAIC_Special_Boot_DID.h"
#include "DataM_MetaDataInfos.h"
#include "SAIC_SecM_SWDL.h"
#include "SAIC_SecM_Common.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define PROGRAMMING_COUNTER_MAXNUM  (0xFFFFU)
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
/*********************************************************************************************************************
* Name              :   SWDL_CheckPrgCounter
* Description       :   Checking Programming Counter in a valid range
* Parameters[in]    :   uint16 * counter
* Limitations       :   
* ReturnType        :   E_OK/E_NOT_OK
*********************************************************************************************************************/
FUNC(Std_ReturnType,DCM_APPL_CODE) SWDL_CheckPrgCounter(uint16 * counter)
{
    Std_ReturnType retValue = E_OK;
    // uint16 PrgCounterRead=0;
    // uint8  buffer[2];

    // if(E_OK == DataM_MDInfos_ReadPrgCounter(&buffer[0]))
    // {
    //     PrgCounterRead = (((uint16)(buffer[0]<<8)) | ((uint16)(buffer[1])));

    //     *counter = PrgCounterRead;
        
    //     if(PrgCounterRead <= (uint16)PROGRAMMING_COUNTER_MAXNUM)
    //     {
    //         retValue = E_OK;
    //     }
    //     else
    //     {
    //         retValue = E_NOT_OK;
    //     }
    // }

    return retValue;
}
/**
 * @brief An UDS Wrapper API
 * 
 */
/* MISRA RULE 3206: The parameters is not used in this function. */
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_Dcm_ProcessRequestDownload(                                                      /* PRQA S 1503, 3408 */
                                            VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,/* PRQA S 3206 */ /* This function does not use this parameter */
                                            VAR(uint8,AUTOMATIC) DataFormatIdentifier,
                                            VAR(uint32,AUTOMATIC) MemoryAddress,
                                            VAR(uint32,AUTOMATIC) MemorySize,
                                            P2VAR(uint32,DCM_INTERN_DATA,AUTOMATIC) BlockLength,
                                            P2VAR(Dcm_NegativeResponseCodeType,DCM_INTERN_DATA,AUTOMATIC) ErrorCode)
{
    Std_ReturnType RetValue = E_NOT_OK;
    uint8 Compression,Encryption,*ErrCode;;
    ImageM_ImageContextType *pImgContext;
    ImageM_ActionType *Action;
    *ErrorCode = DCM_E_GENERALPROGRAMMINGFAILURE;
    
    ImageM_SWDL_StateType SWDL_State;
    
    uint32 Address = MemoryAddress;
    uint32 Length  = MemorySize;
    uint8  buffer[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data];
    // uint8  SVIF[NVM_CFG_NV_BLOCK_LENGTH_NvM_SVIF_BankA]={0x01,0xFF,0xFF,0xFF,0xFF,0xFF};
    uint8  FaId;

    Compression = (DataFormatIdentifier & 0xF0u) >> 4u;
    Encryption = DataFormatIdentifier & 0x0Fu;  

    /*The values other than 0x00 are not used by the SAIC Motor at present*/
    if(Compression & Encryption)                                                                                                    /* PRQA S 3344 */
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
    }
    else
    {
        if(DCM_INITIAL == OpStatus)
        {
            RetValue = DCM_E_FORCE_RCRRP;
        }
        else
        {
            SWDL_State = ImageM_GetImgSWDLStateInstance();
            if ((SWDL_State == IMAGEM_SWDL_STATE_NONE) && (DCM_FORCE_RCRRP_OK == OpStatus))
            {
                /*Searching the Supported Flash Area Types according the MemoryAddress and MemorySize*/
                RetValue = ImageM_InspectRequestImageImpl(MemoryAddress, MemorySize, &Action, &ErrCode);
                if (RetValue == E_OK)
                {
                    pImgContext = ImageM_GetImgContextInstance();
                    if (ImageM_InitImageBlock(pImgContext, Action->FaId, Action->Offset, Action->Len) == E_OK )
                    {
                        if(pImgContext->imageId == IMAGEM_IMAGE_APP_CAL_ID)
                        {
                            /*Revoking integrity, compatibility and valid flag according*/
                            (void) Fbl_SecM_SWDL_WriteSwValidFlagStatus(Get_InactiveBank,  VALIDFLAG_APP_CAL_REVOKE);
                            (void) Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,  INTEGRITY_APP_CAL_REVOKE);
                            (void) Fbl_SecM_SWDL_WriteSwCompatibilityStatus(Get_InactiveBank,COMPATIBILITY_APP_CAL_REVOKE); 
                        }
                        /*Starting Erase Routine*/
                        if(ImageM_ImageBlockErase(pImgContext) == E_OK)
                        {
                            *BlockLength = IMAGEM_CHUNK_DATA_SIZE + 2;          /* PRQA S 1840 */
                            *ErrorCode = E_OK;
                            RetValue = DCM_E_OK; 
                        }
                        else
                        {
                            /*NRC 0x72(DCM_E_GENERALPROGRAMMINGFAILURE) generalProgrammingFaulure*/
                            /** \brief This NRC shall be return if the ECU detects an error when erase a memory location*/
                            *ErrorCode = DCM_E_GENERALPROGRAMMINGFAILURE;
                            RetValue = E_NOT_OK;
                        }/*End of if(ImageM_ImageBlockErase(pImgContext) == E_OK)*/ 
                    }
                    else
                    {
                        /*Attempt to download to an ECU's memory cannot be accomplished due to fault conditions*/
                        RetValue   = E_NOT_OK;
                        *ErrorCode = DCM_E_UPLOADDOWNLOADNOTACCEPTED;
                    }/*End of if (ImageM_InitImageBlock(pImgContext, Action->FaId, Action->Offset, Action->Len) == E_OK )*/
                }
                else
                {
                    /*The specified memoryAddress or memorySize is not valid*/
                    *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
                    RetValue = E_NOT_OK;
                }/*End of  if (RetValue == E_OK)*/
            }
            else
            {
                /*The ECU receives a request for this service while in the process of receiving a download of APP and CAL*/
                *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
                RetValue = E_NOT_OK;
            }/*End of else ((SWDL_State == IMAGEM_SWDL_STATE_NONE) && (DCM_FORCE_RCRRP_OK == OpStatus))*/
        }/*End of if(DCM_INITIAL == OpStatus)*/
    }/*End of if(Compression & Encryption)*/

    return RetValue;
}
