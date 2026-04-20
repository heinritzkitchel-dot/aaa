/**
 * @file
 * @brief challenge response applet
 * ***********************************************************************************************
 * @copyright                      Copyright (c) 2020 ESCRYPT GmbH, Bochum. All rights reserved.
 ***********************************************************************************************/

/* *** prologue  *******************************************************************************/
 

#ifndef ECY_HSM_APPLET_CR_H
#define ECY_HSM_APPLET_CR_H
/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ecy_hsm_applet.h"
#include "ecy_hsm_csai_cr.h"
/**
 * @addtogroup APPLET_IMPL
 * @{
 */
/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
/**
 * @brief Possible states for challenge response applet
 *
 * @details
 * @section APPLET_CR challenge response applet
 *
 * @image html ./states_cr.png "State diagram of applet: challenge response" width=15cm
 * @image rtf  ./states_cr.png "State diagram of applet: challenge response" width=15cm
 */

typedef enum ecy_hsm_Applet_CR_StateT
{
    ecy_hsm_APPLET_CR_STATE_CHALLENGE_E,                //!< state for getting challenge
    ecy_hsm_APPLET_CR_STATE_TRANSFER_E,                 //!< state for verifying the response
    ecy_hsm_APPLET_CR_STATE_VERIFY_E,                   //!< state for verifying the response
    /* This needs to be the final entry */
    ecy_hsm_APPLET_CR_NUMSTATES_E                       //!< number of states
} ecy_hsm_Applet_CR_StateT;
/**
 * @brief Parameters for CR applet for GetChallenge interface
 */
typedef struct ecy_hsm_Applet_CR_ChallengeParam
{
    uint8*                      pResponse;                      //!< Pointer to buffer to receive challenge data
    uint32                      numBytes;                       //!< Length of buffer (in bytes) to receive challenge data
    uint32*                     pNumBytesChallenge;             //!< Length of challenge data that is really generated
    ecy_hsm_Csai_CR_NonceCtrlT  nonceCtrl;                      //!< ID of nonce type @see ecy_hsm_Csai_CR_NonceCtrlT
    ecy_hsm_Csai_CR_UseCaseT    useCaseId;                      //!< to define which Algorithm for the CR to be used
    void *                      pUserSpecificChallengeParam;    //!< pointer to receive the user specific structure
} ecy_hsm_Applet_CR_ChallengeParamT;
/**
 * @brief Parameters for CR applet for Transfer response and verify response interfaces
 */
typedef struct ecy_hsm_Applet_CR_VerifyParamT
{
    const uint8*                pResponse;                      //!< Pointer to buffer to receive challenge response
    uint32                      numBytes;                       //!< absolute length the whole response data
    uint32                      numBytesCurrent;                //!< actual length of the transferred response data (actual chunk size)
    uint32*                     pResult;                        //!< Pointer to verification result status
    ecy_hsm_Csai_CR_UseCaseT    useCaseId;                      //!< to define which Algorithm for the CR to be used
    void*                       pUserSpecificParam;             //!< pointer to receive the user specific structure
}ecy_hsm_Applet_CR_VerifyParamT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_APPLET_CR_STATE_CHALLENGE_E
 */
#define APPLET_CR_STATE_CHALLENGE_E ecy_hsm_APPLET_CR_STATE_CHALLENGE_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CR_STATE_TRANSFER_E
 */
#define APPLET_CR_STATE_TRANSFER_E ecy_hsm_APPLET_CR_STATE_TRANSFER_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CR_STATE_VERIFY_E
 */
#define APPLET_CR_STATE_VERIFY_E ecy_hsm_APPLET_CR_STATE_VERIFY_E
/**
 * @deprecated by @ref ecy_hsm_APPLET_CR_NUMSTATES_E
 */
#define APPLET_CR_NUMSTATES_E ecy_hsm_APPLET_CR_NUMSTATES_E

/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_Applet_CR_StateT
 */
#define Applet_CR_StateT ecy_hsm_Applet_CR_StateT
/**
 * @deprecated by @ref ecy_hsm_Applet_CR_ChallengeParamT
 */
#define Applet_CR_ChallengeParamT ecy_hsm_Applet_CR_ChallengeParamT
/**
 * @deprecated by @ref ecy_hsm_Applet_CR_ChallengeParam
 */
#define Applet_CR_ChallengeParam ecy_hsm_Applet_CR_ChallengeParam
/**
 * @deprecated by @ref ecy_hsm_Applet_CR_VerifyParamT
 */
#define Applet_CR_VerifyParamT ecy_hsm_Applet_CR_VerifyParamT
/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief Challenge Response applet control structures
 */
extern const Applet_ts Applet_CR_HSM;
/**
 * @}
 */
#endif /* ECY_HSM_APPLET_CR_H */
