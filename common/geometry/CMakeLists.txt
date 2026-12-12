set(JSON [=[
[
    {
		"INPUT": "shaders/unified.hlsl",
		"KEY": "shaders/geometry/unified",
        "COMPILE_OPTIONS": ["-T", "lib_6_6"],
		"CAPS": []
    }
]
]=])

NBL_CREATE_NSC_COMPILE_RULES(
    TARGET geometry_shaders
    BINARY_DIR "${CMAKE_BINARY_DIR}/bin/app_resources/geometry/shaders"
    OUTPUT_VAR KEYS
    INCLUDE geometry/keys.hpp
    MOUNT_POINT_DEFINE SHADER_ROOT
    NAMESPACE geometry::builtin
    INPUTS ${JSON}
)