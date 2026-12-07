nabla_add_example(bxdf_unit_tests main.cpp)

target_link_libraries(bxdf_unit_tests PRIVATE nlohmann_json::nlohmann_json)

set(JSON [=[
[
  {
    "INPUT": "app_resources/test_compile.comp.hlsl",
    "KEY": "shader",
    "COMPILE_OPTIONS": ["-T", "cs_6_8"],
    "DEPENDS": [],
    "CAPS": []
  }
]
]=])

NBL_CREATE_NSC_COMPILE_RULES(
  TARGET bxdf_unit_tests_shaders
  LINK_TO bxdf_unit_tests
  BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/bxdf_unit_tests/shaders"
  OUTPUT_VAR KEYS
  INCLUDE bxdf_unit_tests/keys.hpp
  MOUNT_POINT_DEFINE SHADER_ROOT
  NAMESPACE bxdf_unit_tests::builtin
  COMMON_OPTIONS -I "${CMAKE_CURRENT_SOURCE_DIR}/app_resources"
  INPUTS ${JSON}
)

NBL_CREATE_RESOURCE_ARCHIVE(
    TARGET bxdf_unit_tests_shader_archive
    LINK_TO bxdf_unit_tests
    BIND "${CMAKE_BINARY_DIR}/bin/app_resources/bxdf_unit_tests/shaders"
    NAMESPACE bxdf_unit_tests::builtin
    BUILTINS ${KEYS}
)
