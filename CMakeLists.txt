cmake_minimum_required(VERSION 3.30)
set(CMAKE_POLICY_VERSION_MINIMUM 3.30)
project(GpuZen LANGUAGES CXX)

# add_compile_options(/W4) # prefer project-wide flags, per-target only when needed
# add_link_options(/DEBUG) # set shared flags before creating the pch and examples

# put this block into cmake/setup.cmake, then include(cmake/setup.cmake)
# end of cmake/setup.cmake
include(cmake/setup.cmake)

include(FetchContent)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/archive/v3.12.0.tar.gz
    URL_HASH SHA256=4b92eb0c06d10683f7447ce9406cb97cd4b453be18d7279320f7b2f025c10187)
FetchContent_MakeAvailable(json)

include(cmake/argparse.cmake)

FetchContent_Declare(portable-file-dialogs
    URL https://github.com/samhocevar/portable-file-dialogs/archive/refs/tags/0.1.0.tar.gz
    URL_HASH SHA256=db57f02a45b169613c41d1fb94edab5f03020cc5cdc5033f538c08b4982cd5d4)
FetchContent_MakeAvailable(portable-file-dialogs)

option(WITH_ASSETS "Fetch assets for the demos" ON)
if (WITH_ASSETS)
    add_subdirectory(cmake/assets)
endif()

include_directories("${PROJECT_SOURCE_DIR}/common")

add_subdirectory(common/geometry)
add_subdirectory(demos)

#[==[
# add your zen examples in subdirectories, just pass their sources below
nabla_add_example(example main.cpp)
nabla_add_example(example_2 empty.cpp)
nabla_add_example(example_3 empty.cpp)
# you can also use NSC straight from the package to compile and embed shaders
NBL_CREATE_NSC_COMPILE_RULES(
    TARGET shaders LINK_TO example BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    OUTPUT_VAR keys INCLUDE keys.hpp NAMESPACE demo MOUNT_POINT_DEFINE SHADER_ROOT
    INPUTS [=[[{"INPUT":"shader.hlsl","KEY":"shader.hlsl","COMPILE_OPTIONS":["-E","main","-T","cs_6_7"]}]]=])
NBL_CREATE_RESOURCE_ARCHIVE(
    TARGET shader_archive LINK_TO example BIND "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    NAMESPACE demo BUILTINS ${keys})
]==]
