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
#include "SAIC_SecM_Common.h"
#include "SAIC_SecM_HsmApis.h"
#include "SAIC_SecM_Startup.h"
#include "ImageM_FlashArea.h"
#include "Ifx_Ssw_Infra.h"
#include "DataM_MetaDataInfos.h"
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
static eHsmStatusTypes FblHsmStatus = HSM_UNINIT;
/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/
         
/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/
const vFbl_InfoArea_t Bootloader_InfoArea=
{
    .SM2_PublicKey = {0x00},/*Do not supported yet*/
    .ECC_PublicKey = {0x90,0x7A,0x89,0x39,0x64,0xEC,0x2E,0x88,0xFD,0xB0,0x60,0x9E,0x4B,0xF0,0x62,0xE5,0x68,0xF2,0xA6,0x5E,0x09,0x15,0x7A,0x03,0x26,0x53,0xBE,0x99,0xE2,0x7C,0xB9,0x93,
	                  0xCD,0xC9,0xA4,0x3B,0x51,0x4F,0x58,0xD9,0x60,0xA7,0xF0,0x65,0x9A,0x5C,0xD3,0x55,0x9A,0xEA,0x61,0xB4,0xA8,0xF2,0xD5,0x9B,0x16,0x0C,0x95,0x53,0x75,0x92,0x5F,0x1B},
    .AppSpace      = {0x00,0x01,0x80,0x08,0x00,0x00,0x00,0x38,0x00,0x00}
};

uint8 LocalSignHeaderRamBuf[534]={0x00};    
uint8 MessageDigest[32]={0x00};  
/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/
/*********************************************************************************************************************
 *  FBL_IMageM_DisableECCReading
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType FBL_IMageM_DisableECCReading(void)
{
    Ifx_SCU_WDTCPU *wdt      = &MODULE_SCU.WDTCPU[0];
    unsigned short  cpuWdtPw = Ifx_Ssw_getCpuWatchdogPassword(wdt);
    Ifx_Ssw_clearCpuEndinit(wdt, cpuWdtPw);
    /*Enable ECC for requesting reading from local PFLASH */
    CPU0_FLASHCON1.B.MASKUECC = 0x01U;
    CPU1_FLASHCON1.B.MASKUECC = 0x01U;
    CPU2_FLASHCON1.B.MASKUECC = 0x01U;
    // CPU3_FLASHCON1.B.MASKUECC = 0x01U;
    Ifx_Ssw_setCpuEndinit(wdt, cpuWdtPw);

    return E_OK;
}
/*********************************************************************************************************************
 *  FBL_IMageM_EnableECCReading
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType FBL_IMageM_EnableECCReading(void)
{
    Ifx_SCU_WDTCPU *wdt      = &MODULE_SCU.WDTCPU[0];
    unsigned short  cpuWdtPw = Ifx_Ssw_getCpuWatchdogPassword(wdt);
    Ifx_Ssw_clearCpuEndinit(wdt, cpuWdtPw);
    /*Enable ECC for requesting reading from local PFLASH */
    CPU0_FLASHCON1.B.MASKUECC = 0x02U;
    CPU1_FLASHCON1.B.MASKUECC = 0x02U;
    CPU2_FLASHCON1.B.MASKUECC = 0x02U;
    // CPU3_FLASHCON1.B.MASKUECC = 0x02U;
    Ifx_Ssw_setCpuEndinit(wdt, cpuWdtPw);

    return E_OK;
}
/*********************************************************************************************************************
 *  Fbl_SecM_SafeReadFlash
 ********************************************************************************************************************/
/*! \brief      
 *  \param[in]  dest destination address
 *  \param[in]  src Length of region to validate Signature on
 *  \param[in]  length Start of Signature (Validation region ends here)
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
void Fbl_SecM_SafeReadFlash(uint8 *dest, const uint8 * src, uint32 length)
{
    (void) FBL_IMageM_DisableECCReading();

    (void) MEM_COPY(dest, src, length);

    (void) FBL_IMageM_EnableECCReading();
}
/*********************************************************************************************************************
 *  Fbl_SecM_Hsm_Init
 ********************************************************************************************************************/
/*! \brief      Init HSM via Hsm driver, and Hsm driver will raise HSM module
 *  \param[in]  void
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_Hsm_Init(void)
{
    Std_ReturnType RetValue = E_NOT_OK;

    if(ecy_hsm_CSAI_SUCCESS == Hsm_Init() )
    {
        if( ecy_hsm_CSAI_SUCCESS == Hsm_TrustedBoot_Init() )
        {
            RetValue = E_OK;
            Fbl_Set_HsmStatus(HSM_INIT);
        }
        else
        {
            Fbl_Set_HsmStatus(HSM_TRUSTEDBOOT_INITFAILD);
        }
    }
    else
    {
        Fbl_Set_HsmStatus(HSM_INIT_FAILD);
    }

    return RetValue;
}
/*********************************************************************************************************************
 *  Fbl_SecM_Hsm_DeInit
 ********************************************************************************************************************/
/*! \brief      De-Init HSM 
 *  \param[in]  void 
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_Hsm_DeInit(void)
{
    Std_ReturnType RetValue = E_NOT_OK;

    if(ecy_hsm_CSAI_SUCCESS == Hsm_Init() )
    {
        if( ecy_hsm_CSAI_SUCCESS == Hsm_TrustedBoot_Init() )
        {
            RetValue = E_OK;
            Fbl_Set_HsmStatus(HSM_INIT);
        }
        else
        {
            Fbl_Set_HsmStatus(HSM_TRUSTEDBOOT_INITFAILD);
        }
    }
    else
    {
        Fbl_Set_HsmStatus(HSM_INIT_FAILD);
    }

    return RetValue;
}
/*********************************************************************************************************************
 *  Fbl_SecM_MemGetInteger
 ********************************************************************************************************************/
/*! \brief      Convert given big-endian byte array to integer value
 *  \param[in]  count Number of relevant bytes
 *  \param[in]  buffer Pointer to input buffer
 *  \return     Integer value
 ********************************************************************************************************************/
uint32 Fbl_SecM_MemGetInteger( uint32 count, uint8 * buffer )
{
   uint32 output;
   uint32 idx;

   output = 0u;
   idx    = 0u;

   /* Loop relevant bytes */
   while (count > 0u)
   {
      /* Most significant byte first */
      output <<= 8u;
      /* Add current byte */
      output |= (uint32)buffer[idx];

      idx++;
      count--;
   }

   return output;
}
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
Std_ReturnType Fbl_SecM_SM2Verify(const vHsmRegCfg registerParam,
                                  const uint8 * data, uint32 data_size, 
                                  const uint8 * sign, uint32 sign_size,
                                  const uint8 * publicKey)
{
    Std_ReturnType retValue=E_NOT_OK;
    
    /*Hsm have been success init*/
    if(HSM_INIT == Fbl_Get_HsmStatus())
    {
        if(HSM_TrustedBoot_Setup(registerParam.ModuleID, registerParam.StartAddr, registerParam.Length) == ecy_hsm_CSAI_SUCCESS)
        {
            if(ecy_hsm_CSAI_SUCCESS == HSM_SecureUpdate_Init())
            {
                if( ecy_hsm_CSAI_SUCCESS == HSM_SecureUpdate_SetKeySM2(publicKey,SIGN_CERT_PUBLIC_KEY) )
                {   
                    if(HSM_SecureUpdate_VerifySM2(data, data_size,sign,sign_size) == ecy_hsm_CSAI_SUCCESS)
                    {
                        retValue = E_OK;
                    }
                }
            }
        }

    }

    return retValue;
}
/*********************************************************************************************************************
 *  Fbl_SecM_ECCVerify
 ********************************************************************************************************************/
/*! \brief      Validate Signature inside Application/Calibration/SBA Signed Header
 *  \param[in]  registe id, startaddess and length register into HSM
 *  \param[in]  data Start of region to validate Signature on
 *  \param[in]  data_size Length of region to validate Signature on
 *  \param[in]  sign Start of Signature (Validation region ends here)
 *  \param[in]  sign_size Length of Signature
 *  \param[in]  publicKey The public key to be used to validate signature
 *  \return     E_OK=Success; E_NOT_OK=Failure
 ********************************************************************************************************************/
Std_ReturnType Fbl_SecM_ECCVerify(const vHsmRegCfg registerParam,
                                  const uint8 * data, uint32 data_size, 
                                  const uint8 * sign, uint32 sign_size,
                                  const uint8 * publicKey)
{
    Std_ReturnType retValue=E_NOT_OK;
    
    /*Hsm have been success init*/
    if(HSM_INIT == Fbl_Get_HsmStatus())
    {
        if(HSM_TrustedBoot_Setup(registerParam.ModuleID, registerParam.StartAddr, registerParam.Length) == ecy_hsm_CSAI_SUCCESS)
        {
            if(ecy_hsm_CSAI_SUCCESS == HSM_SecureUpdate_Init())
            {
                if( ecy_hsm_CSAI_SUCCESS == HSM_SecureUpdate_SetKeyECC(publicKey,SIGN_CERT_PUBLIC_KEY) )
                {   
                    if(HSM_SecureUpdate_VerifyECC(data, data_size,sign,sign_size) == ecy_hsm_CSAI_SUCCESS)
                    {
                        retValue = E_OK;
                    }
                }
            }
        }
    }
    else
    {
        /*NRC for HSM Init faild or un-init*/
        
    }

    return retValue;
}