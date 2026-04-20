

#include "Fee.h"
#include "Fee_Cfg.h"
#include "Fee_Prv.h"



/* Properties of flash sectors */
#define FEE_START_SEC_CONST_UNSPECIFIED
#include "Fee_MemMap.h"
#if (defined(FEE_CFG_FEE1_ENABLED) && (TRUE == FEE_CFG_FEE1_ENABLED))
const Fee_FlashProp_tst Fee_FlashProp_st[FEE_NUM_FLASH_BANKS_AVAILABLE] = {
#else
const Fee_Rb_FlashProp_tst Fee_Rb_FlashProp_st[FEE_NUM_FLASH_BANKS_AVAILABLE] = {
#endif
    { FEE_PHYS_SEC_START0, FEE_PHYS_SEC_END0, FEE_LOG_SEC_START0, FEE_LOG_SEC_END0 }, /* sector 0 */
    { FEE_PHYS_SEC_START1, FEE_PHYS_SEC_END1, FEE_LOG_SEC_START1, FEE_LOG_SEC_END1 }, /* sector 1 */
};
#define FEE_STOP_SEC_CONST_UNSPECIFIED
#include "Fee_MemMap.h"


#if (FEE_RB_USE_ROM_BLOCKTABLE == TRUE)
#define FEE_START_SEC_CONST_UNSPECIFIED
#include "Fee_MemMap.h"
#if (defined(FEE_CFG_FEE1_ENABLED) && (TRUE == FEE_CFG_FEE1_ENABLED))
const Fee_BlockPropertiesType_tst Fee_BlockProperties_st[FEE_NUM_BLOCKS] = {
#else
const Fee_Rb_BlockPropertiesType_tst Fee_Rb_BlockProperties_st[FEE_NUM_BLOCKS] = {
#endif
#else
#define FEE_START_SEC_VAR_INIT_UNSPECIFIED
#include "Fee_MemMap.h"
#if (defined(FEE_CFG_FEE1_ENABLED) && (TRUE == FEE_CFG_FEE1_ENABLED))
Fee_BlockPropertiesType_tst Fee_BlockProperties_st[FEE_NUM_BLOCKS] = {
#else
Fee_Rb_BlockPropertiesType_tst Fee_Rb_BlockProperties_st[FEE_NUM_BLOCKS] = {
#endif
#endif

             /* FeeRbBlockPersistentId,  StatusFlags,  BlkLength ,  FeeRbCallbackEnd    ,  FeeRbCallbackError  */
     /*   0 */{         0xA040         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_SwIntegrityStatus_BankA               */,
     /*   1 */{         0xA041         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_SwIntegrityStatus_BankB               */,
     /*   2 */{         0xA044         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_SwCompatibilityStatus_BankA           */,
     /*   3 */{         0xA045         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_SwCompatibilityStatus_BankB           */,
     /*   4 */{         0xA048         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_SwValidFlagStatus_BankA               */,
     /*   5 */{         0xA049         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_SwValidFlagStatus_BankB               */,
     /*   6 */{         0xA04A         ,   0x0100   ,   0x000A   ,NULL_PTR              ,NULL_PTR               } /* NV_F184_Data                             */,
     /*   7 */{         0xA04B         ,   0x0100   ,   0x0004   ,NULL_PTR              ,NULL_PTR               } /* NV_F199_Data                             */,
     /*   8 */{         0xA04C         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* NV_ProgrammingAttemptCnt_0216_Data       */,
     /*   9 */{         0xA04D         ,   0x0100   ,   0x0002   ,NULL_PTR              ,NULL_PTR               } /* NV_ProgrammingCnt_0217_Data              */,
     /*  10 */{         0xA5CC         ,   0x0100   ,   0x0001   ,NULL_PTR              ,NULL_PTR               } /* NV_ExternalReprogrammingRequestFlagBlock */,
};

#if (FEE_RB_USE_ROM_BLOCKTABLE == TRUE)
#define FEE_STOP_SEC_CONST_UNSPECIFIED
#include "Fee_MemMap.h"
#else
#define FEE_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "Fee_MemMap.h"
#endif

#define FEE_START_SEC_CONST_UNSPECIFIED
#include "Fee_MemMap.h"
/* Linked functions of the Fee */
const Fee_LinkedFunctions_tst Fee_LinkedFunctions_cst = 
{
    NULL_PTR
};
#define FEE_STOP_SEC_CONST_UNSPECIFIED
#include "Fee_MemMap.h"



