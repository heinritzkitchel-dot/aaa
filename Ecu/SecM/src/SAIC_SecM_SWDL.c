/*********************************************************************************************************************
*
* Description:     Security Module. Used for required signature/hash calculations of downloading phase.
* FileName:        SAIC_Safety_SWDL.c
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
ETAS          2022/04/10      initial commit
**********************************************************************************************************************/ 

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
#include "Compiler.h"
#include "Crc.h"
#include "SAIC_SecM_SWDL.h"
#include "SAIC_SecM_Startup.h"
#include "ImageM_Config.h"
#include "SAIC_Special_Boot_DID.h"
#include "FlsLoader_Local.h"
#include "SAIC_Special_Boot_Routines.h"
#include "Mcal_Compiler.h"
#include "DataM_MetaDataInfos.h"
#include "ImageM_ImageDualBank.h"
#include "SAIC_SecM_Common.h"
#include "SBL_Flash.h"
#include "ImageM_ImageContext.h"
#include "rba_BswSrv.h"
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
uint8 gFlashDrive_loaded_flg = 0;
/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/
Std_ReturnType SAIC_SecM_Integrity_CRC_Verification(tSwapBankTypes bank, uint32 dataIn1);
/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Name              :   Fbl_CheckSignHeaderCalIntegrity
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
uint8 Fbl_CheckSignHeaderIntegrity(void)
{
    IntegrityStatus_Type IntegrityStatus={.U=0x00};

    /*TODO SAIC: Sign header Integrity verify */

    return IntegrityStatus.U;
}
/*********************************************************************************************************************
* Name              :   SAIC_SecM_Integrity_CRC_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType SAIC_SecM_Integrity_CRC_Verification(tSwapBankTypes bank, uint32 dataIn1)
{
    Std_ReturnType retVal = E_NOT_OK;
    uint32 crc_calc_value = 0;

    crc_calc_value  = Crc_CalculateCRC32(((const uint8 *)(APP_CAL_START_ADDR+0x00600000ul)), APP_CAL_CRC32_LENGTH, 0xFFFF, TRUE);

    (crc_calc_value == dataIn1) ? (retVal = E_OK) : (retVal = E_NOT_OK) ;        

    return retVal;
}
/*********************************************************************************************************************
* Name              :   SAIC_SecM_Integrity_HASH_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType SAIC_SecM_Integrity_HASH_Verification(const uint8 * DataPtr, uint32 Size, uint8 * MesDigPrt)
{
    Std_ReturnType retVal = E_OK;

    retVal = Fbl_SecM_PostFlash_Verification(DataPtr, Size, MesDigPrt);

    return retVal;
}
/*********************************************************************************************************************
* Name              :   SAIC_SecM_AppCalIntegrity_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
eSwIntegrityStatusTypes SAIC_SecM_AppCalIntegrity_Verification(tSwapBankTypes bank, uint32 dataIn1)
{
    Std_ReturnType retVal = E_NOT_OK;
    eSwIntegrityStatusTypes IntegrityStatus = INTEGRITY_APP_CAL_INVALID;
    uint8 * DataPtr = NULL_PTR;
    uint32 Size=0;

    /*Checking Partition CRC32*/
    retVal =  SAIC_SecM_Integrity_CRC_Verification(bank, dataIn1);
    if(retVal == E_OK)
    {
        // DataPtr = IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_START_ADDRESS;
        // Size = IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_SIZE;

        // retVal = SAIC_SecM_Integrity_HASH_Verification(DataPtr, Size, &MessageDigest[0]);
        ( (retVal == E_OK) ? (IntegrityStatus = INTEGRITY_APP_CAL_VALID) : (IntegrityStatus = INTEGRITY_APP_CAL_INVALID) );
    }

    return IntegrityStatus;
}
/*********************************************************************************************************************
* Name              :   SAIC_SecM_AppCalIntegrity_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
eSwIntegrityStatusTypes SAIC_SecM_FlsDrvIntegrity_Verification(uint32 dataIn1)  
{
    Std_ReturnType retVal = E_NOT_OK;
    eSwIntegrityStatusTypes IntegrityStatus = INTEGRITY_APP_CAL_INVALID;
    uint8 lCrcValue0;
    uint8 lCrcValue1;
    uint8 lCrcValue2;
    uint8 lCrcValue3;

    lCrcValue0 = ((dataIn1 >> 24) & 0xFF);
    lCrcValue1 = ((dataIn1 >> 16) & 0xFF);
    lCrcValue2 = ((dataIn1 >> 8) & 0xFF);
    lCrcValue3 = ((dataIn1 ) & 0xFF);

    if((0x1B == lCrcValue0) && (0x9D == lCrcValue1) && (0x73 == lCrcValue2) && (0xAC == lCrcValue3))
    {
        IntegrityStatus = INTEGRITY_APP_CAL_VALID;
        gFlashDrive_loaded_flg = 1;
    }
    else
    {
        IntegrityStatus = INTEGRITY_APP_CAL_INVALID;
    }

    return IntegrityStatus;
}
/*********************************************************************************************************************
* Name              :   SAIC_SecM_AppCalCompatibility_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
eSwCompatibilityTypes SAIC_SecM_AppCalCompatibility_Verification(tSwapBankTypes bank)
{
    Std_ReturnType retVal = E_NOT_OK;
    eSwCompatibilityTypes SwCompatibility = COMPATIBILITY_APP_CAL_VALID;

    /*SAIC TODO: App and Cal Compatibility verification*/

    return SwCompatibility;
}
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SWDL_WriteSwIntegrityStatus(tSwapBankTypes bank,eSwIntegrityStatusTypes Status)
{
    Std_ReturnType RetValue = E_NOT_OK;
    uint8 status = 0x00;

    status = (uint8)Status;

    if((bank == DEFAULT_BANK) || (bank == BANKA))
    {
        RetValue = DataM_MDInfos_BankA_WriteSwIntegrityStatus(&status);
    }
    else if(bank == BANKB)
    {
        RetValue = DataM_MDInfos_BankB_WriteSwIntegrityStatus(&status);
    }
    else
    {
        RetValue = E_NOT_OK;    
    }    

    return RetValue;
}

/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SWDL_WriteSwCompatibilityStatus(tSwapBankTypes bank,eSwCompatibilityTypes Status)
{
    Std_ReturnType RetValue = E_NOT_OK;
    uint8 status = 0x00;

    status = (uint8)Status;

    if((bank == DEFAULT_BANK) || (bank == BANKA))
    {
        RetValue = DataM_MDInfos_BankA_WriteSwCompatibilityStatus(&status);
    }
    else if(bank == BANKB)
    {
        RetValue = DataM_MDInfos_BankB_WriteSwCompatibilityStatus(&status);
    }
    else
    {
        RetValue = E_NOT_OK;
    }    

    return RetValue;
}

/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SWDL_WriteSwValidFlagStatus(tSwapBankTypes bank,eSwValidFlagStatusTypes Status)
{
    Std_ReturnType RetValue = E_OK;
    uint8 status = 0x00;

    status = (uint8)Status;

    if((bank == DEFAULT_BANK) || (bank == BANKA))
    {
        RetValue = DataM_MDInfos_BankA_WriteSwValidFlagStatus(&status);
    }
    else if(bank == BANKB)
    {
        RetValue = DataM_MDInfos_BankB_WriteSwValidFlagStatus(&status);
    }
    else
    {
        RetValue = E_NOT_OK;
    }

    return RetValue;
}
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_ReadSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SWDL_ReadSwIntegrityStatus(tSwapBankTypes bank,eSwIntegrityStatusTypes *Status)
{
    Std_ReturnType RetValue = E_OK;
    uint8 NvmValue = 0u;

    if((bank == DEFAULT_BANK) || (bank == BANKA))
    {
        RetValue = DataM_MDInfos_BankA_ReadSwIntegrityStatus(&NvmValue);
    }
    else if(bank == BANKB)
    {
        RetValue = DataM_MDInfos_BankB_ReadSwIntegrityStatus(&NvmValue);
    }
    else
    {
        RetValue = E_NOT_OK;
    }  

    *Status = (eSwIntegrityStatusTypes)NvmValue;

    return RetValue;    
}

/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SWDL_ReadSwCompatibilityStatus(tSwapBankTypes bank,eSwCompatibilityTypes *Status)
{
    Std_ReturnType RetValue = E_OK;
    uint8 NvmValue = 0u;

    if((bank == DEFAULT_BANK) || (bank == BANKA))
    {
        RetValue = DataM_MDInfos_BankA_ReadSwCompatibilityStatus(&NvmValue);
    }
    else if(bank == BANKB)
    {
        RetValue = DataM_MDInfos_BankB_ReadSwCompatibilityStatus(&NvmValue);
    }
    else
    {
        RetValue = E_NOT_OK;
    }  

    *Status = (eSwCompatibilityTypes)NvmValue;

    return RetValue;  
}

/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SWDL_ReadSwValidFlagStatus(tSwapBankTypes bank, eSwValidFlagStatusTypes *Status)
{
    Std_ReturnType RetValue = E_OK;
    uint8 NvmValue = 0u;

    if((bank == DEFAULT_BANK) || (bank == BANKA))
    {
        RetValue = DataM_MDInfos_BankA_ReadSwValidFlagStatus(&NvmValue);
    }
    else if(bank == BANKB)
    {
        RetValue = DataM_MDInfos_BankB_ReadSwValidFlagStatus(&NvmValue);
    }
    else
    {
        RetValue = E_NOT_OK;
    }

    *Status = (eSwValidFlagStatusTypes)NvmValue;

    return RetValue;
}
/*********************************************************************************************************************
* Name              :   Fbl_SecM_ReadBanksStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_SecM_ReadBanksStatus(tSecMBanksStatusTypes *Status)
{
    Std_ReturnType RetValue = E_OK;
    uint8 AIntegrityStatus=0,BIntegrityStatus=0;
    uint8 ACompatibilityStatus=0,BCompatibilityStatus=0;
    uint8 ASwValidFlagStatus=0,BSwValidFlagStatus=0;
   
    (void) DataM_MDInfos_BankA_ReadSwIntegrityStatus(&AIntegrityStatus);
    (void) DataM_MDInfos_BankB_ReadSwIntegrityStatus(&BIntegrityStatus);
    (void) DataM_MDInfos_BankA_ReadSwCompatibilityStatus(&ACompatibilityStatus);
    (void) DataM_MDInfos_BankB_ReadSwCompatibilityStatus(&BCompatibilityStatus);
    (void) DataM_MDInfos_BankA_ReadSwValidFlagStatus(&ASwValidFlagStatus);
    (void) DataM_MDInfos_BankB_ReadSwValidFlagStatus(&BSwValidFlagStatus);

    Status->A.Existence = 1u;
    Status->B.Existence = 1u;

    Status->Inactive = Get_InactiveBank;

    Status->A.IntegrityStatus = (eSwIntegrityStatusTypes)AIntegrityStatus;
    Status->B.IntegrityStatus = (eSwIntegrityStatusTypes)BIntegrityStatus;

    Status->A.CompatibilityStatus = (eSwCompatibilityTypes)ACompatibilityStatus;
    Status->B.CompatibilityStatus = (eSwCompatibilityTypes)BCompatibilityStatus;

    Status->A.SwValidFlagStatus = (eSwValidFlagStatusTypes)ASwValidFlagStatus;
    Status->B.SwValidFlagStatus = (eSwValidFlagStatusTypes)BSwValidFlagStatus;

    return RetValue;
}
/*********************************************************************************************************************
 *  Fbl_SecM_ValidateAppNBID
 ********************************************************************************************************************/
/*! \brief      Validation the APP-NBID for protecting SW rolling back;
 *  \pre         This function is reserved by SAIC SPC
 *  \param[in]  appnbid Address where APP-NBID is in memory
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_ValidateAppNBID(uint8 * appnbid)
{
    return E_OK;
}
/*********************************************************************************************************************
 *  Fbl_SecM_ValidateAppLocationInfo
 ********************************************************************************************************************/
/*! \brief      Validation the APP-NBID for protecting SW rolling back;
 *  \pre         This function is reserved by SAIC SPC
 *  \param[in]  appnbid Address where APP-NBID is in memory
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_ValidateAppLocationInfo(uint8 * locationInfo)
{
    return E_OK;
}
/*********************************************************************************************************************
 *  Fbl_SecM_WriteMessageDigest
 ********************************************************************************************************************/
/*! \brief      Writing Message Degist into PFLASH of Bootloader last physical section
 *  \pre         This function is called only after Signer header information was received and Validation passed.
 *  \param[in]  bank BANKA or BANKB according to the address
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_WriteMessageDigest(tSwapBankTypes bank, DataType * data,LengthType length)
{
    Std_ReturnType RetValue=E_NOT_OK;
    static FlashParamType FBL_FlashParam = {FlashFailed, UnInitialized, 0, 0, NULL_PTR};
    AddressType addr;
    DataType WriteBuf[FLASH_DRIVER_MIN_OF_BYTE_TO_WRTIE];

    (bank == BANKB) ? (addr = MESSAGE_DIGEST_ADDR + 0x00600000ul) : (addr = MESSAGE_DIGEST_ADDR) ;

    (void) ImageM_CopyDrvToRam();

    FBL_FlashParam.address = addr;
    FBL_FlashParam.length = 0x4000;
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
 *  Fbl_SecM_ValidateSignerHeader
 ********************************************************************************************************************/
/*! \brief      Init basic header information for currently downloaded module to parsedModuleInfo structure,
                compare to compatibilty check to referrence module.
 *  \pre         This function is called only after Signer header information was received.
 *  \param[in]  signedHeaderAddr Address where Signed Header Information is in memory
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_ValidateSignerHeader(uint8 * signedHeaderAddr, uint8 * ErrorCode)
{
    Std_ReturnType RetValue;
    uint8 signature_alignbuf[210]={0x00};
    uint8 RootPublicKey[64]={0x00};

    /*Reserved APP-NBID Checking...*/
    if(E_OK != Fbl_SecM_ValidateAppNBID(&signedHeaderAddr[2]))
    {
        /*The version of the application software to be refreshed is lower than the current application software*/
        *ErrorCode = ERROR_05;
    }
    else if (E_OK != Fbl_SecM_ValidateAppLocationInfo(&signedHeaderAddr[4]) )
    {
        /* The address of the application software or application data to be refreshed is not in the refresh range */
        *ErrorCode = ERROR_04;
    }
    else
    {
        Fbl_Set_HsmRegParam(HSM_BANKA_SIGN_MODULE_ID, &signedHeaderAddr[274], 100);
        // RetValue = Fbl_SecM_ECCVerify( Fbl_Get_HsmRegParam(),
        //                                &signedHeaderAddr[274],100,
        //                                &signedHeaderAddr[374],SIGNATURE_LENGTH,
        //                                &Bootloader_InfoArea.ECC_PublicKey[0]);
        if(E_OK == RetValue)
        {
            (void) MEM_COPY(&signature_alignbuf[0],&signedHeaderAddr[0],14);    /*Module_ID + APP_NBID + Location_Info = 2+2+10*/
            (void) MEM_COPY(&signature_alignbuf[14],&signedHeaderAddr[274], 196);     /*Signer_Info + MessageDigest = 164+32*/

            (void) MEM_COPY(&RootPublicKey[0], &signedHeaderAddr[310], SIGN_CERT_PUBLIC_KEY);     

            Fbl_Set_HsmRegParam(HSM_BANKA_SIGN_MODULE_ID, &signature_alignbuf[0], 210);
            RetValue = Fbl_SecM_ECCVerify( Fbl_Get_HsmRegParam(),
                                        &signature_alignbuf[0],210,
                                        &signedHeaderAddr[470],64,
                                        &RootPublicKey[0]);

            if(E_OK == RetValue)
            {
                (void) MEM_COPY(MessageDigest, &signedHeaderAddr[438], sizeof(MessageDigest));
                (void) Fbl_SecM_WriteMessageDigest( Get_InactiveBank, &MessageDigest[0], sizeof(MessageDigest) );
                *ErrorCode = NO_ERROR;
            }
            else
            {
                /* Signature verification failed */
                *ErrorCode = ERROR_03;
            }                           
        }
        else
        {
            /* Certificate signature verification failed */
            *ErrorCode = ERROR_02;
        }/*End of if(E_OK == RetValue)*/                                   
    }

    return RetValue;
}

/*********************************************************************************************************************
 *  Fbl_SecM_SignHeader_Verification
 ********************************************************************************************************************/
/*! \brief      Init basic header information for currently downloaded module to parsedModuleInfo structure,
                compare to compatibilty check to referrence module.
 *  \pre         This function is called only after Signer header information was received.
 *  \param[in]  signedHeaderAddr Address where Signed Header Information is in memory
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_SignHeader_Verification(uint8 * signedHeaderAddr, uint8 * ErrorCode)
{
    // Std_ReturnType RetValue=E_NOT_OK;
    // uint16 ModuleID;

    /*Parse the Signer Header Module ID: APP or SBA Tickets supported*/
    // if(SAIC_APP_MODULE_ID==Fbl_SecM_MemGetInteger(SAIC_MODULE_ID_LEN, signedHeaderAddr))
    // {
    //     /*SBA Ticket valid, Omit subsequent verification steps*/
    //     if(SBA_VALID == Fbl_Get_SBITicketValid())
    //     {
    //         /*Although SBA exists and valid, Message Digest also should be writen in to PF for the Safe Startup Used*/
    //         (void) MEM_COPY(MessageDigest, &signedHeaderAddr[438], sizeof(MessageDigest));
    //         (void) Fbl_SecM_WriteMessageDigest( Get_InactiveBank, &MessageDigest[0], sizeof(MessageDigest) );

    //         return E_OK; 
    //     }
    //     else
    //     {
    //         RetValue = Fbl_SecM_ValidateSignerHeader(signedHeaderAddr, ErrorCode);
    //     }
    // }
    // else
    // {
    //     /*Module ID wrong, return NRC of Error_01(0x95) Module ID Mismatch*/
    //     *ErrorCode = ERROR_01;
    // }

    // return RetValue;
}
/*********************************************************************************************************************
 *  Fbl_SecM_PostFlash_Verification
 ********************************************************************************************************************/
/*! \brief      Init basic header information for currently downloaded module to parsedModuleInfo structure,
                compare to compatibilty check to referrence module.
 *  \pre         This function is called only after Signer header information was received.
 *  \param[in]  signedHeaderAddr Address where Signed Header Information is in memory
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_PostFlash_Verification(const uint8 * DataPtr, uint32 Size , uint8 * MesDigPrt)
{
    Std_ReturnType RetValue;
    uint8 * data_ptr;
    uint8 CalMsgDig[32]={0};
     
    /*SBA Ticket valid, Omit subsequent verification steps*/
    if(SBA_VALID == Fbl_Get_SBITicketValid())
    {
        return E_OK; 
    }
    else
    {
        if(ecy_hsm_CSAI_SUCCESS != HSM_SecureUpdate_CalculateSHA256(DataPtr,Size,&CalMsgDig[0]))
        {
            RetValue =  E_NOT_OK;
        }
        else
        {
            RetValue = rba_BswSrv_MemCompare8(&CalMsgDig[0],MesDigPrt,MESSAGE_DIGEST_LENGTH);
        }/*End of if(ecy_hsm_CSAI_SUCCESS != HSM_SecureUpdate_CalculateSHA256(data_ptr,IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_SIZE,&CalMsgDig[0]))*/
    }/*End of if(Fbl_Get_SBITicketValid())*/

    return RetValue;
}