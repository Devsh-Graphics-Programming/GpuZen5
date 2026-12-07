nabla_add_example(bxdf_unit_tests main.cpp)

include(FetchContent)

FetchContent_Declare(json URL https://github.com/nlohmann/json/archive/v3.12.0.tar.gz)
FetchContent_MakeAvailable(json)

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
  TARGET shaders
  LINK_TO bxdf_unit_tests
  BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/shaders"
  OUTPUT_VAR KEYS
  INCLUDE keys.hpp
  MOUNT_POINT_DEFINE SHADER_ROOT
  NAMESPACE demo
  INPUTS ${JSON}
)
