/*********************************************************************************************************************
*
* Description:     Security Module. Used for required security configuration.
* FileName:        SAIC_Safety_Cfg.h
* Company:         ETAS GmbH (www.etas.com)
*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Copyright ETAS GmbH 2021. All rights reserved, also regarding any disposal,
* exploitation, reproduction, editing, distribution, as well as in the event of applications
* for industrial property rights.
*
**********************************************************************************************************************
* History:
**********************************************************************************************************************
* Author        Date            Comment
**********************************************************************************************************************
ETAS          2022/04/10      initial commit
**********************************************************************************************************************/


/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
#include "SAIC_SecM_HsmApis.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
                         
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/


/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
/* Example Code for calling HSM functions for Trustred Boot and Secure Updating use-cases */
static ecy_hsm_Csai_SessionHandleT hBootSession = ecy_hsm_CSAI_INVALID_SESSION_HANDLE_VALUE;
static ecy_hsm_Csai_SessionHandleT hUpdateSession = ecy_hsm_CSAI_INVALID_SESSION_HANDLE_VALUE;
/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
/*********************************************************************************************************************
 *  GetResource
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
static void GetResource(void)
{
    SchM_Enter_HSM_EXCLUSIVE_AREA();
}
/*********************************************************************************************************************
 *  ReleaseResource
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
static void ReleaseResource(void)
{
    SchM_Exit_HSM_EXCLUSIVE_AREA();
}
/*********************************************************************************************************************
 *  GetCounterValue
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
static void GetCounterValue(uint32* pStartingValue) /* Get ms count */
{
    TickType Tickets;

    Tickets = (TickType)GET_SYSTEM_TIMER();
    *pStartingValue = HSM_CFG_TICKS2MS_COUNTER(Tickets);
}
/*********************************************************************************************************************
 *  GetElapsedCounterValue
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
static void GetElapsedCounterValue(uint32 value, uint32* pElapsedValue) /* Get ms different */
{
    Hsm_GetElapsedValue(&value,pElapsedValue);
}
/*********************************************************************************************************************
 *  Hsm_Init
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT Hsm_Init(void)
{
    // ecy_hsm_Csai_ErrorT error;
 
    // error = ecy_HSM_ConfigureCallouts(GetResource, ReleaseResource,GetCounterValue, GetElapsedCounterValue);
    // if (ecy_hsm_CSAI_SUCCESS != error) return error;
 
    // error = ecy_HSM_WaitForBooted(EXAMPLE_TIMEOUT);
    // if (ecy_hsm_CSAI_SUCCESS != error) return error;
 
    // error = ecy_HSM_Release();
    // if (ecy_hsm_CSAI_SUCCESS != error) return error;
 
    // error = ecy_HSM_WaitForMode(HSM_MODE_CORE_APP, EXAMPLE_TIMEOUT);
    // if (ecy_hsm_CSAI_SUCCESS != error) return error;
 
    // error = ecy_HSM_Configure(NULL_PTR, 0);
    // if (ecy_hsm_CSAI_SUCCESS != error) return error;
 
    return ecy_hsm_CSAI_SUCCESS;
}
/*********************************************************************************************************************
 *  Hsm_TrustedBoot_Init
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT Hsm_TrustedBoot_Init(void)
{
    ecy_hsm_Csai_ErrorT error;

    error = ecy_hsm_Csai_OpenSession(ecy_hsm_CSAI_SESSION_MODE_NON_BLOCKING, ecy_hsm_CSAI_PRIO_MEDIUM, &hBootSession);

    return error;
}
/*********************************************************************************************************************
 *  Hsm_TrustedBoot_Verify
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT Hsm_TrustedBoot_Verify(uint32 id)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    error = ecy_hsm_Csai_TbRequestSwVerification(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, id, 0U, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_TrustedBoot_Setup
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_TrustedBoot_Setup(uint32 id, uint32 address, uint32 size)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;
    uint32 CurState, HwState;

    error = ecy_hsm_Csai_GetLifecycleState(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, &CurState, &HwState, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    if (ecy_hsm_CSAI_LC_STATE_PRODUCTION == CurState)
    {
        error = ecy_hsm_Csai_SetLifecycleState(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, ecy_hsm_CSAI_LC_STATE_INFIELD1, &hJob);
        if (ecy_hsm_CSAI_SUCCESS != error) return error;

        error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
        if (ecy_hsm_CSAI_SUCCESS != error) return error;
    }

    error = ecy_hsm_Csai_TbRefTblPartInit(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, id, address, TB_BOOT_MODE_SECURE, 0, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_TbRefTblPartUpdate(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, (const uint8*)address, size, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_TbRefTblPartFinish(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    uint32 Count = 0;

    error = ecy_hsm_Csai_TbRefTblFinalize(hBootSession, ecy_hsm_CSAI_PRIO_MEDIUM, &Count, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}

/*********************************************************************************************************************
 *  Hsm_TrustedBoot_DeInit
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT Hsm_TrustedBoot_DeInit(void)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    error = ecy_hsm_Csai_CloseSessionAsync(hBootSession, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_Init
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_Init(void)
{
    ecy_hsm_Csai_ErrorT error;

    error = ecy_hsm_Csai_OpenSession(ecy_hsm_CSAI_SESSION_MODE_NON_BLOCKING, ecy_hsm_CSAI_PRIO_MEDIUM, &hUpdateSession);

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_CalculateSM3
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_CalculateSM3(const uint8 * data, uint32 size, uint8 * digest)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    uint32 Count = 32;
    error = ecy_hsm_Csai_Hash(hUpdateSession, ecy_hsm_CSAI_SM3, ecy_hsm_CSAI_PRIO_MEDIUM, data, size, digest, 32, &Count, FALSE, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_CalculateSHA256
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_CalculateSHA256(const uint8 * data, uint32 size, uint8 * digest)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    uint32 Count = 32;
    error = ecy_hsm_Csai_Hash(hUpdateSession, ecy_hsm_CSAI_SHA2_256, ecy_hsm_CSAI_PRIO_MEDIUM, data, size, digest, 32, &Count, FALSE, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_VerifyRSA
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_VerifyRSA(const uint8 * data, uint32 data_size, const uint8 * sign, uint32 sign_size)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    uint32 ResultFlag = 0;
    error = ecy_hsm_Csai_SignVerify(
        hUpdateSession,
        ecy_hsm_CSAI_RSA_SSA_PSS_SHA256, KEY_PUB_RSA,
        ecy_hsm_CSAI_PRIO_MEDIUM,
        data, data_size,
        sign, sign_size,
        &ResultFlag,
        &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return ResultFlag == 1 ? ecy_hsm_CSAI_SUCCESS : ecy_hsm_CSAI_ERR_INVALID_PARAM;
}
/*********************************************************************************************************************
 *  Security_UpdateDeInit
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT Security_UpdateDeInit(void)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    error = ecy_hsm_Csai_CloseSessionAsync(hUpdateSession, &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_SetKeySM2
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_SetKeySM2(const uint8* key, uint32 key_size)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;
    ecy_hsm_Csai_KeyHandleT hKey;
    ecy_hsm_Csai_KeyRefT keyRef =
    {
        .type = ecy_hsm_CSAI_KEYTYPE_ECDSA_PUBLIC,
        .u.eccpub =
        {
            .pubKey = key,
            .pubKeyLength = key_size,
            .keySize = ecy_hsm_CSAI_KEYSIZE_256,
        }

    };
    error = ecy_hsm_Csai_InjectKey(hUpdateSession, ecy_hsm_CSAI_PRIO_MEDIUM, &keyRef, 0, &hKey, &hJob);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;
    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;
    ecy_hsm_Csai_WriteKeyToNvmKeyStore(hUpdateSession, ecy_hsm_CSAI_PRIO_MEDIUM, hKey, KEY_PUB_SM2, &hJob);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;
    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_VerifySM2
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_VerifySM2(const uint8* data, uint32 data_size, const uint8* sign, uint32 sign_size)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    uint32 ResultFlag = 0;
        error = ecy_hsm_Csai_SignVerify(
        hUpdateSession,
        ecy_hsm_CSAI_SM2_DSA_SM3, KEY_PUB_SM2,
        ecy_hsm_CSAI_PRIO_MEDIUM,
        data, data_size,
        sign, sign_size,
        &ResultFlag,
        &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return ResultFlag == 1 ? ecy_hsm_CSAI_SUCCESS : ecy_hsm_CSAI_ERR_INVALID_PARAM;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_SetKeyECC
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_SetKeyECC(const uint8 * key, uint32 key_size)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;
    ecy_hsm_Csai_KeyHandleT hKey;
    ecy_hsm_Csai_KeyRefT keyRef =
    {
        .type = ecy_hsm_CSAI_KEYTYPE_ECDSA_PUBLIC,
        .u.eccpub =
        {
            .pubKey = key,
            .pubKeyLength = key_size,
            .keySize = ecy_hsm_CSAI_KEYSIZE_256,
        }

    };
    error = ecy_hsm_Csai_InjectKey(hUpdateSession, ecy_hsm_CSAI_PRIO_MEDIUM, &keyRef, 0, &hKey, &hJob);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;
    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;
    ecy_hsm_Csai_WriteKeyToNvmKeyStore(hUpdateSession, ecy_hsm_CSAI_PRIO_MEDIUM, hKey, KEY_PUB_ECC, &hJob);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;
    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);

    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return error;
}
/*********************************************************************************************************************
 *  HSM_SecureUpdate_VerifyECC
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/
ecy_hsm_Csai_ErrorT HSM_SecureUpdate_VerifyECC(const uint8* data, uint32 data_size, const uint8* sign, uint32 sign_size)
{
    ecy_hsm_Csai_ErrorT error;
    ecy_hsm_Csai_JobHandleT hJob;

    uint32 ResultFlag = 0;
    error = ecy_hsm_Csai_SignVerify(
        hUpdateSession,
        ecy_hsm_CSAI_SECP256_SHA_256, KEY_PUB_ECC,
        ecy_hsm_CSAI_PRIO_MEDIUM,
        data, data_size,
        sign, sign_size,
        &ResultFlag,
        &hJob);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    error = ecy_hsm_Csai_WaitForHandle(hJob, NULL_PTR, NULL_PTR, BOOT_TIMEOUT);
    if (ecy_hsm_CSAI_SUCCESS != error) return error;

    return ResultFlag == 1 ? ecy_hsm_CSAI_SUCCESS : ecy_hsm_CSAI_ERR_INVALID_PARAM;
}
/*********************************************************************************************************************
 *  Hsm_TrustedBoot_Init
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \param[in]  
 *  \return     
 ********************************************************************************************************************/