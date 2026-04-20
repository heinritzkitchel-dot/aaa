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
/**     \file     BSW_PwrMng.h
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
 *  V1.00.00  2021-09-01       XueHuiyun	       -		power-on and power-off process handling * 												
 *	
 *
  ***********************************************************************************************************************/


#ifndef _BSW_PwrMng_H_
#define _BSW_PwrMng_H_

/*************************************************************************************************************************
**                                            Other Header File Inclusion                                               **
*************************************************************************************************************************/
#include "Std_Types.h"


/*************************************************************************************************************************
**                                           Global Const & Macro Definition                                              **
*************************************************************************************************************************/
//Enumeration of 30V power-on processes
#define MCAL30V_POWERUP_STATUS_0 			0 		// Wait KL30_2 greater than 8.5V
#define MCAL30V_POWERUP_STATUS_1 			1     	// KL30_2>=8.5V more than 20ms and Enable Boost_En_Do
#define MCAL30V_POWERUP_STATUS_CHECK 		2  		// Check VDD30
#define MCAL30V_POWERUP_STATUS_ABNORMAL 	3  		// Boost Abnormal and in 20ms
#define MCAL30V_POWERUP_STATUS_NORMAL 		4 		// Boost Normal and in 20ms
#define MCAL30V_POWERUP_STATUS_COMPLETE 	5 		// Boost Normal or Abnormal more than 20ms
#define MCAL30V_FblInit_COMPLETE 	6 		// Boost Normal or Abnormal more than 20ms

#define MCAL_VDD30_STATUS_INIT              0       //Default status
#define MCAL_VDD30_STATUS_STABLE            1       //VDD30 is stabilished
#define MCAL_VDD30_STATUS_UNSTABLE          2       //VDD30 is not stabilished

#define VDD_CHANNEL_NUM 2
#define VDD30_CHANNEL1  0
#define VDD30_CHANNEL2  1
/*************************************************************************************************************************
**                                         Global Data Typedef And Structure Definition                                **
*************************************************************************************************************************/



/*************************************************************************************************************************
**                                         Global Variable Declaration                                                  **
*************************************************************************************************************************/
extern uint8 gPwrMng_emPwrUp30VSt;
extern uint8 gPwrMng_emVDD30St;
extern uint8 gPwrMng_emPwrUp30V_1_St;
extern uint8 gPwrMng_emPwrUp30V_2_St;
extern uint16 gPwrMng_ui16KL30RdyTm_ms;
extern uint16 gPwrMng_ui16VDD30NormalTm_ms;
extern uint16 gPwrMng_ui16VDD30AbnormalTm_ms;
extern uint16 gPwrMng_ui16VDD30AbnormalDeb;
extern boolean gPwrMng_bBoostEn;
extern boolean gPwrMng_bDrvPwrEn;
extern boolean gPwrMng_bAswDrvDoneReq;
extern boolean gDio_bGpoASCEn;
extern boolean gDio_bGpoASC2En;

/*************************************************************************************************************************
**                                          Global Function Declaration                                                 **
*************************************************************************************************************************/
	
extern void PwrMng_Init(void);

#endif

/***********************************************************************************************************************
 *  END OF FILE: BSW_PwrMng.h
 **********************************************************************************************************************/
 