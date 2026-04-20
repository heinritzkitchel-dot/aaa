/**
 * @file
 ***********************************************************************************************
 * @brief CSAI Secure Logging.
 * This header file is part of the Cryptographic Service Application Interface and specifies
 * types for interacting with the HSM secure logging.
 *
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2019 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

#ifndef ECY_HSM_APPLET_SECLOG_H
#define ECY_HSM_APPLET_SECLOG_H
/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "ecy_hsm_applet.h"
#include "ecy_hsm_service_seclog.h"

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
 * @brief Possible states for secure logging applet
 * @details
 * @section APPLET_SECLOG Secure logging applet
 *
 * @subsection APPLET_SECLOG_STATES Applet states
 *
 * @startuml
 * state "ecy_hsm_APPLET_SECLOG_CFG" as ConfigLog           : Configure SecLog context data buffer
 * state "ecy_hsm_APPLET_SECLOG_WRITE" as WriteEvent        : Write external event data with added context data to HSM
 * state "ecy_hsm_APPLET_SECLOG_READ" as ReadEvent          : Read out SecLog logs for a given EventID
 * state "ecy_hsm_APPLET_SECLOG_READOEM" as ReadOemEvent    : Read SecLog data in a specific format
 *
 * [*] --> ConfigLog
 * ConfigLog --> [*]
 *
 * [*] --> WriteEvent
 * WriteEvent --> [*]
 *
 * [*] --> ReadEvent
 * ReadEvent --> [*]
 *
 * [*] --> ReadOemEvent
 * ReadOemEvent --> [*]
 *
 * @enduml
 */
typedef enum ecy_hsm_Applet_SecureLogging_StateT
{
    ecy_hsm_APPLET_SECLOG_CFG,         /**< state for config log */
    ecy_hsm_APPLET_SECLOG_WRITE,       /**< state for write log */
    ecy_hsm_APPLET_SECLOG_READ,        /**< state for read entries */
    ecy_hsm_APPLET_SECLOG_READOEM,     /**< state for read entries */
    /* This needs to be the final entry */
    ecy_hsm_APPLET_SECLOG_NUMSTATES    /**< number of states */
} ecy_hsm_Applet_SecureLogging_StateT;

/* *********** Deprecated enum definitions ***************/
/**
 * @deprecated by ecy_hsm_APPLET_SECLOG_CFG
 */
#define APPLET_SECLOG_CFG ecy_hsm_APPLET_SECLOG_CFG
/**
 * @deprecated by ecy_hsm_APPLET_SECLOG_WRITE
 */
#define APPLET_SECLOG_WRITE ecy_hsm_APPLET_SECLOG_WRITE
/**
 * @deprecated by ecy_hsm_APPLET_SECLOG_READ
 */
#define APPLET_SECLOG_READ ecy_hsm_APPLET_SECLOG_READ
/**
 * @deprecated by ecy_hsm_APPLET_SECLOG_READOEM
 */
#define APPLET_SECLOG_READOEM ecy_hsm_APPLET_SECLOG_READOEM
/**
 * @deprecated by ecy_hsm_APPLET_SECLOG_NUMSTATES
 */
#define APPLET_SECLOG_NUMSTATES ecy_hsm_APPLET_SECLOG_NUMSTATES
/* *********** Deprecated type definitions ***************/
/**
 * @deprecated by ecy_hsm_Applet_SecureLogging_StateT
 */
#define Applet_SecureLogging_StateT ecy_hsm_Applet_SecureLogging_StateT

/**
 * Applet context data for the Secure Logging Configuration operation
 * @ingroup APPLET_CONTEXT
 */
typedef HSM_SecureLoggingCfgParamT Applet_SecureLoggingCfgCtx_tst;

/**
 * Applet context data for the Secure Logging Read operation
 * @ingroup APPLET_CONTEXT
 */
typedef HSM_SecureLoggingRdParamT Applet_SecureLoggingRdCtx_tst;

/**
 * Applet context data for the Secure Logging Write operation
 * @ingroup APPLET_CONTEXT
 */
typedef HSM_SecureLoggingWrParamT Applet_SecureLoggingWrCtx_tst;

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
/**
 * @brief Secure Logging applet control structure
 */
extern const Applet_ts Applet_SecureLogging_HSM;

/**
 * @}
 */
#endif /* ECY_HSM_APPLET_SECLOG_H */
