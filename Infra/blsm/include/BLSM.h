/******************************************************************************
**                                                                           **
*******************************************************************************
**                                                                           **
**  $FILENAME   : BSLM.h $                                                   **
**                                                                           **
**  $CC VERSION : \main\6 $                                                  **
**                                                                           **
**  $DATE       : 2019-08-07 $                                               **
**                                                                           **
**  AUTHOR      : RBVH-AUTOSAR-Engineering                                   **
**                                                                           **
**                                                                           **
**  DESCRIPTION  : Bootloader state machine File                             **
**                                                                           **
**  MAY BE CHANGED BY USER [yes/no]: yes                                     **
**                                                                           **
******************************************************************************/

#ifndef     BLSM_H
#define     BLSM_H

// #define     DEVELOPMENT

/*******************************************************************************
**                      Includes
*******************************************************************************/
#include "BLSM.h"
#include "NvM.h"
/*******************************************************************************
**                      Global Macro Definitions                              **
*******************************************************************************/

#define Fbl_BLSM_Init           int main(void)
#define BLSM_MainFunction   Fbl_BLSM_MainFunction


/*******************************************************************************
**                      Global Type Definitions                               **
*******************************************************************************/
typedef enum
{
  FBL_BLSM_CMPSTATE_INIT,
  FBL_BLSM_CMPSTATE_STARTUP,
  FBL_BLSM_CMPSTATE_RUN
}Fbl_BLSM_CmpStateType;
/*******************************************************************************
**                      Global Constant Declarations                          **
*******************************************************************************/

/*******************************************************************************
**                      Global Variable Declarations                          **
*******************************************************************************/

/*******************************************************************************
**                      Global Function Declarations                          **
*******************************************************************************/
extern void Fbl_BLSM_MainFunction(void);
extern void Fbl_BLSM_NfyDataMJobEnd (uint8 ServiceId, NvM_RequestResultType JobResult);
extern void Fbl_BLSM_InitOne(void);
extern void Fbl_BLSM_InitTwo(void);
extern void Fbl_BLSM_InitThree(void);
extern void Fbl_BLSM_Initialize_App(void);
extern void Fbl_BLSM_Jump2App(void);

#ifdef STAY_IN_BOOT_SUPPORTED
extern void Fbl_Port_BLSM_StayInBootNotification(void);
#endif

#ifdef DEVELOPMENT
extern void BLSM_StayInBootMonitorMainFunction(void);

extern void BLSM_EnableStayInBoot(void);

extern void BLSM_IndicatedStayInBoot(void);
#endif
/*******************************************************************************
**                      Global Inline Function Definitions                    **
*******************************************************************************/
#endif

