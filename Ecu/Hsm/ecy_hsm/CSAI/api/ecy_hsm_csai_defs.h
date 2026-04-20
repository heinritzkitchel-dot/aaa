/* Int Hint : File from cycurHSM at : hsm_host_if\include\csai\csaidefs.h*/
/**
 * @file
 ***********************************************************************************************
 * @brief CSAI Definitions.
 * This header file is part of the Cryptographic Service Application Interface and specifies
 * general preprocessor definitions used throughout the interface.
 *

 ***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

/* PRQA S 0883 EOF */ /* <Deviation: dir_4.10_0883 */
#ifndef ECY_HSM_CSAI_DEFS_H
#define ECY_HSM_CSAI_DEFS_H

/* *** includes *******************************************************************************/
  /* To avoid the Guam specfic file includes*/
#if defined(GUAM)
#include "ecy_hsm_general.h"
#else
#include "ecy_hsm_general_pubcfg.h"
#endif

/* *** defines ********************************************************************************/

/**
 * @addtogroup GROUP_CSAI_DEFS
 * @{
 */

#if ecy_hsm_CSAI_BUILD_TYPE == APP
#   ifndef ecy_hsm_CSAI_DECLSPEC
    /** Define the C declaration specifier to use */
#       define ecy_hsm_CSAI_DECLSPEC extern
#   endif
#   ifndef ecy_hsm_CSAI_CALL
    /** Define the C call semantic to use */
#       define ecy_hsm_CSAI_CALL
#   endif
#endif

#if ecy_hsm_CSAI_BUILD_TYPE == LIB
#   ifndef ecy_hsm_CSAI_DECLSPEC
#       define ecy_hsm_CSAI_DECLSPEC extern
#   endif
#   ifndef ecy_hsm_CSAI_CALL
#       define ecy_hsm_CSAI_CALL
#   endif
#endif

/* *** type declarations **********************************************************************/

/* *** global constants ***********************************************************************/

/* *** exported interfaces ********************************************************************/

/**
 * @}
 */

#endif /* Multiple inclusion lock  */

/* *** history ********************************************************************************/

/*/
 * @history 2014-03-10 [CPL] #2014-03-10CPL. First implementation.
 */
