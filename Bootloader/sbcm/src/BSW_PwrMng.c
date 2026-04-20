/**********************************************************************************************************************
 *  COPYRIGHT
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
/**     \file     BSW_PwrMng.c
 *      \brief    -Handle the power-on and running process of 30V;
 *
 *      \details  
 *                 - 30V powerup process：：
 *				   - 1) POWERUP_STATUS_0：waiting KL30_2>=8.5V，The duration time exceeds KL30VolRdyTiThd_Cal
 *				   - 2) POWERUP_STATUS_1：output DFW,enable Drv_Pwr_Ena_Do, enable Boost_En_Do,VDD30 setup
 *				   - 3) POWERUP_STATUS_2：MCU output the enable signal of resolver exc signal, realize the exc signal output
 *				   - 4) POWERUP_STATUS_CHECK:VDD30<27V or VDD30>32V，>=20ms,30V Undervoltage or overvoltage；start 30V fault debounce num<=5;
 *											  27V<=VDD30<=32V，>=20ms，30V normal
 *				   - 5) POWERUP_STATUS_ABNORMAL: 30V powerup  abnormal Post-processing
 *				   - 6) POWERUP_STATUS_NORMAL: 30V powerup  normal Post-processing
 *				   - 7) POWERUP_STATUS_COMPLETE：30V powerup finished					
 *					
 *
 ***********************************************************************************************************************/

 /***********************************************************************************************************************
 *  REVISION HISTORY
 *  ---------------------------------------------------------------------------------------------------------------------
 *  Version      Date           Author         Change Id          Description
 *  ---------------------------------------------------------------------------------------------------------------------
 *  V1.00     2021-09-01       XueHuiyun	       -		power-on and power-off process handling * 												
 *	V1.01     2021-12-17       XueHuiyun           -        Update poweron process for ISC 
 *  V1.02     2022-2-25        Huimin Yao          -        Exchange TC and ISC
 *
  ***********************************************************************************************************************/



/*************************************************************************************************************************
**                                               Header File Inclusion                                                 **
*************************************************************************************************************************/
#include "BSW_PwrMng.h"
#include "Dio_Cfg.h"
#include "Dio.h"
#include "IfxGtm_reg.h"


/*************************************************************************************************************************
**                                           Calibration Variables Definition                                           **
*************************************************************************************************************************/

uint16 KePwrMng_ui16KL30RdyTmThd_ms=20U;
uint16 KePwrMng_ui16VDD30RdyTmThd_ms = 600U;
uint16 KePwrMng_ui16VDD30AbnormalDebThd = 5U;
uint16 KePwrMng_ui16VDD30NormalDebThd = 1U;
float KePwrMng_fKL30RdyLoThd_V = 8.5;
float KePwrMng_fVDD30RdyLoThd_V = 27;
float KePwrMng_fVDD30RdyHiThd_V = 34;


/*************************************************************************************************************************
**                                             Global Variables Definition                                          **
*************************************************************************************************************************/
//Variable without initial value 
//Begin Measurement
boolean gPwrMng_bBoostEn;
boolean gPwrMng_bDrvPwrEn;
uint8 gPwrMng_emPwrUp30VSt;
uint8 gPwrMng_emVDD30St;
boolean gPwrMng_bAswDrvDoneReq;
//End Measurement
static uint8  lPwrMng_ui8arrPwrUp30VSt[VDD_CHANNEL_NUM];
static uint16 lPwrMng_ui16arrVDD30AbnormalTm_ms[VDD_CHANNEL_NUM];
static uint16 lPwrMng_ui16arrVDD30NormalTm_ms[VDD_CHANNEL_NUM];
static uint16 lPwrMng_ui16arrVDD30AbnormalDeb[VDD_CHANNEL_NUM];
static uint16 lPwrMng_ui16arrVDD30NormalDeb[VDD_CHANNEL_NUM];
 
//Begin Internal Measurement

uint16 gPwrMng_ui16KL30RdyTm_ms;
boolean gPwrMng_bDrvPwrEn;
//End Internal Measurement

//Variable with initial value
uint8 gPwrMng_emPwrUp30V_1_St=MCAL30V_POWERUP_STATUS_CHECK;
uint8 gPwrMng_emPwrUp30V_2_St=MCAL30V_POWERUP_STATUS_CHECK;

boolean gDio_bGpoASCEn;
boolean gDio_bGpoASC2En;
/*************************************************************************************************************************
**                                              Local Constant Definition                                           **
*************************************************************************************************************************/




/*************************************************************************************************************************
**                                             Static Local Variables Definition                                       **
*************************************************************************************************************************/




/*************************************************************************************************************************
**                                               Local Function Definition                                            **
*************************************************************************************************************************/

/***********************************************************************************************************************
 *  PwrMng_EnableDFW
 **********************************************************************************************************************/
/*  \details   CPLD DFW signal PS1 and PS2 enable function
 *  \params    void  
 *				
 *  \return    void 
 *  \context     
 *  \reentrant Ture
 *********************************************************************************************************************/
static void PwrMng_EnableDFW_ISC(void)
{
	GTM_TOUTSEL10.B.SEL7 = 2;
	GTM_TOUTSEL9.B.SEL6 = 2;
	
	GTM_ATOM1_CH0_SR1.B.SR1 = 336;
	
	GTM_ATOM1_CH1_SR0.B.SR0 = 373;
	GTM_ATOM1_CH1_SR1.B.SR1 = 709;
}

static void PwrMng_EnableDFW(void)
{
	GTM_TOUTSEL11.B.SEL4 = 2;
	GTM_TOUTSEL11.B.SEL5 = 2;
	GTM_ATOM2_CH6_SR1.B.SR1 = 336;
	GTM_ATOM2_CH7_SR0.B.SR0 = 373;
	GTM_ATOM2_CH7_SR1.B.SR1 = 709;
}
/***********************************************************************************************************************
 *  PwrMng_DisableDFW
 **********************************************************************************************************************/
/*  \details   CPLD DFW signal PS1 and PS2 disable function
 *  \params    void  
 *				
 *  \return    void 
 *  \context     
 *  \reentrant Ture
 *********************************************************************************************************************/
void PwrMng_DisableDFW_ISC(void)
{
	GTM_ATOM1_CH0_SR1.B.SR1 = 0;
	
	GTM_ATOM1_CH1_SR0.B.SR0 = 747;
	GTM_ATOM1_CH1_SR1.B.SR1 = 0;
}
void PwrMng_DisableDFW(void)
{
	GTM_ATOM2_CH6_SR1.B.SR1 = 0;
	GTM_ATOM2_CH7_SR0.B.SR0 = 747;
	GTM_ATOM2_CH7_SR1.B.SR1 = 0;
}

/*************************************************************************************************************************
**                                                   Global Function Definition                                       **
*************************************************************************************************************************/
/***********************************************************************************************************************
 *  PwrMng_Init
 **********************************************************************************************************************/
/*  \details    Power Up Init Function
 *  \params     void
 *  \return     void
 *  \context    1ms Task
 *  \reentrant  void
 *********************************************************************************************************************/
void PwrMng_Init(void)
{
	gPwrMng_bDrvPwrEn = 1;
	Dio_WriteChannel(DioConf_DioChannel_DRV_PWR_ENA_DO, gPwrMng_bDrvPwrEn);		//Disable driver power
	PwrMng_DisableDFW();
	PwrMng_DisableDFW_ISC();
	
    gPwrMng_bBoostEn = 0;
	Dio_WriteChannel(DioConf_DioChannel_BOOST_EN_DO, gPwrMng_bBoostEn); 		//Disable boost circuit
	gPwrMng_emPwrUp30VSt = MCAL30V_FblInit_COMPLETE;
	
	gDio_bGpoASCEn = 0;
	gDio_bGpoASC2En = 0;
	Dio_WriteChannel(DioConf_DioChannel_ASC_EN_DO,gDio_bGpoASCEn);	
	Dio_WriteChannel(DioConf_DioChannel_ASC2_EN_DO,gDio_bGpoASC2En);
		
}




/**********************************************************************************************************************
 *  END OF FILE: BSW_PwrMng.C
 *********************************************************************************************************************/
