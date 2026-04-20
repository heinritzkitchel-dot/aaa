/**
 * @file
 ***********************************************************************************************
 * @brief ECY HSM CSAI Trusted boot operations
 * This header file is part of the Trusted Boot Interface and specifies types and functions
 *

 ***********************************************************************************************
 */

#ifndef ECY_HSM_CSAI_TRUST_BOOT_H
#define ECY_HSM_CSAI_TRUST_BOOT_H

/**
 * @addtogroup GROUP_CSAI_TRUST_BOOT
 * @{
 */

/* *** includes *******************************************************************************/
#include "Std_Types.h"
#include "ecy_hsm_csai.h"
#include "ecy_hsm_csai_vms_pub_data.h"
#include "ecy_hsm_csai_keyid.h"

/**
 * @image html states_TrustedBoot_Verify.png "Verification States of a SW- Parts (Shared-RAM)"
 * @image rtf states_TrustedBoot_Verify.png "Verification States of a SW- Parts (Shared-RAM)"
 */
/* *** defines ********************************************************************************/

/* Compatibility macros: old function names are still supported to ensure compatibility with previous releases */
#define ecy_hsm_CSAI_TB_RequestSwVerification(p1,p2,p3,p4,p5)       ecy_hsm_Csai_TbRequestSwVerification(p1,p2,p3,p4,p5)
#define ecy_hsm_CSAI_TB_GetSwIdStatus(p1,p2,p3,p4,p5,p6,p7)         ecy_hsm_Csai_TbGetSwIdStatus(p1,p2,p3,p4,p5,p6,p7)
#define ecy_hsm_CSAI_TB_EndOfBootChain(p1,p2,p3)                    ecy_hsm_Csai_TbEndOfBootChain(p1,p2,p3)

/* FROM HERE: This Defines will be removed after be set in a global config data*/

/** Define TB boot verification modes */
#define ecy_hsm_CSAI_TB_BOOT_MODE_BOOTABLE                                       ((uint8)0x01) /**< SW part is responsible for Host boot */
#define ecy_hsm_CSAI_TB_BOOT_MODE_SECURE                                         ((uint8)0x02) /**< SW part is marked for secure boot */
#define ecy_hsm_CSAI_TB_BOOT_MODE_AUTHENTIC                                      ((uint8)0x04) /**< SW part is marked for authentic boot */
#define ecy_hsm_CSAI_TB_BOOT_MODE_RTMD_ONCE                                      ((uint8)0x08) /**< SW part is marked for a first run of RTMD */
#define ecy_hsm_CSAI_TB_BOOT_MODE_RTMD_CONT                                      ((uint8)0x10) /**< SW part is marked for a continuous RTMD */
#define ecy_hsm_CSAI_TB_BOOT_MODE_AUTHENTIC_EXTENDED_RESET                       ((uint8)0x20) /**< SW part is marked for authentic boot. If not authentic, ECU will reset */
#define ecy_hsm_CSAI_TB_BOOT_MODE_SECURE_WITH_DIRECT_RELEASE                     ((uint8)0x40) /**< SW part is marked for secure boot with direct release */

/** Defines necessary to extend the verification mirror table */
#define ecy_hsm_CSAI_TB_VER_HOST_PATTERN     0xDEAD0000U /**< HOST sided handshake pattern */
#define ecy_hsm_CSAI_TB_VER_HSM_PATTERN      0xBEEF0000U /**< HSM sided handshake pattern */
#define ecy_hsm_CSAI_TB_VER_PATTERN_MSK      0xFFFF0000U /**< Bitmask for handshake patterns */
#define ecy_hsm_CSAI_TB_VER_VERSION_MSK      0x0000FFFFU /**< Bitmask of version information */

/** Default (legacy) size of Trusted boot reference table */
#define ecy_hsm_CSAI_TB_REF_TABLE_SIZE_LEGACY       12

/** Signature verification modes (as defined in field @ref SwPartVerifSignMode)
 * @internal
 * @note If these values are updated, please consider updating the corresponding enumeration
 *       values of @ref SW_PART_TABS_SIGN_MODE in the cfg_intdata.yml file as well.
 * @endinternal
 */
#define ecy_hsm_CSAI_TB_VERIFMODE_NONE                                   ((uint8)0U) /**< TABS verification is disabled (must be 0 for backward-compatibility) */
#define ecy_hsm_CSAI_TB_VERIFMODE_MEMMAPPED_CERT                         ((uint8)1U) /**< Memory-mapped certificate mode */
#define ecy_hsm_CSAI_TB_VERIFMODE_KEYSTORE_PUBKEY                        ((uint8)2U) /**< Keystore-based public key mode */
#define ecy_hsm_CSAI_TB_VERIFMODE_KEYSTORE_CERT                          ((uint8)3U) /**< Keystore-based certificate mode */
#define ecy_hsm_CSAI_TB_VERIFMODE_MANUAL_HEADER_BASED_VERIFICATION_V1    ((uint8)4U) /**< Manual header based SwPart verification version 1 */

/* *********** Deprecated definitions ***************/
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_BOOTABLE
 */
#define TB_BOOT_MODE_BOOTABLE ecy_hsm_CSAI_TB_BOOT_MODE_BOOTABLE
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_SECURE
 */
#define TB_BOOT_MODE_SECURE ecy_hsm_CSAI_TB_BOOT_MODE_SECURE
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_AUTHENTIC
 */
#define TB_BOOT_MODE_AUTHENTIC ecy_hsm_CSAI_TB_BOOT_MODE_AUTHENTIC
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_RTMD_ONCE
 */
#define TB_BOOT_MODE_RTMD_ONCE ecy_hsm_CSAI_TB_BOOT_MODE_RTMD_ONCE
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_RTMD_CONT
 */
#define TB_BOOT_MODE_RTMD_CONT ecy_hsm_CSAI_TB_BOOT_MODE_RTMD_CONT
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_AUTHENTIC_EXTENDED_RESET
 */
#define TB_BOOT_MODE_AUTHENTIC_EXTENDED_RESET ecy_hsm_CSAI_TB_BOOT_MODE_AUTHENTIC_EXTENDED_RESET
/**
 * @deprecated by ecy_hsm_CSAI_TB_BOOT_MODE_SECURE_WITH_DIRECT_RELEASE
 */
#define TB_BOOT_MODE_SECURE_WITH_DIRECT_RELEASE ecy_hsm_CSAI_TB_BOOT_MODE_SECURE_WITH_DIRECT_RELEASE
/**
 * @deprecated by ecy_hsm_CSAI_TB_VER_HOST_PATTERN
 */
#define TB_VER_HOST_PATTERN ecy_hsm_CSAI_TB_VER_HOST_PATTERN
/**
 * @deprecated by ecy_hsm_CSAI_TB_VER_HSM_PATTERN
 */
#define TB_VER_HSM_PATTERN ecy_hsm_CSAI_TB_VER_HSM_PATTERN
/**
 * @deprecated by ecy_hsm_CSAI_TB_VER_PATTERN_MSK
 */
#define TB_VER_PATTERN_MSK ecy_hsm_CSAI_TB_VER_PATTERN_MSK
/**
 * @deprecated by ecy_hsm_CSAI_TB_VER_VERSION_MSK
 */
#define TB_VER_VERSION_MSK ecy_hsm_CSAI_TB_VER_VERSION_MSK
/**
 * @deprecated by ecy_hsm_CSAI_TB_VER_VERSION_MSK
 */
#define TB_REF_TABLE_SIZE_LEGACY ecy_hsm_CSAI_TB_REF_TABLE_SIZE_LEGACY
/**
 * @deprecated by ecy_hsm_CSAI_TB_VERIFMODE_NONE
 */
#define TB_VERIFMODE_NONE ecy_hsm_CSAI_TB_VERIFMODE_NONE
/**
 * @deprecated by ecy_hsm_CSAI_TB_VERIFMODE_MEMMAPPED_CERT
 */
#define TB_VERIFMODE_MEMMAPPED_CERT ecy_hsm_CSAI_TB_VERIFMODE_MEMMAPPED_CERT
/**
 * @deprecated by ecy_hsm_CSAI_TB_VERIFMODE_KEYSTORE_PUBKEY
 */
#define TB_VERIFMODE_KEYSTORE_PUBKEY ecy_hsm_CSAI_TB_VERIFMODE_KEYSTORE_PUBKEY
/**
 * @deprecated by ecy_hsm_CSAI_TB_VERIFMODE_KEYSTORE_CERT
 */
#define TB_VERIFMODE_KEYSTORE_CERT ecy_hsm_CSAI_TB_VERIFMODE_KEYSTORE_CERT
/**
 * @deprecated by ecy_hsm_CSAI_TB_VERIFMODE_MANUAL_HEADER_BASED_VERIFICATION_V1
 */
#define TB_VERIFMODE_MANUAL_HEADER_BASED_VERIFICATION_V1 ecy_hsm_CSAI_TB_VERIFMODE_MANUAL_HEADER_BASED_VERIFICATION_V1

/* *** type declarations **********************************************************************/

/** Define Trusted Boot verification states */
typedef enum {
    /** Trusted Boot Block initialized from host side*/
    ecy_hsm_TB_STATE_HOST_INIT_E    = -4,
    /** Trusted Boot State no update - not a runtime state, only for internal processing */
    ecy_hsm_TB_STATE_NO_UPDATE      = -3,
    /** Trusted Boot State test currently running */
    ecy_hsm_TB_STATE_PENDING        = -2,
    /** Trusted Boot State not tested */
    ecy_hsm_TB_STATE_NOT_TESTED     = -1,
    /** Trusted Boot Verification failed */
    ecy_hsm_TB_STATE_INVALID_E      = 0,
    /** Trusted Boot Verification successful */
    ecy_hsm_TB_STATE_VALID_E        = 1

} ecy_hsm_TB_Verification_StatesT;

typedef struct
{
    /** The start address of the host SW part to be verified */
    uint32 swPartAddress;
    /** The last verification result for the SW part, read from NVM */
    sint8  swPartLastVerifState;
    /** The current verification result for the SW part*/
    sint8  swPartCurrVerifState;
    /** The ID of the host SW part to be verified by the HSM */
    uint8  swPartId;
    /** The configured TB boot verification mode */
    uint8  swPartVerifBootMode;
} ecy_hsm_TB_VerifTable_RecordT;

typedef struct
{
    /** The version id of the verification table structure */
    uint32 verifTableVersion; /* will be available from a header shared with the host */
    /** The global verification flag */
    sint8  gblVerifStateFlag;
    /** The manipulation verification flag */
    sint8  mnplVerifStateFlag;
    /** Verification process complete flag */
    uint8  verifChainEnded;
    /** At first configuration the Host transmit the number of elements and the HSM response with the HSM max size of elements */
    uint8 numOfElements;
    /** The verification table records with the verification states */
    ecy_hsm_TB_VerifTable_RecordT verifTableInfoArray[TB_REF_TABLE_SIZE];
} ecy_hsm_Host_TB_VerifTableT;

/**
 * @brief Structure of the RTMD manual suspension data
 */
typedef struct
{
    uint8  dataVersion;                                 /**< The version id of the RTMD manual suspension data */
    uint8  rtmdManualSuspensionStatus;                  /**< Status of the RTMD manual suspension */
    uint16 reservedBytes_1;                             /**< Reserved Byte */
    uint16 totalRTMDSuspensions;                        /**< Total number of RTMD suspensions */
    uint16 totalNumberRTMDAutoReactivations;            /**< Total number of RTMD auto reactivations */
    uint32 lastRTMDSuspensionEntryPowerCycleCounter;    /**< Power cycle counter of the last RTMD suspension entry */
    uint32 totalNumberRTMDSuspendedPowerCycles;         /**< Sum of all RTMD suspended power cycles */
} ecy_hsm_Csai_RTMD_ManualSuspensionDataT;

/**
 * @brief List of RTMD suspension data version id
 */
typedef enum
{
    ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_0 = 0x00U,       /**< Only basic data: rtmdManualSuspensionStatus and totalRTMDSuspensions */
    ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_1 = 0x01U,       /**< Basic and power cycle dependent data: rtmdManualSuspensionStatus,
                                                                           totalRTMDSuspensions, totalNumberRTMDAutoReactivations,
                                                                           lastRTMDSuspensionEntryPowerCycleCounter and totalNumberRTMDSuspendedPowerCycles */
    ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_INVALID = 0xFFU, /**< Invalid RTMD manual suspension data version id */
} ecy_hsm_Csai_RTMD_ManualSuspensionDataVersionIdT;

/**
 * @brief List of RTMD manual suspension status
 */
typedef enum {
    ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_STATUS_SUSPENDED     = 0x00U, /**< RTMD is manually suspended */
    ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_STATUS_NOT_SUSPENDED = 0x01U, /**< RTMD is not manually suspended */
    ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_STATUS_INVALID       = 0xFFU, /**< Invalid RTMD manual suspension status */
} ecy_hsm_Csai_RTMD_ManualSuspensionStatusT;

/* *** defines ********************************************************************************/
/*************************************************************************************************/
/**
* @image html Sequence_Diagram.png "Sequence Diagram for Authenticated Boot (Host<->HSM)"
* @image rtf Sequence_Diagram.png "Sequence Diagram for Authenticated Boot (Host<->HSM)"
*/
/* *** global constants ***********************************************************************/

/* *** exported interfaces ********************************************************************/
/*************************************************************************************************/

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/*************************************************************************************************/
/**
 * [$DD 1447]
 * Verify the SW part and check against the saved reference verification value
 * [$Satisfies $SW_ARCH 714]
 *
 * @note
 * - Functions for managing the trusted boot reference table are only available after the lifecyle of
 *   the CycurHSM has been switched away from @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION using the function
 *   @ref ecy_hsm_Csai_SetLifecycleState.
 * - This function will be executed in any lifecycle state of the HSM, except in "Production" state.
 * - If the TABS feature is enabled this function can only be executed with the @ref ecy_hsm_CSAI_PRIO_BACKGROUND
 *   priority.
 *   If the feature is not enabled all priorities are allowed to account for backwards compatibility.
 *
 * @param[in] hSession    Handle to an open HSM session.
 * @param[in] priority    Scheduling priority of the operation on the HSM.
 * @param[in] swPartId    The identifier of the SW part to be verified
 * @param[in] swPartAddr  The Address of the SW Part, if SwPartId is 0
 * @param[out] phJob      Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS                      Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM            Inconsistent parameters have been entered (e.g. invalid ID and address)
 * - @ref ecy_hsm_CSAI_ERR_INVALID_STATE            Lifecycle is in an invalid state (Production)
 * - @ref ecy_hsm_CSAI_ERR_PRIORITY_NOT_ALLOWED     TABS feature is enabled and requested priority was higher than Background
 */
ecy_hsm_Csai_ErrorT ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRequestSwVerification( ecy_hsm_Csai_SessionHandleT hSession,
                                                                            ecy_hsm_Csai_JobPriorityT priority,
                                                                            uint8 swPartId,
                                                                            uint32 swPartAddr,
                                                                            ecy_hsm_Csai_JobHandleT *phJob );


/*************************************************************************************************/
/**
 * [$DD 957]
 * Get current and last Status about SW part ID or SW Start Address
 * [$Satisfies $ARCH 159][$Satisfies $ARCH 147]
 *
 * @note Functions for managing the trusted boot reference table are only available after the lifecyle of
 *       the CycurHSM has been switched away from @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION using the function
 *       @ref ecy_hsm_Csai_SetLifecycleState.
 *
 * @param[in] swPartId                   The ID of the host SW part to get the Status
 * @param[in] swPartAddr                 The start address of the host SW part to get the Status
 * @param[out] pSwPartVerifBootMode      SW Boot Mode
 * @param[out] pSwPartCurrVerifState     The flag pSwPartCurrVerifState represents the current verification result of a given SWPart. The flag for every
 *                                       SWPart is initialized to NOT_TESTED during HSM initialization (in case there is no Secure Boot present).
 *                                       Any ecy_hsm_Csai_TbRequesSwVerfication() call or RTMD trigger will set the flag to PENDING. After the verification
 *                                       process is finished for a SWPart the status is updated to VALID or INVALID.
 * @param[out] pLastSwPartVerifState     The flag pLastSwPartVerifState represents the verification result from the last verification process for a
 *                                       given SWPart. The last state is loaded from memory on call of ecy_HSM_Configure().
 *                                       It is updated to the value of pSwPartCurrVerifState, if the current verification progress has been completed.
 * @param[out] pGblVerifStateFlag        The flag pGblVerifStateFlag is updated after every RTMD run or after calling ecy_hsm_Csai_TbEndOfBootChain().
 *                                       During HSM initialization it is set to NOT_TESTED. It is set to valid, if all SWParts have been checked as valid.
 *                                       It is set to invalid as soon as an invalid SW part was detected during RTMD run or
 *                                       during ecy_hsm_Csai_TbRequestSwVerification().
 * @param[out] pMnplVerifStateFlag       The flag pMnplVerifStateFlag behaves like the former global flag, but an invalid state can not be reset
 *                                       for the lifetime of an ECU.
 *
 * @return
 * - @ref ecy_hsm_CSAI_ERR_CFG_VERSION_MISSMATCH    The version of the verification table is inconsistent between host and HSM
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM            A parameter was invalid (e.g. null pointer)
 * - @ref ecy_hsm_CSAI_SUCCESS                      Success
 */
ecy_hsm_Csai_ErrorT ecy_hsm_Csai_TbGetSwIdStatus( uint8 swPartId,
                                                  uint32 swPartAddr,
                                                  uint8 *pSwPartVerifBootMode,
                                                  ecy_hsm_TB_Verification_StatesT *pSwPartCurrVerifState,
                                                  ecy_hsm_TB_Verification_StatesT *pLastSwPartVerifState,
                                                  ecy_hsm_TB_Verification_StatesT *pGblVerifStateFlag,
                                                  ecy_hsm_TB_Verification_StatesT *pMnplVerifStateFlag );

/*************************************************************************************************/
/**
 * [$DD 1349] [$Satisfies $ARCH 840]
 * *
 * Get maximum size of elements in HSM trusted boot table
 *
 * @param[out] pNumOfElements            number of elements in the trusted boot table on HSM side
 *
 * @return
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM  Null Pointer as parameter
 * - @ref ecy_hsm_CSAI_SUCCESS            Success
 */
ecy_hsm_Csai_ErrorT ecy_hsm_Csai_TbGetHSMMaxNumberOfElements( uint32 *pNumOfElements );

/*************************************************************************************************/
/**
 * [$DD 958]
 * This signals that authenticated boot is finished
 * [$Satisfies $ARCH 160]
 *
 * @note
 * - This function will be executed only if the lifecycle state of the HSM is "In Field".
 *
 * @param[in]  hSession  Handle to an open HSM session.
 * @param[in]  priority  Scheduling priority of the operation on the HSM
 * @param[out] phJob     Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_ERR_AES_ACCELERATOR1  Error reported by AES hardware
 * - @ref ecy_hsm_CSAI_SUCCESS               Success
 */
ecy_hsm_Csai_ErrorT ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbEndOfBootChain( ecy_hsm_Csai_SessionHandleT hSession,
                                                                     ecy_hsm_Csai_JobPriorityT priority,
                                                                     ecy_hsm_Csai_JobHandleT *phJob );

/**
 * @}
 */

/**
 * @addtogroup GROUP_CSAI_SECFLASH
 * @{
 * Secure flash programming API
 *
 */

/**
 * @addtogroup GROUP_CSAI_REFTABLE
 * @{
 * functions for handling the reference table
 */

/*************************************************************************************************/
/**
 * [$DD 959]
 * Create a temporary SW-part reference table entry in RAM and initialize CMAC calculation for this SW-part
 * [$Satisfies $ARCH 156]
 *
 * At HSM startup the temporary reference table in RAM contains no entries. This function creates a new entry in
 * the temporary reference table, for a SW-part that the host is willing to update in the host PFlash (a SW-part is
 * a contiguous host flash region). A possibly running RTMD is permanently suspended (until the next reset).
 *
 * The CMAC and length calculation for this SW-part are initialized. The newly created reference table entry will be
 * considered valid only after subsequent calls to the @ref ecy_hsm_Csai_TbRefTblPartUpdate and
 * @ref ecy_hsm_Csai_TbRefTblPartFinish functions.
 *
 * The specified SW-part becomes the active SW-part in this session for all @ref ecy_hsm_Csai_TbRefTblPartUpdate
 * subsequent calls and until @ref ecy_hsm_Csai_TbRefTblPartFinish is called.
 *
 * Special use case: @ref ecy_hsm_Csai_TbRefTblPartFinish may be called directly thereafter (no call to @ref
 * ecy_hsm_Csai_TbRefTblPartUpdate) if the host wants to delete an existing SW-part from the reference table. The
 * resulting SW-part length is 0 in this case.
 *
 * The following session rules apply:
 * - Only one SW-part may be active at a given time in a given session.
 * - Multiple SW-parts may be active at a given time in different sessions. However, these must be distinct SW-parts.
 * (it is not allowed to have the same SW-part active in different sessions at the same time)
 *
 * The following consistency checks are performed before initiating the new SW-part:
 * - If an entry for the same SW-part already exists in the temporary reference table, this entry is re-used (it is
 * invalidated and overwritten, no new entry is created)
 * - The SW-part start address @p swPartAddr shall not be within the address range of an existing SW-part in the
 * temporary reference table (there shall be no overlapping SW-parts). The User of this interface is responsible,
 * that the different entries don't overlap. If an overlap takes place, the older entry will be inconsistent and
 * errors will occur during Trusted Boot/RTMD.
 *
 * @note
 * - Functions for managing the trusted boot reference table are available in the lifecyle of
 *   the CycurHSM @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION and afterwards.
 *   These API's can only be used only after the table has been initialised, either through lifecycle switch or 'full init' API
 * - In case the RTMD feature with the RTMD manual suspension is enabled, the RTMD must be manually
 *   suspended. In case the RTMD is not manually supsended an error will be returned.
 *
 * @warning
 *   In case the RTMD manual suspension is enabled, the behavior of the RTMD suspension will be changed.
 *   - If RTMD manual suspension is disabled, the RTMD will be automatically suspended by the function call
 *     and reactivated after a reset. This is the old behavior.
 *   - If RTMD manual suspension is enabled, the automatic RTMD suspension is deactivated.
 *     The RTMD can only be suspended with @ref ecy_hsm_Csai_TbRtmdSuspend and also needs to be manually
 *     reactivated with @ref ecy_hsm_Csai_TbRtmdReactivate. The RTMD must be suspended befor the function
 *     ecy_hsm_Csai_TbRefTblPartInit is called. If the RTMD is not suspended an error code will be returned.
 *
 * @param[in] hSession          Handle to an open HSM session.
 * @param[in] priority          Scheduling priority of the operation on the HSM.
 * @param[in] swPartId          The identifier of the SW part to be verified. Must not be equal to 0 when the entry does not yet exist.
 *                              If this parameter is set to 0 and the @p swPartAddr is identical to an entry already present in the
 *                              reference table, this entry will be selected for updating.
 * @param[in] swPartAddr        The Address of the SW Part
 * @param[in] swPartBootMode    The boot mode of the SW part. Can be @ref TB_BOOT_MODE_SECURE, @ref TB_BOOT_MODE_AUTHENTIC,
 *                              @ref TB_BOOT_MODE_RTMD_ONCE or @ref TB_BOOT_MODE_RTMD_CONT
 * @param[in] swPartRtmdOrder   The RTMD order of the SW Part
 * @param[out] phJob            Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS                      Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM            Inconsistent parameters have been entered (e.g. invalid ID and address)
 * - @ref ecy_hsm_CSAI_ERR_TB_RTMD_NOT_SUSPENDED    The RTMD is currently not manually suspended
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED           Security critical functions are currently disabled
 *                                                  (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 *
 * @see ecy_hsm_Csai_TbRefTblPartUpdate, ecy_hsm_Csai_TbRefTblPartFinish
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblPartInit( ecy_hsm_Csai_SessionHandleT hSession,
                                                 ecy_hsm_Csai_JobPriorityT priority,
                                                 uint8 swPartId,
                                                 uint32 swPartAddr,
                                                 uint8 swPartBootMode,
                                                 uint8 swPartRtmdOrder,
                                                 ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 1350]
 * Set the address and type of the signature of the active SW-part and specify the keystore-slot of the certificate or public key
 * [$Satisfies $ARCH 715]
 *
 * The address and type of the signature and the key ID of the certificate or public key of the active SW-part
 * for the given session are updated.
 *
 * The active SW-part must have been initialized by a previous call to @ref ecy_hsm_Csai_TbRefTblPartInit.
 *
 * The function can only be called after @ref ecy_hsm_Csai_TbRefTblPartInit. The @ref ecy_hsm_Csai_TbRefTblPartUpdate- @ref ecy_hsm_Csai_TbRefTblPartFinish-sequence
 * should be executed afterwards. This ensures that a particular SW part setup is finished with the @ref ecy_hsm_Csai_TbRefTblPartFinish function.
 * Additionally the @ref APPLET_TB_STATES transitions are simplified by avoiding parallel pathes that could arise when transitions from
 * APPLET_TB_FUNC_REF_Table_PART_INIT->APPLET_TB_FUNC_REF_Table_PART_SET_SIGNATURE and APPLET_TB_FUNC_REF_Table_PART_SET_SIGNATURE->APPLET_TB_FUNC_REF_Table_FINALIZE
 * were allowed.
 *
 * @note
 * - Functions for managing the trusted boot reference table are available in the lifecyle of
 *   the CycurHSM @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION and afterwards.
 * - The signature shall be located completely inside or completely outside of the respective SW-part, it shall not overlap it (in the sense that the signature
 *   shall not be located half-way outside and half-way inside the SW-part).
 *
 * @warning
 * - the function doesn't perform any signature verification. Therefore there is no error returned by the function if the provided signature is invalid.
 * - the function doesn't check the correct location of the signature. No error is returned by the function if the signature overlaps the SW-part, but the TABS feature
 * will always report an invalid SW-part.
 *
 * @param[in] hSession                  Handle to an open HSM session.
 * @param[in] priority                  Scheduling priority of the operation on the HSM.
 * @param[in] swPartSignatureAddress    The address of the signature
 * @param[in] swPartSignatureType       The type of the signature (see: @ref ecy_hsm_Csai_SignatureSchemeT)
 * @param[in] swPartKeyId               The key ID of the certificate or public key
 * @param[in] swPartVerifSignMode       The signature verification mode (must be TB_VERIFMODE_KEYSTORE_PUBKEY or TB_VERIFMODE_KEYSTORE_CERT)
 * @param[out] phJob                    Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM    Inconsistent parameters have been entered (e.g. invalid ID, address or signature verification mode)
 * - @ref ecy_hsm_CSAI_ERR_INVALID_STATE    Current RefTable state is incorrect
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED   Security critical functions are currently disabled
 *                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 *
 * @see ecy_hsm_Csai_TbRefTblPartInit, ecy_hsm_Csai_TbRefTblPartUpdate, ecy_hsm_Csai_TbRefTblPartFinish, ecy_hsm_Csai_TbRefTblFinalize
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblPartSetSignWithKeyId(ecy_hsm_Csai_SessionHandleT hSession,
                                                            ecy_hsm_Csai_JobPriorityT   priority,
                                                            uint32                      swPartSignatureAddress,
                                                            uint16                      swPartSignatureType,
                                                            ecy_hsm_Csai_KeyIdT         swPartKeyId,
                                                            uint8                       swPartVerifSignMode,
                                                            ecy_hsm_Csai_JobHandleT    *phJob);

/*************************************************************************************************/
/**
 * [$DD 1351]
 * Set the address of the signature of the active SW-part and specify the address of the certificate in memory
 * [$Satisfies $ARCH 715]
 *
 * The address of the signature and the memory address of the certificate of the active SW-part
 * for the given session are updated.
 *
 * The active SW-part must have been initialized by a previous call to @ref ecy_hsm_Csai_TbRefTblPartInit.
 *
 * The function can only be called after @ref ecy_hsm_Csai_TbRefTblPartInit. The @ref ecy_hsm_Csai_TbRefTblPartUpdate- @ref ecy_hsm_Csai_TbRefTblPartFinish-sequence
 * should be executed afterwards. This ensures that a particular SW part setup is finished with the @ref ecy_hsm_Csai_TbRefTblPartFinish function.
 * Additionally the @ref APPLET_TB_STATES transitions are simplified by avoiding parallel pathes that could arise when transitions from
 * APPLET_TB_FUNC_REF_Table_PART_INIT->APPLET_TB_FUNC_REF_Table_PART_SET_SIGNATURE and APPLET_TB_FUNC_REF_Table_PART_SET_SIGNATURE->APPLET_TB_FUNC_REF_Table_FINALIZE
 * were allowed.
 *
 * @note
 * - Functions for managing the trusted boot reference table are available in the lifecyle of the CycurHSM @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION and afterwards.
 * - The signature shall be located completely inside or completely outside of the respective SW-part, it shall not overlap it (in the sense that the signature
 *   shall not be located half-way outside and half-way inside the SW-part).
 *
 * @warning
 * - the function doesn't perform any signature verification. Therefore there is no error returned by the function if the provided signature is invalid.
 * - the function doesn't check the correct location of the signature. No error is returned by the function if the signature overlaps the SW-part, but the TABS feature
 * will always report an invalid SW-part.
 *
 * @param[in] hSession                  Handle to an open HSM session.
 * @param[in] priority                  Scheduling priority of the operation on the HSM.
 * @param[in] swPartSignatureAddress    The address of the signature
 * @param[in] swPartCertAddress         The address of the certificate
 * @param[in] swPartVerifSignMode       The signature verification mode (must be TB_VERIFMODE_MEMMAPPED_CERT)
 * @param[out] phJob                    Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM    Inconsistent parameters have been entered (e.g. invalid ID, address or signature verification mode)
 * - @ref ecy_hsm_CSAI_ERR_INVALID_STATE    Current RefTable state is incorrect
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED   Security critical functions are currently disabled
 *                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 *
 * @see ecy_hsm_Csai_TbRefTblPartInit, ecy_hsm_Csai_TbRefTblPartUpdate, ecy_hsm_Csai_TbRefTblPartFinish, ecy_hsm_Csai_TbRefTblFinalize
 */
/* PRQA S 0777 2 */ /* Deviation: rule_5.1_0777 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblPartSetSignWithCertAddress( ecy_hsm_Csai_SessionHandleT hSession,
                                                                   ecy_hsm_Csai_JobPriorityT priority,
                                                                   uint32 swPartSignatureAddress,
                                                                   uint32 swPartCertAddress,
                                                                   uint8 swPartVerifSignMode,
                                                                   ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 960]
 * Update the CMAC of the active SW-part with the given data chunk and calculate the new length of the SW-part
 * [$Satisfies $ARCH 174]
 *
 * The CMAC of the active SW-part for the given session is updated with the content of the provided data chunk.
 *
 * The active SW-part must have been initialized by a previous call to @ref ecy_hsm_Csai_TbRefTblPartInit.
 *
 * The function may be called repeatedly until the complete SW-part has been processed by the HSM.
 * When the complete SW-part has been processed, the @ref ecy_hsm_Csai_TbRefTblPartFinish function must be called.
 *
 * Important restrictions:
 * - The SW-part must be continuous in the host memory. It is therefore not allowed for the host to "skip"
 * some areas within the SW-part address range.
 * - The chunks must be processed in strict steadily increasing host address order.
 *
 * Failing to apply these rules would result in a wrongly computed CMAC and subsequent TrustedBoot / RTMD verification
 * failures.
 *
 * Special use case: @ref ecy_hsm_Csai_TbRefTblPartUpdate shall not be called if the host wants to delete an existing
 * SW-part from the reference table. The host shall call @ref ecy_hsm_Csai_TbRefTblPartInit directly followed by
 * @ref ecy_hsm_Csai_TbRefTblPartFinish.
 *
 * @note Functions for managing the trusted boot reference table are available in the lifecyle of the CycurHSM
 * @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION and afterwards.
 *   @ref ecy_hsm_Csai_SetLifecycleState.
 *
 * @param[in] hSession              Handle to an open HSM session.
 * @param[in] priority              Scheduling priority of the operation on the HSM.
 * @param[in] swPartChunk           A data chunk of the current SW part to be verified
 * @param[in] swPartChunkNumBytes   The length in bytes of the data chunk
 * @param[out] phJob                Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM    Inconsistent parameters have been entered (e.g. invalid ID and address)
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED   Security critical functions are currently disabled
 *                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 *
 * @see ecy_hsm_Csai_TbRefTblPartInit, ecy_hsm_Csai_TbRefTblPartFinish
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblPartUpdate( ecy_hsm_Csai_SessionHandleT hSession,
                                                   ecy_hsm_Csai_JobPriorityT priority,
                                                   const uint8 swPartChunk[],
                                                   uint32 swPartChunkNumBytes,
                                                   ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 961]
 * Finish the CMAC calculation of the active SW-part
 * [$Satisfies $ARCH 158]
 *
 * The previously initiated CMAC calculation (through calls to @ref ecy_hsm_Csai_TbRefTblPartInit and @ref
 * ecy_hsm_Csai_TbRefTblPartUpdate) for a given SW-part is finished.
 *
 * The CMAC reference value of the SW-part and the SW-part length are updated into the corresponding temporary
 * reference table entry, which is then considered to be valid (i.e. ready to be persisted in non-volatile storage).
 *
 * In order for the updated SW-part to be considered by the TrustedBoot & RTMD features, the reference table must be
 * persisted into non-volatile storage by calling the @ref ecy_hsm_Csai_TbRefTblFinalize function.
 *
 * After @ref ecy_hsm_Csai_TbRefTblPartFinish is called, there is no more "active SW-part" for the given session.
 * A new active SW-part may be initiated by calling the @ref ecy_hsm_Csai_TbRefTblPartInit function.
 *
 * In case of VMS configuration @ref MW_TB_SECACC_PROTECTED_DELETE_ENTRY is ENABLED the deletion of an entry will only be allowed
 * when the device is in lifecycle state @ref ecy_hsm_CSAI_LC_STATE_PRIVMODEDEV or @ref ecy_hsm_CSAI_LC_STATE_PRIVMODESERIAL or a valid secure access is executed.
 * Otherwise the function will return @ref ecy_hsm_CSAI_ERR_TB_SECACC_PRIVILEGE_MISSING.
 * If an error is returned by this function the complete update procedure is cancelled and no @ref ecy_hsm_Csai_TbRefTblFinalize is possible.
 *
 * @note Functions for managing the trusted boot reference table are available in the lifecyle of the CycurHSM @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION and afterwards.
 *
 * @param[in] hSession              Handle to an open HSM session.
 * @param[in] priority              Scheduling priority of the operation on the HSM.
 * @param[out] phJob                Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM    Inconsistent parameters have been entered (e.g. invalid ID and address)
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED   Security critical functions are currently disabled
 *                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 * - @ref ecy_hsm_CSAI_ERR_TB_SECACC_PRIVILEGE_MISSING  No Privilege to delete an entry of the trusted boot table
 *
 * @see ecy_hsm_Csai_TbRefTblPartInit, ecy_hsm_Csai_TbRefTblPartUpdate, ecy_hsm_Csai_TbRefTblPartFinish,
 *      ecy_hsm_Csai_TbRefTblFinalize
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblPartFinish( ecy_hsm_Csai_SessionHandleT hSession,
                                                   ecy_hsm_Csai_JobPriorityT priority,
                                                   ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 962]
 * Persist the temporary reference table updates into HSM non-volatile storage
 * [$Satisfies $ARCH 157]
 *
 * This function terminates a sequence of calls to @ref ecy_hsm_Csai_TbRefTblPartInit, @ref ecy_hsm_Csai_TbRefTblPartUpdate
 * and @ref ecy_hsm_Csai_TbRefTblPartFinish for one or multiple SW parts. For each Sw-part a temporary reference
 * table entry was created, which has to be persisted into HSM non-volatile storage for use by the TrustedBoot
 * and RTMD features.
 *
 * The current reference table in non-volatile storage is updated with the information from the temporary reference table
 * according to the following rules:
 * - only valid reference table entries are considered (i.e. entries for which the CMAC calculation was completed)
 *      - if there are invalid entries in the temporary reference table, it is considered inconsistent and the
 *      reference table in non-volatile storage is not updated. An error is returned to the caller.
 * - if the same SW-part (SwId or start address) exists in the current reference table, the existing entry is updated
 *      - if the SW-part length in the temporary reference table is 0, the corresponding entry is deleted from the current
 *      reference table. This allows the host to change the memory layout of the application software, by calling
 *      @ref ecy_hsm_Csai_TbRefTblPartInit followed by @ref ecy_hsm_Csai_TbRefTblPartFinish (without any call to
 *      @ref ecy_hsm_Csai_TbRefTblPartUpdate).
 * - if the SW-part doesn't exist in the current reference table
 *      - if there is space left in the current reference table, a new entry is added to the table
 *      - if there is no space left in the current reference table, an error is returned.
 *
 * In case of any error an inconsistent state is to be assumed. This means that the reference table in non-volatile
 * storage may not correspond to the current state of the host software. This means that subsequent verifications
 * performed by the TrustedBoot & RTMD features after the next HSM startup are likely to fail.
 *
 * In order to ensure that the temporary reference table is consistent the following rules apply:
 * - For each SW-part that was previously initiated by the host (through a call to @ref ecy_hsm_Csai_TbRefTblPartInit),
 * the @ref ecy_hsm_Csai_TbRefTblPartFinish function must have been called.
 * - @ref ecy_hsm_Csai_TbRefTblFinalize shall be called at most once and after all SW-parts have been processed. In case
 * that different SW-parts were processed in different sessions, only a single session may call
 * @ref ecy_hsm_Csai_TbRefTblFinalize.
 *
 * After having being persisted successfully, the temporary reference table in RAM is cleared (no entries anymore).
 * The host may check the pNumPersistedEntries parameter to ensure that all SW-parts that it has programmed have
 * been updated in the reference table and will therefore be considered after the next startup by the TrustedBoot
 * and RTMD features.
 *
 * In case of error the temporary reference table in RAM is also cleared. The host must restart the flash programming
 * process from the beginning.
 *
 * @note Functions for managing the trusted boot reference table are available in the lifecyle of the CycurHSM
 * @ref ecy_hsm_CSAI_LC_STATE_PRODUCTION and afterwards.
 *
 * @param[in] hSession              Handle to an open HSM session.
 * @param[in] priority              Scheduling priority of the operation on the HSM.
 * @param[out] pNumPersistedEntries Pointer to the location of the number of reference table entries that were persisted
 * @param[out] phJob                Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM    Inconsistent parameters have been entered (e.g. invalid ID and address)
 * - @ref ecy_hsm_CSAI_ERR_NO_SPACE_REFTBL  No space left in the reference table
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED   Security critical functions are currently disabled
 *                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 *
 * @see ecy_hsm_Csai_TbRefTblPartInit, ecy_hsm_Csai_TbRefTblPartFinish
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblFinalize( ecy_hsm_Csai_SessionHandleT hSession,
                                                     ecy_hsm_Csai_JobPriorityT priority,
                                                     uint32 *pNumPersistedEntries,
                                                     ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 1472]
 * Creates the table from the reference table configured in the P-Flash config area
 * [$Satisfies $ARCH 156][$Satisfies $ARCH 157][$Satisfies $ARCH 158][$Satisfies $ARCH 174]
 *
 * This function conducts a full reference table CMAC calculation for all SW parts in the production phase
 * For each Sw-part entry a reference table has been updated by taking the configured table in the P-Flash config area
 *
 * @note
 * Trusted boot reference table has to configured in Project_EcucValues.arxml and Target_EcucValues.h files
 *
 * @param[in] hSession              Handle to an open HSM session.
 * @param[in] priority              Scheduling priority of the operation on the HSM.
 * @param[out] phJob                Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM    Inconsistent parameters have been entered (e.g. invalid ID and address)
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED   Security critical functions are currently disabled
 *                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 *  @ref ecy_hsm_CSAI_ERR_LIFECYCLE_WRONG   If the current Lifecycle is not in Production state
 * @see TrustedBoot_InitRefTable
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRefTblFullInit( ecy_hsm_Csai_SessionHandleT hSession,
                                                 ecy_hsm_Csai_JobPriorityT priority,
                                                 ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 1668]
 * This function suspend the RTMD.
 * [$Satisfies $SW_ARCH 1027]
 *
 * @note
 * - DFLASH data operations will always performed in background priority.
 * The DFLASH is needed to store the current RTMD suspend status.
 * - The RTMD remains suspended until the @ref ecy_hsm_Csai_TbRtmdReactivate is called or
 * the RTMD auto reactivation is triggerd. The RTMD auto reactivation can only be triggered in case it was enabled
 * on build time and the set limit of power cycles has been reached.
 * - In case the RTMD is suspended all keys with the flag @ref ecy_hsm_CSAI_KEYPROP_SECURE_BOOT_MUST_PASS are no longer accessible until
 * the RTMD is reactivated.
 *
 * @param[in]  hSession              Handle to an open HSM session.
 * @param[in]  priority              Scheduling priority of the operation on the HSM.
 * @param[out] phJob                 Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS                              Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                    Inconsistent parameters have been entered
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED                    The RTMD manually suspend is not supported by this HSM build
 * - @ref ecy_hsm_CSAI_ERR_TB_RTMD_IS_ALREADY_SUSPENDED     The RTMD is already manually suspended
 * - @ref ecy_hsm_CSAI_ERR_TB_RTMD_NOT_SUSPENDED            The RTMD suspend timer is exceeded and the RTMD can not be
 *                                                          suspended anymore within this power cycle
 * - @ref ecy_hsm_CSAI_ERR_DATASTORE                        A data store error occurred while reading or writting
 * - @ref ecy_hsm_CSAI_ERR_INVALID_STATE                    The RTMD is not initialized
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED                   Security critical functions are currently disabled
 *                                                          (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRtmdSuspend( ecy_hsm_Csai_SessionHandleT hSession,
                                              ecy_hsm_Csai_JobPriorityT priority,
                                              ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 1669]
 * This function reactivate the RTMD.
 * [$Satisfies $SW_ARCH 1027]
 *
 * @note
 * - DFLASH data operations will always performed in background priority.
 * The DFLASH is needed to store the current RTMD suspend status.
 * - Only works if the RTMD is suspended.
 *
 * @param[in] hSession              Handle to an open HSM session.
 * @param[in] priority              Scheduling priority of the operation on the HSM.
 * @param[out] phJob                Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS                   Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM         Inconsistent parameters have been entered
 * - @ref ecy_hsm_CSAI_ERR_TB_RTMD_NOT_SUSPENDED The RTMD is currently not manually suspended
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED         The RTMD reactivation is not supported by this HSM build
 * - @ref ecy_hsm_CSAI_ERR_DATASTORE             A data store error occurred while reading or writting
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED        Security critical functions are currently disabled
 *                                               (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbRtmdReactivate( ecy_hsm_Csai_SessionHandleT hSession,
                                                 ecy_hsm_Csai_JobPriorityT priority,
                                                 ecy_hsm_Csai_JobHandleT *phJob );

/*************************************************************************************************/
/**
 * [$DD 1670]
 * This function reads out the specific RTMD manually suspension data.
 *
 * @note
 * - DFLASH data operations will always performed in background priority.
 * - Not all variables of the struct @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT are always used.
 * Which of the variables are used can be read out via the dataVersion.
 *      - The dataVersion is @ref ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_0, in case only RTMD manually suspend is enabled without the rtmd auto reactivation feature.
 *      - The dataVersion is @ref ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_1, in case RTMD manually suspend and the rtmd auto reactivation feature are enabled.
 *
 * If dataVersion is @ref ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_0 then the following variables are used and the others are always set to zero:
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.rtmdManualSuspensionStatus
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.totalRTMDSuspensions
 *
 * If dataVersion is @ref ecy_hsm_Csai_RTMD_MANUAL_SUSPENSION_DATA_VERSION_1 then the following variables are used:
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.rtmdManualSuspensionStatus
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.totalRTMDSuspensions
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.totalNumberRTMDAutoReactivations
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.lastRTMDSuspensionEntryPowerCycleCounter
 * - @ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT.totalNumberRTMDSuspendedPowerCycles
 *
 *
 * @param[in]  hSession     Handle to an open HSM session.
 * @param[in]  priority     Scheduling priority of the operation on the HSM.
 * @param[out] pData        Pointer to buffer to receive the rtmd suspend data (\ref ecy_hsm_Csai_RTMD_ManualSuspensionDataT)
 * @param[in]  dataLength   Length of buffer to receive the rtmd suspend data.
 * @param[out] phJob        Receives the job handle of the initialized job.
 *
 * @return
 * - @ref ecy_hsm_CSAI_SUCCESS                   Success
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM         Inconsistent parameters have been entered
 * - @ref ecy_hsm_CSAI_ERR_TB_RTMD_NOT_SUSPENDED The RTMD is currently not manually suspended
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED         The RTMD manually suspend data is not supported by this HSM build
 * - @ref ecy_hsm_CSAI_ERR_DATASTORE             A data store error occurred while reading the data
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_TbReadRtmdSuspensionData( ecy_hsm_Csai_SessionHandleT hSession,
                                                         ecy_hsm_Csai_JobPriorityT priority,
                                                         void* pData,
                                                         uint32 dataLength,
                                                         ecy_hsm_Csai_JobHandleT *phJob );
/** @} */ // GROUP_CSAI_REFTABLE
/** @} */// GROUP_CSAI_SECFLASH

/* *INDENT-OFF* */
#ifdef __cplusplus
    } /* extern "C" */
#endif

#endif /* ECY_HSM_CSAI_TRUST_BOOT_H */
