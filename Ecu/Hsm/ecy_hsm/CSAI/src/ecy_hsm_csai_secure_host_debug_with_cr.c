/**
 * @file
 ***********************************************************************************************
 * @brief Implementation of CSAI Secure Host Debug with Challenge Response operations.
 *
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2022 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/


#if defined(GUAM)
#include "ecy_hsm_general.h"
#else
#include "ecy_hsm_general_pubcfg.h"
#endif
#include "ecy_hsm_csai.h"
#include "ecy_hsm_csai_secure_host_debug_with_cr.h"
#include "ecy_hsm_csai_sss.h"

#ifdef ECY_HSM_VMS_SSS_SECURE_HOST_DEBUG_WITH_CR_SCRIPT_ID
#if ECY_HSM_VMS_SSS_SECURE_HOST_DEBUG_WITH_CR_SCRIPT_ID != 3U
#error "SCRIPT ID inconsistent"
#endif
#else
#define ECY_HSM_VMS_SSS_SECURE_HOST_DEBUG_WITH_CR_SCRIPT_ID 3U
#endif

/* CSAI Secure HOST Debug with CR - Get challenge */
/* [$Satisfies $DD 1986] */
/* PRQA S 1503 2 */ /* <Deviation: rule_2.1_1503_CSAI */
ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_secure_host_debug_with_cr_GetChallenge(ecy_hsm_Csai_SessionHandleT                         hSession,
                                                                      ecy_hsm_Csai_JobPriorityT                           priority,
                                                                      const ecy_hsm_Csai_WrappedGetChallengeParamStructT* pParams,
                                                                      ecy_hsm_Csai_JobHandleT*                            phJob)
{
    ecy_hsm_Csai_ErrorT             errorCode = ecy_hsm_CSAI_ERR_NOT_SUPPORTED;
    ecy_hsm_Csai_Sss_StatusInfoT    statusInfo;

    /* Check use case ID */
    if (ecy_hsm_Csai_secure_host_debug_with_cr_get_challenge_v0 == pParams->useCaseID)
    {
        /* Prepare script inputs */
        ecy_hsm_Csai_Sss_ScriptInputT scriptInputs[] =
        {
            {0UL, pParams->getChallengeParameters.param0.encKeyId},              /* SHD_CR_SCRIPT_INPUT_ENC_KEY_ID */
            {1UL, (uint32)pParams->getChallengeParameters.param0.clientIV},      /* SHD_CR_SCRIPT_INPUT_CLIENT_IV */
            {2UL, (uint32)pParams->getChallengeParameters.param0.clientEncData}, /* SHD_CR_SCRIPT_INPUT_CLIENT_ENC_DATA */
            {3UL, pParams->getChallengeParameters.param0.ownerKeyId},            /* SHD_CR_SCRIPT_INPUT_OWNER_KEY_ID */
            {4UL, (uint32)pParams->getChallengeParameters.param0.serverIV},      /* SHD_CR_SCRIPT_INPUT_SERVER_IV */
            {5UL, (uint32)pParams->getChallengeParameters.param0.serverEncData}  /* SHD_CR_SCRIPT_INPUT_SERVER_ENC_DATA */
        };

        /* Execute Script Init */
        errorCode = ecy_hsm_Csai_Sss_ScriptInit(hSession,
                                                priority,
                                                ECY_HSM_VMS_SSS_SECURE_HOST_DEBUG_WITH_CR_SCRIPT_ID,
                                                phJob,
                                                NULL_PTR,
                                                0U);

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* In case of no error, wait for the job to be finished */
            do
            {
                errorCode = ecy_hsm_Csai_PollHandle( (ecy_hsm_Csai_JobHandleT)hSession );
            }
            while(ecy_hsm_CSAI_FC_PENDING == errorCode);
        }

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* Add script input */
            errorCode = ecy_hsm_Csai_Sss_SetScriptInputs(hSession,
                                                         priority,
                                                         scriptInputs,
                                                         sizeof(scriptInputs) / sizeof(scriptInputs[0]),
                                                         phJob,
                                                         NULL_PTR,
                                                         0U);
        }

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* In case of no error, wait for the job to be finished */
            do
            {
                errorCode = ecy_hsm_Csai_PollHandle( (ecy_hsm_Csai_JobHandleT)hSession );
            }
            while(ecy_hsm_CSAI_FC_PENDING == errorCode);
        }

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* Execute RunScript */
            errorCode = ecy_hsm_Csai_Sss_RunScript(hSession, priority, &statusInfo, phJob, NULL_PTR, 0U);
        }

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* In case of no error, wait for the job to be finished */
            do
            {
                errorCode = ecy_hsm_Csai_PollHandle( (ecy_hsm_Csai_JobHandleT)hSession );
            }
            while(ecy_hsm_CSAI_FC_PENDING == errorCode);
        }

        if ((ecy_hsm_CSAI_SUCCESS == errorCode) && (ecy_hsm_SSS_VM_WAITING != statusInfo.vmState))
        {
            errorCode = ecy_hsm_CSAI_ERR_INVALID_STATE;
        }
    }

    /* Update given job handle */
    if( phJob != NULL_PTR )
    {
        *phJob = hSession;
    }

    return errorCode;
}

/* CSAI Secure HOST Debug with CR - Get challenge response */
/* [$Satisfies $DD 1987] */
/* PRQA S 1503 2 */ /* <Deviation: rule_2.1_1503_CSAI */
ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_secure_host_debug_with_cr_VerifyResponse(ecy_hsm_Csai_SessionHandleT                           hSession,
                                                                        ecy_hsm_Csai_JobPriorityT                             priority,
                                                                        const ecy_hsm_Csai_WrappedVerifyResponseParamStructT* pParams,
                                                                        ecy_hsm_Csai_JobHandleT*                              phJob)
{
    ecy_hsm_Csai_ErrorT             errorCode = ecy_hsm_CSAI_ERR_NOT_SUPPORTED;
    ecy_hsm_Csai_Sss_StatusInfoT    statusInfo;

    /* Check use case ID */
    if (ecy_hsm_Csai_secure_host_debug_with_cr_verify_response_v0 == pParams->useCaseID)
    {
        /* Prepare script input paramters */
        ecy_hsm_Csai_Sss_ScriptInputT scriptInputs[] =
        {
            {0UL, (uint32)pParams->verifyResponseParameters.param0.clientIV},           /* SHD_CR_SCRIPT_INPUT_CLIENT_RESP_IV */
            {1UL, (uint32)pParams->verifyResponseParameters.param0.clientResponseData}, /* SHD_CR_SCRIPT_INPUT_CLIENT_RESP_DATA */
            {2UL, (uint32)pParams->verifyResponseParameters.param0.verificationResult}  /* SHD_CR_SCRIPT_INPUT_CHECK_RESULT */
        };

        /* Set valid script inputs */
        errorCode = ecy_hsm_Csai_Sss_SetScriptInputs(hSession,
                                                     priority,
                                                     scriptInputs,
                                                     sizeof(scriptInputs) / sizeof(scriptInputs[0]),
                                                     phJob,
                                                     NULL_PTR,
                                                     0U);

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* In case of no error, wait for the job to be finished */
            do
            {
                errorCode = ecy_hsm_Csai_PollHandle( (ecy_hsm_Csai_JobHandleT)hSession );
            }
            while(ecy_hsm_CSAI_FC_PENDING == errorCode);
        }

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* Execute RunScript */
            errorCode = ecy_hsm_Csai_Sss_RunScript(hSession, priority, &statusInfo, phJob, NULL_PTR, 0U);
        }

        if (ecy_hsm_CSAI_SUCCESS == errorCode)
        {
            /* In case of no error, wait for the job to be finished */
            do
            {
                errorCode = ecy_hsm_Csai_PollHandle( (ecy_hsm_Csai_JobHandleT)hSession );
            }
            while(ecy_hsm_CSAI_FC_PENDING == errorCode);
        }

        if ((ecy_hsm_CSAI_SUCCESS == errorCode) && (ecy_hsm_SSS_VM_FINISHED != statusInfo.vmState))
        {
            errorCode = ecy_hsm_CSAI_ERR_INVALID_STATE;
        }
    }

    /* Update given job handle */
    if( phJob != NULL_PTR )
    {
        *phJob = hSession;
    }

    return errorCode;
}
