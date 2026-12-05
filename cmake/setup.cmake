set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF) # no c++ modules here, skip scanning
if(MSVC AND CMAKE_GENERATOR MATCHES "^Visual Studio")
    add_compile_options(/MP) # compile source files in parallel within each vs project
endif()
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>") # the genex stops vs from adding Debug/Release subdirs
option(ENABLE_DEBUG "Use Debug Nabla for Debug builds" OFF) # default downloads only Release /MD and maps all configs to it, enable Debug /MDd only when needed
set(CMAKE_CONFIGURATION_TYPES Debug Release RelWithDebInfo)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<AND:$<CONFIG:Debug>,$<BOOL:${ENABLE_DEBUG}>>:Debug>DLL") # match the package crt
set(_configs Release)
set(_debug_runtime Release)
if(ENABLE_DEBUG)
    list(APPEND _configs Debug)
    set(_debug_runtime Debug)
endif()

set(_release gpu-zen-2026-12-05.2)
set(_url "https://github.com/Devsh-Graphics-Programming/Nabla/releases/download/${_release}")
set(_sha_Release 089d7d9448fb2626727c25d00ef38879dad889b3f01ccdf5a1bab508eb96e6f6)
set(_sha_Debug a0260d935abc074060be31cc2e07db50ac0e27bf266b1b23605ff50f62f49d2b)
include(FetchContent)
string(MD5 _package_id "${_configs};${_sha_Release};${_sha_Debug}") # new hashes or variants get a fresh package directory
set(_package "${CMAKE_BINARY_DIR}/nabla/${_package_id}")
if(NOT EXISTS "${_package}/.complete") # restored SDK skips download, extraction and copying
    foreach(_config IN LISTS _configs)
        message(STATUS "Nabla ${_config}: ${_release}")
        string(TOLOWER "nabla_${_config}" _name)
        FetchContent_Declare(${_name} URL "${_url}/nabla-windows-17.13.6-msvc-${_config}-sdk.zip"
            URL_HASH "SHA256=${_sha_${_config}}")
        FetchContent_MakeAvailable(${_name})
        file(COPY "${${_name}_SOURCE_DIR}/" DESTINATION "${_package}")
    endforeach()
    file(TOUCH "${_package}/.complete")
endif()
set(Nabla_DIR "${_package}/cmake")
find_package(Nabla CONFIG REQUIRED COMPONENTS Core NSC NO_DEFAULT_PATH)

set(_runtime_dir "Libraries/$<IF:$<CONFIG:Debug>,${_debug_runtime},Release>")
nabla_setup_runtime_modules(MODE CONFIGURE_TIME # copy dlls once for all examples
    DESTINATION "${CMAKE_BINARY_DIR}/bin/Libraries/Release"
    DESTINATION_DEBUG "${CMAKE_BINARY_DIR}/bin/Libraries/${_debug_runtime}")

file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/nabla_pch.cpp" CONTENT "")
add_library(nabla_pch STATIC "${CMAKE_BINARY_DIR}/nabla_pch.cpp") # nabla headers are heavy, build the pch once per config
target_link_libraries(nabla_pch PRIVATE Nabla::Nabla)
nabla_apply_runtime_lookup(TARGETS nabla_pch RUNTIME_MODULES_SUBDIR "${_runtime_dir}")
target_precompile_headers(nabla_pch PRIVATE <nabla.h>)

function(nabla_add_example target) # keep it simple, name + sources and project-wide settings
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE Nabla::Nabla)
    nabla_apply_runtime_lookup(TARGETS ${target} RUNTIME_MODULES_SUBDIR "${_runtime_dir}")
    target_precompile_headers(${target} REUSE_FROM nabla_pch) # reuse the heavy pch across the zen examples
    set_target_properties(${target} PROPERTIES DEBUG_POSTFIX _d RELWITHDEBINFO_POSTFIX _rwdi) # same bin directory, different names per config
endfunction()
