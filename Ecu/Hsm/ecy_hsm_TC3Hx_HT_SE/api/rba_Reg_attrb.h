/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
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

#ifndef RBA_REG_ATTRB_H
#define RBA_REG_ATTRB_H

#include "Compiler.h"


#if defined(__CANTATA_TESTING__)
    #define RBA_REG_ATTR_MEM_BSS_SECTION
    #define RBA_REG_ATTR_MEM_ZBSS_SECTION
#else
    #ifdef _HIGHTEC_C_IFXHSMHIGH_
        #if !defined(GUAM) || (BUILDING == HOST_BUILD)
            #define RBA_REG_ATTR_MEM_BSS_SECTION    __attribute__ ((asection (".bss.label_only","f=awB")))
            #define RBA_REG_ATTR_MEM_ZBSS_SECTION   __attribute__ ((asection (".zbss.label_only","f=awBz")))
        #else
            #define RBA_REG_ATTR_MEM_BSS_SECTION    __attribute__ ((asection (".bss.label_only","f=awB")))
            #define RBA_REG_ATTR_MEM_ZBSS_SECTION   __attribute__ ((asection (".zbss.label_only","f=aw")))
        #endif
    #elif defined(__TASKING__) || defined(__ghs__)
        #define RBA_REG_ATTR_MEM_BSS_SECTION    __attribute__ ((section (".bss.label_only")))
        #define RBA_REG_ATTR_MEM_ZBSS_SECTION   __attribute__ ((section (".zbss.label_only")))
    #elif defined(__DCC__)
        #define RBA_REG_ATTR_MEM_BSS_SECTION
        #define RBA_REG_ATTR_MEM_ZBSS_SECTION
    #endif
#endif

#endif /* RBA_REG_ATTRB_H */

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
