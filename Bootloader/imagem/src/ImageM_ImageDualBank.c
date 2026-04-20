/*********************************************************************************************************************
*
* Description:     
* FileName:        ImageM_ImageDualBank.c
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
GBI81HC          2022/02/15      initial commit
**********************************************************************************************************************/


/*********************************************************************************************************************
* Includes
*********************************************************************************************************************/
#include "ImageM_ImageDualBank.h"
#include "ImageM_UcbPort.h"
/*********************************************************************************************************************
* Local Defines
*********************************************************************************************************************/
#define UCB_OTP0_ORIG   			0xAF404000U		/*UCB32	*/
#define UCB_PROCONTP_OFF			0x1E8U
#define UCB_CONFIRMATION_OFF		0x1F0U
#define UCB_IDX_OFFSET_ADDR			0x10
#define UCB_CONFIRMATIONLx_OFF		8U

#define SCU_STMEM1_SWAP_IDX_TARGET_MASK	0x00F80000U
#define SCU_STMEM1_SWAP_SWAP_CFG_MASK	0x00030000U
#define SCU_STMEM1_SWAP_SWAP_CFG_BIT_OFF	16U
#define SCU_STMEM1_SWAP_IDX_BIT_OFF			20U
#define SCU_STMEM1_FULL_IDX_CODE		0x00F00000U	/*SWAP_DW_IDX is 0x1111B, SWAP_TARGET is 0B */

#define SWAP_ENABLE_CODE    0x00030000U
#define UNLOCK_CODE      	0x43211234U
#define CONFIRMED_CODE   	0x57b5327fU
#define INVALIDATE_CODE		0xFFFFFFFFU

#define UCB_SWAP_ORIG   0xAF402E00U					/*UCB23 */
#define UCB_SWAP_COPY   0xAF403E00U

#define ZEROS           0x00000000U
#define BANK_A_ACTIVE	(uint32)0x55
#define BANK_B_ACTIVE	(uint32)0xAA

/*********************************************************************************************************************
* Local Macros
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Types
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Variables
*********************************************************************************************************************/

/*********************************************************************************************************************
* Local Functions Prototypes
*********************************************************************************************************************/
void ImageM_ImageUpdate_Prv_ConfigureSwap(uint32 Value);		/* PRQA S 3447 */
boolean ImageM_ImageUpdate_Prv_CheckSwapEnable(void);			/* PRQA S 3447 */
/*********************************************************************************************************************
* Local Functions Implementation
*********************************************************************************************************************/
void ImageM_ImageUpdate_Prv_ConfigureSwap(uint32 Value)		/* PRQA S 1505 */
{
	uint32 NextFreeSwapIdx;
	uint32 NextFreeWwapAddr;
	uint32 InvalidatedSwapIdx;
	uint32 InvalidatedSwapAddr;
	uint32 SwapIdx;

	/* If SWAP is off OR a swap config on pos 15 exists evaluating SCU_STMEM1 register	*/
	if((SCU_STMEM1.U & SCU_STMEM1_SWAP_SWAP_CFG_MASK) == 0u || (SCU_STMEM1.U & SCU_STMEM1_SWAP_IDX_TARGET_MASK)== SCU_STMEM1_FULL_IDX_CODE)		/* PRQA S 3397 */
	{
		/*Erase and write initial swap config to _COPY */
	    ImageM_UcbPort_Erase(UCB_SWAP_COPY);	/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(UCB_SWAP_COPY        , Value          , UCB_SWAP_COPY);	/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(UCB_SWAP_COPY + UCB_CONFIRMATIONLx_OFF    , CONFIRMED_CODE, UCB_SWAP_COPY + UCB_CONFIRMATIONLx_OFF);	/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(UCB_SWAP_COPY + UCB_CONFIRMATION_OFF, UNLOCK_CODE   , ZEROS);		/* PRQA S 3200 */
	    /* Erase and write initial swap config to _ORIG	*/
	    ImageM_UcbPort_Erase(UCB_SWAP_ORIG);		/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(UCB_SWAP_ORIG        , Value          , UCB_SWAP_ORIG);		/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(UCB_SWAP_ORIG + UCB_CONFIRMATIONLx_OFF    , CONFIRMED_CODE, UCB_SWAP_ORIG + UCB_CONFIRMATIONLx_OFF);		/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(UCB_SWAP_ORIG + UCB_CONFIRMATION_OFF, UNLOCK_CODE   , ZEROS);		/* PRQA S 3200 */
	}
	/*otherwise, add a new swap entry to next free index */
	else
	{
		// Compute next free index based on SCU_STMEM1 register
		SwapIdx = (SCU_STMEM1.U & SCU_STMEM1_SWAP_IDX_TARGET_MASK) >> SCU_STMEM1_SWAP_IDX_BIT_OFF;
		NextFreeSwapIdx = (SwapIdx + 1) * UCB_IDX_OFFSET_ADDR;		/* PRQA S 1840 */
		NextFreeWwapAddr = UCB_SWAP_COPY + NextFreeSwapIdx;
		InvalidatedSwapIdx = SwapIdx * UCB_IDX_OFFSET_ADDR;			/* PRQA S 1840 */
		InvalidatedSwapAddr = UCB_SWAP_COPY + InvalidatedSwapIdx;
		// Add swap config to UCB_SWAP_COPY
	    ImageM_UcbPort_PageWrite(NextFreeWwapAddr, Value, NextFreeWwapAddr);	/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(NextFreeWwapAddr + UCB_CONFIRMATIONLx_OFF, CONFIRMED_CODE, NextFreeWwapAddr + UCB_CONFIRMATIONLx_OFF);	/* PRQA S 3200 */
		// Invalidate previous CONFIRMATIONL_H 
	    ImageM_UcbPort_PageWrite(InvalidatedSwapAddr + UCB_CONFIRMATIONLx_OFF, INVALIDATE_CODE, INVALIDATE_CODE);			/* PRQA S 3200 */
	    // Add swap config to UCB_SWAP_ORIG
		NextFreeWwapAddr = UCB_SWAP_ORIG + NextFreeSwapIdx;
		InvalidatedSwapAddr = UCB_SWAP_ORIG + InvalidatedSwapIdx;
	    ImageM_UcbPort_PageWrite(NextFreeWwapAddr, Value, NextFreeWwapAddr);	/* PRQA S 3200 */
	    ImageM_UcbPort_PageWrite(NextFreeWwapAddr + UCB_CONFIRMATIONLx_OFF, CONFIRMED_CODE, NextFreeWwapAddr + UCB_CONFIRMATIONLx_OFF);		/* PRQA S 3200 */
		// Invalidate previous CONFIRMATIONL_H 
	    ImageM_UcbPort_PageWrite(InvalidatedSwapAddr + UCB_CONFIRMATIONLx_OFF, INVALIDATE_CODE, INVALIDATE_CODE);		/* PRQA S 3200 */
	}
}

boolean ImageM_ImageUpdate_Prv_CheckSwapEnable(void)		/* PRQA S 1505 */
{
	boolean Ret = TRUE;
	if(!(SCU_STMEM1.U & SCU_STMEM1_SWAP_SWAP_CFG_MASK))		/* PRQA S 4558 */
	{
		Ret  = FALSE;
	}
	return Ret;
}
/*********************************************************************************************************************
* Exported Variables Implementation
*********************************************************************************************************************/

/*********************************************************************************************************************
* Exported Functions Implementation
*********************************************************************************************************************/

/**
 * @brief 
 * 
 * @return uint8 
 */
uint8 ImageM_ImageUpdate_GetActiveBank(void)		/* PRQA S 1505 */
{
	// If Swap is off then enable
	uint8 SwapCfg;
	SwapCfg = (uint8)((SCU_STMEM1.U & SCU_STMEM1_SWAP_SWAP_CFG_MASK) >> SCU_STMEM1_SWAP_SWAP_CFG_BIT_OFF);
	return SwapCfg;
}

void ImageM_ImageUpdate_EnableSwap(void)		/* PRQA S 1505 */
{
	// If Swap is off then enable
	if(!(SCU_STMEM1.U & SCU_STMEM1_SWAP_SWAP_CFG_MASK))		/* PRQA S 4558 */
	{
		ImageM_UcbPort_PageWrite(UCB_OTP0_ORIG + UCB_PROCONTP_OFF, SWAP_ENABLE_CODE, ZEROS);		/* PRQA S 3200 */
	}
}

void ImageM_ImageUpdate_DisableSwap(void)		/* PRQA S 1503 */
{
    ImageM_UcbPort_Erase(UCB_OTP0_ORIG);	/* PRQA S 3200 */
    ImageM_UcbPort_PageWrite(UCB_OTP0_ORIG + UCB_CONFIRMATION_OFF, UNLOCK_CODE, ZEROS);		/* PRQA S 3200 */
}

void ImageM_ImageUpdate_RegisterSwap(void)		/* PRQA S 1503 */
{
	boolean isSwapEnable = TRUE;
	uint8 SwapCfg;
	isSwapEnable = ImageM_ImageUpdate_Prv_CheckSwapEnable();
	if(!isSwapEnable)		/* PRQA S 4558 */
	{
		ImageM_ImageUpdate_EnableSwap();
	}
	SwapCfg = ImageM_ImageUpdate_GetActiveBank();
	switch (SwapCfg)
	{
		case (uint8)0U:
			// Coming from SWAP disabled state - the function 'enable_swap()' enables SWAP and SWAP becomes active after the next SystemReset.
			// This case installs a initial SWAP configuration to prevent the device from getting locked.
			ImageM_ImageUpdate_Prv_ConfigureSwap(BANK_A_ACTIVE);
			break;
		case (uint8)1U: // In case group of A-Banks are installed by SSW, config B-Banks to become active after next system reset.
			ImageM_ImageUpdate_Prv_ConfigureSwap(BANK_B_ACTIVE);
			break;
		case (uint8)2U: // In case group of B banks are installed by SSW, config A-Banks to become active after next system reset.
			ImageM_ImageUpdate_Prv_ConfigureSwap(BANK_A_ACTIVE);
			break;
		default:
			break;		
	}
}

void ImageM_ImageUpdate_InitializeSwap(void)
{
	boolean isSwapEnable = TRUE;
	uint8 SwapCfg;
	isSwapEnable = ImageM_ImageUpdate_Prv_CheckSwapEnable();
	if(!isSwapEnable)				/* PRQA S 4558 */
	{
		ImageM_ImageUpdate_EnableSwap();
	}
	SwapCfg = ImageM_ImageUpdate_GetActiveBank();
	switch (SwapCfg)
	{
		case (uint8)0U:
			// Coming from SWAP disabled state - the function 'enable_swap()' enables SWAP and SWAP becomes active after the next SystemReset.
			// This case installs a initial SWAP configuration to prevent the device from getting locked.
			ImageM_ImageUpdate_Prv_ConfigureSwap(BANK_A_ACTIVE);
			break;
		default:
			break;
	}
}


