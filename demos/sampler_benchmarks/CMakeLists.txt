nabla_add_example(sampler_benchmarks main.cpp)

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
foreach(name IN ITEMS linear uniform_hemisphere uniform_sphere projected_hemisphere projected_sphere concentric_mapping polar_mapping bilinear box_muller_transform projected_spherical_triangle projected_spherical_rectangle spherical_rectangle alias_table cumulative_probability)
    string(APPEND JSON "{\"INPUT\":\"app_resources/shaders/${name}_test.comp.hlsl\",\"KEY\":\"${name}_test\"},"
                       "{\"INPUT\":\"app_resources/shaders/${name}_test.comp.hlsl\",\"KEY\":\"${name}_bench\",\"COMPILE_OPTIONS\":[${BENCH_OPTS}]},")
endforeach()
set(JSON "[${JSON}
{
    \"INPUT\":\"app_resources/shaders/test_compile.comp.hlsl\",
    \"KEY\":\"shader\"
},
{
    \"INPUT\": \"app_resources/shaders/spherical_triangle.comp.hlsl\",
    \"KEY\": \"spherical_triangle\"
},
{
    \"INPUT\": \"app_resources/shaders/spherical_triangle.comp.hlsl\",
    \"KEY\": \"spherical_triangle_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
}]")

NBL_CREATE_NSC_COMPILE_RULES(
  TARGET sampler_benchmarks_shaders
  LINK_TO sampler_benchmarks
  BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/sampler_benchmarks/shaders"
  OUTPUT_VAR KEYS
  INCLUDE sampler_benchmarks/keys.hpp
  COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources"
  MOUNT_POINT_DEFINE SHADER_ROOT
  NAMESPACE sampler_benchmarks::builtin
  INPUTS ${JSON}
)
