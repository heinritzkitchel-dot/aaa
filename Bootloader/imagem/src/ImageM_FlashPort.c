/*********************************************************************************************************************
*
* Description:     ProgM module private configuration implementation
* FileName:        ImageM_FlashPort.c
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

#define BOOTLOADER_COMPONENT_ARCHITECTURE   2
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/

#include "ImageM_FlashPort.h"
#include "SBL_Flash.h"
#include "rba_BswSrv.h"
#include "EcuMgt.h"
#include "ImageM_Config.h"
#include "ImageM_ImageDualBank.h"
#include "ImageM_FlashArea.h"
#include "ImageM_Det.h"
#include "ImageM_ImageContext.h"
#include "ImageM_ImageDualBank.h"
#include "DataM_MetaDataInfos.h"
#if (BOOTLOADER_COMPONENT_ARCHITECTURE == 2)
#include "SBL_Flash.h"
#else 
#include "FlsLoader.h"
#endif

/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/

extern uint8 gFlashDrive_loaded_flg;
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
/** \brief Bootloader in Bank-A**/
const ImageM_FlashAreaType PrimarySlotFlashBootloader = {                               /* PRQA S 1504, 3408 */
    .Address = IMAGEM_FBL_REGION_START_ADDRESS,
    .DeviceId = IMAGEM_FLASH_DEVICE_INTERNAL_FLASH,                                     /* PRQA S 4424 */
    .FaId = IMAGEM_IMAGE_PRIMARY(0),                                                    /* PRQA S 3391, 1843 */
    .Pad = 0,
    .Size = IMAGEM_FBL_REGION_SIZE,
};

/** \brief Bootloader in Bank-B**/
const ImageM_FlashAreaType SecondarySlotFlashBootloader = {                             /* PRQA S 1504, 3408 */
    .Address = IMAGEM_FBL_BANKB_REGION_START_ADDRESS,
    .DeviceId = IMAGEM_FLASH_DEVICE_INTERNAL_FLASH,                                     /* PRQA S 4424 */
    .FaId = IMAGEM_IMAGE_SECONDARY(0),      /* PRQA S 3391, 1843 */
    .Pad = 0,
    .Size = IMAGEM_FBL_BANKB_REGION_SIZE,
};
/** \brief App and CAL in Bank-A**/
const ImageM_FlashAreaType PrimarySlotAppCal = {                                        /* PRQA S 1504, 3408 */
    .Address = IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_START_ADDRESS,
    .DeviceId = IMAGEM_FLASH_DEVICE_INTERNAL_FLASH,                                     /* PRQA S 4424 */
    .FaId = IMAGEM_IMAGE_PRIMARY(1),                                                    /* PRQA S 3391, 1843 */
    .Pad = 0,
    .Size = IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_SIZE,
};

/** \brief App and Cal in Bank-B**/
const ImageM_FlashAreaType SecondarySlotAppCal = {                                 /* PRQA S 1504, 3408 */
    .Address = IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_START_ADDRESS,
    .DeviceId = IMAGEM_FLASH_DEVICE_INTERNAL_FLASH,                                     /* PRQA S 4424 */
    .FaId = IMAGEM_IMAGE_SECONDARY(1),                                                  /* PRQA S 3391, 1843 */
    .Pad = 0,
    .Size = IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_SIZE,
};

/** \brief FlashDriver**/
const ImageM_FlashAreaType ImageM_FlashDriver = {                                               /* PRQA S 1504, 3408 */
    .Address = IMAGEM_SBL_REGION_START_ADDRESS,
    .DeviceId = IMAGEM_FLASH_DEVICE_INTERNAL_FLASH,                                     /* PRQA S 4424 */
    .FaId = IMAGEM_IMAGE_PRIMARY(2),                                                    /* PRQA S 3391, 1843 */
    .Pad = 0,
    .Size = IMAGEM_SBL_REGION_SIZE,
};

/** \brief There are total 6 Image Region Information available here**/
const ImageM_FlashAreaType *ImageM_FlashPort_AreaMap[] =                                /* PRQA S 1514, 3408 */
{
    &PrimarySlotFlashBootloader,
    &SecondarySlotFlashBootloader,
    &PrimarySlotAppCal,
    &SecondarySlotAppCal,
    &ImageM_FlashDriver,
};

#if (BOOTLOADER_COMPONENT_ARCHITECTURE == 2)
static FlashParamType FlashParam = {FlashFailed, UnInitialized, 0, 0, NULL_PTR};
#endif

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/
/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

static const ImageM_FlashAreaType* ImageM_FlashPort_Prv_AreaSearch(uint8 Id)
{
    const ImageM_FlashAreaType *FlsArea = NULL_PTR;
    for (uint8 idx = 0; idx < ARRAY_SIZE(ImageM_FlashPort_AreaMap); idx++)                                              /* PRQA S 3397 */
    {
        if (ImageM_FlashPort_AreaMap[idx]->FaId == Id)
        {
            FlsArea = ImageM_FlashPort_AreaMap[idx];
            break;
        }
    }
    return FlsArea;
}


static boolean ImageM_FlashPort_IsAddrBelongBankA(uint32 InAddress)
{
    boolean Ret = FALSE;
    if ((InAddress & IMAGEM_FLASH_BANK_MASK) < IMAGEM_FLASH_BANK_A_MASK)
    {
        Ret = TRUE;
    }
    return Ret;
}

static uint32 ImageM_FlashPort_ConvertAddrToNonCached(uint32 Addr)
{
    /*Convert address to non-cached */
        if((Addr & IMAGEM_FLASH_CACHE_MASK) == IMAGEM_FLASH_CACHE_RANGE)
        {
            Addr |= IMAGEM_FLASH_NON_CACHE_RANGE;
            
        }
    return Addr;
}

uint32 ImageM_FlashPort_ConvertAddressByActiveBank(uint32 InAddress)        /* PRQA S 1505 */
{
    uint8 SwapCfg = 0U;
    uint32 OutAddress = InAddress;
    SwapCfg = ImageM_ImageUpdate_GetActiveBank();
	switch (SwapCfg)
	{
		case 0u: /*Active bank is A */
		case 1u: /*Active bank is A */ 
        case 2u: /*Active bank is A */
            if (ImageM_FlashPort_IsAddrBelongBankA(InAddress))    /*If Address is Bank A, then convert to bank B */     /* PRQA S 3344 */
            {
                OutAddress = InAddress + IMAGEM_FLASH_BANK_AB_OFFSET;
            }
			break;
        #if 0    
        case 2u: /*Active Bank is Bank B */
            if (!ImageM_FlashPort_IsAddrBelongBankA(InAddress))    /*If Address is Bank A, then keep it */      /* PRQA S 4558 */
            {
                OutAddress = InAddress - IMAGEM_FLASH_BANK_AB_OFFSET;
            }
			break;
        #endif     
		default:
			break;		
	}
    return OutAddress;
}
/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
/**
 * @brief Open the flash area base on flash area id and return the pointer to the area
 * 
 * @ DaID flash area idea
 * @param FlashAreaPtr pointer to area 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_FlashPort_Open(uint8 FaID, const ImageM_FlashAreaType **FlashAreaPtr)                                 /* PRQA S 1503 */
{
    Std_ReturnType ret = E_NOT_OK;

    *FlashAreaPtr =  ImageM_FlashPort_Prv_AreaSearch(FaID);
    if(*FlashAreaPtr!=NULL_PTR)
    {
        ret = E_OK;
    }
    return ret;
}

void ImageM_FlashPort_Close(const ImageM_FlashAreaType *FlashAreaPtr)                                                       /* PRQA S 1503 */
{
    if (FlashAreaPtr != NULL_PTR)
    {
        FlashAreaPtr = NULL_PTR;
    }
    else
    {
        IMAGEM_REPORT_ERROR_NO_CONDITON(1,1);
    }
}


Std_ReturnType ImageM_FlashPort_Write(const ImageM_FlashAreaType *FlashAreaPtr,                                             /* PRQA S 1503 */
                                            uint32 Offset,
                                            const uint8 *Src,
                                            uint32 Len)
{
    uint32 startAddr = 0;
    Std_ReturnType ret = E_OK;

    startAddr = FlashAreaPtr->Address + Offset;
    IMAGEM_REPORT_ERROR_NOK((Src==NULL_PTR), 2, 1);
    IMAGEM_REPORT_ERROR_NOK((startAddr + Len > FlashAreaPtr->Address + FlashAreaPtr->Size), 2, 1);              /* PRQA S 3397 */
    IMAGEM_REPORT_ERROR_NOK((Len % IMAGEM_FLASH_MIN_OF_BYTE_TO_WRITE != 0), 2, 1);                              /* PRQA S 3389, 3397, 1843 */

    if (FlashAreaPtr->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    {
#if (BOOTLOADER_COMPONENT_ARCHITECTURE == 2)
        FlashParam.address = startAddr;
        FlashParam.length = Len;
//        FlashParam.length = Len/2u;
        FlashParam.data = Src;
        //EcuMgt_EnableAllInterrupt();                                                                                              /* PRQA S 3200 */
//        SuspendAllInterrupts();                                                                                              /* PRQA S 3200 */
//        FLASH_DRIVER_WRITE(IMAGEM_SBL_REGION_START_ADDRESS, &FlashParam);
//        FlashParam.address = startAddr + Len/2u;
//        FlashParam.data = (uint8*)((uint32)Src + Len/2u);
        FLASH_DRIVER_WRITE(IMAGEM_SBL_REGION_START_ADDRESS, &FlashParam);                                                                                             /* PRQA S 3200 */
#endif
    }
    else
    {
        ret = E_NOT_OK;
        //not supported  
    } 
    
    return ret;
}


    /*Convert address to bank B if address is in bank A */

    /*Convert address to non-cached */
            


Std_ReturnType ImageM_FlashPort_Erase(const ImageM_FlashAreaType *FlashAreaPtr,                                  /* PRQA S 1503 */       
                                            uint32 Offset,
                                            uint32 Len)
{
    uint32 startAddr = 0;
    Std_ReturnType ret = E_OK;
    startAddr = FlashAreaPtr->Address + Offset;
    IMAGEM_REPORT_ERROR_NOK((startAddr + Len > FlashAreaPtr->Address + FlashAreaPtr->Size), 3, 1);      /* PRQA S 3397 */
    IMAGEM_REPORT_ERROR_NOK((FlashAreaPtr==NULL_PTR), 3, 1);                                            /* PRQA S 3397, 1843 */
    if (FlashAreaPtr->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    { 
#if (BOOTLOADER_COMPONENT_ARCHITECTURE == 2)
        FlashParam.address = startAddr;
        FlashParam.length = Len;
 
        /*Notes: Number of sectors should lie within singal Flash bank, Erase operation across the Flash banks is not supported*/
        if(FlashAreaPtr->FaId == IMAGEM_IMAGE_APP_CAL_ID)
        {
            IMAGEM_REPORT_ERROR_NOK((Len % IMAGEM_FLASH_MIN_OF_SECTOR_SIZE != 0), 3, 1); 

            if(gFlashDrive_loaded_flg == 0)
            {
             //   ret = E_NOT_OK;
            }
            /*Decrypt FlsLoader driver and copy to RAM*/
            (void) ImageM_CopyDrvToRam();
            ImageM_FlashPort_Init();

            FlashParam.address = startAddr;
            FlashParam.length = 0x260000;
            // Wdg_17_Scu_SetTriggerCondition(10000);
            // SuspendAllInterrupts();
            FLASH_DRIVER_ERASE(IMAGEM_SBL_REGION_START_ADDRESS, &FlashParam);
            if(FlashParam.errorcode != FlashOk)
            {
                ret = E_NOT_OK;
            }
            FlashParam.address = 0x80300000;
            FlashParam.length = 0x100000;
            FLASH_DRIVER_ERASE(IMAGEM_SBL_REGION_START_ADDRESS, &FlashParam);
            if(FlashParam.errorcode != FlashOk)
            {
                ret |= E_NOT_OK;
            }
        }
        /*Flashdriver Process*/
        else if (FlashAreaPtr->FaId == IMAGEM_IMAGE_FLASHDRV_ID)
        {
            
        }
        /*Un-support FaId process*/
        else
        {
            /*Supported FaId is not valid yet, return NRC*/
        }                                                                                                                  
#endif                                                                                                                      
    }
    else
    {
        ret = E_NOT_OK;
        //not supported  
    }

    return ret; 
}


Std_ReturnType ImageM_FlashPort_GetSectors(uint8 FaId,                                                                                  /* PRQA S 1503 */
                                                uint32 *OutNumSectorsPtr,
                                                ImageM_FlashSectorType *OutSectorsPtr)
{
    Std_ReturnType ret = E_NOT_OK;
    const ImageM_FlashAreaType *FlsArea = NULL_PTR;
    uint32 sectorSize = FLASH_SECTOR_SIZE;
    uint32 sectorNum = 0;

    FlsArea = ImageM_FlashPort_Prv_AreaSearch(FaId);
    IMAGEM_REPORT_ERROR_NOK((FlsArea==NULL_PTR), 4, 1);
    
    
    if (FlsArea->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    {
        for (uint32 off = 0; off < FlsArea->Size; off += sectorSize)
        {
            OutSectorsPtr[sectorNum].Offset = off;
            OutSectorsPtr[sectorNum].Size = sectorSize;
            sectorNum++;
        }
        *OutNumSectorsPtr = sectorNum;
    }
    else
    {
        //not supported now
    }
    if(OutSectorsPtr != NULL_PTR)
    {
        ret = E_OK;
    }
    return ret;
}

uint32 ImageM_FlashPort_GetSectorOffset(ImageM_FlashSectorType *FlashSector)                                            /* PRQA S 3673, 1503 */
{
    return FlashSector->Offset;
}

uint32 ImageM_FlashPort_GetSectorSize(ImageM_FlashSectorType *FlashSector)                                              /* PRQA S 3673, 1503 */
{
    return FlashSector->Size;
}

uint32 ImageM_FlashPort_GetAreaSize(const ImageM_FlashAreaType *FlashAreaPtr)                                           /* PRQA S 1503 */
{
    return FlashAreaPtr->Size;
}

uint8 ImageM_FlashPort_GetFlashAreaId(ImageM_SlotType Slot, uint8 ImageIndex)                                           /* PRQA S 1503 */
{
    uint8 FaId = IMAGEM_FLASH_AREA_UNDEFINE;
    switch (Slot)
    {
        case IMAGEM_PRIMARY_SLOT:
            FaId = IMAGEM_IMAGE_PRIMARY(ImageIndex);                                                    /* PRQA S 3391, 1863 */
            break;
        case IMAGEM_SECONDARY_SLOT:
            FaId = IMAGEM_IMAGE_SECONDARY(ImageIndex);                                                  /* PRQA S 3391, 1863 */
            break;
        default:
             break;
    }
    return FaId;
}

uint8 ImageM_FlashPort_GetImageIdxByFaId(uint8 FaId)        /* PRQA S 1503 */
{
    uint8 ImageIdx;
    for (ImageIdx = 0; ImageIdx < IMAGEM_IMAGE_NUMBER; ImageIdx++)
    {
        if ((FaId == IMAGEM_IMAGE_PRIMARY(ImageIdx)) || (FaId == IMAGEM_IMAGE_SECONDARY(ImageIdx)))     /* PRQA S 3391 */
        {
            break;
        }
    }
    return ImageIdx;
}

uint32 ImageM_FlashPort_Align(const ImageM_FlashAreaType *FlashAreaPtr)                                                     /* PRQA S 1503 */
{
    uint32 Align = 0;
    IMAGEM_REPORT_ERROR_NOK(FlashAreaPtr == NULL_PTR, 5, 1);
    if(FlashAreaPtr->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    {
#ifdef IMAGEM_SWAP_USING_SCRATCHPAD
        if(FlashAreaPtr->FaId == IMAGEM_IMAGE_SCRATCH)
        {
            Align = IMAGEM_FLASH_MIN_OF_BYTE_TO_WRITE; 
        }
        else /*IMAGEM_IMAGE_SCRATCH*/
#endif
        {
            Align = IMAGEM_FLASH_MIN_OF_BYTE_TO_WRITE; 
        }/*IMAGEM_IMAGE_PRIMARY || IMAGEM_IMAGE_SECONDARY*/
    }
    return Align;
}

uint8 ImageM_FlashPort_GetErasedValue(const ImageM_FlashAreaType *FlashAreaPtr)                                                 /* PRQA S 1503 */
{
    uint8 ErasedValue = 0x00;

    IMAGEM_REPORT_ERROR_NOK(FlashAreaPtr == NULL_PTR, 6, 1);

    if(FlashAreaPtr->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    {
        ErasedValue = IMAGEM_INTERNAL_FLASH_ERASE_VALUE;
    }
    return ErasedValue;
}


Std_ReturnType ImageM_FlashPort_Read(const ImageM_FlashAreaType *FlashAreaPtr, uint32 Offset, uint8 *Dst, uint32 Len)                       /* PRQA S 1503 */
{
    Std_ReturnType Ret = E_NOT_OK;
    uint32 ReadAddr;
    IMAGEM_REPORT_ERROR_NOK(Offset  + Len > FlashAreaPtr->Size, 7, IMAGEM_E_INVALID_MEM);                                                   /* PRQA S 3397 */
    IMAGEM_REPORT_ERROR_NOK(Dst == NULL_PTR, 7, IMAGEM_E_PARAM_ADDRESS);

    if(FlashAreaPtr->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    {
        /*Convert to a absolute address*/
        ReadAddr = FlashAreaPtr->Address + Offset; 
        MEM_COPY(Dst, (const void *)ReadAddr, Len);                                                                                         /* PRQA S 0306, 3200 */
        Ret = E_OK;
    }
    return Ret;
}

Std_ReturnType ImageM_FlashPort_ReadInactive(const ImageM_FlashAreaType *FlashAreaPtr, uint32 Offset, uint8 *Dst, uint32 Len)                       /* PRQA S 1503 */
{
    Std_ReturnType Ret = E_NOT_OK;
    uint32 ReadAddr;
    IMAGEM_REPORT_ERROR_NOK(Offset  + Len > FlashAreaPtr->Size, 7, IMAGEM_E_INVALID_MEM);                                                   /* PRQA S 3397 */
    IMAGEM_REPORT_ERROR_NOK(Dst == NULL_PTR, 7, IMAGEM_E_PARAM_ADDRESS);

    if(FlashAreaPtr->DeviceId == IMAGEM_FLASH_DEVICE_INTERNAL_FLASH)
    {
        /*Convert to a absolute address*/
        ReadAddr = FlashAreaPtr->Address + Offset; 
        ReadAddr = ImageM_FlashPort_ConvertAddressByActiveBank(ReadAddr);

        MEM_COPY(Dst, (const void *)ReadAddr, Len);                                                                              /* PRQA S 0306, 3200 */
        Ret = E_OK;
    }
    return Ret;
}

Std_ReturnType ImageM_FlashPort_Init(void)                       /* PRQA S 1503 */
{
    Std_ReturnType Ret = E_OK;

#if (BOOTLOADER_COMPONENT_ARCHITECTURE == 2)    
        /* Activate the SBL by invoking FLASH_DRIVER_INIT*/
        FLASH_DRIVER_INIT(IMAGEM_SBL_REGION_START_ADDRESS, &FlashParam);                                                                 /* PRQA S 3200 */
#endif 

    return Ret;
}

Std_ReturnType ImageM_FlashPort_DeInit(void)                       /* PRQA S 1503 */
{
    Std_ReturnType Ret = E_OK;

#if (BOOTLOADER_COMPONENT_ARCHITECTURE == 2)    
        /* Activate the SBL by invoking FLASH_DRIVER_INIT*/
        FLASH_DRIVER_DEINIT(IMAGEM_SBL_REGION_START_ADDRESS, &FlashParam);                                                                 /* PRQA S 3200 */
#endif 

    return Ret;
}
