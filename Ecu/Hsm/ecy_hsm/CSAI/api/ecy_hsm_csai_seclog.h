/**
 * @file
 ***********************************************************************************************
 * @brief CSAI Secure Log.
 * This header file is part of the Cryptographic Service Application Interface and specifies
 * types and functions for interacting with the HSM secure logging interface of the CycurHSM.
 *
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2019 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

#ifndef ECY_HSM_CSAI_SECLOG_H
#define ECY_HSM_CSAI_SECLOG_H

/**
 * @addtogroup GROUP_CSAI_SECLOG
 * @{
 */

/* *** includes *******************************************************************************/

#include "ecy_hsm_csai_types.h"
#include "ecy_hsm_csai_keyid.h"
#include "ecy_hsm_csai_error.h"

/* *** defines ********************************************************************************/

/* *** type declarations **********************************************************************/

typedef struct ecy_hsm_Csai_SecLog_TimestampTag
{
    uint16 reservedBytes;     /**< Padding 16 bits for alignment */
    uint16 totalEventCounter; /**< Total counter of events within the same power cycle */
    uint32 powerCounter;      /**< Power cycle count */
} ecy_hsm_Csai_SecLog_TimestampT;

typedef struct ecy_hsm_Csai_SecLog_EventEntryTag
{
    uint8                          eventId;       /**< ID for the specific event */
    uint8                          reservedBytes; /**< Padding byte for alignment */
    uint16                         eventCounter;  /**< Counter of the occurrences of the event */
    ecy_hsm_Csai_SecLog_TimestampT timestamp;     /**< Timing based identifier of the occurred event */
} ecy_hsm_Csai_SecLog_EventEntryT;

/**
 * @brief List of all the internal and external event IDs.
 */
typedef enum ecy_hsm_Csai_SecLog_EventId
{
    /* List of HSM sided event IDs */
    ecy_hsm_CSAI_INTERNAL_EVENT_BASE                                    =   0x00U,  /**< Base event ID for internal (HSM) events */
    ecy_hsm_CSAI_INTERNAL_EVENT_JTAG_RELEASE_SUCCESS                    =   0x00U,  /**< HSM JTAG release success (secure debug) */
    ecy_hsm_CSAI_INTERNAL_EVENT_JTAG_RELEASE_FAIL                       =   0x01U,  /**< HSM JTAG release no success (secure debug) */
    ecy_hsm_CSAI_INTERNAL_EVENT_LIFECYCLE_SWITCH_SUCCESS                =   0x02U,  /**< Lifecycle switch to different state */
    ecy_hsm_CSAI_INTERNAL_EVENT_LIFECYCLE_SWITCH_FAIL                   =   0x03U,  /**< Lifecycle switch no success */
    ecy_hsm_CSAI_INTERNAL_EVENT_MANIPULATION_FLAG                       =   0x04U,  /**< RTMD Global manipulation counter, indicates if non-authentic sw was detected */
    ecy_hsm_CSAI_INTERNAL_EVENT_MANIPULATION_COUNTER                    =   0x05U,  /**< RTMD Manipulation counter incremented for authentic->non authentic & non authentic -> authentic transitions */
    ecy_hsm_CSAI_INTERNAL_EVENT_LIFECYCLE_SWITCH_PRIVMODESERIAL_SUCCESS =   0x06U,  /**< Counter for every successful lifecycle change in privileged mode */
    ecy_hsm_CSAI_INTERNAL_EVENT_SIZE,                                               /**< Number of internal events */

    /* List of HOST sided event IDs */
    ecy_hsm_CSAI_EXTERNAL_EVENT_BASE                        =   0x80U,  /**< Base event ID for external (HOST) events */
    ecy_hsm_CSAI_EXTERNAL_EVENT_0                           =   0x80U,  /**< External event 0 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_1                           =   0x81U,  /**< External event 1 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_2                           =   0x82U,  /**< External event 2 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_3                           =   0x83U,  /**< External event 3 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_4                           =   0x84U,  /**< External event 4 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_5                           =   0x85U,  /**< External event 5 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_6                           =   0x86U,  /**< External event 6 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_7                           =   0x87U,  /**< External event 7 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_8                           =   0x88U,  /**< External event 8 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_9                           =   0x89U,  /**< External event 9 */
    ecy_hsm_CSAI_EXTERNAL_EVENT_SIZE,                                   /**< (ecy_hsm_CSAI_EXTERNAL_EVENT_SIZE - ecy_hsm_CSAI_EXTERNAL_EVENT_BASE) gives the number of external events */

    ecy_hsm_CSAI_EVENT_INVALID                              =   0xFFU   /**< Constant to signal an invalid event ID */
} ecy_hsm_Csai_SecLog_EventIdT;

/* *** global constants ***********************************************************************/

/* *** exported interfaces ********************************************************************/

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/**
 * [$DD 1352]
 * Provide access to environment data given by the Host which will be added to internal HSM Events.
 *
 * @note
 * DFLASH data operations will always performed in background priority.
 *
 * @param[in]    hSession         Handle to the session in which the job will be placed.
 * @param[in]    priority         Requested scheduling priority for this job on the HSM.
 * @param[in]    pEnvData         Pointer to the environment data.
 * @param[in]    envDataNumBytes  Length, in bytes, of the environment data.
 * @param[out]   phJob            Receives the job handle of the initialized job.
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 *
 * @note  The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle.
 *
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid.
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed.
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED          There was another job already in progress in the session.
 * - @ref ecy_hsm_CSAI_ERR_POINTER_ALIGNMENT            An address or pointer parameter was not four-byte aligned.
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecLogConfig (ecy_hsm_Csai_SessionHandleT hSession,
                                             ecy_hsm_Csai_JobPriorityT   priority,
                                             void*                       pEnvData,
                                             uint32                      envDataNumBytes,
                                             ecy_hsm_Csai_JobHandleT*    phJob);

/**
 * [$DD 1362]
 * Read stored secure log entries for a specific event.
 *
 * @details
 * This interface returns all Secure Log events stored in the HSM for a given event.
 * The returned data might be parsed to a customer specific structure.
 *
 * @note
 * DFLASH data operations will always performed in background priority.
 *
 * @param[in]   hSession           Handle to the session in which the job will be placed.
 * @param[in]   priority           Requested scheduling priority for this job on the HSM.
 * @param[in]   eventId            Id of the event to be queried.
 * @param[out]  pLogEntries        Pointer to buffer to receive the secure log entries.
 * @param[in]   logEntriesNumBytes Length, in bytes, of the buffer to receive the secure log entries.
 * @param[out]  pLogEntriesCount   Pointer to buffer to receive the number of log entries.
 * @param[out]  phJob              Receives the job handle of the initialized job.
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 *
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle.
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid.
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed.
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED          There was another job already in progress in the session.
 * - @ref ecy_hsm_CSAI_ERR_BUFFER_TOO_SMALL             If @p pEventData is not large enough.
 * - @ref ecy_hsm_CSAI_ERR_KEY_ID_INVALID               If @p eventId could not be matched to any configured event.
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecLogRead (ecy_hsm_Csai_SessionHandleT hSession,
                                           ecy_hsm_Csai_JobPriorityT   priority,
                                           uint8                       eventId,
                                           void*                       pLogEntries,
                                           uint32                      logEntriesNumBytes,
                                           uint32*                     pLogEntriesCount,
                                           ecy_hsm_Csai_JobHandleT*    phJob);

/**
 * [$DD 1363]
 * Write secure log entry to the HSM secure storage, enhanced with additional environment
 * information.
 *
 * - Finalization and result query:
 *      The caller finishes and polls for the result of the write operation using
 *      @ref ecy_hsm_Csai_PollHandle.
 *
 * @note
 * DFLASH data operations will always performed in background priority.
 *
 * @param[in]   hSession            Handle to the session in which the job will be placed.
 * @param[in]   priority            Requested scheduling priority for this job on the HSM.
 * @param[in]   eventId             ID of the event to be logged.
 * @param[in]   pContextData        Pointer to buffer of data which shall be added to the log entry.
 * @param[in]   contextDataNumBytes Length, in bytes, of the provided data.
 * @param[out]  phJob               Receives the job handle of the initialized job.
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle.
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid.
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed.
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED          There was another job already in progress in the session.
 * - @ref ecy_hsm_CSAI_ERR_KEY_ID_INVALID               If @p eventId could not be matched to any configured event.
 * - @ref ecy_hsm_CSAI_ERR_EEPROM_FULL                  Maximum amount of stored log entries for the @p eventId is reached.
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecLogWrite (ecy_hsm_Csai_SessionHandleT hSession,
                                            ecy_hsm_Csai_JobPriorityT   priority,
                                            uint8                       eventId,
                                            const void*                 pContextData,
                                            uint32                      contextDataNumBytes,
                                            ecy_hsm_Csai_JobHandleT*    phJob);


/* *INDENT-OFF* */
#ifdef __cplusplus
} /* extern "C" */
#endif
/* *INDENT-ON* */

/**
 * @}
 */

#endif /* Multiple inclusion lock  */
