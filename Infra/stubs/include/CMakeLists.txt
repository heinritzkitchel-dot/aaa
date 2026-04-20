# add source and header files when compiling the given target.
# although it is not necessary to add header files, we also do that for easing the management of IDE.
target_sources(${CURRENT_EXE_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/BswM.h
        ${CMAKE_CURRENT_LIST_DIR}/BswM_CanSM.h
        ${CMAKE_CURRENT_LIST_DIR}/BswM_ComM.h
        ${CMAKE_CURRENT_LIST_DIR}/BswM_Dcm.h
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/CanSM_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTp_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTp_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTrcv_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_BusSM.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Cfg.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Cfg_Internal.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Cfg_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Dcm.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_EcuMBswM.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Main.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Nm.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Priv.h
        ${CMAKE_CURRENT_LIST_DIR}/ComM_Types.h
        ${CMAKE_CURRENT_LIST_DIR}/Dcm_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/Det.h
        ${CMAKE_CURRENT_LIST_DIR}/EcuM.h
        ${CMAKE_CURRENT_LIST_DIR}/EcuM_Callout.h
        ${CMAKE_CURRENT_LIST_DIR}/EcuM_Cbk.h
        ${CMAKE_CURRENT_LIST_DIR}/EcuM_Types.h
        ${CMAKE_CURRENT_LIST_DIR}/Fee_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/MemIf_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/NvM_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/PduR_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/rba_Can.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_ComM.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_ComM_Type.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_Const.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_Dcm.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_Dcm_Type.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_Intl.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_NvM.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_NvM_Type.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_Type.h
        ${CMAKE_CURRENT_LIST_DIR}/Rte_UserCfg.h
        ${CMAKE_CURRENT_LIST_DIR}/SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/SchM_CanSM.h
        ${CMAKE_CURRENT_LIST_DIR}/SchM_Can_Type.h
        ${CMAKE_CURRENT_LIST_DIR}/SchM_Dcm.h
        ${CMAKE_CURRENT_LIST_DIR}/SchM_Dcm_Type.h
        ${CMAKE_CURRENT_LIST_DIR}/SchM_Spi.h
)

# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

