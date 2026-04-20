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
#include "EcuMgt.h"
#include "ImageM_ImageDualBank.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define CURRENT_IMAGE(State, Slot)  State->Images[State->CurrImageIdx][Slot]        /* PRQA S 3410 */

#define PRIMARY_BOOTLOADER_IMAGE_ID IMAGEM_IMAGE_PRIMARY(0u)
#define APPLICATION_IMAGE_ID        IMAGEM_IMAGE_PRIMARY(1u)

#ifdef IMAGEM_SWAP_USING_HW_DUALBANK           
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/
#define IMAGEM_RETURN_ON_FAIL(ret)  if(ret == E_NOT_OK) return E_NOT_OK     /* PRQA S 3410 */
/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/
static Std_ReturnType ImageM_ImageUpdate_Prv_UpdateTrustedTable(ImageM_ImageUpdateStateType *UpdateStatePtr);  /* PRQA S 3447 */
static Std_ReturnType ImageM_ImageUpdate_Prv_DeleteTrustedTable(ImageM_ImageUpdateStateType *UpdateStatePtr);   /* PRQA S 3397 */
static uint8 ImageM_ImageUpdate_Prv_ValidateSwapType(ImageM_ImageUpdateStateType *UpdateStatePtr); /* PRQA S 3447 */
static Std_ReturnType ImageM_ImageUpdate_Prv_UpdateImageVerification(uint8 ImageId);    /* PRQA S 3447 */
static Std_ReturnType ImageM_ImageUpdate_Prv_DeleteImageVerification(uint8 ImageId);    /* PRQA S 3447 */

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
static Std_ReturnType ImageM_ImageUpdate_Prv_UpdateImageVerification(uint8 ImageId)
{
    Std_ReturnType Ret = E_OK;
    return Ret;
}

static Std_ReturnType ImageM_ImageUpdate_Prv_DeleteImageVerification(uint8 ImageId)
{
    Std_ReturnType Ret = E_OK;
    return Ret;
}

Std_ReturnType ImageM_ImageUpdate_Prv_UpdateTrustedTable(ImageM_ImageUpdateStateType *UpdateStatePtr)           /* PRQA S 3673, 1505 */
{                                           /* PRQA S 3224 */
    Std_ReturnType Ret = E_OK;
    uint8 ImageId;
    ImageId = ImageM_FlashPort_GetFlashAreaId(IMAGEM_PRIMARY_SLOT, (uint8)UpdateStatePtr->CurrImageIdx);
    if (ImageId != PRIMARY_BOOTLOADER_IMAGE_ID)     /* PRQA S 3391 */
    {
        Ret = ImageM_ImageUpdate_Prv_UpdateImageVerification(ImageId);
    }
    return Ret; 
}

Std_ReturnType ImageM_ImageUpdate_Prv_DeleteTrustedTable(ImageM_ImageUpdateStateType *UpdateStatePtr)               /* PRQA S 3673 */
{                                    /* PRQA S 3224 */
    Std_ReturnType Ret = E_OK;
    uint8 ImageId;
    ImageId = ImageM_FlashPort_GetFlashAreaId(IMAGEM_PRIMARY_SLOT, (uint8)UpdateStatePtr->CurrImageIdx);
    if (ImageId == PRIMARY_BOOTLOADER_IMAGE_ID)         /* PRQA S 3991,3391 */ 
    {
        Ret = ImageM_ImageUpdate_Prv_DeleteImageVerification(ImageId);
    }
    return Ret; 
}

void ImageM_ImageUpdate_Prv_PreUpdateHook(ImageM_ImageUpdateStateType *UpdateStatePtr)      /* PRQA S 3408, 1505 */
{
    UpdateStatePtr->SwapType[UpdateStatePtr->CurrImageIdx] = ImageM_ImageUpdate_Prv_ValidateSwapType(UpdateStatePtr);
}
#endif
