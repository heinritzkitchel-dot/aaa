/*********************************************************************************************************************
*
* Description:     
* FileName:        ImageM_FLashArea.h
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

#ifndef  IMAGEM_FLASHAREA_H
#define  IMAGEM_FLASHAREA_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/

#include "Std_Types.h"
#include "ImageM_Det.h"
#include "DataM_MetaDataInfos.h"
/*********************************************************************************************************************
* Exported Defines
*********************************************************************************************************************/

#define IMAGEM_IMAGE_NUM_SLOTS   2

#define IMAGEM_INTERNAL_FLASH_ERASE_VALUE   (0x00)
#define IMAGEM_FLASH_AREA_PAGE_SIZE         32u
#define IMAGEM_FLASH_MIN_OF_BYTE_TO_WRITE   IMAGEM_FLASH_AREA_PAGE_SIZE * 1u
#define IMAGEM_FLASH_AREA_WRITE_BLOCK_SIZE  IMAGEM_FLASH_MIN_OF_BYTE_TO_WRITE * 8u
#define IMAGEM_FLASH_MIN_OF_SECTOR_SIZE     0x4000U 
#define FLASH_SECTOR_SIZE                   0x4000U 
#define ARRAY_SIZE(x)                       sizeof(x)/sizeof(x[0])                          /* PRQA S 3410 */

#define IMAGEM_FLASH_CACHE_MASK         0xF0000000U
#define IMAGEM_FLASH_CACHE_RANGE        0x80000000U
#define IMAGEM_FLASH_NON_CACHE_RANGE    0xA0000000U
#define IMAGEM_FLASH_BANK_MASK          0xF0F00000U
#define IMAGEM_FLASH_BANK_A_MASK        0x80600000U
#define IMAGEM_FLASH_BANK_AB_OFFSET     0x00600000U

/*FBL Bank-A Region Information*/
#define IMAGEM_FBL_REGION_START_ADDRESS                ((uint32)0x80028000U)
#define IMAGEM_FBL_REGION_SIZE                         ((uint32)(352U*1024U))

/*FBL Bank-B Region Information*/
#define IMAGEM_FBL_BANKB_REGION_START_ADDRESS          ((uint32)0x80628000U)
#define IMAGEM_FBL_BANKB_REGION_SIZE                   ((uint32)(288U*1024U))

/*Application and Calibration Bank-A Region Information*/
#define IMAGEM_APPLICATION_REGION_SIZE                              ((uint32)(3456U*1024U)) 
#define IMAGEM_CALIBRATION_REGION_SIZE                              ((uint32)(128U*1024U))
#define IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_START_ADDRESS   ((uint32)0x800A0000U)
#define IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_SIZE            ((uint32)IMAGEM_APPLICATION_REGION_SIZE)

/*Application and Calibration Bank-B Region Information*/
#define IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_START_ADDRESS   ((uint32)0x806A0000U)
#define IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_SIZE            ((uint32)IMAGEM_APPLICATION_REGION_SIZE)


/*Flash Driver(Programming Routine) Region Information*/
#define IMAGEM_SBL_REGION_START_ADDRESS     ((uint32)0x70100000U)
#define IMAGEM_SBL_REGION_SIZE              ((uint32)(16U*1024U))

/*Sign Header Info*/
#define IMAGEM_FLASHDRV_REGION_START_ADDRESS    ((uint32)0x7010000U)
#define IMAGEM_SIGN_REGION_SIZE             ((uint32)(534U))
/**
 * @brief maping of flash area support multiple image mode
 * 
 * PRIMARY_0 <-> IMAGEM_FLASH_AREA_PRIMARY_0_IMAGE_0
 * PRIMARY_1 <-> IMAGEM_FLASH_AREA_PRIMARY_1_IMAGE_1
 * SECONDARY_0 <-> IMAGEM_FLASH_AREA_SECONDARY_0_IMAGE_2
 * SECONDARY_1 <-> IMAGEM_FLASH_AREA_sECONDARY_1_IMAGE_3
 */
#define IMAGEM_IMAGE_PRIMARY(x) ((x == 0u) ? \
                                IMAGEM_FLASH_AREA(PRIMARY_0_IMAGE_0): \
                                (x == 1u) ? \
                                IMAGEM_FLASH_AREA(PRIMARY_1_IMAGE_1): \
                                (x == 2u) ? \
                                IMAGEM_FLASH_AREA(PRIMARY_2_IMAGE_2) : \
                                IMAGEM_FLASH_AREA_UNDEFINE)                                 

#define IMAGEM_IMAGE_SECONDARY(x)   ((x == 0u) ? \
                                    IMAGEM_FLASH_AREA(SECONDARY_0_IMAGE_2): \
                                    (x == 1u) ? \
                                    IMAGEM_FLASH_AREA(SECONDARY_1_IMAGE_3): \
                                    IMAGEM_FLASH_AREA_UNDEFINE)


#define IMAGEM_FLASH_AREA(x)    IMAGEM_FLASH_AREA_##x

#define IMAGEM_FLASH_AREA_PRIMARY_0_IMAGE_0 1u
#define IMAGEM_FLASH_AREA_PRIMARY_1_IMAGE_1 2u
#define IMAGEM_FLASH_AREA_SECONDARY_0_IMAGE_2 4u
#define IMAGEM_FLASH_AREA_SECONDARY_1_IMAGE_3 5u

#define IMAGEM_FLASH_AREA_PRIMARY_2_IMAGE_2 6u

#define IMAGEM_FLASH_AREA_UNDEFINE 255u
/*********************************************************************************************************************
* Exported Macros
*********************************************************************************************************************/


/*********************************************************************************************************************
* Exported Types
*********************************************************************************************************************/

/**
 * @brief 
 * 
 */
typedef struct
{
    uint8 FaId;
    uint8 DeviceId;
    uint16 Pad;
    uint32 Address;
    uint32 Size;
}ImageM_FlashAreaType;

/**
 * @brief 
 * 
 */
typedef struct
{
    uint32 Offset;
    uint32 Size;
}ImageM_FlashSectorType;

/**
 * @brief 
 * 
 */
typedef enum
{
    IMAGEM_FLASH_DEVICE_INTERNAL_FLASH = 0x7F,
#ifdef IMAGEM_USE_EXTERNAL_FLASH
    IMAGEM_FLASH_DEVICE_EXTERNAL_FLASH = 0x80
#endif
}ImageM_DeviceIDType;

/**
 * @brief 
 * 
 */
typedef enum
{
    IMAGEM_PRIMARY_SLOT = 0,
    IMAGEM_SECONDARY_SLOT = 1,
#ifdef IMAGEM_SWAP_USING_SCRATCHPAD
    IMAGEM_SCRATCHPAD_SLOT = 2
#endif
}ImageM_SlotType;


/*********************************************************************************************************************
* Exported Variables
*********************************************************************************************************************/


/*********************************************************************************************************************
* Exported Functions
*********************************************************************************************************************/

#endif /*IMAGEM_FLASHAREA_H*/
