

/* Includes */
 
#include "CanTp.h"
#include "PduR_CanTp.h"

#include "CanTp_Timer.h"

#if (!defined(PDUR_AR_RELEASE_MAJOR_VERSION) || (PDUR_AR_RELEASE_MAJOR_VERSION != 4))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PDUR_AR_RELEASE_MINOR_VERSION) || (PDUR_AR_RELEASE_MINOR_VERSION != 2))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "CanIf.h"
#if (!defined(CANIF_AR_RELEASE_MAJOR_VERSION) || (CANIF_AR_RELEASE_MAJOR_VERSION != 4))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(CANIF_AR_RELEASE_MINOR_VERSION) || (CANIF_AR_RELEASE_MINOR_VERSION != 2))
#error "AUTOSAR minor version undefined or mismatched"
#endif


typedef TickType CanTp_TickType;
typedef uint8 CanTp_SduIdType;
typedef uint8 CanTp_ChannelIdType;
typedef void (*CanTp_GetSduPairType)(CanTp_SduIdType *TxSduId, CanTp_SduIdType *RxSduId, uint8 Address);



struct CanTp_RxPduStructType               /* Rx N-PDU to Connection Configuration Mapping Structure */
{
    const CanTp_SduIdType RxSduId;         /* RxSdu for combination of N-PDU and N-Ta */
    const CanTp_SduIdType TxSduId;         /* TxSdu for combination of N-PDU and N-Sa */
    const CanTp_GetSduPairType GetSduPair;
};

struct CanTp_TxSduStructType               /* TxConnection Configuration Structure */
{
    const uint8 TX_DL;                     /* Max CAN_DL of Tx */
    const uint8 BitFields;                 /* 4:IsTcDisabled|3:IsPadingOn|2:IsFunctional|1:IsFcDisabled|0:IsFdEnabled */
    const uint8 Address;                   /* Extended/Mixed Address to be used during transmission */
    const uint8 AddressFormatId;           /* Addressing Format Identifier */
    const uint8 TimeOutId;                 /* Timeout Index for this Connection in CanTp_TimeOut */
    const CanTp_ChannelIdType ChannelId;   /* Index of RAM Channel used by this connection */
    const PduIdType TxConfirmationId;      /* Transmit Confirmation Id for SF/FF/CF Frame */
    const PduIdType TxPduId;               /* Transmit N-PDU Id for this Connection */
    const PduIdType PduRPduHandleId;       /* Identifier to be used for PduR Api calls */
};

struct CanTp_RxSduStructType               /* RxConnection Configuration Structure */
{
    const uint8 BitFields;                 /* 3:IsPadingOn|2:IsFunctional|1:IsFcDisabled|0:IsFdEnabled */
    const uint8 Address;                   /* Extended/Mixed Address to be used during reception */
    const uint8 AddressFormatId;           /* Addressing Format Identifier */
    const uint8 TimeOutId;                 /* Timeout Index for this Connection in CanTp_TimeOut */
    const uint8 ParamId;                   /* Rx Conn. STmin/BS/FcWaitMax Index for this connection. */
    const CanTp_ChannelIdType ChannelId;   /* Index of RAM Channel used by this connection */
    const PduIdType TxConfirmationId;      /* Transmit Confirmation Id for FC Frame */
    const PduIdType TxPduId;               /* Transmit FC relevant N-PDU Id for this Connection */
    const PduIdType PduRPduHandleId;       /* Identifier to be used for PduR Api calls */
};
 
struct CanTp_TimeOutStructType             /* TimeOut Configuration Structure */
{
    const CanTp_TickType AsArTicks;
    const CanTp_TickType BsBrTicks;
    const CanTp_TickType CsCrTicks;
};

struct CanTp_ParamStructType               /* RxConnection Specific left overs Configuration Structure */
{
    const uint8 Param[2];                  /* Param[0] is for STMin and Param[1] is for BS */
    const uint16 FcWaitMax;
};

struct CanTp_ConfigStructType
{
    
    const CanTp_ChannelIdType NumberOfChannels;
    const  PduIdType NumberOfRxPdus;
    const  PduIdType NumberOfTxPdus;
    const CanTp_SduIdType NumberOfRxSdus;
    const CanTp_SduIdType NumberOfTxSdus;
    
    const struct CanTp_RxPduStructType *RxPdu;
    const struct CanTp_TxSduStructType *TxSdu;
    const struct CanTp_RxSduStructType *RxSdu;
    const struct CanTp_TimeOutStructType *TimeOut;
    const struct CanTp_ParamStructType *Param;
};



/* CanIf HandleId import */

#define CANTP_IF_PDU_ID_00000     CanIfConf_CanIfTxPduCfg_UDS_Tx_Phys_Id_0x7EF_CANNODE_0
#define CANTP_IF_PDU_ID_00001     CanIfConf_CanIfTxPduCfg_FlowControl_USDT_Resp_BootMode_From_ECP_G_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00002     CanIfConf_CanIfTxPduCfg_FlowControl_USDT_Resp_BootMode_From_ECP_G_FD_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00003     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_ONSTAR_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00004     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00005     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool4_FD_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00006     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool6_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00007     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool_FD_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00008     CanIfConf_CanIfTxPduCfg_USDT_Resp_From_ECP_G_OBD_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00009     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool2_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00010     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool2_FD_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00011     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool4_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00012     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool5_ECP_G_H2CB_Controller
#define CANTP_IF_PDU_ID_00013     CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool5_FD_ECP_G_H2CB_Controller

#define CANTP_IF_FC_PDU_ID_00000  0
#define CANTP_IF_FC_PDU_ID_00001  CanIfConf_CanIfTxPduCfg_UDS_Tx_Phys_Id_0x7EF_CANNODE_0
#define CANTP_IF_FC_PDU_ID_00002  CanIfConf_CanIfTxPduCfg_FlowControl_USDT_Resp_BootMode_From_ECP_G_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00003  CanIfConf_CanIfTxPduCfg_FlowControl_USDT_Resp_BootMode_From_ECP_G_FD_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00004  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_ONSTAR_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00005  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00006  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool2_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00007  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool2_FD_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00008  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool4_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00009  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool4_FD_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00010  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool5_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00011  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool6_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00012  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool5_FD_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00013  CanIfConf_CanIfTxPduCfg_Phy_USDT_Resp_F_ECP_G_To_TestTool_FD_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00014  CanIfConf_CanIfTxPduCfg_USDT_Resp_From_ECP_G_OBD_ECP_G_H2CB_Controller
#define CANTP_IF_FC_PDU_ID_00015  0
#define CANTP_IF_FC_PDU_ID_00016  0
#define CANTP_IF_FC_PDU_ID_00017  0
#define CANTP_IF_FC_PDU_ID_00018  0
#define CANTP_IF_FC_PDU_ID_00019  0
#define CANTP_IF_FC_PDU_ID_00020  0
#define CANTP_IF_FC_PDU_ID_00021  0

/* PduR HandleId import */

#define CANTP_PDUR_DEST_ID_00000  PduRConf_PduRDestPdu_Dst_Dcm2CanTp_0x7EF
#define CANTP_PDUR_DEST_ID_00001  PduRConf_PduRDestPdu_FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00002  PduRConf_PduRDestPdu_FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00003  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00004  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00005  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00006  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00007  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00008  PduRConf_PduRDestPdu_USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00009  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00010  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00011  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00012  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_PduR2CanTp
#define CANTP_PDUR_DEST_ID_00013  PduRConf_PduRDestPdu_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_PduR2CanTp

#define CANTP_PDUR_SRC_ID_00000   PduRConf_PduRSrcPdu_Src_CanTp2Dcm_0x7DF
#define CANTP_PDUR_SRC_ID_00001   PduRConf_PduRSrcPdu_Src_CanTp2Dcm_0x7E7
#define CANTP_PDUR_SRC_ID_00002   PduRConf_PduRSrcPdu_Phy_USDT_Req_BootMode_To_ECP_E_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00003   PduRConf_PduRSrcPdu_Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00004   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00005   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00006   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00007   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00008   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00009   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00010   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00011   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00012   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00013   PduRConf_PduRSrcPdu_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00014   PduRConf_PduRSrcPdu_USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00015   PduRConf_PduRSrcPdu_Func_USDT_Req_to_All_F_ONSTAR_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00016   PduRConf_PduRSrcPdu_USDT_OBD_Functional_Request_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00017   PduRConf_PduRSrcPdu_Func_USDT_Req_to_All_F_TestTool_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00018   PduRConf_PduRSrcPdu_Func_USDT_Req_to_All_F_TestTool2_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00019   PduRConf_PduRSrcPdu_Func_USDT_Req_to_All_F_TestTool4_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00020   PduRConf_PduRSrcPdu_Func_USDT_Req_to_All_F_TestTool5_ECP_E_PCB_Controller_CanTp2PduR
#define CANTP_PDUR_SRC_ID_00021   PduRConf_PduRSrcPdu_Func_USDT_Req_to_All_F_TestTool6_ECP_E_PCB_Controller_CanTp2PduR

        
/* Function definitions */

#define CANTP_START_SEC_CONFIG_CODE
#include "CanTp_MemMap.h"


#define CANTP_STOP_SEC_CONFIG_CODE
#include "CanTp_MemMap.h"


/* ConfigSet Structure definitions */
 
#define CANTP_START_SEC_CONFIG_DATA_UNSPECIFIED
#include "CanTp_MemMap.h"


static const struct CanTp_RxPduStructType CanTp_RxPdu[22u] =
{    
    
    {  0,         22,        NULL_PTR                 },
    {  1,         0,         NULL_PTR                 },
    {  2,         1,         NULL_PTR                 },
    {  3,         2,         NULL_PTR                 },
    {  4,         3,         NULL_PTR                 },
    {  5,         4,         NULL_PTR                 },
    {  6,         9,         NULL_PTR                 },
    {  7,         10,        NULL_PTR                 },
    {  8,         11,        NULL_PTR                 },
    {  9,         5,         NULL_PTR                 },
    {  10,        12,        NULL_PTR                 },
    {  11,        6,         NULL_PTR                 },
    {  12,        13,        NULL_PTR                 },
    {  13,        7,         NULL_PTR                 },
    {  14,        8,         NULL_PTR                 },
    {  15,        22,        NULL_PTR                 },
    {  16,        22,        NULL_PTR                 },
    {  17,        22,        NULL_PTR                 },
    {  18,        22,        NULL_PTR                 },
    {  19,        22,        NULL_PTR                 },
    {  20,        22,        NULL_PTR                 },
    {  21,        22,        NULL_PTR                 } 
};

static const struct CanTp_TxSduStructType CanTp_TxSdu[14u] =
{
    {  0x8,  0x8,  0x0,  0,    0,    1,     0,     CANTP_IF_PDU_ID_00000, CANTP_PDUR_DEST_ID_00000 },
    {  0x8,  0x9,  0x0,  0,    1,    3,     1,     CANTP_IF_PDU_ID_00001, CANTP_PDUR_DEST_ID_00001 },
    {  0x40, 0x9,  0x0,  0,    1,    3,     2,     CANTP_IF_PDU_ID_00002, CANTP_PDUR_DEST_ID_00002 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     3,     CANTP_IF_PDU_ID_00003, CANTP_PDUR_DEST_ID_00003 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     4,     CANTP_IF_PDU_ID_00004, CANTP_PDUR_DEST_ID_00004 },
    {  0x40, 0x9,  0x0,  0,    1,    3,     5,     CANTP_IF_PDU_ID_00005, CANTP_PDUR_DEST_ID_00005 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     6,     CANTP_IF_PDU_ID_00006, CANTP_PDUR_DEST_ID_00006 },
    {  0x40, 0x9,  0x0,  0,    1,    3,     7,     CANTP_IF_PDU_ID_00007, CANTP_PDUR_DEST_ID_00007 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     8,     CANTP_IF_PDU_ID_00008, CANTP_PDUR_DEST_ID_00008 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     9,     CANTP_IF_PDU_ID_00009, CANTP_PDUR_DEST_ID_00009 },
    {  0x40, 0x9,  0x0,  0,    1,    3,     10,    CANTP_IF_PDU_ID_00010, CANTP_PDUR_DEST_ID_00010 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     11,    CANTP_IF_PDU_ID_00011, CANTP_PDUR_DEST_ID_00011 },
    {  0x8,  0x8,  0x0,  0,    1,    3,     12,    CANTP_IF_PDU_ID_00012, CANTP_PDUR_DEST_ID_00012 },
    {  0x40, 0x9,  0x0,  0,    1,    3,     13,    CANTP_IF_PDU_ID_00013, CANTP_PDUR_DEST_ID_00013 }
};

static const struct CanTp_RxSduStructType CanTp_RxSdu[22u] =
{
    {  0xC,  0x0,  0,    2,    0,    0,     0,     CANTP_IF_FC_PDU_ID_00000, CANTP_PDUR_SRC_ID_00000  },
    {  0x8,  0x0,  0,    3,    0,    0,     0,     CANTP_IF_FC_PDU_ID_00001, CANTP_PDUR_SRC_ID_00001  },
    {  0x9,  0x0,  0,    4,    0,    2,     1,     CANTP_IF_FC_PDU_ID_00002, CANTP_PDUR_SRC_ID_00002  },
    {  0x9,  0x0,  0,    4,    0,    2,     2,     CANTP_IF_FC_PDU_ID_00003, CANTP_PDUR_SRC_ID_00003  },
    {  0x8,  0x0,  0,    4,    0,    2,     3,     CANTP_IF_FC_PDU_ID_00004, CANTP_PDUR_SRC_ID_00004  },
    {  0x8,  0x0,  0,    4,    0,    2,     4,     CANTP_IF_FC_PDU_ID_00005, CANTP_PDUR_SRC_ID_00005  },
    {  0x8,  0x0,  0,    4,    0,    2,     9,     CANTP_IF_FC_PDU_ID_00006, CANTP_PDUR_SRC_ID_00006  },
    {  0x9,  0x0,  0,    4,    0,    2,     10,    CANTP_IF_FC_PDU_ID_00007, CANTP_PDUR_SRC_ID_00007  },
    {  0x8,  0x0,  0,    4,    0,    2,     11,    CANTP_IF_FC_PDU_ID_00008, CANTP_PDUR_SRC_ID_00008  },
    {  0x9,  0x0,  0,    4,    0,    2,     5,     CANTP_IF_FC_PDU_ID_00009, CANTP_PDUR_SRC_ID_00009  },
    {  0x8,  0x0,  0,    4,    0,    2,     12,    CANTP_IF_FC_PDU_ID_00010, CANTP_PDUR_SRC_ID_00010  },
    {  0x8,  0x0,  0,    4,    0,    2,     6,     CANTP_IF_FC_PDU_ID_00011, CANTP_PDUR_SRC_ID_00011  },
    {  0x9,  0x0,  0,    4,    0,    2,     13,    CANTP_IF_FC_PDU_ID_00012, CANTP_PDUR_SRC_ID_00012  },
    {  0x9,  0x0,  0,    4,    0,    2,     7,     CANTP_IF_FC_PDU_ID_00013, CANTP_PDUR_SRC_ID_00013  },
    {  0x8,  0x0,  0,    4,    0,    2,     8,     CANTP_IF_FC_PDU_ID_00014, CANTP_PDUR_SRC_ID_00014  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00015, CANTP_PDUR_SRC_ID_00015  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00016, CANTP_PDUR_SRC_ID_00016  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00017, CANTP_PDUR_SRC_ID_00017  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00018, CANTP_PDUR_SRC_ID_00018  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00019, CANTP_PDUR_SRC_ID_00019  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00020, CANTP_PDUR_SRC_ID_00020  },
    {  0xC,  0x0,  0,    4,    0,    2,     0,     CANTP_IF_FC_PDU_ID_00021, CANTP_PDUR_SRC_ID_00021  }
};

static const struct CanTp_TimeOutStructType CanTp_TimeOut[5u] =
{
{   2500000,            2500000,            100000     },
{   2500000,            2500000,            5100000    },
{   15000000,           6000000,            25000000   },
{   2500000,            0,                  2500000    },
{   2500000,            2500000,            15000000   }
};

static const struct CanTp_ParamStructType CanTp_Param[1u] =
{
    {{ 0x0,      0x0,      },     0x0       }
};

const struct CanTp_ConfigStructType CanTp_Config = 
{ 
     
    4,
    22,
    14,
    22,
    14,
       
    &CanTp_RxPdu[0],
    &CanTp_TxSdu[0],
    &CanTp_RxSdu[0],
    &CanTp_TimeOut[0],
    &CanTp_Param[0]
};
 
#define CANTP_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include "CanTp_MemMap.h"


