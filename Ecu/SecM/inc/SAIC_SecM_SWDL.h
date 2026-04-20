/*********************************************************************************************************************
*
* Description:     Security Module. Used for required signature/hash calculations of downloading phase.
* FileName:        SAIC_Safety_SWDL.h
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
#ifndef SAIC_SECM_SWDL_H
#define SAIC_SECM_SWDL_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Structure Types
*********************************************************************************************************************/
typedef struct _IntegrityStatus_BitType
{
    uint8 App       :1;     /**< \brief [0:0] Application Software Integrity State */
    uint8 Ncf       :1;     /**< \brief [1:1] Network Configuration Data Integrity State */
    uint8 Cal       :1;     /**< \brief [2:2] Calibration Data IntegrityState */
    uint8 reserved  :1;     /**< \brief [3:3] This bit shall be always set to zero after the programming integrity check is finished */
    uint8 DebufInfo :4;     /**< \brief [4:7] Debug information. If the result of the programming integrity check is false, bits 7~4 may be used to describe the detail 
                                  information about the software integrity state if successful bits 7~4 shall all be set to zero */
}IntegrityStatus_BitType;

typedef union
{
    uint8 U;
    IntegrityStatus_BitType B;
}IntegrityStatus_Type;

typedef struct _CompatibilityStatus_BitType
{
    uint8 AppFBL    :1;     /**< \brief [0:0] Compatibility Between Application and Bootloader */
    uint8 NcfApp    :1;     /**< \brief [1:1] Compatibility Between Network and Bootloader */
    uint8 CalApp    :1;     /**< \brief [2:2] Compatibility Between Calibration and Application */
    uint8 reserved  :1;     /**< \brief [3:3] This bit shall be always set to zero after the Compatibility integrity check is finished */
    uint8 DebufInfo :4;     /**< \brief [4:7] Debug information. If the result of the programming Compatibility check is false, bits 7~4 may be used to describe the detail 
                                  information about the software integrity state if successful bits 7~4 shall all be set to zero */
}CompatibilityStatus_BitType;

typedef union
{
    uint8 U;
    CompatibilityStatus_BitType B;
}CompatibilityStatus_Type;


/** Control handling of different protection levels */
typedef enum
{
   FBL_WDT_SYSTEM,   /**< Lock/unlock system/safety level */
   FBL_WDT_CPU       /**< Lock/unlock CPU specific level */
} tFblWdtType;

typedef enum
{
    VALIDFLAG_APP_CAL_VALID   = 0xAAu,
    VALIDFLAG_APP_CAL_REVOKE  = 0x55u,
    VALIDFLAG_APP_CAL_INVALID = 0x00u
}eSwValidFlagStatusTypes;

typedef enum
{
    INTEGRITY_APP_CAL_VALID     = 0xAAu,
    INTEGRITY_APP_CAL_REVOKE    = 0x55u,
    INTEGRITY_APP_CAL_INVALID   = 0x00u
}eSwIntegrityStatusTypes;

typedef enum
{
    COMPATIBILITY_APP_CAL_VALID   = 0xAAu,
    COMPATIBILITY_APP_CAL_REVOKE  = 0x55u,
    COMPATIBILITY_APP_CAL_INVALID = 0x00u
}eSwCompatibilityTypes;

typedef enum
{   
    DEFAULT_BANK = 0x00u,
    BANKA   = 0x01u,
    BANKB   = 0x02u,
    UNKNOW  = 0xFFu
}tSwapBankTypes;

typedef struct
{
    uint8                            Existence;              /** \brief Bank A or B existence flag*/
    eSwIntegrityStatusTypes          IntegrityStatus;        /** \brief Bank A or B integrity status that storn in DF*/
    eSwCompatibilityTypes            CompatibilityStatus;    /** \brief Bank A or B compatibility status that storn in DF*/
    eSwValidFlagStatusTypes          SwValidFlagStatus;      /** \brief Bank A or B SW Valid status that storn in DF*/
}tBanksStatusTypes;

typedef struct 
{
    tSwapBankTypes    Inactive;
    tBanksStatusTypes A;
    tBanksStatusTypes B;
}tSecMBanksStatusTypes;

/*********************************************************************************************************************
* Local emun Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/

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
* Name              :   SAIC_SecM_AppCalIntegrity_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern eSwIntegrityStatusTypes SAIC_SecM_AppCalIntegrity_Verification(tSwapBankTypes bank, uint32 dataIn1);
/*********************************************************************************************************************
* Name              :   SAIC_SecM_AppCalCompatibility_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern eSwCompatibilityTypes SAIC_SecM_AppCalCompatibility_Verification(tSwapBankTypes bank);
/*********************************************************************************************************************
* Name              :   Fbl_CheckSignHeaderCalIntegrity
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern uint8 Fbl_CheckSignHeaderIntegrity(void);
/*********************************************************************************************************************
* Name              :   Fbl_CheckCalCompatibility
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern uint8 Fbl_CheckCalCompatibility(void);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_WriteSwIntegrityStatus(tSwapBankTypes bank,eSwIntegrityStatusTypes Status);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_WriteSwCompatibilityStatus(tSwapBankTypes bank,eSwCompatibilityTypes Status);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwValidFlag
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_WriteSwValidFlag(tSwapBankTypes bank,eSwValidFlagStatusTypes Status);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_ReadSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_ReadSwIntegrityStatus(tSwapBankTypes bank,eSwIntegrityStatusTypes *Status);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_ReadSwCompatibilityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_ReadSwCompatibilityStatus(tSwapBankTypes bank,eSwCompatibilityTypes *Status);
/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_ReadSwValidFlagStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_ReadSwValidFlagStatus(tSwapBankTypes bank,eSwValidFlagStatusTypes *Status);

/*********************************************************************************************************************
* Name              :   Fbl_SecM_ReadBanksStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_ReadBanksStatus(tSecMBanksStatusTypes *Status);

/*********************************************************************************************************************
* Name              :   Fbl_SecM_SWDL_WriteSwIntegrityStatus
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SWDL_WriteSwValidFlagStatus(tSwapBankTypes bank,eSwValidFlagStatusTypes Status);
/*********************************************************************************************************************
* Name              :   SAIC_SecM_Integrity_CRC_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType SAIC_SecM_Integrity_CRC_Verification(tSwapBankTypes bank, uint32 dataIn1);
/*********************************************************************************************************************
* Name              :   SAIC_SecM_Integrity_HASH_Verification
* Description       :   
* Parameters[in]    :
* Limitations       :
* ReturnType        :
*********************************************************************************************************************/
extern Std_ReturnType SAIC_SecM_Integrity_HASH_Verification(const uint8 * DataPtr, uint32 Size, uint8 * MesDigPrt);
/*********************************************************************************************************************
 *  Fbl_SecM_SignHeader_Verification
 ********************************************************************************************************************/
/*! \brief      Init basic header information for currently downloaded module to parsedModuleInfo structure,
                compare to compatibilty check to referrence module.
 *  \pre         This function is called only after Signer header information was received.
 *  \param[in]  signedHeaderAddr Address where Signed Header Information is in memory
 *  \param[in]  ErrorCode Error_01, Error_02, Error_03, Error_04, Error_05
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SignHeader_Verification(uint8 * signedHeaderAddr, uint8 * ErrorCode);
/*********************************************************************************************************************
 *  Fbl_SecM_PostFlash_Verification
 ********************************************************************************************************************/
/*! \brief      Init basic header information for currently downloaded module to parsedModuleInfo structure,
                compare to compatibilty check to referrence module.
 *  \pre         This function is called only after Signer header information was received.
 *  \param[in]  DataPtr Address where Signed Header Information is in memory
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_PostFlash_Verification(const uint8 * DataPtr, uint32 Size, uint8 * MesDigPrt);
#endif /*SAIC_SECM_SWDL_H*/