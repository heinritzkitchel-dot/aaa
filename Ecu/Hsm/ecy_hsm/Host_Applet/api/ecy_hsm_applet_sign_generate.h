/* Int Hint : New file created in Guam*/
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Copyright (c) ESCRYPT GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:$
 * $Namespace_:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 **********************************************************************************************************************
</BASDKey>*/

/**
 * @file
 * @brief Signature generation applet interface
 */

#ifndef ECY_HSM_APPLET_SIGN_GENERATE_H
#define ECY_HSM_APPLET_SIGN_GENERATE_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ecy_hsm_applet.h"
#include "ecy_hsm_csai_sign.h"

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
 * @brief Possible states for signature generation applet
 *
 * @details
 * @section APPLET_SIGN_GEN Signature generation applet
 *
 * @image html ./states_sign_generate.png "State diagram of applet: signature generation" width=15cm
 * @image rtf  ./states_sign_generate.png "State diagram of applet: signature generation" width=15cm
 */
typedef enum ecy_hsm_Applet_SignGenerateStatusTag
{
    ecy_hsm_APPLET_SIGN_GENERATE_STATE_INIT,    //!< state for signature generate init
    ecy_hsm_APPLET_SIGN_GENERATE_STATE_UPDATE,  //!< state for signature generate update
    ecy_hsm_APPLET_SIGN_GENERATE_STATE_FINAL,   //!< state for signature generate final
    ecy_hsm_APPLET_SIGN_GENERATE_STATE_FULL,    //!< state for full signature generation
    /* This needs to be the final entry */
    ecy_hsm_APPLET_SIGN_GENERATE_NUMSTATES      //!< number of states
} ecy_hsm_Applet_SignGenerateStatusT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by ecy_hsm_APPLET_SIGN_GENERATE_STATE_INIT
 */
#define APPLET_SIGN_GENERATE_STATE_INIT ecy_hsm_APPLET_SIGN_GENERATE_STATE_INIT
/**
 * @deprecated by ecy_hsm_APPLET_SIGN_GENERATE_STATE_UPDATE
 */
#define APPLET_SIGN_GENERATE_STATE_UPDATE ecy_hsm_APPLET_SIGN_GENERATE_STATE_UPDATE
/**
 * @deprecated by ecy_hsm_APPLET_SIGN_GENERATE_STATE_FINAL
 */
#define APPLET_SIGN_GENERATE_STATE_FINAL ecy_hsm_APPLET_SIGN_GENERATE_STATE_FINAL
/**
 * @deprecated by ecy_hsm_APPLET_SIGN_GENERATE_STATE_FULL
 */
#define APPLET_SIGN_GENERATE_STATE_FULL ecy_hsm_APPLET_SIGN_GENERATE_STATE_FULL
/**
 * @deprecated by ecy_hsm_APPLET_SIGN_GENERATE_NUMSTATES
 */
#define APPLET_SIGN_GENERATE_NUMSTATES ecy_hsm_APPLET_SIGN_GENERATE_NUMSTATES

/**
 * Parameters for signature generation applet
 */
typedef struct ecy_hsm_Applet_SignGenerateParamTag {
    ecy_hsm_Csai_SignatureSchemeT scheme;           /**< digital signature schemes supported by the HSM         */
    ecy_hsm_Csai_KeyHandleT hKey;                   /**< Handle to a key available in the HSM's session context 
                                               to use for signature*/
    const uint8* msg;                       /**< Pointer to first (or only) data block for operation    */
    uint32 msgLength;                       /**< Length of data block                                   */
    uint8* pSign;                           /**< Pointer to buffer for result                           */
    uint32 signLength;                      /**< Length of signature                                    */
    uint32* pSignCount;                     /**< Pointer to space, where the function can store how many
                                            bytes have been written to the sign buffer provided here    */
} ecy_hsm_Applet_SignGenerateParamT;

/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by ecy_hsm_Applet_SignGenerateStatusTag
 */
#define Applet_SignGenerateStatusTag ecy_hsm_Applet_SignGenerateStatusTag
/**
 * @deprecated by ecy_hsm_Applet_SignGenerateStatusT
 */
#define Applet_SignGenerateStatusT ecy_hsm_Applet_SignGenerateStatusT
/**
 * @deprecated by ecy_hsm_Applet_SignGenerateParamTag
 */
#define Applet_SignGenerateParamTag ecy_hsm_Applet_SignGenerateParamTag
/**
 * @deprecated by ecy_hsm_Applet_SignGenerateParamT
 */
#define Applet_SignGenerateParamT ecy_hsm_Applet_SignGenerateParamT
/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief SignGenerate applet control structures
 */
extern const Applet_ts Applet_SignGenerate_HSM;

/**
 * @}
 */
#endif // ECY_HSM_APPLET_SIGN_GENERATE_H
