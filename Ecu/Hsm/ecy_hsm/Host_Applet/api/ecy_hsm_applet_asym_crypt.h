/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Copyright (c) ESCRYPT GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
*/

/**
 * @file
 * @brief Asymmetric de/en-cryption applet interface
 */

#ifndef ECY_HSM_APPLET_ASYM_CRYPT_H
#define ECY_HSM_APPLET_ASYM_CRYPT_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "ecy_hsm_applet.h"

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
 * @brief Possible states for asymmetric decryption applet
 *
 * @details
 * @section APPLET_ASYM_CRYPT Asymmetric decryption applet
 */
typedef enum ecy_hsm_Applet_AsymCryptStatusTag
{
    ecy_hsm_APPLET_ASYM_CRYPT_STATE_FULL,      //!< state for full asymmetric decryption
    /* This needs to be the final entry */
    ecy_hsm_APPLET_ASYM_CRYPT_NUMSTATES        //!< number of states
} ecy_hsm_Applet_AsymCryptStatusT;

/**
 * Parameters for asymmetric decryption applet
 */
typedef struct ecy_hsm_Applet_AsymCryptParamTag {
    ecy_hsm_Csai_AsymCipherModeT cipherMode; //!< Cipher suite mode to use for the decryption operation
    ecy_hsm_Csai_KeyHandleT hKey;            //!< Handle to a key available in the HSM's session context to use for decryption
    const uint8* inputText;                  //!< First chunk or entire message to de/en-crypt
    uint32 inputTextLength;                  //!< Length of the provided message or chunk
    uint8* outputText;                       //!< Pointer to space where the HSM can store the de/en-crypted chunk
    uint32 outputTextLength;                 //!< Length of clear text buffer
    uint32* pOutputTextCount;                //!< Pointer to buffer for the number of bytes written to clear text buffer
} ecy_hsm_Applet_AsymCryptParamT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_APPLET_ASYM_CRYPT_STATE_FULL
 */
#define APPLET_ASYM_CRYPT_STATE_FULL ecy_hsm_APPLET_ASYM_CRYPT_STATE_FULL
/**
 * @deprecated by @ref ecy_hsm_APPLET_ASYM_CRYPT_NUMSTATES
 */
#define APPLET_ASYM_CRYPT_NUMSTATES ecy_hsm_APPLET_ASYM_CRYPT_NUMSTATES

/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_Applet_AsymCryptStatusT
 */
#define Applet_AsymCryptStatusT ecy_hsm_Applet_AsymCryptStatusT
/**
 * @deprecated by @ref ecy_hsm_Applet_AsymCryptParamT
 */
#define Applet_AsymCryptParamT ecy_hsm_Applet_AsymCryptParamT
/**
 * @deprecated by @ref ecy_hsm_Applet_AsymCryptStatusTag
 */
#define Applet_AsymCryptStatusTag ecy_hsm_Applet_AsymCryptStatusTag
/**
 * @deprecated by @ref ecy_hsm_Applet_AsymCryptParamTag
 */
#define Applet_AsymCryptParamTag ecy_hsm_Applet_AsymCryptParamTag

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/

/**
 * @brief AsymEncrypt applet control structures
 */
extern const Applet_ts Applet_AsymEncrypt_HSM;

/**
 * @brief AsymDecrypt applet control structures
 */
extern const Applet_ts Applet_AsymDecrypt_HSM;

/**
 * @}
 */
#endif // ECY_HSM_APPLET_ASYM_CRYPT_H
