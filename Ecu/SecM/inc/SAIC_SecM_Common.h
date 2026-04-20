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
#ifndef SAIC_SECM_COMMON_H
#define SAIC_SECM_COMMON_H

/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "Std_Types.h"
#include "NvM_Cfg.h"
#include "SAIC_SecM_SWDL.h"
#include "ImageM_FlashArea.h"
#include "SAIC_SecM_HsmApis.h"
#include "ImageM_ImageDualBank.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define APP_CAL_START_ADDR                  (0x800A0000ul)
#define APP_CAL_CRC32_LENGTH                (0x360000ul)

#define Get_ActiveBank   ((ImageM_ImageUpdate_GetActiveBank()==0u) ? BANKA: \
                          (ImageM_ImageUpdate_GetActiveBank()==1u) ? BANKA: \
                          (ImageM_ImageUpdate_GetActiveBank()==2u) ? BANKB: UNKNOW)

#define Get_InactiveBank   ((Get_ActiveBank == BANKA) ? BANKB : \
                            (Get_ActiveBank == BANKB) ? BANKA : \
                            (Get_ActiveBank == DEFAULT_BANK) ? BANKA : UNKNOW)

/* Macros to harmonize type casts for inverting bits */
#define FblInvertBits(x,type)    ((type)~((type)(x)))
#define FblInvert8Bit(x)         ((uint8) ((x) ^ ((uint8)0xFFu)))
#define FblInvert16Bit(x)        ((uin16)((x) ^ ((uin16)0xFFFFu)))
#define FblInvert32Bit(x)        ((uint32)((x) ^ ((uint32)0xFFFFFFFFul)))    

#define HSM_ENABLE      (1u)
#define HSM_DISABLE     (0u)

#define HSM_BANKA_PBL_MODULE_ID     (0x00000001U)
#define HSM_BANKA_APPCAL_MODULE_ID  (0x00000002U)
#define HSM_BANKA_SBAT_MODULE_ID    (0x00000003U)    
#define HSM_BANKA_SIGN_MODULE_ID    (0x00000004U)

#define HSM_BANKB_PBL_MODULE_ID     (0x00000005U)
#define HSM_BANKB_APPCAL_MODULE_ID  (0x00000006U)
#define HSM_BANKB_SBAT_MODULE_ID    (0x00000007U)    
#define HSM_BANKB_SIGN_MODULE_ID    (0x00000008U)

#define HSM_BANKA_PBL_START_ADDR    (IMAGEM_FBL_REGION_START_ADDRESS)
#define HSM_BANKA_PBL_LENGTH        (IMAGEM_FBL_REGION_SIZE)

#define HSM_BANKA_APPCAL_START_ADDR (IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_START_ADDRESS)
#define HSM_BANKA_APPCAL_LENGTH     (IMAGEM_APPLICATION_CALIBRATION_BANKA_REGION_SIZE)

/*SBAT Will be loaded from Dflash to fixed RAM address*/
#define HSM_BANKA_SBAT_START_ADDR   (NULL_PTR)
#define HSM_BANKA_SBAT_LENGTH       (SBA_TICKET_LEN)

#define HSM_BANKA_SIGN_START_ADDR   (NULL_PTR)
#define HSM_BANKA_SIGN_LENGTH       (IMAGEM_SIGN_REGION_SIZE)

#define HSM_BANKB_PBL_START_ADDR    (IMAGEM_FBL_BANKB_REGION_START_ADDRESS)
#define HSM_BANKB_PBL_LENGTH        (IMAGEM_FBL_BANKB_REGION_SIZE)

#define HSM_BANKB_APPCAL_START_ADDR (IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_START_ADDRESS)
#define HSM_BANKB_APPCAL_LENGTH     (IMAGEM_APPLICATION_CALIBRATION_BANKB_REGION_SIZE)

/*SBAT Will be loaded from Dflash to fixed RAM address*/
#define HSM_BANKB_SBAT_START_ADDR   (NULL_PTR)
#define HSM_BANKB_SBAT_LENGTH       (SBA_TICKET_LEN)

#define HSM_BANKB_SIGN_START_ADDR   (NULL_PTR)
#define HSM_BANKB_SIGN_LENGTH       (IMAGEM_SIGN_REGION_SIZE)

#define HSM_STATIC_REGISTER_NUM     (6u)

#define Fbl_Set_HsmStatus(state)    (FblHsmStatus = state)
#define Fbl_Get_HsmStatus()         (FblHsmStatus)

#define MESSAGE_DIGEST_ADDR         (0x8007C000UL)
#define MESSAGE_DIGEST_LENGTH       (32u)

#define CALC_SVN_NOT_UPDATE_SVIF    (0x00u)
#define CALC_SVN_UPDATE_SVIF        (0x01u)

#define CALC_SVN_SUCCESS            (0x00u)
#define CALC_SVN_FAILURE            (0x01u)

#define CALC_SVN_APP_MODID          (0x01u)
/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/
typedef struct 
{
    uint32 ModuleID;                                       /** \brief Register Module ID to Hsm, must start from 1 */
    uint32 StartAddr;                                      /** \brief Register the Start-address of correspongind ID*/
    uint32 Length;                                         /** \brief Register the Length of correspongind ID*/                            
}vHsmRegCfg;

typedef struct
{
    uint8               enable;
    tSwapBankTypes      instance;
    vHsmRegCfg          registerInfo;
}vHsm_Static_Cfg_t;

typedef struct 
{
    uint8 SM2_PublicKey[64];
    uint8 ECC_PublicKey[64];
    uint8 AppSpace[10];
}vFbl_InfoArea_t;

typedef enum
{
    HSM_INIT                        = 0x00u,
    HSM_INIT_FAILD                  = 0x01u,
    HSM_TRUSTEDBOOT_INITFAILD       = 0x02u,
    HSM_TRUSTEDBOOT_SETUP_FAILD     = 0x03u,
    HSM_SECUREUPDATE_INIT_FAILD     = 0x04u,
    HSM_UNINIT                      = 0x05u,
}eHsmStatusTypes;

typedef enum 
{
  PSI_PART_PRESENT,
  PSI_PART_REVOKED,
  PSI_PART_INVALID
} tPartPresState;
/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/
static eHsmStatusTypes FblHsmStatus;
/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/
extern uint8 LocalSignHeaderRamBuf[534];
extern uint8 MessageDigest[32];
extern const vFbl_InfoArea_t Bootloader_InfoArea;
/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
/*********************************************************************************************************************
 *  Fbl_SecM_Hsm_DeInit
 ********************************************************************************************************************/
/*! \brief      De-Init HSM 
 *  \param[in]  void 
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_Hsm_DeInit(void);
/*********************************************************************************************************************
 *  Fbl_SecM_SafeReadFlash
 ********************************************************************************************************************/
/*! \brief      Validate Signature inside Application/Calibration/SBA Signed Header
 *  \param[in]  data Start of region to validate Signature on
 *  \param[in]  data_size Length of region to validate Signature on
 *  \param[in]  sign Start of Signature (Validation region ends here)
 *  \param[in]  sign_size Length of Signature
 *  \param[in]  publicKey The public key to be used to validate signature
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern void Fbl_SecM_SafeReadFlash(uint8 *dest, const uint8 * src, uint32 length);
/*********************************************************************************************************************
 *  Fbl_SecM_Hsm_Init
 ********************************************************************************************************************/
/*! \brief      Validate Signature inside Application/Calibration/SBA Signed Header
 *  \param[in]  data Start of region to validate Signature on
 *  \param[in]  data_size Length of region to validate Signature on
 *  \param[in]  sign Start of Signature (Validation region ends here)
 *  \param[in]  sign_size Length of Signature
 *  \param[in]  publicKey The public key to be used to validate signature
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_Hsm_Init(void);
/*********************************************************************************************************************
 *  Fbl_SecM_MemGetInteger
 ********************************************************************************************************************/
/*! \brief      Convert given big-endian byte array to integer value
 *  \param[in]  count Number of relevant bytes
 *  \param[in]  buffer Pointer to input buffer
 *  \return     Integer value
 ********************************************************************************************************************/
extern uint32 Fbl_SecM_MemGetInteger( uint32 count, uint8 * buffer );
/*********************************************************************************************************************
 *  Fbl_SecM_SM2Verify
 ********************************************************************************************************************/
/*! \brief      Validate Signature inside Application/Calibration/SBA Signed Header
 *  \param[in]  data Start of region to validate Signature on
 *  \param[in]  data_size Length of region to validate Signature on
 *  \param[in]  sign Start of Signature (Validation region ends here)
 *  \param[in]  sign_size Length of Signature
 *  \param[in]  publicKey The public key to be used to validate signature
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_SM2Verify(const vHsmRegCfg registerParam,
                                         const uint8 * data, uint32 data_size, 
                                         const uint8 * sign, uint32 sign_size,
                                         const uint8 * publicKey);
/*********************************************************************************************************************
 *  Fbl_SecM_ECCVerify
 ********************************************************************************************************************/
/*! \brief      Validate Signature inside Application/Calibration/SBA Signed Header
 *  \param[in]  data Start of region to validate Signature on
 *  \param[in]  data_size Length of region to validate Signature on
 *  \param[in]  sign Start of Signature (Validation region ends here)
 *  \param[in]  sign_size Length of Signature
 *  \param[in]  publicKey The public key to be used to validate signature
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
extern Std_ReturnType Fbl_SecM_ECCVerify(const vHsmRegCfg registerParam,
                                         const uint8 * data, uint32 data_size, 
                                         const uint8 * sign, uint32 sign_size,
                                         const uint8 * publicKey);

#endif /*SAIC_SECM_COMMON_H*/