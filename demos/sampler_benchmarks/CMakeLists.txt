nabla_add_example(sampler_benchmarks main.cpp)

target_link_libraries(sampler_benchmarks PRIVATE nlohmann_json::nlohmann_json)

file(GLOB_RECURSE sources CONFIGURE_DEPENDS "*.h" "*.hpp" "*.hlsl")
target_sources(sampler_benchmarks PRIVATE ${sources})

set(BENCH_ITERS 2048)
set(WORKGROUP_SIZE 64)

target_compile_definitions(sampler_benchmarks PRIVATE
    BENCH_ITERS=${BENCH_ITERS}
    WORKGROUP_SIZE=${WORKGROUP_SIZE}
)

set(BENCH_OPTS "\"-DBENCH_ITERS=${BENCH_ITERS}\", \"-DWORKGROUP_SIZE=${WORKGROUP_SIZE}\"")

set(JSON "")
foreach(name IN ITEMS linear uniform_hemisphere uniform_sphere projected_hemisphere projected_sphere spherical_triangle concentric_mapping polar_mapping bilinear box_muller_transform projected_spherical_triangle projected_spherical_rectangle)
    string(APPEND JSON "{\"INPUT\":\"app_resources/shaders/${name}_test.comp.hlsl\",\"KEY\":\"${name}_test\"},"
                       "{\"INPUT\":\"app_resources/shaders/${name}_test.comp.hlsl\",\"KEY\":\"${name}_bench_1_1\",\"COMPILE_OPTIONS\":[${BENCH_OPTS},\"-DBENCH_SAMPLES_PER_CREATE=1\"]},"
                       "{\"INPUT\":\"app_resources/shaders/${name}_test.comp.hlsl\",\"KEY\":\"${name}_bench_1_16\",\"COMPILE_OPTIONS\":[${BENCH_OPTS},\"-DBENCH_SAMPLES_PER_CREATE=16\"]},")
endforeach()

foreach(name IN ITEMS spherical_triangle projected_spherical_triangle projected_spherical_rectangle)
    string(APPEND JSON "{\"INPUT\":\"app_resources/shaders/${name}_test.comp.hlsl\",\"KEY\":\"${name}_bench_create_only\",\"COMPILE_OPTIONS\":[${BENCH_OPTS},\"-DBENCH_CREATE_ONLY\"]},")
endforeach()

set(JSON "[${JSON}
{
    \"INPUT\":\"app_resources/shaders/test_compile.comp.hlsl\",
    \"KEY\":\"shader\"
},
{
    \"INPUT\": \"app_resources/shaders/obb_pyramid_bench.comp.hlsl\",
    \"KEY\": \"obb_pyramid_bench_1_1\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=1\"]
},
{
    \"INPUT\": \"app_resources/shaders/obb_pyramid_bench.comp.hlsl\",
    \"KEY\": \"obb_pyramid_bench_1_16\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=16\"]
},
{
    \"INPUT\": \"app_resources/shaders/obb_pyramid_bench.comp.hlsl\",
    \"KEY\": \"obb_pyramid_bench_create_only\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_CREATE_ONLY\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_test\"
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_1_1_shape_observer\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=1\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_1_1_sa_extents\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=1\", \"-DBENCH_VARIANT_SA_EXTENTS\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_1_1_r0_extents\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=1\", \"-DBENCH_VARIANT_R0_EXTENTS\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_1_16_shape_observer\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=16\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_1_16_sa_extents\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=16\", \"-DBENCH_VARIANT_SA_EXTENTS\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_1_16_r0_extents\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_SAMPLES_PER_CREATE=16\", \"-DBENCH_VARIANT_R0_EXTENTS\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_create_only_shape_observer\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_CREATE_ONLY\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_create_only_sa_extents\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_CREATE_ONLY\", \"-DBENCH_VARIANT_SA_EXTENTS\"]
},
{
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench_create_only_r0_extents\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DBENCH_CREATE_ONLY\", \"-DBENCH_VARIANT_R0_EXTENTS\"]
},
{
    \"INPUT\": \"app_resources/shaders/packed_alias_test.comp.hlsl\",
    \"KEY\": \"packed_alias_a_test\"
},
{
    \"INPUT\": \"app_resources/shaders/packed_alias_test.comp.hlsl\",
    \"KEY\": \"packed_alias_b_test\",
    \"COMPILE_OPTIONS\": [\"-DNBL_PACKED_ALIAS_B\"]
},
{
    \"INPUT\": \"app_resources/shaders/packed_alias_test.comp.hlsl\",
    \"KEY\": \"packed_alias_a_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
},
{
    \"INPUT\": \"app_resources/shaders/packed_alias_test.comp.hlsl\",
    \"KEY\": \"packed_alias_b_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DNBL_PACKED_ALIAS_B\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_multi_test\"
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_single_test\",
    \"COMPILE_OPTIONS\": [\"-DNBL_LIGHTCUT_TREE_SINGLE_LEAF\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_below_plane_test\",
    \"COMPILE_OPTIONS\": [\"-DNBL_LIGHTCUT_TREE_BELOW_PLANE\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_distance_falloff_test\",
    \"COMPILE_OPTIONS\": [\"-DNBL_LIGHTCUT_TREE_DISTANCE_FALLOFF\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_inflated_bbox_test\",
    \"COMPILE_OPTIONS\": [\"-DNBL_LIGHTCUT_TREE_INFLATED_BBOX\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_depth2_test\",
    \"COMPILE_OPTIONS\": [\"-DNBL_LIGHTCUT_TREE_DEPTH2\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_bench_4ary\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DNBL_LIGHTCUT_TREE_ARITY=4\"]
},
{
    \"INPUT\": \"app_resources/shaders/stochastic_lightcut_tree_test.comp.hlsl\",
    \"KEY\": \"stochastic_lightcut_tree_bench_8ary\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DNBL_LIGHTCUT_TREE_ARITY=8\"]
},
{
    \"INPUT\": \"app_resources/shaders/cumulative_probability_test.comp.hlsl\",
    \"KEY\": \"cumulative_probability_test\"
},
{
    \"INPUT\": \"app_resources/shaders/cumulative_probability_test.comp.hlsl\",
    \"KEY\": \"cumulative_probability_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
},
{
    \"INPUT\": \"app_resources/shaders/cumulative_probability_test.comp.hlsl\",
    \"KEY\": \"cumulative_probability_yolo_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DNBL_CUMPROB_YOLO_READS\"]
},
{
    \"INPUT\": \"app_resources/shaders/cumulative_probability_test.comp.hlsl\",
    \"KEY\": \"cumulative_probability_eytzinger_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}, \"-DNBL_CUMPROB_EYTZINGER\"]
}]")

NBL_CREATE_NSC_COMPILE_RULES(
  TARGET sampler_benchmarks_shaders
  LINK_TO sampler_benchmarks
  BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/sampler_benchmarks/shaders"
  OUTPUT_VAR KEYS
  INCLUDE sampler_benchmarks/keys.hpp
  COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources" -DWORKGROUP_SIZE=${WORKGROUP_SIZE}
  MOUNT_POINT_DEFINE SHADER_ROOT
  NAMESPACE sampler_benchmarks::builtin
  INPUTS ${JSON}
)
