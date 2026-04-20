/*********************************************************************************************************************
*
* Description:     ProgM module, DCM call-back function implementation
* FileName:        FBL_ProgM.c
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
**********************************************************************************************************************/
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Dcm.h"
#include "EcuMgt.h"
#include "Sleep.h"
#include "ImageM.h"
#include "SAIC_SecM_SeedKey.h"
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
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
 *  DcmAppl_Switch_DcmExecuteEcuReset
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(void,DCM_APPL_CODE)  DcmAppl_Switch_DcmExecuteEcuReset(VAR(uint8,AUTOMATIC) ResetType_u8)          
{
    /* Call the reset rountine*/
    (void)EcuMgt_PerformReset();
}
/*********************************************************************************************************************
 *  Fbl_ProgM_DisableDtc
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(Std_ReturnType,DCM_APPL_CODE) Fbl_ProgM_DisableDtc(P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8,
                                                        VAR(uint8,AUTOMATIC) Sid_u8,
                                                        VAR(uint8,AUTOMATIC) Subfunc_u8)
{
    /* Always return positive response - DTC not supported in FBL */
    return E_OK;
}
/*********************************************************************************************************************
 *  Fbl_ProgM_EnableDtc
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(Std_ReturnType,DCM_APPL_CODE) Fbl_ProgM_EnableDtc( P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8,
                                                        VAR(uint8,AUTOMATIC) Sid_u8,
                                                        VAR(uint8,AUTOMATIC) Subfunc_u8)
{
    /* Always return negative response - DTC not supported in FBL */
    return E_OK;
}
/*********************************************************************************************************************
 *  Fbl_ProgM_DisableRxAndTx
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(Std_ReturnType,DCM_APPL_CODE) Fbl_ProgM_DisableRxAndTx(    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8,
                                                                VAR(uint8,AUTOMATIC) Sid_u8,
                                                                VAR(uint8,AUTOMATIC) Subfunc_u8)
{
    /* Always return positive response */
	*Nrc_u8 = E_OK;
    return E_OK;
}
/*********************************************************************************************************************
 *  Fbl_ProgM_EnableRxAndTx
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(Std_ReturnType,DCM_APPL_CODE) Fbl_ProgM_EnableRxAndTx( P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8,
                                                            VAR(uint8,AUTOMATIC) Sid_u8,
                                                            VAR(uint8,AUTOMATIC) Subfunc_u8)
{
    /* Always return positive response */
	*Nrc_u8 = E_OK;
    return E_OK;
}

/*********************************************************************************************************************
 *  DcmGetSeedDSP_Fbl_ProgM_GetSeedCallback
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(Std_ReturnType, DCM_APPL_CODE) DcmGetSeedDSP_Fbl_ProgM_GetSeedCallback(VAR(Dcm_SecLevelType,AUTOMATIC) SecLevel_u8,
                                                                            VAR(uint32,AUTOMATIC) Seedlen_u32, 
                                                                            VAR(uint32,AUTOMATIC) AccDataRecsize_u32,
                                                                            P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) SecurityAccessDataRecord,
                                                                            P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) Seed,
                                                                            VAR(Dcm_OpStatusType,AUTOMATIC) OpStatus,
                                                                            P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) ErrorCode)
{
    Std_ReturnType  retVal = E_OK;
    *ErrorCode = E_OK;

    if(E_OK != Fbl_SeedAndKey_GetSeed(Seedlen_u32, Seed))
    {
        retVal = E_NOT_OK;
        *ErrorCode  = DCM_E_CONDITIONSNOTCORRECT;
    }
    
    return retVal;
}
/*********************************************************************************************************************
 *  DcmCompareKeyDSP_Fbl_ProgM_CompareKeyCallback
 ********************************************************************************************************************/
/*! \brief      An UDS callback API
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
FUNC(Std_ReturnType, DCM_APPL_CODE) DcmCompareKeyDSP_Fbl_ProgM_CompareKeyCallback( VAR(uint32,AUTOMATIC) KeyLen_32,
                                                                                    const uint8 * Key,
                                                                                    VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                                                                                    P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,
                                                                                    DCM_INTERN_DATA) ErrorCode)
{
    Std_ReturnType retVal = E_OK;
    *ErrorCode = E_OK;
    return retVal;
    if(E_OK != FBl_SeedAndKey_CompareKey(KeyLen_32, Key))
    {
        retVal = E_NOT_OK;
        *ErrorCode = DCM_E_INVALIDKEY;
    }
    return retVal;
}
/*********************************************************************************************************************
 *  DcmAppl_UserServiceModeRuleService
 ********************************************************************************************************************/
/*! \brief      This API is used to do specific checks on the SID before processing the service.The ErrorCode 
                parameter(Nrc_u8) needs to be updated by the application in case of failed checks.
 *  \pre        
 *  \param[in]  Sid_u8 : Service Id under processing
 *  \param[in]  Nrc_u8 : NRC to be set by the application
 *  \return     E_OK      : Service specific checks passed successfully
 *              E_NOT_OK  : Service specific checks failed
 ********************************************************************************************************************/
FUNC(Std_ReturnType,DCM_APPL_CODE) DcmAppl_UserServiceModeRuleService(  P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) Nrc_u8, 
                                                                        VAR(uint8,AUTOMATIC) Sid_u8)
{
	VAR(Std_ReturnType,AUTOMATIC) retVal_u8 = E_OK;
	*Nrc_u8= E_OK;

	Sleep_StartStopTimer();
	return (retVal_u8);
}
