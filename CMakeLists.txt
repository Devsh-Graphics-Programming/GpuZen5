cmake_minimum_required(VERSION 3.30)
set(CMAKE_POLICY_VERSION_MINIMUM 3.30)
project(GpuZen LANGUAGES CXX)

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
