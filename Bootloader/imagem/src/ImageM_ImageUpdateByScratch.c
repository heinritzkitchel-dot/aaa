/*********************************************************************************************************************
*
* Description:     
* FileName:        ImageM_ImageUpdate.c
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
#include "ImageM_ImageUpdate.h"
#include "ImageM_Det.h"

#ifdef IMAGEM_SWAP_USING_SCRATCHPAD
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/

#define SCRATCH_AREA(State)         State->ScratchPad                                   /* PRQA S 3410 */
#define IMAGEM_IMAGEUPDATE_WRITE_SEGMENT_SIZE    16U*1024U
#define IMAGEM_SCRATCH_START_SECTOR_OFF          0
#define IMAGEM_ENTRY_IMAGE_ID                    IMAGEM_IMAGE_APP_CAL_ID
#define IMAGEM_IMAGE_ID_NONE                      0xFF
#define IMAGEM_IMAGEUPDATE_IMAGE_PRESENT         IMAGEM_MAGIC_GOOD
#define IMAGEM_IMAGEUPDATE_IMAGE_VALID           IMAGEM_VALID_SET
#define IMAGEM_IMAGEUPDATE_IMAGE_UNSET           IMAGEM_VALID_UNSET

/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/
#define IMAGEM_BOOT_APPLICATION_ONLY
/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
ImageM_ImageDependencyType ImageM_ImageDependencyTable[IMAGEM_IMAGE_NUMBER][IMAGEM_IMAGE_NUMBER - 1] =                          /* PRQA S 1514, 3408 */
{
    {
        {
            .ImageIdx = IMAGEM_IMAGE_APP_CAL_ID,    /*To implement the dependency relationship between components */
        }
    },
    {
        {
            .ImageIdx = IMAGEM_IMAGE_CAL_ID,
        }
    }
};


/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/
Std_ReturnType ImageM_Prv_ImageUpdateWriteStatus(ImageM_ImageUpdateStateType *UpdateStatePtr,                                                               /* PRQA S 3447 */
                                                    ImageM_ImageUpdateStatusType *UpdateStatusPtr);

void  ImageM_ImageUpdate_Prv_PreUpdateHook(ImageM_ImageUpdateStateType *UpdateStatePtr,                                                                     /* PRQA S 3447 */
                                                    ImageM_ImageUpdateStatusType *UpdateStatusPtr);
void ImageM_ImageUpdate_Prv_PostUpdateHook(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateResponseType *RspPtr);                            /* PRQA S 3447 */                                      
Std_ReturnType ImageM_ImageUpdate_Prv_CheckLaunchDependency(ImageM_ImageUpdateStateType *UpdateStatePtr);                                                   /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_CheckUpdateDependency(ImageM_ImageUpdateStateType *UpdateStatePtr);                                                   /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_PreSwapImage(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);             /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_PostSwapImage(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);            /* PRQA S 3447 */
Std_ReturnType  ImageM_ImageUpdate_Prv_ReadSectors(ImageM_ImageUpdateStateType *UpdateStatePtr);                                                            /* PRQA S 3447 */
Std_ReturnType  ImageM_ImageUpdate_Prv_InitFlashSectorsArea(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 FaId);                                       /* PRQA S 3447 */
void            ImageM_ImageUpdate_Prv_ResetUpdateStatus(ImageM_ImageUpdateStatusType *UpdateStatusPtr);                                                    /* PRQA S 3447 */
boolean         ImageM_ImageUpdate_Prv_CheckSlotsCompatible(ImageM_ImageUpdateStateType *UpdateStatePtr);                                                   /* PRQA S 3447 */
Std_ReturnType  ImageM_ImageUpdate_Prv_ReadSwapStatus(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);          /* PRQA S 3447 */
boolean         ImageM_ImageUpdate_Prv_IsStatusReset(ImageM_ImageUpdateStatusType *UpdateStatePtr);                                                         /* PRQA S 3447 */
uint8           ImageM_ImageUpdate_Prv_ValidateSwapType(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);        /* PRQA S 3447 */
Std_ReturnType  ImageM_ImageUpdate_Prv_ResumeSwap(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);              /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_SwapImage(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);                /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_PerformUpdate(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);            /* PRQA S 3447 */
void ImageM_ImageUpdate_Prv_GetImageSize( ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot, uint32 *ImageSwapSize);                                  /* PRQA S 3447 */
uint32 ImageM_ImageUpdate_Prv_GetSectorSize(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot, uint32 SectorIdx);                                     /* PRQA S 3447 */
uint32 ImageM_ImageUpdate_Prv_GetSectorsNum(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot);                                                       /* PRQA S 3447 */
uint32 ImageM_ImageUpdate_Prv_GetSectorsSwapSize(ImageM_ImageUpdateStateType *UpdateStatePtr, int LastSectorIdx, int *FirstSectorIndex);                    /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_SwapSectors(uint32 SectorIndex, uint32 SectorsSwapSize,                                                               /* PRQA S 3447 */
                                        ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr);
uint32 ImageM_ImageUpdate_Prv_GetSectorOffset(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 slot, uint32 SectorIndex);                                 /* PRQA S 3447 */    
Std_ReturnType ImageM_ImageUpdate_Prv_EraseRegion(const ImageM_FlashAreaType *FlashAreaPtr, uint32 offset, uint32 size);                                    /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_CopyRegion(ImageM_ImageUpdateStateType *UpdateStatePtr, const ImageM_FlashAreaType *SrcFlashAreaPtr,                  /* PRQA S 3447 */
                                    const ImageM_FlashAreaType *DestFlashAreaPtr, uint32 OffSrc, uint32 OffDest, uint32 SectorsSwapSize);                   /* PRQA S 3447 */
Std_ReturnType ImageM_ImageUpdate_Prv_ExecuteSwapScratch (ImageM_ImageUpdateStateType *UpdateStatePtr,                                                      /* PRQA S 3447 */
                                                        ImageM_ImageUpdateStatusType *UpdateStatusPtr,
                                                        const ImageM_FlashAreaType * SrcFlsAreaPtr, 
                                                        const ImageM_FlashAreaType * DestFlsAreaPtr, 
                                                        uint32 SrcImageOffset, 
                                                        uint32 DestImageOffset,
                                                        uint8 NextState,
                                                        uint32 Size);
Std_ReturnType ImageM_ImageUpdate_Prv_FindLastSector(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr, uint8 slot, int *LastSectorIdx);       /* PRQA S 3447 */

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/
/**
 * @brief 
 * 
 * @param UpdateStatusPtr 
 * @return boolean 
 */
boolean     ImageM_ImageUpdate_Prv_IsStatusReset(ImageM_ImageUpdateStatusType *UpdateStatusPtr)                                                                                             /* PRQA S 3673, 1330, 1505 */
{
    boolean Ret = FALSE;
    if ((UpdateStatusPtr->Source == 0) &&
        (UpdateStatusPtr->SwapIdx == 0) &&                                                                      /* PRQA S 1843 */
        (UpdateStatusPtr->State == IMAGEM_SWAP_STATUS_UPDATED))
    {
        Ret = TRUE;;
    }
    return Ret;
}

/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param UpdateStatusPtr 
 * @return SwapType 
 */
uint8   ImageM_ImageUpdate_Prv_ValidateSwapType(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)             /* PRQA S 3206, 3673, 1505 */
{
    uint8 SwapType =0;
    (void)ImageM_ImageStatus_ValidateSwapType(UpdateStatePtr->CurrImageIdx, &SwapType);
    return SwapType;
}
/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param slot 
 * @param size 
 * @return void 
 */
void ImageM_ImageUpdate_Prv_GetImageSize(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot, uint32* Size)                                     /* PRQA S 3673, 1330, 1505 */
{
    *Size =  ImageM_FlashPort_GetAreaSize(CURRENT_IMAGE(UpdateStatePtr, Slot).Area);
}

uint32 ImageM_ImageUpdate_Prv_GetScratchPadSize(ImageM_ImageUpdateStateType *UpdateStatePtr)                                                        /* PRQA S 3673, 1505, 3408 */
{
    return ImageM_FlashPort_GetAreaSize(SCRATCH_AREA(UpdateStatePtr).Area);
}

uint32 ImageM_ImageUpdate_Prv_GetSectorSize(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot, uint32 SectorIdx)                              /* PRQA S 1505 */
{
    return ImageM_FlashPort_GetSectorSize(&CURRENT_IMAGE(UpdateStatePtr, Slot).Sectors[SectorIdx]);
}

uint32 ImageM_ImageUpdate_Prv_GetSectorsNum(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot)                                                /* PRQA S 3673, 1505 */
{
    return CURRENT_IMAGE(UpdateStatePtr, Slot).NumSectors;
}

uint32 ImageM_ImageUpdate_Prv_GetSectorOffset(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 Slot, uint32 SectorIndex)                          /* PRQA S 1330, 1505 */
{
    return (ImageM_FlashPort_GetSectorOffset(&CURRENT_IMAGE(UpdateStatePtr, Slot).Sectors[SectorIndex]) -
            ImageM_FlashPort_GetSectorOffset(&CURRENT_IMAGE(UpdateStatePtr, Slot).Sectors[0]));
}

/**
 * @brief 
 * 
 * @return uint32 
 */
uint32 ImageM_ImageUpdate_Prv_GetSectorsSwapSize(ImageM_ImageUpdateStateType *UpdateStatePtr, int LastSectorIdx, int *FirstSectorIndex)             /* PRQA S 1505 */
{
    uint32 ScratchSize =0;
    uint32 RetSize = 0; 
    uint32 SectorSize = 0;
    int SectorIdx = 0;

    ScratchSize = ImageM_ImageUpdate_Prv_GetScratchPadSize(UpdateStatePtr);
    for (SectorIdx = LastSectorIdx; SectorIdx >=0; SectorIdx--)
    {   /*Only get the slot size of Primary because Primary and Secondary slot are compatible */
        SectorSize = RetSize + ImageM_ImageUpdate_Prv_GetSectorSize(UpdateStatePtr, IMAGEM_PRIMARY_SLOT, (uint8)SectorIdx);            /* PRQA S 4424 */
        if (ScratchSize < SectorSize)
        {   /*Enough for the size */
            break;
        }
        else {
            RetSize = SectorSize;
        }
    }
    *FirstSectorIndex = SectorIdx + 1;
    return RetSize;
}

/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param SrcFlashAreaPtr 
 * @param DestFlashAreaPtr 
 * @param OffSrc 
 * @param OffDest 
 * @param SectorsSwapSize 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_Prv_CopyRegion(ImageM_ImageUpdateStateType *UpdateStatePtr, const ImageM_FlashAreaType *SrcFlashAreaPtr,              /* PRQA S 3206, 1505 */
                                    const ImageM_FlashAreaType *DestFlashAreaPtr, uint32 OffSrc, uint32 OffDest, uint32 SectorsSwapSize)
{
    uint32 CopiedSize = 0;
    uint32 DestAddress = 0;
    uint32 Length = IMAGEM_IMAGEUPDATE_WRITE_SEGMENT_SIZE;
    Std_ReturnType Ret = E_NOT_OK;

    while (CopiedSize < SectorsSwapSize)
    {
        if (SectorsSwapSize > Length + CopiedSize)  /*Not done yet */                                                                                   /* PRQA S 3397 */
        {
            Length = IMAGEM_IMAGEUPDATE_WRITE_SEGMENT_SIZE;
        }
        else
        {
            Length = SectorsSwapSize - CopiedSize; /*For the last one if length does not fit to WRITE_SEGMENT */
        }
        DestAddress = SrcFlashAreaPtr->Address + OffSrc + CopiedSize;
        Ret = ImageM_FlashPort_Write(DestFlashAreaPtr, (OffDest + CopiedSize), (const uint8*)DestAddress, Length);                                      /* PRQA S 0306 */

        CopiedSize += Length;
    }

    return Ret;
}

/**
 * @brief 
 * 
 * @param FlashAreaPtr 
 * @param offset 
 * @param size 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_Prv_EraseRegion(const ImageM_FlashAreaType *FlashAreaPtr, uint32 offset, uint32 size)                     /* PRQA S 1505 */
{
    return ImageM_FlashPort_Erase(FlashAreaPtr, offset, size);
}

Std_ReturnType ImageM_ImageUpdate_Prv_SwapSectors(uint32 SectorIndex, uint32 SectorsSwapSize,                                               /* PRQA S 1505 */
                                        ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)
                                        
{
    
    const ImageM_FlashAreaType *PrimarySlotFlashAreaPtr;
    const ImageM_FlashAreaType *SecondarySlotFlashAreaPtr;
    const ImageM_FlashAreaType *ScratchPadFlashAreaPtr;
    uint32 ImageIdx = 0;
    uint32 ImageOffset = 0;
    Std_ReturnType Ret = E_OK; 
    /*Get sector offset from the start address of image */
    ImageOffset = ImageM_ImageUpdate_Prv_GetSectorOffset(UpdateStatePtr, IMAGEM_PRIMARY_SLOT, SectorIndex);                                                 /* PRQA S 4424 */
    /*Read Flash areas */
    ImageIdx = (UpdateStatePtr->CurrImageIdx);
    (void)ImageM_FlashPort_Open(IMAGEM_IMAGE_PRIMARY(ImageIdx), &PrimarySlotFlashAreaPtr);                                                                  /* PRQA S 3391, 1843 */
    (void)ImageM_FlashPort_Open(IMAGEM_IMAGE_SECONDARY(ImageIdx), &SecondarySlotFlashAreaPtr);                                                              /* PRQA S 3391, 1843 */
    (void)ImageM_FlashPort_Open(IMAGEM_IMAGE_SCRATCH, &ScratchPadFlashAreaPtr);
    /*First entry for the swap */
    if (UpdateStatusPtr->State == IMAGEM_SWAP_STATUS_UPDATED)
    {
        UpdateStatusPtr->State = IMAGEM_SWAP_STATUS_NEW;                                                                                                    /* PRQA S 4424 */
        Ret = ImageM_ImageStatus_SetSwapStatus(UpdateStatePtr->CurrImageIdx, &UpdateStatusPtr->SwapIdx, &UpdateStatusPtr->State, FALSE);
    }
    if ((Ret == E_OK) && (UpdateStatusPtr->State == IMAGEM_SWAP_STATUS_NEW))
    /*Swap is just started */
    {
        /*Step 1: Erase scratch and copy data from secondary to scratch */
        Ret = ImageM_ImageUpdate_Prv_ExecuteSwapScratch(UpdateStatePtr, UpdateStatusPtr, SecondarySlotFlashAreaPtr, ScratchPadFlashAreaPtr, \
                                                        ImageOffset, IMAGEM_SCRATCH_START_SECTOR_OFF, IMAGEM_SWAP_STATUS_SWAPPING, SectorsSwapSize);        /* PRQA S 4424 */
    }
    if ((Ret == E_OK) && (UpdateStatusPtr->State == IMAGEM_SWAP_STATUS_SWAPPING))
    {
        /*Step 2: Erase secondary and copy data from primary to secondary*/
        Ret = ImageM_ImageUpdate_Prv_ExecuteSwapScratch(UpdateStatePtr, UpdateStatusPtr, PrimarySlotFlashAreaPtr, SecondarySlotFlashAreaPtr, \
                                                        ImageOffset, ImageOffset, IMAGEM_SWAP_STATUS_BACKUP, SectorsSwapSize);                              /* PRQA S 4424 */
    }
    if ((Ret == E_OK) && (UpdateStatusPtr->State == IMAGEM_SWAP_STATUS_BACKUP))
    {
        /*Step 3: Erase primary and copy data from scratch to primary*/
        Ret = ImageM_ImageUpdate_Prv_ExecuteSwapScratch(UpdateStatePtr, UpdateStatusPtr, ScratchPadFlashAreaPtr, PrimarySlotFlashAreaPtr, \
                                                        IMAGEM_SCRATCH_START_SECTOR_OFF, ImageOffset, IMAGEM_SWAP_STATUS_UPDATED, SectorsSwapSize);         /* PRQA S 4424 */
    }

    ImageM_FlashPort_Close(PrimarySlotFlashAreaPtr);
    ImageM_FlashPort_Close(SecondarySlotFlashAreaPtr);
    ImageM_FlashPort_Close(ScratchPadFlashAreaPtr);
    return Ret;
}
/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param UpdateStatusPtr 
 * @param SrcFlsAreaPtr 
 * @param DestFlsAreaPtr 
 * @param SrcImageOffset 
 * @param DestImageOffset 
 * @param Size 
 * @param NextState 
 * @return Std_ReturnType 
 */

Std_ReturnType ImageM_ImageUpdate_Prv_ExecuteSwapScratch (ImageM_ImageUpdateStateType *UpdateStatePtr,                                                      /* PRQA S 1505 */
                                                        ImageM_ImageUpdateStatusType *UpdateStatusPtr,
                                                        const ImageM_FlashAreaType * SrcFlsAreaPtr, 
                                                        const ImageM_FlashAreaType * DestFlsAreaPtr, 
                                                        uint32 SrcImageOffset, 
                                                        uint32 DestImageOffset,
                                                        uint8 NextState,
                                                        uint32 Size)
{
    Std_ReturnType Ret = E_NOT_OK;
    /*Step 1: Erase Dest area */
    Ret = ImageM_ImageUpdate_Prv_EraseRegion(DestFlsAreaPtr, DestImageOffset, Size);
    /*Step 2: Copy data from source to dest */
    if (Ret == E_OK)
    {
        Ret = ImageM_ImageUpdate_Prv_CopyRegion(UpdateStatePtr, SrcFlsAreaPtr, DestFlsAreaPtr, SrcImageOffset, DestImageOffset, Size);
        if (Ret == E_OK)
        {
            if (NextState == IMAGEM_SWAP_STATUS_UPDATED)
            {
                UpdateStatusPtr->SwapIdx++; /*Move to next region when done */
            }
            UpdateStatusPtr->State = NextState; /*Proceed next state */
            Ret = ImageM_ImageStatus_SetSwapStatus(UpdateStatePtr->CurrImageIdx, &UpdateStatusPtr->SwapIdx, &UpdateStatusPtr->State, TRUE);
        }
    }
    return Ret;
}

Std_ReturnType ImageM_ImageUpdate_Prv_FindLastSector(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr, uint8 slot, int *LastSectorIdx)                /* PRQA S 3206, 3673, 1505 */
{
    uint32 SlotSize = 0 ;
    Std_ReturnType Ret = E_OK;
    while (SlotSize < UpdateStatusPtr->SwapSize)
    {   /*Only get the slot size of Primary because Primary and Secondary slot are compatible */
        SlotSize += ImageM_ImageUpdate_Prv_GetSectorSize(UpdateStatePtr, IMAGEM_PRIMARY_SLOT, (uint32)(*LastSectorIdx));                                        /* PRQA S 4424 */
        if (SlotSize == 0)                                                                                                     /* PRQA S 1843 */ 
        {
            Ret = E_NOT_OK;
            break;  /*slot size is unexpected */
        }
        (*LastSectorIdx)++;
    }
    return Ret;
}

/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param UpdateStatusPtr 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_Prv_SwapImage(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)                                             /* PRQA S 1505 */
{
    Std_ReturnType Ret = E_NOT_OK;
    uint32 ImageSize = 0;
    uint32 ImageSwapSize = 0, SectorsSwapSize = 0;
    uint32 ImageIndex = 0;

    int LastSectorIdx = 0;
    int FirstSectorIndex = 0;
    int SwapIndex = 0;
    ImageIndex = UpdateStatePtr->CurrImageIdx;

    ImageM_ImageUpdate_Prv_GetImageSize(UpdateStatePtr, IMAGEM_PRIMARY_SLOT, &ImageSwapSize);                                                                   /* PRQA S 4424 */
    ImageM_ImageUpdate_Prv_GetImageSize(UpdateStatePtr, IMAGEM_SECONDARY_SLOT, &ImageSize);                                                                     /* PRQA S 4424 */
    IMAGEM_REPORT_ERROR_NOK((ImageSwapSize==0)||(ImageSize==0), 4, 1);                                                              /* PRQA S 1843 */
    if (ImageSwapSize < ImageSize)
    {   /*SwapSize shall equal to Secondary slot size which is greater than */
        ImageSwapSize = ImageSize;
    }
    UpdateStatusPtr->SwapSize = ImageSwapSize;
    /*get the last sector index base on the swapsize of the image */
    Ret = ImageM_ImageUpdate_Prv_FindLastSector(UpdateStatePtr, UpdateStatusPtr, IMAGEM_PRIMARY_SLOT, &LastSectorIdx);                                          /* PRQA S 4424 */
    if (Ret == E_OK)
    {
        if (ImageM_ImageUpdate_Prv_IsStatusReset(UpdateStatusPtr))                                                                                              /* PRQA S 3344 */
        {
            Ret = ImageM_ImageUpdate_Prv_PreSwapImage(UpdateStatePtr, UpdateStatusPtr); /*Not applicable in Interrupt swap  */
        }
    }
    else
    {
        LastSectorIdx = -1;
    }
    /*Perform swap multiple sectors at the same time base on the last sector index */
    while (LastSectorIdx >=0)
    {   /*Get size of multiple sectors for swap, is scratch size or the size of few remaining sectors */ 
        SectorsSwapSize = ImageM_ImageUpdate_Prv_GetSectorsSwapSize(UpdateStatePtr, LastSectorIdx, &FirstSectorIndex);
        if(SwapIndex >= UpdateStatusPtr->SwapIdx)  /*In case of resumable, the SwapIdx is > 0, skip swapped sectors */                              /* PRQA S 1852 */
        {
            Ret = ImageM_ImageUpdate_Prv_SwapSectors((uint32)FirstSectorIndex, SectorsSwapSize, UpdateStatePtr, UpdateStatusPtr);
            if (Ret == E_NOT_OK)
            {
                break;
            }
        }
        LastSectorIdx = FirstSectorIndex - 1;   /* Because transverse from end to start so next last idx */
        SwapIndex++;
    }
    if (Ret == E_OK)
    {
        Ret = ImageM_ImageUpdate_Prv_PostSwapImage(UpdateStatePtr, UpdateStatusPtr);
    }
    return Ret;
}

Std_ReturnType ImageM_ImageUpdate_Prv_PreSwapImage(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)                          /* PRQA S 3206, 3673, 1505 */
{
    uint32 magic ;
    uint8 SwapType;
    Std_ReturnType Ret = E_NOT_OK;
    magic = IMAGEM_MAGIC_UNSET;
    (void)ImageM_ImageStatus_SetImageMagic(UpdateStatePtr->CurrImageIdx, IMAGEM_PRIMARY_SLOT, &magic, FALSE); /* Needless to return when writeflag is false */      /* PRQA S 4424 */
    (void)ImageM_ImageStatus_SetImageMagic(UpdateStatePtr->CurrImageIdx, IMAGEM_SECONDARY_SLOT, &magic, FALSE);                                                     /* PRQA S 4424 */
    
    SwapType = UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx];
    Ret = ImageM_ImageStatus_SetSwapType(UpdateStatePtr->CurrImageIdx, &SwapType, TRUE);
    return Ret;
}

Std_ReturnType ImageM_ImageUpdate_Prv_PostSwapImage(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)                     /* PRQA S 3206, 3673, 1505 */
{
    uint32 magic;
    uint32 SwapIdx;
    uint8 State;
    uint8 valid;
    uint8 SwapType;
    Std_ReturnType Ret = E_NOT_OK;
    if (UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] == IMAGEM_SWAP_TYPE_TEST)
    {
        /*Unset ImageValid in order to run self-test */
        valid = IMAGEM_VALID_UNSET;
        (void)ImageM_ImageStatus_SetImageValid(UpdateStatePtr->CurrImageIdx, IMAGEM_PRIMARY_SLOT, &valid, FALSE);                                   /* PRQA S 4424 */
    }
    else if (UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] == IMAGEM_SWAP_TYPE_PERMANENT)
    {
        /*Mark this image as valid, needless to run self test */
        valid = IMAGEM_VALID_SET;
        (void)ImageM_ImageStatus_SetImageValid(UpdateStatePtr->CurrImageIdx, IMAGEM_PRIMARY_SLOT, &valid, FALSE);                                   /* PRQA S 4424 */ 
        SwapType = IMAGEM_SWAP_TYPE_NONE;                                                                                                           /* PRQA S 4424 */
        Ret = ImageM_ImageStatus_SetSwapType(UpdateStatePtr->CurrImageIdx, &SwapType, FALSE);
    }
    else if (UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] == IMAGEM_SWAP_TYPE_REVERT)                             /* PRQA S 2004 */
    {
        /*Mark previous steady image as valid, needless to run self test */
        valid = IMAGEM_VALID_SET;
        (void)ImageM_ImageStatus_SetImageValid(UpdateStatePtr->CurrImageIdx, IMAGEM_PRIMARY_SLOT, &valid, FALSE);                                   /* PRQA S 4424 */
        SwapType = IMAGEM_SWAP_TYPE_NONE;                                                                                                           /* PRQA S 4424 */
        Ret = ImageM_ImageStatus_SetSwapType(UpdateStatePtr->CurrImageIdx, &SwapType, FALSE);       
    }
    /*Mark the magic of current primary image to good */
    magic = IMAGEM_MAGIC_GOOD;
    (void)ImageM_ImageStatus_SetImageMagic(UpdateStatePtr->CurrImageIdx, IMAGEM_PRIMARY_SLOT, &magic, FALSE);                                       /* PRQA S 4424 */
    /*Clear the swap status */
    SwapIdx = 0;
    State = IMAGEM_SWAP_STATUS_UPDATED;                                                                                                             /* PRQA S 4424 */
    Ret = ImageM_ImageStatus_SetSwapStatus(UpdateStatePtr->CurrImageIdx, &SwapIdx, &State, TRUE); /*Trigger to write NVM once */
    return Ret;
}
/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param UpdateStatusPtr 
 * @return Std_ReturnType 
 */
Std_ReturnType   ImageM_ImageUpdate_Prv_ResumeSwap(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)          /* PRQA S 1505 */
{
    /*Resume the Swap progress from the checkpoint */
    return ImageM_ImageUpdate_Prv_SwapImage(UpdateStatePtr, UpdateStatusPtr);
}

Std_ReturnType   ImageM_ImageUpdate_Prv_PerformUpdate(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)       /* PRQA S 1505 */
{
    return ImageM_ImageUpdate_Prv_SwapImage(UpdateStatePtr, UpdateStatusPtr);
}

/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @return Std_ReturnType 
 */
Std_ReturnType  ImageM_ImageUpdate_Prv_ReadSwapStatus(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateStatusType *UpdateStatusPtr)                                           /* PRQA S 3673, 1505 */
{
    Std_ReturnType Ret = E_NOT_OK;
    ImageM_ImageStatusMetaDataType ImageSwapStatus;

    Ret = ImageM_ImageStatus_ReadImageStatus(UpdateStatePtr->CurrImageIdx, &ImageSwapStatus);
    if (Ret == E_OK)
    {
        UpdateStatusPtr->SwapIdx = ImageSwapStatus.SwapIdx;
        UpdateStatusPtr->State = ImageSwapStatus.SwapState;
        UpdateStatusPtr->Swaptype = ImageSwapStatus.SwapType;
        //UpdateStatusPtr->Source = (ImageSwapStatus.ImageMagic[IMAGEM_PRIMARY_SLOT]==IMAGEM_MAGIC_GOOD) ? 0 : 1;
    }
    return Ret;
}

void ImageM_ImageUpdate_Prv_ResetUpdateStatus(ImageM_ImageUpdateStatusType *UpdateStatusPtr)                                                                                        /* PRQA S 1505 */
{
    UpdateStatusPtr->Source = 0;
    //UpdateStatusPtr->SwapSize = 0;
    UpdateStatusPtr->SwapIdx = 0;
    UpdateStatusPtr->State = (uint8)IMAGEM_SWAP_STATUS_UPDATED;
    UpdateStatusPtr->Swaptype = IMAGEM_IMAGE_UPDATE_STATE_NONE;
}

/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @return boolean 
 */
boolean ImageM_ImageUpdate_Prv_CheckSlotsCompatible(ImageM_ImageUpdateStateType *UpdateStatePtr)                                                                                    /* PRQA S 1505 */
{
    boolean Ret = TRUE;
    uint32 PrimarySectorsNum;
    uint32 SecondarySectorsNum;
    uint32 ScratchSize;
    uint32 PrimarySectorIdx = 0;
    uint32 SecondarySectorIdx = 0;
    uint32 PrimarySlotSize = 0;
    uint32 SecondarySlotSize = 0;
    sint8 SmallerSlot = -1;
    PrimarySectorsNum = ImageM_ImageUpdate_Prv_GetSectorsNum(UpdateStatePtr, IMAGEM_PRIMARY_SLOT);                                                  /* PRQA S 4424 */
    SecondarySectorsNum = ImageM_ImageUpdate_Prv_GetSectorsNum(UpdateStatePtr, IMAGEM_SECONDARY_SLOT);                                              /* PRQA S 4424 */

    IMAGEM_REPORT_ERROR_NOK((PrimarySectorsNum > IMAGEM_FLASHPORT_MAX_SECTORS || SecondarySectorsNum > IMAGEM_FLASHPORT_MAX_SECTORS), 1,1);         /* PRQA S 3397 */                            
    ScratchSize = UpdateStatePtr->ScratchPad.Area->Size;

    while (PrimarySectorIdx < PrimarySectorsNum || SecondarySectorIdx < SecondarySectorsNum)                                                        /* PRQA S 3397 */        
    {
        if (PrimarySlotSize == SecondarySlotSize)
        {   /*if the each sector in primary fits to each sector in secondary */
            PrimarySlotSize += ImageM_ImageUpdate_Prv_GetSectorSize(UpdateStatePtr, IMAGEM_PRIMARY_SLOT, PrimarySectorIdx);                         /* PRQA S 4424 */
            SecondarySlotSize += ImageM_ImageUpdate_Prv_GetSectorSize(UpdateStatePtr, IMAGEM_SECONDARY_SLOT, SecondarySectorIdx);                   /* PRQA S 4424 */
            PrimarySectorIdx++;
            SecondarySectorIdx++;
        }
        /*otherwise, multiple sectors in secondary must fit into primary */
        else if (PrimarySlotSize < SecondarySlotSize) 
        { 
            PrimarySlotSize += ImageM_ImageUpdate_Prv_GetSectorSize(UpdateStatePtr, IMAGEM_PRIMARY_SLOT, PrimarySectorIdx);                         /* PRQA S 4424 */
            if (SmallerSlot == IMAGEM_SECONDARY_SLOT)
            {
                Ret = FALSE;
                break;
            }
            SmallerSlot = IMAGEM_PRIMARY_SLOT;          /* PRQA S 4423 */
            PrimarySectorIdx++;
        }
        else /*multiple sectors in primary must fit into secondary */
        {
            SecondarySlotSize += ImageM_ImageUpdate_Prv_GetSectorSize(UpdateStatePtr, IMAGEM_SECONDARY_SLOT, SecondarySectorIdx);                   /* PRQA S 4424 */
            if (SmallerSlot == IMAGEM_PRIMARY_SLOT)
            {
                Ret = FALSE;
                break;                                                                                                                              /* PRQA S 0771 */
            }
            SmallerSlot = IMAGEM_SECONDARY_SLOT;        /* PRQA S 4423 */
            SecondarySectorIdx++;
        }
                /*check if multiple sector fit the scratch */
        if ((Ret != FALSE) && (PrimarySlotSize == SecondarySlotSize))
        {
            if ((PrimarySlotSize > ScratchSize) || (SecondarySlotSize > ScratchSize))
            {
                Ret = FALSE;
            }
            SmallerSlot = 0;
            PrimarySlotSize = 0;
            SecondarySlotSize = 0;
        }
    }
    return Ret;
}
/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param FaId 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_Prv_InitFlashSectorsArea(ImageM_ImageUpdateStateType *UpdateStatePtr, uint8 FaId)         /* PRQA S 1505 */
{
    Std_ReturnType Ret = E_NOT_OK;
    ImageM_FlashSectorType *OutFsPtr = NULL_PTR;
    uint32 *OutNumSectors = NULL_PTR;
    uint32 NumSectors;
    uint8 Slot;
    
    for(Slot = 0; Slot < IMAGEM_IMAGE_NUM_SLOTS; Slot++)                                                                /* PRQA S 1862 */
    {
        if(FaId == CURRENT_IMAGE(UpdateStatePtr, Slot).Area->FaId)
        {
            OutFsPtr = CURRENT_IMAGE(UpdateStatePtr, Slot).Sectors;
            OutNumSectors = &CURRENT_IMAGE(UpdateStatePtr, Slot).NumSectors;
            break;
        }
    }

#ifdef IMAGEM_SWAP_USING_SCRATCHPAD
    if(FaId == IMAGEM_IMAGE_SCRATCH)
    {
        OutFsPtr = SCRATCH_AREA(UpdateStatePtr).Sectors;
        OutNumSectors = &SCRATCH_AREA(UpdateStatePtr).NumSectors;
    }
#endif

    if((OutFsPtr != NULL_PTR) && (OutNumSectors != NULL_PTR))
    {
        Ret = ImageM_FlashPort_GetSectors(FaId, &NumSectors, OutFsPtr);
        if(Ret == E_OK)
        {
            *OutNumSectors = NumSectors;
        }
    }
    return Ret;
}

/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_Prv_ReadSectors(ImageM_ImageUpdateStateType *UpdateStatePtr)                              /* PRQA S 1505 */
{
    Std_ReturnType Ret = E_NOT_OK;
    uint32 ImgsAlign;
    uint32 ScratchAlign;
    /*Init Flash Sectors of Primary slot on current image index*/
    Ret = ImageM_ImageUpdate_Prv_InitFlashSectorsArea(UpdateStatePtr,
                                                        IMAGEM_IMAGE_PRIMARY(UpdateStatePtr->CurrImageIdx));                /* PRQA S 3391, 1843 */                
    Ret = Ret || ImageM_ImageUpdate_Prv_InitFlashSectorsArea(UpdateStatePtr,                                                /* PRQA S 4558 */
                                                        IMAGEM_IMAGE_SECONDARY(UpdateStatePtr->CurrImageIdx));              /* PRQA S 3415, 3391, 1843 */
#ifdef IMAGEM_SWAP_USING_SCRATCHPAD
    Ret = Ret || ImageM_ImageUpdate_Prv_InitFlashSectorsArea(UpdateStatePtr, IMAGEM_IMAGE_SCRATCH);                         /* PRQA S 3415, 4558 */
#endif
    if(Ret == E_OK)
    {
        /*Get the write size of selected Flash which is aligned with the page size.*/ 
        ImgsAlign = ImageM_FlashPort_Align(CURRENT_IMAGE(UpdateStatePtr, IMAGEM_PRIMARY_SLOT).Area);
#ifdef IMAGEM_SWAP_USING_SCRATCHPAD
        ScratchAlign = ImageM_FlashPort_Align(CURRENT_IMAGE(UpdateStatePtr, IMAGEM_SCRATCHPAD_SLOT).Area);
#endif
        /*The write size depends on minimum write of scratch*/
        if(ImgsAlign > ScratchAlign)
        {
            ImgsAlign = ScratchAlign;
        }
        //TODO: Multiply to 16K
        UpdateStatePtr->WriteSz = ImgsAlign;
    }
    return Ret;
}


/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param UpdateStatus 
 */
void ImageM_ImageUpdate_Prv_PreUpdateHook(ImageM_ImageUpdateStateType *UpdateStatePtr,                                  /* PRQA S 1505 */
                                                    ImageM_ImageUpdateStatusType *UpdateStatusPtr)
{
    Std_ReturnType Ret = E_NOT_OK;

    /*Read the sector layout of all images slot and scratch area*/
    Ret = ImageM_ImageUpdate_Prv_ReadSectors(UpdateStatePtr);

    if(Ret == E_NOT_OK)
    {
        /* Failed to read sectors layout, try with another image*/
        UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] = IMAGEM_IMAGE_UPDATE_STATE_NONE;
        return;
    }

    /*If the current image's slot has no action, no swap is possible. Just jump to the primary slot*/
    /*check the compatible slots*/
    if(ImageM_ImageUpdate_Prv_CheckSlotsCompatible(UpdateStatePtr))                                                                                 /* PRQA S 3344 */
    {
        /*Reset the image update status*/
        ImageM_ImageUpdate_Prv_ResetUpdateStatus(UpdateStatusPtr);
        /*Read swap status to determine*/
        Ret = ImageM_ImageUpdate_Prv_ReadSwapStatus(UpdateStatePtr, UpdateStatusPtr);
        if(Ret  == E_OK)
        {
            /*If interrupted swap*/
            if (!ImageM_ImageUpdate_Prv_IsStatusReset(UpdateStatusPtr))                                                                             /* PRQA S 4558 */
            {
                /*Get swap type after reset */
                UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] = UpdateStatusPtr->Swaptype;
                Ret = ImageM_ImageUpdate_Prv_ResumeSwap(UpdateStatePtr, UpdateStatusPtr);
                /*Set state to None to ensure no further swap happens */
                UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] = IMAGEM_IMAGE_UPDATE_STATE_NONE;
            }
            else
            {
                /*Check the swap type in case there is no resumable swap*/
                UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] = ImageM_ImageUpdate_Prv_ValidateSwapType(UpdateStatePtr, UpdateStatusPtr);
            }
        }
    }
    else
    {
        /*In case if slots are not compatible */
        UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] = IMAGEM_IMAGE_UPDATE_STATE_NONE;
    }
    /*Check the dependency between images before swap */
    (void)ImageM_ImageUpdate_Prv_CheckUpdateDependency(UpdateStatePtr);

}
/**
 * @brief 
 * 
 * @param UpdateStatePtr 
 * @param RspPtr 
 */
void ImageM_ImageUpdate_Prv_PostUpdateHook(ImageM_ImageUpdateStateType *UpdateStatePtr, ImageM_ImageUpdateResponseType *RspPtr)             /* PRQA S 1505 */
{
    Std_ReturnType Ret = E_NOT_OK;
    Ret = ImageM_ImageUpdate_Prv_CheckLaunchDependency(UpdateStatePtr);

    if (Ret == E_OK)
    {
        RspPtr->ImageAddress = UpdateStatePtr->Images[IMAGEM_ENTRY_IMAGE_ID][IMAGEM_PRIMARY_SLOT].Area->Address;
        RspPtr->FdId = UpdateStatePtr->Images[IMAGEM_ENTRY_IMAGE_ID][IMAGEM_PRIMARY_SLOT].Area->FaId;
    }
    else
    {
        RspPtr->ImageAddress = 0xFFFFFFFFU;
    }

}

/**
 * @brief Function checks the depedency between images and conditions before launch app.
 *              - Images must be present
 *              - Images must be valid uncless before run self-test
 * 
 * @param UpdateStatePtr 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_Prv_CheckLaunchDependency(ImageM_ImageUpdateStateType *UpdateStatePtr)                                    /* PRQA S 3673, 1505 */
{
    Std_ReturnType Ret = E_NOT_OK;
    /*Check if the active image on primary is available or valid  */
    uint32 ImagePresent;
    uint32 ImageIndex;
    uint8 ImageValid;
    uint8 UpdateType;
    for(ImageIndex = 0; ImageIndex < IMAGEM_IMAGE_NUMBER; ImageIndex++)                                                                     /* PRQA S 1842 */
    {
        UpdateType = UpdateStatePtr->SwapType[ImageIndex];
        (void)ImageM_ImageStatus_GetImageMagic(ImageIndex, IMAGEM_PRIMARY_SLOT, &ImagePresent);                                             /* PRQA S 4424 */
        (void)ImageM_ImageStatus_GetImageValid(ImageIndex, IMAGEM_PRIMARY_SLOT, &ImageValid);                                               /* PRQA S 4424 */
#ifdef IMAGEM_BOOT_APPLICATION_ONLY
        if (ImageIndex == IMAGEM_ENTRY_IMAGE_ID)                                                                                            /* PRQA S 1843 */
#endif
        {

            if ((ImagePresent == IMAGEM_IMAGEUPDATE_IMAGE_PRESENT) &&  /* PRQA S 1843 */ \
                (ImageValid == IMAGEM_IMAGEUPDATE_IMAGE_VALID)  ||     /* PRQA S 3397, 1863 */ \
                ((ImageValid == IMAGEM_IMAGEUPDATE_IMAGE_UNSET) && (UpdateType == IMAGEM_SWAP_TYPE_TEST)))      /* PRQA S 1863 */
            {
                Ret = E_OK;
            }
            else
            {
                Ret = E_NOT_OK;
                break;
            }

        }
    }
    return Ret;
}
Std_ReturnType ImageM_ImageUpdate_Prv_CheckUpdateDependency(ImageM_ImageUpdateStateType *UpdateStatePtr)                            /* PRQA S 1505 */
{
    uint8 ImageIdx;
    uint8 ImageDepend;
    uint32 ImagePresent;
    Std_ReturnType Ret = E_OK;
    /*Initialize the table of dependency */
    ImageIdx = (uint8)UpdateStatePtr->CurrImageIdx;
    for (ImageDepend=0; ImageDepend < IMAGEM_IMAGE_NUMBER-1; ImageDepend++)                                                         /* PRQA S 3397, 1862 */
    {
        (void)ImageM_ImageStatus_GetImageMagic(ImageIdx, IMAGEM_SECONDARY_SLOT, &ImagePresent);                                                         /* PRQA S 4424 */
        if (ImagePresent==IMAGEM_IMAGEUPDATE_IMAGE_PRESENT)                                                                         /* PRQA S 1843 */
        {
            ImageM_ImageDependencyTable[ImageIdx][ImageDepend].ImageUpdate = 1;
        }
    }
    /*Check the dependency for Update*/
    for (ImageDepend=0; ImageDepend < IMAGEM_IMAGE_NUMBER-1; ImageDepend++)                                                         /* PRQA S 3397, 1862 */
    {
        /* discard swap of image if the dependent images are not updated */
        if ((UpdateStatePtr->SwapType[ImageIdx] == IMAGEM_SWAP_TYPE_TEST) &&  (ImageM_ImageDependencyTable[ImageIdx][ImageDepend].ImageUpdate != 1))
        {
            UpdateStatePtr->SwapType[ImageIdx] = IMAGEM_SWAP_TYPE_NONE;                                                                                 /* PRQA S 4424 */
            Ret = E_NOT_OK;
            break;
        }
    }
    return Ret;
}
/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/

/**
 * @brief 
 * 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_SetImageUpdate(boolean state)                                                                                         /* PRQA S 1503 */
{
    uint32 ImageIndex;
    uint32 ImageMagic;
    uint8 SwapType;
    Std_ReturnType Ret = E_NOT_OK;
    if (state != FALSE)
    {
        for (ImageIndex=0; ImageIndex <IMAGEM_IMAGE_NUMBER; ImageIndex++)                                                           /* PRQA S 1842 */
        {
            (void)ImageM_ImageStatus_GetImageMagic(ImageIndex, IMAGEM_SECONDARY_SLOT, &ImageMagic);                                                     /* PRQA S 4424 */
            if (ImageMagic == IMAGEM_IMAGEUPDATE_IMAGE_PRESENT)                                                                     /* PRQA S 1843 */    
            {
                SwapType = IMAGEM_SWAP_TYPE_TEST;                                                                                                       /* PRQA S 4424 */
                Ret = ImageM_ImageStatus_SetSwapType(ImageIndex, &SwapType, TRUE);
            }
        }
    }
    return Ret;
}
/**
 * @brief 
 * 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_SetImageValid(boolean state)                                                                      /* PRQA S 1503 */
{
    uint32 ImageIndex;
    uint8 SwapType;
    uint8 ImageConfirmed;
    Std_ReturnType Ret = E_NOT_OK;
    for (ImageIndex=0; ImageIndex <IMAGEM_IMAGE_NUMBER; ImageIndex++)                                                               /* PRQA S 1842 */
    {
        (void)ImageM_ImageStatus_GetSwapType(ImageIndex, &SwapType);
        /*In case of backround download after swap */
        if (SwapType == IMAGEM_SWAP_TYPE_TEST)
        {
            if (state != FALSE)
            {
                SwapType = IMAGEM_SWAP_TYPE_NONE;                                                                                       /* PRQA S 4424 */
                ImageConfirmed = IMAGEM_IMAGEUPDATE_IMAGE_VALID;

            }
            else
            {
                SwapType = IMAGEM_SWAP_TYPE_REVERT;                                                                                     /* PRQA S 4424 */
                ImageConfirmed = IMAGEM_IMAGEUPDATE_IMAGE_UNSET;
            }
            (void)ImageM_ImageStatus_SetSwapType(ImageIndex, &SwapType, FALSE);
            Ret = ImageM_ImageStatus_SetImageValid(ImageIndex, IMAGEM_PRIMARY_SLOT, &ImageConfirmed, TRUE);                             /* PRQA S 4424 */
        }
        /*In case of foreground download after download */
        else if (SwapType == IMAGEM_SWAP_TYPE_NONE)                                                                                     /* PRQA S 2004 */
        {
            if (state != FALSE)
            {
                SwapType = IMAGEM_SWAP_TYPE_PERMANENT;                                                                                  /* PRQA S 4424 */
                ImageConfirmed = IMAGEM_IMAGEUPDATE_IMAGE_UNSET;
            }
            (void)ImageM_ImageStatus_SetSwapType(ImageIndex, &SwapType, FALSE);
            Ret = ImageM_ImageStatus_SetImageValid(ImageIndex, IMAGEM_SECONDARY_SLOT, &ImageConfirmed, TRUE);                           /* PRQA S 4424 */
        }
    }
    return Ret;

}
/**
 * @brief 
 * 
 * @param ImageIdx 
 * @return Std_ReturnType 
 */
Std_ReturnType ImageM_ImageUpdate_SetImagePresent(boolean state)                                                                        /* PRQA S 1503 */
{
    uint32 ImagePresent;
    uint32 ImageIndex;
    Std_ReturnType Ret = E_NOT_OK;
    for (ImageIndex=0; ImageIndex <IMAGEM_IMAGE_NUMBER; ImageIndex++)                                                                   /* PRQA S 1842 */
    {
        (void)ImageM_ImageStatus_GetImageMagic(ImageIndex, IMAGEM_SECONDARY_SLOT, &ImagePresent);                                       /* PRQA S 4424 */
        if (state != FALSE)
        {
            ImagePresent = IMAGEM_IMAGEUPDATE_IMAGE_PRESENT;
        }
        else
        {
            ImagePresent = IMAGEM_IMAGEUPDATE_IMAGE_UNSET;
        }
        Ret = ImageM_ImageStatus_SetImageMagic(ImageIndex, IMAGEM_SECONDARY_SLOT, &ImagePresent, TRUE);                                 /* PRQA S 4424 */
    }
    return Ret;
}

#endif
