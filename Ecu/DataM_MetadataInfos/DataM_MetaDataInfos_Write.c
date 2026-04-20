#include "Dcm.h"
#include "DataM_MetaDataInfos.h"
#include "MemIf.h"
#include "ImageM_Config.h"
#include "SAIC_SecM_SWDL.h"

extern uint16 FBL_AppDownLoadFlag;
/***********************************************************************************************************************************************************
 * NvM block IsPersisted functions
 **********************************************************************************************************************************************************/

/*********************************************************************************************************************
* Name              :   FBL_DataM_IsPersistedNvMReprogrammingRequestFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
boolean FBL_DataM_IsPersistedNvMReprogrammingRequestFlag(void)                                                                      /* PRQA S 1503 */
{
    boolean retVal = FALSE;
    Fbl_DataM_NvmBlockStatsType *NvMBlockState = &Fbl_DataM_NvmBlockStats[FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ExternalReprogrammingRequestFlagBlock)];

    if((NvMBlockState->BlockStatus == FBL_DATAM_BLOCK_STATUS_SAVED) && (NvMBlockState->NvmBlockFault == FALSE))
    {
        retVal = TRUE;
    }
    return retVal;
}


/**
 * @brief wrtie to ram mirror block nvm 
 *
 * @param pTo [out] Ram mirror block
 * @param value [in] value to write
 * @param blockIndex [in] block id of user define refer #FBL_DATAM_NVM_BLOCK_ID
 * @param size [in]
 * @return Std_ReturnType result is E_OK        - succeeded.
 *                                  E_NOT_OK    - Failed.
 */
/*********************************************************************************************************************
* Name              :   Fbl_DataM_SynchWriteToNvmBlockVarLength
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType Fbl_DataM_SynchWriteToNvmBlockVarLength(uint8 * pTo, const uint8 *value, const uint8 blockIndex, const uint32 size)
{
    Std_ReturnType ret = E_NOT_OK;
    uint32 index;
    boolean isChanged = FALSE;
    NvM_Rb_StatusType NvMStatus;
    MemIf_StatusType MemIfStatus;
    const Fbl_DataM_BlockDescriptorType *pBlockInfo = &Fbl_DataM_NvmBlockInfo[blockIndex];

    if((NULL_PTR != pTo) && (NULL_PTR != value) && (size > (uint8)0))
    {
        /*verify value change */
        for(index = 0; index < size; index++)
        {
            if(pTo[index] != value[index])
            {
                isChanged = TRUE;
                break;
            }
        }
        if(TRUE == isChanged)
        {
            for(index = 0; index < size; index++)
            {
                pTo[index] = value[index];
            }
            /*Update status as FBL_DATAM_BLOCK_STATUS_NOT_SAVED*/
                /*NVM Writes the block */
            /*Update Block Info*/
            Fbl_DataM_NvmBlockInfo[blockIndex].RamMirror = pTo;
            Fbl_DataM_NvmBlockInfo[blockIndex].NvMBlockId = FBL_DATAM_BLOCKINDEX_TO_NVID(blockIndex);               /* PRQA S 4491 */
            Fbl_DataM_NvmBlockInfo[blockIndex].Size = size;
            NvM_WriteBlock(pBlockInfo->NvMBlockId, pBlockInfo->RamMirror);                                          /* PRQA S 3200 */
            do {
                NvM_MainFunction();
                MemIf_Rb_MainFunction();

                NvM_Rb_GetStatus(&NvMStatus);                                                                       /* PRQA S 3200 */
                MemIfStatus = MemIf_Rb_GetStatus();
            } while ( (NvMStatus == NVM_RB_STATUS_BUSY ) || (MemIfStatus == MEMIF_BUSY));   
        }
        ret = E_OK;
    }
    return ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WritePrgAttemptCounter
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MdInfos_WritePrgAttemptCounter (const uint8 * data)                                     /* PRQA S 1503 */
{
  Std_ReturnType Ret;
  Ret = Fbl_DataM_WriteToNvmBlockVarLength(Fbl_DataM_RamMirrorNV_0216_Data, 
                                            data, 
                                            FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ProgrammingAttemptCnt_0216_Data), 
                                            NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingAttemptCnt_0216_Data);
                                            
  return Ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WritePrgCounter
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MdInfos_WritePrgCounter (const uint8 * data)                                     /* PRQA S 1503 */
{
  Std_ReturnType Ret;
  Ret = Fbl_DataM_WriteToNvmBlockVarLength(Fbl_DataM_RamMirrorNV_0217_Data, 
                                            data, 
                                            FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ProgrammingCnt_0217_Data), 
                                            NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data);
                                            
  return Ret;
}
/*********************************************************************************************************************
* Name              :   FBL_DataM_WriteNvmReprogrammingRequestFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType FBL_DataM_WriteNvmReprogrammingRequestFlag (const uint8 * data)                                                  /* PRQA S 1503 */
{
  Std_ReturnType Ret = E_OK;
  
  FBL_AppDownLoadFlag = 0;

  return Ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankA_WriteSwIntegrityStatus(const uint8 *data)   
{
  Std_ReturnType Ret;

  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankA,
                                                data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwIntegrityStatus_BankA),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankA);   
  return Ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankB_WriteSwIntegrityStatus(const uint8 *data)   
{
  Std_ReturnType Ret;

  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankB,
                                                data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwIntegrityStatus_BankB),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankB);   
  return Ret;                                               
}

/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankA_WriteSwCompatibilityStatus(const uint8 *data)   
{
  Std_ReturnType Ret;

  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankA,
                                                data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwCompatibilityStatus_BankA),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankA);                                             
  return Ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankB_WriteSwCompatibilityStatus(const uint8 *data)   
{
  Std_ReturnType Ret;

  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankB,
                                                data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwCompatibilityStatus_BankB),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankB);                                             
  return Ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_WriteSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankA_WriteSwValidFlagStatus(const uint8 *data)   
{
  Std_ReturnType Ret;

  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankA,
                                                data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwValidFlagStatus_BankA),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankA);                                              
  return Ret;
}
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_WriteSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType DataM_MDInfos_BankB_WriteSwValidFlagStatus(const uint8 *data)   
{
  Std_ReturnType Ret;
  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankB,
                                              data,
                                              FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_SwValidFlagStatus_BankB),
                                              NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankB);                                            
  return Ret;
}


Std_ReturnType DataM_MDInfos_WriteReprogrammingRequestFlag(const uint8 *data)   
{
  Std_ReturnType Ret;

  Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_ReprogrammingRequestFlagBlock,
                                                data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_ExternalReprogrammingRequestFlagBlock),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_ExternalReprogrammingRequestFlagBlock);   
  return Ret;
}