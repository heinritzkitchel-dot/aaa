 
 
/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: CanTrcv / AR42.10.0.0                Module Package Version
 * $Editor_____: ISOLAR-A/B 9.1_9.1.0                Tool Version
 * $Model______: 2.3.0.4                 ECU Parameter Definition Version
 *

 </VersionHead>*/



#include "CanTrcv_Prv.h"

#define CANTRCV_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "CanTrcv_MemMap.h"


/* MR12 RULE 5.8 VIOLATION: Warning is "Not Critical". External identifier shall be made unique later releases, at the moment external identifiers do not lead to errors*/ 
const uint8 CanTrcv_TrcvType[]=
{
    CANTRCV_TRCVTYPE_DEFAULT,
    CANTRCV_TRCVTYPE_TJA1145,
    CANTRCV_TRCVTYPE_TJA1145
};




/* MR12 RULE 5.8 VIOLATION: Warning is "Not Critical" External identifier shall be made unique later releases, at the moment external identifiers do not lead to errors*/
const CanTrcv_FctP_tst CanTrcv_FctP_st[]=
{
    {    // Trcv:CanTrcvChannel_calcan   Type: TJA1044GT
        &CanTrcv_Init_Dio,
        &CanTrcv_SetOpMode_Dio,
        &CanTrcv_GetOpMode_Dio,
        &CanTrcv_GetBusWuReason_Dio,
        &CanTrcv_SetWakeupMode_Dio,
        &CanTrcv_CheckWakeup_Dio,
        0,
    },
    {    // Trcv:CanTrcvChannel_H2CanFD   Type: TJA1145
        &CanTrcv_Init_TJA1145,
        &CanTrcv_SetOpMode_TJA1145,
        &CanTrcv_GetOpMode_TJA1145,
        &CanTrcv_GetBusWuReason_TJA1145,
        &CanTrcv_SetWakeupMode_TJA1145,
        &CanTrcv_CheckWakeup_TJA1145,
        0,
    },
    {    // Trcv:CanTrcvChannel_PCBCanFD   Type: TJA1145
        &CanTrcv_Init_TJA1145,
        &CanTrcv_SetOpMode_TJA1145,
        &CanTrcv_GetOpMode_TJA1145,
        &CanTrcv_GetBusWuReason_TJA1145,
        &CanTrcv_SetWakeupMode_TJA1145,
        &CanTrcv_CheckWakeup_TJA1145,
        0,
    }
};

/* Links to canTrcv_Generate_CanTrcv_SpiArray_ast and canTrcv_Generate_CanTrcv_FctP_st */
/* MR12 RULE 5.8 VIOLATION: Warning is "Not Critical".External identifier shall be made unique later releases, at the moment external identifiers do not lead to errors*/ 
const uint8 CanTrcv_Cfg_SpiPos_au8[]=
{
    0,
    0,
    1
};


/* MR12 RULE 5.8 VIOLATION: Warning is  "Not Critical". External identifier shall be made unique later releases, at the moment external identifiers do not lead to errors*/ 
const CanTrcv_Spi_tst CanTrcv_SpiArray_ast[]=
{
    {       // Tja1145 CanTrcvChannel_H2CanFD
        0,
        1,
        SpiConf_SpiChannel_SpiCh_Trcv1145_H2CAN,      // SpiChannel   Spi_ChannelType     Channel
        SpiConf_SpiSequence_SpiSeq_Trcv1145_H2CB,      //  Sequence     Spi_SequenceType    Sequence
        0, /* !not configured!, no wakeupinformation is given by CanTrcv_CheckWakeFlag to EcuM! */
        0,  // Starpos for init
        29,  // Startpos for Control Reg
        58,  // Endpos for Control Reg
        0x01u       // CMC or-Mask in normal-mode 
    },
    {       // Tja1145 CanTrcvChannel_PCBCanFD
        1,
        1,
        SpiConf_SpiChannel_SpiCh_Trcv1145_PCB,      // SpiChannel   Spi_ChannelType     Channel
        SpiConf_SpiSequence_SpiSeq_Trcv1145_PCB,      //  Sequence     Spi_SequenceType    Sequence
        0, /* !not configured!, no wakeupinformation is given by CanTrcv_CheckWakeFlag to EcuM! */
        58,  // Starpos for init
        87,  // Startpos for Control Reg
        116,  // Endpos for Control Reg
        0x01u       // CMC or-Mask in normal-mode 
    }

};


/* MR12 RULE 5.8 VIOLATION: Warning is "Not Critical".External identifier shall be made unique later releases, at the moment external identifiers do not lead to errors*/ 
const uint16 CanTrcv_CfgSpiChannel_ao[]=
{
    // Tja1145 CanTrcvChannel_H2CanFD
    0x1400,   // Reg:0x0A Lock control. Spi write access enable
    0x0207,   // Reg 1 Mode control
    0x0800,   // Reg 4 System event enable
    0x4601,   // Reg 23 Transceiver event enable
    0x4c05,   // Reg 26 Data rate
    0x4e00,   // Reg 27 Identifier 0
    0x5000,   // Reg 28 Identifier 1
    0x5200,   // Reg 29 Identifier 2
    0x5418,   // Reg 2A Identifier 3
    0x5600,   // Reg 2B Mask0
    0x5800,   // Reg 2C Mask1
    0x5afc,   // Reg 2D Mask2
    0x5c01,   // Reg 2E Mask3
    0x5e00,   // Reg 2F Frame control
    0xd000,   // Reg 68 Data Mask0
    0xd200,   // Reg 69 Data Mask1
    0xd400,   // Reg 6A Data Mask2
    0xd600,   // Reg 6B Data Mask3
    0xd800,   // Reg 6C Data Mask4
    0xda00,   // Reg 6D Data Mask5
    0xdc00,   // Reg 6E Data Mask6
    0xde00,   // Reg 6F Data Mask7
    0x9803,   // Reg 4C WAKE pin enable
    0xc300,   // Reg 61 Not clear register and old errors
    0xc700,   // Reg 63 Not clear register and old errors
    0xc100,   // Reg 60 Not clear register and old errors
    0x4071,   // Reg 0x20 Can control
    0x147F,   // Reg:0x0A Lock control. Spi write access disable
    0x4100,   // Reg 0x20 CAN control
    // Startpos for Control Reg
    0x1400,   // 0 Reg:0x0A Lock control. Spi write access enable
    0xc100,   // 1 Reg 60 Event capture status
    0xc300,   // 2 Reg 61 System event status
    0xc700,   // 3 Reg 63 Transceiver event status
    0x4071,   // 4 Reg 20 CAN control
    0x0207,   // 5 Reg 1 Mode control
    0x9803,   // 6 Reg 4C WAKE pin enable
    0x0603,   // 7 Reg 03 Main status
    0x4500,   // 8 Reg 22 Transceiver status
    0x9700,   // 9 Reg 4b WAKE pin status
    0xc900,   // 10 Reg 64 WAKE pin event status
    0x147F,   // 11 Reg:0x0A Lock control. Spi write access disable
    // Startpos for Diag Reg
    0x0300,   // 12 Reg 01 ModeControl
    0x0700,   // 13 Reg 03 MainStatus
    0x4100,   // 14 Reg 20 CANControl
    0x4500,   // 15 Reg 22 TransceiverStatus
    0x4700,   // 16 Reg 23 TransceiverEventEnable
    0x5300,   // 17 Reg 29 Identifier2
    0x5500,   // 18 Reg 2A Identifier3
    0x5b00,   // 19 Reg 2D Mask2
    0x5d00,   // 20 Reg 2E Mask0
    0x5f00,   // 21 Reg 2F FrameControl
    0x9700,   // 22 Reg 4B WakePinStatus
    0x9900,   // 23 Reg 4C WakePinEnable
    0xc100,   // 24 Reg 60 EventCaptureStatus
    0xc300,   // 25 Reg 61 SystemEventStatus
    0xc700,   // 26 Reg 63 TransceiverEventStatus
    0xc900,   // 27 Reg 64 WakePinEventStatus
    0xfd00,   // 28 Reg 7E Identification
    // Tja1145 CanTrcvChannel_PCBCanFD
    0x1400,   // Reg:0x0A Lock control. Spi write access enable
    0x0207,   // Reg 1 Mode control
    0x0800,   // Reg 4 System event enable
    0x4601,   // Reg 23 Transceiver event enable
    0x4c05,   // Reg 26 Data rate
    0x4e00,   // Reg 27 Identifier 0
    0x5000,   // Reg 28 Identifier 1
    0x5200,   // Reg 29 Identifier 2
    0x5418,   // Reg 2A Identifier 3
    0x5600,   // Reg 2B Mask0
    0x5800,   // Reg 2C Mask1
    0x5afc,   // Reg 2D Mask2
    0x5c01,   // Reg 2E Mask3
    0x5e00,   // Reg 2F Frame control
    0xd000,   // Reg 68 Data Mask0
    0xd200,   // Reg 69 Data Mask1
    0xd400,   // Reg 6A Data Mask2
    0xd600,   // Reg 6B Data Mask3
    0xd800,   // Reg 6C Data Mask4
    0xda00,   // Reg 6D Data Mask5
    0xdc00,   // Reg 6E Data Mask6
    0xde00,   // Reg 6F Data Mask7
    0x9803,   // Reg 4C WAKE pin enable
    0xc300,   // Reg 61 Not clear register and old errors
    0xc700,   // Reg 63 Not clear register and old errors
    0xc100,   // Reg 60 Not clear register and old errors
    0x4071,   // Reg 0x20 Can control
    0x147F,   // Reg:0x0A Lock control. Spi write access disable
    0x4100,   // Reg 0x20 CAN control
    // Startpos for Control Reg
    0x1400,   // 0 Reg:0x0A Lock control. Spi write access enable
    0xc100,   // 1 Reg 60 Event capture status
    0xc300,   // 2 Reg 61 System event status
    0xc700,   // 3 Reg 63 Transceiver event status
    0x4071,   // 4 Reg 20 CAN control
    0x0207,   // 5 Reg 1 Mode control
    0x9803,   // 6 Reg 4C WAKE pin enable
    0x0603,   // 7 Reg 03 Main status
    0x4500,   // 8 Reg 22 Transceiver status
    0x9700,   // 9 Reg 4b WAKE pin status
    0xc900,   // 10 Reg 64 WAKE pin event status
    0x147F,   // 11 Reg:0x0A Lock control. Spi write access disable
    // Startpos for Diag Reg
    0x0300,   // 12 Reg 01 ModeControl
    0x0700,   // 13 Reg 03 MainStatus
    0x4100,   // 14 Reg 20 CANControl
    0x4500,   // 15 Reg 22 TransceiverStatus
    0x4700,   // 16 Reg 23 TransceiverEventEnable
    0x5300,   // 17 Reg 29 Identifier2
    0x5500,   // 18 Reg 2A Identifier3
    0x5b00,   // 19 Reg 2D Mask2
    0x5d00,   // 20 Reg 2E Mask0
    0x5f00,   // 21 Reg 2F FrameControl
    0x9700,   // 22 Reg 4B WakePinStatus
    0x9900,   // 23 Reg 4C WakePinEnable
    0xc100,   // 24 Reg 60 EventCaptureStatus
    0xc300,   // 25 Reg 61 SystemEventStatus
    0xc700,   // 26 Reg 63 TransceiverEventStatus
    0xc900,   // 27 Reg 64 WakePinEventStatus
    0xfd00,   // 28 Reg 7E Identification

};


/* MR12 RULE 5.8 VIOLATION: Warning is"Not Critical".External identifier shall be made unique later releases, at the moment external identifiers do not lead to errors*/ 
const CanTrcv_PnTrcv_tst CanTrcv_PnTrcv_st[]=
{
    {       // Tja1145 CanTrcvChannel_H2CanFD
        FALSE,  // CanTrcvBusErrFlag
        TRUE,  // CanTrcvPnEnabled
        TRUE  // CanTrcvPowerOnFlag
    },
    {       // Tja1145 CanTrcvChannel_PCBCanFD
        FALSE,  // CanTrcvBusErrFlag
        TRUE,  // CanTrcvPnEnabled
        TRUE  // CanTrcvPowerOnFlag
    }

};




const EcuM_WakeupSourceType CanTrcv_WakeupSource_ao[]=
{
    0,    //  CanTrcvChannel_calcan not configured canTrcvWakeupSourceRef  0
    0,    //  CanTrcvChannel_calcan not configured  canTrcvPorWakeupSourceRef  1
    0,    //  CanTrcvChannel_calcan not configured CanTrcvSyserrWakeupSourceRef  2
    0,    //  CanTrcvChannel_H2CanFD not configured canTrcvWakeupSourceRef  3
    0,    //  CanTrcvChannel_H2CanFD not configured  canTrcvPorWakeupSourceRef  4
    0,    //  CanTrcvChannel_H2CanFD not configured CanTrcvSyserrWakeupSourceRef  5
    0,    //  CanTrcvChannel_PCBCanFD not configured canTrcvWakeupSourceRef  6
    0,    //  CanTrcvChannel_PCBCanFD not configured  canTrcvPorWakeupSourceRef  7
    0     //  CanTrcvChannel_PCBCanFD not configured CanTrcvSyserrWakeupSourceRef  8
};





const uint8 CanTrcv_Dio_GetChannelID_au8[]=
{
    0,
    255,
    255
};


const CanTrcv_DioArray_tst CanTrcv_Dio_DioArray_ast[]=
{
    {DioConf_DioChannel_CALCAN_STB_DO, 0},    /* 0   TJA1044GT Standby, PORT25_0 */
    {DioConf_DioChannel_CALCAN_RX, 0}    /* 1   TJA1044GT WakeupSignalisation, PORT14_1 */
};


const CanTrcv_ModeStructChain_tst CanTrcv_Dio_SetModeStructChain_ast[]=
{                           /* {prtFuc, IoNr, Value, WaitTime} !Ordering according bustype mode because of direct access!*/
    {&CanTrcv_ChangeModeFunction1, 0, STD_LOW, 0},     /* 0 TJA1044GT 0  NormalMode */
    {NULL_PTR, 0, STD_HIGH, 0},     /* 1 TJA1044GT 0  SleepMode */
    {NULL_PTR, 0, STD_HIGH, 0},     /* 2 TJA1044GT 0  StandbyMode */

    {NULL_PTR, 0, STD_HIGH, 0}     /* 3 TJA1044GT 0  ReceiveOnlyMode */
};


const uint8 CanTrcv_Dio_SetModeStructChainPos_au8[]=
{
      0    // 0 CanTrcvChannel_calcan  NormalMode
    , 1    // 1 CanTrcvChannel_calcan  SleepMode
    , 2    // 2 CanTrcvChannel_calcan  StandbyMode
    , 3    // 3 CanTrcvChannel_calcan  ReceiveOnlyMode
    , 4    // 4 End
};


/* Pins in CanTrcv_Dio_DioArray which has to be read to calculated mode*/
const uint8 CanTrcv_Dio_GetModePinChain_au8[]=
{ 

    0, 0   /* 0 TJA1044GT (Trcv0) */
};


const CanTrcv_TrcvModeType CanTrcv_Dio_GetModeArray_st[]= /* ListNr (see), Table From PinState to Mode */
{
 
    /*  TJA1044GT, Bit0=STB, See table CanTrcv_Dio_GetModePinChain_au8  */
    CANTRCV_TRCVMODE_NORMAL,CANTRCV_TRCVMODE_STANDBY, CANTRCV_TRCVMODE_STANDBY, CANTRCV_TRCVMODE_STANDBY
};


const CanTrcv_Dio_ConfigData_tst CanTrcv_Dio_ConfigData_ast[]=
{
    
    {                                   /* Transceiver:0  TJA1044GT  CanTrcvChannel_calcan */
        0,                              /* WakeupPossibility: 0=No WakeupPossibility; >0:Wakeupfunction */
        CANTRCV_TRCVMODE_NORMAL,       /* Init state */
        0,                              /* GetModeArray: Startpos in array CanTrcv_Dio_GetModeArray_st*/
        0,                              /* RetryCountInInit not used for CAN*/
        50,                              /* WaitInit Accumulated time for WaitAfterRead   */
        0,                              /* StartDio: StartPosition in CanTrcv_Dio_DioArray */
        1,                              /* ErrorPinPos: Position of ErrorPin in CanTrcv_Dio_DioArray */
        0,                              /* WakePinPos: Dummy value as wakeup is not configured for this channel */
        {0,0},                          /* SetMode: startpos in array CanTrcv_Dio_SetModeStructChain_ast, function number*/
        {0,0}                           /* GetMode: startpos in array CanTrcv_Dio_GetModePinChain_au8, function number*/
    
    }
};


#define CANTRCV_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "CanTrcv_MemMap.h"
