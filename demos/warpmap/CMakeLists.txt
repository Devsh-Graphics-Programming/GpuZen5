nabla_add_example(warpmap_demo main.cpp app_resources/common.hlsl)
target_include_directories(warpmap_demo PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(warpmap_demo PRIVATE WARPMAP_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/app_resources")

include("${PROJECT_SOURCE_DIR}/cmake/imgui.cmake")
target_link_libraries(warpmap_demo PRIVATE nbl_ext_imgui)

NBL_CREATE_NSC_COMPILE_RULES(
    TARGET warpmap_shaders
    LINK_TO warpmap_demo
    BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    OUTPUT_VAR warpmap_keys
    INCLUDE warpmap/keys.hpp
    NAMESPACE warpmap::builtin
    MOUNT_POINT_DEFINE WARPMAP_SHADER_ROOT
    COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources"
    INPUTS [=[[{"INPUT":"app_resources/envmap.comp.hlsl","KEY":"envmap.comp","COMPILE_OPTIONS":["-E","main","-T","cs_6_7"]}]]=]
)
NBL_CREATE_RESOURCE_ARCHIVE(
    TARGET warpmap_shader_archive
    LINK_TO warpmap_demo
    BIND "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    NAMESPACE warpmap::builtin
    BUILTINS ${warpmap_keys}
)
