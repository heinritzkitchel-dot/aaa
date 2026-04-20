# add current directory to the compiler included directories when compiling the given target.
target_include_directories(${CURRENT_EXE_NAME} PUBLIC "${CMAKE_CURRENT_LIST_DIR}")

# load and run the CMake code from subdirectories for current target.
include(${CMAKE_CURRENT_LIST_DIR}/Can/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Flashloader/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Fls/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Gpt/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Include/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Irq/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Lib/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Mcu/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Port/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Smu/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Spi/CMakeLists.txt)
include(${CMAKE_CURRENT_LIST_DIR}/Wdg/CMakeLists.txt)
