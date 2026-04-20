/**
 * @file
 ***********************************************************************************************
 * @brief CSAI challenge response operations
 * This header file is part of the Cryptographic Service Application Interface and specifies
 * types and functions for challenge response
 *
 ***********************************************************************************************
 */

#ifndef ECY_HSM_CSAI_CR_H
#define ECY_HSM_CSAI_CR_H

/* *** includes *******************************************************************************/

#include "ecy_hsm_csai.h"
#include "ecy_hsm_csai_vms_pub_cr.h"
/**
 * @addtogroup GROUP_CSAI_CR
 * @{
 *
 * The challenge response service provides interfaces to perform certain challenge response protocols.
 * The supported challenge response protocols depends on which features are enabled in the variant
 * configuration.
 * 
 * Since the protocols are normally user/customer/oem specific, the details of each protocol are not
 * documented with the common challenge response interfaces, but instead in use case specific
 * documentation.
 *
 */

/* *** defines ********************************************************************************/

/* *** type declarations **********************************************************************/

/**
 * Define different nonce types
 */
typedef enum ecy_hsm_Csai_CR_NonceCtrl
{
    ecy_hsm_CSAI_CR_NONCE_RND              = 0UL,          /**< Nonce from RND                       */
    ecy_hsm_CSAI_CR_NONCE_RESERVED         = 0x7fffffffUL  /**< Reserved value to enforce long enums */
} ecy_hsm_Csai_CR_NonceCtrlT;


/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/**
 * @brief Builds a challenge message for the specified use case.
 *
 * This function is responsible, to build the challenge by means of its calling parameters and returns the challenge
 * in a buffer on the Host-side.
 * 
 * [$Satisfies $SW_ARCH 892][$Satisfies $SW_ARCH 889][$Satisfies $SW_ARCH 891]
 * 
 * @param[in]  hSession                      Handle to the session in which the job will be placed
 * @param[in]  priority                      Requested scheduling priority for this job on the HSM
 *                                           (NOTE: Operation can only be executed on background priority)
 * @param[in]  useCaseId                     Use Case inside the Challenge Message for ecy_hsm_Csai_CR_UseCaseT
 * @param[out] pResponse                     Pointer to buffer to receive challenge
 * @param[in]  numBytes                      Size of the pResponse buffer 
 * @param[out] pNumBytesChallenge            It returns the number of the generated challenge bytes 
 * @param[in]  nonceCtrl                     Enum to determine the type of the nonce to be generated
 * @param[in]  pChallengeParamT              Pointer to the structure to receive the use case specific parameters
 *                                           The structure to be used depends on the @c useCaseId. Please refer
 *                                           to the use case specific headers for details.
 * @param[out] phJob                         Receives the job handle of the initialized job
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS             The call succeeded. HSM is ready for programming sequence
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE  The given session handle is invalid
 *   - @ref ecy_hsm_CSAI_FC_BUSY             Another job is still pending completion in this session
 *                                           Either finish the previous job or cancel the running job
 *                                           using @ref ecy_hsm_Csai_CancelJob
 *
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                  A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED                 The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED                  The given challenge response parameter is not supported by this HSM build
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED            The Job is in the wrong state to perform this operation
 * - @ref ecy_hsm_CSAI_ERR_POINTER_ALIGNMENT              In general, pointers should be aligned to four-byte boundaries
 * - @ref ecy_hsm_CSAI_ERR_TRNG                           True Random Number Generator reports an error
 */

ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_CR_GetChallenge(ecy_hsm_Csai_SessionHandleT  hSession,
                                               ecy_hsm_Csai_JobPriorityT    priority,
                                               ecy_hsm_Csai_CR_UseCaseT     useCaseId,
                                               uint8*                       pResponse,
                                               uint32                       numBytes,
                                               uint32*                      pNumBytesChallenge,
                                               ecy_hsm_Csai_CR_NonceCtrlT   nonceCtrl,
                                               void*                        pChallengeParamT,
                                               ecy_hsm_Csai_JobHandleT*     phJob             );
/**
 * 
 * @brief Transfers response data for a later verification
 *
 * This function transfers a given response to the hsm:
 * * TransferResponse can be used as single call or as streaming interface.
 * ** as a single call, @c pResponse and @c numBytes represent a complete transfer of the response data
 * ** as a streaming interface call, @c pResponse and @c numBytes represent a chunk of data
 * [$Satisfies $SW_ARCH 892][$Satisfies $SW_ARCH 891]
 *
 * @param[in]  hJob             Handle to the initialized job
 * @param[in]  useCaseId        Use Case inside the Challenge Message for ecy_hsm_Csai_CR_UseCaseT
 * @param[in]  pTransferParamT  Pointer to the structure to receive the use case specific parameters
 *                              The structure to be used depends on the @c useCaseId. Please refer
 *                              to the use case specific headers for details.
 * @param[in]  pResponse        Pointer to a buffer to send a chunk or all of the challenge response
 * @param[in]  numBytes         Length of the whole response data
 * @param[in]  numBytesCurrent  Number of bytes of response sent for this call 
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS             The call succeeded. The operation is pending on the HSM
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE  The given session handle is invalid
 *   - @ref ecy_hsm_CSAI_FC_BUSY             Another job is still pending completion in this session.
 *                                           Either finish the previous job or cancel the running job
 *                                           using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                          A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED                         The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED                    There was another job already in progress in the session
 * - @ref ecy_hsm_CSAI_ERR_WRONG_KEY_TYPE                         The keyId referred to a key which was not of type
 *                                                                @ref ecy_hsm_Csai_KeyTypeT
 * - @ref ecy_hsm_CSAI_ERR_NO_SPACE_FOR_KEY_HANDLE                no more key handles are available
 * - @ref ecy_hsm_CSAI_ERR_POINTER_ALIGNMENT                      In general, pointers should be aligned to four-byte boundaries
 * - @ref ecy_hsm_CSAI_ERR_BUFFER_TOO_SMALL                       The output data was too large to fit into the given buffer, nothing was written
 * - @ref ecy_hsm_CSAI_ERR_INCONSISTENT_PARAM_SET                 At least one given parameter of the call is wrong, invalid or out of range.
 * - @ref ecy_hsm_CSAI_ERR_KEY_ID_INVALID                         The supplied key ID does not map to a valid key slot
 * - @ref ecy_hsm_CSAI_ERR_INPUT_TOO_LARGE                        The response input is too large
 * */

ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_CR_TransferResponse(ecy_hsm_Csai_JobHandleT   hJob,
                                                   ecy_hsm_Csai_CR_UseCaseT  useCaseId,
                                                   void*                     pTransferParamT,
                                                   const uint8*              pResponse,
                                                   uint32                    numBytes,
                                                   uint32                    numBytesCurrent);

/**
 * @brief Verifies a response of a challenge response.
 *
 * This function verifies the response to a challenge response request.
 *
 * In combination with the @ref ecy_hsm_Csai_CR_TransferResponse a chunk wise transfer is possible.
 * [$Satisfies $SW_ARCH 892][$Satisfies $SW_ARCH 889][$Satisfies $SW_ARCH 891]
 * 
 * @param[in]  hJob             Handle to the initialized job
 * @param[in]  useCaseId        Use Case inside the Challenge Message for ecy_hsm_Csai_CR_UseCaseT
 * @param[in]  pVerifyParamT    Pointer to the structure to receive the use case specific parameters
 *                              The structure to be used depends on the @c useCaseId. Please refer
 *                              to the use case specific headers for details.
 * @param[in]  pResponse        Pointer to a buffer to send a chunk or all of the challenge response
 * @param[in]  numBytes         Length of the whole response data
 * @param[in]  numBytesCurrent  Number of bytes of response sent for this call 
 * @param[out] pResult          A flag that carries the result of the verification 
 * 
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS             The call succeeded. The operation is pending on the HSM
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE  The given session handle is invalid
 *   - @ref ecy_hsm_CSAI_FC_BUSY             Another job is still pending completion in this session.
 *                                           Either finish the previous job or cancel the running job
 *                                           using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                          A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED                         The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED                    There was another job already in progress in the session
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED                          Any subtype of challenge or response that is not supported
 * - @ref ecy_hsm_CSAI_ERR_SECUACC_RESPONSE_TOTALDATA_SIZE_WRONG  This error occurs when the expected response data (specified
 *                                                                in the first call of ecy_hsm_Csai_CR_TransferResponse) is not
 *                                                                equal to the transferred data until now (the summary of all
 *                                                                chunk values)
 * - @ref ecy_hsm_CSAI_ERR_SECUACC_RESPONSE_INVALID_MSG_TYPE      Unsupported response message type
 * - @ref ecy_hsm_CSAI_ERR_INPUT_TOO_LARGE                        The response input is too large
 */

ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_CR_VerifyResponse(ecy_hsm_Csai_JobHandleT   hJob,
                                                 ecy_hsm_Csai_CR_UseCaseT  useCaseId,
                                                 void*                     pVerifyParamT,
                                                 const uint8*              pResponse,
                                                 uint32                    numBytes,
                                                 uint32                    numBytesCurrent,
                                                 uint32*                   pResult          );

/** @} */ // GROUP_CR

/* *INDENT-OFF* */
#ifdef __cplusplus
    } /* extern "C" */
#endif
/* *INDENT-ON* */

#endif /* ECY_HSM_CSAI_CR_H */
