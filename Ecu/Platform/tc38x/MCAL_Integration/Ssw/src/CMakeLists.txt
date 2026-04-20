# add source and header files when compiling the given target.
# although it is not necessary to add header files, we also do that for easing the management of IDE.
target_sources(${CURRENT_EXE_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Cfg_Ssw.c
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Cfg_SswBmhd.c
        ${CMAKE_CURRENT_LIST_DIR}/IFX_Os.c
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw_Infra.c
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw_Tc0.c
        ${CMAKE_CURRENT_LIST_DIR}/sync_on_halt.c
)

# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

