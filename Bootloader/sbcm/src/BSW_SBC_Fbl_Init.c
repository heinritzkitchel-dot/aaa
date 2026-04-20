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
 /**     \file     BSW_SBC_Bist.c
 *      \brief  
 *
 *      \details  BSW_SBC_Bist is used for ：
 *                - sbc LBIST;
 *				  - SBC ABIST;
 *				  - SBC BIST;	
 *					
 *
 ***********************************************************************************************************************/
 /***********************************************************************************************************************
 *  REVISION HISTORY
 *  ---------------------------------------------------------------------------------------------------------------------
 *  Version      Date           Author         Change Id          Description
 *  ---------------------------------------------------------------------------------------------------------------------
 *   V1.01     2021-9-15       HuiYun Xue         -            First version   
  ***********************************************************************************************************************/



/*************************************************************************************************************************
**                                               Header File Inclusion                                                 **
*************************************************************************************************************************/
#include "Dma.h"
#include "Dio.h"
#include "BSW_SBC_Lib.h"
#include "Std_Types.h"

/*******************************************************************************
**                                macro definitions                           **
*******************************************************************************/

/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/

/**********************************************************************************************/
/**   									SBC_Fbl_Init   **/   
/** 		Make sure update the RegisterAddress of SBC before operate regists.         **/
/**         Otherwise all the address are zero, read/write registers will be failed          **/                           
/**  		read all the relevant registers before bist. If flag set,handle it;
/**  		avoid bist failure due to previous flag ;Clear the relevant registers before  bist    **/                   
/**********************************************************************************************/
void SBC_Fbl_Init(void)   
{
	SBC_UpdateRegisterAddress();
	SBC_WwdSpiService();  //Exit Long Open window time,start close window of 350ms
	SBC_DisableWD();  //Disable watchdog and error pin
	//SBC_GoTONormal(); //Safetypath is executed in normal mode
	//SBC_ClrFault();
	/*SBC enter into programming mode*/
	Dio_WriteChannel(SBC_DIO_MPS_CTRL,SBC_MPS_ENTERIN_PROGRAMMING);

}

