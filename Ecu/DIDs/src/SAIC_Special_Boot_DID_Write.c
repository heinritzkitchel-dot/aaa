/*********************************************************************************************************************
*
* Description:     
* FileName:        SAIC_Special_DID_Read.c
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
#include "DataM_MetaDataInfos.h"
#include "SAIC_Special_Boot_DID.h"
#include "SAIC_SecM_Common.h"
#include "ImageM_ImageContext.h"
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
extern Std_ReturnType Fbl_DataM_SynchWriteToNvmBlockVarLength(uint8 * pTo, const uint8 *value, const uint8 blockIndex, const uint32 size);
/*********************************************************************************************************************
* Name              :   WriteFunc_DspData_DidF184_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType WriteFunc_DspData_DidF184_Data (const uint8 * Data,Dcm_OpStatusType OpStatus,Dcm_NegativeResponseCodeType * ErrorCode)
{
    Std_ReturnType Ret = E_NOT_OK;
    uint8  buffer[2];
    uint16 PrgCounter_Cur;

    DataM_MDInfos_ReadPrgAttemptCounter(&buffer[0]);
    PrgCounter_Cur = (((uint16)(buffer[0]<<8)) | ((uint16)(buffer[1])));

    if(E_OK == SWDL_CheckPrgCounter(&PrgCounter_Cur))
    {
        Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_F184_Data,
                                                    Data,
                                                    FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_F184_Data),
                                                    NVM_CFG_NV_BLOCK_LENGTH_NV_F184_Data); 

        if( E_OK == Ret)
        {
            PrgCounter_Cur += 1;
            buffer[0] = (uint8)((PrgCounter_Cur&0xFF00)>>8);
            buffer[1] = (uint8)( PrgCounter_Cur&0x00FF);
            (void)DataM_MdInfos_WritePrgAttemptCounter(&buffer[0]);
        }
    }

    return Ret;
}
/*********************************************************************************************************************
* Name              :   WriteFunc_DspData_DidF199_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType WriteFunc_DspData_DidF199_Data (const uint8 * Data,Dcm_OpStatusType OpStatus,Dcm_NegativeResponseCodeType * ErrorCode)
{
    Std_ReturnType Ret = E_NOT_OK;
    uint8  buffer[2];
    uint16 PrgCounterRead = 0;

    Ret = Fbl_DataM_SynchWriteToNvmBlockVarLength(  (uint8 *)Fbl_DataM_RamMirrorNV_F199_Data,
                                                Data,
                                                FBL_DATAM_NVM_BLOCK_ID(NvMConf_NvMBlockDescriptor_NV_F199_Data),
                                                NVM_CFG_NV_BLOCK_LENGTH_NV_F199_Data); 

    if( E_OK == Ret)
    {
        if(E_OK == DataM_MDInfos_ReadPrgCounter(&buffer[0]))
        {
            PrgCounterRead = (((uint16)(buffer[0]<<8)) | ((uint16)(buffer[1])));
        }

        PrgCounterRead += 1;
        buffer[0] = (uint8)((PrgCounterRead&0xFF00)>>8);
        buffer[1] = (uint8)( PrgCounterRead&0x00FF);
        (void)DataM_MdInfos_WritePrgCounter(&buffer[0]);
    }

    return Ret;
}
