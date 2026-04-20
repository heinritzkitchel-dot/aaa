/*
 * This is a template file. It defines integration functions necessary to complete RTA-BSW.
 * The integrator must complete the templates before deploying software containing functions defined in this file.
 * Once templates have been completed, the integrator should delete the #error line.
 * Note: The integrator is responsible for updates made to this file.
 *
 * To remove the following error define the macro NOT_READY_FOR_TESTING_OR_DEPLOYMENT with a compiler option (e.g. -D NOT_READY_FOR_TESTING_OR_DEPLOYMENT)
 * The removal of the error only allows the user to proceed with the building phase
 */



#ifndef CANTRCV_CFG_SCHM_H_
# define CANTRCV_CFG_SCHM_H_

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
// #include "SchM_Default.h"

// /* Include the below file if OS locks are used */
// //# include "os.h"
#include "IFX_Os.h"

#define SchM_Enter_CanTrcv_RESOURCE SuspendAllInterrupts()
#define SchM_Exit_CanTrcv_RESOURCE  ResumeAllInterrupts()

#endif
