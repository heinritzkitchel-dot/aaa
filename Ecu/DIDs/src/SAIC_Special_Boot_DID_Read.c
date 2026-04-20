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
#include "Rte.h"
#include "DataM_MetaDataInfos.h"
#include "SAIC_Special_Boot_DID.h"
#include "FBL_BootM.h"
#include "SAIC_SecM_SWDL.h"
#include "SAIC_SecM_Common.h"
#include "ImageM_ImageContext.h"
#include "SAIC_SecM_Startup.h"
#include "ImageM_ImageDualBank.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
/*DID F194 address and length*/
#define APPL_SupplierECUSoftwareReferenceNumber_ADDR		(0x803FFFD0UL)
#define APPL_SupplierECUSoftwareReferenceNumber_LENG		(10u)

/*DID F1A0 address and length*/
#define APPL_ECUApplicationSoftwareNumber_ADDR				(0x803FFFDAUL)
#define APPL_ECUApplicationSoftwareNumber_LENG				(5u)

/*DID F1A1 address and length*/
#define APPL_ECUCalibrationSoftwareNumber_ADDR				(0x803FFFDFUL)
#define APPL_ECUCalibrationSoftwareNumber_LENG				(5u)

/*DID F1A2 address and length*/
#define APPL_ECUNCFReferenceNumber_ADDR						(0x803FFFE4UL)
#define APPL_ECUNCFReferenceNumber_LENG						(8u)

/*DID F1A5 address and length*/
#define APPL_ECUIndexInformation_ADDR						(0x803FFFECUL)
#define APPL_ECUIndexInformation_LENG						(3u)
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/
#define DID_F180_LENGTH                               (8u)
#define DID_F181_LENGTH                               (8u)

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
static const uint8 Bootloader_F180_Reference_Number[DID_F180_LENGTH] = 
{
    0x01u,                         /* Position 1: Number of Modules (1) */
    0x01u,                         /* Position 2: Module ID 1 (e.g., Boot) */
    0x01u, 0x70u, 0x32u, 0xFCu,    /* Position 3-6: Part Number 1 (ASCII '') */
    0x42u, 0x30u                   /* Position 7-8: Alpha Code 1 (ASCII 'B0') */
};
static const uint8 Asw_Identification_F181[DID_F181_LENGTH] = 
{
        0x01u,                         /* Position 1: Number of App Modules (1) */
        0x01u,                         /* Position 2: Module ID 1 */
        0x01u, 0x70u, 0x32u, 0xFCu,    /* Position 3-6: App Part Number 1 (Placeholders) */
        0x42u, 0x30u                   /* Position 7-8: App Alpha Code 1 (e.g., "00") */
};
static const uint8 End_Model_Part_Num_F1CB[4u] = 
{
        0x00u, 0xF8u, 0x32u, 0xEDu /* Decimal 16265965*/
};
static const uint8 Base_Model_Part_Num_F1CC[4u] = 
    {
        0x00u, 0xF8u, 0x32u, 0xEDu /* Decimal 16265965*/
    };

uint16 g_ProgrammingErrorCode = 0x0000u;/*Programming Error Code (PEC) variable */
uint16 g_BootInitStatus = 0x0000u;/* BootInitStatus BIS variable*/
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
*                                            SVW HDU 260 DID                                                         *
*********************************************************************************************************************/

/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF180_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF180_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;

	MEM_COPY(Data,&Bootloader_F180_Reference_Number[0],DID_F180_LENGTH);	

	return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF181_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF181_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;

    uint8 index;
     /* Copy 8 bytes of identification data to the response buffer */
    for (index = 0u; index < DID_F181_LENGTH; index++)
    {
        Data[index] = Asw_Identification_F181[index];
    }
    return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF182_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF182_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;

    uint8 index;
    /* Copy 8 bytes of identification data to the response buffer */
    for (index = 0u; index < DID_F181_LENGTH; index++)
    {
        Data[index] = Asw_Identification_F181[index];
    }

    return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF1B0_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF1B0_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;
	Data[0] = 0x40u;
	return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF1CB_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF1CB_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;
	Data[0] = End_Model_Part_Num_F1CB[0];
    Data[1] = End_Model_Part_Num_F1CB[1];
    Data[2] = End_Model_Part_Num_F1CB[2];
    Data[3] = End_Model_Part_Num_F1CB[3];

    return E_OK;
}

/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF1CC_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF1CC_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;
	Data[0] = Base_Model_Part_Num_F1CC[0];
    Data[1] = Base_Model_Part_Num_F1CC[1];
    Data[2] = Base_Model_Part_Num_F1CC[2];
    Data[3] = Base_Model_Part_Num_F1CC[3];

    return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_Did0215_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_Did0215_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;

	uint8 lCurrActBank = Get_ActiveBank;
	*Data = lCurrActBank;

	return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF0F0_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF0F0_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;
    uint8 udsState = PSI_UDS_STATE_INVALID; /* 初始化默认值，符合 Rule 9.1 */
    
    /* 1. 按字节读取 - 保持 volatile 确保硬件直接访问 */
    uint8 byte0 = HW_READ_U8(0x803F0000UL);
    uint8 byte1 = HW_READ_U8(0x803F0001UL);

    /* 2. Concatenate into 16-bit Big-Endian value: (0xAA << 8) | 0x00 = 0xAA00 */
    uint16 rawPsiBE = (uint16)((uint16)byte0 << 8u) | (uint16)byte1;

    /* 3. Assign Partition Number (0x01 = Main Processor Application) */
    Data[0] = 0x01u; 

    /* 4. Status Mapping Logic */
    if (rawPsiBE == PSI_RAW_VAL_VALID)
    {
        udsState = PSI_UDS_STATE_VALID;/* Status: Valid Programming Present */
    }
    else if (rawPsiBE == PSI_RAW_VAL_REVOKED)
    {
        udsState = PSI_UDS_STATE_REVOKED;/* Status: Programming has been revoked */
    }
    else
    {
        udsState = PSI_UDS_STATE_INVALID;/* Status: Invalid (covers 0xFFFF and all other unexpected values) */
    }
	/* 5. Fill response buffer with the mapped status */
    Data[1] = udsState;

    return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF0F1_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF0F1_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
    (void)OpStatus;
    uint16 currentPec = g_ProgrammingErrorCode;/* Create a local snapshot for atomic-like consistency during byte extraction */

    Data[0] = (uint8)((uint16)(currentPec >> 8u) & 0xFFu);/* 1. Extract High Byte for Data[0] (UDS Big-Endian requirement) */
    Data[1] = (uint8)(currentPec & 0xFFu);/* 2. Extract Low Byte for Data[1] */

    return E_OK;

}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF0F2_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF0F2_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;
	uint16 currentBis = g_BootInitStatus;
	Data[0] = (uint8)((uint16)(currentBis >> 8u) & 0xFFu);
	Data[1] = (uint8)(currentBis & 0xFFu);
	return E_OK;
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF0F4_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF0F4_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
//return Fbl_DataM_ReadFromNvmBlockVarLength(Data, Fbl_DataM_RamMirrorNV_SBATicket, NVM_CFG_NV_BLOCK_LENGTH_NVM_SBATicket);
}
/*********************************************************************************************************************
* Name              :   ReadFunc_DspData_DidF0F6_Data
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
Std_ReturnType ReadFunc_DspData_DidF0F6_Data (Dcm_OpStatusType OpStatus,uint8 * Data)
{
	(void)OpStatus;

    /* 1. 定义起始地址指针 (不使用读取宏，直接转换地址) */
	volatile uint8 * const pSubjectNameAddr = Subject_NAME_PHY_ADDR;
    volatile uint8 * const pEcuNameAddr = ECU_NAME_PHY_ADDR;
    
    uint8 index;

    /* 2. 前 16 字节填充 (Subject Name) */
    for (index = 0u; index < 16u; index++)
    {
        Data[index] = pSubjectNameAddr[index];
    }

    /* 3. 后 8 字节：从起始地址往后偏移读取 (ECU Name) */
    for (index = 0u; index < 8u; index++)
    {
        /* pEcuNameAddr[0] 读的就是 0x800A0006 */
        /* pEcuNameAddr[7] 读的就是 0x800A000D */
        Data[16u + index] = pEcuNameAddr[index];
    }

    return E_OK;
}