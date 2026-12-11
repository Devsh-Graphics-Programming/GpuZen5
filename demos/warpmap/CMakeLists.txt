include("${PROJECT_SOURCE_DIR}/cmake/argparse.cmake")

nabla_add_example(warpmap_demo main.cpp)
target_include_directories(warpmap_demo PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(warpmap_demo PRIVATE
    Nabla::ext::ImGUI argparse nlohmann_json::nlohmann_json)
target_compile_definitions(warpmap_demo PRIVATE PATH_TRACER_BUILD_CONFIG_NAME="$<CONFIG>")

get_target_property(_pt_nbl_includes Nabla::Nabla INTERFACE_INCLUDE_DIRECTORIES)
list(GET _pt_nbl_includes 0 _pt_nbl_include_dir)
NBL_CREATE_RESOURCE_ARCHIVE(
    TARGET warpmap_demo_sampling_builtins
    LINK_TO warpmap_demo
    BIND "${_pt_nbl_include_dir}/nbl/builtin/hlsl/sampling"
    NAMESPACE nbl::this_example::sampling_builtin
    BUILTINS spherical_mapping.hlsl)

option(WARPMAP_CORNELL_BOX "Start warpmap in the Cornell box scene" ON)
target_compile_definitions(warpmap_demo PRIVATE PT_CORNELL_BOX_DEFAULT=$<BOOL:${WARPMAP_CORNELL_BOX}>)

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

set(PT_SPIRV_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/warpmap_demo/shaders")
set(PT_JSON "")
foreach(geometry IN ITEMS sphere triangle rectangle)
    string(TOUPPER "${geometry}" geometry_define)
    foreach(rwmc IN ITEMS 0 1)
        set(key "pt.compute.${geometry}")
        if(rwmc)
            string(APPEND key ".rwmc")
        endif()
        foreach(cornell IN ITEMS 0 1)
            set(variant_key "${key}")
            if(cornell)
                string(APPEND variant_key ".cornell")
            endif()
            string(APPEND PT_JSON
                "{\"INPUT\":\"app_resources/hlsl/render.library.hlsl\","
                "\"KEY\":\"${variant_key}\","
                "\"COMPILE_OPTIONS\":[\"-DPT_LIGHT_${geometry_define}=1\","
                "\"-DPATH_TRACER_USE_RWMC=${rwmc}\",\"-DPT_CORNELL_BOX=${cornell}\"]},")
        endforeach()
    endforeach()
endforeach()
set(PT_JSON "[${PT_JSON}
    {\"INPUT\":\"app_resources/hlsl/resolve.comp.hlsl\",\"KEY\":\"pt.compute.resolve\",\"COMPILE_OPTIONS\":[\"-E\",\"resolve\"]},
    {\"INPUT\":\"app_resources/hlsl/present.frag.hlsl\",\"KEY\":\"pt.present\"},
    {\"INPUT\":\"app_resources/hlsl/imgui.unified.hlsl\",\"KEY\":\"pt.imgui\"}
]")

NBL_CREATE_NSC_COMPILE_RULES(
    TARGET warpmap_demo_spirv
    LINK_TO warpmap_demo
    BINARY_DIR "${PT_SPIRV_DIR}"
    MOUNT_POINT_DEFINE SHADER_ROOT
    COMMON_OPTIONS
        -I "${PROJECT_SOURCE_DIR}/common"
        -I "${CMAKE_CURRENT_SOURCE_DIR}/include"
        -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources/hlsl"
        -isystem "${_pt_nbl_include_dir}"
        -no-nbl-builtins
        -T lib_6_8
        -Wno-literal-range
    OUTPUT_VAR PT_KEYS
    INCLUDE nbl/this_example/builtin/build/spirv/keys.hpp
    NAMESPACE nbl::this_example::builtin::build
    INPUTS ${PT_JSON}
)
