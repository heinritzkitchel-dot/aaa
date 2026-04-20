# add source and header files when compiling the given target.
# although it is not necessary to add header files, we also do that for easing the management of IDE.
target_sources(${CURRENT_EXE_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/Bsw_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/CanSM_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTp_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/CanTrcv_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/Crc_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/Dcm_Cfg_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/Dcm_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/Fee_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/MemIf_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/NvM_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/Os_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/PduR_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/rba_DiagLib_MemMap.h
        ${CMAKE_CURRENT_LIST_DIR}/rba_MemLib_Cfg_Callouts.h
        ${CMAKE_CURRENT_LIST_DIR}/rba_MemLib_MemMap.h
)

# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

