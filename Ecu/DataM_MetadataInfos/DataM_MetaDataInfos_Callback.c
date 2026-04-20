#include "Dcm.h"
#include "DataM_MetaDataInfos.h"
#include "MemIf.h"
#include "ImageM_Config.h"
/***********************************************************************************************************************************************************
 * NvM block callback functions
 **********************************************************************************************************************************************************/

/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_ReprogrammingRequestFlagBlockCallbackFunction
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_ReprogrammingRequestFlagBlockCallbackFunction(uint8 ServiceId, NvM_RequestResultType JobResult)         /* PRQA S 1503 */
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ExternalReprogrammingRequestFlagBlock));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_ReprogrammingRequestFlagBlockCallbackFunction
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_PrgCounterCallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)        /* PRQA S 1503 */
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ProgrammingCnt_0217_Data));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_SWIntegrityStatus_BankACallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_SWIntegrityStatus_BankACallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)        /* PRQA S 1503 */
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwIntegrityStatus_BankA));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_SWIntegrityStatus_BankBCallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_SWIntegrityStatus_BankBCallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)        /* PRQA S 1503 */
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwIntegrityStatus_BankB));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_SWCompatibilityStatus_BankACallbakcFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_SWCompatibilityStatus_BankACallbakcFunc(uint8 ServiceId, NvM_RequestResultType JobResult)        /* PRQA S 1503 */
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwCompatibilityStatus_BankA));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_SWCompatibilityStatus_BankBCallbakcFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_SWCompatibilityStatus_BankBCallbakcFunc(uint8 ServiceId, NvM_RequestResultType JobResult)        /* PRQA S 1503 */
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwCompatibilityStatus_BankB));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_SwValidFlagStatus_BankACallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_SwValidFlagStatus_BankACallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwValidFlagStatus_BankA));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_SwValidFlagStatus_BankBCallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_SwValidFlagStatus_BankBCallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwValidFlagStatus_BankB));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_F184_CallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_F184_CallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_F184_Data));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_F199_CallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_F199_CallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_F199_Data));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_0216_CallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_0216_CallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ProgrammingAttemptCnt_0216_Data));
    return ret;
}
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_0217_CallbackFunc
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_NV_0217_CallbackFunc(uint8 ServiceId, NvM_RequestResultType JobResult)
{
    Std_ReturnType ret = E_OK;
    Fbl_DataM_UpdateBlockStatusEvent(   ServiceId,
                                        JobResult,
                                        FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ProgrammingCnt_0217_Data));
    return ret;
}