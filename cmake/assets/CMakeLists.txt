FetchContent_Declare(nam
    URL https://codeload.github.com/Devsh-Graphics-Programming/Nabla-Asset-Module/tar.gz/e4195033e640dc42b2207ae35f3a9cba70687aa2
    URL_HASH SHA256=075e644201900d2cc5d5fc69eb168e3a502b8b3e490f03ef19b981f6d6a86a05)
FetchContent_MakeAvailable(nam)
include("${nam_SOURCE_DIR}/nam.cmake")

set(ZEN_ASSET_CACHE_DIR "" CACHE PATH "Override the default NAM cache directory")

nam_materialize_channel_now(
    CHANNEL assets
    MANIFEST_ROOT "${PROJECT_SOURCE_DIR}/manifests"
    REPO Devsh-Graphics-Programming/GpuZen5
    TAG assets-v1
    DESTINATION_ROOT "${CMAKE_BINARY_DIR}/bin"
    CACHE_ROOT "${ZEN_ASSET_CACHE_DIR}"
    FLAT_RELEASE_ASSET_NAMES_HEX)
