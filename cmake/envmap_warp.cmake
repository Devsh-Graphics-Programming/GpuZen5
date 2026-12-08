# Temporary, will be removed once the latest gpu-zen build is already available
include_guard(GLOBAL)

set(_nbl_envmap_warp_commit b6e69dbd51455bb729951b8da0054ca97cda8512)
set(_nbl_envmap_warp_root "${CMAKE_BINARY_DIR}/_deps/nbl_envmap_warp")
set(_nbl_envmap_warp_files
    "include/nbl/video/sampling/CEnvmapWarpGenerator.h|5749806912348b52b0598629ce5c1762adc5fe1714c9d1f366f47a06277ae6e9"
    "src/nbl/video/sampling/CEnvmapWarpGenerator.cpp|5681731b6e03316310423b88fcd0440d2175b922b14909563f93f752eeb6273e"
    "include/nbl/builtin/hlsl/sampling/hierarchical_image.hlsl|fdcb178cf3fdbbc9c55c61810edbd7dd5f99bd137d2dde4dc84c8d78252dde69"
    "include/nbl/builtin/hlsl/sampling/warpmap.hlsl|a3251650e08e1b79b7c0b573ee9024c4645c209a7308e60e006c295b9085b4ed"
    "include/nbl/builtin/hlsl/sampling/spherical_mapping.hlsl|9df7c332b2b95be8261cee51b9c3be39e188d1369787ac62d702759b8eb53661"
    "include/nbl/builtin/hlsl/sampling/hierarchical_image/accessors.hlsl|be7307dbf154795503688ca682788217a8ac7f4a7317f61e4863bff31eedc305"
    "include/nbl/builtin/hlsl/sampling/hierarchical_image/common.hlsl|baf8473b37d91e0da6a239084e8916f84a37676d406f18e17a94ce3bb9cb95f5"
    "include/nbl/builtin/hlsl/sampling/hierarchical_image/gen_luma.comp.hlsl|73b4c4b956bf29e0f7f46a258bc23b1ceb634fb0ad0585a526897be7df4abe54"
    "include/nbl/builtin/hlsl/sampling/hierarchical_image/gen_warp.comp.hlsl|557f334fe668dd8fea05e499516dff094c76258529c6399d00017fb6ba6a3517"
    "include/nbl/builtin/hlsl/path_tracing/unidirectional.hlsl|52a0ad20d2b170f7b114e3577422b7e8cc4e95e8755ff087f22534f2eb2a0240"
)
function(_nbl_envmap_warp_patch path from to)
    file(READ "${_nbl_envmap_warp_root}/upstream/${path}" _source)
    string(FIND "${_source}" "${from}" _found)
    if(_found EQUAL -1)
        message(FATAL_ERROR "${path}: patch target not found, update the patch")
    endif()
    string(REPLACE "${from}" "${to}" _source "${_source}")
    set(_nbl_envmap_warp_patched_${path} "${_source}" PARENT_SCOPE)
endfunction()

foreach(_entry IN LISTS _nbl_envmap_warp_files)
    string(REPLACE "|" ";" _entry "${_entry}")
    list(GET _entry 0 _path)
    list(GET _entry 1 _hash)
    set(_upstream "${_nbl_envmap_warp_root}/upstream/${_path}")
    if(NOT EXISTS "${_upstream}")
        file(DOWNLOAD "https://raw.githubusercontent.com/Devsh-Graphics-Programming/Nabla/${_nbl_envmap_warp_commit}/${_path}"
            "${_upstream}" EXPECTED_HASH SHA256=${_hash} TLS_VERIFY ON)
    endif()
endforeach()

_nbl_envmap_warp_patch(src/nbl/video/sampling/CEnvmapWarpGenerator.cpp
    ".layerCount = IGPUImageView::remaining_array_layers,
        .srcBaseLayer = 0,"
    ".layerCount = layerCount,
        .srcBaseLayer = 0,")
_nbl_envmap_warp_patch(include/nbl/builtin/hlsl/sampling/hierarchical_image/gen_luma.comp.hlsl
    "#include \"common.hlsl\""
    "#include \"nbl/builtin/hlsl/sampling/hierarchical_image/common.hlsl\"")

foreach(_entry IN LISTS _nbl_envmap_warp_files)
    string(REPLACE "|" ";" _entry "${_entry}")
    list(GET _entry 0 _path)
    set(_staged "${_nbl_envmap_warp_root}/staged/${_path}")
    if(DEFINED _nbl_envmap_warp_patched_${_path})
        set(_content "${_nbl_envmap_warp_patched_${_path}}")
    else()
        file(READ "${_nbl_envmap_warp_root}/upstream/${_path}" _content)
    endif()
    set(_previous "")
    if(EXISTS "${_staged}")
        file(READ "${_staged}" _previous)
    endif()
    if(NOT _previous STREQUAL _content)
        file(WRITE "${_staged}" "${_content}")
    endif()
endforeach()

set(_nbl_envmap_warp_staged "${_nbl_envmap_warp_root}/staged")
add_library(nbl_envmap_warp STATIC "${CMAKE_CURRENT_LIST_DIR}/envmap_warp/nbl_envmap_warp.cpp")
target_include_directories(nbl_envmap_warp
    PUBLIC "${CMAKE_CURRENT_LIST_DIR}/envmap_warp" "${_nbl_envmap_warp_staged}/include"
    PRIVATE "${_nbl_envmap_warp_staged}/src/nbl/video/sampling")
target_link_libraries(nbl_envmap_warp PUBLIC Nabla::Nabla PRIVATE nlohmann_json::nlohmann_json)
target_precompile_headers(nbl_envmap_warp REUSE_FROM nabla_pch)

NBL_CREATE_RESOURCE_ARCHIVE(
    TARGET nbl_envmap_warp_builtins
    LINK_TO nbl_envmap_warp
    BIND "${_nbl_envmap_warp_staged}/include/nbl/builtin/hlsl/sampling"
    NAMESPACE nbl::envmap_warp::builtin
    BUILTINS
        hierarchical_image.hlsl
        warpmap.hlsl
        spherical_mapping.hlsl
        hierarchical_image/accessors.hlsl
        hierarchical_image/common.hlsl
        hierarchical_image/gen_luma.comp.hlsl
        hierarchical_image/gen_warp.comp.hlsl
)
