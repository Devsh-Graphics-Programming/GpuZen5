include_guard(GLOBAL)
include(FetchContent)

set(_imgui_root "${CMAKE_BINARY_DIR}/_deps/3rdparty/imgui")
FetchContent_Declare(nbl_imgui
    URL "https://github.com/Devsh-Graphics-Programming/imgui/archive/a29e9dba3012eca9f80bdc4c39ca61a1df8e7175.zip"
    URL_HASH SHA256=1c0920846167078f6d761274ed2e34dc066324220ede12fdfa6bf632262a5ddf
    SOURCE_DIR "${_imgui_root}")
FetchContent_MakeAvailable(nbl_imgui)

add_library(imgui STATIC
    "${_imgui_root}/imgui.cpp"
    "${_imgui_root}/imgui_demo.cpp"
    "${_imgui_root}/imgui_draw.cpp"
    "${_imgui_root}/imgui_tables.cpp"
    "${_imgui_root}/imgui_widgets.cpp"
    "${_imgui_root}/misc/cpp/imgui_stdlib.cpp")
target_include_directories(imgui PUBLIC "${_imgui_root}" "${_imgui_root}/.." "${_imgui_root}/misc/cpp")
target_compile_definitions(imgui PUBLIC IMGUI_USER_CONFIG="${CMAKE_CURRENT_LIST_DIR}/imgui/nbl_imconfig.h")

set(_nbl_commit b1beb22429ebfccbc279ae2792f124360ecf8b14)
set(_ext_src "${CMAKE_BINARY_DIR}/_deps/nbl_ext_imgui/ImGui.cpp")
file(DOWNLOAD "https://raw.githubusercontent.com/Devsh-Graphics-Programming/Nabla/${_nbl_commit}/src/nbl/ext/ImGui/ImGui.cpp"
    "${_ext_src}" EXPECTED_HASH SHA256=f7eb6bdc26d3c4d3f22b200955f7b107375ac8c28a80738d472126adcfe5cf52 TLS_VERIFY ON)

get_target_property(_nbl_includes Nabla::Nabla INTERFACE_INCLUDE_DIRECTORIES)
list(GET _nbl_includes 0 _nbl_include_dir)

add_library(nbl_ext_imgui STATIC "${_ext_src}")
target_link_libraries(nbl_ext_imgui PUBLIC Nabla::Nabla imgui)
target_compile_definitions(nbl_ext_imgui PRIVATE
    _ARCHIVE_ENTRY_KEY_="ImGui/builtin/hlsl"
    _ARCHIVE_ABSOLUTE_ENTRY_PATH_="${_nbl_include_dir}/nbl/ext")
target_precompile_headers(nbl_ext_imgui REUSE_FROM nabla_pch)

NBL_CREATE_RESOURCE_ARCHIVE(
    TARGET nbl_ext_imgui_builtins
    LINK_TO nbl_ext_imgui
    BIND "${_nbl_include_dir}/nbl/ext/ImGui/builtin/hlsl"
    NAMESPACE nbl::ext::imgui::builtin
    BUILTINS common.hlsl pc.hlsl psinput.hlsl vertex.hlsl fragment.hlsl)
