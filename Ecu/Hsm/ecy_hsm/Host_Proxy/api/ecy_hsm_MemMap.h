/* $Id$ */
/**
 * @file ecy_hsm_MemMap.h
 ***********************************************************************************************
 * @brief AUTOSAR Memory Mapping for ecy
  *
 ***********************************************************************************************
 * @copyright                     Copyright (c) 2014 ESCRYPT GmbH, Bochum. All rights reserved.
 **********************************************************************************************/

/* *** prologue  ******************************************************************************/

/* PRQA S 0883 EOF */ /* <Deviation: dir_4.10_0883 */

#if defined(ECY_START_SEC_VAR_HSMSHARED_UNSPECIFIED)
    #if defined(__CANTATA_TESTING__)
        /* no section used for unit testing */
    #elif(COMPILER == COMPILER_HT)
        #if defined(__clang__) /* clang based HT toolchain */
            #pragma clang section data=".hsm_shared.data" bss=".hsm_shared.bss"
        #else /* GCC based HT toolchain */
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
            #pragma section ".hsm_shared"
        #endif /* __clang__ */
    #elif(COMPILER == COMPILER_GHS)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs startdata
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs section data=".hsm_shared.data" bss=".hsm_shared.bss"
    #elif(COMPILER == COMPILER_TASKING)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section all "hsm_shared"
    #elif(COMPILER == COMPILER_WINDRIVER_DIAB)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section DATA ".hsm_shared.data" ".hsm_shared.bss" RW
    #else
        #error "ecy_hsm_MemMap.h: unknown COMPILER define"
    #endif
    /* PRQA S 0841 2 */ /* <Deviation: using #undef is intended here */
    /*lint -e(960) *//*Deviation: using #undef is intended here */
    #undef ECY_START_SEC_VAR_HSMSHARED_UNSPECIFIED

#elif defined(ECY_STOP_SEC_VAR_HSMSHARED_UNSPECIFIED)
    #if defined(__CANTATA_TESTING__)
        /* no section used for unit testing */
    #elif(COMPILER == COMPILER_HT)
        #if defined(__clang__) /* clang based HT toolchain */
           #pragma clang section data="" bss=""
        #else /* GCC based HT toolchain */
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
            #pragma section
        #endif /* __clang__ */
    #elif(COMPILER == COMPILER_GHS)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs enddata
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs section data=default bss=default
    #elif(COMPILER == COMPILER_TASKING)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section all restore
    #elif(COMPILER == COMPILER_WINDRIVER_DIAB)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section DATA RW
    #else
        #error "ecy_hsm_MemMap.h: unknown COMPILER define"
    #endif
    /* PRQA S 0841 2 */ /* <Deviation: using #undef is intended here */
    /*lint -e(960) *//*Deviation: using #undef is intended here */
    #undef ECY_STOP_SEC_VAR_HSMSHARED_UNSPECIFIED

#elif defined(ECY_START_SEC_VAR_HSMHOSTSTORAGECACHE_UNSPECIFIED)
    #if defined(__CANTATA_TESTING__)
        /* no section used for unit testing */
    #elif(COMPILER == COMPILER_HT)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section ".hsm_shared.host_storage_cache"
    #elif(COMPILER == COMPILER_GHS)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs startdata
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs section data=".hsm_shared.host_storage_cache"
    #elif(COMPILER == COMPILER_TASKING)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section farbss "hsm_shared.host_storage_cache"
    #elif(COMPILER == COMPILER_WINDRIVER_DIAB)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section DATA ".host_storage_cache.data" ".host_storage_cache.bss" RW
    #else
        #error "ecy_hsm_MemMap.h: unknown COMPILER define"
    #endif
    /* PRQA S 0841 2 */ /* <Deviation: using #undef is intended here */
    /*lint -e(960) *//*Deviation: using #undef is intended here */
    #undef ECY_START_SEC_VAR_HSMHOSTSTORAGECACHE_UNSPECIFIED

#elif defined(ECY_STOP_SEC_VAR_HSMHOSTSTORAGECACHE_UNSPECIFIED)
    #if defined(__CANTATA_TESTING__)
        /* no section used for unit testing */
    #elif(COMPILER == COMPILER_HT)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section
    #elif(COMPILER == COMPILER_GHS)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs enddata
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma ghs section data=default
    #elif(COMPILER == COMPILER_TASKING)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section farbss restore
    #elif(COMPILER == COMPILER_WINDRIVER_DIAB)
        /* PRQA S 3116 1 */ /* <Deviation: directive_1.1_3116 */
        #pragma section DATA RW
    #else
        #error "ecy_hsm_MemMap.h: unknown COMPILER define"
    #endif
    /* PRQA S 0841 2 */ /* <Deviation: using #undef is intended here */
    /*lint -e(960) *//*Deviation: using #undef is intended here */
    #undef ECY_STOP_SEC_VAR_HSMHOSTSTORAGECACHE_UNSPECIFIED

#else
    #error "ecy_hsm_MemMap.h: unknown MemMap define"
#endif
