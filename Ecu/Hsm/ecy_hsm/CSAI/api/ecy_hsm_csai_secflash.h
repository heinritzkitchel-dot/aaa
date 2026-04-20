/* Int Hint : New file created in Guam*/
/**
 * @file
 ***********************************************************************************************
 * @brief CSAI Secure HSM flash operations
 * This header file is part of the Cryptographic Service Application Interface and specifies
 * types and functions for secure HSM flash programming
 *
 ***********************************************************************************************
 */

#ifndef ECY_HSM_CSAI_SECFLASH
#define ECY_HSM_CSAI_SECFLASH

/* *** includes *******************************************************************************/

#include "ecy_hsm_csai.h"
#include "ecy_hsm_csai_sign.h"
#include "ecy_hsm_csai_hash.h"

/**
 * @addtogroup GROUP_CSAI_SECFLASH
 * @{
 * Secure HSM flash programming API
 *
 */

/**
 * @addtogroup GROUP_CSAI_SECFLASH_OPTIONS
 * @{
 * Secure flashing options to be used in @ref ecy_hsm_Csai_SecFlash_Init
 */

/**
 * No special options indicated.
 * If the target has bankswap activated, both banks will be updated (Dual bank update).
 * Bankswap is currently only supported on TC3xx.
 */
#define ecy_hsm_CSAI_SECFLASH_OPT_NONE                      (0x00000000UL)

/**
 * Option bit to indicate if the HSM configuration data has to be updated during HSM re-programming
 *
 * This bit must be set to include the HSM configuration data in the HSM re-programming.
 *
 * @note
 * Please note that HSM configuration data can only be programmed together with HSM software
 *
 * @note
 * This option bit will only be accepted, if HSM reprogramming is triggered by selection of the
 * corresponding address range of HSM flash.
 * Otherwise this option will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM
 *
 * @warning
 * This option is currently only enabled for TC3xx-targets. For other targets it is disabled
 * and will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM.
 */
#define ecy_hsm_CSAI_SECFLASH_OPT_HSMCFG                    (0x00000001UL)

/**
 * Option bit to indicate if the HSM update package contains a signed verification header
 * that has to be verified during HSM re-programming.
 * If this bit is set, the HSM update verification mechanism is shifted from verification of separate
 * signatures for config, core and boot to the verification of combined signature present in the signed update
 * verification header. In this context, the config area and bootloader will be flashed seaminglessly and will be
 * protected by one hash located at the end of the bootloader. Core application is protected by its own hash. Both
 * hashes must be contained in the signed header to be provisioned by means of
 * @ref ecy_hsm_Csai_SecFlash_VerifySignedHeader before calling @ref ecy_hsm_Csai_SecFlash_UpdateFromDataContainer. This
 * is an internal option and cannot be passed by the CSAI to the HSM.
 *
 * @note
 * The HSM re-programming using a signed header cannot be used in conjunction with the HSM chunkwise
 * re-programming CSAI API
 *
 * @warning
 */
#define ecy_hsm_CSAI_SECFLASH_OPT_SIGNED_HEADER_UPDATE      (0x00000002UL)

/**
 * Option bit to indicate that only the inactive/shadow bank will be updated
 *
 * If this option bit is set, the update process will only apply an update on the inactive/shadow bank.
 * The inactive/shadow bank should be updated with a newer hexfile version.
 * After the update the active bank still runs on the same version as before.
 *
 * If a bank swap occurs after a successful update, the Software-Over-The-Air use case has been fully executed.
 *
 * @note
 * This option bit will only be accepted, if the target hardware has bankswap activated.
 * Otherwise this option will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM.
 *
 * @warning
 * This option is currently only enabled for TC3xx-targets. For other targets it is disabled
 * and will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM.
 */
#define ecy_hsm_CSAI_SECFLASH_OPT_SOTA                      (0x00000004UL)

/**
 * The inactive/shadow bank will be synchronized with the currently active bank
 *
 * If this option bit is set, the inactive/shadow bank will be updated with the data from the active bank.
 * After this process both banks should contain the same hex data.
 *
 * @note
 * This option bit will only be accepted, if the target hardware has bankswap activated.
 * Otherwise this option will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM.
 *
 * @warning
 * This option is currently only enabled for TC3xx-targets. For other targets it is disabled
 * and will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM.
 */
#define ecy_hsm_CSAI_SECFLASH_OPT_SYNC                      (0x00000008UL)

/**
 * Option bit for INSECURE flashing
 *
 * If this bit is set, HSM wil NOT perform Secure Flashing Procedure!
 * (In particular a support for secure/authentic boot is NOT possible)
 *
 * User permissions for programming will still be checked.
 *
 * @note
 * This option bit will only be accepted, if also activated in HSM SW build configuration.
 * Otherwise this option will cause a @ref ecy_hsm_CSAI_ERR_INVALID_PARAM
 */
#define ecy_hsm_CSAI_SECFLASH_OPT_INSECURE                  (0x80000000UL)

/** Bit mask of secure flash options */
typedef uint32 ecy_hsm_Csai_SecFlash_FlashOptBmT;

/** @} */ // GROUP_CSAI_SECFLASH_OPTIONS

/**
 * @addtogroup GROUP_CSAI_SECFLASH_SEQUENCE
 * @{
 * Functions for secure HSM flash programming
 */

/**
 * Structure describing the public key to be used for verification of the signed header. It must be provided in the big
 *  endian order to the HSM.
 */
typedef struct ecy_hsm_Csai_SignerInfo
{
    uint8   subjectName[16];        /**< It is an ECU family name which is embedded in the subject name field of the
                                         signing certificate. It identifies group of ECUs for which the Signer Info is
                                         applicable. It is used during the programming process to determine if the
                                         Signer Info is compatible with the target. */
    uint8   certificateID[8];       /**< Unique ID for the entire Signer Info. It is used by customer's release system
                                         to select the appropriate signing certificate and key to sign update container.
                                         */
    uint8   keyNBID[2];             /**< Key-Not Before ID. This parameter is intended to prevent roll back to a
                                         previous key. HSM bootloader and HSM core application shall reject the update
                                         if this value is less than a reference stored in the configuration area.
                                         It has to be passed in big endian. */
    uint8   subjectPublicKey[256];  /**< RSA-2048 bit key that shall be that shall be used for verification of the
                                         signature of the signed header. */
    uint8   rootSignature[256];     /**< RSA-PKCS 1.5 2048 bit signature of the Signer info generated by customer's root
                                         public key. */
} ecy_hsm_Csai_SignerInfoT;

/**
 * Describes a region of consecutive memory. It must be provided in the big endian order to the HSM.
 */
typedef struct ecy_hsm_Csai_RegionInfo
{
    uint8   start[4];                   /**< Starting address. It has to be passed in big endian. */
    uint8   size[4];                    /**< Size in bytes. It has to be passed in big endian.*/
} ecy_hsm_Csai_RegionInfoT;

/**
 * Describes regions where the configuration area, bootloader and core software images can be found. HSM supports only
 *  the method 1 of GM Update, i.e. the bootloader image is position independent, able to be executed from either
 *  logical partition 1 (LP1) or logical partition 2 (LP2) within the HSM. This is reflected by following sequence:
 *   - erase LP2 (this is where the 2nd part of the core application resides)
 *   - copy and relocate the bootloader from LP1 to LP2
 *   - erase LP1 (original location of the bootloader)
 *   - write new bootloader into LP1 and validate
 *   - erase LP2
 *   - write core application into the lower part of LP1 and into LP2
 *
 *  The start addresses in this structure shall refer to the location of the update in the host flash. For example, the
 *  bootloader start address shall refer to the host code flash area where the bootloader "data type" within the GM
 *  update container is written.
 *
 *  The regions shall be configured for consecutive storage in the host flash memory with no gaps between them.
 *
 *  The HSM bootloader and application shall verify that the address space is within the code flash of the host.
 *
 *  It must be provided in the big endian order to the HSM.
 */
typedef struct ecy_hsm_Csai_SWLocationInfo
{
    uint8 numOfRegions[2];                    /**< Number of regions */
    ecy_hsm_Csai_RegionInfoT swRegion[2];     /**< swRegion[0]: defines the image containing config area and bootloader,
                                                   both artifacts are integrity-protected via one hash
                                                   swRegion[1]: defines the image of the core application,
                                                   integrity-protected by means of a hash */
} ecy_hsm_Csai_SWLocationInfoT;

/**
 * Structure containing data to be passed to HSM before the update. It contains security relevant parameters such as
 * signed hashes of the core application, configuration area and bootloader as well as a hash of the entire update
 * container. The authenticity of the signed header will be verified before the update. After flashing the
 * configuration area, the bootloader and core application the hashes will be recalculated compared with these from
 * this signed header.
 *
 * It must be provided in the big endian order to the HSM.
 */
typedef struct ecy_hsm_Csai_SignedHeaderDataStd
{
    uint8  moduleID[2];                             /**< The Module ID shall match the Module ID in the HSM Application
                                                         SW Info of the HSM update. It has to be passed in big endian.*/
    uint8  hashBoot[32];                            /**< This message digest is a SHA256 security parameter that is
                                                         primarily used to verify the integrity of the configuration
                                                         area and the bootloader software image after it is decrypted
                                                         (if required) and programmed into the flash memory. The content
                                                         of this field is identical to the Message Digest of Plaintext
                                                         HSM Bootloader parameter defined in the HSM Bootloader SW Info
                                                         in the update container. */
    uint8  hashCore[32];                            /**< This message digest is a SHA256 security parameter that is
                                                         primarily used to verify the integrity of the core application
                                                         software image after it is decrypted (if required) and
                                                         programmed into the flash memory. The content of this field is
                                                         identical to the Message Digest of Plaintext HSM Core parameter
                                                         defined in the HSM Core SW Info in the update container. */
    uint8  hostHSMCompatID[2];                      /**< The host bootloader uses this parameter as a pre-check to
                                                         verify that the HSM bootloader software is compatible with the
                                                         host bootloader software. Not evaluated by HSM. */
    uint8  bootCoreCompatID[2];                     /**< The HSM bootloader uses this parameter as a pre-check to verify
                                                         that the HSM application software is compatible with the HSM
                                                         bootloader software prior to installing the core application.
                                                         This value is derived from major and minor version from
                                                         @ref HsmUpdate_VersionData.
                                                         Byte 0: HSM generation number
                                                         Byte 1: HSM major version */
    uint8  ecuName[8];                              /**< This field contains a hex array of ASCII representation of the
                                                         ECU Name. */
    uint8  ecuID[16];                               /**< The HSM currently does not know the ECU ID and shall not
                                                         evaluate this value.*/
    uint8  hsmNBID[2];                              /**< HSM software-Not Before Identifier. This parameter is intended
                                                         to prevent roll back to a previous software version. The HSM
                                                         bootloader and application shall compare the HSM-NBID in this
                                                         field to the currently stored HSM-NBID. The bootloader and
                                                         application shall reject the update if the HSM-NBID in this
                                                         field is less than the current value of the HSM-NBID programmed
                                                         in flash (this ensures a failed update can be tried again).
                                                         This value is derived from major and minor version from
                                                         @ref HsmUpdate_VersionData.
                                                         Byte 0: HSM minor version
                                                         Byte 1: HSM patch version */
    ecy_hsm_Csai_SWLocationInfoT  swLocationInfo;   /**< Location of the configuration area, bootloader and core
                                                         application to be flashed */
    uint8   hashUpdateContainer[32];                /**< This message digest is a SHA256 security parameter that is
                                                         primarily used to validate the integrity of the entire HSM
                                                         update container prior to decrypting and programming it into
                                                         the HSM */
    ecy_hsm_Csai_SignerInfoT signerInfo;            /**< Structure describing the public key to be used for verification
                                                         of the signed header. */
    uint8  headerSignature[256];                    /**< RSA-PKCS 1.5 2048 bit signature over all preceding signed
                                                         header properties*/
} ecy_hsm_Csai_SignedHeaderDataStdT;

/**
 * Defines supported signed header types
 */
typedef enum ecy_hsm_Csai_SignedHeaderType
{
    ecy_hsm_CSAI_SIGNED_HEADER_STANDARD      = 1u,                /**< Standard signed header, must be of type
                                                                       @ref ecy_hsm_Csai_SignedHeaderDataStdT */
    ecy_hsm_CSAI_SIGNED_HEADER_TYPE_RESERVED = 0x7fffffffu        /**< Value defined to use memory size of uint32 for
                                                                       enums */
} ecy_hsm_Csai_SignedHeaderTypeT;

/**
 * Defines a generic signed header that can be used for any signed header type
 */
typedef struct ecy_hsm_Csai_SignedHeaderRef
{
    ecy_hsm_Csai_SignedHeaderTypeT  type;               /**< Specifies the type of signatures that are used by the
                                                             signed header below */
    const void                      *pSignedHeader;     /**< Signed header */
} ecy_hsm_Csai_SignedHeaderRefT;

/**
 * Defines supported paramter types to be passed to @ref ecy_hsm_Csai_SecFlash_UpdateFromDataContainer
 */
typedef enum ecy_hsm_Csai_UpdateContainerParamType
{
    ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_PARAM_NONE   = 0u,           /**< No parameters get passed, the parameters must
                                                                         be set to null pointer */
    ecy_hsm_CSAI_SIGNED_HEADER_PARAM_RESERVED       = 0x7fffffffu   /**< Value defined to use memory size of uint32 for
                                                                         enums */
} ecy_hsm_Csai_UpdateContainerParamTypeT;

typedef struct ecy_hsm_Csai_UpdateContainerParam
{
    ecy_hsm_Csai_UpdateContainerParamTypeT  type;           /**< type of the parameters to be passed */
    void                                    *pCustParam;    /**< Custom paramaters; currently, it is always a null
                                                                 pointer */
} ecy_hsm_Csai_UpdateContainerParamT;

/**
 * Defines the states for the flag used for synchronization between the host bootloader and CycurHSM during update.
 * The underlaying mechanism is required to prevent parallel access of the flash on single-bank targets.
 */
typedef enum ecy_hsm_Csai_SyncFlashAccessUpdate
{
    ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_IDLE     = 0x00u,        /**< Host bootloader executes from PFLASH, CycurHSM
                                                                     idles in bootloader RAM-OS and must not perform
                                                                     any write operations to PFLASH */
    ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_START    = 0x01u,        /**< Host bootloader executes from RAM, CycurHSM shall
                                                                     continue with the update procedure and start to
                                                                     execute the update state machine */
    ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_FINISHED = 0x02u,        /**< CycurHSM finished installation of the new firmare
                                                                     from the update container in host's memory. The
                                                                     host now can exit the rammode and access PFLASH
                                                                     again */
    ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_RESERVED = 0x7fffffffu   /**< Defined to use memory size of uint32 for enums */
} ecy_hsm_Csai_SyncFlashAccessUpdateT;

/* *INDENT-OFF* */
#ifdef __cplusplus
    extern "C" {
#endif
/* *INDENT-ON* */

/**
 * [$DD 954]
 * @brief Initialize secure HSM flash programming operation
 * [$Satisfies $ARCH 175] [$Satisfies $ARCH 796]
 * [$Satisfies $SW_ARCH 948] [$Satisfies $SW_ARCH 949] [$Satisfies $SW_ARCH 950] [$Satisfies $SW_ARCH 951]
 * [$Satisfies $SW_ARCH 952] [$Satisfies $SW_ARCH 945]
 *
 * This function initializes the secure HSM flash programming operation
 * * check granted user permissions for erase/write access to specified memory region(s)
 * * if access granted:
 *   * unlock read/write protections for specified memory region
 *   * change HSM to RAM-OS operation, since HSM has to run in RAM during flash programming
 *   * wait synchronously for a specified maximum time until the HSM is switched to RAM mode.
 *
 * If the target has bank swap (only supported on TC3xx) active, an update of both p-flash banks will be initiated if
 * the interface is called with @ref ecy_hsm_CSAI_SECFLASH_OPT_NONE.
 *
 * If the target has bank swap (only supported on TC3xx) active, it is also possible to call this interface with
 * @ref ecy_hsm_CSAI_SECFLASH_OPT_SOTA to perform an update only on the inactive bank or
 * @ref ecy_hsm_CSAI_SECFLASH_OPT_SYNC to synchronize the inactive bank with the active bank.
 *
 * @param[in]   hSession            Handle to the session in which the job will be placed.
 *                                  Since in CycurHSM bootloader only sessions 0 and 1 are
 *                                  available, this interface must not be called with any
 *                                  another session, even if being in core application mode.
 * @param[in]   priority            Requested scheduling priority for this job on the HSM.
 * @note
 * Operation will always be executed on low priority.
 * Parameter will be overridden by implementation.
 * @param[in]   sigScheme           Specification of the @ref ecy_hsm_Csai_SignatureSchemeT to use.
 *                                  (HSM re-programming: ignored, shall be @ref ecy_hsm_CSAI_SIG_NONE)
 * @param[in]   pMemRangeStart      Physical start address of SW memory range to be programmed
 * @param[in]   numBytesMemRange    Length of memory range to be programmed (in bytes).
 * @param[in]   bmFlashOptions      Bit mask of secure flashing option bits. @ref GROUP_CSAI_SECFLASH_OPTIONS
 * @param[in]   numMsTimeout        Timeout[ms] when waiting for HSM to run in RAM-mode.
 *                                  if this is 0, no timeout check is done (i.e. endless waiting)
 * @param[out]  phJob               Receives the job handle of the initialized job.
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. HSM is ready for programming sequence.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following error may be returned by a subsequent call to @ref ecy_HSM_GetCounterValue or
 * ecy_HSM_GetElapsedCounterValue
 * - @ref ecy_hsm_CSAI_ERR_NULL_CALLOUT                 At least one of the callouts
 *                                                      @ref ecy_hsm_pCalloutGetCounterValue or
 *                                                      @ref ecy_hsm_pCalloutGetElapsedCounterValue is not set
 *
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED          There was another job already in progress in the session
 * - @ref ecy_hsm_CSAI_ERR_POINTER_ALIGNMENT            An address or pointer parameter was not four-byte aligned
 * - @ref ecy_hsm_CSAI_ERR_AES_ACCELERATOR1             The AES Accelerator reports an error.
 * - @ref ecy_hsm_CSAI_ERR_PRIVILEGE_MISSING            session/user privilege(s) missing for privileged operation
 *                                                      previous security access did not provide required privileges
 * - @ref ecy_hsm_CSAI_ERR_MEM_PROTECTION               Memory protection could not be unlocked
 * - @ref ecy_hsm_CSAI_ERR_SECFUNC_LOCKED               Security critical functions are currently disabled
 *                                                      (see @ref ecy_hsm_Csai_Protection_DisableSecCritFunctions)
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_Init(ecy_hsm_Csai_SessionHandleT hSession,
                                             ecy_hsm_Csai_JobPriorityT priority,
                                             ecy_hsm_Csai_SignatureSchemeT sigScheme,
                                             uint8 const *pMemRangeStart,
                                             uint32 numBytesMemRange,
                                             ecy_hsm_Csai_SecFlash_FlashOptBmT bmFlashOptions,
                                             uint32 numMsTimeout,
                                             ecy_hsm_Csai_JobHandleT* phJob);

/**
 * [$DD 955]
 * [$Satisfies $ARCH 176]
 * @brief Update a running HSM flash programming with another chunk of data.
 *
 * HSM (internally) updates hash and / or CMAC with the new chunk of data
 *
 * @note
 * This function is called asynchronously. It may return @ref ecy_hsm_CSAI_SUCCESS or
 * @ref ecy_hsm_CSAI_FC_BUSY, an expected flow control value.
 * In the latter case, the HSM is still busy in processing
 * the previous chunk and cannot queue more data at the moment.
 * Try again later.
 *
 * @param[in]   hJob            Handle to the initialized job
 * @param[in]   data            Pointer to next chunk of raw data to be programmed.
 * @param[in]   numBytesData    Length (in bytes) of raw data to be programmed.
 *
 * @note
 * This function may to be called once with total length, or multiple times with
 * data chunks.
 *
 * Finalization and result query:
 * The caller finalizes and polls for the result of the digital signature scheme using
 * @ref ecy_hsm_Csai_SecFlash_Finalize.
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED                The given digital signature scheme is not supported by this HSM
 *                                                      build or @ref ecy_hsm_Csai_SecFlash_Init was called with the
 *                                                      invalid @p bmFlashOptions
 * - @ref ecy_hsm_CSAI_ERR_JOB_NOT_STARTED              The Job is in the wrong state to perform this operation
 * - @ref ecy_hsm_CSAI_ERR_CYCURLIB                     CycurLib returned an error.
 * - @ref ecy_hsm_CSAI_ERR_ADDRESS_VIOLATION            There has been an attempt to access HSM ram address via the CSAI
 *                                                      interface
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_Update(ecy_hsm_Csai_JobHandleT hJob,
                                               const uint8 data[],
                                               uint32 numBytesData);

/**
 * [$DD 956]
 * @brief Finalize secure HSM flash programming
 * [$Satisfies $ARCH 177] [$Satisfies $SW_ARCH 945]
 *
 * This function finishes a secure HSM flash programming operation.
 *
 * For HSM re-programming the parameters for signature are ignored, since HSM performs internal signature checks
 * using HSM internal keys.
 *
 * * CMAC table for secure-/authentic boot and RTMD function is updated.
 *
 * If the target has bank swap (only supported on TC3xx) active and @ref ecy_hsm_Csai_SecFlash_Init has been called with
 * with @ref ecy_hsm_CSAI_SECFLASH_OPT_NONE, a synchronization of the inactive bank with the active bank will be
 * performed.
 *
 * @param[in]   hJob                Handle to the initialized job
 * @param[in]   pSigData            Pointer to expected signature buffer
 *                                  (HSM re-programming: ignored, shall be NULL_PTR)
 * @param[in]   numBytesSig         Number of bytes to expected signature
 *                                  (HSM re-programming: ignored, shall be 0)
 * @param[in]   hKey                Key handle for the job, OR a keyId
 *                                  (HSM re-programming: ignored, shall be 0)
 * @param[out]  pResultFlag         Pointer to a buffer to receive the result of the verify operation.
 *                                  0: Verification OK, !=0: Verification Failure
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                              Either finish the previous job or cancel the running job
 *                                              using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED          There was another job already in progress in the session
 * - @ref ecy_hsm_CSAI_ERR_POINTER_ALIGNMENT            An address or pointer parameter was not four-byte aligned
 * - @ref ecy_hsm_CSAI_ERR_AES_ACCELERATOR1             The AES Accelerator reports an error.
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_Finalize(ecy_hsm_Csai_JobHandleT hJob,
                                                 uint8 const *pSigData,
                                                 uint32 numBytesSig,
                                                 ecy_hsm_Csai_KeyHandleT hKey,
                                                 uint32 *pResultFlag);

/**
 * @brief Cancel secure HSM flash programming job
 *
 * This function cancels a secure HSM flash programming operation.
 *
 * @warning
 * Cancellation of a HSM re-programming session will leave the HSM module in a state where it is not fully operable.
 * The only functions which are available after a cancelled programming job are the necessary
 * functions to do a HSM re-programming again.
 *
 * @param[in]   hJob                Handle to the initialized job
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                              Either finish the previous job or cancel the running job
 *                                              using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                A parameter was invalid
 * - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED               The session was found to be closed
 * - @ref ecy_hsm_CSAI_ERR_JOB_ALREADY_STARTED          There was another job already in progress in the session
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_Cancel(ecy_hsm_Csai_JobHandleT hJob);

/**
 * @brief Verifies the signed header before applying an update
 *
 * In general, the signed is a structure containing the hashes of bootloader, core application and if required also of
 * the configuration area. The signed header gets provisioned to CycurHSM before applying an update. The entire content
 * of the signed header is protected with a signature so after verifying its authenticity, the flashed artifact such
 * as the bootloader gets verified by comparing its intermediately calculated hash with its reference from the signed
 * header.
 *
 * This interface can be used before a non-streaming update scheme, i.e. it must be called before calling
 * @ref ecy_hsm_Csai_SecFlash_UpdateFromDataContainer
 *
 * Further, depending on the definition and the content of the signed header following use cases can be achieved as
 * well:
 * - downgrade protection before modifying the already installed firmware
 * - checking if the firmware to be installed is the same as the already installed one; if this is the case, the
 *   update will not be started
 * - verification of the authenticity and integrity of the full update container, before starting the update operation
 *   (non-streaming update scheme only)
 *
 *
 * @param[in]   hSession            Handle to the session in which the job will be placed.
 *                                  Since in CycurHSM bootloader only sessions 0 and 1 are
 *                                  available, this interface must not be called with any
 *                                  another session, even if being in core application mode.
 * @param[in]   priority            Requested scheduling priority for this job on the HSM.
 *                                  @note Operation is only allowed to run with priority
 *                                  @ref ecy_hsm_CSAI_PRIO_BACKGROUND or @ref ecy_hsm_CSAI_PRIO_LOW
 * @param[in]   pSignedHeaderRef    Signed header to be verified and to be used for the upcoming update
 *                                  cycle: In case, the passed signed header type is:
 *                                  - @ref ecy_hsm_CSAI_SIGNED_HEADER_STANDARD the expected signed header must be of
 *                                    type ecy_hsm_Csai_SignedHeaderDataStd
 * @param[out]  phJob               Receives the job handle of the initialized job.
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS                        The call succeeded. HSM will start verifying the signed header.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE             The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY                        Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 *   - @ref ecy_hsm_CSAI_ERR_PRIORITY_NOT_ALLOWED       Function was called with prohibited priority.
 *
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_SUCCESS                                      Verification of Signer Info Certificate was successful.
 * - @ref ecy_hsm_CSAI_ERR_DATASTORE                                The required core or HSM info containers could not be
 *                                                                  read from the PFLASH.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_MODULE_ID                         The stored module ID in the HSM core info container (PFLASH)
 *                                                                  does not match with the module ID in the incoming signed
 *                                                                  header.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_ECU_NAME                          The ECU name in the HSM info container (PFLASH)
 *                                                                  does not match with the ECU ID in the incoming signed
 *                                                                  header.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_SUBJECT_NAME                      The Subject Name in the Signed Header does not match the
 *                                                                  expected Subject Name stored in the HSM Info block.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_KEY_NBID                          The Signer Info certificate has an older security version
 *                                                                  than the previously used one known to the HSM.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_SIGNERINFO_ROOT_SIG_VERIFICATION  The Signer Info certificate has an invalid signature
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_DOWNGRADE_ATTEMPT                 The signed header refers to an update that has a lower
 *                                                                  version than the installed firmware
 * - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED                            An unsupported header type was passed
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                            Invalid session, or null pointer was passed
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_VerifySignedHeader(ecy_hsm_Csai_SessionHandleT hSession,
                                                           ecy_hsm_Csai_JobPriorityT priority,
                                                           ecy_hsm_Csai_SignedHeaderRefT *pSignedHeaderRef,
                                                           ecy_hsm_Csai_JobHandleT* phJob);

/**
 * @brief Allows the Host to provide a MAC over the signed header to be used for subsequent signed header verifications.
 *
 * @note Only available in bootloader mode.
 *
 * @param[in]  hSession            Handle to the session in which the job will be placed
 * @param[in]  pHeaderMac           MAC over the Signed Header that was previously received from the HSM
 * @param[in]  headerMacLength     Length of the MAC in bytes
 * @param[out] phJob               Receives the job handle of the initialized job
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS                        The call succeeded
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM              Invalid session, or null pointer or invalid MAC length was passed
 *   - @ref ecy_hsm_CSAI_ERR_NOT_IMPLEMENTED            Function was called in core mode or feature is not enabled
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_SetSignedHeaderMac(ecy_hsm_Csai_SessionHandleT hSession,
                                                           const uint8                 pHeaderMac[],
                                                           uint32                      headerMacLength,
                                                           ecy_hsm_Csai_JobHandleT*    phJob);

/**
 * @brief Performs full secure HSM flash programming operation for configuration area, bootloader and core application
 * by downloading and installing the update container from host memory.
 *
 * The location of the update container is derived from the previously passed signed header via
 * @ref ecy_hsm_Csai_SecFlash_VerifySignedHeader. In case, a signed header was passed to CycurHSM and it could be
 * verified successfully beforehand, this function performs the secure HSM flash programming operation by:
 *
 * - switching into bootloader RAM-OS operation
 * - performing signed header dependent checks such as certification of a hash of the entire update container file
 * - check granted user permissions for erase/write access to specified memory region(s)
 *   if access granted, unlock read/write protections for specified memory region
 * - parsing the update containter that resides in host memory
 * - downloading, decrypting (if required) and flashing the data in chunkwise manner
 * - after flashing of an entire artifact (config area, boot or core), a hash gets calculated that will be compared with
 *  its reference from the signed header.
 *
 * @param[in]   hJob                        Job handle that was returned by
 *                                          @ref ecy_hsm_Csai_SecFlash_VerifySignedHeader.
 * @param[in]   priority                    Requested scheduling priority for this job on the HSM.
 *                                          @note Operation is only allowed to run with priority
 *                                          @ref ecy_hsm_CSAI_PRIO_BACKGROUND or @ref ecy_hsm_CSAI_PRIO_LOW
 * @param[in,out]   pFlashUsageSyncHost     The user can choose between two synchronization mechanisms in the update
 *                                          process. If @p pFlashUsageSyncHost is a null pointer the update process
 *                                          starts immediately with calling
 *                                          @ref ecy_hsm_Csai_SecFlash_UpdateFromDataContainer. Subsequent calls to
 *                                          @ref ecy_hsm_Csai_PollHandle will indicate the status of the update.
 *
 *                                          Otherwise, a pointer to a synchronization flag can be passed in shared RAM,
 *                                          which is used by the host bootloader and HSM to ensure that the host
 *                                          bootloader does not execute from the flash bank while the HSM is updating
 *                                          the flash bank. The synchronization mechanism is required because of single
 *                                          bank targets and works as follows:
 *                                          1.  Initially the value @ref ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_IDLE must be
 *                                              set by the host bootloader. In this case, CycurHSM idles in bootloader
 *                                              and does not perform any write operations to PFLASH.
 *                                          2.  As soon as the host allows CycurHSM to write its PFLASH by changing the
 *                                              value to @ref ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_START, CycurHSM will
 *                                              continue and update the firmware in PFLASH.
 *                                          3.  After finishing the entire update operation, CycurHSM will notify the
 *                                              host bootloader by setting the value to
 *                                              @ref ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_FINISH.
 * @param[in]   pCustomParam                Use-case specific parameters whose type is specified by
 *                                          @ref ecy_hsm_Csai_UpdateContainerParamTypeT. If type is:
 *                                          - @ref ecy_hsm_CSAI_UPDATE_FROM_CONTAINER_PARAM_NONE, @p pCustParam must
 *                                            be a null pointer
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS                        The call succeeded. HSM is ready for programming sequence.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE             The given session handle is invalid.
 *   - @ref ecy_hsm_CSAI_FC_BUSY                        Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 *   - @ref ecy_hsm_CSAI_ERR_PRIORITY_NOT_ALLOWED       Function was called with prohibited priority.
 *
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 * - @ref ecy_hsm_CSAI_SUCCESS                              Update was successful.
 * - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM                    Invalid job, or null pointer was passed.
 * - @ref ecy_hsm_CSAI_ERR_JOB_NOT_STARTED                  @ref ecy_hsm_Csai_SecFlash_VerifySignedHeader was not called
 *                                                          beforehand or it failed.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_CORE_VER                  Application hash is invalid.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_BOOT_VER                  Bootloader hash is invalid.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_MD_FULL                   Hash of full update container is invalid.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_CORE_BOOT_COMPAT          HSM bootloader is not compatible to HSM application.
 * - @ref ecy_hsm_CSAI_ERR_UPDATE_UNSPECIFIED_ERROR         Another error occurred.
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_UpdateFromDataContainer(ecy_hsm_Csai_JobHandleT hJob,
                                                                ecy_hsm_Csai_JobPriorityT priority,
                                                                ecy_hsm_Csai_SyncFlashAccessUpdateT *pFlashUsageSyncHost,
                                                                ecy_hsm_Csai_UpdateContainerParamT *pCustomParam);

/**
 * [$DD 1469]
 * @brief Provide the data of the active p-flash bank to the hsm update statemachine to synchronize the inactive bank.
 * [$Satisfies $SW_ARCH 951] [$Satisfies $SW_ARCH 952]
 *
 * @details This function is used when SecFlash is needed in a bank swap usecase. All available p-flash banks
 * are split into two groups: Bank(group) A and B. Each bank contains a HSM image and the user can determine from which
 * bank it should be executed using UCB Registers. This interface will always update the currently inactive bank with
 * the data of the active bank no matter which bank is active. The HSM recognizes the active/inactive bank by evaluating
 * the @c SCU.STMEM1 register.
 *
 * The user needs to call @ref ecy_hsm_Csai_SecFlash_Init with @p bmFlashOptions=ecy_hsm_CSAI_SECFLASH_OPT_SYNC in
 * advance to enable the synchronization step.
 * He also finalizes the process with @ref ecy_hsm_Csai_SecFlash_Finalize to verify the content of the inactive bank.
 *
 * @note
 * This function shall be called once. A streaming like in @ref ecy_hsm_Csai_SecFlash_Update is not possible.
 *
 * @param[in]   hJob                                    Handle to the initialized job
 *
 * @return
 *   - @ref ecy_hsm_CSAI_SUCCESS.                       The call succeeded. The operation is pending on the HSM.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_HANDLE.            The given job handle is invalid. @ref ecy_hsm_Csai_SecFlash_Init
 *                                                      was not called before
 *   - @ref ecy_hsm_CSAI_FC_BUSY.                       Another job is still pending completion in this session.
 *                                                      Either finish the previous job or cancel the running job
 *                                                      using @ref ecy_hsm_Csai_CancelJob.
 * @note
 * The following errors may be returned by a subsequent call to @ref ecy_hsm_Csai_PollHandle
 *   - @ref ecy_hsm_CSAI_SUCCESS                        The synchronization was successful.
 *   - @ref ecy_hsm_CSAI_ERR_INVALID_PARAM              A parameter was invalid
 *   - @ref ecy_hsm_CSAI_ERR_SESSION_CLOSED             The session was found to be closed
 *   - @ref ecy_hsm_CSAI_ERR_NOT_SUPPORTED              The given digital signature scheme is not supported by this HSM
 *                                                      build or @ref ecy_hsm_Csai_SecFlash_Init was called with the
 *                                                      invalid @p bmFlashOptions
 *   - @ref ecy_hsm_CSAI_ERR_JOB_NOT_STARTED            The Job is in the wrong state to perform this operation
 *   - @ref ecy_hsm_CSAI_ERR_CYCURLIB                   CycurLib returned an error.
 *   - @ref ecy_hsm_CSAI_ERR_ADDRESS_VIOLATION          There has been an attempt to access HSM ram address via the CSAI
 *                                                      interface
 */
ecy_hsm_CSAI_DECLSPEC ecy_hsm_Csai_ErrorT
ecy_hsm_CSAI_CALL ecy_hsm_Csai_SecFlash_SyncInactiveBank(ecy_hsm_Csai_JobHandleT hJob);

/* *INDENT-OFF* */
#ifdef __cplusplus
    } /* extern "C" */
#endif
/* *INDENT-ON* */

/** @} */ // GROUP_SECFLASH_SEQUENCE
/** @} */ // GROUP_SECFLASH
#endif /* ECY_HSM_CSAI_SECFLASH */
