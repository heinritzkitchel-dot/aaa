/********************************************************************************************************************
| File Name:   BSW_SBC_Lib.c

| Description: Implementation of the function
|--------------------------------------------------------------------------------------------------------------------
  \verbatim
 *  Copyright (c) 2021 by Zhejiang E-Con Power System Co.LTD (ECON). All rights reserved.
 *
 *                This software is copyright protected and proprietary to ECON.
 *                ECON grants to you only those rights as set out in the license conditions.
 *                All other rights remain with ECON.
 *  \endverbatim
|
|              R E V I S I O N   H I S T O R Y
|--------------------------------------------------------------------------------------------------------------------
| Date         Version    Author  Description
| ----------   ---------  ------  -----------------------------------------------------------------------------------
| 2021-9-25   1.0.0      XHY     first implementation
|*******************************************************************************************************************/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "BSW_SBC_Lib.h"
#include "IfxPort_reg.h"
#include "Spi.h"

/*******************************************************************************
**                                macro definitions                           **
*******************************************************************************/

/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/

uint16 gSBC_ui16SpiWriteRxBuffer_buf;
boolean gSBC_bStandbyReqFlag=0;
e_TlfErrorCode gSBC_ErrorCode_enum;
st_SBCExtWdg_DataType	SBCWdg_Data;

Ifx_SBC_DEVCFG0 SBC_DEVCFG0;
Ifx_SBC_DEVCFG1 SBC_DEVCFG1;
Ifx_SBC_DEVCFG2 SBC_DEVCFG2;
Ifx_SBC_PROTCFG SBC_PROTCFG;
Ifx_SBC_SYSPCFG0 SBC_SYSPCFG0;
Ifx_SBC_SYSPCFG1 SBC_SYSPCFG1;
Ifx_SBC_WDCFG0 SBC_WDCFG0;
Ifx_SBC_WDCFG1 SBC_WDCFG1;
Ifx_SBC_FWDCFG SBC_FWDCFG;
Ifx_SBC_WWDCFG0 SBC_WWDCFG0;
Ifx_SBC_WWDCFG1 SBC_WWDCFG1;
Ifx_SBC_RSYSPCFG0 SBC_RSYSPCFG0;
Ifx_SBC_RSYSPCFG1 SBC_RSYSPCFG1;
Ifx_SBC_RWDCFG0 SBC_RWDCFG0;
Ifx_SBC_RWDCFG1 SBC_RWDCFG1;
Ifx_SBC_RFWDCFG SBC_RFWDCFG;
Ifx_SBC_RWWDCFG0 SBC_RWWDCFG0;
Ifx_SBC_RWWDCFG1 SBC_RWWDCFG1;
Ifx_SBC_WKTIMCFG0 SBC_WKTIMCFG0;
Ifx_SBC_WKTIMCFG1 SBC_WKTIMCFG1;
Ifx_SBC_WKTIMCFG2 SBC_WKTIMCFG2;
Ifx_SBC_DEVCTRL SBC_DEVCTRL;
Ifx_SBC_DEVCTRLN SBC_DEVCTRLN;
Ifx_SBC_WWDSCMD SBC_WWDSCMD;
Ifx_SBC_FWDRSP SBC_FWDRSP;
Ifx_SBC_FWDRSPSYNC SBC_FWDRSPSYNC;
Ifx_SBC_SYSFAIL SBC_SYSFAIL;
Ifx_SBC_INITERR SBC_INITERR;
Ifx_SBC_IF SBC_IF;
Ifx_SBC_SYSSF SBC_SYSSF;
Ifx_SBC_WKSF SBC_WKSF;
Ifx_SBC_SPISF SBC_SPISF;
Ifx_SBC_MONSF0 SBC_MONSF0;
Ifx_SBC_MONSF1 SBC_MONSF1;
Ifx_SBC_MONSF2 SBC_MONSF2;
Ifx_SBC_MONSF3 SBC_MONSF3;
Ifx_SBC_OTFAIL SBC_OTFAIL;
Ifx_SBC_OTWRNSF SBC_OTWRNSF;
Ifx_SBC_VMONSTAT SBC_VMONSTAT;
Ifx_SBC_DEVSTAT SBC_DEVSTAT;
Ifx_SBC_PROTSTAT SBC_PROTSTAT;
Ifx_SBC_WWDSTAT SBC_WWDSTAT;
Ifx_SBC_FWDSTAT0 SBC_FWDSTAT0;
Ifx_SBC_FWDSTAT1 SBC_FWDSTAT1;
Ifx_SBC_ABIST_CTRL0 SBC_ABIST_CTRL0;
Ifx_SBC_ABIST_CTRL1 SBC_ABIST_CTRL1;
Ifx_SBC_ABIST_SELECT0 SBC_ABIST_SELECT0;
Ifx_SBC_ABIST_SELECT1 SBC_ABIST_SELECT1;
Ifx_SBC_ABIST_SELECT2 SBC_ABIST_SELECT2;
Ifx_SBC_GTM SBC_GTM;
Ifx_SBC_BCK_FREQ_CHANGE SBC_BCK_FREQ_CHANGE;
Ifx_SBC_BCK_FRE_SPREAD SBC_BCK_FRE_SPREAD;
Ifx_SBC_BCK_MAIN_CTRL SBC_BCK_MAIN_CTRL;

#if (_SBC_DEBUG_ == STD_ON)
  //#pragma message("#### ~~~~ Debug version is being compiled! ~~~~ ####")
const uint32 TlfExtWdg_ResponseTable[16] =
  {
    0xFF0FF000U,
    0xB040BF4FU,
    0xE919E616U,
    0xA656A959U,
    0x75857A8AU,
    0x3ACA35C5U,
    0x63936C9CU,
    0x2CDC23D3U,
    0xD222DD2DU,
    0x9D6D9262U,
    0xC434CB3BU,
    0x8B7B8474U,
    0x58A857A7U,
    0x17E718E8U,
    0x4EBE41B1U,
    0x01F10EFEU
  };
#endif



/*******************************************************************************
**                      static Variable Definitions                           **
*******************************************************************************/

/*******************************************************************************
**                          Global Function Definitions                            **
*******************************************************************************/


void SBC_UpdateRegisterAddress(void)
{
	SBC_DEVCFG0.B.ADDRESS = TLF_REG_DEVCFG0;
	SBC_DEVCFG1.B.ADDRESS = TLF_REG_DEVCFG1;
	SBC_DEVCFG2.B.ADDRESS = TLF_REG_DEVCFG2;
	SBC_PROTCFG.B.ADDRESS = TLF_REG_PROTCFG;
	SBC_SYSPCFG0.B.ADDRESS = TLF_REG_SYSPCFG0;
	SBC_SYSPCFG1.B.ADDRESS = TLF_REG_SYSPCFG1;
	SBC_WDCFG0.B.ADDRESS = TLF_REG_WDCFG0;
	SBC_WDCFG1.B.ADDRESS = TLF_REG_WDCFG1;
	SBC_FWDCFG.B.ADDRESS = TLF_REG_FWDCFG;
	SBC_WWDCFG0.B.ADDRESS = TLF_REG_WWDCFG0;
	SBC_WWDCFG1.B.ADDRESS = TLF_REG_WWDCFG1;
	SBC_RSYSPCFG0.B.ADDRESS = TLF_REG_RSYSPCFG0;
	SBC_RSYSPCFG1.B.ADDRESS = TLF_REG_RSYSPCFG1;
	SBC_RWDCFG0.B.ADDRESS = TLF_REG_RWDCFG0;
	SBC_RWDCFG1.B.ADDRESS = TLF_REG_RWDCFG1;
	SBC_RFWDCFG.B.ADDRESS = TLF_REG_RFWDCFG;
	SBC_RWWDCFG0.B.ADDRESS = TLF_REG_RWWDCFG0;
	SBC_RWWDCFG1.B.ADDRESS = TLF_REG_RWWDCFG1;
	SBC_WKTIMCFG0.B.ADDRESS = TLF_REG_WKTIMCFG0;
	SBC_WKTIMCFG1.B.ADDRESS = TLF_REG_WKTIMCFG1;
	SBC_WKTIMCFG2.B.ADDRESS = TLF_REG_WKTIMCFG2;
	SBC_DEVCTRL.B.ADDRESS = TLF_REG_DEVCTRL;
	SBC_DEVCTRLN.B.ADDRESS = TLF_REG_DEVCTRLN;
	SBC_WWDSCMD.B.ADDRESS = TLF_REG_WWDSCMD;
	SBC_FWDRSP.B.ADDRESS = TLF_REG_FWDRSP;
	SBC_FWDRSPSYNC.B.ADDRESS = TLF_REG_FWDRSPSYNC;
	SBC_SYSFAIL.B.ADDRESS = TLF_REG_SYSFAIL;
	SBC_INITERR.B.ADDRESS = TLF_REG_INITERR;
	SBC_IF.B.ADDRESS = TLF_REG_IF;
	SBC_SYSSF.B.ADDRESS = TLF_REG_SYSSF;
	SBC_WKSF.B.ADDRESS = TLF_REG_WKSF;
	SBC_SPISF.B.ADDRESS = TLF_REG_SPISF;
	SBC_MONSF0.B.ADDRESS = TLF_REG_MONSF0;
	SBC_MONSF1.B.ADDRESS = TLF_REG_MONSF1;
	SBC_MONSF2.B.ADDRESS = TLF_REG_MONSF2;
	SBC_MONSF3.B.ADDRESS = TLF_REG_MONSF3;
	SBC_OTFAIL.B.ADDRESS = TLF_REG_OTFAIL;
	SBC_OTWRNSF.B.ADDRESS = TLF_REG_OTWRNSF;
	SBC_VMONSTAT.B.ADDRESS = TLF_REG_VMONSTAT;
	SBC_DEVSTAT.B.ADDRESS = TLF_REG_DEVSTAT;
	SBC_PROTSTAT.B.ADDRESS = TLF_REG_PROTSTAT;
	SBC_WWDSTAT.B.ADDRESS = TLF_REG_WWDSTAT;
	SBC_FWDSTAT0.B.ADDRESS = TLF_REG_FWDSTAT0;
	SBC_FWDSTAT1.B.ADDRESS = TLF_REG_FWDSTAT1;
	SBC_ABIST_CTRL0.B.ADDRESS = TLF_REG_ABIST_CTRL0;
	SBC_ABIST_CTRL1.B.ADDRESS = TLF_REG_ABIST_CTRL1;
	SBC_ABIST_SELECT0.B.ADDRESS = TLF_REG_ABIST_SELECT0;
	SBC_ABIST_SELECT1.B.ADDRESS = TLF_REG_ABIST_SELECT1;
	SBC_ABIST_SELECT2.B.ADDRESS = TLF_REG_ABIST_SELECT2;
	SBC_GTM.B.ADDRESS = TLF_REG_GTM;
	SBC_BCK_FREQ_CHANGE.B.ADDRESS = TLF_REG_BCK_FREQ_CHANGE;
	SBC_BCK_FRE_SPREAD.B.ADDRESS = TLF_REG_BCK_FRE_SPREAD;
	SBC_BCK_MAIN_CTRL.B.ADDRESS = TLF_REG_BCK_MAIN_CTRL;
}

/***********************************************************************************************************************
 *  __nop
 **********************************************************************************************************************/
/*  \details    nop delay
 *  \params     void
 *  \return     void
 *  \context    
 *  \reentrant  TRUE
 *********************************************************************************************************************/
void __nop(void)
{
	//_nop ();
	__asm__ volatile ("nop" ::: "memory");
}

/***********************************************************************************************************************
 *  SBC_CalcSpiParity
 **********************************************************************************************************************/
/*  \details   CalcSpiParity 
 *  \params     uint16 in
 *  \return     uint16
 *  \context    
 *  \reentrant  TRUE
 *********************************************************************************************************************/
uint16 SBC_CalcSpiParity(uint16 in)
{
  uint8 i;
  uint16 res = 0;

  for(i = 0; i < 16; i++)
  {
      res = res ^ ((in >> i) & 0x01);
  }
  return (((in & (~(0x01u))) | res));
}
/***********************************************************************************************************************
 *  SBC_Qspi_WriteRegister
 **********************************************************************************************************************/
/*  \details    Qspi_WriteRegister
 *  \params     uint16
 *  \return     Std_ReturnType
 *  \context    
 *  \reentrant  TRUE
 *********************************************************************************************************************/

Std_ReturnType SBC_Qspi_WriteRegister(uint16 register_src)
{
	Std_ReturnType SBCQspi_RetValue = E_OK;
	Std_ReturnType SBCSetupEb_RetValue = E_NOT_OK;
	uint16 writeRegisterCmdRaw,writeRegisterCmd;

	writeRegisterCmdRaw = register_src;
	writeRegisterCmd = (writeRegisterCmdRaw | SBC_WRITE_CMD);
	
	#if(SBC_MACRO_DISABLE==TLF3554_CFG_PARITY_ENABLE)
	writeRegisterCmd = ((writeRegisterCmd<<1)&0xFFFE);
	writeRegisterCmd = SBC_CalcSpiParity(writeRegisterCmd);
	#endif
	
	SBCSetupEb_RetValue = Spi_SetupEB(SBC_SPI_CHANNEL,(Spi_DataBufferType *)(&writeRegisterCmd),(Spi_DataBufferType *)(&gSBC_ui16SpiWriteRxBuffer_buf),1);
	if(E_OK == SBCSetupEb_RetValue)
	{
		SBCQspi_RetValue |= Spi_SyncTransmit(SBC_SPI_SEQUENCE);

		if(E_OK == SBCQspi_RetValue)
		{
			if(writeRegisterCmd==gSBC_ui16SpiWriteRxBuffer_buf)
			{
				SBCQspi_RetValue |= E_OK;
				gSBC_ErrorCode_enum = SBC_ERRORCODE_NOERROR;
			}
			else
			{
				SBCQspi_RetValue |= E_NOT_OK;
				gSBC_ErrorCode_enum = SBC_ERRORCODE_SPIWRITENOTEQUAL;
			}
		}
		else
		{
			gSBC_ErrorCode_enum = SBC_ERRORCODE_SPIWRITETRANSERROR;
		}
	}
	else
	{
		SBCQspi_RetValue = E_NOT_OK;
		gSBC_ErrorCode_enum = SBC_ERRORCODE_SPIWRITESETEBERROR;
	}

	#if(SBC_MACRO_DISABLE==TLF3554_CFG_PARITY_ENABLE)
	SBCWdg_Data.TxData = ((writeRegisterCmd>>1) & 0x7FFF);
	SBCWdg_Data.RxData = ((gSBC_ui16SpiWriteRxBuffer_buf>>1) & 0x7FFF);
	#else
	SBCWdg_Data.TxData = writeRegisterCmd;
	SBCWdg_Data.RxData = gSBC_ui16SpiWriteRxBuffer_buf;
	#endif
	
	return (SBCQspi_RetValue);
}
/***********************************************************************************************************************
 *  SBC_Qspi_ReadRegister
 **********************************************************************************************************************/
/*  \details    Qspi_ReadRegister
 *  \params     uint16
 *  \return     Std_ReturnType
 *  \context    
 *  \reentrant  TRUE
 *********************************************************************************************************************/
Std_ReturnType SBC_Qspi_ReadRegister(uint16 *register_des_ptr)
{
	Std_ReturnType SBCQspi_RetValue = E_OK;
	Std_ReturnType SBCSetupEb_RetValue = E_NOT_OK;
	uint16 readRegisterCmdRaw,readRegisterCmd,readRegisterDest;

	readRegisterCmdRaw = *register_des_ptr;
	readRegisterCmd = readRegisterCmdRaw & SBC_READCMD_MSK;
	
	#if(SBC_MACRO_DISABLE==TLF3554_CFG_PARITY_ENABLE)
	readRegisterCmd = ((readRegisterCmd<<1)&0xFFFE);
	readRegisterCmd = SBC_CalcSpiParity(readRegisterCmd);
	#endif
	
	SBCSetupEb_RetValue = Spi_SetupEB(SBC_SPI_CHANNEL,(Spi_DataBufferType *)(&readRegisterCmd),(Spi_DataBufferType *)(&readRegisterDest),1);
	if(E_OK == SBCSetupEb_RetValue)
	{
		SBCQspi_RetValue |= Spi_SyncTransmit(SBC_SPI_SEQUENCE);
		if(E_NOT_OK == SBCQspi_RetValue)
		{
			gSBC_ErrorCode_enum = SBC_ERRORCODE_SPIREADTRANSERROR;
		}
		else
		{
			//gSBC_ErrorCode_enum = SBC_ERRORCODE_NOERROR;
			/*             address(bit8~bit12)+data(bit0~bit7)               */
			#if(SBC_MACRO_DISABLE==TLF3554_CFG_PARITY_ENABLE)
			*register_des_ptr = ((readRegisterCmd>>1) & 0x7FFF) + ((readRegisterDest>>1) & 0x00FF);
			#else
			*register_des_ptr = (readRegisterCmd + (readRegisterDest & 0x00FF));
			#endif
		}
	}
	else
	{
		SBCQspi_RetValue = E_NOT_OK;
		gSBC_ErrorCode_enum = SBC_ERRORCODE_SPIREADSETEBERROR;
	}
	#if(SBC_MACRO_DISABLE==TLF3554_CFG_PARITY_ENABLE)
	SBCWdg_Data.TxData = ((readRegisterCmd>>1) & 0x7FFF);	
	
	#else
	SBCWdg_Data.TxData = readRegisterCmd;
	#endif
	SBCWdg_Data.RxData = *register_des_ptr;
	
	return (SBCQspi_RetValue);
}

/***********************************************************************************************************************
 *  SBC_LockProtectedRegisters
 **********************************************************************************************************************/
/*  \details    SBC_LockProtectedRegisters
 *  \params     viod
 *  \return     Std_ReturnType
 *  \context    
 *  \reentrant  TRUE
 *********************************************************************************************************************/
Std_ReturnType SBC_LockProtectedRegisters(void)
{
	Std_ReturnType ret=E_OK;
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_LOCK_SEQU0;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_LOCK_SEQU1;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_LOCK_SEQU2;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_LOCK_SEQU3;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);

	SBC_Qspi_ReadRegister(&SBC_SPISF.U);
	if(SBC_SPISF.B.REG.B.LOCK==SBC_NO_ERROR)
	{
		ret |= E_OK;
	}
	else
	{
		ret |= E_NOT_OK;
		gSBC_ErrorCode_enum = SBC_ERRORCODE_LOCK_SPISFLOCKFAILED;
	}

	SBC_Qspi_ReadRegister(&SBC_PROTSTAT.U);
	if((SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY1OK)&&(SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY2OK)&&(SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY3OK)&&(SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY4OK))
	{
		if(SBC_PROTSTAT_LOCK==SBC_PROTSTAT.B.REG.B.LOCK)
		{
			ret |= E_OK;
		}
		else
		{
			ret |= E_NOT_OK;
			gSBC_ErrorCode_enum = SBC_ERRORCODE_LOCK_PROTSTATLOCKFAILED;
		}
	}
	else
	{
		ret |= E_NOT_OK;
		gSBC_ErrorCode_enum = SBC_ERRORCODE_LOCK_KEYINVALID;
	}

	return (ret);
}


/***********************************************************************************************************************
 *  SBC_LockProtectedRegisters
 **********************************************************************************************************************/
/*  \details    SBC_UnLockProtectedRegisters
 *  \params     viod
 *  \return     Std_ReturnType
 *  \context    
 *  \reentrant  TRUE
 *********************************************************************************************************************/
Std_ReturnType SBC_UnLockProtectedRegisters(void)
{
	Std_ReturnType ret=E_OK;

	SBC_PROTCFG.B.REG.B.KEY = SBC_UNLOCK_SEQU0;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_UNLOCK_SEQU1;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_UNLOCK_SEQU2;
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);
	
	SBC_PROTCFG.B.REG.B.KEY = SBC_UNLOCK_SEQU3;	
	ret |= SBC_Qspi_WriteRegister(SBC_PROTCFG.U);

	SBC_Qspi_ReadRegister(&SBC_SPISF.U);
	if(SBC_SPISF.B.REG.B.LOCK==SBC_NO_ERROR)
	{
		ret |= E_OK;
	}
	else
	{
		ret |= E_NOT_OK;
		gSBC_ErrorCode_enum = SBC_ERRORCODE_UNLOCK_SPISFLOCKFAILED;
	}

	SBC_Qspi_ReadRegister(&SBC_PROTSTAT.U);
	if((SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY1OK)&&(SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY2OK)&&(SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY3OK)&&(SBC_PROTSTAT_KEY_VALID==SBC_PROTSTAT.B.REG.B.KEY4OK))
	{
		if(SBC_PROTSTAT_UNLOCK==SBC_PROTSTAT.B.REG.B.LOCK)
		{
			ret |= E_OK;
		}
		else
		{
			ret |= E_NOT_OK;
			gSBC_ErrorCode_enum = SBC_ERRORCODE_UNLOCK_PROTSTATLOCKFAILED;			
		}
	}
	else
	{
		ret |= E_NOT_OK;
		gSBC_ErrorCode_enum = SBC_ERRORCODE_UNLOCK_KEYINVALID;		
	}

	return (ret);
}

/**********************************************************************************************/
/**                      Disable window watchdog and Function watchdog                      **/
/**                                                                                          **/
/**********************************************************************************************/
Std_ReturnType SBC_DisableWD (void)
{
	Std_ReturnType ret = E_OK;
	Std_ReturnType tmpRet = E_OK; 

	SBC_WDCFG0.B.REG.B.WWDETHR = 0x09;
	SBC_WDCFG0.B.REG.B.WWDEN = SBC_MACRO_DISABLE;
	SBC_WDCFG0.B.REG.B.FWDEN = SBC_MACRO_DISABLE;
	SBC_WDCFG0.B.REG.B.WWDTSEL = SBC_WWDTRIG_SPI;
	SBC_WDCFG0.B.REG.B.WDCYC = SBC_WDCYCTICK_1MS;

	SBC_WDCFG1.B.REG.B.WDSLPEN = SBC_MACRO_DISABLE;
	SBC_WDCFG1.B.REG.B.FWDETHR = 0x09;
	
	SBC_SYSPCFG1.B.REG.B.SS2DEL = SBC_SS2DEL_NODEL;
	SBC_SYSPCFG1.B.REG.B.ERRSLPEN = SBC_MACRO_DISABLE;
	SBC_SYSPCFG1.B.REG.B.ERREN = SBC_MACRO_DISABLE;
	SBC_SYSPCFG1.B.REG.B.ERRRECEN = SBC_MACRO_DISABLE;
	SBC_SYSPCFG1.B.REG.B.ERRREC = SBC_ERRPIN_RECOVERY_1MS;

	tmpRet = SBC_UnLockProtectedRegisters();
	if(E_OK==tmpRet)
	{
		ret |= SBC_Qspi_WriteRegister(SBC_WDCFG0.U);
		ret |= SBC_Qspi_WriteRegister(SBC_WDCFG1.U);
		ret |= SBC_Qspi_WriteRegister(SBC_SYSPCFG1.U);
	}
	else
	{
		ret |= E_NOT_OK;
	}
	ret |= SBC_LockProtectedRegisters();

	SBC_Qspi_ReadRegister(&SBC_RWDCFG0.U);
	SBC_Qspi_ReadRegister(&SBC_RWDCFG1.U);
	SBC_Qspi_ReadRegister(&SBC_RSYSPCFG1.U);

	if(SBC_RWDCFG0.B.REG.U==SBC_WDCFG0.B.REG.U)
	{
		ret |= E_OK;
	}
	else
	{
		ret |= E_NOT_OK;
	}

	if(SBC_RWDCFG1.B.REG.U==SBC_WDCFG1.B.REG.U)
	{
		ret |= E_OK;
	}
	else
	{
		ret |= E_NOT_OK;
	}

	if(SBC_RSYSPCFG1.B.REG.U==SBC_SYSPCFG1.B.REG.U)
	{
		ret |= E_OK;
	}
	else
	{
		ret |= E_NOT_OK;
	}

	return (ret);
}

/**********************************************************************************************/
/**                                 Read SBC state registers.                          **/
/**                                 Not include:                                            **/
/*********************************************************************************************/
Std_ReturnType SBC_ReadStateRegisters(void)   
{
	Std_ReturnType ret = E_OK;
	
	ret |= SBC_Qspi_ReadRegister(&SBC_SYSFAIL.U);    //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_INITERR.U);    //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_IF.U);         //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_SYSSF.U);      //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_WKSF.U);       //Write 1 to clear the flag,but no need to clear the flag of WKSF
	ret |= SBC_Qspi_ReadRegister(&SBC_SPISF.U);      //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_MONSF0.U);     //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_MONSF1.U);     //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_MONSF2.U);     //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_MONSF3.U);     //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_OTFAIL.U);     //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_OTWRNSF.U);    //Write 1 to clear the flag
	ret |= SBC_Qspi_ReadRegister(&SBC_VMONSTAT.U);   
	ret |= SBC_Qspi_ReadRegister(&SBC_DEVSTAT.U);
	ret |= SBC_Qspi_ReadRegister(&SBC_PROTSTAT.U);	
	ret |= SBC_Qspi_ReadRegister(&SBC_WWDSTAT.U);
	ret |= SBC_Qspi_ReadRegister(&SBC_FWDSTAT0.U);
	ret |= SBC_Qspi_ReadRegister(&SBC_FWDSTAT1.U);

	return ret;
}

/*******************************************************************************
**Function Name		: SBC_ClrFault 		 		         			  **
**Parameter[in]		: None                            	  					  **
**Parameter[out]	: None                                	    	          **
**Return Value		: Std_ReturnType RetValue                        		  **
**Description		: Clear the fault of SBC                             **
*******************************************************************************/
Std_ReturnType SBC_ClrFault(void)
{	
	Std_ReturnType ret = E_OK;

	SBC_SYSFAIL.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_INITERR.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_IF.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_SYSSF.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_SPISF.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_MONSF0.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_MONSF1.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_MONSF2.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_MONSF3.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_OTFAIL.B.REG.U = SBC_CLEAR_STATREG_VALUE;
	SBC_OTWRNSF.B.REG.U = SBC_CLEAR_STATREG_VALUE;

	ret |= SBC_Qspi_WriteRegister(SBC_SYSFAIL.U);
	ret |= SBC_Qspi_WriteRegister(SBC_INITERR.U);
	ret |= SBC_Qspi_WriteRegister(SBC_IF.U);
	ret |= SBC_Qspi_WriteRegister(SBC_SYSSF.U);
	ret |= SBC_Qspi_WriteRegister(SBC_SPISF.U);
	ret |= SBC_Qspi_WriteRegister(SBC_MONSF0.U);
	ret |= SBC_Qspi_WriteRegister(SBC_MONSF1.U);
	ret |= SBC_Qspi_WriteRegister(SBC_MONSF2.U);	
	ret |= SBC_Qspi_WriteRegister(SBC_MONSF3.U);
	ret |= SBC_Qspi_WriteRegister(SBC_OTFAIL.U);
	ret |= SBC_Qspi_WriteRegister(SBC_OTWRNSF.U);

	return (ret);	
}

/**********************************************************************************************/
/**                     SBC state transition by SPI functions                          **/
/**                                 1.SBC_GoTONormal                                   **/

/*********************************************************************************************/
Std_ReturnType SBC_GoTONormal(void)
{
	uint32 lSBC_ui32McuWait;
	Std_ReturnType ret = E_OK;

	SBC_DEVCTRL.B.REG.B.VREFEN = SBC_MACRO_ENABLE;
	SBC_DEVCTRL.B.REG.B.COMEN = SBC_MACRO_ENABLE;
	SBC_DEVCTRL.B.REG.B.TRK1EN = SBC_MACRO_ENABLE;
	SBC_DEVCTRL.B.REG.B.TRK2EN = SBC_MACRO_ENABLE;
	SBC_DEVCTRL.B.REG.B.STATEREQ = SBC_DEVSTAT_NORMAL;

	SBC_DEVCTRLN.B.REG.U = 0xFF^(SBC_DEVCTRL.B.REG.U);
	ret |= SBC_Qspi_WriteRegister(SBC_DEVCTRL.U);
	ret |= SBC_Qspi_WriteRegister(SBC_DEVCTRLN.U);

	
	SBC_Qspi_ReadRegister(&SBC_SYSSF.U);
	if(SBC_NO_ERROR==SBC_SYSSF.B.REG.B.NO_OP)
	{
		ret |= E_OK;
	}
	else
	{
		ret |= E_NOT_OK;
	}

	for(lSBC_ui32McuWait=0;lSBC_ui32McuWait<SBC_DELAY_200US;lSBC_ui32McuWait++)
	{
		__nop();
	}
	
	SBC_Qspi_ReadRegister(&SBC_DEVSTAT.U);
	if(SBC_DEVSTAT_NORMAL==SBC_DEVSTAT.B.REG.B.STATE)
	{
		ret |= E_OK;	
	}
	else
	{
		ret |= E_NOT_OK;	
	}
		
	SBCWdg_Data.DeviceState = SBC_DEVSTAT.B.REG.B.STATE;

	return (ret);
}


/**********************************************************************************************/
/**                                       Watchdog services                                 **/
/**                                 1.SBC_WwdSpiService                                **/
/**                                 2.SBC_WwdWdiService                                **/
/**                                 3.SBC_FwdSpiService                                **/
/*********************************************************************************************/

Std_ReturnType SBC_WwdSpiService(void)
{
	Std_ReturnType ret = E_OK;

	SBC_Qspi_ReadRegister(&SBC_WWDSCMD.U);

	SBCWdg_Data.LastWwdScmd = SBC_WWDSCMD.B.REG.U;

	SBC_WWDSCMD.B.REG.B.TRIG = (SBC_WWDSCMD.B.REG.B.TRIG_STATUS^0x01);
	
	ret |= SBC_Qspi_WriteRegister(SBC_WWDSCMD.U);

	return (ret);
}
/**********************************************************************************************/
/**                                       Watchdog SBC_GoToStandbyReq                                 **/
/**                                 1.gotostandby request                                **/

/*********************************************************************************************/

// void SBC_GoToStandbyReq(void)
// {
//   gSBC_bStandbyReqFlag =1;
// }
/**********************************************************************************************/
/**                     SBC state transition by SPI functions                          **/
/**                                 2.SBC_GoTOStandby                                  **/
/*********************************************************************************************/
Std_ReturnType SBC_GoToStandby(void)                     //In standby state,LDO_uc is OFF,There is no SPI,no need to read register status. All LDO is OFF except LDO_Stdby can be SELECTED
{
	Std_ReturnType ret = E_OK;

	SBCWdg_Data.TaskState = TLFWDG_TASKSET_STANDBY;
	
	SBC_DEVCTRL.B.REG.B.VREFEN = SBC_MACRO_DISABLE;
	SBC_DEVCTRL.B.REG.B.COMEN = SBC_MACRO_DISABLE;
	SBC_DEVCTRL.B.REG.B.TRK1EN = SBC_MACRO_DISABLE;      //xtw xinzeng
	SBC_DEVCTRL.B.REG.B.TRK2EN = SBC_MACRO_DISABLE;
	SBC_DEVCTRL.B.REG.B.STATEREQ = SBC_DEVSTAT_STANDBY;

	SBC_DEVCTRLN.B.REG.U = 0xFF^(SBC_DEVCTRL.B.REG.U);

	ret |= SBC_Qspi_WriteRegister(SBC_DEVCTRL.U);
	ret |= SBC_Qspi_WriteRegister(SBC_DEVCTRLN.U);

	return (ret);
}