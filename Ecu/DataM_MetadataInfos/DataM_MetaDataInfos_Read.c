#include "Dcm.h"
#include "DataM_MetaDataInfos.h"
#include "MemIf.h"
#include "ImageM_Config.h"

/*********************************************************************************************************************
 * NvM block Read functions
 ********************************************************************************************************************/
/*********************************************************************************************************************
* Name              :   FBL_DataM_ReadNvmReprogrammingRequestFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
__attribute__((section(".reprogflag.noinit"), used)) volatile uint16 FBL_AppDownLoadFlag = 0;
Std_ReturnType FBL_DataM_ReadNvmReprogrammingRequestFlag(uint8 *data)                                /* PRQA S 1503 */
{
    uint8 ret = E_OK;
    
    *(data + 1) = (uint8)(FBL_AppDownLoadFlag>>8);
    *(data) = (uint8)(FBL_AppDownLoadFlag);

    return ret;
}

/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadPrgAttemptCounter
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_ReadPrgAttemptCounter(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_0216_Data, NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingAttemptCnt_0216_Data);
}

/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadPrgCounter
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_ReadPrgCounter(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_0217_Data, NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data);
}


/*********************************************************************************************************************
* Name              :   DataM_MDInfos_Read_BankA_SwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankA_ReadSwIntegrityStatus(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankA, NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankA);
}

/*********************************************************************************************************************
* Name              :   DataM_MDInfos_Read_BankB_SwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankB_ReadSwIntegrityStatus(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankB, NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankB);
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankA_ReadSwCompatibilityStatus(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankA, NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankA);
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankB_ReadSwCompatibilityStatus(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankB, NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankB);
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankA_ReadSwValidFlagStatus(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankA, NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankA);
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankB_ReadSwValidFlagStatus(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankB, NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankB);
}


Std_ReturnType DataM_MDInfos_ReadReprogrammingRequestFlag(uint8 *data)   
{
    return Fbl_DataM_ReadFromNvmBlockVarLength(data, Fbl_DataM_RamMirrorNV_ReprogrammingRequestFlagBlock, NVM_CFG_NV_BLOCK_LENGTH_NV_ExternalReprogrammingRequestFlagBlock);
}