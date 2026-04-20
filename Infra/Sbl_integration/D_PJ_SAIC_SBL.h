/****************************************************************
*
*  Filename:      D_PJ_YFVE_SBL.h
*  Project:       Exported definition of C-Array Flash-Driver
*  File created:  Wed Sep 07 15:43:22 2022

*
****************************************************************/

#ifndef __FLASHDRV__
#define __FLASHDRV__

#include "Platform_Types.h"

#define FLASHDRV_GEN_RAND 7619

#define FLASHDRV_NUMBLOCKS 1

#define FLASHDRV_DECRYPTVALUE	0xCA
#define FLASHDRV_DECRYPTDATA(a)   (uint8)((uint8)(a) ^ (uint8)FLASHDRV_DECRYPTVALUE)
#define FLASHDRV_BLOCK0_ADDRESS	0x70100000
#define FLASHDRV_BLOCK0_LENGTH	0x2AD7
#define FLASHDRV_BLOCK0_CHECKSUM	0x71A6u

extern uint8 flashDrvBlk0[FLASHDRV_BLOCK0_LENGTH];


#endif    /* #ifdef __FLASHDRV__ */

