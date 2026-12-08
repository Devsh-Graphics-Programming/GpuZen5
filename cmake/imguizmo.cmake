include_guard(GLOBAL)
include("${CMAKE_CURRENT_LIST_DIR}/imgui.cmake")

# fetched next to imgui so "imguizmo/ImGuizmo.h" resolves through imgui's "${_imgui_root}/.." include dir
set(_imguizmo_root "${CMAKE_BINARY_DIR}/_deps/3rdparty/imguizmo")
FetchContent_Declare(nbl_imguizmo
    URL "https://github.com/Devsh-Graphics-Programming/ImGuizmo/archive/b10e91756d32395f5c1fefd417899b657ed7cb88.zip"
    URL_HASH SHA256=f945d54fc3ba48e07af61c3be4f3fad606ed24693ce2682ba73d7b8a60228220
    SOURCE_DIR "${_imguizmo_root}"
    SOURCE_SUBDIR _none) # only ImGuizmo.cpp is needed, skip its own CMakeLists
FetchContent_MakeAvailable(nbl_imguizmo)

add_library(imguizmo STATIC "${_imguizmo_root}/ImGuizmo.cpp")
target_include_directories(imguizmo PUBLIC "${_imguizmo_root}" "${_imguizmo_root}/..")
target_link_libraries(imguizmo PUBLIC imgui)
