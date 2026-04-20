# add source and header files when compiling the given target.
# although it is not necessary to add header files, we also do that for easing the management of IDE.
target_sources(${CURRENT_EXE_NAME}
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/Bsw_Compiler_Cfg.h
        ${CMAKE_CURRENT_LIST_DIR}/Compiler.h
        ${CMAKE_CURRENT_LIST_DIR}/Compiler_Cfg.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Cfg.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Cfg_Ssw.h
        ${CMAKE_CURRENT_LIST_DIR}/IFX_Os.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw_Compilers.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw_CompilersTasking.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw_Infra.h
        ${CMAKE_CURRENT_LIST_DIR}/Ifx_Ssw_LegacySwCfg.h
)

# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

