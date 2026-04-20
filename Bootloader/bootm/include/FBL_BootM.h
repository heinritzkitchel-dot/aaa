/*********************************************************************************************************************
*
* Description:     BootM module API
* FileName:        FBL_BootM.h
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
*/
#ifndef  FBL_BOOTM_H
#define  FBL_BOOTM_H
/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
/*********************************************************************************************************************
* Exported Defines
*********************************************************************************************************************/
#define APP_START_ADDR          (0x800A0466UL)
#define FBL_START_ADDR          (0x80028000UL)

#define APPLSTART               (*((uint32 *)&ApplIntJmpTable[0]))                  /**< Startup code of application*/
#define RESETVECT               ((uint32 *)(_START))                                   /**< Bootloader startup code */

#define JSR(x)                  (((void(*)(void))(x))())                                     /**< Jump to subroutine*/
#define JSR_APPL()              JSR(APPLSTART)                                               /**< Application start */
#define JSR_RESET()             JSR(RESETVECT)                                                     /**< Reset entry */

#define FBL_BOOTM_PROG_REQUEST_CAN          ((Fbl_BootM_ReprogRequestType)0xAABBu)
#define FBL_BOOTM_PROG_REQUEST_CLR          ((Fbl_BootM_ReprogRequestType)0x00u)

#define FBL_BOOTM_APPLICATION_VALIDITY_TRUE             ((uint32)0xA5A6FFFFU)
#define FBL_BOOTM_APPLICATION_VALIDITY_FALSE            ((uint32)0x0000FFFFU)
#define FBL_BOOTM_CALIB_VALIDITY_TRUE                   ((uint32)0xFFFFA7A8U)
#define FBL_BOOTM_CALIB_VALIDITY_FALSE                  ((uint32)0xFFFF0000U)
#define FBL_BOOTM_VALIDITY_TRUE                         ((uint32)0xA5A6A7A8U)

/** \brief ECU Bootloader Software Reference Number length, used 10 bytes actually*/
#define FBL_SW_NUM_LENGTH                               (32u)
/*********************************************************************************************************************
* Exported Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Types
*********************************************************************************************************************/
typedef uint16  Fbl_BootM_ReprogRequestType;
/*********************************************************************************************************************
* Exported Variables
*********************************************************************************************************************/
extern uint32 ApplIntJmpTable[];

extern const uint8 Bootloader_Software_Reference_Number[FBL_SW_NUM_LENGTH];
/*********************************************************************************************************************
* Exported Functions
*********************************************************************************************************************/

/*********************************************************************************************************************
 *  Fbl_BootM_Init
 ********************************************************************************************************************/
/*! \brief       Initialize bootM component
 *  \pre         
 ********************************************************************************************************************/
extern void Fbl_BootM_Init (void);
/*********************************************************************************************************************
 *  Fbl_BootM_DeInit
 ********************************************************************************************************************/
/*! \brief       De-initialize BootM component
 *  \pre         
 ********************************************************************************************************************/
extern void Fbl_BootM_DeInit (void);
/*********************************************************************************************************************
 *  Fbl_BootM_MainFunction
 ********************************************************************************************************************/
/*! \brief      Service is monitor bootloader sesstion transition.
 *  \pre         
 ********************************************************************************************************************/
extern void Fbl_BootM_MainFunction (void);
/*********************************************************************************************************************
 *  Fbl_BootM_CheckForApplication
 ********************************************************************************************************************/
/*! \brief       BLSM_EcuState is a condition function that MCU will whether jump to Application or do another job 
                 (ex. stay-in-boot feature).
 *  \pre         
 ********************************************************************************************************************/
extern void Fbl_BootM_CheckForApplication(void);

#endif

