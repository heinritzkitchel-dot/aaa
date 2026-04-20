/*********************************************************************************************************************
*
* Description:     
* FileName:        DataM_MetaDataInfos.c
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
#include "DataM_MetaDataInfos.h"
#include "MemIf.h"
#include "ImageM_Config.h"
#include "NvM_Cfg.h"
#include "Os_TimeServices.h"
#include "BLSM.h"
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

static Fbl_DataM_CmpStateType Fbl_DataM_CmpState = FBL_DATAM_CMPSTATE_NOT_INIT;
Fbl_DataM_NvmBlockStatsType Fbl_DataM_NvmBlockStats[FBL_DATAM_NUM_NVM_BLOCKS];
Fbl_DataM_BlockDescriptorType Fbl_DataM_NvmBlockInfo[FBL_DATAM_NUM_NVM_BLOCKS];
boolean Fbl_DataM_RamMirrorLoaded = FALSE;
/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/
static void Fbl_DataM_WriteBlockProcess(void);
static void Fbl_DataM_RequestWriteBlock(uint16 blockIndex);
/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/
uint8 Fbl_DataM_RamMirrorNV_ReprogrammingRequestFlagBlock[NVM_CFG_NV_BLOCK_LENGTH_NV_ExternalReprogrammingRequestFlagBlock];
uint8 Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankA];
uint8 Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankA];
uint8 Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankA];
uint8 Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankB];
uint8 Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankB];
uint8 Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankB];
uint8 Fbl_DataM_RamMirrorNV_F184_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_F184_Data];
uint8 Fbl_DataM_RamMirrorNV_F199_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_F199_Data];
uint8 Fbl_DataM_RamMirrorNV_0216_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingAttemptCnt_0216_Data];
uint8 Fbl_DataM_RamMirrorNV_0217_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data];

const uint8 Fbl_DataM_RomDataNV_ReprogrammingRequestFlagBlock[NVM_CFG_NV_BLOCK_LENGTH_NV_ExternalReprogrammingRequestFlagBlock]={0};
const uint8 Fbl_DataM_RomDataNV_SWIntegrityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankA]={0};
const uint8 Fbl_DataM_RomDataNV_SWCompatibilityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankA]={0};
const uint8 Fbl_DataM_RomDataNV_SwValidFlagStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankA]={0};
const uint8 Fbl_DataM_RomDataNV_SWIntegrityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankB]={0};
const uint8 Fbl_DataM_RomDataNV_SWCompatibilityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankB]={0};
const uint8 Fbl_DataM_RomDataNV_SwValidFlagStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankB]={0};
const uint8 Fbl_DataM_RomDataNV_F184[NVM_CFG_NV_BLOCK_LENGTH_NV_F184_Data]={0};
const uint8 Fbl_DataM_RomDataNV_F199[NVM_CFG_NV_BLOCK_LENGTH_NV_F199_Data]={0};
const uint8 Fbl_DataM_RomDataNV_0216[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingAttemptCnt_0216_Data]={0};
const uint8 Fbl_DataM_RomDataNV_0217[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data]={0};
/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/



/********************************************************************************************************************
 * NvM block write sync functions
 ********************************************************************************************************************/
/*********************************************************************************************************************
 *  Fbl_DataM_WriteBlockProcess
 ********************************************************************************************************************/
/*! \brief      The API will trigger the write of a block if the status is FBL_DATAM_BLOCK_STATUS_NOT_SAVED
 *  \pre        
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
static void Fbl_DataM_WriteBlockProcess(void)
{
    boolean timeout = FALSE;
    uint16 index;

    for(index = 0; index < FBL_DATAM_NUM_NVM_BLOCKS; index++)
    {
        if(FBL_DATAM_BLOCK_STATUS_PENDING == Fbl_DataM_NvmBlockStats[index].BlockStatus)
        {
            timeout = OS_Timer32_IsElapsed(Fbl_DataM_NvmBlockStats[index].BlockStartTimeStamp, FBL_DATAM_OPERATION_A_BLOCK_PENDING_TIMEOUT);
            if(TRUE == timeout)
            {
                /*rewrite if failed */
                Fbl_DataM_NvmBlockStats[index].BlockStatus = FBL_DATAM_BLOCK_STATUS_NOT_SAVED;
                Fbl_DataM_NvmBlockStats[index].NvmBlockFault = TRUE;
            }
        }
        else if((FBL_DATAM_BLOCK_STATUS_NOT_SAVED == Fbl_DataM_NvmBlockStats[index].BlockStatus) &&
                (FALSE == Fbl_DataM_NvmBlockStats[index].NvmBlockFault))
        {
            /*Nvm Write block request */
            Fbl_DataM_RequestWriteBlock(index);
        }
        else
        {
            /*Nothing to do FBL_DATAM_BLOCK_STATUS_SAVED*/
        }
    }
}
/*********************************************************************************************************************
 *  Fbl_DataM_RequestWriteBlock
 ********************************************************************************************************************/
/*! \brief      Request to write a block.
 *  \pre        
 *  \param[in]  blockIndex block index of user define refer to #FBL_DATAM_NVM_BLOCK_ID
 *  \return     
 ********************************************************************************************************************/
static void Fbl_DataM_RequestWriteBlock(uint16 blockIndex)
{
    Std_ReturnType ret                              = E_NOT_OK;
    const Fbl_DataM_BlockDescriptorType *pBlockInfo = &Fbl_DataM_NvmBlockInfo[blockIndex];
    Fbl_DataM_NvmBlockStatsType *pBlockStats        = &Fbl_DataM_NvmBlockStats[blockIndex];

    /*Start elapse time of a block*/
    OS_Timer32_Start(&pBlockStats->BlockStartTimeStamp);

    /*NVM Writes the block */
    ret = NvM_WriteBlock(pBlockInfo->NvMBlockId, pBlockInfo->RamMirror);

    if(E_OK == ret)
    {
        /* Set status of the block to  FBL_DATAM_BLOCK_STATUS_PENDING*/
        pBlockStats->BlockStatus = FBL_DATAM_BLOCK_STATUS_PENDING;
    }
    else
    {
        /*Stop timestamp of the block */
        OS_Timer32_Stop(&pBlockStats->BlockStartTimeStamp);
    }
}
/*********************************************************************************************************************
 *  Fbl_DataM_Init
 ********************************************************************************************************************/
/*! \brief      the API is to initiate the DataM component before scheduling.
 *  \pre        
 *  \param[in]  none
 *  \return     
 ********************************************************************************************************************/
void Fbl_DataM_Init(void)
{
    uint32 index;
    Fbl_DataM_RamMirrorLoaded = FALSE;
    /*initialize Nvm block stats */
    for(index = 0; index < FBL_DATAM_NUM_NVM_BLOCKS; index++)
    {
        Fbl_DataM_NvmBlockStats[index].BlockStatus          = FBL_DATAM_BLOCK_STATUS_SAVED;
        Fbl_DataM_NvmBlockStats[index].NvmBlockFault        = FALSE;
        Fbl_DataM_NvmBlockStats[index].BlockStartTimeStamp  = 0;
    }
    /*Set State transition to FBL_DATAM_CMPSTATE_RUNNING_MIRROR_NOT_LOADED*/
    Fbl_DataM_CmpState = FBL_DATAM_CMPSTATE_NOT_COMPLETED;
}

/*********************************************************************************************************************
 *  Fbl_DataM_DeInit
 ********************************************************************************************************************/
/*! \brief      the API is to de-initiate the DataM component.
 *  \pre        
 *  \param[in]  none
 *  \return     
 ********************************************************************************************************************/
void Fbl_DataM_DeInit(void)
{
    uint32 index;
    /*initialize Nvm block stats */
    for(index = 0; index < FBL_DATAM_NUM_NVM_BLOCKS; index++)
    {
        Fbl_DataM_NvmBlockStats[index].BlockStatus          = FBL_DATAM_BLOCK_STATUS_SAVED;
        Fbl_DataM_NvmBlockStats[index].NvmBlockFault        = FALSE;
        Fbl_DataM_NvmBlockStats[index].BlockStartTimeStamp  = 0;
        Fbl_DataM_NvmBlockInfo[index].RamMirror             = NULL_PTR;
        Fbl_DataM_NvmBlockInfo[index].Size                  = 0;
        Fbl_DataM_NvmBlockInfo[index].NvMBlockId            = 0;
    }
    /*Set State transition to FBL_DATAM_CMPSTATE_RUNNING_MIRROR_NOT_LOADED*/
    Fbl_DataM_CmpState = FBL_DATAM_CMPSTATE_NOT_INIT;
}
/*********************************************************************************************************************
 *  Fbl_DataM_MainFunction
 ********************************************************************************************************************/
/*! \brief      the API is the main function of DataM component.
 *  \pre        This is a signal handling which is the trigger to write data into flash via Nvm,  this API shall be 
                called in the loop infinity.
 *  \param[in]  none
 *  \return     
 ********************************************************************************************************************/
void Fbl_DataM_MainFunction(void)
{
    switch (Fbl_DataM_CmpState)
    {
        case FBL_DATAM_CMPSTATE_NOT_INIT:
            /*Nothing todo here. consider to implement a sleep transition */
            break;
        case FBL_DATAM_CMPSTATE_NOT_COMPLETED:
            /*check if  ram mirror was loaded*/
            if(TRUE == Fbl_DataM_RamMirrorLoaded)
            {
                /*Change state transition to FBL_DATAM_CMPSTATE_RUNNING_MIRROR_LOADED */
                Fbl_DataM_CmpState = FBL_DATAM_CMPSTATE_MIRROR_RAM_IS_LOADED;
            }
            break;
        case FBL_DATAM_CMPSTATE_MIRROR_RAM_IS_LOADED:
            /*process write block */
            Fbl_DataM_WriteBlockProcess();
            break;

        default:
            break;
    }
}
/*********************************************************************************************************************
 *  Fbl_DataM_DeInit
 ********************************************************************************************************************/
/*! \brief      Nvm Wraper is called by Nvm.
 *  \pre        
 *  \param[in]  cnServiceIdP service ID of Nvm
 *  \param[in]  cnJobResultP job result of Nvm refer to #NvM_RequestResultType
 *  \return     
 ********************************************************************************************************************/
void Fbl_DataM_MultiBlockJobEndNotification (uint8 ServiceId, NvM_RequestResultType JobResult)
{
    if (NVM_SERVICE_ID_READ_ALL == ServiceId)
    {
        Fbl_DataM_RamMirrorLoaded = TRUE;
    }
    /*notify to BLSM to notify a job end*/
    Fbl_BLSM_NfyDataMJobEnd (ServiceId, JobResult);
}
/*********************************************************************************************************************
 *  Fbl_DataM_UpdateBlockStatusEvent
 ********************************************************************************************************************/
/*! \brief      The API is to update the status when the writing of a block has been completed.
 *  \pre        
 *  \param[in]  u8ServiceIdP [in] service ID of NVM 
 *  \param[in]  JobResultP [in] the job results of NvM refer to #NvM_RequestResultType
 *  \param[in]  BlockIndex_u8 [in] block ID of a block refer to #FBL_DATAM_NVM_BLOCK_ID
 *  \return     
 ********************************************************************************************************************/
void Fbl_DataM_UpdateBlockStatusEvent(const uint8 u8ServiceIdP, const NvM_RequestResultType JobResultP, const uint8 BlockIndex_u8)
{
    if(NVM_SERVICE_ID_WRITE_BLOCK == u8ServiceIdP)
    {
        if((NvM_RequestResultType)NVM_REQ_OK == JobResultP)
        {
            /*Set the block status to FBL_DATAM_BLOCK_STATUS_SAVED*/
            Fbl_DataM_NvmBlockStats[BlockIndex_u8].BlockStatus = FBL_DATAM_BLOCK_STATUS_SAVED;
            Fbl_DataM_NvmBlockStats[BlockIndex_u8].NvmBlockFault = FALSE;
        }
        else
        {
            /*Update error of block status to TRUE */
            Fbl_DataM_NvmBlockStats[BlockIndex_u8].NvmBlockFault = TRUE;
        }
    }
    else
    {
        if((NVM_SERVICE_ID_READ_BLOCK   == u8ServiceIdP) ||
            (NVM_SERVICE_ID_READ_ALL    == u8ServiceIdP))
        {
            if(((NvM_RequestResultType)NVM_REQ_INTEGRITY_FAILED    == JobResultP) ||
                ((NvM_RequestResultType)NVM_REQ_NV_INVALIDATED     == JobResultP))
            {
                /*Update error of block status to TRUE */
                Fbl_DataM_NvmBlockStats[BlockIndex_u8].NvmBlockFault = TRUE;
            }
        }
    }
    /*Reset All of Block Infos*/
    Fbl_DataM_NvmBlockInfo[BlockIndex_u8].NvMBlockId    = 0;
    Fbl_DataM_NvmBlockInfo[BlockIndex_u8].RamMirror     = NULL_PTR;
    Fbl_DataM_NvmBlockInfo[BlockIndex_u8].Size          = 0;

    Fbl_DataM_NvmBlockStats[BlockIndex_u8].BlockStartTimeStamp = 0;
}
/*********************************************************************************************************************
 *  Fbl_DataM_ReadFromNvmBlockVarLength
 ********************************************************************************************************************/
/*! \brief      the API is to read data from Nvm ram mirror block.
 *  \pre        
 *  \param[in]  pTo [out] the destination is written to
 *  \param[in]  pFrom [in] the ram mirror block nvm
 *  \param[in]  size [in] size of ram mirror block nvm
 *  \return      Std_ReturnType result is E_OK        - succeeded. E_NOT_OK    - Failed.
 ********************************************************************************************************************/
Std_ReturnType Fbl_DataM_ReadFromNvmBlockVarLength (uint8 *  pTo, const uint8 * pFrom, const uint32 size)
{
    Std_ReturnType ret = E_NOT_OK;
    uint32 index;
    if ((NULL_PTR != pFrom) && (NULL_PTR != pTo) && (TRUE == Fbl_DataM_RamMirrorLoaded))
    {
		for(index = 0; index < size; index++)
		{
			pTo[index] = pFrom[index];
		}
		ret = E_OK;
    }
    return ret;
}

/*********************************************************************************************************************
 *  Fbl_DataM_WriteToNvmBlockVarLength
 ********************************************************************************************************************/
/*! \brief      wrtie to ram mirror block nvm 
 *  \pre        
 *  \param[in]  pTo [out] Ram mirror block
 *  \param[in]  value [in] value to write
 *  \param[in]  blockIndex [in] block id of user define refer #FBL_DATAM_NVM_BLOCK_ID
 *  \param[in]  size [in]
 *  \return     Std_ReturnType result is E_OK        - succeeded.E_NOT_OK    - Failed.
 ********************************************************************************************************************/
Std_ReturnType Fbl_DataM_WriteToNvmBlockVarLength(uint8 * pTo, const uint8 *value, const uint8 blockIndex, const uint8 size)
{
    Std_ReturnType ret = E_NOT_OK;
    uint8 index;
    boolean isChanged = FALSE;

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
            Fbl_DataM_NvmBlockStats[blockIndex].BlockStatus = FBL_DATAM_BLOCK_STATUS_NOT_SAVED;
            /*Update Block Info*/
            Fbl_DataM_NvmBlockInfo[blockIndex].RamMirror = pTo;
            Fbl_DataM_NvmBlockInfo[blockIndex].NvMBlockId = FBL_DATAM_BLOCKINDEX_TO_NVID(blockIndex); 
            Fbl_DataM_NvmBlockInfo[blockIndex].Size = size;
        }
        ret = E_OK;
    }
    return ret;
}
