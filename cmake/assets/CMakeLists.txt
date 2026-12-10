FetchContent_Declare(nam
    URL https://codeload.github.com/Devsh-Graphics-Programming/Nabla-Asset-Module/tar.gz/30dc15528a8a377d1abdfa8039aae5af725dae70
    URL_HASH SHA256=ebc1fcbf10b2942e5cbaea2520c4b5473e177072a848feb3b22652df6f880996)
FetchContent_MakeAvailable(nam)
include("${nam_SOURCE_DIR}/nam.cmake")

set(ZEN_ASSET_CACHE_DIR "" CACHE PATH "Override the default NAM cache directory")

nam_add_channel_target(
    TARGET zen_assets
    CHANNEL assets
    MANIFEST_ROOT "${PROJECT_SOURCE_DIR}/manifests"
    REPO Devsh-Graphics-Programming/GpuZen5
    TAG assets-v1
    DESTINATION_ROOT "${CMAKE_BINARY_DIR}/bin"
    CACHE_ROOT "${ZEN_ASSET_CACHE_DIR}"
    SHOW_PROGRESS OFF
    FLAT_RELEASE_ASSET_NAMES_HEX)
