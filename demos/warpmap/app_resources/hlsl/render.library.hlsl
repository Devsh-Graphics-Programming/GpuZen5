#include "compute.render.common.hlsl"

#if defined(PT_LIGHT_SPHERE)
#include "scene_sphere_light.hlsl"
#elif defined(PT_LIGHT_TRIANGLE)
#include "scene_triangle_light.hlsl"
#elif defined(PT_LIGHT_RECTANGLE)
#include "scene_rectangle_light.hlsl"
#else
#error A warpmap light geometry must be selected
#endif

#include "compute_render_scene_impl.hlsl"

#if defined(PT_LIGHT_SPHERE)
#define PATH_TRACER_ENTRYPOINT_POLYGON_METHOD PPM_SOLID_ANGLE
#include "compute.render.persistent.entrypoints.hlsl"
#else
#define PATH_TRACER_ENTRYPOINT_POLYGON_METHOD PPM_APPROX_PROJECTED_SOLID_ANGLE
#include "compute.render.persistent.entrypoints.hlsl"

#define PATH_TRACER_ENTRYPOINT_NAME mainPersistentArea
#define PATH_TRACER_ENTRYPOINT_POLYGON_METHOD PPM_AREA
#include "compute.render.persistent.entrypoints.hlsl"

#define PATH_TRACER_ENTRYPOINT_NAME mainPersistentSolidAngle
#define PATH_TRACER_ENTRYPOINT_POLYGON_METHOD PPM_SOLID_ANGLE
#include "compute.render.persistent.entrypoints.hlsl"

#define PATH_TRACER_ENTRYPOINT_NAME mainPersistentBxdfProjectedSolidAngle
#define PATH_TRACER_ENTRYPOINT_POLYGON_METHOD PPM_APPROX_BXDF_PROJECTED_SOLID_ANGLE
#include "compute.render.persistent.entrypoints.hlsl"
#endif
