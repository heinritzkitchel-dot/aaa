/*********************************************************************************************************************
*
* Description:     
* FileName:        SAIC_Special_Boot_Routines.c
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
UCN1HC          2022/27/9      initial commit
**********************************************************************************************************************/


/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Dcm.h"
#include "ImageM.h"
#include "ImageM_ImageContext.h"
#include "FBL_BootM.h"
#include "SAIC_Special_Boot_DID.h"
#include "SAIC_Special_Boot_Routines.h"
#include "SAIC_SecM_SWDL.h"
#include "SAIC_SecM_Common.h"
#include "ImageM_ImageDualBank.h"
#include "SAIC_Clear_NoInit.h"
#include "SBL_Flash.h"
#include <stdint.h>
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define SWDL_ROUTINE_RESULT_INACTIVE    ((uint8) 0x4Au)

#define SWDL_APPLICATION_VALID_TRUE     FBL_BOOTM_VALIDITY_TRUE

/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
extern uint8 arrui8F187_flg[];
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


Std_ReturnType Fbl_SecM_WriteMessageDigestPSI(tSwapBankTypes bank, DataType * data,LengthType length)
{
    Std_ReturnType RetValue=E_NOT_OK;
    static FlashParamType FBL_FlashParam = {FlashFailed, UnInitialized, 0, 0, NULL_PTR};
    AddressType addr;
    DataType WriteBuf[FLASH_DRIVER_MIN_OF_BYTE_TO_WRTIE];

    (bank == BANKB) ? (addr = PSI_ADDR_PAGE + 0x00600000ul) : (addr = PSI_ADDR_PAGE) ;

    (void) ImageM_CopyDrvToRam();

    FBL_FlashParam.address = addr;
    FBL_FlashParam.length = 0x4000U;
    FLASH_DRIVER_INIT(IMAGEM_SBL_REGION_START_ADDRESS, &FBL_FlashParam);
    FLASH_DRIVER_ERASE(IMAGEM_SBL_REGION_START_ADDRESS, &FBL_FlashParam);
    if(FBL_FlashParam.errorcode == FlashOk)
    {
        (void) MEM_COPY(&WriteBuf[0], data, length);
        (void) MEM_SET (&WriteBuf[length], 0xFF, FLASH_DRIVER_MIN_OF_BYTE_TO_WRTIE - length);


         FBL_FlashParam.address = addr;
         FBL_FlashParam.length = FLASH_DRIVER_MIN_OF_BYTE_TO_WRTIE;
         FBL_FlashParam.data = &WriteBuf[0];
         //EcuMgt_EnableAllInterrupt(); 

         FLASH_DRIVER_WRITE(IMAGEM_SBL_REGION_START_ADDRESS, &FBL_FlashParam);
         if(FBL_FlashParam.errorcode == FlashOk)
         {
             RetValue = E_OK;
         }
    }

    return RetValue;
}
/*********************************************************************************************************************
* Name              :   Routine_0xFF00_StartEraseMemory
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
FUNC(Std_ReturnType, DCM_APPL_CODE)Routine_0xFF00_StartEraseMemory(
 uint8  dataIn1,
                         Dcm_OpStatusType OpStatus,
                          Dcm_NegativeResponseCodeType * ErrorCode)                                               
{
    /* Default return is pending, unless operation is ready or error was detected */
    dataIn1 = dataIn1;
    Std_ReturnType RetValue = E_NOT_OK;
    Std_ReturnType PECRetValue = E_OK;
    /* Assume no error unless there is a reason */
    *ErrorCode = DCM_E_GENERALPROGRAMMINGFAILURE;
    ImageM_ActionType *Action;
    uint8 *ErrCode;
    ImageM_ImageContextType *pImgContext;
    ImageM_SWDL_StateType SWDL_State;
    uint32 Address = 0x00u;
    uint32 Length  = 0x00u;
    uint8 PageBuf[2];
    uint8 g_CheckAppliciationErased = 0x01u;
    DataM_MDInfos_ReadReprogrammingRequestFlag(&g_CheckAppliciationErased);
    if(dataIn1 != 0x01u)
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
        g_ProgrammingErrorCode = 0x0001u;
        return RetValue;
    }
    if(g_CheckAppliciationErased != 0x01u)//Check Erase is True or Fail
    {
        uint8 byte0 = HW_READ_U8(0x809F0000UL);
        uint8 byte1 = HW_READ_U8(0x809F0001UL);
        uint16 rawPsiBE = (uint16)((uint16)byte0 << 8u) | (uint16)byte1;
        if(rawPsiBE == PSI_RAW_VAL_VALID)
        {
            PageBuf[0] = 0xAAu; 
            PageBuf[1] = 0x00u;
            PECRetValue = Fbl_SecM_WriteMessageDigestPSI(Get_InactiveBank, &PageBuf[0], sizeof(PageBuf));
            if(PECRetValue == E_NOT_OK)
            {
                g_CheckAppliciationErased = 1u;
                DataM_MDInfos_WriteReprogrammingRequestFlag(&g_CheckAppliciationErased);
                g_ProgrammingErrorCode = 0x0003u;
            }else{/* do nothing */}
        }else{/* do nothing */}
    }
    SWDL_State = ImageM_GetImgSWDLStateInstance();
	if ((SWDL_State == IMAGEM_SWDL_STATE_NONE) && (DCM_INITIAL == OpStatus))
	{
        Address = 0x800A0000U;
        Length  = 0x360000U;
        RetValue = ImageM_InspectEraseImageImpl(Address, Length, &Action, &ErrCode);
        if(RetValue == E_OK)
        {
            pImgContext = ImageM_GetImgContextInstance();
            if(ImageM_InitImageBlock(pImgContext, Action->FaId, Action->Offset, Action->Len) == E_OK)
            {
                if(ImageM_ImageBlockErase(pImgContext) == E_OK)
                {
                    g_CheckAppliciationErased = 1u;
                    DataM_MDInfos_WriteReprogrammingRequestFlag(&g_CheckAppliciationErased);
                    *ErrorCode = E_OK;
                    //Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_INVALID);
                    //*RoutineInfo = SWDL_ROUTINE_RESULT_INACTIVE;
                    
                    OpStatus = SWDL_ROUTINE_RESULT_INACTIVE;
                    RetValue = DCM_E_OK;
                }
                else
                {
                    *ErrorCode = DCM_E_GENERALPROGRAMMINGFAILURE;
                    g_ProgrammingErrorCode = 0x0004u;
                
                }
            }
        }
        else
        {
            if(*ErrCode == IMAGEM_E_REQ_REGION_INVALID)
            {
                *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
                g_ProgrammingErrorCode = 0x0001u;
            }
        }
	}
    return RetValue;
}
Std_ReturnType Routine_0x0209_UpdatePsi(
 uint8  dataIn1,
                         Dcm_OpStatusType OpStatus,
                          Dcm_NegativeResponseCodeType * ErrorCode)
{
    eSwIntegrityStatusTypes IntegrityStatus = INTEGRITY_APP_CAL_INVALID;
    ImageM_ImageContextType *pImgContext;
    pImgContext = ImageM_GetImgContextInstance();
    uint8 PageBuf[2];
    Std_ReturnType RetValue = E_NOT_OK;
    uint8 g_CheckAppliciationErased = 0x00u;
    DataM_MDInfos_ReadReprogrammingRequestFlag(&g_CheckAppliciationErased);//Check No Jmup 31 01 FF 00
    if(dataIn1 != 0x01u)
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
        return RetValue;
    }else{/*do nothing*/}
    if(g_CheckAppliciationErased != 0x01u)//if jump 31 01 FF 00
    {
        *ErrorCode = DCM_E_REQUESTOUTOFRANGE;
        return RetValue;
    }else{/*do nothing*/}

    if((pImgContext != NULL_PTR) && (pImgContext->isInit == TRUE) && (pImgContext->imageId == IMAGEM_IMAGE_APP_CAL_ID))
    {
        IntegrityStatus = INTEGRITY_APP_CAL_VALID;/*Integrity Interface*/
         ( (IntegrityStatus == INTEGRITY_APP_CAL_VALID) ? ((void)Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_VALID)) : \
                                                             ((void)Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_INVALID)) );
        g_CheckAppliciationErased = 0x00u;
        DataM_MDInfos_WriteReprogrammingRequestFlag(&g_CheckAppliciationErased);
    }
    else//if jump 34 36 37 Check Integrity  Return  No Updata PSI
    {
        //IntegrityStatus = INTEGRITY_APP_CAL_VALID;/*Integrity Interface*/
        // ( (IntegrityStatus == INTEGRITY_APP_CAL_VALID) ? ((void)Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_VALID)) : \
                                                             ((void)Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_INVALID)) );
        //g_CheckAppliciationErased = 0x00u;
        //DataM_MDInfos_WriteReprogrammingRequestFlag(&g_CheckAppliciationErased);
        return RetValue;     //Integrity Fail Interface                                               
    }
    //Check Integrity PASS Updata PSI
    uint8 byte0 = HW_READ_U8(0x809F0000UL);
    uint8 byte1 = HW_READ_U8(0x809F0001UL);
    uint16 rawPsiBE = (uint16)((uint16)byte0 << 8u) | (uint16)byte1;
    if (IntegrityStatus == VALIDFLAG_APP_CAL_VALID && (rawPsiBE == PSI_RAW_VAL_INVALID))
    {
        PageBuf[0] = 0xAAu;
        PageBuf[1] = 0xAAu;
        RetValue = Fbl_SecM_WriteMessageDigestPSI(Get_InactiveBank, &PageBuf[0], sizeof(PageBuf));
        if(RetValue == E_OK)
        {
        ImageM_ImageUpdate_RegisterSwap();
		FBL_ClearNoInit();
        *ErrorCode = E_OK;
        } else{
            g_CheckAppliciationErased = 0x01u;
            DataM_MDInfos_WriteReprogrammingRequestFlag(&g_CheckAppliciationErased);
            g_ProgrammingErrorCode = 0x0009u;}
    } else{/* do nothing */}
return RetValue;
}


/*********************************************************************************************************************
* Name              :   Routine_0x0202_CheckRoutine
* Description       :   
* Parameters[in]    :   
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Routine_0x0202_CheckRoutine(
 uint32  dataIn1,
                         Dcm_OpStatusType OpStatus,
                         uint8 * dataOut1,
                          Dcm_NegativeResponseCodeType * ErrorCode)
{
    Std_ReturnType RetValue = E_NOT_OK;
    ImageM_ImageContextType *pImgContext;
    eSwIntegrityStatusTypes IntegrityStatus;

    if(DCM_INITIAL == OpStatus)
    {
        RetValue = DCM_E_FORCE_RCRRP;
    }
    else
    {
        pImgContext = ImageM_GetImgContextInstance();
        /*On Download process: Programming is running now, reject Force Flip Swap*/
        if((pImgContext != NULL_PTR) && (pImgContext->isInit == TRUE) && (pImgContext->imageId == IMAGEM_IMAGE_APP_CAL_ID))
        {
            IntegrityStatus = SAIC_SecM_AppCalIntegrity_Verification(Get_InactiveBank, dataIn1);
            /*Syn Writting Software Integrity Status into DFlash*/
            ( (IntegrityStatus == INTEGRITY_APP_CAL_VALID) ? ((void)Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_VALID)) : \
                                                             ((void)Fbl_SecM_SWDL_WriteSwIntegrityStatus(Get_InactiveBank,INTEGRITY_APP_CAL_INVALID)) );
        }
        else if ((pImgContext != NULL_PTR) && (pImgContext->isInit == TRUE) && (pImgContext->imageId == IMAGEM_IMAGE_FLASHDRV_ID))
        {
            IntegrityStatus = SAIC_SecM_FlsDrvIntegrity_Verification(dataIn1);
        }
        /*None download process: Both APP & CAL Integrity checking*/
        else
        {
            IntegrityStatus = SAIC_SecM_AppCalIntegrity_Verification(Get_ActiveBank, dataIn1);
        }/*End of if((pImgContext != NULL_PTR) && (pImgContext->isInit == TRUE))*/
        
        ( (IntegrityStatus == INTEGRITY_APP_CAL_VALID) ? (dataOut1[0] = 0x00u) : (dataOut1[0] = 0x01u) );

        *ErrorCode = E_OK;
        RetValue   = DCM_E_OK;
    }

    return RetValue;
}
/*********************************************************************************************************************
* Name              :   Routine_0xFF01_CheckProgrammingDependencies
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
* Notices           :   
*********************************************************************************************************************/
FUNC(Std_ReturnType, DCM_APPL_CODE) Routine_0xFF01_CheckProgrammingDependencies(
                         Dcm_OpStatusType OpStatus,
                         uint8 * dataOut1,
                         uint8 * dataOut2,
                         uint8 * dataOut3,
                         uint8 * dataOut4,
                         uint8 * dataOut5,
                          Dcm_NegativeResponseCodeType * ErrorCode)
{
    uint8 ret = E_OK;
    return ret;
    Std_ReturnType RetValue = E_NOT_OK;
    ImageM_ImageContextType *pImgContext;
    eSwCompatibilityTypes   SwCompatibility;
    eSwIntegrityStatusTypes SwIntegrityStatus;
    eSwValidFlagStatusTypes SwValidFlagStatus;

    if(DCM_INITIAL == OpStatus)
    {
        RetValue = DCM_E_FORCE_RCRRP;
    }
    else
    {
        pImgContext = ImageM_GetImgContextInstance();
        /*On Download process: Programming is running now, reject Force Flip Swap*/
        if((pImgContext != NULL_PTR) && (pImgContext->isInit == TRUE))
        {
            SwCompatibility = SAIC_SecM_AppCalCompatibility_Verification(Get_InactiveBank);
            /*Syn Writting Software Compatibility Status into DFlash*/
            ( (SwCompatibility == COMPATIBILITY_APP_CAL_VALID) ? ((void)Fbl_SecM_SWDL_WriteSwCompatibilityStatus(Get_InactiveBank,COMPATIBILITY_APP_CAL_VALID)) : \
                                                                 ((void)Fbl_SecM_SWDL_WriteSwCompatibilityStatus(Get_InactiveBank,COMPATIBILITY_APP_CAL_INVALID)) );

            (void)Fbl_SecM_SWDL_ReadSwIntegrityStatus(Get_InactiveBank,&SwIntegrityStatus);
            /*Syn Writting Software Valid Staus into DFlash if SW Integrity&Compatibility verificationg passed*/
            ( ( (SwCompatibility == COMPATIBILITY_APP_CAL_VALID) && (SwIntegrityStatus == INTEGRITY_APP_CAL_VALID) ) ? \
                                            ((void)Fbl_SecM_SWDL_WriteSwValidFlagStatus(Get_InactiveBank,VALIDFLAG_APP_CAL_VALID)) : \
                                            ((void)Fbl_SecM_SWDL_WriteSwValidFlagStatus(Get_InactiveBank,VALIDFLAG_APP_CAL_INVALID)) );

            SwValidFlagStatus = VALIDFLAG_APP_CAL_INVALID;
            SwIntegrityStatus = INTEGRITY_APP_CAL_INVALID;
            SwCompatibility   = COMPATIBILITY_APP_CAL_INVALID;
            /*If Software Integrity and Compatibility Passed, then Register Swap */
            (void)Fbl_SecM_SWDL_ReadSwValidFlagStatus(Get_InactiveBank,&SwValidFlagStatus);
            (void)Fbl_SecM_SWDL_ReadSwCompatibilityStatus(Get_InactiveBank,&SwCompatibility);
            (void)Fbl_SecM_SWDL_ReadSwIntegrityStatus(Get_InactiveBank,&SwIntegrityStatus);

            /*Software Integrity , Compatibility and Validation are valid, register to another bank after next reset cycle*/
            if( (SwValidFlagStatus == VALIDFLAG_APP_CAL_VALID) && (SwIntegrityStatus == INTEGRITY_APP_CAL_VALID) && (SwCompatibility == COMPATIBILITY_APP_CAL_VALID) )
            {
                ImageM_ImageUpdate_RegisterSwap();
				FBL_ClearNoInit();
				// arrui8F187_flg[0] = 0;
				// NvM_WriteBlock(NvMConf_NvMBlockDescriptor_NvMBlock_F187_Flg, &arrui8F187_flg[0]);
            }
        }
        /*None download process: Both APP & CAL Integrity checking(Reading the Compatibility Status from DFlash)*/
        else
        {
            SwCompatibility = SAIC_SecM_AppCalCompatibility_Verification(Get_ActiveBank);
        }/*End of if((pImgContext != NULL_PTR) && (pImgContext->isInit == TRUE))*/
        
        ( (SwCompatibility == COMPATIBILITY_APP_CAL_VALID) ? (dataOut1[0] = 0x00u) : (dataOut1[0] = 0x01) );

        *ErrorCode = E_OK;
        RetValue   = DCM_E_OK;
    }

    return RetValue;    
}