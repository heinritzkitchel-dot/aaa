/*********************************************************************************************************************
*
* Description:     ProgM module configuration interface
* FileName:        FBL_ProgM.h
* Company:         ETAS GmbH (www.etas.com)
*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Copyright ETAS GmbH 2019. All rights reserved, also regarding any disposal,
* exploitation, reproduction, editing, distribution, as well as in the event of applications
* for industrial property rights.
*
**********************************************************************************************************************
* History:
**********************************************************************************************************************
* Author        Date            Comment
**********************************************************************************************************************

**********************************************************************************************************************/

#ifndef  FBL_PROGM_H
#define  FBL_PROGM_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
#include "rba_BswSrv.h"

/*********************************************************************************************************************
* Exported Defines
*********************************************************************************************************************/
#define FBL_PROGM_ROUTINE_STATUS_INCORRECT    ((uint8) 1u)
#define FBL_PROGM_ROUTINE_STATUS_CORRECT      ((uint8) 0u)


/*********************************************************************************************************************
* Exported Macros
*********************************************************************************************************************/


/*********************************************************************************************************************
* Exported Types
*********************************************************************************************************************/
typedef enum
{
  FBL_PROGM_ERASE_RESULT_SUCCESS, /* request successful */
  FBL_PROGM_ERASE_RESULT_FAILURE, /* request failed */
  FBL_PROGM_ERASE_RESULT_BUSY     /* request cannot be accepted at this time - try again */
} Fbl_ProgM_EraseResultType;

typedef enum
{
  FBL_PROGM_CURRENT_REGION_APPLICATION,
  FBL_PROGM_CURRENT_REGION_CALIBRATION,
  FBL_PROGM_CURRENT_REGION_SIZE
} Fbl_ProgM_CurrentRegionType;

typedef enum
{
  FBL_PROGM_MEM_ID_RAM = 0x00,
  FBL_PROGM_MEM_ID_ROM = 0x06,
  FBL_PROGM_MEM_ID_INVALID = 0xFF
} FBl_ProgM_MemmoryIdentifierType;

typedef enum
{
  FBL_PROGM_WRITE_RESULT_SUCCESS, /* request successful */
  FBL_PROGM_WRITE_RESULT_FAILURE, /* request failed */
  FBL_PROGM_WRITE_RESULT_BUSY,
  FBL_PROGM_WRITE_INVALIDLENGTH
} Fbl_ProgM_WriteResultType;

typedef enum
{
  FBL_PROGM_VERIFY_DOWNLOAD_RESULT_SUCCESS,     /* request was successful - download was OK*/
  FBL_PROGM_VERIFY_DOWNLOAD_RESULT_PROCESSING,  /* request was accepted, but further queries are require to check if download is indeed ok*/
  FBL_PROGM_VERIFY_DOWNLOAD_RESULT_FAILURE      /* request failed */
} Fbl_ProgM_VerifyDownloadResultType;

typedef enum
{
  FBL_PROGM_CHECK_DEPENDENCE_RESULT_SUCCESS,     /* request was successful*/
  FBL_PROGM_CHECK_DEPENDENCE_RESULT_PROCESSING,  /* request was pending*/
  FBL_PROGM_CHECK_DEPENDENCE_RESULT_FAILURE      /* request failed */
} Fbl_ProgM_CheckDependenceResultType;

typedef enum
{
  FBL_PROGM_ERASE_RESULT_SUCCESS, /* request successful */
  FBL_PROGM_ERASE_RESULT_FAILURE, /* request failed */
  FBL_PROGM_ERASE_RESULT_BUSY     /* request cannot be accepted at this time - try again */
} Fbl_ProgM_EraseResultType;

typedef enum
{
  FBL_PROGM_WRITE_RESULT_SUCCESS, /* request successful */
  FBL_PROGM_WRITE_RESULT_FAILURE, /* request failed */
  FBL_PROGM_WRITE_RESULT_BUSY,
  FBL_PROGM_WRITE_INVALIDLENGTH
} Fbl_ProgM_WriteResultType;

typedef enum
{
  FBL_PROGM_CHECK_DEPENDENCE_RESULT_SUCCESS,     /* request was successful*/
  FBL_PROGM_CHECK_DEPENDENCE_RESULT_PROCESSING,  /* request was pending*/
  FBL_PROGM_CHECK_DEPENDENCE_RESULT_FAILURE      /* request failed */
} Fbl_ProgM_CheckDependenceResultType;


typedef struct
{
    uint32 Address;
    uint32 Size;
}Fbl_ProgM_RegionType;

typedef struct
{
    Fbl_ProgM_RegionType VerifyRegion;
    uint32 CrcStartValue;
    uint32 CrcTesterValue;
    uint32 CrcEcuValue;
    boolean IsStart;
}Fbl_ProgM_VerifyDowloadType;
/*********************************************************************************************************************
* Exported Variables
*********************************************************************************************************************/


/*********************************************************************************************************************
* Exported Functions
*********************************************************************************************************************/

#endif /* FBL_PROGM_H */


