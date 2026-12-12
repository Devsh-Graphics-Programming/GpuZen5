file(GLOB_RECURSE sources CONFIGURE_DEPENDS "*.cpp")
set(VIS_SOURCES
    main.cpp
    ${sources}
)
nabla_add_example(solid_angle_visualizer ${VIS_SOURCES})

target_link_libraries(solid_angle_visualizer PRIVATE geometry_shaders Nabla::ext::ImGUI Nabla::ext::FullScreenTriangle Nabla::ext::Cameras)

target_include_directories(solid_angle_visualizer PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/app_resources")

set(SM 6_8)
set(SA_VIS "app_resources/hlsl/solid_angle_vis.frag.hlsl")
set(RAY_VIS "app_resources/hlsl/ray_vis.frag.hlsl")
set(BENCH "app_resources/hlsl/benchmark/benchmark.comp.hlsl")

set(JSON [=[
[
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_tri_sa",             	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::TRIANGLE_SOLID_ANGLE", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_tri_sa_dbg",         	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::TRIANGLE_SOLID_ANGLE", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_tri_psa",            	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::TRIANGLE_PROJECTED_SOLID_ANGLE", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_tri_psa_dbg",        	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::TRIANGLE_PROJECTED_SOLID_ANGLE", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_para",               	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJECTED_PARALLELOGRAM_SOLID_ANGLE", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_para_dbg",           	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJECTED_PARALLELOGRAM_SOLID_ANGLE", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_rectangle",          	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SPH_RECT_FROM_PYRAMID", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_rectangle_dbg",      	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SPH_RECT_FROM_PYRAMID", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_bilinear",           	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::BILINEAR_FROM_PYRAMID", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_bilinear_dbg",       	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::BILINEAR_FROM_PYRAMID", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_proj_rectangle",     	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJ_SPH_RECT_FROM_PYRAMID", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_proj_rectangle_dbg", 	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJ_SPH_RECT_FROM_PYRAMID", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_proj_rectangle_mis",     "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJ_SPH_RECT_MIS_FROM_PYRAMID", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_proj_rectangle_mis_dbg", "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJ_SPH_RECT_MIS_FROM_PYRAMID", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_silhouette",         	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SILHOUETTE_CREATION_ONLY", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_silhouette_dbg",     	  "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SILHOUETTE_CREATION_ONLY", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_pyramid",               "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PYRAMID_CREATION_ONLY", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_pyramid_dbg",           "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PYRAMID_CREATION_ONLY", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_caliper_pyramid",       "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::CALIPER_PYRAMID_CREATION_ONLY", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_caliper_pyramid_dbg",   "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::CALIPER_PYRAMID_CREATION_ONLY", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_caliper_rectangle",     "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SPH_RECT_FROM_CALIPER_PYRAMID", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_caliper_rectangle_dbg", "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SPH_RECT_FROM_CALIPER_PYRAMID", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_obb_face",              "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::OBB_FACE_DIRECT", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${SA_VIS}", "KEY": "sa_vis_obb_face_dbg",          "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::OBB_FACE_DIRECT", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},

    {"INPUT": "${RAY_VIS}", "KEY": "ray_vis",     "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DDEBUG_DATA=0", "-DVISUALIZE_SAMPLES=0"]},
    {"INPUT": "${RAY_VIS}", "KEY": "ray_vis_dbg", "COMPILE_OPTIONS": ["-T", "ps_${SM}", "-DDEBUG_DATA=1", "-DVISUALIZE_SAMPLES=1"]},

    {"INPUT": "${BENCH}", "KEY": "benchmark_tri_sa",                   "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::TRIANGLE_SOLID_ANGLE"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_tri_psa",                  "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::TRIANGLE_PROJECTED_SOLID_ANGLE"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_para",                     "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJECTED_PARALLELOGRAM_SOLID_ANGLE"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_bilinear",                 "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::BILINEAR_FROM_PYRAMID"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_rectangle",                "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SPH_RECT_FROM_PYRAMID"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_proj_rectangle",           "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJ_SPH_RECT_FROM_PYRAMID"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_proj_rectangle_mis",       "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PROJ_SPH_RECT_MIS_FROM_PYRAMID"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_silhouette",               "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SILHOUETTE_CREATION_ONLY"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_pyramid_creation",         "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::PYRAMID_CREATION_ONLY"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_caliper_pyramid_creation", "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::CALIPER_PYRAMID_CREATION_ONLY"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_caliper_rectangle",        "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::SPH_RECT_FROM_CALIPER_PYRAMID"]},
    {"INPUT": "${BENCH}", "KEY": "benchmark_obb_face_direct",          "COMPILE_OPTIONS": ["-T", "cs_${SM}", "-DSAMPLING_MODE_FLAGS_CONST=SAMPLING_MODE_FLAGS::OBB_FACE_DIRECT"]},
]
]=])
string(CONFIGURE "${JSON}" JSON)

set(COMPILE_OPTIONS
    -I "${CMAKE_CURRENT_SOURCE_DIR}"
    -Zi -Qembed_debug

    # -fspv-debug=file
    # -fspv-debug=source
    # -fspv-debug=line
    -enable-16bit-types
)

NBL_CREATE_NSC_COMPILE_RULES(
  TARGET solid_angle_visualizer_shaders
  LINK_TO solid_angle_visualizer
  BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/solid_angle_visualizer/shaders"
  OUTPUT_VAR KEYS
  INCLUDE solid_angle_visualizer/keys.hpp
  COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}" -Zi -enable-16bit-types
  MOUNT_POINT_DEFINE SHADER_ROOT
  NAMESPACE solid_angle_visualizer::builtin
  INPUTS ${JSON}
)
