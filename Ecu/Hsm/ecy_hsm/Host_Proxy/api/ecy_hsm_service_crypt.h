/* Int Hint : File from cycurHSM at : hsm_common\include\hsm_core.h*/
/**
 * @file
 ***********************************************************************************************
 * @brief CSAI Crypto jobs.
 * This header file is part of the Cryptographic Service Application Interface and specifies
 * types and functions for Encryption and Decryption operations with CycurHSM.
 *

 ***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

#ifndef ECY_HSM_SERVICE_CRYPT_H
#define ECY_HSM_SERVICE_CRYPT_H

/**
 * @addtogroup GROUP_CSAI_CRYPT
 * @{
 */

/* *** includes *******************************************************************************/

#include "ecy_hsm_csai_crypt.h"
/* *** defines ********************************************************************************/
#define ecy_hsm_AES_BLOCK_SIZE_BITS             (128u)    /**< Size in bits of a block for the AES hardware   */
#define ecy_hsm_AES_BLOCK_SIZE_BYTES            (16u)     /**< Size in bytes of a block for the AES hardware  */
#define ecy_hsm_AES_BLOCK_SIZE_WORDS            (4u)      /**< Size in words of a block for the AES hardware  */

#define ecy_hsm_SM4_BLOCK_SIZE_BITS             (128u)    /**< Size in bits of a block for the SM4   */
#define ecy_hsm_SM4_BLOCK_SIZE_BYTES            (16u)     /**< Size in bytes of a block for the SM4  */
#define ecy_hsm_SM4_BLOCK_SIZE_WORDS            (4u)      /**< Size in words of a block for the SM4  */

#define ecy_hsm_AES_BLOCK_SIZE_BYTES_LOG2       (4u)      /**< Value used to shift to the next 32-bit value in a byte-block  */
#define ecy_hsm_AES_BLOCK_SIZE_WORDS_LOG2       (2u)      /**< Value used to shift to the next 32-bit value in a word-block  */

/* *** type declarations **********************************************************************/

/** Structure for the data passed to a AuthUpdate operation     */
typedef struct ecy_hsm_AuthUpdateParamTag {
    const uint8* aad;                       /**< Next chunk or remainder of data for authentication                   */
    uint32 aadLength;                       /**< Length of the provided message or chunk                              */
}ecy_hsm_AuthUpdateParamT;

/* *********** Deprecated Macro definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_AES_BLOCK_SIZE_BITS
 */
#define AES_BLOCK_SIZE_BITS ecy_hsm_AES_BLOCK_SIZE_BITS
/**
 * @deprecated by @ref ecy_hsm_AES_BLOCK_SIZE_BYTES
 */
#define AES_BLOCK_SIZE_BYTES ecy_hsm_AES_BLOCK_SIZE_BYTES
/**
 * @deprecated by @ref ecy_hsm_AES_BLOCK_SIZE_WORDS
 */
#define AES_BLOCK_SIZE_WORDS ecy_hsm_AES_BLOCK_SIZE_WORDS
/**
 * @deprecated by @ref ecy_hsm_SM4_BLOCK_SIZE_BITS
 */
#define SM4_BLOCK_SIZE_BITS ecy_hsm_SM4_BLOCK_SIZE_BITS
/**
 * @deprecated by @ref ecy_hsm_SM4_BLOCK_SIZE_BYTES
 */
#define SM4_BLOCK_SIZE_BYTES ecy_hsm_SM4_BLOCK_SIZE_BYTES
/**
 * @deprecated by @ref ecy_hsm_SM4_BLOCK_SIZE_WORDS
 */
#define SM4_BLOCK_SIZE_WORDS ecy_hsm_SM4_BLOCK_SIZE_WORDS
/**
 * @deprecated by @ref ecy_hsm_AES_BLOCK_SIZE_BYTES_LOG2
 */
#define AES_BLOCK_SIZE_BYTES_LOG2 ecy_hsm_AES_BLOCK_SIZE_BYTES_LOG2
/**
 * @deprecated by @ref ecy_hsm_AES_BLOCK_SIZE_WORDS_LOG2
 */
#define AES_BLOCK_SIZE_WORDS_LOG2 ecy_hsm_AES_BLOCK_SIZE_WORDS_LOG2
/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by @ref ecy_hsm_AuthUpdateParamTag
 */
#define HSM_AuthUpdateParamT ecy_hsm_AuthUpdateParamT
/**
 * @deprecated by @ref ecy_hsm_AuthUpdateParamTag
 */
#define HSM_AuthUpdateParamTag ecy_hsm_AuthUpdateParamTag
/* *** global constants ***********************************************************************/

/* *** exported interfaces ********************************************************************/

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/* *INDENT-OFF* */
#ifdef __cplusplus
    } /* extern "C" */
#endif
/* *INDENT-ON* */

/**
 * @}
 */

#endif /* Multiple inclusion lock  */

/* *** history ********************************************************************************/

/*/
 * @history 2014-03-10 [CPL] #2014-03-10CPL. First implementation.
 */
