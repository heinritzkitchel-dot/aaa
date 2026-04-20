/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_REGHSM_BRIDGE_IFX_H
#define RBA_REGHSM_BRIDGE_IFX_H

#include "rba_Reg_attrb.h"

/* This macros are taken from rba_RegHsm_BaseAddr.h. As the HSM register definition should be separeted
 * between host and hsm this macro must be also used duplicated as it should be only included in the host part
 * LINK_RUN is a Switch for the linker. If defined it is included in the linkerfile.
 * LINK_RUN_TASKING is a special switch for the TASKING Compiler/Linker. This switch is used at BOSCH - PS-EC
 */
#if defined(LINK_RUN_TASKING)
#  define RBA_REG_PRV_GEN_ADDR(sym, addr) #sym = addr;
#elif defined(LINK_RUN)
#  define RBA_REG_PRV_GEN_ADDR(sym, addr) sym = addr;
#else
#  define RBA_REG_PRV_GEN_ADDR(sym, addr)
#  include "Platform_Types.h"
#endif

RBA_REG_PRV_GEN_ADDR(BRIDGE,                 0xF0040008)

/* The following Register definitions should be not included in any Link run */
#if defined(LINK_RUN_TASKING)
#elif defined(LINK_RUN)
#else /* not in link run */

/* add UL suffix if file is used in C context */
/* PRQA S 0342 1 */ /* <Deviation: usage of glue operator is intended here */
#define RBA_REGHSM_BRIDGE_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module BRIDGE on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 HSM_ID;                                //[0xF0040008] : Module Identifier Register
    volatile uint32 RESERVED0[5];                          //[0xF004000C...0xF004001F] : reserved space
    volatile uint32 HT2HSMF;                               //[0xF0040020] : Host to HSM Flag Register
    volatile uint32 RESERVED1[1];                          //[0xF0040024] : reserved space
    volatile uint32 HSM2HTF;                               //[0xF0040028] : HSM to Host Flag Register
    volatile uint32 HSM2HTIE;                              //[0xF004002C] : HSM to Host Interrupt Enable
    volatile uint32 HSM2HTIS;                              //[0xF0040030] : HSM to Host Interrupt Select
    volatile uint32 HSM2HTS;                               //[0xF0040034] : HSM to Host Status
    volatile uint32 HT2HSMS;                               //[0xF0040038] : Host to HSM Status
} rba_RegHsm_BRIDGE_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_RegHsm_BRIDGE_tst BRIDGE        RBA_REG_ATTR_MEM_BSS_SECTION;

#define RBA_REGHSM_BRIDGE (&BRIDGE)
/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REGHSM_BRIDGE_HSM_ID_MOD_REV (RW) */
#define RBA_REGHSM_BRIDGE_HSM_ID_MOD_REV_POS                                  RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HSM_ID_MOD_REV_LEN                                  RBA_REGHSM_BRIDGE_UL(8)

/* RBA_REGHSM_BRIDGE_HSM_ID_MOD_TYPE (RW) */
#define RBA_REGHSM_BRIDGE_HSM_ID_MOD_TYPE_POS                                 RBA_REGHSM_BRIDGE_UL(8)
#define RBA_REGHSM_BRIDGE_HSM_ID_MOD_TYPE_LEN                                 RBA_REGHSM_BRIDGE_UL(8)

/* RBA_REGHSM_BRIDGE_HSM_ID_MOD_NUMBER (RW) */
#define RBA_REGHSM_BRIDGE_HSM_ID_MOD_NUMBER_POS                               RBA_REGHSM_BRIDGE_UL(16)
#define RBA_REGHSM_BRIDGE_HSM_ID_MOD_NUMBER_LEN                               RBA_REGHSM_BRIDGE_UL(16)

/* RBA_REGHSM_BRIDGE_HT2HSMF_HT2HSMF (RW) */
#define RBA_REGHSM_BRIDGE_HT2HSMF_HT2HSMF_POS                                 RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HT2HSMF_HT2HSMF_LEN                                 RBA_REGHSM_BRIDGE_UL(32)

/* RBA_REGHSM_BRIDGE_HT2HSMIE_HT2HSMIE (RW) */
#define RBA_REGHSM_BRIDGE_HT2HSMIE_HT2HSMIE_POS                               RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HT2HSMIE_HT2HSMIE_LEN                               RBA_REGHSM_BRIDGE_UL(32)

/* RBA_REGHSM_BRIDGE_HSM2HTF_HSM2HTF (RW) */
#define RBA_REGHSM_BRIDGE_HSM2HTF_HSM2HTF_POS                                 RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HSM2HTF_HSM2HTF_LEN                                 RBA_REGHSM_BRIDGE_UL(32)

/* RBA_REGHSM_BRIDGE_HSM2HTIE_HSM2HTIE (RW) */
#define RBA_REGHSM_BRIDGE_HSM2HTIE_HSM2HTIE_POS                               RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HSM2HTIE_HSM2HTIE_LEN                               RBA_REGHSM_BRIDGE_UL(32)

/* RBA_REGHSM_BRIDGE_HSM2HTIS_HSM2HTIS (RW) */
#define RBA_REGHSM_BRIDGE_HSM2HTIS_HSM2HTIS_POS                               RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HSM2HTIS_HSM2HTIS_LEN                               RBA_REGHSM_BRIDGE_UL(32)

/* RBA_REGHSM_BRIDGE_HSM2HTS_HSM2HTS (RW) */
#define RBA_REGHSM_BRIDGE_HSM2HTS_HSM2HTS_POS                                 RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HSM2HTS_HSM2HTS_LEN                                 RBA_REGHSM_BRIDGE_UL(32)

/* RBA_REGHSM_BRIDGE_HT2HSMS_HT2HSMS (RW) */
#define RBA_REGHSM_BRIDGE_HT2HSMS_HT2HSMS_POS                                 RBA_REGHSM_BRIDGE_UL(0)
#define RBA_REGHSM_BRIDGE_HT2HSMS_HT2HSMS_LEN                                 RBA_REGHSM_BRIDGE_UL(32)

#endif /* not in link run */
#endif /* RBA_REGHSM_BRIDGE_IFX_H */

/* <BASDKey>
*********************************************************************************************************
*$History__:$
*********************************************************************************************************
</BASDKey>*/

/* <BASDKey>
*********************************************************************************************************
*End of header file: $Name______:$
*********************************************************************************************************
</BASDKey>*/
