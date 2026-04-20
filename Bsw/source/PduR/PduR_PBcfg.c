

 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: PduR  / AR42.10.0.0                Module Package Version
 * $Editor_____: ISOLAR-A/B 9.1_9.1.0                Tool Version
 * $Model______: 2.3.0.4                ECU Parameter Definition Version
 *
 
 </VersionHead>*/


#include "PduR_PBcfg.h"


#include "PduR_LoTp.h"

#include "PduR_UpTp.h"

#include "PduR_Mc.h"
#include "PduR_Gw.h"


#include "PduR_Gw_Cfg.h"
/* Generating PbCfg_c::PduR_UpIfToLo_PBcfg_c::upIf_To_Lo */
/* Generating PbCfg_c::PduR_UpTpToLo_PBcfg_c::upTp_To_Lo */
            

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
#if defined(PDUR_CONFIG_SINGLE_TPTX_LO)
#define PduR_DcmToLo NULL_PTR
#else
static const PduR_RT_UpToLo PduR_DcmToLo[] = {
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_FlowControl_USDT_Resp_BootMode_From_FD_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UUdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_G_H2CBController, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UUdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_G_H2CBController, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnCan_Tx_Phy_0x7EF, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit },    /*UDS_Tx_Phys_Id_0x7EF_CANNODE_0_Phys_Dcm2PduR*/
    { CanTpConf_CanTpTxNSdu_UdsOnPTCan_Tx_USDT_Resp_From_ECP_MC_OBD_ECP_G_H2CB_Controller, (PduR_loTransmitFP)PduR_RF_CanTp_Transmit, (PduR_loCancelTransmitFP)PduR_RF_CanTp_CancelTransmit }    /*USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_Dcm2PduR*/

};
#endif /* PDUR_CONFIG_SINGLE_IFTX_LO */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"


/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
static const PduIdType PduR_DcmToLoMapTable[] = 
{ 
           
    /*FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_Dcm2CanTp 0 */
    0        ,	      
    /*FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_Dcm2CanTp 1 */
    1        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_Dcm2CanTp 2 */
    2        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_Dcm2CanTp 3 */
    3        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_Dcm2CanTp 4 */
    4        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_Dcm2CanTp 5 */
    5        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_Dcm2CanTp 6 */
    6        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_Dcm2CanTp 7 */
    7        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_Dcm2CanTp 8 */
    8        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_Dcm2CanTp 9 */
    9        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_Dcm2CanTp 10 */
    10        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_Dcm2CanTp 11 */
    11        ,	      
    /*Dcm2CanTp_0x7EF 12 */
    12        ,	      
    /*USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_Dcm2CanTp 13 */
    13         
};  

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
/* Generating PbCfg_c::PduR_LoIfRxToUp_PBcfg_c::loIfRx_To_Up */
/* Generating PbCfg_c::PduR_LoIfDTxToUp_PBcfg_c::loIf_DTxToUp */
/* Generating PbCfg_c::PduR_LoIfTTxToUp_PBcfg_c::loIf_TTxToUp */
    
/* Generating PbCfg_c::PduR_LoTpRxToUp_PBcfg_c::loTpRx_To_Up */

        
            

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
#if defined ( PDUR_CONFIG_SINGLE_TPRX )
#define PduR_CanTpRxToUp   NULL_PTR
#else
static const PduR_RT_LoTpRxToUp PduR_CanTpRxToUp[] = {
    {DcmConf_DcmDslProtocolRx_Func_USDT_Req_to_All_F_ONSTAR_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Func_USDT_Req_to_All_F_ONSTAR_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Func_USDT_Req_to_All_F_TestTool2_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Func_USDT_Req_to_All_F_TestTool2_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Func_USDT_Req_to_All_F_TestTool4_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Func_USDT_Req_to_All_F_TestTool4_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Func_USDT_Req_to_All_F_TestTool5_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Func_USDT_Req_to_All_F_TestTool5_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Func_USDT_Req_to_All_F_TestTool6_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Func_USDT_Req_to_All_F_TestTool6_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Func_USDT_Req_to_All_F_TestTool_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Func_USDT_Req_to_All_F_TestTool_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_BootMode_To_ECP_E_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_BootMode_To_ECP_E_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_UDS_Rx_Func_Id_0x7DF_CANNODE_0_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_Rx_Func_Id_0x7DF_CANNODE_0_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_UDS_Rx_Phys_Id_0x7E7_CANNODE_0_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*UDS_Rx_Phys_Id_0x7E7_CANNODE_0_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_USDT_OBD_Functional_Request_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication },   /*USDT_OBD_Functional_Request_ECP_E_PCB_Controller_CanTp2PduR*/
    {DcmConf_DcmDslProtocolRx_USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_PduR2Dcm, (PduR_upTpStartOfReceptionFP) PduR_RF_Dcm_StartOfReception,(PduR_upTpProvideRxBufFP) PduR_RF_Dcm_CopyRxData,(PduR_upTpRxIndicationFP) PduR_RF_Dcm_TpRxIndication }    /*USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_CanTp2PduR*/
};
#endif  /* PDUR_CONFIG_SINGLE_TPRX */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"




/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
static const PduIdType PduR_CanTpRxToUpMapTable[] = 
{ 
           
    /*Func_USDT_Req_to_All_F_ONSTAR_ECP_E_PCB_Controller_CanTp2Dcm 0 */
    0        ,	      
    /*Func_USDT_Req_to_All_F_TestTool2_ECP_E_PCB_Controller_CanTp2Dcm 1 */
    1        ,	      
    /*Func_USDT_Req_to_All_F_TestTool4_ECP_E_PCB_Controller_CanTp2Dcm 2 */
    2        ,	      
    /*Func_USDT_Req_to_All_F_TestTool5_ECP_E_PCB_Controller_CanTp2Dcm 3 */
    3        ,	      
    /*Func_USDT_Req_to_All_F_TestTool6_ECP_E_PCB_Controller_CanTp2Dcm 4 */
    4        ,	      
    /*Func_USDT_Req_to_All_F_TestTool_ECP_E_PCB_Controller_CanTp2Dcm 5 */
    5        ,	      
    /*Phy_USDT_Req_BootMode_To_ECP_E_ECP_E_PCB_Controller_CanTp2Dcm 6 */
    6        ,	      
    /*Phy_USDT_Req_BootMode_To_ECP_E_FD_ECP_E_PCB_Controller_CanTp2Dcm 7 */
    7        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_ONSTAR_ECP_E_PCB_Controller_CanTp2Dcm 8 */
    8        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool2_ECP_E_PCB_Controller_CanTp2Dcm 9 */
    9        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool2_FD_ECP_E_PCB_Controller_CanTp2Dcm 10 */
    10        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool4_ECP_E_PCB_Controller_CanTp2Dcm 11 */
    11        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool4_FD_ECP_E_PCB_Controller_CanTp2Dcm 12 */
    12        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool5_ECP_E_PCB_Controller_CanTp2Dcm 13 */
    13        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool5_FD_ECP_E_PCB_Controller_CanTp2Dcm 14 */
    14        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool6_ECP_E_PCB_Controller_CanTp2Dcm 15 */
    15        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool_ECP_E_PCB_Controller_CanTp2Dcm 16 */
    16        ,	      
    /*Phy_USDT_Req_to_ECP_MC_F_TestTool_FD_ECP_E_PCB_Controller_CanTp2Dcm 17 */
    17        ,	      
    /*CanTp2Dcm_0x7DF 18 */
    18        ,	      
    /*CanTp2Dcm_0x7E7 19 */
    19        ,	      
    /*USDT_OBD_Functional_Request_ECP_E_PCB_Controller_CanTp2Dcm 20 */
    20        ,	      
    /*USDT_Req_to_ECP_MC_OBD_ECP_E_PCB_Controller_CanTp2Dcm 21 */
    21         
};  

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"

        
        
    
/* Generating PbCfg_c::PduR_LoTpTxToUp_PBcfg_c::loTpTx_To_Up */
    

            

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
#if defined(PDUR_CONFIG_SINGLE_TPTX_UP )
#define PduR_CanTpTxToUp NULL_PTR
#else
static const PduR_RT_LoTpTxToUp PduR_CanTpTxToUp [] = {  
    { DcmConf_DcmDslProtocolTx_UDS_Tx_Phys_Id_0x7EF_CANNODE_0_Phys_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 0 src: UDS_Tx_Phys_Id_0x7EF_CANNODE_0_Phys_Dcm2PduR, dest : Dst_Dcm2CanTp_0x7EF */
    { DcmConf_DcmDslProtocolTx_FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 1 src: FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_Dcm2PduR, dest : FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 2 src: FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_Dcm2PduR, dest : FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 3 src: Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 4 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 5 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 6 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 7 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 8 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 9 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 10 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 11 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation },   /*Index: 12 src: Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_Dcm2PduR, dest : Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_PduR2CanTp */
    { DcmConf_DcmDslProtocolTx_USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_Dcm2PduR, (PduR_upTpProvideTxBufFP) PduR_RF_Dcm_CopyTxData,(PduR_upTpTxConfirmationFP) PduR_RF_Dcm_TpTxConfirmation }    /*Index: 13 src: USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_Dcm2PduR, dest : USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_PduR2CanTp */
};
#endif  /* PDUR_CONFIG_SINGLE_TPTX_UP */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"




/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
static const PduIdType PduR_CanTpTxToUpMapTable[] = 
{ 
           
    /*Dst_Dcm2CanTp_0x7EF 0 */
    0        ,	      
    /*FlowControl_USDT_Resp_BootMode_From_ECP_E_ECP_E_PCB_Controller_PduR2CanTp 1 */
    1        ,	      
    /*FlowControl_USDT_Resp_BootMode_From_ECP_E_FD_ECP_E_PCB_Controller_PduR2CanTp 2 */
    2        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_ONSTAR_ECP_E_PCB_Controller_PduR2CanTp 3 */
    3        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool2_ECP_E_PCB_Controller_PduR2CanTp 4 */
    4        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool2_FD_ECP_E_PCB_Controller_PduR2CanTp 5 */
    5        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool4_ECP_E_PCB_Controller_PduR2CanTp 6 */
    6        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool4_FD_ECP_E_PCB_Controller_PduR2CanTp 7 */
    7        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool5_ECP_E_PCB_Controller_PduR2CanTp 8 */
    8        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool5_FD_ECP_E_PCB_Controller_PduR2CanTp 9 */
    9        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool6_ECP_E_PCB_Controller_PduR2CanTp 10 */
    10        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool_ECP_E_PCB_Controller_PduR2CanTp 11 */
    11        ,	      
    /*Phy_USDT_Resp_F_ECP_MC_To_TestTool_FD_ECP_E_PCB_Controller_PduR2CanTp 12 */
    12        ,	      
    /*USDT_Resp_From_ECP_MC_OBD_ECP_E_PCB_Controller_PduR2CanTp 13 */
    13         
};  

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"

/* Generating PbCfg_c::PduR_Mc_UpTpToLo_PBcfg_c::mcUpTp_To_Lo */
/* Generating PbCfg_c::PduR_Mc_UpIfToLo_PBcfg_c::mcUpIf_To_Lo */
/* Generating PbCfg_c::PduR_Mc_GwToLo_PBcfg_c::DisplayPduR_mcGwToLo */
/* Generating PbCfg_c::PduR_GwIfTx_PBcfg_c::display_GwIfTx */

/* Generating PbCfg_c::PduR_GwIf_PBcfg_c::display_GwIf */
/* Generating PbCfg_c::PduR_Gw_IfBuf_PBcfg_c::PduR_gw_Buf_If_structure */
/*****   __KW_COMMON   ***********/

/* Generating PbCfg_c::PduR_Rpg_PBcfg_c::display_PduR_RPG*/



#if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0)



/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"

static const PduR_RPGInfoType PduR_RPGInfo[] = {

    {
     NULL_PTR,
     NULL_PTR,
     PDUR_RPGID_NULL,
     0,
     0
    },   /* PDUR_RPGID_NULL */

    
};

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
/* ------------------------------------------------------------------------ */
/* Begin section for constants */


/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_8

#include "PduR_MemMap.h"

/* Routing enable disbale flag to control routing. */
const boolean PduR_RPG_EnRouting[] =
{
  TRUE, /*PDUR_RPGID_NULL*/
  
};

/* ------------------------------------------------------------------------ */
/* End section for constants */


/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_8

#include "PduR_MemMap.h"

#endif /* #if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0) */


/* Generating PbCfg_c::PduR_Gw_TpBuf_PBcfg_c::PduR_gw_Buf_TP_structure*/

/*****   __KW_COMMON   ***********/
    /* Generating PbCfg_c::PduR_GwTp_PBcfg_c::display_GwTp */

    /* Generating PbCfg_c::PduR_RpgRxTp_PBcfg_c::display_RpgRxTp */


/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::PduR_BswLoCfg */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
static const PduR_LoTpConfig PduR_LoTpCfg[] = {
  {
    PduR_CanTpRxToUp,       /* CanTp */
    PduR_CanTpTxToUp,       /* CanTp */
    PduR_CanTpTxToUpMapTable,
    PduR_CanTpRxToUpMapTable,
    22,        /* CanTp RxToUp Number Of Entries*/
    14     /* CanTp TxToUp Number Of Entries*/
    }
  };

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"


/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::PduR_BswUpCfg */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
static const PduR_UpConfig PduR_UpTpCfg[] = {
  {
    NULL_PTR,       /* mcDcmToLo */    PduR_DcmToLo,     /* Dcm */
    PduR_DcmToLoMapTable,
    14      /* Dcm */
    }
  };

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"


/* Generating PbCfg_c::PduR_Cdd_PBcfg_c::PduR_CddCfg */


/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::PduR_BswUpToLoRxCfg */





    
/*
    These structures are generated by the code generator tool. Respective module's function names are generated
    only if it is present in the PduR_PbCfg.c file in any one of the entries.
*/


/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"


const PduR_loTransmitFuncType PduR_loTransmitTable[] =
{
    {&PduR_RF_CanTp_Transmit_Func}
};




const PduR_loCancelReceiveFuncType PduR_loCancelRxTable[] =
{
    {NULL_PTR}
};




const PduR_loCancelTransmitFuncType PduR_loCancelTransmitTable[] =
{
    {&PduR_RF_CanTp_CancelTransmit_Func}
};



const PduR_upIfRxIndicationFuncType PduR_upIfRxIndicationTable[] =
{
    {NULL_PTR}
};



const PduR_upIfTxConfirmationFuncType PduR_upIfTxConfirmationTable[] =
{
    {NULL_PTR}
};



const PduR_upIfTriggerTxFuncType PduR_upIfTriggerTxTable[] =
{
    {NULL_PTR}
};



const PduR_upTpCopyRxDataFuncType PduR_upTpCopyRxDataTable[] =
{
    {&PduR_RF_Dcm_CopyRxData_Func}
};



const PduR_upTpStartOfReceptionFuncType PduR_upTpStartOfReceptionTable[] =
{
    {&PduR_RF_Dcm_StartOfReception_Func}
};



const PduR_upTpRxIndicationFuncType PduR_upTpRxIndicationTable[] =
{
    {&PduR_RF_Dcm_TpRxIndication_Func}
};




const PduR_upTpCopyTxDataFuncType PduR_upTpCopyTxDataTable[] =
{
    {&PduR_RF_Dcm_CopyTxData_Func}
};



const PduR_upTpTxConfirmationFuncType PduR_upTpTxConfirmationTable[] =
{
    {&PduR_RF_Dcm_TpTxConfirmation_Func}
};






/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
/* Generating PbCfg_c::PduR_PbConfigType_PBcfg_c::pdur_PBConfigType */

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
const PduR_PBConfigType PduR_GlobalPBConfig = {
  (const PduR_CddConfig *) NULL_PTR,                                          /* PduR_CddCfg */
     (const PduR_LoTpConfig *) PduR_LoTpCfg,                                     /* Pointer to lowerlayer Tp config structure */
     (const PduR_LoIfDConfig *) NULL_PTR,                                        /* PduR_LoIfDCfg */
     (const PduR_LoIfTTConfig *) NULL_PTR,                                       /* PduR_LoIfTTCfg */
  (const PduR_UpConfig *) NULL_PTR,                                           /* PduR_UpIfCfg */
     (const PduR_UpConfig *) PduR_UpTpCfg,                                       /* Pointer to Upperlayer Tp config structure */
     (const PduR_MT_UpToLo *) NULL_PTR,                                          /* mcGwToLo */
     (const PduR_GT_IfTx *) NULL_PTR,                                            /* gwIfTx */
     (const PduR_GT_If *) NULL_PTR,                                              /* gwIf        */
     (const PduR_GT_Tp *) NULL_PTR,                                              /* GwTp */
     (const PduR_RPG_LoTpRxToUp *) NULL_PTR,                                     /* rpgTp */
#if defined(PDUR_TPGATEWAY_SUPPORT) && (PDUR_TPGATEWAY_SUPPORT != STD_OFF)
    (const PduR_GwTp_SessionListType * ) NULL_PTR, /*PduR_TpSession_Dynamic*/
#endif
#if defined(PDUR_MULTICAST_TO_IF_SUPPORT) && (PDUR_MULTICAST_TO_IF_SUPPORT != 0)
     (const PduR_UpIfTxConf_Config * ) PduR_UpIfTxConf_ConfigList,
#endif
#if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0)
     (const PduR_RPGInfoType * )        PduR_RPGInfo,        /* RoutingPathGroup ConfigInfo */
     (const boolean * )   PduR_RPG_EnRouting,  /* RoutingControl StatusInfo */
     (boolean * )  PduR_RPG_Status,        /*RAM status for each RPG*/
     (const PduR_RoutingPathGroupIdType *) PduR_RPGIdMappingTab,
     (PduR_RoutingPathGroupIdType)                              0,        /* Number of RPGs.*/
#endif
     (const PduR_UpTpToLoTpRxConfig *) NULL_PTR,                                 /* Pointer to PduR_UpTpToLoTpRxConfig structure for supporting Cancel Receive API */
0,                  /* PDUR_CONFIGURATION_ID */
0, /*Total no of Gw Tp Routing Path*/
0, /*Total no of Gw If Routing path*/
};

/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"





/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_START_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"
const PduR_ConfigType PduR_Config = {
    NULL_PTR    /* Void pointer initialised with null pointer as PduR_Config will not be used in case of PDUR_VARIANT_PRE_COMPILE */
};


/* ------------------------------------------------------------------------ */
/* Begin section for constants */

#define PDUR_STOP_SEC_CONFIG_DATA_UNSPECIFIED

#include "PduR_MemMap.h"


