#ifndef FLS_H
#define FLS_H
#include "Fls_17_Dmu.h"

/**
 * @brief FLS_H
 * Autosar release major version
 *
 */
#define FLS_AR_RELEASE_MAJOR_VERSION 4
/**
 * @brief FLS_H
 * Autosar release minor version
 *
 */
#define FLS_AR_RELEASE_MINOR_VERSION 2
/**
 * @brief FLS_H
 * Autosar release revision version
 *
 */
#define FLS_AR_RELEASE_REVISION_VERSION 2

#define FLS_BASE_ADDRESS    FLS_17_DMU_BASE_ADDRESS

#define FlsConfigSet                Fls_17_Dmu_Config
#define Fls_ConfigType              Fls_17_Dmu_ConfigType
#define Fls_AddressType             Fls_17_Dmu_AddressType
#define Fls_LengthType              Fls_17_Dmu_LengthType
#define Fls_Read(a,b,c)             Fls_17_Dmu_Read(a,b,c)
#define Fls_GetJobResult            Fls_17_Dmu_GetJobResult
#define Fls_Compare(a,b,c)          Fls_17_Dmu_Compare(a,b,c)
#define Fls_Write(a,b,c)            Fls_17_Dmu_Write(a,b,c)
#define Fls_Erase(a,b)              Fls_17_Dmu_Erase(a,b)
#define Fls_SetMode(Mode)           Fls_17_Dmu_SetMode(Mode)
#define Fls_MainFunction()          Fls_17_Dmu_MainFunction()
#define Fls_Init(a)                 Fls_17_Dmu_Init(a)
#define Fls_ControlTimeoutDet(a)    Fls_17_Dmu_ControlTimeoutDet(a)
#define Fls_GetStatus()             Fls_17_Dmu_GetStatus()
#define Fls_BlankCheck(a,b)         Fls_17_Dmu_BlankCheck(a,b)

#endif
