/*********************************************************************************************************************
*
* Description:     
* FileName:        ImageM_LoaderState.h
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

#ifndef  IMAGEM_CONFIG_H
#define  IMAGEM_CONFIG_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "ImageM_FlashArea.h"
/*********************************************************************************************************************
* Exported Defines
*********************************************************************************************************************/
#define IMAGEM_IMAGE_NUMBER         2U  /*Number of programmable images in Flash */
#define IMAGEM_IMAGE_TOTAL          3U  /*Total number of images in Flash and Ram */

#define IMAGEM_IMAGE_PBL_ID         IMAGEM_IMAGE_PRIMARY(0)
#define IMAGEM_IMAGE_APP_CAL_ID     IMAGEM_IMAGE_PRIMARY(1)
#define IMAGEM_IMAGE_FLASHDRV_ID        IMAGEM_IMAGE_PRIMARY(2)
/*********************************************************************************************************************
* Exported Macros
*********************************************************************************************************************/
#define IMAGEM_SWAP_USING_HW_DUALBANK

#endif /*IMAGEM_CONFIG_H*/
