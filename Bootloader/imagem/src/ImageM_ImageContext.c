/*********************************************************************************************************************
*
* Description:     
* FileName:        ImageM_Image.c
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
#include "ImageM_ImageContext.h"
#include "ImageM_StreamFlash.h"
#include "ImageM_Config.h"
#include "Crc.h"
#include "D_PJ_SAIC_SBL.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define MAX_BUFFER_SIZE        2048U
#define SIZE_OF_ADDR_OR_LENGTH  4U

#define FLSLOADER_CLEAR         (0x00u)
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
static ImageM_StreamFlashType pvBlockStream;
static uint8 pvBuffer[MAX_BUFFER_SIZE];   /* PRQA S 3218 */
ImageM_ImageContextType pvImageContext =         /* PRQA S 3218 */
{
    0xFFu,
    0,
    0,
    0,
    FALSE
};

static ImageM_SWDL_StateType ImageM_SWDL_State = IMAGEM_SWDL_STATE_NONE;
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
/**********************************************************************************************************************
 *. Name:         ImageM_ImageWriteNotify
 *. description:  
 *. Parameters:   void
 *. Return Value: void
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
static Std_ReturnType ImageM_ImageWriteNotify(uint8* dataBuf, uint32 dataLength, uint32 Offset)
{
    Std_ReturnType Ret = E_NOT_OK;
    boolean isFirstEntry = FALSE;
    /*Calculate CRC value of the written bytes */
    if (dataBuf != NULL_PTR)
    {
        if (Offset == 0U)
        {
            isFirstEntry = TRUE;
        }

        pvImageContext.imageCrC = Crc_CalculateCRC16(((const uint8*)dataBuf), dataLength, pvImageContext.imageCrC, isFirstEntry);
        Ret = E_OK;
    }
    return Ret;
}

/**********************************************************************************************************************
 *. Name:         ImageM_GetImgContextInstance
 *. description:  
 *. Parameters:   void
 *. Return Value: void
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
ImageM_ImageContextType *ImageM_GetImgContextInstance(void)
{
    return &pvImageContext;
}
/**********************************************************************************************************************
 *. Name:         ImageM_GetImgSWDLStateInstance
 *. description:  
 *. Parameters:   void
 *. Return Value: void
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
ImageM_SWDL_StateType ImageM_GetImgSWDLStateInstance(void)
{
    return ImageM_SWDL_State;
}
/**********************************************************************************************************************
 *. Name:         ImageM_SetImgSWDLStateInstance
 *. description:  
 *. Parameters:   void
 *. Return Value: void
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
void ImageM_SetImgSWDLStateInstance(ImageM_SWDL_StateType SWDL_State)
{
    ImageM_SWDL_State = SWDL_State;
}

/**********************************************************************************************************************
 *. Name:         ImageM_CopyDrvToRam
 *. description:  Copy download flash driver execute code to ram
 *. Parameters:   void
 *. Return Value: void
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
Std_ReturnType ImageM_CopyDrvToRam(void)
{
    Std_ReturnType retVal = E_OK;
	uint32 index;

	for(index=0;index<FLASHDRV_BLOCK0_LENGTH;index++)
	{
		*((uint8 *)(FLASHDRV_BLOCK0_ADDRESS+index)) = FLASHDRV_DECRYPTDATA(flashDrvBlk0[index]);
	}

    return retVal;
}
/**********************************************************************************************************************
 *. Name:         FlashDriver_CopyDrvToRam
 *. description:  Copy download flash driver execute code to ram
 *. Parameters:   void
 *. Return Value: void
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
Std_ReturnType ImageM_ClrRamFlsDrv(void)
{
    Std_ReturnType retVal = E_OK;
	uint32 index;

	for(index=0;index<FLASHDRV_BLOCK0_LENGTH;index++)
	{
		*((uint8 *)(FLASHDRV_BLOCK0_ADDRESS+index)) = FLSLOADER_CLEAR;
	}

    return retVal;
}
/**********************************************************************************************************************
 *. Name:         ImageM_InitImageBlock
 *. description:  
 *. Parameters:   
 *. Return Value: 
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
Std_ReturnType ImageM_InitImageBlock(ImageM_ImageContextType * const pImageContext,
                                                uint8 imageId,
                                                uint32 blockOffset,
                                                uint32 blockLength)
{
    Std_ReturnType retVal = E_NOT_OK;

    if(pImageContext != NULL_PTR)
    {
        pImageContext->imageId = imageId;
        pImageContext->blockLength = blockLength;
        pImageContext->blockOffset = blockOffset;
        pImageContext->isInit = TRUE;

        retVal = ImageM_StreamFlash_InitObject(&pvBlockStream,
                                            pvBuffer,
                                            MAX_BUFFER_SIZE,
                                            pImageContext->imageId,
                                            pImageContext->blockOffset,
                                            pImageContext->blockLength,
                                            (ImageM_StreamFlashCallbackFn)ImageM_ImageWriteNotify);
    }
    return retVal;
}
/**********************************************************************************************************************
 *. Name:         ImageM_ImageBlockErase
 *. description:  
 *. Parameters:   
 *. Return Value: 
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
Std_ReturnType ImageM_ImageBlockErase(ImageM_ImageContextType * const pImageContext)        /* PRQA S 3673 */
{
    Std_ReturnType retVal = E_NOT_OK;
    if((pImageContext != NULL_PTR) && (pImageContext->isInit == TRUE))
    {
        retVal = ImageM_StreamFlash_Erase(&pvBlockStream, pImageContext->blockOffset, pImageContext->blockLength);  
    }
    return retVal;
}
/**********************************************************************************************************************
 *. Name:         ImageM_ImageBlockWrite
 *. description:  
 *. Parameters:   
 *. Return Value: 
 *. Traceability Information:
 *.
 *.
 *. Place references to requirements and design IDs here.
 *.
 *. JIRA Issues:
 *********************************************************************************************************************/
Std_ReturnType ImageM_ImageBlockWrite(ImageM_ImageContextType * const pImageContext,    /* PRQA S 3673 */
                                                uint32 offset,
                                                const uint8 *pData,
                                                uint32 len)
{
    Std_ReturnType retVal = E_NOT_OK;
    boolean isFlush = FALSE; 

    if((pImageContext != NULL_PTR) && (pImageContext->isInit == TRUE))
    {
        /*Sign Header Info*/
        if(pImageContext->imageId == IMAGEM_IMAGE_FLASHDRV_ID)
        {
            /*Copy the data from buffer + offset to the FlashDriver region */
            retVal = ImageM_FlashDrv_RamCopy(&pvBlockStream, pData, len, offset);
        }
        else 
        {
            if(offset + len >= pvBlockStream.Area.Capacity)         /* PRQA S 3397 */
            {
                isFlush = TRUE;
            }

            retVal = ImageM_StreamFlash_write(&pvBlockStream, pData, len, isFlush);
        }

    }
    return retVal; 
}


