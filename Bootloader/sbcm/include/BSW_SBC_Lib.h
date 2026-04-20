/********************************************************************************************************************
| File Name:   BSW_SBC_Lib.h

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


#ifndef BSW_SBC_LIB_H_
#define BSW_SBC_LIB_H_

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "IfxStm_reg.h"
#include "Platform_Types.h"
#include "IfxPort_regdef.h"
#include "Dio_Cfg.h"
#include "Std_Types.h"
#include "Spi_Cfg.h"
#include "Spi.h"
#include "IfxPort_reg.h"
/*******************************************************************************
**                                macro definitions                           **
*******************************************************************************/
#define _SBC_DEBUG_  (STD_ON)
/* Px_OMC bits for WDI: */
#define SBC_OMCR_BASE_P           (16U)

#define SBC_CLEAR_STATREG_VALUE   (0xFFU)   //state register write 1 to clear the flag

#define SBC_TIMER_STM       STM0_TIM0.U
#define SBC_TIMER_STM_TICK  0.01F   //fSTM=100MHz 0.01us

//MPS Macro definition
#define SBC_DIO_MPS_CTRL DioConf_DioChannel_SBC_MPS_DO
#define SBC_MPS_ENTERIN_PROGRAMMING 0U
#define SBC_MPS_EXIT_PROGRAMMING 1U

//SPI Macro definition
#define SBC_SPI_CHANNEL SpiConf_SpiChannel_SpiChannel_SBC
#define SBC_SPI_SEQUENCE SpiConf_SpiSequence_SpiSequence_SBC

#define TLF3554_CFG_PARITY_ENABLE (SBC_MACRO_DISABLE)  //Parity is check in SPI configuration,there is no need to realize in code

#define SBC_WRITE_CMD    ((uint16)0x4000U)    //bit14 is command bit(write:1,read:0)

#define SBC_READCMD_MSK  ((uint16)0x3F00U)    //Read command only need address,make sure data is zero  

/*SBC device state */
#define SBC_DEVSTAT_NONE    ((uint8) 0x0U) 
#define SBC_DEVSTAT_INIT    ((uint8) 0x1U)
#define SBC_DEVSTAT_NORMAL  ((uint8) 0x2U)
#define SBC_DEVSTAT_SLEEP   ((uint8) 0x3U)
#define SBC_DEVSTAT_STANDBY ((uint8) 0x4U)
#define SBC_DEVSTAT_WAKE    ((uint8) 0x5U)

/* Byte sequence to be written to PROTCFG register to unlock the TLF: */
#define SBC_UNLOCK_SEQU0          	((uint8) 0xABU)
#define	SBC_UNLOCK_SEQU1          	((uint8) 0xEFU)
#define SBC_UNLOCK_SEQU2          	((uint8) 0x56U)
#define SBC_UNLOCK_SEQU3         	((uint8) 0x12U)

/* Byte sequence to be written to PROTCFG register to lock the TLF: */
#define SBC_LOCK_SEQU0				((uint8) 0xDFU)
#define SBC_LOCK_SEQU1				((uint8) 0x34U)
#define SBC_LOCK_SEQU2				((uint8) 0xBEU)
#define SBC_LOCK_SEQU3            	((uint8) 0xCAU)

#define SBC_NO_ERROR  ((uint8) 0x0U)
#define SBC_ERROR  ((uint8) 0x1U)

#define SBC_PROTSTAT_KEY_VALID  ((uint8) 0x1U)
#define SBC_PROTSTAT_KEY_INVALID  ((uint8) 0x0U)
#define SBC_PROTSTAT_LOCK   ((uint8) 0x1U)
#define SBC_PROTSTAT_UNLOCK ((uint8) 0x0U)

#define SBC_DELAY_50US		    (1250U)      //53.8us(Test in lauterbach result)
#define SBC_DELAY_100US	    (2500U)      //107.2us(Test in lauterbach result)
#define SBC_DELAY_150US	    (3750U)      //160us(Test in lauterbach result)
#define SBC_DELAY_200US	    (5000U)      //214us(Test in lauterbach result)
#define SBC_DELAY_300US	    (7500U)      //321.4us(Test in lauterbach result)
#define SBC_DELAY_400US	    (10000U)      //429us(Test in lauterbach result)
#define SBC_DELAY_500US	    (12500U)     //545.7us(Test in lauterbach result)
#define SBC_DELAY_1MS		    (25000U)     //1.09ms(Test in lauterbach result)
#define SBC_DELAY_2MS		    (50000U)     //2.24ms(Test in lauterbach result)
#define SBC_DELAY_2MS5		    (62500U)  
#define SBC_DELAY_3MS		    (75000U)     //3.34ms(Test in lauterbach result)
#define SBC_DELAY_4MS		    (100000U)     //4.4ms(Test in lauterbach result)
#define SBC_DELAY_5MS		    (125000U)     //5.25ms(Test in lauterbach result)
#define SBC_DELAY_10MS		    (250000U)    //10.00ms(Test in lauterbach result)
#define SBC_DELAY_20MS		    (500000U) 

#define SBC_DELAY_600MS		    (15000000U) 

#define SBC_INTERRUPT_HAPPENED   (0x1)
#define SBC_INTERRUPT_NOHAPPENED (0x0)

#define SBC_FAULT_OCCURED       (0x1)
#define SBC_FAULT_NOOCCURED     (0x0)

#define FWDFEEDOG_RSP				((uint8) 0x01U)

/* SBC register addresses: */
#define TLF_REG_DEVCFG0                  ( (uint8)0x00U )
#define TLF_REG_DEVCFG1                  ( (uint8)0x01U )
#define TLF_REG_DEVCFG2                  ( (uint8)0x02U )
#define TLF_REG_PROTCFG                  ( (uint8)0x03U )
#define TLF_REG_SYSPCFG0                 ( (uint8)0x04U )
#define TLF_REG_SYSPCFG1                 ( (uint8)0x05U )
#define TLF_REG_WDCFG0                   ( (uint8)0x06U )
#define TLF_REG_WDCFG1                   ( (uint8)0x07U )
#define TLF_REG_FWDCFG                   ( (uint8)0x08U )
#define TLF_REG_WWDCFG0                  ( (uint8)0x09U )
#define TLF_REG_WWDCFG1                  ( (uint8)0x0AU )
#define TLF_REG_RSYSPCFG0                ( (uint8)0x0BU )
#define TLF_REG_RSYSPCFG1                ( (uint8)0x0CU )
#define TLF_REG_RWDCFG0                  ( (uint8)0x0DU )
#define TLF_REG_RWDCFG1                  ( (uint8)0x0EU )
#define TLF_REG_RFWDCFG                  ( (uint8)0x0FU )
#define TLF_REG_RWWDCFG0                 ( (uint8)0x10U )
#define TLF_REG_RWWDCFG1                 ( (uint8)0x11U )
#define TLF_REG_WKTIMCFG0                ( (uint8)0x12U )
#define TLF_REG_WKTIMCFG1                ( (uint8)0x13U )
#define TLF_REG_WKTIMCFG2                ( (uint8)0x14U )
#define TLF_REG_DEVCTRL                  ( (uint8)0x15U )
#define TLF_REG_DEVCTRLN                 ( (uint8)0x16U )
#define TLF_REG_WWDSCMD                  ( (uint8)0x17U )
#define TLF_REG_FWDRSP                   ( (uint8)0x18U )
#define TLF_REG_FWDRSPSYNC               ( (uint8)0x19U )
#define TLF_REG_SYSFAIL                  ( (uint8)0x1AU )
#define TLF_REG_INITERR                  ( (uint8)0x1BU )
#define TLF_REG_IF                       ( (uint8)0x1CU )
#define TLF_REG_SYSSF                    ( (uint8)0x1DU )
#define TLF_REG_WKSF                     ( (uint8)0x1EU )
#define TLF_REG_SPISF                    ( (uint8)0x1FU )
#define TLF_REG_MONSF0                   ( (uint8)0x20U )
#define TLF_REG_MONSF1                   ( (uint8)0x21U )
#define TLF_REG_MONSF2                   ( (uint8)0x22U )
#define TLF_REG_MONSF3                   ( (uint8)0x23U )
#define TLF_REG_OTFAIL                   ( (uint8)0x24U )
#define TLF_REG_OTWRNSF                  ( (uint8)0x25U )
#define TLF_REG_VMONSTAT                 ( (uint8)0x26U )
#define TLF_REG_DEVSTAT                  ( (uint8)0x27U )
#define TLF_REG_PROTSTAT                 ( (uint8)0x28U )
#define TLF_REG_WWDSTAT                  ( (uint8)0x29U )
#define TLF_REG_FWDSTAT0                 ( (uint8)0x2AU )
#define TLF_REG_FWDSTAT1                 ( (uint8)0x2BU )
#define TLF_REG_ABIST_CTRL0              ( (uint8)0x2CU )
#define TLF_REG_ABIST_CTRL1              ( (uint8)0x2DU )
#define TLF_REG_ABIST_SELECT0            ( (uint8)0x2EU )
#define TLF_REG_ABIST_SELECT1            ( (uint8)0x2FU )
#define TLF_REG_ABIST_SELECT2            ( (uint8)0x30U )
#define TLF_REG_BCK_FREQ_CHANGE          ( (uint8)0x31U )
#define TLF_REG_BCK_FRE_SPREAD           ( (uint8)0x32U )
#define TLF_REG_BCK_MAIN_CTRL            ( (uint8)0x33U )
#define TLF_REG_GTM                      ( (uint8)0x3FU )

/* SBC register reset value */
#define TLF_DEVCFG0_RSTVAL                  ( (uint8)0x08U )
#define TLF_DEVCFG1_RSTVAL                  ( (uint8)0x06U )
#define TLF_DEVCFG2_RSTVAL                  ( (uint8)0x00U )
#define TLF_PROTCFG_RSTVAL                  ( (uint8)0x00U )
#define TLF_SYSPCFG0_RSTVAL                 ( (uint8)0x01U )
#define TLF_SYSPCFG1_RSTVAL                 ( (uint8)0x00U )
#define TLF_WDCFG0_RSTVAL                   ( (uint8)0x9BU )
#define TLF_WDCFG1_RSTVAL                   ( (uint8)0x09U )
#define TLF_FWDCFG_RSTVAL                   ( (uint8)0x0BU )
#define TLF_WWDCFG0_RSTVAL                  ( (uint8)0x06U )
#define TLF_WWDCFG1_RSTVAL                  ( (uint8)0x0BU )
#define TLF_RSYSPCFG0_RSTVAL                ( (uint8)0x01U )
#define TLF_RSYSPCFG1_RSTVAL                ( (uint8)0x00U )
#define TLF_RWDCFG0_RSTVAL                  ( (uint8)0x9BU )
#define TLF_RWDCFG1_RSTVAL                  ( (uint8)0x09U )
#define TLF_RFWDCFG_RSTVAL                  ( (uint8)0x0BU )
#define TLF_RWWDCFG0_RSTVAL                 ( (uint8)0x06U )
#define TLF_RWWDCFG1_RSTVAL                 ( (uint8)0x09U )
#define TLF_WKTIMCFG0_RSTVAL                ( (uint8)0x00U )
#define TLF_WKTIMCFG1_RSTVAL                ( (uint8)0x00U )
#define TLF_WKTIMCFG2_RSTVAL                ( (uint8)0x00U )
#define TLF_DEVCTRL_RSTVAL                  ( (uint8)0x00U )
#define TLF_DEVCTRLN_RSTVAL                 ( (uint8)0x00U )
#define TLF_WWDSCMD_RSTVAL                  ( (uint8)0x00U )
#define TLF_FWDRSP_RSTVAL                   ( (uint8)0x00U )
#define TLF_FWDRSPSYNC_RSTVAL               ( (uint8)0x00U )
#define TLF_SYSFAIL_RSTVAL                  ( (uint8)0x00U )
#define TLF_INITERR_RSTVAL                  ( (uint8)0x00U )
#define TLF_IF_RSTVAL                       ( (uint8)0x00U )
#define TLF_SYSSF_RSTVAL                    ( (uint8)0x00U )
#define TLF_WKSF_RSTVAL                     ( (uint8)0x00U )
#define TLF_SPISF_RSTVAL                    ( (uint8)0x00U )
#define TLF_MONSF0_RSTVAL                   ( (uint8)0x00U )
#define TLF_MONSF1_RSTVAL                   ( (uint8)0x00U )
#define TLF_MONSF2_RSTVAL                   ( (uint8)0x00U )
#define TLF_MONSF3_RSTVAL                   ( (uint8)0x00U )
#define TLF_OTFAIL_RSTVAL                   ( (uint8)0x00U )
#define TLF_OTWRNSF_RSTVAL                  ( (uint8)0x00U )
#define TLF_VMONSTAT_RSTVAL                 ( (uint8)0x00U )
#define TLF_DEVSTAT_RSTVAL                  ( (uint8)0x00U )
#define TLF_PROTSTAT_RSTVAL                 ( (uint8)0x01U )
#define TLF_WWDSTAT_RSTVAL                  ( (uint8)0x00U )
#define TLF_FWDSTAT0_RSTVAL                 ( (uint8)0x30U )
#define TLF_FWDSTAT1_RSTVAL                 ( (uint8)0x00U )
#define TLF_ABIST_CTRL0_RSTVAL              ( (uint8)0x00U )
#define TLF_ABIST_CTRL1_RSTVAL              ( (uint8)0x00U )
#define TLF_ABIST_SELECT0_RSTVAL            ( (uint8)0x00U )
#define TLF_ABIST_SELECT1_RSTVAL            ( (uint8)0x00U )
#define TLF_ABIST_SELECT2_RSTVAL            ( (uint8)0x00U )
#define TLF_BCK_FREQ_CHANGE_RSTVAL          ( (uint8)0x00U )
#define TLF_BCK_FRE_SPREAD_RSTVAL           ( (uint8)0x00U )
#define TLF_BCK_MAIN_CTRL_RSTVAL            ( (uint8)0x00U )
#define TLF_GTM_RSTVAL                      ( (uint8)0x02U )

#define SBC_SS1_PIN ((&MODULE_P33)->IN.B.P9)
//#define SBC_SS1_PIN gDio_b35584SS1
#define SBC_SS2_PIN MODULE_P22

#define SBC_MACRO_ENABLE    (1U)
#define SBC_MACRO_DISABLE   (0U)

/* Wakeup timer function enable */
#define SBC_WAKEUPTIMER_FUNCEN SBC_MACRO_DISABLE    //BMS need to enable this function ,iMCU do not need it

#define SBC_MPS_EXIST    0x1
#define SBC_MPS_NOTEXIST 0x0
#define SBC_PROGRAMMING_MPS SBC_MPS_EXIST    //iMCU:SBC can enter into programming by MPS,BMS can't

/* Wakeup timer cycle period */
#define SBC_DEVCFG0_WKTIMCYC_10US (0U) 
#define SBC_DEVCFG0_WKTIMCYC_10MS (1U) 

/* Transition delay into low power states */
#define SBC_DEVCFG0_TRDEL_100US (0U) 
#define SBC_DEVCFG0_TRDEL_200US (1U) 
#define SBC_DEVCFG0_TRDEL_300US (2U) 
#define SBC_DEVCFG0_TRDEL_400US (3U) 
#define SBC_DEVCFG0_TRDEL_500US (4U) 
#define SBC_DEVCFG0_TRDEL_600US (5U) 
#define SBC_DEVCFG0_TRDEL_700US (6U) 
#define SBC_DEVCFG0_TRDEL_800US (7U) 
#define SBC_DEVCFG0_TRDEL_900US (8U) 
#define SBC_DEVCFG0_TRDEL_1000US (9U) 
#define SBC_DEVCFG0_TRDEL_1100US (10U) 
#define SBC_DEVCFG0_TRDEL_1200US (11U) 
#define SBC_DEVCFG0_TRDEL_1300US (12U) 
#define SBC_DEVCFG0_TRDEL_1400US (13U) 
#define SBC_DEVCFG0_TRDEL_1500US (14U) 
#define SBC_DEVCFG0_TRDEL_1600US (15U) 

/* Reset release delay time */
#define SBC_DEVCFG1_RESDEL_200US (0U) 
#define SBC_DEVCFG1_RESDEL_400US (1U) 
#define SBC_DEVCFG1_RESDEL_800US (2U) 
#define SBC_DEVCFG1_RESDEL_1MS   (3U) 
#define SBC_DEVCFG1_RESDEL_2MS   (4U) 
#define SBC_DEVCFG1_RESDEL_4MS   (5U) 
#define SBC_DEVCFG1_RESDEL_10MS  (6U) 
#define SBC_DEVCFG1_RESDEL_15MS  (7U)

/* QUC current monitoring threshold value */
#define SBC_DEVCFG2_CTHR_10MA    (0U) 
#define SBC_DEVCFG2_CTHR_30MA    (1U) 
#define SBC_DEVCFG2_CTHR_60MA    (2U) 
#define SBC_DEVCFG2_CTHR_100MA   (3U) 

/* External synchronization output phase */
#define SBC_DEVCFG2_ESYNPHA_NOSHFT     (0U) 
#define SBC_DEVCFG2_ESYNPHA_180SHFT    (1U) 

/*SBC watchdog cycle tick*/
#define SBC_WDCYCTICK_100US   (0U) 
#define SBC_WDCYCTICK_1MS     (1U)

/*SBC watchdog window time*/
#define SBC_WDTIME_50WDCYC     (0U)
#define SBC_WDTIME_100WDCYC    (1U)
#define SBC_WDTIME_150WDCYC    (2U)
#define SBC_WDTIME_200WDCYC    (3U)
#define SBC_WDTIME_250WDCYC    (4U)
#define SBC_WDTIME_300WDCYC    (5U)
#define SBC_WDTIME_350WDCYC    (6U)
#define SBC_WDTIME_400WDCYC    (7U)
#define SBC_WDTIME_450WDCYC    (8U)
#define SBC_WDTIME_500WDCYC    (9U)
#define SBC_WDTIME_550WDCYC    (10U)
#define SBC_WDTIME_600WDCYC    (11U)
#define SBC_WDTIME_650WDCYC    (12U)
#define SBC_WDTIME_700WDCYC    (13U)
#define SBC_WDTIME_750WDCYC    (14U)
#define SBC_WDTIME_800WDCYC    (15U)
#define SBC_WDTIME_850WDCYC    (16U)
#define SBC_WDTIME_900WDCYC    (17U)
#define SBC_WDTIME_950WDCYC    (18U)
#define SBC_WDTIME_1000WDCYC   (19U)
#define SBC_WDTIME_1050WDCYC   (20U)
#define SBC_WDTIME_1100WDCYC   (21U)
#define SBC_WDTIME_1150WDCYC   (22U)
#define SBC_WDTIME_1200WDCYC   (23U)
#define SBC_WDTIME_1250WDCYC   (24U)
#define SBC_WDTIME_1300WDCYC   (25U)
#define SBC_WDTIME_1350WDCYC   (260U)
#define SBC_WDTIME_1400WDCYC   (27U)
#define SBC_WDTIME_1450WDCYC   (28U)
#define SBC_WDTIME_1500WDCYC   (29U)
#define SBC_WDTIME_1550WDCYC   (30U)
#define SBC_WDTIME_1600WDCYC   (31U)

/*SBC Error pin recovery time*/
#define SBC_ERRPIN_RECOVERY_1MS      (0U) 
#define SBC_ERRPIN_RECOVERY_2MS5     (1U)
#define SBC_ERRPIN_RECOVERY_5MS      (2U)
#define SBC_ERRPIN_RECOVERY_10MS     (3U)

/*SBC SS2 Delay time(from NORMAL to INIT,WAKE and SLEEP state)*/
#define SBC_SS2DEL_NODEL      (0U) 
#define SBC_SS2DEL_10MS       (1U)
#define SBC_SS2DEL_50MS       (2U)
#define SBC_SS2DEL_100MS      (3U)
#define SBC_SS2DEL_250MS      (4U)

/*SBC window watchdog trig*/
#define SBC_WWDTRIG_WDI   (0U) 
#define SBC_WWDTRIG_SPI   (1U)

#define SBC_MAX_SEED_NUMBER	(16U)
#define SBC_MAXNBR_SEED     (16u)         /* max. number of supported seed values */
#define SBC_SEED_NOTVALID   (255u)        /* seed not valid/not available */
#define SWDG_EXT_TLF_WDG_ONLY

/*******************************************************************************
**                     			Typedef Definition                            **
*******************************************************************************/
typedef enum SBCWdgMode
{
	 TLF_WM_FWD = 0,        /* Use functional watchdog */

	 TLF_WM_FWD_WWD_SPI, 	/* Use functional watchdog & window watchdog with SPI trig */
	 
	 TLF_WM_FWD_WWD_WDI, 	/* Use functional watchdog & window watchdog with WDI trig */

	 TLF_WM_WWD_WDI,     	/* Use window watchdog with triggering via WDI pin */

	 TLF_WM_WWD_SPI    		/* Use window watchdog with SPI triggering*/

}e_SBCWdgMode;


typedef enum SBCTaskResult
{
	TLFWDG_TASKSUCESS = 0,

	TLFWDG_TASKFAILED,

	TLFWDG_ACCEPTED
}e_SBCTaskResult;


typedef enum SBCTaskState
{
	TLFWDG_TASKILDE = 0,

	TLFWDG_TASKPREINIT,

	TLFWDG_TASKINIT,

	TLFWDG_TASKSERVICE,

	TLFWDG_TASKDIAGINFO,

	TLFWDG_TASKSET_STANDBY,
	
	TLFWDG_TASKSET_SLEEP,
	
	TLFWDG_TASKSET_WAKE
}e_SBCTaskState;


typedef enum TlfWdgDeviceState
{
	SBC_UNKOWN_STATE = 0,

	SBC_INIT_STATE,		 /*SBC initialized*/

	SBC_NORMAL_STATE,		/*SBC in normal state */

	SBC_SLEEP_STATE,		/*SBC in Sleep state*/

	SBC_STANDBY_STATE,		/*SBC in STANDBY state */

	SBC_WAKE_STATE			/*SBC in WAKE state */
	
}e_TlfWdgDeviceState;

typedef enum TlfStateRegisters
{
	SBC_STATE_REG_SYSFAIL = 0,
	SBC_STATE_REG_INITERR,		
	SBC_STATE_REG_IF,		
	SBC_STATE_REG_SYSSF,		
	SBC_STATE_REG_WKSF,		
	SBC_STATE_REG_SPISF,
	SBC_STATE_REG_MONSF0,
	SBC_STATE_REG_MONSF1,
	SBC_STATE_REG_MONSF2,
	SBC_STATE_REG_MONSF3,
	SBC_STATE_REG_OTFAIL,
	SBC_STATE_REG_OTWRNSF,
	SBC_STATE_REG_VMONSTAT,
	SBC_STATE_REG_DEVSTAT,
	SBC_STATE_REG_PROTSTAT,
	SBC_STATE_REG_WWDSTAT,
	SBC_STATE_REG_FWDSTAT0,
	SBC_STATE_REG_FWDSTAT1		
}e_TlfStateRegisters;

typedef enum TlfErrorCode
{
	SBC_ERRORCODE_NOERROR = 0,
	SBC_ERRORCODE_SPIREADSETEBERROR,		
	SBC_ERRORCODE_SPIREADTRANSERROR,		
	SBC_ERRORCODE_SPIWRITESETEBERROR,		
	SBC_ERRORCODE_SPIWRITETRANSERROR,		
	SBC_ERRORCODE_SPIWRITENOTEQUAL,
	SBC_ERRORCODE_LOCK_SPISFLOCKFAILED,
	SBC_ERRORCODE_LOCK_PROTSTATLOCKFAILED,
	SBC_ERRORCODE_LOCK_KEYINVALID,
	SBC_ERRORCODE_UNLOCK_SPISFLOCKFAILED,
	SBC_ERRORCODE_UNLOCK_PROTSTATLOCKFAILED,
	SBC_ERRORCODE_UNLOCK_KEYINVALID
}e_TlfErrorCode;


/*SBC configuration registers should be initialed in initial task*/
typedef struct SBCExtWdg_AllConfigRegDataType
{
	/*SBC global registers, total 3*/
	uint8											RegVlaue_Devcfg0;
	uint8											RegVlaue_Devcfg1;
	uint8											RegVlaue_Devcfg2;

	/*SBC Protected regesters,total 7*/
	uint8											RegVlaue_Syscfg0;

	uint8											RegVlaue_Syscfg1;

	uint8											RegVlaue_Wdcfg0;

	uint8											RegVlaue_Wdcfg1;

	uint8											RegVlaue_Fwdcfg;

	uint8											RegVlaue_Wwdcfg0;
	uint8											RegVlaue_Wwdcfg1;
	/*SBC Wake timer configuration registers*/
	uint8											RegVlaue_Wktimcfg0;
	uint8											RegVlaue_Wktimcfg1;
	uint8											RegVlaue_Wktimcfg2;
	/*SBC Device control Register,these 2 register need to be inverted*/
	uint8											RegVlaue_Devctrl;
	uint8											RegVlaue_Devctrln;
	/*SBC ABIST Registers*/
	uint8											RegVlaue_Abist_Ctrl0;

	uint8											RegVlaue_Abist_Ctrl1;

	uint8											RegVlaue_Abist_Select0;

	uint8											RegVlaue_Abist_Select1;

	uint8											RegVlaue_Abist_Select2;


}st_SBCExtWdg_AllConfigRegDataType;


typedef struct SBCExtWdg_ConfigDataType
{
	e_SBCWdgMode								WdgMode;
	
	boolean                                         FwdEnInSleep;                                         

	uint8                                 			HeartbeatBase;

	uint8                                 			OpenWindowHeartbeat;

	uint8                                 			CloseWindowHeartbeat;

	uint8                                 			FwdHeartbeat;

	uint8                                 			WdgErrorThreshold;

	volatile Ifx_P*                      			WdiPort; /* Pointer to WDI GPIO port */

	uint8       									WdiPin; /* WDI port pin index (0..15) */
	
	boolean                                         LdoStdbyEn;

	uint8                                           ErrPinSS2Delay;

	boolean                                         ErrPinMonEnInSleep;

	boolean                                         ErrPinMonEn;

	boolean                                         ErrPinRecvEn;

	uint8                                           ErrPinRecvTime;

	uint8                                           TransToLowPwrDelay;

	uint8                                           ResetRlsDelay;

	boolean                                         QucCurrentMonEn;

	uint8                                           QucCurrentMonThrld;

	uint32											SignatureXorMask[SBC_MAX_SEED_NUMBER];

}st_SBCExtWdg_ConfigDataType;


typedef struct SBCExtWdg_DataType
{
  const st_SBCExtWdg_ConfigDataType* 			ConfigPtr;  /* Used configuration */

  uint16                                            TxData;

  uint16                                            RxData;

  e_TlfWdgDeviceState             					DeviceState;   /*current TLF  state*/

  uint8                                             LastSeed;   /* Latest seed value */

  uint8                                             LastWwdScmd;   /* Last WWD service cmd register value */

  uint8                           					WwdErrCtr;   /*Error counter value of WWD*/

   uint8                           					FwdErrCtr;   /*Error counter value of FWD*/

  /* Current asynchronous job and result: */
  e_SBCTaskState                       		TaskState;

  e_SBCTaskResult								TaskResult;

  /* Flag to indicate that the WDI pin reset is still pending: */
  boolean                         					WdiRestoreFlag;
} st_SBCExtWdg_DataType;

typedef uint16 SBCTaskResult;
typedef uint8 TLF_UReg_8Bit;
typedef uint16 TLF_UReg_16Bit;


//DEVCFG0
typedef struct _Ifx_SBC_DEVCFG0_Bits
{
	TLF_UReg_8Bit TRDEL:4;             //Transition delay into low power states(step of 100us)
	TLF_UReg_8Bit nu:2;
	TLF_UReg_8Bit WKTIMCYC:1;          //Wake timer cycle period(0:10us,1:10ms)
	TLF_UReg_8Bit WKTIMEN:1;	       //Wake timer enable
} Ifx_SBC_DEVCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_DEVCFG0_Bits B;
}Ifx_SBC_DEVCFG0_WithOutAddress;

typedef struct _Ifx_SBC_DEVCFG0
{
	Ifx_SBC_DEVCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_DEVCFG0_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_DEVCFG0_Struct B;
}Ifx_SBC_DEVCFG0;

//DEVCFG1
typedef struct _Ifx_SBC_DEVCFG1_Bits
{
	TLF_UReg_8Bit RESDEL:3;             //Reset release delay time(0:200us,1:400us,2:800us,3:1ms,4:2ms,5:4ms,6:10ms,7:15ms)
	TLF_UReg_8Bit nu:5;
} Ifx_SBC_DEVCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_DEVCFG1_Bits B;
}Ifx_SBC_DEVCFG1_WithOutAddress;

typedef struct _Ifx_SBC_DEVCFG1
{
	Ifx_SBC_DEVCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_DEVCFG1_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_DEVCFG1_Struct B;
}Ifx_SBC_DEVCFG1;

//DEVCFG2
typedef struct _Ifx_SBC_DEVCFG2_Bits
{
	TLF_UReg_8Bit ESYNEN:1;   //Synchronization output for external switchmode regulator enable	
	TLF_UReg_8Bit ESYNPHA:1;  //External synchronization output phase
	TLF_UReg_8Bit CTHR:2;     //QUC current monitoring threshold value
	TLF_UReg_8Bit CMONEN:1;   //QUC current monitor enable for transition to a low power state
	TLF_UReg_8Bit FRE:1;      //Step-down converter frequency selection status
	TLF_UReg_8Bit STU:1;      //Step-up converter enable status
	TLF_UReg_8Bit EVCEN:1;    //External core supply enable status
} Ifx_SBC_DEVCFG2_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_DEVCFG2_Bits B;
}Ifx_SBC_DEVCFG2_WithOutAddress;

typedef struct _Ifx_SBC_DEVCFG2
{
	Ifx_SBC_DEVCFG2_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_DEVCFG2_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_DEVCFG2_Struct B;
}Ifx_SBC_DEVCFG2;

//PROTCFG
typedef struct _Ifx_SBC_PROTCFG_Bits
{
	TLF_UReg_8Bit KEY:8;     //Protection key(Unlock: write 32-bit sequence of 4 consecutive bytes(1: 0xAB 2:0xEF 3:0x56 4:0x12) to unlock access to protected registers.
                              //Lock: write 32-bit sequence of 4 consecutive bytes(1: 0xDF 2:0x34 3:0xBE 4:0xCA) to lock access to protected registers. All configured values are applied to SSC and WD module after the lock.)            
} Ifx_SBC_PROTCFG_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_PROTCFG_Bits B;
}Ifx_SBC_PROTCFG_WithOutAddress;

typedef struct _Ifx_SBC_PROTCFG
{
	Ifx_SBC_PROTCFG_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_PROTCFG_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_PROTCFG_Struct B;
}Ifx_SBC_PROTCFG;

//SYSPCFG0
typedef struct _Ifx_SBC_SYSPCFG0_Bits
{
	TLF_UReg_8Bit STBYEN:1;  //Request standby regulator QST enable
	TLF_UReg_8Bit nu:7;
} Ifx_SBC_SYSPCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_SYSPCFG0_Bits B;
}Ifx_SBC_SYSPCFG0_WithOutAddress;

typedef struct _Ifx_SBC_SYSPCFG0
{
	Ifx_SBC_SYSPCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_SYSPCFG0_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_SYSPCFG0_Struct B;
}Ifx_SBC_SYSPCFG0;

//SYSPCFG1
typedef struct _Ifx_SBC_SYSPCFG1_Bits
{
	TLF_UReg_8Bit ERRREC:2;    //Request ERR pin monitor recovery time(0:1ms,1:2.5ms,2:5ms,3:10ms)
	TLF_UReg_8Bit ERRRECEN:1;  //Request ERR pin monitor recovery enable
	TLF_UReg_8Bit ERREN:1;     //Request ERR pin monitor enable
	TLF_UReg_8Bit ERRSLPEN:1;  //Request ERR pin monitor functionality enable while the system is in SLEEP
	TLF_UReg_8Bit SS2DEL:3;    //Request safe state 2 delay(0:no delay,1:10ms,2:50ms,3:100ms,4:250ms)
} Ifx_SBC_SYSPCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_SYSPCFG1_Bits B;
}Ifx_SBC_SYSPCFG1_WithOutAddress;

typedef struct _Ifx_SBC_SYSPCFG1
{
	Ifx_SBC_SYSPCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_SYSPCFG1_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_SYSPCFG1_Struct B;
}Ifx_SBC_SYSPCFG1;

//WDCFG0
typedef struct _Ifx_SBC_WDCFG0_Bits
{
	TLF_UReg_8Bit WDCYC:1;   //Request watchdog cycle time(0:0.1ms tick period,1:1ms tick period)
	TLF_UReg_8Bit WWDTSEL:1; //Request window watchdog trigger selection(0:External WDI,1:SPI write to WWDSCMD register)
	TLF_UReg_8Bit FWDEN:1;   //Request functional watchdog enable
	TLF_UReg_8Bit WWDEN:1;   //Request window watchdog enable
	TLF_UReg_8Bit WWDETHR:4; //Request window watchdog error threshold
} Ifx_SBC_WDCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WDCFG0_Bits B;
}Ifx_SBC_WDCFG0_WithOutAddress;

typedef struct _Ifx_SBC_WDCFG0
{
	Ifx_SBC_WDCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WDCFG0_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WDCFG0_Struct B;
}Ifx_SBC_WDCFG0;

//WDCFG1
typedef struct _Ifx_SBC_WDCFG1_Bits
{
	TLF_UReg_8Bit FWDETHR:4; //Request functional watchdog error threshold
	TLF_UReg_8Bit WDSLPEN:1; //Request watchdog functionality enable while the device is in SLEEP
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_WDCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WDCFG1_Bits B;
}Ifx_SBC_WDCFG1_WithOutAddress;

typedef struct _Ifx_SBC_WDCFG1
{
	Ifx_SBC_WDCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WDCFG1_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WDCFG1_Struct B;
}Ifx_SBC_WDCFG1;

//FWDCFG
typedef struct _Ifx_SBC_FWDCFG_Bits
{
	TLF_UReg_8Bit WDHBTP:5;  //Request functional watchdog heartbeat timer period(multiple of 50 watchdog cycles,0:50 wd cycles,1:100 wd cycles...)
	TLF_UReg_8Bit nu:3;	
} Ifx_SBC_FWDCFG_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_FWDCFG_Bits B;
}Ifx_SBC_FWDCFG_WithOutAddress;

typedef struct _Ifx_SBC_FWDCFG
{
	Ifx_SBC_FWDCFG_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_FWDCFG_Struct;	

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_FWDCFG_Struct B;
}Ifx_SBC_FWDCFG;

//WWDCFG0
typedef struct _Ifx_SBC_WWDCFG0_Bits
{
	TLF_UReg_8Bit CW:5;  //Request window watchdog closed window time(multiple of 50 watchdog cycles,0:50 wd cycles,1:100 wd cycles...)
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_WWDCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WWDCFG0_Bits B;
}Ifx_SBC_WWDCFG0_WithOutAddress;

typedef struct _Ifx_SBC_WWDCFG0
{
	Ifx_SBC_WWDCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WWDCFG0_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WWDCFG0_Struct B;
}Ifx_SBC_WWDCFG0;

//WWDCFG1
typedef struct _Ifx_SBC_WWDCFG1_Bits
{
	TLF_UReg_8Bit OW:5;  //Request window watchdog open window time(multiple of 50 watchdog cycles,0:50 wd cycles,1:100 wd cycles...)
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_WWDCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WWDCFG1_Bits B;
}Ifx_SBC_WWDCFG1_WithOutAddress;

typedef struct _Ifx_SBC_WWDCFG1
{
	Ifx_SBC_WWDCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WWDCFG1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WWDCFG1_Struct B;
}Ifx_SBC_WWDCFG1;

//RSYSPCFG0
typedef struct _Ifx_SBC_RSYSPCFG0_Bits
{
	TLF_UReg_8Bit STBYEN:1;  //Standby regulator QST enable status
	TLF_UReg_8Bit nu:7;
} Ifx_SBC_RSYSPCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RSYSPCFG0_Bits B;
}Ifx_SBC_RSYSPCFG0_WithOutAddress;

typedef struct _Ifx_SBC_RSYSPCFG0
{
	Ifx_SBC_RSYSPCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RSYSPCFG0_Struct;				

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RSYSPCFG0_Struct B;
}Ifx_SBC_RSYSPCFG0;

//RSYSPCFG1
typedef struct _Ifx_SBC_RSYSPCFG1_Bits
{
	TLF_UReg_8Bit ERRREC:2;    //ERR pin monitor recovery time status(0:1ms,1:2.5ms,2:5ms,3:10ms)
	TLF_UReg_8Bit ERRRECEN:1;  //ERR pin monitor recovery enable status
	TLF_UReg_8Bit ERREN:1;     //ERR pin monitor enable status
	TLF_UReg_8Bit ERRSLPEN:1;  //ERR pin monitor functionality enable status while the system is in SLEEP
	TLF_UReg_8Bit SS2DEL:3;    //Safe state 2 delay status(0:no delay,1:10ms,2:50ms,3:100ms,4:250ms)
} Ifx_SBC_RSYSPCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RSYSPCFG1_Bits B;
}Ifx_SBC_RSYSPCFG1_WithOutAddress;

typedef struct _Ifx_SBC_RSYSPCFG1
{
	Ifx_SBC_RSYSPCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RSYSPCFG1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RSYSPCFG1_Struct B;
}Ifx_SBC_RSYSPCFG1;

//RWDCFG0
typedef struct _Ifx_SBC_RWDCFG0_Bits
{
	TLF_UReg_8Bit WDCYC:1;   //Watchdog cycle time status(0:0.1ms tick period,1:1ms tick period)
	TLF_UReg_8Bit WWDTSEL:1; //Window watchdog trigger selection status(0:External WDI,1:SPI write to WWDSCMD register)
	TLF_UReg_8Bit FWDEN:1;   //Functional watchdog enable status
	TLF_UReg_8Bit WWDEN:1;   //Window watchdog enable status
	TLF_UReg_8Bit WWDETHR:4; //Window watchdog error threshold status
} Ifx_SBC_RWDCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RWDCFG0_Bits B;
}Ifx_SBC_RWDCFG0_WithOutAddress;

typedef struct _Ifx_SBC_RWDCFG0
{
	Ifx_SBC_RWDCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RWDCFG0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RWDCFG0_Struct B;
}Ifx_SBC_RWDCFG0;

//RWDCFG1
typedef struct _Ifx_SBC_RWDCFG1_Bits
{
	TLF_UReg_8Bit FWDETHR:4; //Functional watchdog error threshold status
	TLF_UReg_8Bit WDSLPEN:1; //Watchdog functionality enable status while the device is in SLEEP
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_RWDCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RWDCFG1_Bits B;
}Ifx_SBC_RWDCFG1_WithOutAddress;

typedef struct _Ifx_SBC_RWDCFG1
{
	Ifx_SBC_RWDCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RWDCFG1_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RWDCFG1_Struct B;
}Ifx_SBC_RWDCFG1;

//RFWDCFG
typedef struct _Ifx_SBC_RFWDCFG_Bits
{
	TLF_UReg_8Bit WDHBTP:5;  //Functional watchdog heartbeat timer period status(multiple of 50 watchdog cycles,0:50 wd cycles,1:100 wd cycles...)
	TLF_UReg_8Bit nu:3;	
} Ifx_SBC_RFWDCFG_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RFWDCFG_Bits B;
}Ifx_SBC_RFWDCFG_WithOutAddress;

typedef struct _Ifx_SBC_RFWDCFG
{
	Ifx_SBC_RFWDCFG_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RFWDCFG_Struct;	

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RFWDCFG_Struct B;
}Ifx_SBC_RFWDCFG;

//RWWDCFG0
typedef struct _Ifx_SBC_RWWDCFG0_Bits
{
	TLF_UReg_8Bit CW:5;  //Window watchdog closed window time status(multiple of 50 watchdog cycles,0:50 wd cycles,1:100 wd cycles...)
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_RWWDCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RWWDCFG0_Bits B;
}Ifx_SBC_RWWDCFG0_WithOutAddress;

typedef struct _Ifx_SBC_RWWDCFG0
{
	Ifx_SBC_RWWDCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RWWDCFG0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RWWDCFG0_Struct B;
}Ifx_SBC_RWWDCFG0;

//RWWDCFG1
typedef struct _Ifx_SBC_RWWDCFG1_Bits
{
	TLF_UReg_8Bit OW:5;  //Window watchdog open window time status(multiple of 50 watchdog cycles,0:50 wd cycles,1:100 wd cycles...)
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_RWWDCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_RWWDCFG1_Bits B;
}Ifx_SBC_RWWDCFG1_WithOutAddress;

typedef struct _Ifx_SBC_RWWDCFG1
{
	Ifx_SBC_RWWDCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_RWWDCFG1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_RWWDCFG1_Struct B;
}Ifx_SBC_RWWDCFG1;

//WKTIMCFG0
typedef struct _Ifx_SBC_WKTIMCFG0_Bits
{
	TLF_UReg_8Bit TIMVALL:8;    //Wake timer value lower bits Bit(7:0) of wake time defined
} Ifx_SBC_WKTIMCFG0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WKTIMCFG0_Bits B;
}Ifx_SBC_WKTIMCFG0_WithOutAddress;

typedef struct _Ifx_SBC_WKTIMCFG0
{
	Ifx_SBC_WKTIMCFG0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WKTIMCFG0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WKTIMCFG0_Struct B;
}Ifx_SBC_WKTIMCFG0;

//WKTIMCFG1
typedef struct _Ifx_SBC_WKTIMCFG1_Bits
{
	TLF_UReg_8Bit TIMVALM:8;    //Wake timer value middle bits Bit(15:8) of wake time defined
} Ifx_SBC_WKTIMCFG1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WKTIMCFG1_Bits B;
}Ifx_SBC_WKTIMCFG1_WithOutAddress;

typedef struct _Ifx_SBC_WKTIMCFG1
{
	Ifx_SBC_WKTIMCFG1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WKTIMCFG1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WKTIMCFG1_Struct B;
}Ifx_SBC_WKTIMCFG1;

//WKTIMCFG2
typedef struct _Ifx_SBC_WKTIMCFG2_Bits
{
	TLF_UReg_8Bit TIMVALH:8;    //Wake timer value higher bits Bit(23:16) of wake time defined
} Ifx_SBC_WKTIMCFG2_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WKTIMCFG2_Bits B;
}Ifx_SBC_WKTIMCFG2_WithOutAddress;

typedef struct _Ifx_SBC_WKTIMCFG2
{
	Ifx_SBC_WKTIMCFG2_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WKTIMCFG2_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WKTIMCFG2_Struct B;
}Ifx_SBC_WKTIMCFG2;

//DEVCTRL
typedef struct _Ifx_SBC_DEVCTRL_Bits
{
	TLF_UReg_8Bit STATEREQ:3;  //Request for device state transition(6/7:RESERVED,5:WAKE,4:STANDBY,3:SLEEP,2:NORMAL,1:INIT,0:NONE)
	TLF_UReg_8Bit VREFEN:1;	 //Request voltage reference QVR enable(1:Enable,0:Disable)
	TLF_UReg_8Bit nu:1;		 
	TLF_UReg_8Bit COMEN:1;	 //Request communication ldo QCO enable(1:Enable,0:Disable)
	TLF_UReg_8Bit TRK1EN:1;	 //Request tracker1 QT1 enable(1:Enable,0:Disable)
	TLF_UReg_8Bit TRK2EN:1;	 //Request tracker2 QT2 enable(1:Enable,0:Disable)
} Ifx_SBC_DEVCTRL_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_DEVCTRL_Bits B;
}Ifx_SBC_DEVCTRL_WithOutAddress;

typedef struct _Ifx_SBC_DEVCTRL
{
	Ifx_SBC_DEVCTRL_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_DEVCTRL_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_DEVCTRL_Struct B;
}Ifx_SBC_DEVCTRL;

//DEVCTRLN
typedef struct _Ifx_SBC_DEVCTRLN_Bits
{
	TLF_UReg_8Bit STATEREQ:3;  //Request for device state transition(0/1:RESERVED,2:WAKE,3:STANDBY,4:SLEEP,5:NORMAL,6:INIT,7:NONE)
	TLF_UReg_8Bit VREFEN:1;	 //Request voltage reference QVR enable(0:Enable,1:Disable)
	TLF_UReg_8Bit nu:1;		 
	TLF_UReg_8Bit COMEN:1;	 //Request communication ldo QCO enable(0:Enable,1:Disable)
	TLF_UReg_8Bit TRK1EN:1;	 //Request tracker1 QT1 enable(0:Enable,1:Disable)
	TLF_UReg_8Bit TRK2EN:1;	 //Request tracker2 QT2 enable(0:Enable,1:Disable)
} Ifx_SBC_DEVCTRLN_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_DEVCTRLN_Bits B;
}Ifx_SBC_DEVCTRLN_WithOutAddress;

typedef struct _Ifx_SBC_DEVCTRLN
{
	Ifx_SBC_DEVCTRLN_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_DEVCTRLN_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_DEVCTRLN_Struct B;
}Ifx_SBC_DEVCTRLN;

//WWDSCMD
typedef struct _Ifx_SBC_WWDSCMD_Bits
{
	TLF_UReg_8Bit TRIG:1;  //Window watchdog SPI trigger command(Read TRIG_STATUS bit first and write inverted value to TRIG bit)
	TLF_UReg_8Bit nu:6;
	TLF_UReg_8Bit TRIG_STATUS:1;  //Last SPI trigger received
} Ifx_SBC_WWDSCMD_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WWDSCMD_Bits B;
}Ifx_SBC_WWDSCMD_WithOutAddress;

typedef struct _Ifx_SBC_WWDSCMD
{
	Ifx_SBC_WWDSCMD_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WWDSCMD_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WWDSCMD_Struct B;
}Ifx_SBC_WWDSCMD;

//FWDRSP
typedef struct _Ifx_SBC_FWDRSP_Bits
{
	TLF_UReg_8Bit FWDRSP:8;   //Functional watchdog response
} Ifx_SBC_FWDRSP_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_FWDRSP_Bits B;
}Ifx_SBC_FWDRSP_WithOutAddress;

typedef struct _Ifx_SBC_FWDRSP
{
	Ifx_SBC_FWDRSP_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_FWDRSP_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_FWDRSP_Struct B;
}Ifx_SBC_FWDRSP;

//FWDRSPSYNC
typedef struct _Ifx_SBC_FWDRSPSYNC_Bits
{
	TLF_UReg_8Bit FWDRSPS:8;   //Functional watchdog heartbeat synchronization response
} Ifx_SBC_FWDRSPSYNC_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_FWDRSPSYNC_Bits B;
}Ifx_SBC_FWDRSPSYNC_WithOutAddress;

typedef struct _Ifx_SBC_FWDRSPSYNC
{
	Ifx_SBC_FWDRSPSYNC_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_FWDRSPSYNC_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_FWDRSPSYNC_Struct B;
}Ifx_SBC_FWDRSPSYNC;

//SYSFAIL
typedef struct _Ifx_SBC_SYSFAIL_Bits
{
	TLF_UReg_8Bit VOLTSELERR:1;  //Double Bit error on voltage selection flag(Device entered FAILSAFE state due to internal voltage selection failure)
	TLF_UReg_8Bit OTF:1;		   //Over temperature failure flag(Details in OTFAIL)
	TLF_UReg_8Bit VMONF:1;	   //Voltage monitor failure flag(Details in MONSF0/1/3)
	TLF_UReg_8Bit nu:3;
	TLF_UReg_8Bit ABISTERR:1;    //ABIST operation interrupted flag
	TLF_UReg_8Bit INITF:1;	   //INIT failure flag
} Ifx_SBC_SYSFAIL_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_SYSFAIL_Bits B;
}Ifx_SBC_SYSFAIL_WithOutAddress;

typedef struct _Ifx_SBC_SYSFAIL
{
	Ifx_SBC_SYSFAIL_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_SYSFAIL_Struct;	

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_SYSFAIL_Struct B;
}Ifx_SBC_SYSFAIL;

//INITERR
typedef struct _Ifx_SBC_INITERR_Bits
{
	TLF_UReg_8Bit nu:2;
	TLF_UReg_8Bit VMONF:1;   //Voltage monitor failure flag(Details in MONSF2)
	TLF_UReg_8Bit WWDF:1;    //Window watchdog error counter overflow failure flag
	TLF_UReg_8Bit FWDF:1;    //Functional watchdog error counter overflow failure flag
	TLF_UReg_8Bit ERRF:1;    //MCU error monitor failure flag
	TLF_UReg_8Bit SOFTRES:1; //Soft reset flag
	TLF_UReg_8Bit HARDRES:1; //Hard reset flag
} Ifx_SBC_INITERR_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_INITERR_Bits B;
}Ifx_SBC_INITERR_WithOutAddress;

typedef struct _Ifx_SBC_INITERR
{
	Ifx_SBC_INITERR_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_INITERR_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_INITERR_Struct B;
}Ifx_SBC_INITERR;

//IF
typedef struct _Ifx_SBC_IF_Bits
{
	TLF_UReg_8Bit SYS:1;	   //System interrupt flag(Details in SYSSF)
	TLF_UReg_8Bit WK:1;	   //Wake interrupt flag(Details in WKSF)
	TLF_UReg_8Bit SPI:1;	   //SPI interrupt flag(Details in SPISF)
	TLF_UReg_8Bit MON:1;	   //Monitor interrupt flag(Details in MONF0/1/2/3)
	TLF_UReg_8Bit OTW:1;	   //Over temperature warning interrupt flag(Details in OTWRNSF)
	TLF_UReg_8Bit OTF:1;	   //Over temperature failure interrupt flag(Details in OTFAIL)
	TLF_UReg_8Bit ABIST:1;   //Requested ABIST operation performed flag
	TLF_UReg_8Bit INTMISS:1; //Interrupt not serviced in time flag(Interrupt has not been serviced within tINT,TO time)
} Ifx_SBC_IF_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_IF_Bits B;
}Ifx_SBC_IF_WithOutAddress;

typedef struct _Ifx_SBC_IF
{
	Ifx_SBC_IF_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_IF_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_IF_Struct B;
}Ifx_SBC_IF;

//SYSSF
typedef struct _Ifx_SBC_SYSSF_Bits
{
	TLF_UReg_8Bit CFGE:1;    //Protected configuration double bit error flag(Double bit error occurred on protected configuration register.)
	TLF_UReg_8Bit WWDE:1;    //Window watchdog error interrupt flag
	TLF_UReg_8Bit FWDE:1;    //Functional watchdog error interrupt flag
	TLF_UReg_8Bit ERRMISS:1; //MCU error miss status flag(Set only when SYSPCFG1.ERRRECEN='1')
	TLF_UReg_8Bit TRFAIL:1;  //Transition to low power failed flag(Transition to low power failed either due to the QUC current monitor,WAK high level or a rising edge on ENA during TRDEL time.)
	TLF_UReg_8Bit NO_OP:1;   //State transition request failure flag(Requested state transition via DEVCTRL & DEVCTRLN could not be performed because of wrong protocol.)
	TLF_UReg_8Bit nu:2;
} Ifx_SBC_SYSSF_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_SYSSF_Bits B;
}Ifx_SBC_SYSSF_WithOutAddress;

typedef struct _Ifx_SBC_SYSSF
{
	Ifx_SBC_SYSSF_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_SYSSF_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_SYSSF_Struct B;
}Ifx_SBC_SYSSF;

//WKSF
typedef struct _Ifx_SBC_WKSF_Bits
{
	TLF_UReg_8Bit WAK:1;	 //WAK signal wakeup flag(Bit will also be set if FAILSAFE or STANDBY state left because of WAK.)
	TLF_UReg_8Bit ENA:1;	 //ENA signal wakeup flag(Bit will also be set if FAILSAFE or STANDBY state left because of ENA.)
	TLF_UReg_8Bit CMON:1;  //QUC current monitor threshold wakeup flag
	TLF_UReg_8Bit WKTIM:1; //Wake timer wakeup flag(Bit will also be set if STANDBY state left because of wake timer expired.)
	TLF_UReg_8Bit WKSPI:1; //Wakeup from SLEEP by SPI flag (GoToWAKE)
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_WKSF_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WKSF_Bits B;
}Ifx_SBC_WKSF_WithOutAddress;

typedef struct _Ifx_SBC_WKSF
{
	Ifx_SBC_WKSF_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WKSF_Struct;

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WKSF_Struct B;
}Ifx_SBC_WKSF;

//SPISF
typedef struct _Ifx_SBC_SPISF_Bits
{
	TLF_UReg_8Bit PARE:1;  //SPI frame parity error flag
	TLF_UReg_8Bit LENE:1;  //SPI frame length invalid flag
	TLF_UReg_8Bit ADDRE:1; //SPI address invalid flag
	TLF_UReg_8Bit DURE:1;  //SPI frame duration error flag
	TLF_UReg_8Bit LOCK:1;  //LOCK or UNLOCK procedure error flag
	TLF_UReg_8Bit nu:3;
} Ifx_SBC_SPISF_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_SPISF_Bits B;
}Ifx_SBC_SPISF_WithOutAddress;

typedef struct _Ifx_SBC_SPISF
{
	Ifx_SBC_SPISF_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_SPISF_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_SPISF_Struct B;
}Ifx_SBC_SPISF;

//MONSF0
typedef struct _Ifx_SBC_MONSF0_Bits
{
	TLF_UReg_8Bit PREGSG:1;	//Pre-regulator voltage short to ground status flag
	TLF_UReg_8Bit UCSG:1; 	//uC LDO short to ground status flag
	TLF_UReg_8Bit STBYSG:1;	//Standby LDO short to ground status flag
	TLF_UReg_8Bit VCORESG:1;	//Core voltage short to ground status flag
	TLF_UReg_8Bit COMSG:1;	//Communication LDO short to ground status flag
	TLF_UReg_8Bit VREFSG:1;	//Voltage reference short to ground status flag
	TLF_UReg_8Bit TRK1SG:1;	//Tracker1 short to ground status flag
	TLF_UReg_8Bit TRK2SG:1;	//Tracker2 short to ground status flag
} Ifx_SBC_MONSF0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_MONSF0_Bits B;
}Ifx_SBC_MONSF0_WithOutAddress;

typedef struct _Ifx_SBC_MONSF0
{
	Ifx_SBC_MONSF0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_MONSF0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_MONSF0_Struct B;
}Ifx_SBC_MONSF0;

//MONSF1
typedef struct _Ifx_SBC_MONSF1_Bits
{
	TLF_UReg_8Bit PREGOV:1;	//Pre-regulator voltage over voltage status flag
	TLF_UReg_8Bit UCOV:1; 	//uC LDO over voltage status flag
	TLF_UReg_8Bit STBYOV:1;	//Standby LDO over voltage status flag
	TLF_UReg_8Bit VCOREOV:1;	//Core voltage over voltage status flag
	TLF_UReg_8Bit COMOV:1;	//Communication LDO over voltage status flag
	TLF_UReg_8Bit VREFOV:1;	//Voltage reference over voltage status flag
	TLF_UReg_8Bit TRK1OV:1;	//Tracker1 over voltage flag
	TLF_UReg_8Bit TRK2OV:1;	//Tracker2 over voltage status flag
} Ifx_SBC_MONSF1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_MONSF1_Bits B;
}Ifx_SBC_MONSF1_WithOutAddress;

typedef struct _Ifx_SBC_MONSF1
{
	Ifx_SBC_MONSF1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_MONSF1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_MONSF1_Struct B;
}Ifx_SBC_MONSF1;

//MONSF2
typedef struct _Ifx_SBC_MONSF2_Bits
{
	TLF_UReg_8Bit PREGUV:1;	//Pre-regulator voltage under voltage status flag
	TLF_UReg_8Bit UCUV:1; 	//uC LDO under voltage status flag
	TLF_UReg_8Bit STBYUV:1;	//Standby LDO under voltage status flag
	TLF_UReg_8Bit VCOREUV:1;	//Core voltage under voltage status flag
	TLF_UReg_8Bit COMUV:1;	//Communication LDO under voltage status flag
	TLF_UReg_8Bit VREFUV:1;	//Voltage reference under voltage status flag
	TLF_UReg_8Bit TRK1UV:1;	//Tracker1 under voltage flag
	TLF_UReg_8Bit TRK2UV:1;	//Tracker2 under voltage status flag
} Ifx_SBC_MONSF2_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_MONSF2_Bits B;
}Ifx_SBC_MONSF2_WithOutAddress;

typedef struct _Ifx_SBC_MONSF2
{
	Ifx_SBC_MONSF2_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_MONSF2_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_MONSF2_Struct B;
}Ifx_SBC_MONSF2;

//MONSF3
typedef struct _Ifx_SBC_MONSF3_Bits
{
	TLF_UReg_8Bit VBATOV:1;  //Supply voltage VS12 over voltage flag
	TLF_UReg_8Bit nu:3;
	TLF_UReg_8Bit BG12UV:1;  //Bandgap comparator under voltage condition flag(VBG1 ≤ VBG2 - 4%)
	TLF_UReg_8Bit BG12OV:1;  //Bandgap comparator over voltage condition flag(VBG1 ≥ VBG2 + 4%)
	TLF_UReg_8Bit BIASLOW:1; //Bias current too low flag
	TLF_UReg_8Bit BIASHI:1;  //Bias current too high flag
} Ifx_SBC_MONSF3_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_MONSF3_Bits B;
}Ifx_SBC_MONSF3_WithOutAddress;

typedef struct _Ifx_SBC_MONSF3
{
	Ifx_SBC_MONSF3_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_MONSF3_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_MONSF3_Struct B;
}Ifx_SBC_MONSF3;

//OTFAIL
typedef struct _Ifx_SBC_OTFAIL_Bits
{
	TLF_UReg_8Bit PREG:1;  //Pre-regulator over temperature flag
	TLF_UReg_8Bit UC:1;	 //uC LDO over temperature flag
	TLF_UReg_8Bit nu1:2;	 
	TLF_UReg_8Bit COM:1;	 //Communication LDO over temperature flag
	TLF_UReg_8Bit nu2:2;	 
	TLF_UReg_8Bit MON:1;	 //Monitoring over temperature flag
} Ifx_SBC_OTFAIL_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_OTFAIL_Bits B;
}Ifx_SBC_OTFAIL_WithOutAddress;

typedef struct _Ifx_SBC_OTFAIL
{
	Ifx_SBC_OTFAIL_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_OTFAIL_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_OTFAIL_Struct B;
}Ifx_SBC_OTFAIL;

//OTWRNSF
typedef struct _Ifx_SBC_OTWRNSF_Bits
{
	TLF_UReg_8Bit PREG:1;  //Pre-regulator over temperature warning flag
	TLF_UReg_8Bit UC:1;	 //uC LDO over temperature warning flag
	TLF_UReg_8Bit STDBY:1; //Standby LDO over load flag(over current for more than 1ms)
	TLF_UReg_8Bit nu1:1;
	TLF_UReg_8Bit COM:1;	 //Communication LDO over temperature warning flag
	TLF_UReg_8Bit VREF:1;  //Voltage reference over load flag
	TLF_UReg_8Bit nu2:2;
} Ifx_SBC_OTWRNSF_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_OTWRNSF_Bits B;
}Ifx_SBC_OTWRNSF_WithOutAddress;

typedef struct _Ifx_SBC_OTWRNSF
{
	Ifx_SBC_OTWRNSF_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_OTWRNSF_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_OTWRNSF_Struct B;
}Ifx_SBC_OTWRNSF;

//VMONSTAT
typedef struct _Ifx_SBC_VMONSTAT_Bits
{
	TLF_UReg_8Bit nu:2;
	TLF_UReg_8Bit STBYST:1;  //Standby LDO voltage ready status
	TLF_UReg_8Bit VCOREST:1; //Core voltage ready status
	TLF_UReg_8Bit COMST:1;   //Communication LDO voltage ready status
	TLF_UReg_8Bit VREFST:1;  //Voltage reference voltage ready status
	TLF_UReg_8Bit TRK1ST:1;  //Tracker1 voltage ready status
	TLF_UReg_8Bit TRK2ST:1;  //Tracker2 voltage ready status(0:Voltage is out of range or not enabled,1:Voltage is OK)
} Ifx_SBC_VMONSTAT_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_VMONSTAT_Bits B;
}Ifx_SBC_VMONSTAT_WithOutAddress;

typedef struct _Ifx_SBC_VMONSTAT
{
	Ifx_SBC_VMONSTAT_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_VMONSTAT_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_VMONSTAT_Struct B;
}Ifx_SBC_VMONSTAT;

//DEVSTAT
typedef struct _Ifx_SBC_DEVSTAT_Bits
{
	TLF_UReg_8Bit STATE:3;  //Device state(6/7:RESERVED,5:WAKE;4:STANDBY;3:SLEEP,2:NORMAL;1:INIT;0:NONE)
	TLF_UReg_8Bit VREFEN:1; //Reference voltage enable status
	TLF_UReg_8Bit STBYEN:1; //Standby LDO enable status
	TLF_UReg_8Bit COMEN:1;  //Communication LDO enable status
	TLF_UReg_8Bit TRK1EN:1; //Tracker1 voltage enable status
	TLF_UReg_8Bit TRK2EN:1; //Tracker2 voltage enable status
} Ifx_SBC_DEVSTAT_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_DEVSTAT_Bits B;
}Ifx_SBC_DEVSTAT_WithOutAddress;

typedef struct _Ifx_SBC_DEVSTAT
{
	Ifx_SBC_DEVSTAT_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_DEVSTAT_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_DEVSTAT_Struct B;
}Ifx_SBC_DEVSTAT;

//PROTSTAT
typedef struct _Ifx_SBC_PROTSTAT_Bits
{
	TLF_UReg_8Bit LOCK:1;    //Protected register lock status(0:Access is unlocked,Access is locked)
	TLF_UReg_8Bit nu:3;
	TLF_UReg_8Bit KEY1OK:1;  //Key1 ok status
	TLF_UReg_8Bit KEY2OK:1;  //Key2 ok status
	TLF_UReg_8Bit KEY3OK:1;  //Key3 ok status
	TLF_UReg_8Bit KEY4OK:1;  //Key4 ok status
} Ifx_SBC_PROTSTAT_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_PROTSTAT_Bits B;
}Ifx_SBC_PROTSTAT_WithOutAddress;

typedef struct _Ifx_SBC_PROTSTAT
{
	Ifx_SBC_PROTSTAT_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_PROTSTAT_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_PROTSTAT_Struct B;
}Ifx_SBC_PROTSTAT;

//WWDSTAT
typedef struct _Ifx_SBC_WWDSTAT_Bits
{
	TLF_UReg_8Bit WWDECNT:4;  //Window watchdog error counter status
	TLF_UReg_8Bit nu:4;
} Ifx_SBC_WWDSTAT_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_WWDSTAT_Bits B;
}Ifx_SBC_WWDSTAT_WithOutAddress;

typedef struct _Ifx_SBC_WWDSTAT
{
	Ifx_SBC_WWDSTAT_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_WWDSTAT_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_WWDSTAT_Struct B;
}Ifx_SBC_WWDSTAT;

//FWDSTAT0
typedef struct _Ifx_SBC_FWDSTAT0_Bits
{
	TLF_UReg_8Bit FWDQUEST:4;  //Functional watchdog question
	TLF_UReg_8Bit FWDRSPC:2;	 //Functional watchdog response counter value
	TLF_UReg_8Bit FWDRSPOK:1;  //Functional watchdog response check error status(1:All received bytes in response message are correct)
	TLF_UReg_8Bit nu:1;
} Ifx_SBC_FWDSTAT0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_FWDSTAT0_Bits B;
}Ifx_SBC_FWDSTAT0_WithOutAddress;

typedef struct _Ifx_SBC_FWDSTAT0
{
	Ifx_SBC_FWDSTAT0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_FWDSTAT0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_FWDSTAT0_Struct B;
}Ifx_SBC_FWDSTAT0;

//FWDSTAT1
typedef struct _Ifx_SBC_FWDSTAT1_Bits
{
	TLF_UReg_8Bit FWDECNT:4;  //Functional watchdog error counter value
	TLF_UReg_8Bit nu:4;
} Ifx_SBC_FWDSTAT1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_FWDSTAT1_Bits B;
}Ifx_SBC_FWDSTAT1_WithOutAddress;

typedef struct _Ifx_SBC_FWDSTAT1
{
	Ifx_SBC_FWDSTAT1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_FWDSTAT1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_FWDSTAT1_Struct B;
}Ifx_SBC_FWDSTAT1;

//ABIST_CTRL0
typedef struct _Ifx_SBC_ABIST_CTRL0_Bits
{
	TLF_UReg_8Bit START:1;  //Start ABIST operation(0:Operation done,1:Start operation)
	TLF_UReg_8Bit PATH:1;   //Full path test selection(0:Comparator only,1:Comparator and corresponding deglitching logic, shall be selected in case contribution to respective safety measure needs to be tested)
	TLF_UReg_8Bit SINGLE:1; //ABIST Sequence selection(0:Predefined sequence,1:Single comparator test)
	TLF_UReg_8Bit INT:1;	  //Safety path selection(0:safe state related comparators shall be tested,1:interrupt related comparators shall be tested)
	TLF_UReg_8Bit STATUS:4; //ABIST global error status(5:Selected ABIST operation performed with no errors,10:Selected ABIST operation performed with errors, check respective SELECT registers)
} Ifx_SBC_ABIST_CTRL0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_ABIST_CTRL0_Bits B;
}Ifx_SBC_ABIST_CTRL0_WithOutAddress;

typedef struct _Ifx_SBC_ABIST_CTRL0
{
	Ifx_SBC_ABIST_CTRL0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_ABIST_CTRL0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_ABIST_CTRL0_Struct B;
}Ifx_SBC_ABIST_CTRL0;

//ABIST_CTRL1
typedef struct _Ifx_SBC_ABIST_CTRL1_Bits
{
	TLF_UReg_8Bit OV_TRIG:1;		 //Overvoltage trigger for secondary internal monitor enable
	TLF_UReg_8Bit ABIST_CLK_EN:1;  //ABIST clock check enable,Select ABIST clock to check its functionality
	TLF_UReg_8Bit nu:6;
} Ifx_SBC_ABIST_CTRL1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_ABIST_CTRL1_Bits B;
}Ifx_SBC_ABIST_CTRL1_WithOutAddress;

typedef struct _Ifx_SBC_ABIST_CTRL1
{
	Ifx_SBC_ABIST_CTRL1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_ABIST_CTRL1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_ABIST_CTRL1_Struct B;
}Ifx_SBC_ABIST_CTRL1;

//ABIST_SELECT0
typedef struct _Ifx_SBC_ABIST_SELECT0_Bits
{
	TLF_UReg_8Bit PREGOV:1;  //Select Pre-regulator OV comparator for ABIST operation
	TLF_UReg_8Bit UCOV:1;    //Select uC LDO OV comparator for ABIST operation
	TLF_UReg_8Bit STBYOV:1;  //Select Standby LDO OV comparator for ABIST operat
	TLF_UReg_8Bit VCOREOV:1; //Select Core voltage OV comparator for ABIST operation
	TLF_UReg_8Bit COMOV:1;   //Select COM OV comparator for ABIST operation
	TLF_UReg_8Bit VREFOV:1;  //Select VREF OV comparator for ABIST operation
	TLF_UReg_8Bit TRK1OV:1;  //Select TRK1 OV comparator for ABIST operation
	TLF_UReg_8Bit TRK2OV:1;  //Select TRK2 OV comparator for ABIST operation(1:Selected, bit will be cleared upon successful ABIST operation on comparator, bit will be set in case of ABIST fail for this comparator)
} Ifx_SBC_ABIST_SELECT0_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_ABIST_SELECT0_Bits B;
}Ifx_SBC_ABIST_SELECT0_WithOutAddress;

typedef struct _Ifx_SBC_ABIST_SELECT0
{
	Ifx_SBC_ABIST_SELECT0_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_ABIST_SELECT0_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_ABIST_SELECT0_Struct B;
}Ifx_SBC_ABIST_SELECT0;

//ABIST_SELECT1
typedef struct _Ifx_SBC_ABIST_SELECT1_Bits
{
	TLF_UReg_8Bit PREGUV:1;  //Select Pre-regulator UV comparator for ABIST operation
	TLF_UReg_8Bit UCUV:1;    //Select uC LDO UV comparator for ABIST operation
	TLF_UReg_8Bit STBYUV:1;  //Select Standby LDO UV comparator for ABIST operat
	TLF_UReg_8Bit VCOREUV:1; //Select Core voltage UV comparator for ABIST operation
	TLF_UReg_8Bit COMUV:1;   //Select COM UV comparator for ABIST operation
	TLF_UReg_8Bit VREFUV:1;  //Select VREF UV comparator for ABIST operation
	TLF_UReg_8Bit TRK1UV:1;  //Select TRK1 UV comparator for ABIST operation
	TLF_UReg_8Bit TRK2UV:1;  //Select TRK2 UV comparator for ABIST operation(1:Selected, bit will be cleared upon successful ABIST operation on comparator, bit will be set in case of ABIST fail for this comparator)
} Ifx_SBC_ABIST_SELECT1_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_ABIST_SELECT1_Bits B;
}Ifx_SBC_ABIST_SELECT1_WithOutAddress;

typedef struct _Ifx_SBC_ABIST_SELECT1
{
	Ifx_SBC_ABIST_SELECT1_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_ABIST_SELECT1_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_ABIST_SELECT1_Struct B;
}Ifx_SBC_ABIST_SELECT1;

//ABIST_SELECT2
typedef struct _Ifx_SBC_ABIST_SELECT2_Bits
{
	TLF_UReg_8Bit VBATOV:1;  //Select supply VS12 overvoltage
	TLF_UReg_8Bit nu:2;
	TLF_UReg_8Bit INTOV:1;   //Select internal supply OV condition
	TLF_UReg_8Bit BG12UV:1;  //Select bandgap comparator UV condition(VBG1 ≤ VBG2 - 4%)
	TLF_UReg_8Bit BG12OV:1;  //Select bandgap comparator OV condition(VBG1 ≥ VBG2 + 4%)
	TLF_UReg_8Bit BIASLOW:1; //Select bias current too low
	TLF_UReg_8Bit BIASHI:1;  //Select bias current too high(1:Selected, bit will be cleared upon successful ABIST operation on comparator, bit will be set in case of ABIST fail for this comparator)
} Ifx_SBC_ABIST_SELECT2_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_ABIST_SELECT2_Bits B;
}Ifx_SBC_ABIST_SELECT2_WithOutAddress;

typedef struct _Ifx_SBC_ABIST_SELECT2
{
	Ifx_SBC_ABIST_SELECT2_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_ABIST_SELECT2_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_ABIST_SELECT2_Struct B;
}Ifx_SBC_ABIST_SELECT2;

//GTM
typedef struct _Ifx_SBC_GTM_Bits
{
	TLF_UReg_8Bit TM:1;  //Test mode status(0:Device is in normal mode,1:Device is in test mode)
	TLF_UReg_8Bit NTM:1; //Test mode inverted status(0:Device in test mode,1:Device is in normal mode)
	TLF_UReg_8Bit nu:8;
} Ifx_SBC_GTM_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_GTM_Bits B;
}Ifx_SBC_GTM_WithOutAddress;

typedef struct _Ifx_SBC_GTM
{
	Ifx_SBC_GTM_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_GTM_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_GTM_Struct B;
}Ifx_SBC_GTM;

//BCK_FREQ_CHANGE
typedef struct _Ifx_SBC_BCK_FREQ_CHANGE_Bits
{
	TLF_UReg_8Bit BCK_FREQ_SEL:3;  //BUCK switching frequency change
	TLF_UReg_8Bit nu:5;
} Ifx_SBC_BCK_FREQ_CHANGE_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_BCK_FREQ_CHANGE_Bits B;
}Ifx_SBC_BCK_FREQ_CHANGE_WithOutAddress;

typedef struct _Ifx_SBC_BCK_FREQ_CHANGE
{
	Ifx_SBC_BCK_FREQ_CHANGE_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_BCK_FREQ_CHANGE_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_BCK_FREQ_CHANGE_Struct B;
}Ifx_SBC_BCK_FREQ_CHANGE;

//BCK_FRE_SPREAD
typedef struct _Ifx_SBC_BCK_FRE_SPREAD_Bits
{
	TLF_UReg_8Bit FRE_SP_THR:8;   //Spread spectrum
} Ifx_SBC_BCK_FRE_SPREAD_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_BCK_FRE_SPREAD_Bits B;
}Ifx_SBC_BCK_FRE_SPREAD_WithOutAddress;

typedef struct _Ifx_SBC_BCK_FRE_SPREAD
{
	Ifx_SBC_BCK_FRE_SPREAD_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_BCK_FRE_SPREAD_Struct;									

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_BCK_FRE_SPREAD_Struct B;
}Ifx_SBC_BCK_FRE_SPREAD;

//BCK_MAIN_CTRL
typedef struct _Ifx_SBC_BCK_MAIN_CTRL_Bits
{
	TLF_UReg_8Bit nu:6;
	TLF_UReg_8Bit DATA_VALID:1;  //Enable buck update(0:No action,1:Load new parameters)
	TLF_UReg_8Bit BUSY:1;       //DATA_VALID prameter update ready status
} Ifx_SBC_BCK_MAIN_CTRL_Bits;

typedef union
{
	TLF_UReg_8Bit U;
	Ifx_SBC_BCK_MAIN_CTRL_Bits B;
}Ifx_SBC_BCK_MAIN_CTRL_WithOutAddress;

typedef struct _Ifx_SBC_BCK_MAIN_CTRL
{
	Ifx_SBC_BCK_MAIN_CTRL_WithOutAddress REG;
	TLF_UReg_8Bit ADDRESS;
}Ifx_SBC_BCK_MAIN_CTRL_Struct;	

typedef union
{
	TLF_UReg_16Bit U;
	Ifx_SBC_BCK_MAIN_CTRL_Struct B;
}Ifx_SBC_BCK_MAIN_CTRL;

/*******************************************************************************
**                      Function  macro definitions                           **
*******************************************************************************/

/*******************************************************************************
**                      Global Variable Definitions                           **
*******************************************************************************/
extern const uint32 TlfExtWdg_ResponseTable[16];

extern st_SBCExtWdg_DataType SBCWdg_Data;
extern e_TlfErrorCode gSBC_ErrorCode_enum;


extern uint16 gSBC_ui16SpiWriteRxBuffer_buf;
extern boolean gSBC_bStandbyReqFlag;

extern Ifx_SBC_DEVCFG0 SBC_DEVCFG0;
extern Ifx_SBC_DEVCFG1 SBC_DEVCFG1;
extern Ifx_SBC_DEVCFG2 SBC_DEVCFG2;
extern Ifx_SBC_PROTCFG SBC_PROTCFG;
extern Ifx_SBC_SYSPCFG0 SBC_SYSPCFG0;
extern Ifx_SBC_SYSPCFG1 SBC_SYSPCFG1;
extern Ifx_SBC_WDCFG0 SBC_WDCFG0;
extern Ifx_SBC_WDCFG1 SBC_WDCFG1;
extern Ifx_SBC_FWDCFG SBC_FWDCFG;
extern Ifx_SBC_WWDCFG0 SBC_WWDCFG0;
extern Ifx_SBC_WWDCFG1 SBC_WWDCFG1;
extern Ifx_SBC_RSYSPCFG0 SBC_RSYSPCFG0;
extern Ifx_SBC_RSYSPCFG1 SBC_RSYSPCFG1;
extern Ifx_SBC_RWDCFG0 SBC_RWDCFG0;
extern Ifx_SBC_RWDCFG1 SBC_RWDCFG1;
extern Ifx_SBC_RFWDCFG SBC_RFWDCFG;
extern Ifx_SBC_RWWDCFG0 SBC_RWWDCFG0;
extern Ifx_SBC_RWWDCFG1 SBC_RWWDCFG1;
extern Ifx_SBC_WKTIMCFG0 SBC_WKTIMCFG0;
extern Ifx_SBC_WKTIMCFG1 SBC_WKTIMCFG1;
extern Ifx_SBC_WKTIMCFG2 SBC_WKTIMCFG2;
extern Ifx_SBC_DEVCTRL SBC_DEVCTRL;
extern Ifx_SBC_DEVCTRLN SBC_DEVCTRLN;
extern Ifx_SBC_WWDSCMD SBC_WWDSCMD;
extern Ifx_SBC_FWDRSP SBC_FWDRSP;
extern Ifx_SBC_FWDRSPSYNC SBC_FWDRSPSYNC;
extern Ifx_SBC_SYSFAIL SBC_SYSFAIL;
extern Ifx_SBC_INITERR SBC_INITERR;
extern Ifx_SBC_IF SBC_IF;
extern Ifx_SBC_SYSSF SBC_SYSSF;
extern Ifx_SBC_WKSF SBC_WKSF;
extern Ifx_SBC_SPISF SBC_SPISF;
extern Ifx_SBC_MONSF0 SBC_MONSF0;
extern Ifx_SBC_MONSF1 SBC_MONSF1;
extern Ifx_SBC_MONSF2 SBC_MONSF2;
extern Ifx_SBC_MONSF3 SBC_MONSF3;
extern Ifx_SBC_OTFAIL SBC_OTFAIL;
extern Ifx_SBC_OTWRNSF SBC_OTWRNSF;
extern Ifx_SBC_VMONSTAT SBC_VMONSTAT;
extern Ifx_SBC_DEVSTAT SBC_DEVSTAT;
extern Ifx_SBC_PROTSTAT SBC_PROTSTAT;
extern Ifx_SBC_WWDSTAT SBC_WWDSTAT;
extern Ifx_SBC_FWDSTAT0 SBC_FWDSTAT0;
extern Ifx_SBC_FWDSTAT1 SBC_FWDSTAT1;
extern Ifx_SBC_ABIST_CTRL0 SBC_ABIST_CTRL0;
extern Ifx_SBC_ABIST_CTRL1 SBC_ABIST_CTRL1;
extern Ifx_SBC_ABIST_SELECT0 SBC_ABIST_SELECT0;
extern Ifx_SBC_ABIST_SELECT1 SBC_ABIST_SELECT1;
extern Ifx_SBC_ABIST_SELECT2 SBC_ABIST_SELECT2;
extern Ifx_SBC_GTM SBC_GTM;
extern Ifx_SBC_BCK_FREQ_CHANGE SBC_BCK_FREQ_CHANGE;
extern Ifx_SBC_BCK_FRE_SPREAD SBC_BCK_FRE_SPREAD;
extern Ifx_SBC_BCK_MAIN_CTRL SBC_BCK_MAIN_CTRL;


/*******************************************************************************
**                          Global Function Definitions                                 **
*******************************************************************************/
extern Std_ReturnType SBC_Qspi_WriteRegister(uint16 register_src);
extern Std_ReturnType SBC_Qspi_ReadRegister(uint16 *register_des_ptr);
extern Std_ReturnType SBC_LockProtectedRegisters(void);
extern Std_ReturnType SBC_UnLockProtectedRegisters(void);
extern Std_ReturnType SBC_InitDeviceCfg(void);
extern Std_ReturnType SBC_InitWdAsCfg(void);
extern Std_ReturnType SBC_DisableWD (void);
extern Std_ReturnType SBC_ReadStateRegisters(void);

extern Std_ReturnType SBC_ClrFault(void);
extern Std_ReturnType SBC_GoTONormal(void);
extern Std_ReturnType SBC_GoToStandby(void);
extern Std_ReturnType SBC_GoTOSleep(void);
extern Std_ReturnType SBC_GoTOWake(void);
extern Std_ReturnType SBC_WwdSpiService(void);
extern void SBC_WwdWdiService(void);
extern Std_ReturnType SBC_FwdSpiService(void);
extern uint32 SBC_CalcTimeDiff(uint32 beforetimer,uint32 aftertimer);
extern  void __nop(void);
extern void SBC_GoToStandbyReq(void);

extern void SBC_UpdateRegisterAddress(void);

#endif


