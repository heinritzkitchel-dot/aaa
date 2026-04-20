# add source and header files when compiling the given target.
# although it is not necessary to add header files, we also do that for easing the management of IDE.
target_sources(${CURRENT_EXE_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_ControllerModeIndication_Integration.c
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_RxIndication_Integration.c
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_SetControllerMode_Integration.c
        ${CMAKE_CURRENT_LIST_DIR}/CanIf_Write_Integration.c
        ${CMAKE_CURRENT_LIST_DIR}/CanTp_CallOut.c
        ${CMAKE_CURRENT_LIST_DIR}/rba_FeeFs1_SyncRead.c
)

# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

