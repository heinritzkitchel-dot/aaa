#ifndef CAN_H
#define CAN_H

#include "Std_Types.h"
#include "Can_17_MCmCan.h"
/**
 * @brief CAN_H
 * Autosar release major version
 */
#define CAN_AR_RELEASE_MAJOR_VERSION        4
/**
 * @brief CAN_H
 * Autosar release minor version
 */
#define CAN_AR_RELEASE_MINOR_VERSION        2
/**
 * @brief CAN_H
 * Autosar release revision version
 *
 */
#define CAN_AR_RELEASE_REVISION_VERSION     2

#define CanConf_CanController_CANNODE_0                             Can_17_McmCanConf_CanController_EV_CAN2
#define CanConf_CanController_ECP_G_H2CB_Controller                             Can_17_McmCanConf_CanController_ECP_G_H2CB_Controller
#define CanConf_CanHardwareObject_CANNODE_0_Tx_Std_MailBox_1        Can_17_McmCanConf_CanHardwareObject_EV_CAN2_Tx_Std_MailBox_1
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_2   Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_2 
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_10  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_10
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_11  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_11
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_12  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_12
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_13  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_13
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_14  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_14
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_15  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_15
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_16  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_16
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_17  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_17
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_1   Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_1
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_29  Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_29
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_8   Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_8
#define CanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_9   Can_17_McmCanConf_CanHardwareObject_ECP_G_H2CB_Controller_Tx_Ext_MailBox_9
                                                                           



#define CanConfigSet                        Can_17_McmCan_Config
#define Can_Init(cfg)                       Can_17_McmCan_Init(cfg)


#define Can_SetControllerMode(a, b)             Can_17_McmCan_SetControllerMode(a, b)
#define Can_DisableControllerInterrupts(a)      Can_17_McmCan_DisableControllerInterrupts(a)
#define Can_EnableControllerInterrupts(a)       Can_17_McmCan_EnableControllerInterrupts(a)
#define Can_Write(a,b)                          Can_17_McmCan_Write(a,b)
#define Can_MainFunction_Write()                Can_17_McmCan_MainFunction_Write()
#define Can_MainFunction_Read()                 Can_17_McmCan_MainFunction_Read()
#define Can_MainFunction_BusOff()               Can_17_McmCan_MainFunction_BusOff()
#define Can_MainFunction_Wakeup()               Can_17_McmCan_MainFunction_Wakeup()
#define Can_MainFunction_Mode()                 Can_17_McmCan_MainFunction_Mode()
#define Can_CheckWakeup(a)                      Can_17_McmCan_CheckWakeup(a)
#define Can_IsrBusOffHandler(a)                 Can_17_McmCan_IsrBusOffHandler(a)
#define Can_IsrReceiveHandler(a)                Can_17_McmCan_IsrReceiveHandler(a)
#define Can_IsrTransmitHandler(a)               Can_17_McmCan_IsrTransmitHandler(a)

/*M_CAN22 enable IRQ*/
#define Can_EnableSRC()                         SRC_CAN0INT0.B.SRE = 1U;\
                                                SRC_CAN0INT1.B.SRE = 1U;\
                                                SRC_CAN0INT2.B.SRE = 1U;\
                                                SRC_CAN0INT3.B.SRE = 1U;\

#endif /*CAN__H*/
