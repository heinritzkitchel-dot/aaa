/* Generated file.
 *
 * Strictly use the macros from this file as the macro values shall change
 * when new devices are added or some are removed.
 */
#ifndef ECY_HSM_VMS_ARCH_CFG_H
#define ECY_HSM_VMS_ARCH_CFG_H

/*
 * Endianness macros used for the VMS architecture endianess definition below.
 * Is aligned with CPU_BYTE_ORDER from Platform_Types.h. But since these header is not included in our deliveries,
 * we generate the endianness information here as well.
 */
#define ECY_HSM_BIG_ENDIAN    0     /* Big endian byte ordering       */
#define ECY_HSM_LITTLE_ENDIAN 1     /* Little endian byte ordering    */


/* List of supported target families */
#define ECY_HSM_VMS_ARCH_FAMILY_CYPRESS                        1
#define ECY_HSM_VMS_ARCH_FAMILY_POWER                          2
#define ECY_HSM_VMS_ARCH_FAMILY_IFX                            3
#define ECY_HSM_VMS_ARCH_FAMILY_RH850                          4
#define ECY_HSM_VMS_ARCH_FAMILY_STSR6                          5

/* List of supported HSM target types
 * There could be cases where the host core properties (memory maps) are different
 * but the HSM core architecture is common
 */
#define ECY_HSM_VMS_ARCH_GROUP_CYPRESS_TRAVEO2                 6
#define ECY_HSM_VMS_ARCH_GROUP_POWER_SPC                       7
#define ECY_HSM_VMS_ARCH_GROUP_POWER_MPC                       8
#define ECY_HSM_VMS_ARCH_GROUP_IFX_TC2XX                       9
#define ECY_HSM_VMS_ARCH_GROUP_IFX_TC3XX                      10
#define ECY_HSM_VMS_ARCH_GROUP_IFX_TC4XX                      11
#define ECY_HSM_VMS_ARCH_GROUP_RH850_V1                       12
#define ECY_HSM_VMS_ARCH_GROUP_RH850_V2                       13
#define ECY_HSM_VMS_ARCH_GROUP_RH850_V3                       14
#define ECY_HSM_VMS_ARCH_GROUP_RH850_V4                       15
#define ECY_HSM_VMS_ARCH_GROUP_STSR6_COMMON                   16

/* List of supported HSM target core types. This defines the different HSM core architectures. */
#define ECY_HSM_VMS_ARCH_HSM_TYPE_CYPRESS_M0                  18
#define ECY_HSM_VMS_ARCH_HSM_TYPE_POWER_PPC                   20
#define ECY_HSM_VMS_ARCH_HSM_TYPE_IFX_TC2XX                   26
#define ECY_HSM_VMS_ARCH_HSM_TYPE_IFX_TC3XX                   30
#define ECY_HSM_VMS_ARCH_HSM_TYPE_IFX_TC4XX                   33
#define ECY_HSM_VMS_ARCH_HSM_TYPE_RH850_ICUMC                 35
#define ECY_HSM_VMS_ARCH_HSM_TYPE_RH850_ICUMD                 39
#define ECY_HSM_VMS_ARCH_HSM_TYPE_RH850_ICUMH                 44
#define ECY_HSM_VMS_ARCH_HSM_TYPE_STSR6_COMMON                48

/* List of supported targets */
#define ECY_HSM_VMS_ARCH_TARGET_CYPRESS_TRAVEO2_B9            17
#define ECY_HSM_VMS_ARCH_TARGET_POWER_SPC_SPC58NN84           19
#define ECY_HSM_VMS_ARCH_TARGET_POWER_SPC_SPC58EC84           21
#define ECY_HSM_VMS_ARCH_TARGET_POWER_SPC_SPC58EG84           22
#define ECY_HSM_VMS_ARCH_TARGET_POWER_SPC_SPC58NH9X           23
#define ECY_HSM_VMS_ARCH_TARGET_POWER_MPC_MPC5748X            24
#define ECY_HSM_VMS_ARCH_TARGET_IFX_TC2XX_TC23X               25
#define ECY_HSM_VMS_ARCH_TARGET_IFX_TC2XX_TC27X               27
#define ECY_HSM_VMS_ARCH_TARGET_IFX_TC2XX_TC29X               28
#define ECY_HSM_VMS_ARCH_TARGET_IFX_TC3XX_TC3LX               29
#define ECY_HSM_VMS_ARCH_TARGET_IFX_TC3XX_TC3HX               31
#define ECY_HSM_VMS_ARCH_TARGET_IFX_TC4XX_TC4HX               32
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V1_D3                   34
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V2_D4                   36
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V2_D5                   37
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V3_S4                   38
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V3_S2                   40
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V3_E2G                  41
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V3_E2M                  42
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V4_D6                   43
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V4_D7                   45
#define ECY_HSM_VMS_ARCH_TARGET_RH850_V4_U2A6                 46
#define ECY_HSM_VMS_ARCH_TARGET_STSR6_COMMON_X7               47

#define ECY_HSM_VMS_ARCH_FAMILY                               ECY_HSM_VMS_ARCH_FAMILY_IFX
#define ECY_HSM_VMS_ARCH_GROUP                                ECY_HSM_VMS_ARCH_GROUP_IFX_TC3XX
#define ECY_HSM_VMS_ARCH_HSM_TYPE                             ECY_HSM_VMS_ARCH_HSM_TYPE_IFX_TC3XX
#define ECY_HSM_VMS_ARCH_TARGET                               ECY_HSM_VMS_ARCH_TARGET_IFX_TC3XX_TC3HX

#define ECY_HSM_VMS_ARCH_ENDIANNESS                           ECY_HSM_LITTLE_ENDIAN

#define ECY_HSM_VMS_ARCH_SINGLE_ENDED                         TRUE
#define ECY_HSM_VMS_ARCH_OFFSET_SIGNED                        0
#define ECY_HSM_VMS_ARCH_OFFSET_UNSIGNED                      0u
#define ECY_HSM_VMS_ARCH_PHYS_SIZE_SIGNED                     163840
#define ECY_HSM_VMS_ARCH_PHYS_SIZE_UNSIGNED                   163840u

#endif /* ECY_HSM_VMS_ARCH_CFG_H */
