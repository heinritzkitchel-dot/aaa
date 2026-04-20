 /**********************************************************************************************************************
 *COPYRIGHT
 *  -------------------------------------------------------------------------------------------------------------------
 *  \verbatim
 *  Copyright (c) 2021 by Zhejiang E-Con Power System Co.LTD (ECON). All rights reserved.
 *
 *                This software is copyright protected and proprietary to ECON.
 *                ECON grants to you only those rights as set out in the license conditions.
 *                All other rights remain with ECON.
 *  \endverbatim
 *  -------------------------------------------------------------------------------------------------------------------
 *  FILE DESCRIPTION
 *  -------------------------------------------------------------------------------------------------------------------*/
/**     \file     BSW_CAN.c
 *      \brief  
 *
 *      \details  BSW_CAN is used for ：
 *                - REQUEST COM ;
 *					
 ***********************************************************************************************************************/

 /***********************************************************************************************************************
 *  REVISION HISTORY
 *  ---------------------------------------------------------------------------------------------------------------------
 *  Version      Date           Author         Change Id          Description
 *  ---------------------------------------------------------------------------------------------------------------------
 *   V1.01     2024-07-03       Huimin Yao        -              First version 
 * 	 V1.02     2024-11-15       Tianwei Xu        -              Enhance the communication strategy for switches under different voltages
 *	 V1.03	   2025-03-07		HuiYun Xue		  -				 Modify the code that not comply with the standards in static testing based on MISRA 
 *   V1.04	   2025-12-16		HuiYun Xue		  -				 add 1145 mode and PNC Register read and fix 
  ***********************************************************************************************************************/
/*************************************************************************************************************************
**                                               Header File Inclusion                                                 **
******************************************************************/
#include "ComM_Cfg.h"
#include "ComM.h"
#include "Rte_ComM_Type.h"
#include "CanSM.h"
#include "BswM.h"
#include "IfxStm_reg.h"
#include "CanTrcv.h"
#include "BSW_Trcv1145.h"
#include "CanTrcv_Cfg.h"
#define sleep_counterMax 200
#define gSBC_ui8waiTrcvSleep_counter_max 10
/*************************************************************************************************************************
**                                           Calibration Variables Definition                                           **
*************************************************************************************************************************/
// define voltage range

/*************************************************************************************************************************
**                                             Global Variables Definition                                          **
*************************************************************************************************************************/
static boolean HaCAN_PTCANBusOff_F;
uint8  gDTC_BUSOFF_FAIL;

uint8 ComC_SetTrcvModeRetry_cnt[2U];
CanTrcv_TrcvModeType ComC_Tja1145ModeFromSpi;
CanTrcv_TrcvModeType ComC_Tja1145ModeFromSoft;
uint8 ComC_Tja1145ModeCompareFailDeb_cnt;
uint8 ComC_Tja1145PNCompareFailDeb_cnt;
uint8 ComC_RecoverTja1145ModeCompareFail_cnt;
uint8 ComC_RecoverTja1145ModeCompareFailHappened_flg;
uint8 ComC_Tja1145PNCompareFailHappened_flg;
uint8 ComC_Tja1145ModeMonitor_RunCnt;
uint16 ComC_Tja1145_SpiCmdBuf;
uint16 ComC_Tja1145_SpiReadBuf;
CanTrcv_TrcvIDType ComC_Tja1145PNFromSpi;
boolean Trcv1145_monitor_test_flg;

uint16 DcmStop_counter;
uint32 gSBC_ui8waiTrcvSleep_counter;
boolean gBsw_bKL15_flag;
boolean gBsw_DiagFrame_get_flg;


boolean gCan_bSetTrcv_sleep_flg=0;
boolean gSBC_bwaiTrcvSleep_flag=0;

/*************************************************************************************************************************
**                                             Static global Variables Definition                                       **
*************************************************************************************************************************/

/*************************************************************************************************************************
**                                             Static Local Variables Definition                                       **
*************************************************************************************************************************/

/**************************************************************************************************************************/


/*************************************************************************************************************************
**                                                   Global Function Definition                                       **
*************************************************************************************************************************/

/***********************************************************************************************************************
 *  ComC_Tja1145_SpiSyncTransmit
 **********************************************************************************************************************/
/*  \details    ComC_Tja1145_SpiSyncTransmit
 *  \params     uint8 u8Address,uint8 u8SpiData,boolean isReadCmd
 *  \return     void
 *  \context    ComC_Tja1145_SpiSyncTransmit
 *  \reentrant  TRUE
 *********************************************************************************************************************/
void ComC_Tja1145_SpiSyncTransmit(Spi_ChannelType Channel,Spi_SequenceType Sequence,uint8 u8Address,uint8 u8SpiData,boolean isReadCmd)
{
	uint16 ComC_Tja1145_SpiCmdBuf;
	if(TRUE == isReadCmd)
	{
		ComC_Tja1145_SpiCmdBuf = (uint16)(((((u8Address)<<1U )&0xFEu) | 0x1u))<<8;
	}
	else
	{
		ComC_Tja1145_SpiCmdBuf = (uint16)(((u8Address)<<1U )&0xFEu)<<8;
	}
	ComC_Tja1145_SpiCmdBuf |= (u8SpiData)&0xff;
	Spi_SetupEB(Channel, (const uint16* const)&(ComC_Tja1145_SpiCmdBuf), (const uint16* const)&(ComC_Tja1145_SpiReadBuf), 1U);
	Spi_SyncTransmit(Sequence);
}
/***********************************************************************************************************************
 *  ComC_Tja1145_SpiSyncRead
 **********************************************************************************************************************/
/*  \details    ComC_Tja1145_SpiSyncRead
 *  \params     uint8 u8Address
 *  \return     uint8
 *  \context    ComC_Tja1145_SpiSyncRead
 *  \reentrant  TRUE
 *********************************************************************************************************************/   
uint8 ComC_Tja1145_SpiSyncRead(Spi_ChannelType Channel,Spi_SequenceType Sequence,uint8 u8Address)
{
	ComC_Tja1145_SpiSyncTransmit(Channel,Sequence,u8Address, 0x0u, TRUE);
	return (uint8)(ComC_Tja1145_SpiReadBuf&0xff);
}
/***********************************************************************************************************************
 *  ComC_Tja1145_SpiSyncWrite
 **********************************************************************************************************************/
/*  \details    ComC_Tja1145_SpiSyncWrite
 *  \params     uint8 u8Address, uint8 u8SpiData
 *  \return     uint8
 *  \context    ComC_Tja1145_SpiSyncWrite
 *  \reentrant  TRUE
 *********************************************************************************************************************/ 
uint8 ComC_Tja1145_SpiSyncWrite(Spi_ChannelType Channel,Spi_SequenceType Sequence,uint8 u8Address, uint8 u8SpiData)
{
	ComC_Tja1145_SpiSyncTransmit(Channel,Sequence,u8Address, u8SpiData, FALSE);
	return (uint8)(ComC_Tja1145_SpiReadBuf&0xff);
}
 /**********************************************************************************************************************
 **  details    TJA1145_GotoSleep
 **  params     void
 **  return     void
 **  context    TJA1145_GotoSleep
 **  reentrant  
 *********************************************************************************************************************/
 void TJA1145_GotoSleep(Spi_ChannelType Channel,Spi_SequenceType Sequence)
{
	//1.clear all event
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X60, 0xff);   
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X61, 0xff);
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X63, 0xff);  
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X64, 0xff); 
	//2.unlock PN 
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X0A, 0x00);
	//3.wakeup ID
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X29, 0x00);
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2A, 0x18);
	//4.wakeup ID MASK  
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2D, 0xfc);
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2E, 0x01);
	//5.BRP VS Frame type
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X26, 0x05);  
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2F, 0x00);
	//6.configure PN registor ena bit
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X20, 0x71);
	//7. enable  CWE
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X23, 0x01);   /* enable wakeup function：set CWE=1 */
	//8.go to  sleep
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X01, 0x01);
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X0A, 0xff); 
}
/**********************************************************************************************************************
 **  details    TJA1145_GotoNormal
 **  params     void
 **  return     void
 **  context    TJA1145_GotoNormal
 **  reentrant  
 *********************************************************************************************************************/
 void TJA1145_GotoNormal(Spi_ChannelType Channel,Spi_SequenceType Sequence)
{
	//1.clear all event
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X60, 0xff);   
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X61, 0xff);
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X63, 0xff);  
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X64, 0xff); 
	//2.unlock PN 
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X0A, 0x00);
	//3.wakeup ID
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X29, 0x00);
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2A, 0x18);
	//4.wakeup ID MASK  
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2D, 0xfc);
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2E, 0x01);
	//5.BRP VS Frame type
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X26, 0x05);  
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X2F, 0x00);
	//6.configure PN registor ena bit
    (void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X20, 0x71);
	//7. enable  CWE
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X23, 0x01);   /* enable wakeup function：set CWE=1 */
	//8.go to  normal
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X01, 0x07);
	(void)ComC_Tja1145_SpiSyncWrite(Channel,Sequence,0X0A, 0xff); 
}

/***********************************************************************************************************************
 *  SBC_GoToStandbyReq
 **********************************************************************************************************************/
/*  \details    SBC_GoToStandbyReq
 *  \params     void
 *  \return     void
 *  \context    
 *  \reentrant  yes
 *********************************************************************************************************************/
void SBC_GoToStandbyReq(void)
{
  gSBC_bwaiTrcvSleep_flag = 1;
}
/***********************************************************************************************************************
 *  SBC_GoToStandby_Confirm
 **********************************************************************************************************************/
/*  \details    SBC_GoToStandby_Confirm
 *  \params     void
 *  \return     void
 *  \context    
 *  \reentrant  yes
 *********************************************************************************************************************/
void SBC_GoToStandby_Confirm(void)
{
   if(gSBC_bwaiTrcvSleep_flag==1)
   { 
		 gSBC_ui8waiTrcvSleep_counter++;
		 if(gSBC_ui8waiTrcvSleep_counter>gSBC_ui8waiTrcvSleep_counter_max)
		 {
			gSBC_bStandbyReqFlag =1;	
			gSBC_ui8waiTrcvSleep_counter = 0;
		 }
	}
}
/***********************************************************************************************************************
 *  CAN_TrcvSleepReq
 **********************************************************************************************************************/
/*  \details    CAN_TrcvSleepReq
 *  \params     void
 *  \return     void  
 *  \context    
 *  \reentrant  yes 
 *********************************************************************************************************************/
void CAN_TrcvSleepReq(void)
{  
	gBsw_bKL15_flag = Dio_ReadChannel(DioConf_DioChannel_KL15_DI);

	if(gBsw_bKL15_flag == 0)
	{
		if(gCan_bSetTrcv_sleep_flg==0)
		{
			SBC_GoTONormal();
			TJA1145_GotoSleep(SpiConf_SpiChannel_SpiCh_Trcv1145_PCB,SpiConf_SpiSequence_SpiSeq_Trcv1145_PCB);
			TJA1145_GotoSleep(SpiConf_SpiChannel_SpiCh_Trcv1145_H2CAN,SpiConf_SpiSequence_SpiSeq_Trcv1145_H2CB);
			SBC_DisableWD();
		
			//SBC_GoToStandbyReq();  
			gCan_bSetTrcv_sleep_flg = 1;
		}		
	}
	else 
	{
		gCan_bSetTrcv_sleep_flg = 0;	
	}
}
/***********************************************************************************************************************
 *  boot_opeantrcv
 **********************************************************************************************************************/
/*  \details    CAN_TrcvNormal_Check
 *  \params     void
 *  \return     void
 *  \context    
 *  \reentrant  yes
 *********************************************************************************************************************/
void CAN_TrcvNormal_Check(void)
{  
   gBsw_bKL15_flag = Dio_ReadChannel(DioConf_DioChannel_KL15_DI);
   if((gBsw_bKL15_flag!=0)&&(gCan_bSetTrcv_sleep_flg == 1))
    { 
		TJA1145_GotoNormal(SpiConf_SpiChannel_SpiCh_Trcv1145_PCB,SpiConf_SpiSequence_SpiSeq_Trcv1145_PCB);
		TJA1145_GotoNormal(SpiConf_SpiChannel_SpiCh_Trcv1145_H2CAN,SpiConf_SpiSequence_SpiSeq_Trcv1145_H2CB);
	}
}
/**********************************************************************************************************************
 *  END OF FILE: BSW_CAN.C
 *********************************************************************************************************************/
