

#ifndef CANTP_CFG_H
#define CANTP_CFG_H


#include "ComStack_Types.h"
#if (!defined(COMTYPE_AR_RELEASE_MAJOR_VERSION) || (COMTYPE_AR_RELEASE_MAJOR_VERSION != 4))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMTYPE_AR_RELEASE_MINOR_VERSION) || (COMTYPE_AR_RELEASE_MINOR_VERSION != 2))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/* Defines */

/* TRACE[SWS_CanTp_00267] CanTp Module/Version Information */
#define CANTP_VENDOR_ID                     (6u)
#define CANTP_MODULE_ID                     (35u)
#define CANTP_INSTANCE_ID                   (0u)

#define CANTP_AR_RELEASE_MAJOR_VERSION      (4u)
#define CANTP_AR_RELEASE_MINOR_VERSION      (2u)
#define CANTP_AR_RELEASE_REVISION_VERSION   (2u)
#define CANTP_SW_MAJOR_VERSION              (9u)
#define CANTP_SW_MINOR_VERSION              (0u)
#define CANTP_SW_PATCH_VERSION              (0u)

#define CANTP_ON                            (1u)
#define CANTP_OFF                           (0u)
#define CANTP_DEV_ERROR_DETECT              CANTP_ON
#define CANTP_VERSION_INFO_API 				CANTP_ON
#define CANTP_READ_PARAMETER_API     	   	CANTP_OFF
#define CANTP_CHANGE_PARAMETER_API          CANTP_OFF
#define CANTP_TRIGGER_TRANSMIT_API          CANTP_OFF
#define CANTP_TX_BURST_MODE                 CANTP_ON
#define CANTP_STRICT_BSCRTIMEOUT_CHECK      CANTP_OFF
#define CANTP_STRICTDLCCHECK				CANTP_OFF
#define CANTP_PAGE_CONFIRMATION             CANTP_OFF
#define CANTP_LEGACY_SHARED_FC_SUPPORT      CANTP_OFF
#define CANTP_FD_CALLOUT_SUPPORT            CANTP_OFF
#define CANTP_CANFD_SUPPORT                 CANTP_ON
#define CANTP_SCHM_SUPPORT                  CANTP_OFF
#define CANTP_FC_DISABLE_SUPPORT            CANTP_OFF
#define CANTP_CANTPLITE_SUPPORT             CANTP_OFF
#define CANTP_DYNAMIC_FC_SUPPORT            CANTP_OFF
#define CANTP_CYCLE_COUNTER                 CANTP_OFF
#define CanTp_FdCallOut                     
#define CANTP_PRE_COMPILE                   (0u)
#define CANTP_POST_BUILD_SELECTABLE         (1u)
#define CANTP_POST_BUILD_LOADABLE           (2u)
#define CANTP_VARIANT                       CANTP_PRE_COMPILE
#define CANTP_NO_OF_CANTPCONFIGSETS         (1u)
#define CANTP_BURST_QUEUE_SIZE              (8u)
#define CANTP_MAX_RX_CONNECTION_SIZE        (22u)
#define CANTP_MAX_TX_CONNECTION_SIZE        (14u)
#define CANTP_MAX_NO_OF_TX_NPDU                 (14u)
#define CANTP_MAX_CHANNEL_SIZE              (4u)
#define CANTP_MAX_NPDU_LENGTH               (64u)
#define CANTP_DEFAULT_STMIN_TICKS           (0u)
#define CANTP_INVALID_STMIN_TICKS           (12700001u)
#define CANTP_PADDING_BYTE                  (0xAAu)


/* Symbolic names for PduR */

/* To be used as CanTpTxSduId in CanTp_Transmit and CanTp_CancelTransmit Api */

#define CanTpConf_CanTpTxNSdu_UdsOnCan_Tx_Phy_0x7EF                             ((PduIdType)0)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_ECP_G_H2CB_Controller ((PduIdType)1)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_FD_ECP_G_H2CB_Controller ((PduIdType)2)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_G_H2CB_Controller ((PduIdType)3)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_G_H2CB_Controller ((PduIdType)4)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_G_H2CB_Controller ((PduIdType)5)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_G_H2CB_Controller ((PduIdType)6)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_G_H2CB_Controller ((PduIdType)7)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_USDT_Resp_From_ECP_MC_OBD_ECP_G_H2CB_Controller ((PduIdType)8)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_G_H2CB_Controller ((PduIdType)9)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_G_H2CB_Controller ((PduIdType)10)
#define CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_G_H2CB_Controller ((PduIdType)11)
#define CanTpConf_CanTpTxNSdu_UUdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_G_H2CBController ((PduIdType)12)
#define CanTpConf_CanTpTxNSdu_UUdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_G_H2CBController ((PduIdType)13)

/* To be used as id in CanTp_ChangeParameter and CanTp_ReadParameter Api */

#define CanTpConf_CanTpRxNSdu_UdsOnCan_Rx_Func_0x7DF                            ((PduIdType)0)
#define CanTpConf_CanTpRxNSdu_UdsOnCan_Rx_Phys_0x7E7                            ((PduIdType)1)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_BootMode_To_ECP_G_H2CB_Controller ((PduIdType)2)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_BootMode_To_FD_ECP_G_H2CB_Controller ((PduIdType)3)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_G_H2CB_Controller ((PduIdType)4)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_G_H2CB_Controller ((PduIdType)5)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_G_H2CB_Controller ((PduIdType)6)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_G_H2CB_Controller ((PduIdType)7)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_G_H2CB_Controller ((PduIdType)8)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_G_H2CB_Controller ((PduIdType)9)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_G_H2CB_Controller ((PduIdType)10)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_G_H2CB_Controller ((PduIdType)11)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_G_H2CB_Controller ((PduIdType)12)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_G_H2CB_Controller ((PduIdType)13)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_OBD_ECP_G_H2CB_Controller ((PduIdType)14)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_ONSTAR_ECP_G_H2CB_Controller ((PduIdType)15)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_USDT_OBD_Functional_Request_ECP_G_H2CB_Controller ((PduIdType)16)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool_ECP_G_H2CB_Controller ((PduIdType)17)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool2_ECP_G_H2CB_Controller ((PduIdType)18)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool4_ECP_G_H2CB_Controller ((PduIdType)19)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool5_ECP_G_H2CB_Controller ((PduIdType)20)
#define CanTpConf_CanTpRxNSdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool6_ECP_G_H2CB_Controller ((PduIdType)21)

/* Symbolic names for CanIf */

/* To be used as RxPduId in CanTp_RxIndication Api */

#define CanTpConf_CanTpRxNPdu_Func_CanIf2CanTP                                  ((PduIdType)0)
#define CanTpConf_CanTpRxNPdu_Phys_CanIf2CanTp                                  ((PduIdType)1)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phys_USDT_Req_BootMode_To_ECP_E_CanIf2CanTp ((PduIdType)2)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)3)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)4)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)5)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)6)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)7)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)8)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)9)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)10)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)11)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)12)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)13)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)14)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_ONSTAR_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)15)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_USDT_OBD_Functional_Request_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)16)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)17)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool2_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)18)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool4_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)19)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool5_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)20)
#define CanTpConf_CanTpRxNPdu_UdsOnPTCan_Rx_Func_USDT_Req_to_All_F_TestTool6_ECP_E_PCB_Controller_CanIf2CanTp ((PduIdType)21)

#define CanTpConf_CanTpRxFcNPdu_Phys_CanIf2CanTp                                ((PduIdType)1)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_BootMode_To_ECP_E_CanIf2CanTp ((PduIdType)2)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_BootMode_To_ECP_E_FD_CanIf2CanTp ((PduIdType)3)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_CanIf2CanTp ((PduIdType)4)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_CanIf2CanTp ((PduIdType)5)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_CanIf2CanTp ((PduIdType)6)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_CanIf2CanTp ((PduIdType)7)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_CanIf2CanTp ((PduIdType)8)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_CanIf2CanTp ((PduIdType)9)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_CanIf2CanTp ((PduIdType)10)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool6_CanIf2CanTp ((PduIdType)11)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_CanIf2CanTp ((PduIdType)12)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_CanIf2CanTp ((PduIdType)13)
#define CanTpConf_CanTpRxFcNPdu_UdsOnPTCan_Rx_USDT_Req_to_ECP_MC_OBD_ECP_E_CanIf2CanTp ((PduIdType)14)

/* To be used as TxPduId in CanTp_TxConfirmation Api */

#define CanTpConf_CanTpTxNPdu_Phys_CanTp2CanIf                                  ((PduIdType)0)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)1)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)2)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)3)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)4)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)5)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)6)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)7)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)8)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)9)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)10)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)11)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)12)
#define CanTpConf_CanTpTxNPdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)13)

#define CanTpConf_CanTpTxFcNPdu_Phys_CanTp2CanIf                                ((PduIdType)0)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phys_USDT_Req_BootMode_To_ECP_E_CanTp2CanIf ((PduIdType)1)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)2)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)3)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)4)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)5)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)6)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)7)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)8)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)9)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)10)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)11)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)12)
#define CanTpConf_CanTpTxFcNPdu_UdsOnPTCan_Tx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_CanTp2CanIf ((PduIdType)13)

/* Forward incomplete declaration for EcuM */

struct CanTp_ConfigStructType;
typedef struct CanTp_ConfigStructType CanTp_ConfigType;

extern const struct CanTp_ConfigStructType CanTp_Config;

/* Function like Macro definitions */
#define CanTp_Cfg_DlcCheck(SduLength, ExpectedLength) (((SduLength) >= (ExpectedLength)) ? (E_OK) : (E_NOT_OK))
#define CanTp_Cfg_GetUsToTicks(Us)                    (((Us) * 100u))


#endif /* CANTP_CFG_H */
