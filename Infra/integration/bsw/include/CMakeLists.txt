# add source and header files when compiling the given target.
# although it is not necessary to add header files, we also do that for easing the management of IDE.
target_sources(${CURRENT_EXE_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_Integration.h
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_RxIndication_Integration.h
        ${CMAKE_CURRENT_LIST_DIR}/CanSM_BswM.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTp_Timer.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTrcv_Cfg_IntCode.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTrcv_Cfg_SchM.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTrcv_Cfg_Time.h
        ${CMAKE_CURRENT_LIST_DIR}/Can_GeneralTypes.h
        ${CMAKE_CURRENT_LIST_DIR}/DcmAppl.h
        ${CMAKE_CURRENT_LIST_DIR}/Dcm_Cfg_Timer.h
        ${CMAKE_CURRENT_LIST_DIR}/Dem.h
        ${CMAKE_CURRENT_LIST_DIR}/Dem_Types.h
        ${CMAKE_CURRENT_LIST_DIR}/NvM_Prv_SizeRamMirror.h
        ${CMAKE_CURRENT_LIST_DIR}/rba_FeeFs1_SyncRead.h
        ${CMAKE_CURRENT_LIST_DIR}/rba_Trcv_Cfg_Time.h
        ${CMAKE_CURRENT_LIST_DIR}/WdgIf_Types.h
)

# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

