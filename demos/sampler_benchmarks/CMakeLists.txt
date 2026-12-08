nabla_add_example(sampler_benchmarks main.cpp)

set(DEPENDS
  app_resources/shaders/test_compile.comp.hlsl
  app_resources/shaders/linear_test.comp.hlsl
  app_resources/shaders/uniform_hemisphere_test.comp.hlsl
  app_resources/shaders/uniform_sphere_test.comp.hlsl
  app_resources/shaders/projected_hemisphere_test.comp.hlsl
  app_resources/shaders/projected_sphere_test.comp.hlsl
  app_resources/shaders/spherical_triangle.comp.hlsl
  app_resources/shaders/concentric_mapping_test.comp.hlsl
  app_resources/shaders/polar_mapping_test.comp.hlsl
  app_resources/shaders/bilinear_test.comp.hlsl
  app_resources/shaders/box_muller_transform_test.comp.hlsl
  app_resources/shaders/projected_spherical_triangle_test.comp.hlsl
  app_resources/shaders/projected_spherical_rectangle_test.comp.hlsl
  app_resources/shaders/spherical_rectangle_test.comp.hlsl
  app_resources/shaders/alias_table_test.comp.hlsl
  app_resources/shaders/cumulative_probability_test.comp.hlsl
  app_resources/common/linear.hlsl
  app_resources/common/uniform_hemisphere.hlsl
  app_resources/common/uniform_sphere.hlsl
  app_resources/common/projected_hemisphere.hlsl
  app_resources/common/projected_sphere.hlsl
  app_resources/common/spherical_triangle.hlsl
  app_resources/common/bilinear.hlsl
  app_resources/common/box_muller_transform.hlsl
  app_resources/common/projected_spherical_triangle.hlsl
  app_resources/common/projected_spherical_rectangle.hlsl
  app_resources/common/spherical_rectangle.hlsl
  app_resources/common/concentric_mapping.hlsl
  app_resources/common/polar_mapping.hlsl
  app_resources/common/discrete_sampler_bench.hlsl
  app_resources/common/alias_table.hlsl
  app_resources/common/cumulative_probability.hlsl
)
list(TRANSFORM DEPENDS PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")

target_sources(sampler_benchmarks PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CLinearTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CUniformHemisphereTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CUniformSphereTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CProjectedHemisphereTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CProjectedSphereTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CSphericalTriangleTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CConcentricMappingTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CPolarMappingTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CBilinearTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CBoxMullerTransformTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CProjectedSphericalTriangleTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CProjectedSphericalRectangleTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CSphericalRectangleTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CDiscreteTableTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CAliasTableGPUTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/CCumulativeProbabilityGPUTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/SamplerTestHelpers.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/tests/property/CSamplerPropertyTester.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks/CSamplerBenchmark.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks/CDiscreteSamplerBenchmark.h"
  ${DEPENDS}
)

set(BENCH_ITERS 2048)
set(WORKGROUP_SIZE 64)

target_compile_definitions(sampler_benchmarks PRIVATE
  BENCH_ITERS=${BENCH_ITERS}
  WORKGROUP_SIZE=${WORKGROUP_SIZE}
)

set(BENCH_OPTS "\"-DBENCH_ITERS=${BENCH_ITERS}\", \"-DWORKGROUP_SIZE=${WORKGROUP_SIZE}\"")

set(JSON "
[
  {
    \"INPUT\": \"app_resources/shaders/test_compile.comp.hlsl\",
    \"KEY\": \"shader\"
  },
  {
    \"INPUT\": \"app_resources/shaders/linear_test.comp.hlsl\",
    \"KEY\": \"linear_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/linear_test.comp.hlsl\",
    \"KEY\": \"linear_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/uniform_hemisphere_test.comp.hlsl\",
    \"KEY\": \"uniform_hemisphere_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/uniform_hemisphere_test.comp.hlsl\",
    \"KEY\": \"uniform_hemisphere_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/uniform_sphere_test.comp.hlsl\",
    \"KEY\": \"uniform_sphere_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/uniform_sphere_test.comp.hlsl\",
    \"KEY\": \"uniform_sphere_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_hemisphere_test.comp.hlsl\",
    \"KEY\": \"projected_hemisphere_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_hemisphere_test.comp.hlsl\",
    \"KEY\": \"projected_hemisphere_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_sphere_test.comp.hlsl\",
    \"KEY\": \"projected_sphere_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_sphere_test.comp.hlsl\",
    \"KEY\": \"projected_sphere_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/spherical_triangle.comp.hlsl\",
    \"KEY\": \"spherical_triangle\"
  },
  {
    \"INPUT\": \"app_resources/shaders/spherical_triangle.comp.hlsl\",
    \"KEY\": \"spherical_triangle_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/concentric_mapping_test.comp.hlsl\",
    \"KEY\": \"concentric_mapping_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/concentric_mapping_test.comp.hlsl\",
    \"KEY\": \"concentric_mapping_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/polar_mapping_test.comp.hlsl\",
    \"KEY\": \"polar_mapping_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/polar_mapping_test.comp.hlsl\",
    \"KEY\": \"polar_mapping_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/bilinear_test.comp.hlsl\",
    \"KEY\": \"bilinear_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/bilinear_test.comp.hlsl\",
    \"KEY\": \"bilinear_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/box_muller_transform_test.comp.hlsl\",
    \"KEY\": \"box_muller_transform_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/box_muller_transform_test.comp.hlsl\",
    \"KEY\": \"box_muller_transform_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_spherical_triangle_test.comp.hlsl\",
    \"KEY\": \"projected_spherical_triangle_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_spherical_triangle_test.comp.hlsl\",
    \"KEY\": \"projected_spherical_triangle_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"projected_spherical_rectangle_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/projected_spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"projected_spherical_rectangle_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/spherical_rectangle_test.comp.hlsl\",
    \"KEY\": \"spherical_rectangle_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/alias_table_test.comp.hlsl\",
    \"KEY\": \"alias_table_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/alias_table_test.comp.hlsl\",
    \"KEY\": \"alias_table_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  },
  {
    \"INPUT\": \"app_resources/shaders/cumulative_probability_test.comp.hlsl\",
    \"KEY\": \"cumulative_probability_test\"
  },
  {
    \"INPUT\": \"app_resources/shaders/cumulative_probability_test.comp.hlsl\",
    \"KEY\": \"cumulative_probability_bench\",
    \"COMPILE_OPTIONS\": [${BENCH_OPTS}]
  }
]
")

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
