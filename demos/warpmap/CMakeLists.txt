# Port of Nabla examples_tests/31_HLSLPathTracer
include("${CMAKE_CURRENT_SOURCE_DIR}/pt.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/pt.variant_ids.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/imgui.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/imguizmo.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/argparse.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/envmap_warp.cmake")

nabla_add_example(warpmap_demo main.cpp)
target_include_directories(warpmap_demo PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"            # "app_resources/hlsl/*.hlsl"
    "${CMAKE_CURRENT_SOURCE_DIR}/include")   # "nbl/this_example/*"
# FullScreenTriangle comes with Nabla::Nabla's interface link libraries
target_link_libraries(warpmap_demo PRIVATE
    nbl_ext_imgui imguizmo argparse nbl_envmap_warp nlohmann_json::nlohmann_json)
target_compile_definitions(warpmap_demo PRIVATE PATH_TRACER_BUILD_CONFIG_NAME="$<CONFIG>")

# swaps the procedural scene for a Cornell box (app_resources/hlsl/scene_base.hlsl) and moves the default camera and light to fit it
option(WARPMAP_CORNELL_BOX "Render a Cornell box instead of the original warpmap scene" ON)
if(WARPMAP_CORNELL_BOX)
    set(_pt_cornell_box 1)
else()
    set(_pt_cornell_box 0)
endif()
target_compile_definitions(warpmap_demo PRIVATE PT_CORNELL_BOX=${_pt_cornell_box})

set(PT_CACHE_ROOT "pipeline/cache" CACHE STRING
    "Relative cache root written to path_tracer.runtime.json next to the executable. Empty disables it and falls back to --pipeline-cache-dir or LocalAppData.")
if(IS_ABSOLUTE "${PT_CACHE_ROOT}")
    message(FATAL_ERROR "PT_CACHE_ROOT must stay relative because the runtime resolves it against path_tracer.runtime.json")
endif()
if(NOT PT_CACHE_ROOT STREQUAL "")
    string(REPLACE "\\" "/" PT_CACHE_ROOT_JSON "${PT_CACHE_ROOT}")
    configure_file(path_tracer.runtime.json.in "${CMAKE_CURRENT_BINARY_DIR}/path_tracer.runtime.json" @ONLY)
    file(GENERATE OUTPUT "$<TARGET_FILE_DIR:warpmap_demo>/path_tracer.runtime.json"
                  INPUT "${CMAKE_CURRENT_BINARY_DIR}/path_tracer.runtime.json")
endif()

# SPIR-V goes where ZenBuiltinResourcesApplication::shaderLoadParams() looks: bin/app_resources/<demo>/shaders
set(PT_SPIRV_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/warpmap_demo/shaders")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.compute.sphere.proxy.hlsl" KEY "pt.compute.sphere" COMPILE_OPTIONS "-DPT_VARIANT_USE_RWMC=0" "-DPT_VARIANT_SCENE_KIND=${PT_SCENE_SPHERE}")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.compute.sphere.rwmc.proxy.hlsl" KEY "pt.compute.sphere.rwmc" COMPILE_OPTIONS "-DPT_VARIANT_USE_RWMC=1" "-DPT_VARIANT_SCENE_KIND=${PT_SCENE_SPHERE}")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.compute.triangle.proxy.hlsl" KEY "pt.compute.triangle" COMPILE_OPTIONS "-DPT_VARIANT_USE_RWMC=0")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.compute.triangle.rwmc.proxy.hlsl" KEY "pt.compute.triangle.rwmc" COMPILE_OPTIONS "-DPT_VARIANT_USE_RWMC=1")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.compute.rectangle.rwmc.proxy.hlsl" KEY "pt.compute.rectangle.rwmc" COMPILE_OPTIONS "-DPT_VARIANT_USE_RWMC=1" "-DPT_VARIANT_SCENE_KIND=${PT_SCENE_RECTANGLE}")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.compute.rectangle.proxy.hlsl" KEY "pt.compute.rectangle" COMPILE_OPTIONS "-DPT_VARIANT_USE_RWMC=0" "-DPT_VARIANT_SCENE_KIND=${PT_SCENE_RECTANGLE}")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/resolve.comp.hlsl" KEY "pt.compute.resolve")
PT_APPEND_SPIRV_RULE(VAR PT_JSON INPUT "app_resources/hlsl/spirv/pt.misc.proxy.hlsl" KEY "pt.misc")
PT_FINALIZE_JSON_PAYLOAD(INOUT PT_JSON)

# -O1experimental for Debug/RelWithDebInfo is already added by the NSC helper
# builtin HLSL is resolved from include dirs instead of NSC's embedded copy: the staged envmap_warp headers come first so they
# override the SDK (newer path_tracing/unidirectional.hlsl), then the SDK include dir, which also has rwmc/ and ext/ImGui/ that NSC doesn't embed
get_target_property(_pt_nbl_includes Nabla::Nabla INTERFACE_INCLUDE_DIRECTORIES)
list(GET _pt_nbl_includes 0 _pt_nbl_include_dir)
NBL_CREATE_NSC_COMPILE_RULES(
    TARGET warpmap_demo_spirv
    LINK_TO warpmap_demo
    BINARY_DIR "${PT_SPIRV_DIR}"
    MOUNT_POINT_DEFINE SHADER_ROOT
    COMMON_OPTIONS
        -I "${PROJECT_SOURCE_DIR}/common"  # KeyedQuantizedSequence.hlsl
        -I "${CMAKE_CURRENT_SOURCE_DIR}/include"
        -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources/hlsl"
        -I "${_nbl_envmap_warp_staged}/include"  # nbl/builtin/hlsl/sampling/warpmap.hlsl, set by envmap_warp.cmake
        -isystem "${_pt_nbl_include_dir}"
        -no-nbl-builtins
        -T lib_6_8
        -Wno-literal-range
        -DPT_CORNELL_BOX=${_pt_cornell_box}
    OUTPUT_VAR PT_KEYS
    INCLUDE nbl/this_example/builtin/build/spirv/keys.hpp
    NAMESPACE nbl::this_example::builtin::build
    INPUTS ${PT_JSON}
)
