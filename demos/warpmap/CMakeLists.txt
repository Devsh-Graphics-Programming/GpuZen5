nabla_add_example(warpmap_demo main.cpp app_resources/common.hlsl)
target_include_directories(warpmap_demo PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

include("${PROJECT_SOURCE_DIR}/cmake/imgui.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/imguizmo.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/argparse.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/envmap_warp.cmake")
target_link_libraries(warpmap_demo PRIVATE nbl_envmap_warp)

NBL_CREATE_NSC_COMPILE_RULES(
    TARGET warpmap_shaders
    LINK_TO warpmap_demo
    BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/warpmap_demo/shaders"
    OUTPUT_VAR warpmap_keys
    INCLUDE warpmap/keys.hpp
    NAMESPACE warpmap::builtin
    MOUNT_POINT_DEFINE SHADER_ROOT
    COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources"
    INPUTS [=[[{"INPUT":"app_resources/envmap.comp.hlsl","KEY":"envmap.comp","COMPILE_OPTIONS":["-E","main","-T","cs_6_7"]}]]=]
)
