/*********************************************************************************************************************
*
* Description:     
* FileName:        DataM_MetaDataInfos.h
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

#ifndef  DATAM_METADATAINFOS_H
#define  DATAM_METADATAINFOS_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "SAIC_SecM_SWDL.h"
#include "rba_BswSrv.h"
#include "NvM.h"
/*********************************************************************************************************************
*Exported Defines
*********************************************************************************************************************/
#define IMAGEM_PRE_ERASED_STATE_FALSE   0x00U   /*There is some data on the region */
#define IMAGEM_PRE_ERASED_STATE_TRUE    0x0AU   /*Region is erased before */

#define FBL_DATAM_OPERATION_A_BLOCK_PENDING_TIMEOUT     (3000U) /*Timeout of each block in ms*/

#ifndef MEM_COPY
#define MEM_COPY(pDest, pSrc, u32_NumBytes)                 rba_BswSrv_MemCopy(pDest, pSrc, u32_NumBytes)
#endif

#ifndef MEM_SET
#define MEM_SET(pDest, xPattern, u32_NumBytes)              rba_BswSrv_MemSet(pDest, xPattern, u32_NumBytes)
#endif

#ifndef MEM_CMP8
#define MEM_CMP8(xSrc1_pcu8, xSrc2_pcu8, numBytes_u32)      rba_BswSrv_MemCompare8(xSrc1_pcu8, xSrc2_pcu8, numBytes_u32)
#endif


/* The total number of blocks */
#define FBL_DATAM_NUM_NVM_BLOCKS        NVM_PRV_NR_PERSISTENT_IDS
/* The first block shall be used firstly*/
#define FBL_DATAM_NUM_NVM_FIRST_USE     NVM_CFG_FIRST_USED_BLOCK
/* Block ID of user define*/
#define FBL_DATAM_NVM_BLOCK_ID(id)      (id - FBL_DATAM_NUM_NVM_FIRST_USE)
#define FBL_DATAM_BLOCKINDEX_TO_NVID(index)  (index + FBL_DATAM_NUM_NVM_FIRST_USE)


#define PIF_RAMMIRROR_BANKA_IDX(x)  ( (x == 0xF111u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F111_BankA : \
                             (x == 0xF112u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F112_BankA : \
                             (x == 0xF113u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F113_BankA : \
                             (x == 0xF114u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F114_BankA : \
                             (x == 0xF115u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F115_BankA : \
                             (x == 0xF116u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F116_BankA : \
                             (x == 0xF117u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F117_BankA : \
                             (x == 0xF118u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F118_BankA : \
                             (x == 0xF119u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F119_BankA : \
                             (x == 0xF11Au) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11A_BankA : \
                             (x == 0xF11Bu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11B_BankA : \
                             (x == 0xF11Cu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11C_BankA : \
                             (x == 0xF11Du) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11D_BankA : \
                             (x == 0xF11Eu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11E_BankA : \
                             (x == 0xF11Fu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11F_BankA : \
                             NULL_PTR)

#define PIF_RAMMIRROR_BANKB_IDX(x)  ( (x == 0xF111u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F111_BankB : \
                             (x == 0xF112u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F112_BankB : \
                             (x == 0xF113u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F113_BankB : \
                             (x == 0xF114u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F114_BankB : \
                             (x == 0xF115u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F115_BankB : \
                             (x == 0xF116u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F116_BankB : \
                             (x == 0xF117u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F117_BankB : \
                             (x == 0xF118u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F118_BankB : \
                             (x == 0xF119u) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F119_BankB : \
                             (x == 0xF11Au) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11A_BankB : \
                             (x == 0xF11Bu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11B_BankB : \
                             (x == 0xF11Cu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11C_BankB : \
                             (x == 0xF11Du) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11D_BankB : \
                             (x == 0xF11Eu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11E_BankB : \
                             (x == 0xF11Fu) ? \
                             Fbl_DataM_RamMirrorNV_PIF_F11F_BankB : \
                             NULL_PTR)

#define PIF_BLOCKID_BANKA_IDX(x)  ( (x == 0xF111u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F111_BankA : \
                             (x == 0xF112u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F112_BankA : \
                             (x == 0xF113u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F113_BankA : \
                             (x == 0xF114u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F114_BankA : \
                             (x == 0xF115u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F115_BankA : \
                             (x == 0xF116u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F116_BankA : \
                             (x == 0xF117u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F117_BankA : \
                             (x == 0xF118u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F118_BankA : \
                             (x == 0xF119u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F119_BankA : \
                             (x == 0xF11Au) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11A_BankA : \
                             (x == 0xF11Bu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11B_BankA : \
                             (x == 0xF11Cu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11C_BankA : \
                             (x == 0xF11Du) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11D_BankA : \
                             (x == 0xF11Eu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11E_BankA : \
                             (x == 0xF11Fu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11F_BankA : \
                             NULL_PTR)

#define PIF_BLOCKID_BANKB_IDX(x)  ( (x == 0xF111u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F111_BankB : \
                             (x == 0xF112u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F112_BankB : \
                             (x == 0xF113u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F113_BankB : \
                             (x == 0xF114u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F114_BankB : \
                             (x == 0xF115u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F115_BankB : \
                             (x == 0xF116u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F116_BankB : \
                             (x == 0xF117u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F117_BankB : \
                             (x == 0xF118u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F118_BankB : \
                             (x == 0xF119u) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F119_BankB : \
                             (x == 0xF11Au) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11A_BankB : \
                             (x == 0xF11Bu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11B_BankB : \
                             (x == 0xF11Cu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11C_BankB : \
                             (x == 0xF11Du) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11D_BankB : \
                             (x == 0xF11Eu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11E_BankB : \
                             (x == 0xF11Fu) ? \
                             NvMConf_NvMBlockDescriptor_NvM_PIF_F11F_BankB : \
                             NULL_PTR)

#define PIF_BANKA_LENGTH_IDX(x)  ( (x == 0xF111u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F111_BankA : \
                                    (x == 0xF112u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F112_BankA : \
                                    (x == 0xF113u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F113_BankA : \
                                    (x == 0xF114u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F114_BankA : \
                                    (x == 0xF115u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F115_BankA : \
                                    (x == 0xF116u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F116_BankA : \
                                    (x == 0xF117u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F117_BankA : \
                                    (x == 0xF118u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F118_BankA : \
                                    (x == 0xF119u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F119_BankA : \
                                    (x == 0xF11Au) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11A_BankA : \
                                    (x == 0xF11Bu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11B_BankA : \
                                    (x == 0xF11Cu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11C_BankA : \
                                    (x == 0xF11Du) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11D_BankA : \
                                    (x == 0xF11Eu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11E_BankA : \
                                    (x == 0xF11Fu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11F_BankA : \
                                    16u)  

#define PIF_BANKB_LENGTH_IDX(x)  ( (x == 0xF111u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F111_BankB : \
                                    (x == 0xF112u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F112_BankB : \
                                    (x == 0xF113u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F113_BankB : \
                                    (x == 0xF114u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F114_BankB : \
                                    (x == 0xF115u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F115_BankB : \
                                    (x == 0xF116u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F116_BankB : \
                                    (x == 0xF117u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F117_BankB : \
                                    (x == 0xF118u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F118_BankB : \
                                    (x == 0xF119u) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F119_BankB : \
                                    (x == 0xF11Au) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11A_BankB : \
                                    (x == 0xF11Bu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11B_BankB : \
                                    (x == 0xF11Cu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11C_BankB : \
                                    (x == 0xF11Du) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11D_BankB : \
                                    (x == 0xF11Eu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11E_BankB : \
                                    (x == 0xF11Fu) ? \
                                    NVM_CFG_NV_BLOCK_LENGTH_NvM_PIF_F11F_BankB : \
                                    16u)                                                                
/*********************************************************************************************************************
* Exported Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Types
*********************************************************************************************************************/
typedef enum
{
  FBL_DATAM_CMPSTATE_NOT_INIT,
  FBL_DATAM_CMPSTATE_NOT_COMPLETED,
  FBL_DATAM_CMPSTATE_MIRROR_RAM_IS_LOADED
}Fbl_DataM_CmpStateType;


typedef enum
{
    FBL_DATAM_BLOCK_STATUS_SAVED,     /* Saved to dflash */
    FBL_DATAM_BLOCK_STATUS_NOT_SAVED, /* ram mirror modified and nvm write request not sent */
    FBL_DATAM_BLOCK_STATUS_PENDING    /* ram mirror modified and nvm write request sent */
} Fbl_DataM_BlockStatusType;

typedef struct
{

    Fbl_DataM_BlockStatusType   BlockStatus;
    boolean                     NvmBlockFault;
    uint32                      BlockStartTimeStamp;
}Fbl_DataM_NvmBlockStatsType;

typedef struct
{
    uint8 *RamMirror;
    uint8 Size;
    uint16 NvMBlockId;
} Fbl_DataM_BlockDescriptorType;
/*********************************************************************************************************************
* Exported Variables
*********************************************************************************************************************/
extern uint8 Fbl_DataM_RamMirrorNV_ReprogrammingRequestFlagBlock[NVM_CFG_NV_BLOCK_LENGTH_NV_ExternalReprogrammingRequestFlagBlock];
extern uint8 Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankA];
extern uint8 Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankA];
extern uint8 Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankA];
extern uint8 Fbl_DataM_RamMirrorNV_SwIntegrityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankB];
extern uint8 Fbl_DataM_RamMirrorNV_SwCompatibilityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankB];
extern uint8 Fbl_DataM_RamMirrorNV_SwValidFlagStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankB];
extern uint8 Fbl_DataM_RamMirrorNV_F184_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_F184_Data];
extern uint8 Fbl_DataM_RamMirrorNV_F199_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_F199_Data];
extern uint8 Fbl_DataM_RamMirrorNV_0216_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingAttemptCnt_0216_Data];
extern uint8 Fbl_DataM_RamMirrorNV_0217_Data[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data];

extern const uint8 Fbl_DataM_RomDataNV_ReprogrammingRequestFlagBlock[NVM_CFG_NV_BLOCK_LENGTH_NV_ExternalReprogrammingRequestFlagBlock];
extern const uint8 Fbl_DataM_RomDataNV_SWIntegrityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankA];
extern const uint8 Fbl_DataM_RomDataNV_SWCompatibilityStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankA];
extern const uint8 Fbl_DataM_RomDataNV_SwValidFlagStatus_BankA[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankA];
extern const uint8 Fbl_DataM_RomDataNV_SWIntegrityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwIntegrityStatus_BankB];
extern const uint8 Fbl_DataM_RomDataNV_SWCompatibilityStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwCompatibilityStatus_BankB];
extern const uint8 Fbl_DataM_RomDataNV_SwValidFlagStatus_BankB[NVM_CFG_NV_BLOCK_LENGTH_NV_SwValidFlagStatus_BankB];
extern const uint8 Fbl_DataM_RomDataNV_F184[NVM_CFG_NV_BLOCK_LENGTH_NV_F184_Data];
extern const uint8 Fbl_DataM_RomDataNV_F199[NVM_CFG_NV_BLOCK_LENGTH_NV_F199_Data];
extern const uint8 Fbl_DataM_RomDataNV_0216[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingAttemptCnt_0216_Data];
extern const uint8 Fbl_DataM_RomDataNV_0217[NVM_CFG_NV_BLOCK_LENGTH_NV_ProgrammingCnt_0217_Data];

extern boolean Fbl_DataM_RamMirrorLoaded;
extern Fbl_DataM_NvmBlockStatsType Fbl_DataM_NvmBlockStats[FBL_DATAM_NUM_NVM_BLOCKS];
extern Fbl_DataM_BlockDescriptorType Fbl_DataM_NvmBlockInfo[FBL_DATAM_NUM_NVM_BLOCKS];
/*********************************************************************************************************************
* Exported Functions
*********************************************************************************************************************/
/*********************************************************************************************************************
* Name              :   Fbl_DataM_Init
* Description       :   the API is to initiate the DataM component before scheduling.
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern void Fbl_DataM_Init(void);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_DeInit
* Description       :   the API is to de-initiate the DataM component.
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern void Fbl_DataM_DeInit(void);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_MainFunction
* Description       :   the API is the main function of DataM component. This is a signal handling which is the trigger 
                        to write data into flash via Nvm, this API shall be called in the loop infinity.
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern void Fbl_DataM_MainFunction(void);
/*********************************************************************************************************************
* Name              :   FBL_DataM_ReadNvmReprogrammingRequestFlag
* Description       :   Read_xxx for data stored in NvM
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType FBL_DataM_ReadNvmReprogrammingRequestFlag(uint8 *data);
/*********************************************************************************************************************
* Name              :   FBL_DataM_WriteNvmReprogrammingRequestFlag
* Description       :   Write_xxx for data stored in NvM
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType FBL_DataM_WriteNvmReprogrammingRequestFlag(const uint8 *data);
/*********************************************************************************************************************
* Name              :   FBL_DataM_IsPersistedNvMReprogrammingRequestFlag
* Description       :   Get status of blocks to store NvM data
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern boolean FBL_DataM_IsPersistedNvMReprogrammingRequestFlag(void);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_NV_ReprogrammingRequestFlagBlockCallbackFunction
* Description       :   NvM block callback functions
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_DataM_NV_ReprogrammingRequestFlagBlockCallbackFunction(uint8 ServiceId, NvM_RequestResultType JobResult);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_UpdateBlockStatusEvent
* Description       :   The API is to update the status when the writing of a block has been completed.
* Parameters[in]    :   u8ServiceIdP [in] service ID of NVM 
* Parameters[in]    :   JobResultP [in] the job results of NvM refer to #NvM_RequestResultType
* Parameters[in]    :   BlockIndex_u8 [in] block ID of a block refer to #FBL_DATAM_NVM_BLOCK_ID
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern void Fbl_DataM_UpdateBlockStatusEvent(const uint8 u8ServiceIdP, const NvM_RequestResultType JobResultP, const uint8 BlockIndex_u8);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_MultiBlockJobEndNotification
* Description       :   
* Parameters[in]    :   
* Parameters[in]    :   
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern void Fbl_DataM_MultiBlockJobEndNotification(uint8 ServiceId, NvM_RequestResultType JobResult);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_ReadFromNvmBlockVarLength
* Description       :   
* Parameters[in]    :   
* Parameters[in]    :   
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_DataM_ReadFromNvmBlockVarLength (uint8 *  pTo, const uint8 * pFrom, const uint32 size);
/*********************************************************************************************************************
* Name              :   Fbl_DataM_WriteToNvmBlockVarLength
* Description       :   
* Parameters[in]    :   
* Parameters[in]    :   
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_DataM_WriteToNvmBlockVarLength(uint8 * pTo, const uint8 *value, const uint8 blockIndex, const uint8 size);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadApplicationValidFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadApplicationValidFlag(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadPBLValidFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadPBLValidFlag(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadFingerPrintShopCodeBlock
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadFingerPrintShopCodeBlock(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadEcuPartNumber
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadEcuPartNumber(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadSBATicket
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadSBATicket(uint8 *data);
/*********************************************************************************************************************
* Name              :   Std_ReturnType DataM_MDInfos_ReadPrgCounter(uint8 *data)  
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadPrgCounter(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadSwIntegrityStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadSwCompatibilityStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadSwValidFlagStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteProgrammingDateFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteProgrammingDateFlag (const uint8 * data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteApplicationValidFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteApplicationValidFlag (const uint8 * data);
/*********************************************************************************************************************
* Name              :   FBL_DataM_WriteNvmApplicationValid
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType FBL_DataM_WriteNvmApplicationValid(const uint8 *data); 
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WritePostSWDLStatusFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WritePostSWDLStatusFlag (const uint8 * data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteSBATicket
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteEcuPartNumber (tSwapBankTypes bank,const uint8 * data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteSBATicket
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteSBATicket (const uint8 * data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WritePrgCounter
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WritePrgCounter (const uint8 * data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_WriteSwIntegrityStatus (const uint8 * data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_WriteSwCompatibilityStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_WriteSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_WriteSwValidFlagStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_WriteSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankA_WriteSwValidFlagStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_WriteSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankB_WriteSwValidFlagStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankB_WriteSwCompatibilityStatus(const uint8 *data) ;
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankA_WriteSwCompatibilityStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankB_WriteSwIntegrityStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankA_WriteSwIntegrityStatus(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteVIN
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteVIN(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteEcuPrgProcessFileNumber
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteEcuPrgProcessFileNumber(const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_Read_BankA_SwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankA_ReadSwIntegrityStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_Read_BankB_SwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankB_ReadSwIntegrityStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankA_ReadSwCompatibilityStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankB_ReadSwCompatibilityStatus(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankA_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankA_ReadSwValidFlagStatus(uint8 *data);

/*********************************************************************************************************************
* Name              :   DataM_MDInfos_BankB_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_BankB_ReadSwValidFlagStatus(uint8 *data);

/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadVehicleFeatureInfo  
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadVehicleFeatureInfo(uint8 *data) ;
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadEcuHardwareNumber  
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadEcuHardwareNumber(uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WriteSVIF
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WriteSVIF(tSwapBankTypes bank,const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadSVIF  
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadSVIF(tSwapBankTypes bank, uint8 *data);

/*********************************************************************************************************************
* Name              :   DataM_MdInfos_WritePIF
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MdInfos_WritePIF(tSwapBankTypes bank,const uint8 *data);
/*********************************************************************************************************************
* Name              :   DataM_MDInfos_ReadPIF
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType DataM_MDInfos_ReadPIF(tSwapBankTypes bank, uint8 *data);

extern Std_ReturnType DataM_MDInfos_WriteReprogrammingRequestFlag(const uint8 *data);

extern Std_ReturnType DataM_MDInfos_ReadReprogrammingRequestFlag(uint8 *data);
#endif/*DATAM_METADATAINFOS_H*/
