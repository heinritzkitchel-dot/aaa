



/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: CanIf / AR42.10.0.0                Module Package Version
 * $Editor_____: ISOLAR-A/B 9.1_9.1.0                Tool Version
 * $Model______: 2.0.2.1                ECU Parameter Definition Version
 *

 </VersionHead>*/


/******************************************************************************/
/*                                  Include Section                                */
/******************************************************************************/
/* CanIf Private header */
#include "CanIf_Prv.h"



/*
 ******************************************************************************
 * Variables
 ******************************************************************************
 */









/*======================================================================================================================
 *                                VARIANT:  PRE_COMPILE
 *======================================================================================================================
*/







/*====================================================================================================================*/
/*
 *                                  CANIF CONTROLLER CONFIG STRUCTURE             
 *                                     
 * Structure contains following members:
 *{
 *#if(CANIF_PUBLIC_TXBUFFERING ==STD_ON) 
 *  (0) BufferIdPtr,
 *  (1) TotalBufferCount,
 *  (2) TxPduIdPtr,
 *  (3) TotalTxPduCount,
 *#endif
 *  (4) CtrlId,
 *  (5) CtrlCanCtrlRef,
 *  (6) CtrlWakeupSupport,
 *#if (CANIF_PUBLIC_PN_SUPPORT == STD_ON)
 *  (7) PnCtrlEn            
 *#endif
 * #if CANIF_CFG_PUBLIC_MULTIPLE_DRIVER_SUPPORT == STD_ON
 * CanDrvIndx
 * #endif
 *}
*/


#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"

static const CanIf_Cfg_CtrlConfig_tst CanIf_CtrlGen_a[]=
{

/*0:CANNODE_0 */
{ /*(4)*/0,   /*(5)*/CanConf_CanController_CANNODE_0,   /*(6)*/FALSE  }
,
/*1:ECP_G_H2CB_Controller */
{ /*(4)*/1,   /*(5)*/CanConf_CanController_ECP_G_H2CB_Controller,   /*(6)*/FALSE  }
};





#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"


static const CanIf_Cfg_HthConfig_tst CanIf_HthGen_a[]=
{
/*,  *CanIf_CtrlConfigPtr,  CanObjectId,   CanHandleType */

/*0:CANNODE_0_Tx_Std_MailBox_1*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_CANNODE_0], /*(1)*/ CanConf_CanHardwareObject_CANNODE_0_Tx_Std_MailBox_1, }

,
/*1:ECP_G_H2CB_Controller_Tx_Ext_MailBox_1*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_2, }

,
/*2:ECP_G_H2CB_Controller_Tx_Ext_MailBox_10*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_10, }

,
/*3:ECP_G_H2CB_Controller_Tx_Ext_MailBox_11*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_11, }

,
/*4:ECP_G_H2CB_Controller_Tx_Ext_MailBox_12*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_12, }

,
/*5:ECP_G_H2CB_Controller_Tx_Ext_MailBox_13*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_13, }

,
/*6:ECP_G_H2CB_Controller_Tx_Ext_MailBox_14*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_14, }

,
/*7:ECP_G_H2CB_Controller_Tx_Ext_MailBox_15*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_15, }

,
/*8:ECP_G_H2CB_Controller_Tx_Ext_MailBox_16*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_16, }

,
/*9:ECP_G_H2CB_Controller_Tx_Ext_MailBox_17*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_17, }

,
/*10:ECP_G_H2CB_Controller_Tx_Ext_MailBox_2*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_1, }

,
/*11:ECP_G_H2CB_Controller_Tx_Ext_MailBox_29*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_29, }

,
/*12:ECP_G_H2CB_Controller_Tx_Ext_MailBox_8*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_8, }

,
/*13:ECP_G_H2CB_Controller_Tx_Ext_MailBox_9*/
{/*(0)*/ &CanIf_CtrlGen_a[CanIf_Ctrl_CustId_ECP_G_H2CB_Controller], /*(1)*/ CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_9, }



};


#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



/*                                  CANIF TXBUFFER CONFIG STRUCTURE       

 * Structure contains following members:
 *{
 * (0)*CanIf_HthConfigPtr
 *#if (CANIF_PUBLIC_TXBUFFERING == STD_ON)
 * (1)DataBuf
 * (2)CanIdBuf
 * (3)CanIfBufferId;
 * (4)CanIfBufferSize
 * (5)CanIfBufferMaxDataLength 
 *#endif
 *}
 */     

#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
                                            
static const CanIf_Cfg_TxBufferConfig_tst CanIf_TxBufferGen_a[]=
{

/*0:Buffer_CANNODE_0_Tx_Std_MailBox_1*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_CANNODE_0_Tx_Std_MailBox_1]}
,
/*1:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_1*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_1]}
,
/*2:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_10*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_10]}
,
/*3:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_11*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_11]}
,
/*4:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_12*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_12]}
,
/*5:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_13*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_13]}
,
/*6:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_14*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_14]}
,
/*7:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_15*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_15]}
,
/*8:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_16*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_16]}
,
/*9:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_17*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_17]}
,
/*10:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_2*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_2]}
,
/*11:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_29*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_29]}
,
/*12:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_8*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_8]}
,
/*13:Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_9*/
{/*(0)*/&CanIf_HthGen_a[CanIf_Hth_CustId_ECP_G_H2CB_Controller_Tx_Ext_MailBox_9]}
};

#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



/*                                  CANIF TXPDU CONFIG STRUCTURE       
 * Structure contains following members:
 *{
 * (0)*CanIf_TxBufferConfigPt
 *#if(CANIF_METADATA_SUPPORT == STD_ON)
 * (1)TxPduCanIdMask
 * (2)MetaDataLength          
 *#endif
 * (3)TxPduId
 * (4)TxPduTargetPduId       
 * (5)TxPduType                
 * (6)TxPduCanIdType
 * (7)TxPduTxUserUL
 * (8)Function pointer to TxPduTxUserULName
 * (9)TxPduCanId
 *
 *#if(CANIF_RB_NODE_CALIBRATION == STD_ON)
 *(10) getTxPduCanId
 *#endif
 *
 *#if (CANIF_PUBLIC_PN_SUPPORT == STD_ON)
 * (11)TxPduPnFilterPdu
 *#endif
 *
 *#if (CANIF_READTXPDU_NOTIFY_STATUS_API == STD_ON)
 * (12)TxPduReadNotifyStatus
 *#endif
 *
 *#if(CANIF_TRIGGERTRANSMIT_SUPPORT== STD_ON)
 * (13)Function pointer to UserTriggerTransmitName
 * (14)TxPduTriggerTransmit
 *#endif
 *
 *#if(CANIF_RB_NODE_CALIBRATION == STD_ON)
 *(15)getTxPduDlc
 *#endif
 *
 *(16)TxTruncEnabled
 *(17)TxPduLength
 *}
 */  


#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
                              

static const CanIf_Cfg_TxPduConfig_tst CanIf_TxPduGen_a[]=
{

/*0:FlowControl_USDT_Resp_BootMode_From_ECP_G_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_1],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_FlowControl_USDT_Resp_BootMode_From_ECP_G_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_FD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAFCA1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*1:FlowControl_USDT_Resp_BootMode_From_ECP_G_FD_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_2],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_FlowControl_USDT_Resp_BootMode_From_ECP_G_FD_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_FD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAFCA1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/64u}
,
/*2:Phy_USDT_Resp_F_ECP_G_To_ONSTAR_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_8],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_ONSTAR_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF3A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*3:Phy_USDT_Resp_F_ECP_G_To_TestTool2_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_9],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool2_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF2A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*4:Phy_USDT_Resp_F_ECP_G_To_TestTool2_FD_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_10],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool2_FD_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_FD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF2A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/64u}
,
/*5:Phy_USDT_Resp_F_ECP_G_To_TestTool4_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_11],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool4_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF4A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*6:Phy_USDT_Resp_F_ECP_G_To_TestTool4_FD_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_12],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool4_FD_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_FD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF4A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/64u}
,
/*7:Phy_USDT_Resp_F_ECP_G_To_TestTool5_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_13],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool5_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF5A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*8:Phy_USDT_Resp_F_ECP_G_To_TestTool5_FD_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_14],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool5_FD_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_FD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF5A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/64u}
,
/*9:Phy_USDT_Resp_F_ECP_G_To_TestTool6_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_15],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool6_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF6A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*10:Phy_USDT_Resp_F_ECP_G_To_TestTool_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_16],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF1A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
,
/*11:Phy_USDT_Resp_F_ECP_G_To_TestTool_FD_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_17],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool_FD_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_FD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x14DAF1A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/64u}
,
/*12:UDS_Tx_Phys_Id_0x7EF_CANNODE_0*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_CANNODE_0_Tx_Std_MailBox_1],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_UDS_Tx_Phys_Id_0x7EF_CANNODE_0, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_Phys_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/STANDARD_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x709   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ TRUE ,/*TxPduLength*/8u}
,
/*13:USDT_Resp_From_ECP_G_OBD_ECP_G_H2CB_Controller*/

{ /*CanIf_TxBufferConfigPtr*/&CanIf_TxBufferGen_a[CanIf_Buffer_CustId_Buffer_ECP_G_H2CB_Controller_Tx_Ext_MailBox_29],    /*TxPduId*/CanIfConf_CanIfTxPduCfg_USDT_Resp_From_ECP_G_OBD_ECP_G_H2CB_Controller, /*TxPduTargetPduId*/ CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_CanTp2CanIf , 
/*TxPduType*/CANIF_STATIC, /*TxPduCanIdType*/EXTENDED_CAN,   /*TxPduTxUserUL*/CAN_TP,      /*UserTxConfirmation*/&CanTp_TxConfirmation, /*TxPduCanId*/ 0x18DAF1A1   , /*TxPduReadNotifyStatus*/ FALSE    ,/*TxTruncEnabled*/ FALSE,/*TxPduLength*/8u}
};


#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
/*=====================================================================================================================
 *=====================================================================================================================
 *=====================================================================================================================
 */











#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"

static const CanIf_Cfg_Hrhtype_tst CanIf_Prv_HrhConfig_tacst[22] =
{
          /*HrhInfo_e,    PduIdx_t,  NumRxPdus_u32,  HrhRangeMask_b,  ControllerId_u8 , CanId_t*/
    
/*0: CANNODE_0_Rx_Std_MailBox_1*/
    {CANIF_PRV_FULL_E,       0u,             1u,            FALSE,           0u    ,   1793u       },
/*1: CANNODE_0_Rx_Std_MailBox_2*/
    {CANIF_PRV_FULL_E,       1u,             1u,            FALSE,           0u    ,   2015u       },
/*2: ECP_G_H2CB_Controller_Rx_Ext_MailBox_1*/
    {CANIF_PRV_FULL_E,       4u,             1u,            FALSE,           1u    ,   282853107u       },
/*3: ECP_G_H2CB_Controller_Rx_Ext_MailBox_2*/
    {CANIF_PRV_FULL_E,       6u,             1u,            FALSE,           1u    ,   282853106u       },
/*4: ECP_G_H2CB_Controller_Rx_Ext_MailBox_3*/
    {CANIF_PRV_FULL_E,       7u,             1u,            FALSE,           1u    ,   282853108u       },
/*5: ECP_G_H2CB_Controller_Rx_Ext_MailBox_4*/
    {CANIF_PRV_FULL_E,       8u,             1u,            FALSE,           1u    ,   282853109u       },
/*6: ECP_G_H2CB_Controller_Rx_Ext_MailBox_5*/
    {CANIF_PRV_FULL_E,       9u,             1u,            FALSE,           1u    ,   282853110u       },
/*7: ECP_G_H2CB_Controller_Rx_Ext_MailBox_6*/
    {CANIF_PRV_FULL_E,       5u,             1u,            FALSE,           1u    ,   282853105u       },
/*8: ECP_G_H2CB_Controller_Rx_Std_MailBox_13*/
    {CANIF_PRV_FULL_E,       2u,             1u,            FALSE,           1u    ,   1719u       },
/*9: ECP_G_H2CB_Controller_Rx_Std_MailBox_14*/
    {CANIF_PRV_FULL_E,       3u,             1u,            FALSE,           1u    ,   1719u       },
/*10: ECP_G_H2CB_Controller_Rx_Ext_MailBox_15*/
    {CANIF_PRV_FULL_E,       10u,             1u,            FALSE,           1u    ,   349872627u       },
/*11: ECP_G_H2CB_Controller_Rx_Ext_MailBox_16*/
    {CANIF_PRV_FULL_E,       12u,             1u,            FALSE,           1u    ,   349872626u       },
/*12: ECP_G_H2CB_Controller_Rx_Ext_MailBox_17*/
    {CANIF_PRV_FULL_E,       13u,             1u,            FALSE,           1u    ,   349872626u       },
/*13: ECP_G_H2CB_Controller_Rx_Ext_MailBox_18*/
    {CANIF_PRV_FULL_E,       14u,             1u,            FALSE,           1u    ,   349872628u       },
/*14: ECP_G_H2CB_Controller_Rx_Ext_MailBox_19*/
    {CANIF_PRV_FULL_E,       15u,             1u,            FALSE,           1u    ,   349872628u       },
/*15: ECP_G_H2CB_Controller_Rx_Ext_MailBox_20*/
    {CANIF_PRV_FULL_E,       16u,             1u,            FALSE,           1u    ,   349872629u       },
/*16: ECP_G_H2CB_Controller_Rx_Ext_MailBox_21*/
    {CANIF_PRV_FULL_E,       17u,             1u,            FALSE,           1u    ,   349872629u       },
/*17: ECP_G_H2CB_Controller_Rx_Ext_MailBox_22*/
    {CANIF_PRV_FULL_E,       18u,             1u,            FALSE,           1u    ,   349872630u       },
/*18: ECP_G_H2CB_Controller_Rx_Ext_MailBox_23*/
    {CANIF_PRV_FULL_E,       11u,             1u,            FALSE,           1u    ,   349872625u       },
/*19: ECP_G_H2CB_Controller_Rx_Ext_MailBox_24*/
    {CANIF_PRV_FULL_E,       19u,             1u,            FALSE,           1u    ,   349872625u       },
/*20: ECP_G_H2CB_Controller_Rx_Ext_MailBox_30*/
    {CANIF_PRV_FULL_E,       20u,             1u,            FALSE,           1u    ,   417018865u       },
/*21: ECP_G_H2CB_Controller_Rx_Ext_MailBox_31*/
    {CANIF_PRV_FULL_E,       21u,             1u,            FALSE,           1u    ,   416981489u       }
};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"







#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
static const CanIf_Cfg_RxPduType_tst CanIf_Prv_RxPduConfig_tacst[22]=
{   
   /*RxPduReadNotifyReadDataStatus_u8       IndexForUL_u8   CanIdtype_u8    RxPduDlc_u8      RxPduCanId      Hrhref_t    RxPduTargetId_t 	*/
    
    /*0:UDS_Rx_Phys_Id_0x7E7_CANNODE_0*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x20u,            1u,         1793u,       0,         CanTpConf_CanTpRxNPdu_Phys_CanIf2CanTp            },
    /*1:UDS_Rx_Func_Id_0x7DF_CANNODE_0*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x20u,            1u,         2015u,       1,         CanTpConf_CanTpRxNPdu_Func_CanIf2CanTP            },
    /*2:Phy_USDT_Req_BootMode_To_ECP_G_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x20u,            8u,         1719u,       8,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phys_USDT_Req_BootMode_To_ECP_E_CanIf2CanTp            },
    /*3:Phy_USDT_Req_BootMode_To_ECP_G_FD_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x31u,            64u,         1719u,       9,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*4:Func_USDT_Req_to_All_F_ONSTAR_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            8u,         282853107u,       2,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_ONSTAR_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*5:Func_USDT_Req_to_All_F_TestTool_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            8u,         282853105u,       7,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*6:Func_USDT_Req_to_All_F_TestTool2_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            8u,         282853106u,       3,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool2_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*7:Func_USDT_Req_to_All_F_TestTool4_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            8u,         282853108u,       4,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool4_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*8:Func_USDT_Req_to_All_F_TestTool5_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            8u,         282853109u,       5,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool5_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*9:Func_USDT_Req_to_All_F_TestTool6_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            8u,         282853110u,       6,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool6_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*10:Phy_USDT_Req_to_ECP_G_F_ONSTAR_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         349872627u,       10,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*11:Phy_USDT_Req_to_ECP_G_F_TestTool_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         349872625u,       18,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*12:Phy_USDT_Req_to_ECP_G_F_TestTool2_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         349872626u,       11,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*13:Phy_USDT_Req_to_ECP_G_F_TestTool2_FD_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            64u,         349872626u,       12,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*14:Phy_USDT_Req_to_ECP_G_F_TestTool4_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         349872628u,       13,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*15:Phy_USDT_Req_to_ECP_G_F_TestTool4_FD_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            64u,         349872628u,       14,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*16:Phy_USDT_Req_to_ECP_G_F_TestTool5_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         349872629u,       15,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*17:Phy_USDT_Req_to_ECP_G_F_TestTool5_FD_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            64u,         349872629u,       16,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*18:Phy_USDT_Req_to_ECP_G_F_TestTool6_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         349872630u,       17,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*19:Phy_USDT_Req_to_ECP_G_F_TestTool_FD_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x33,            64u,         349872625u,       19,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*20:USDT_OBD_Functional_Request_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         417018865u,       20,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_USDT_OBD_Functional_Request_ECP_E_PCB_Controller_CanIf2CanTp            },
    /*21:USDT_Req_to_ECP_G_OBD_ECP_G_H2CB_Controller*/
    {
        CANIF_READ_NOTIFSTATUS,     2u,           0x22,            8u,         416981489u,       21,         CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_CanIf2CanTp            }
};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"


















/* Array for mapping Hoh Id(CanObjectId) and Hrh */
static const uint16 CanIf_CFG_HrhIdMapping_au16[] =
{/*0:CANNODE_0_Rx_Std_MailBox_1*/
0,
/*1:CANNODE_0_Rx_Std_MailBox_2*/
1,
/*2:ECP_G_H2CB_Controller_Rx_Ext_MailBox_1*/
2,
/*3:ECP_G_H2CB_Controller_Rx_Ext_MailBox_2*/
3,
/*4:ECP_G_H2CB_Controller_Rx_Ext_MailBox_3*/
4,
/*5:ECP_G_H2CB_Controller_Rx_Ext_MailBox_4*/
5,
/*6:ECP_G_H2CB_Controller_Rx_Ext_MailBox_5*/
6,
/*7:ECP_G_H2CB_Controller_Rx_Ext_MailBox_6*/
7,
/*8:ECP_G_H2CB_Controller_Rx_Std_MailBox_13*/
8,
/*9:ECP_G_H2CB_Controller_Rx_Std_MailBox_14*/
9,
/*10:ECP_G_H2CB_Controller_Rx_Ext_MailBox_15*/
10,
/*11:ECP_G_H2CB_Controller_Rx_Ext_MailBox_16*/
11,
/*12:ECP_G_H2CB_Controller_Rx_Ext_MailBox_17*/
12,
/*13:ECP_G_H2CB_Controller_Rx_Ext_MailBox_18*/
13,
/*14:ECP_G_H2CB_Controller_Rx_Ext_MailBox_19*/
14,
/*15:ECP_G_H2CB_Controller_Rx_Ext_MailBox_20*/
15,
/*16:ECP_G_H2CB_Controller_Rx_Ext_MailBox_21*/
16,
/*17:ECP_G_H2CB_Controller_Rx_Ext_MailBox_22*/
17,
/*18:ECP_G_H2CB_Controller_Rx_Ext_MailBox_23*/
18,
/*19:ECP_G_H2CB_Controller_Rx_Ext_MailBox_24*/
19,
/*20:ECP_G_H2CB_Controller_Rx_Ext_MailBox_30*/
20,
/*21:ECP_G_H2CB_Controller_Rx_Ext_MailBox_31*/
21,
/*22:CANNODE_0_Tx_Std_MailBox_1*/
CANIF_INVALID_ID,
/*23:ECP_G_H2CB_Controller_Tx_Ext_MailBox_1*/
CANIF_INVALID_ID,
/*24:ECP_G_H2CB_Controller_Tx_Ext_MailBox_2*/
CANIF_INVALID_ID,
/*25:ECP_G_H2CB_Controller_Tx_Ext_MailBox_8*/
CANIF_INVALID_ID,
/*26:ECP_G_H2CB_Controller_Tx_Ext_MailBox_9*/
CANIF_INVALID_ID,
/*27:ECP_G_H2CB_Controller_Tx_Ext_MailBox_10*/
CANIF_INVALID_ID,
/*28:ECP_G_H2CB_Controller_Tx_Ext_MailBox_11*/
CANIF_INVALID_ID,
/*29:ECP_G_H2CB_Controller_Tx_Ext_MailBox_12*/
CANIF_INVALID_ID,
/*30:ECP_G_H2CB_Controller_Tx_Ext_MailBox_13*/
CANIF_INVALID_ID,
/*31:ECP_G_H2CB_Controller_Tx_Ext_MailBox_14*/
CANIF_INVALID_ID,
/*32:ECP_G_H2CB_Controller_Tx_Ext_MailBox_15*/
CANIF_INVALID_ID,
/*33:ECP_G_H2CB_Controller_Tx_Ext_MailBox_16*/
CANIF_INVALID_ID,
/*34:ECP_G_H2CB_Controller_Tx_Ext_MailBox_17*/
CANIF_INVALID_ID,
/*35:ECP_G_H2CB_Controller_Tx_Ext_MailBox_29*/
CANIF_INVALID_ID};



/* Array for mapping CanIfRxpduId accross the variant */
static const uint16 CanIf_CFG_RxPduIdMapping_au16[] =
{
/*0:UDS_Rx_Phys_Id_0x7E7_CANNODE_0*/
0,
/*1:UDS_Rx_Func_Id_0x7DF_CANNODE_0*/
1,
/*2:Phy_USDT_Req_BootMode_To_ECP_G_ECP_G_H2CB_Controller*/
2,
/*3:Phy_USDT_Req_BootMode_To_ECP_G_FD_ECP_G_H2CB_Controller*/
3,
/*4:Func_USDT_Req_to_All_F_ONSTAR_ECP_G_H2CB_Controller*/
4,
/*5:Func_USDT_Req_to_All_F_TestTool_ECP_G_H2CB_Controller*/
5,
/*6:Func_USDT_Req_to_All_F_TestTool2_ECP_G_H2CB_Controller*/
6,
/*7:Func_USDT_Req_to_All_F_TestTool4_ECP_G_H2CB_Controller*/
7,
/*8:Func_USDT_Req_to_All_F_TestTool5_ECP_G_H2CB_Controller*/
8,
/*9:Func_USDT_Req_to_All_F_TestTool6_ECP_G_H2CB_Controller*/
9,
/*10:Phy_USDT_Req_to_ECP_G_F_ONSTAR_ECP_G_H2CB_Controller*/
10,
/*11:Phy_USDT_Req_to_ECP_G_F_TestTool_ECP_G_H2CB_Controller*/
11,
/*12:Phy_USDT_Req_to_ECP_G_F_TestTool2_ECP_G_H2CB_Controller*/
12,
/*13:Phy_USDT_Req_to_ECP_G_F_TestTool2_FD_ECP_G_H2CB_Controller*/
13,
/*14:Phy_USDT_Req_to_ECP_G_F_TestTool4_ECP_G_H2CB_Controller*/
14,
/*15:Phy_USDT_Req_to_ECP_G_F_TestTool4_FD_ECP_G_H2CB_Controller*/
15,
/*16:Phy_USDT_Req_to_ECP_G_F_TestTool5_ECP_G_H2CB_Controller*/
16,
/*17:Phy_USDT_Req_to_ECP_G_F_TestTool5_FD_ECP_G_H2CB_Controller*/
17,
/*18:Phy_USDT_Req_to_ECP_G_F_TestTool6_ECP_G_H2CB_Controller*/
18,
/*19:Phy_USDT_Req_to_ECP_G_F_TestTool_FD_ECP_G_H2CB_Controller*/
19,
/*20:USDT_OBD_Functional_Request_ECP_G_H2CB_Controller*/
20,
/*21:USDT_Req_to_ECP_G_OBD_ECP_G_H2CB_Controller*/
21};











/* array of function pointer which provies Callback name to the UL*/
#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
static const CanIf_RxCbk_Prototype CanIf_Prv_ULName_ta__fct[] =
{
    {NULL_PTR},
    {NULL_PTR},
    {&CanTp_RxIndication},
    {NULL_PTR},
    {NULL_PTR},
    {NULL_PTR},
    {NULL_PTR},
    {NULL_PTR},
    
};
#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"










/* CANIF callback configuration */

#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"
const CanIf_CallbackFuncType CanIf_Callback =
{
   
    /*5: User_ControllerBusOff */
    &CanSM_ControllerBusOff,
    
    /* 6:User_ControllerModeIndication */
    &CanSM_ControllerModeIndication,
    /*7:User_ControllerErrorPassive*/
    
    
};

#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"









/*This mapping table is generated for finding invalid TxPduIs passed via CanIf APIs in Post-Build.
 *Size of the array is total number of Tx PDUs across the variants. Each element is the index of Tx Pdu config structure.
 * If a TxPdu is not present in this variant, an invalid value 0xFFFF is generated in the particular position.
 */
 
 #define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



static const uint16 CanIf_TxPduId_MappingTable[] = 
{
      
/*FlowControl_USDT_Resp_BootMode_From_ECP_G_ECP_G_H2CB_Controller*/
0,	      
/*FlowControl_USDT_Resp_BootMode_From_ECP_G_FD_ECP_G_H2CB_Controller*/
1,	      
/*Phy_USDT_Resp_F_ECP_G_To_ONSTAR_ECP_G_H2CB_Controller*/
2,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool2_ECP_G_H2CB_Controller*/
3,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool2_FD_ECP_G_H2CB_Controller*/
4,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool4_ECP_G_H2CB_Controller*/
5,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool4_FD_ECP_G_H2CB_Controller*/
6,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool5_ECP_G_H2CB_Controller*/
7,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool5_FD_ECP_G_H2CB_Controller*/
8,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool6_ECP_G_H2CB_Controller*/
9,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool_ECP_G_H2CB_Controller*/
10,	      
/*Phy_USDT_Resp_F_ECP_G_To_TestTool_FD_ECP_G_H2CB_Controller*/
11,	      
/*UDS_Tx_Phys_Id_0x7EF_CANNODE_0*/
12,	      
/*USDT_Resp_From_ECP_G_OBD_ECP_G_H2CB_Controller*/
13 
};  







#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"


/*This mapping table is generated for finding invalid CtrlIds passed via CanIf APIs in Post-Build.
 *Size of the array is total number of controllers across the variants. Each element is the index of Controller config structure.
 * If a CtrlId is not present in this variant, an invalid value 0xFF is generated in the particular position.
 */

#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



static const uint8 CanIf_CtrlId_MappingTable[] = 
{

/*CANNODE_0*/
0,	
/*ECP_G_H2CB_Controller*/
1 
};  






#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"



/* FC_VariationPoint_START */

/* FC_VariationPoint_END */


/*Configuration structure for __KW_COMMON*/


#define CANIF_START_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"

const CanIf_ConfigType CanIf_Config =
{
    
    /* HrhConfig_pcst */
    CanIf_Prv_HrhConfig_tacst,
    /* RxPduConfig_pcst */
    CanIf_Prv_RxPduConfig_tacst,
   /* NumCanRxPduId_t */
   22u,
   /*NumCanCtrl_u8*/
   2,
   /*NumCddRxPdus_t*/
   
   0,
   /*RxPduIdTable_Ptr*/
   &CanIf_CFG_RxPduIdMapping_au16[0],
   /*HrhPduIdTable_Ptr*/
   &CanIf_CFG_HrhIdMapping_au16[0],
   /*CfgSetIndex_u8*/
   0,
   &CanIf_TxPduGen_a[0u],             /*CanIf_TxPduConfigPtr*/
   &CanIf_TxBufferGen_a[0u],          /*CanIf_TxBufferConfigPtr*/
   &CanIf_CtrlGen_a[0u],              /*CanIf_CtrlConfigPtr*/
   14,      /*NumOfTxPdus*/
   14,        /*NumOfTxBuffers*/  
  &CanIf_TxPduId_MappingTable[0],      /*TxPduIdTable_Ptr*/
   &CanIf_CtrlId_MappingTable[0],
   /*RxAutosarUL_Ptr*/
   &CanIf_Prv_ULName_ta__fct[0] /* FC_VariationPoint_END */
     
};


#define CANIF_STOP_SEC_CONST_UNSPECIFIED
#include "CanIf_MemMap.h"









