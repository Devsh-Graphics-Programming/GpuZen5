include_guard(GLOBAL)
include(FetchContent)

# header only, skip its own CMakeLists (tests, install rules)
FetchContent_Declare(nbl_argparse
    URL "https://github.com/p-ranav/argparse/archive/a1c41c5537c919c1a56661ec1cdf5a49b9e99af6.zip"
    URL_HASH SHA256=ca17095013f975aff96c9d3fd750e021491cefe15b9196fc245dde8f887bcfa9
    SOURCE_SUBDIR _none)
FetchContent_MakeAvailable(nbl_argparse)

add_library(argparse INTERFACE)
target_include_directories(argparse INTERFACE "${nbl_argparse_SOURCE_DIR}/include")
