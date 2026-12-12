set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF) # no c++ modules here, skip scanning
if(MSVC AND CMAKE_GENERATOR MATCHES "^Visual Studio")
    add_compile_options(/MP) # compile source files in parallel within each vs project
endif()
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>") # the genex stops vs from adding Debug/Release subdirs
option(ENABLE_DEBUG "Use Debug Nabla for Debug builds" OFF) # default downloads only Release /MD and maps all configs to it, enable Debug /MDd only when needed
option(USE_RELEASE_NSC "Use Release NSC in every build configuration" ON)
option(ENABLE_DEBUG_RTC "Enable MSVC Runtime Checks (/RTC1) for Debug builds" OFF) # match Nabla's default (NBL_DEBUG_RTC_ENABLED=OFF)
if(MSVC)
    foreach(_lang IN ITEMS C CXX)
        string(REGEX REPLACE "(^|[ \t]+)[/-]RTC(1|su|us|s|u)([ \t]+|$)" " " CMAKE_${_lang}_FLAGS_DEBUG "${CMAKE_${_lang}_FLAGS_DEBUG}")
        string(STRIP "${CMAKE_${_lang}_FLAGS_DEBUG}" CMAKE_${_lang}_FLAGS_DEBUG)
        if(ENABLE_DEBUG_RTC)
            string(APPEND CMAKE_${_lang}_FLAGS_DEBUG " /RTC1")
        endif()
    endforeach()
endif()
set(CMAKE_CONFIGURATION_TYPES Debug Release RelWithDebInfo)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<AND:$<CONFIG:Debug>,$<BOOL:${ENABLE_DEBUG}>>:Debug>DLL") # match the package crt

file(DOWNLOAD "https://github.com/Devsh-Graphics-Programming/Nabla/releases/download/gpu-zen-2026-12-12.1/NablaSDK.cmake"
    "${CMAKE_BINARY_DIR}/NablaSDK.cmake" # the module verifies the sdk archives
    EXPECTED_HASH SHA256=e8387ccabcae5e102d8dba36f0e7c22a00577c43ac9462e8e7991b67c30da5b5 TLS_VERIFY ON)
include("${CMAKE_BINARY_DIR}/NablaSDK.cmake")
nabla_acquire_sdk(DEBUG ${ENABLE_DEBUG})
find_package(Nabla CONFIG REQUIRED COMPONENTS Core NSC ImGui Cameras)
if(USE_RELEASE_NSC)
    foreach(config IN ITEMS ${CMAKE_CONFIGURATION_TYPES} ${CMAKE_BUILD_TYPE} NOCONFIG)
        string(TOUPPER "${config}" config_upper)
        set_property(TARGET Nabla::nsc PROPERTY "MAP_IMPORTED_CONFIG_${config_upper}" Release)
    endforeach()
endif()
nabla_prepare_runtime(DESTINATION "${CMAKE_BINARY_DIR}/bin") # copy dlls once and set project-wide lookup

file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/nabla_pch.cpp" CONTENT "")
add_library(nabla_pch STATIC "${CMAKE_BINARY_DIR}/nabla_pch.cpp") # nabla headers are heavy, build the pch once per config
target_link_libraries(nabla_pch PRIVATE Nabla::Nabla)
target_precompile_headers(nabla_pch PRIVATE <nabla.h>)

function(nabla_add_example target) # keep it simple, name + sources and project-wide settings
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE Nabla::Nabla)
    target_precompile_headers(${target} REUSE_FROM nabla_pch) # reuse the heavy pch across the zen examples
    set_target_properties(${target} PROPERTIES DEBUG_POSTFIX _d RELWITHDEBINFO_POSTFIX _rwdi VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}) # same bin directory, different names per config
    target_compile_definitions(${target} PRIVATE
        ZEN_DEMO_NAME="${target}"
        ZEN_BUILD_CONFIG_NAME="$<CONFIG>"
        ZEN_SOURCE_RESOURCES="${CMAKE_CURRENT_SOURCE_DIR}/app_resources")
endfunction()
