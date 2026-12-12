file(GLOB_RECURSE sources CONFIGURE_DEPENDS "*.cpp")
set(PATHTRACER_SOURCES
    main.cpp
    ${sources}
)
nabla_add_example(pathtracer ${PATHTRACER_SOURCES})

target_link_libraries(pathtracer PRIVATE nlohmann_json::nlohmann_json portable_file_dialogs Nabla::ext::ImGUI Nabla::ext::MitsubaLoader Nabla::ext::FullScreenTriangle Nabla::ext::Cameras)

target_include_directories(pathtracer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
	"${CMAKE_CURRENT_SOURCE_DIR}/src"
	"${CMAKE_CURRENT_SOURCE_DIR}/app_resources")

set(SM 6_9)
set(JSON [=[
[
    {
        "INPUT": "app_resources/pathtrace/previs.hlsl",
        "KEY": "pathtrace_previs",
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty",
        "COMPILE_OPTIONS": ["-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_MIS_MODE=0", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_bxdf_only",
        "COMPILE_OPTIONS": ["-DNBL_MIS_MODE=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tree",
        "COMPILE_OPTIONS": ["-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_nee_only_tree",
        "COMPILE_OPTIONS": ["-DNBL_MIS_MODE=0", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_uniform",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_uniform_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=0", "-DNBL_MIS_MODE=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_arvo",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_arvo_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=0", "-DNBL_MIS_MODE=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_projected",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_projected_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=0", "-DNBL_MIS_MODE=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_uniform_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_uniform_alias_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_MIS_MODE=0", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_arvo_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_arvo_alias_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_MIS_MODE=0", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_projected_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/beauty.hlsl",
        "KEY": "pathtrace_beauty_tri_projected_alias_nee_only",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_MIS_MODE=0", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_beauty.hlsl",
        "KEY": "wavefront_beauty_obb",
        "COMPILE_OPTIONS": ["-DNBL_WAVEFRONT=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_beauty.hlsl",
        "KEY": "wavefront_beauty_tri",
        "COMPILE_OPTIONS": ["-DNBL_WAVEFRONT=1", "-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_obb_tree_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_tri_uniform_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_tri_arvo_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_tri_projected_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_obb_alias_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_tri_uniform_alias_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_tri_arvo_alias_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_nee_sample.comp.hlsl",
        "KEY": "wavefront_nee_sample_tri_projected_alias_both",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_resolve.comp.hlsl",
        "KEY": "wavefront_resolve",
        "COMPILE_OPTIONS": ["-DNBL_WAVEFRONT=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_init.comp.hlsl",
        "KEY": "wavefront_init",
        "COMPILE_OPTIONS": ["-DNBL_WAVEFRONT=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_prep.comp.hlsl",
        "KEY": "wavefront_prep",
        "COMPILE_OPTIONS": ["-DNBL_WAVEFRONT=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_regen.comp.hlsl",
        "KEY": "wavefront_regen",
        "COMPILE_OPTIONS": ["-DNBL_WAVEFRONT=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_obb_tree",
        "COMPILE_OPTIONS": ["-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_tri_uniform",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_tri_arvo",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_tri_projected",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=0"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_obb_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_tri_uniform_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=1", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_tri_arvo_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=2", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/wavefront_emission.comp.hlsl",
        "KEY": "wavefront_emission_tri_projected_alias",
        "COMPILE_OPTIONS": ["-DNBL_NEE_LEAF_MODE=3", "-DNBL_NEE_USE_ALIAS=1"],
    },
    {
        "INPUT": "app_resources/pathtrace/debug.hlsl",
        "KEY": "pathtrace_debug",
    },
	{
        "INPUT": "app_resources/present/default.hlsl",
        "KEY": "present_default",
    }
]
]=])
string(CONFIGURE "${JSON}" JSON)

NBL_CREATE_NSC_COMPILE_RULES(
  TARGET pathtracer_shaders
  LINK_TO pathtracer
  BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/pathtracer/shaders"
  OUTPUT_VAR KEYS
  INCLUDE pathtracer/keys.hpp
  COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources" -I "${CMAKE_CURRENT_SOURCE_DIR}/include" -I "${CMAKE_CURRENT_SOURCE_DIR}/../../common"
  MOUNT_POINT_DEFINE SHADER_ROOT
  NAMESPACE pathtracer::builtin
  INPUTS ${JSON}
)

