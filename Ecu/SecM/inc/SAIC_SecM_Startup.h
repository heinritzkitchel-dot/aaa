/*********************************************************************************************************************
*
* Description:     Security Module. Used for required signature/hash calculations of startup phase.
* FileName:        SAIC_Safety_Startup.h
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
#ifndef  SAIC_SECM_STARTUP_H
#define  SAIC_SECM_STARTUP_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
#include "ecy_hsm_csai.h"
#include "SAIC_SecM_Common.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define Fbl_Set_SBITicketValid(state)       (SbaTicketStatus = state)
#define Fbl_Get_SBITicketValid()            (SbaTicketStatus)

#define Fbl_Set_HsmRegParam(id,addr,len)    (HsmRegParaDynamic.ModuleID=id, HsmRegParaDynamic.StartAddr=addr, HsmRegParaDynamic.Length=len)
#define Fbl_Get_HsmRegParam()               (HsmRegParaDynamic)
#define Fbl_Clr_HsmRegParam()               (HsmRegParaDynamic.ModuleID=0, HsmRegParaDynamic.StartAddr=0, HsmRegParaDynamic.Length=0)

#define SBA_TICKET_PARSE_BUFFER         LocalSbaTicketRamBuf

/***** Generic data type index (always at the very start) ******/
#define SBA_MODULEID_IDX 0u                         /**< Module ID is SBA file start field, in front of any header */

/***** Field static indexes in Signed Header Info  SBA ******/
#define SBA_SIGNER_INFO_NATIONAL_IDX            (SBA_MODULEID_IDX + SAIC_MODULE_ID_LEN)                         /**< Sign National field index: 2*/
#define SBA_SIGNATURE_NATION_IDX                (SBA_SIGNER_INFO_NATIONAL_IDX + SIGNER_INFO_LENGTH)             /**< Signature National field index: 166 */
#define SBA_SIGNER_INFO_INTERNATIONAL_INDX      (SBA_SIGNATURE_NATION_IDX + SIGNATURE_LENGTH)                   /**< Sign international field index: */
#define SBA_SIGNATURE_INTERNATIONAL_IDX         (SBA_SIGNER_INFO_INTERNATIONAL_INDX + SIGNER_INFO_LENGTH)       /**< Signature International field index */

#define CERT_FORMAT_LEN                         (1u)        /**< Certification format length*/
#define PRODUCT_MOD_NUM_LEN                     (8u)        /**< Serial Number length*/
#define USER_PARAM_LEN                          (16u)       /**< User Paramters length*/
#define CERT_EXP_DATA_LEN                       (3u)        /**< Certificate Expiration Date length*/
#define CERT_SERIAL_NUM_LEN                     (4u)        /**< Certificate serial number length*/
#define CERT_ALGORITHM_IDENTI_LEN               (1u)        /**< Certificate algorithm identity length*/
#define PUBLIC_KEY_CURVE_PARAM_LEN              (1u)        /**< Curve paramerers of public key length*/
#define HASH_ALGORITHM_IDENTI_LEN               (1u)        /**< Hash algorithm identify length*/
#define ROOT_PUBLIC_KEY_INDEX_LEN               (1u)        /**< Root public key index length*/
#define SIGN_CERT_PUBLIC_KEY                    (64u)       /**< Signing certificate public key*/
#define CERT_SIGNATURE_LEN                      (64u)       /**< Certificate signature*/

#define SBA_NATION_CERT_FORMAT_IDX                      (SBA_SIGNER_INFO_NATIONAL_IDX)                                 /**< Certification format index*/
#define SBA_NATION_PRODUCT_MOD_NUM_IDX                  (SBA_NATION_CERT_FORMAT_IDX+CERT_FORMAT_LEN)                          /**< Serial Number index*/
#define SBA_NATION_USER_PARAM_IDX                       (SBA_NATION_PRODUCT_MOD_NUM_IDX+PRODUCT_MOD_NUM_LEN)                  /**< User Paramters index*/
#define SBA_NATION_CERT_EXP_DATA_IDX                    (SBA_NATION_USER_PARAM_IDX+USER_PARAM_LEN)                            /**< Certificate Expiration Date index*/
#define SBA_NATION_CERT_SERIAL_NUM_IDX                  (SBA_NATION_CERT_EXP_DATA_IDX+CERT_EXP_DATA_LEN)                      /**< Certificate serial number index*/
#define SBA_NATION_CERT_ALGORITHM_IDENTI_IDX            (SBA_NATION_CERT_SERIAL_NUM_IDX+CERT_SERIAL_NUM_LEN)                  /**< Certificate algorithm identity index*/
#define SBA_NATION_PUBLIC_KEY_CURVE_PARAM_IDX           (SBA_NATION_CERT_ALGORITHM_IDENTI_IDX+CERT_ALGORITHM_IDENTI_LEN)      /**< Curve paramerers of public key index*/
#define SBA_NATION_HASH_ALGORITHM_IDENTI_IDX            (SBA_NATION_PUBLIC_KEY_CURVE_PARAM_IDX+PUBLIC_KEY_CURVE_PARAM_LEN)    /**< Hash algorithm identify index*/
#define SBA_NATION_ROOT_PUBLIC_KEY_INDEX_IDX            (SBA_NATION_HASH_ALGORITHM_IDENTI_IDX+HASH_ALGORITHM_IDENTI_LEN)      /**< Root public key index index*/
#define SBA_NATION_SIGN_CERT_PUBLIC_KEY                 (SBA_NATION_ROOT_PUBLIC_KEY_INDEX_IDX+ROOT_PUBLIC_KEY_INDEX_LEN)      /**< Signing certificate public key*/
#define SBA_NATION_CERT_SIGNATURE_IDX                   (SBA_NATION_SIGN_CERT_PUBLIC_KEY+SIGN_CERT_PUBLIC_KEY)                /**< Certificate signature*/

#define SBA_INTERNATION_CERT_FORMAT_IDX                 (SBA_SIGNER_INFO_INTERNATIONAL_INDX)                                       /**< Certification format index*/
#define SBA_INTERNATION_PRODUCT_MOD_NUM_IDX             (SBA_INTERNATION_CERT_FORMAT_IDX+CERT_FORMAT_LEN)                          /**< Serial Number index*/
#define SBA_INTERNATION_USER_PARAM_IDX                  (SBA_INTERNATION_PRODUCT_MOD_NUM_IDX+PRODUCT_MOD_NUM_LEN)                  /**< User Paramters index*/
#define SBA_INTERNATION_CERT_EXP_DATA_IDX               (SBA_INTERNATION_USER_PARAM_IDX+USER_PARAM_LEN)                            /**< Certificate Expiration Date index*/
#define SBA_INTERNATION_CERT_SERIAL_NUM_IDX             (SBA_INTERNATION_CERT_EXP_DATA_IDX+CERT_EXP_DATA_LEN)                      /**< Certificate serial number index*/
#define SBA_INTERNATION_CERT_ALGORITHM_IDENTI_IDX       (SBA_INTERNATION_CERT_SERIAL_NUM_IDX+CERT_SERIAL_NUM_LEN)                  /**< Certificate algorithm identity index*/
#define SBA_INTERNATION_PUBLIC_KEY_CURVE_PARAM_IDX      (SBA_INTERNATION_CERT_ALGORITHM_IDENTI_IDX+CERT_ALGORITHM_IDENTI_LEN)      /**< Curve paramerers of public key index*/
#define SBA_INTERNATION_HASH_ALGORITHM_IDENTI_IDX       (SBA_INTERNATION_PUBLIC_KEY_CURVE_PARAM_IDX+PUBLIC_KEY_CURVE_PARAM_LEN)    /**< Hash algorithm identify index*/
#define SBA_INTERNATION_ROOT_PUBLIC_KEY_INDEX_IDX       (SBA_INTERNATION_HASH_ALGORITHM_IDENTI_IDX+HASH_ALGORITHM_IDENTI_LEN)      /**< Root public key index index*/
#define SBA_INTERNATION_SIGN_CERT_PUBLIC_KEY            (SBA_INTERNATION_ROOT_PUBLIC_KEY_INDEX_IDX+ROOT_PUBLIC_KEY_INDEX_LEN)      /**< Signing certificate public key*/
#define SBA_INTERNATION_CERT_SIGNATURE_IDX              (SBA_INTERNATION_SIGN_CERT_PUBLIC_KEY+SIGN_CERT_PUBLIC_KEY)                /**< Certificate signature*/


/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/
typedef enum
{
    ERR_OK = 0,
    ERR_OPERATION_FAIL = 1,
    ERR_VERIFY_FAIL = 2,
} ErrorT;

typedef enum
{
    SM2_ALGORITHM = 0x04u,
    ECC_ALGORITHM = 0x01u,
}eAlgorithmTypes;

typedef enum
{
    SBA_VALID               = 0x00u,        /** \brief SBA existence and valid*/
    SBA_SIGNER_INFO_INVALUD = 0x01u,        /** \brief SBA existence but signer info invalid*/
    SBA_SIGNATURE_INVALID   = 0x02u,        /** \brief SBA existence but signature invalid*/
    SBA_INEXISTENCE         = 0x03u,        /** \brief SBA inexistence*/
}eSbaTicketsStatus;
/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/
extern eSbaTicketsStatus SbaTicketStatus;
extern vHsmRegCfg HsmRegParaDynamic;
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
* Name              :   Security_BootInit()
* Description       :   Function to initialize the Secure Booting feature with HSM, Has to be called firstly.
* Parameters[in]    :
* Limitations       :
* ReturnType        :   ERR_OK = HSM has started and is ready for Secure Booting
                        ERR_OPERATION_FAIL = Boot process can not continue
*********************************************************************************************************************/
extern ErrorT Security_BootInit(void);
/*********************************************************************************************************************
* Name              :   Security_BootVerifySoftware()
* Description       :   Function to verify a specific software part.
* Parameters[in]    :
* Limitations       :   BootInit has to be called and return with OK
                        Function is not reentrant,
                        Function is synchronous.
* ReturnType        :   ERR_OK = Verification was successful
                        ERR_OPERATION_FAIL = Verification could not be executed
*********************************************************************************************************************/
extern ErrorT Security_BootVerifySoftware(uint32 id);
/*********************************************************************************************************************
* Name              :   Security_BootUpdateSoftware()
* Description       :   Function to update the information for software verification.
                        SHALL be called after every software update before marking the software part as valid.
* Properties        :   Function is not reentrant, Function is synchronous
* Parameters[in]    :
* Limitations       :   BootInit has to be called and return with OK
* ReturnType        :   ERR_OK = Information for verification was successfully updated
                        ERR_OPERATION_FAIL = Information could not be updated, the update process SHALL be aborted
*********************************************************************************************************************/
extern ErrorT Security_BootUpdateSoftware(uint32 id, uint32 address, uint32 size);
/*********************************************************************************************************************
* Name              :   Security_BootDeInit()
* Description       :   Function to un-initialize the Secure Booting feature with HSM. Has to be called before jumping 
                        out of FBL.
* Properties        :   Function is not reentrant, Function is synchronous
* Parameters[in]    :
* Limitations       :   BootInit has to be called and return with OK
* ReturnType        :   ERR_OK = FBL can be left
                        ERR_OPERATION_FAIL = Boot process can not continue
*********************************************************************************************************************/
extern ErrorT Security_BootDeInit(void);
/*********************************************************************************************************************
* Name              :   Security_UpdateInit()
* Description       :   Function to initialize the Secure Updating feature with HSM. Has to be called firstly.
* Properties        :   
* Parameters[in]    :
* Limitations       :   BootInit has to be called and return with OK
* ReturnType        :   ERR_OK = HSM has started and is ready for Secure Updating
                        ERR_OPERATION_FAIL = Boot process can not continue
*********************************************************************************************************************/
extern ErrorT Security_UpdateInit(void);
/*********************************************************************************************************************
* Name              :   Security_UpdateHash_SM3()
* Description       :   Function to calculate the SM3 hash for a given data block
* Preconditions     :   UpdateInit has to be called and return with OK, digest buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   BootInit has to be called and return with OK
* ReturnType        :   ERR_OK = Calculation was successful (digest is valid)
                        ERR_OPERATION_FAIL = Calculation could not be executed (digest is not valid)
*********************************************************************************************************************/
extern ErrorT Security_UpdateHash_SM3(const uint8* data, uint32 size, uint8* digest);
/*********************************************************************************************************************
* Name              :   Security_UpdateHash_SHA256()
* Description       :   Function to calculate the SHA256 hash for a given data block
* Preconditions     :   UpdateInit has to be called and return with OK, digest buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   BootInit has to be called and return with OK
* ReturnType        :   ERR_OK = Calculation was successful (digest is valid)
                        ERR_OPERATION_FAIL = Calculation could not be executed (digest is not valid)
*********************************************************************************************************************/
extern ErrorT Security_UpdateHash_SHA256(const uint8* data, uint32 size, uint8* digest);
/*********************************************************************************************************************
* Name              :   Security_UpdateSignVerify_SM2()
* Description       :   Function to verify a SM2 signature
* Preconditions     :   UpdateInit has to be called and return with OK, signature buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   
* ReturnType        :   ERR_OK = Verification was successful
                        ERR_VERIFY_FAIL = Verification failed
                        ERR_OPERATION_FAIL = Verification could not be executed
*********************************************************************************************************************/
extern ErrorT Security_UpdateSignVerify_SM2(const uint8* data, uint32 size, const uint8* signature);
/*********************************************************************************************************************
* Name              :   Security_UpdateSignVerify_SM2()
* Description       :   Function to verify a SHA256 signature
* Preconditions     :   UpdateInit has to be called and return with OK, signature buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   
* ReturnType        :   ERR_OK = Verification was successful
                        ERR_VERIFY_FAIL = Verification failed
                        ERR_OPERATION_FAIL = Verification could not be executed
*********************************************************************************************************************/
extern ErrorT Security_UpdateSignVerify_RSA(const uint8* data, uint32 size, const uint8* signature);
/*********************************************************************************************************************
* Name              :   Security_SetSignVerifyKeyECC()
* Description       :   Function to set the key used for ECC based signature verification
* Preconditions     :   UpdateInit has to be called and return with OK, signature buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   
* ReturnType        :   ERR_OK = Key was saved and can be used with Verify API
                        ERR_OPERATION_FAIL = Key was not saved and Verify API can not be used
*********************************************************************************************************************/
extern ErrorT Security_SetSignVerifyKeyECC(const uint8* key, uint32 size);
/*********************************************************************************************************************
* Name              :   Security_SetSignVerifyKeyRSA()
* Description       :   Function to set the key used for RSA based signature verification
* Preconditions     :   UpdateInit has to be called and return with OK, signature buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   
* ReturnType        :   ERR_OK = Key was saved and can be used with Verify API
                        ERR_OPERATION_FAIL = Key was not saved and Verify API can not be used
*********************************************************************************************************************/
extern ErrorT Security_SetSignVerifyKeyRSA(const uint8* modulus, uint32 size, uint32 exponent);
/*********************************************************************************************************************
* Name              :   Security_SetSignVerifyKeyECC()
* Description       :   Function to un-initialize the Secure Updating feature with HSM. Has to be called before 
                        jumping out of FBL.
* Preconditions     :   UpdateInit has to be called and return with OK, signature buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   
* ReturnType        :   ERR_OK = FBL can be left
                        ERR_OPERATION_FAIL = Boot process can not continue
*********************************************************************************************************************/
extern ErrorT Security_UpdateDeInit(void);
/*********************************************************************************************************************
* Name              :   HSM_SecureUpdate_SetKeySM2()
* Description       :   Function to un-initialize the Secure Updating feature with HSM. Has to be called before 
                        jumping out of FBL.
* Preconditions     :   UpdateInit has to be called and return with OK, signature buffer is 32 byte large
* Properties        :   -Function is not reentrant. -Function is synchronous
* Parameters[in]    :
* Limitations       :   
* ReturnType        :   ERR_OK = FBL can be left
                        ERR_OPERATION_FAIL = Boot process can not continue
*********************************************************************************************************************/
extern ecy_hsm_Csai_ErrorT HSM_SecureUpdate_SetKeySM2(const uint8* key, uint32 key_size);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SbaTickets_Verification
* Description       :   Read, check and validate SBA ticket and set state flags accordingly.
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern void Fbl_SecM_SbaTickets_Verification(void);
#endif /*SAIC_SECM_STARTUP_H*/