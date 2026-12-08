#if !defined(PATHTRACER_SCENE_BASE_MULTI_INCLUDE)
	#ifndef _PATHTRACER_EXAMPLE_SCENE_BASE_INCLUDED_
	#define _PATHTRACER_EXAMPLE_SCENE_BASE_INCLUDED_
	#define PATHTRACER_SCENE_BASE_EMIT_BODY 1
	#endif
#else
	#define PATHTRACER_SCENE_BASE_EMIT_BODY 1
#endif

#if PATHTRACER_SCENE_BASE_EMIT_BODY

#define SCENE1 1

// GpuZen: PT_CORNELL_BOX=1 (CMake option WARPMAP_CORNELL_BOX) swaps the scene for a Cornell box made of rectangles:
// box spans x,z in [-1,1], y in [0,2], open towards -z where the camera is, with a mirror and a glass sphere inside.
// The C++ side moves the default camera in front of the opening and the light under the ceiling.
#ifndef PT_CORNELL_BOX
#define PT_CORNELL_BOX 0
#endif

using namespace nbl;
using namespace hlsl;


struct SceneBase
{
    using scalar_type = float;
    using vector3_type = vector<scalar_type, 3>;
    using light_type = Light<vector3_type>;
    using light_id_type = LightID;

#if PT_CORNELL_BOX
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_SPHERE_COUNT = 2u;
    // non-emissive rectangles, scenes put them after any rectangle light
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_WALL_COUNT = 5u;
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_BXDF_COUNT = 6u;
#else
#if SCENE1
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_SPHERE_COUNT = 1u;
#else
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_SPHERE_COUNT = 10u;
#endif
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_WALL_COUNT = 0u;
    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_BXDF_COUNT = 10u;
#endif

    NBL_CONSTEXPR_STATIC_INLINE uint32_t SCENE_LIGHT_COUNT = 1u;
    NBL_CONSTEXPR_STATIC_INLINE scalar_type SCENE_RADIUS = 200; // For now we hardcoded this value

    static const Shape<scalar_type, PST_SPHERE> scene_spheres[SCENE_SPHERE_COUNT];
#if PT_CORNELL_BOX
    static const Shape<scalar_type, PST_RECTANGLE> scene_walls[SCENE_WALL_COUNT];
#endif

    struct MatLightID
    {
        using light_id_type = LightID;
        using material_id_type = MaterialID;

        light_id_type lightID;
        material_id_type matID;

        static MatLightID createFromPacked(uint32_t packedID)
        {
            MatLightID retval;
            retval.lightID.id = _static_cast<uint16_t>(glsl::bitfieldExtract(packedID, 16, 16));
            retval.matID.id = _static_cast<uint16_t>(glsl::bitfieldExtract(packedID, 0, 16));
            return retval;
        }

        light_id_type getLightID() NBL_CONST_MEMBER_FUNC { return lightID; }
        material_id_type getMaterialID() NBL_CONST_MEMBER_FUNC { return matID; }

        bool isLight() NBL_CONST_MEMBER_FUNC { return lightID.id != light_id_type::INVALID_ID; }
        bool canContinuePath() NBL_CONST_MEMBER_FUNC { return matID.id != material_id_type::INVALID_ID; }
    };
    using mat_light_id_type = MatLightID;

    scalar_type getRadius() NBL_CONST_MEMBER_FUNC { return SCENE_RADIUS; }
};

#if PT_CORNELL_BOX
// bxdf ids index the Cornell bxdfs table below
const Shape<float, PST_SPHERE> SceneBase::scene_spheres[SCENE_SPHERE_COUNT] = {
    Shape<float, PST_SPHERE>::create(float3(-0.45, 0.35, 0.35), 0.35, 3u, SceneBase::light_id_type::INVALID_ID), // mirror
    Shape<float, PST_SPHERE>::create(float3(0.45, 0.35, -0.3), 0.35, 4u, SceneBase::light_id_type::INVALID_ID)   // glass
};

// only the geometric normal gets flipped towards the ray, shading uses edge0 x edge1 as is,
// so every wall's edges are ordered to make that normal face into the box
const Shape<float, PST_RECTANGLE> SceneBase::scene_walls[SCENE_WALL_COUNT] = {
    Shape<float, PST_RECTANGLE>::create(float3(-1.0, 0.0, -1.0), float3(0.0, 0.0, 2.0), float3(2.0, 0.0, 0.0), 0u, SceneBase::light_id_type::INVALID_ID), // floor, +y
    Shape<float, PST_RECTANGLE>::create(float3(-1.0, 2.0, -1.0), float3(2.0, 0.0, 0.0), float3(0.0, 0.0, 2.0), 0u, SceneBase::light_id_type::INVALID_ID), // ceiling, -y
    Shape<float, PST_RECTANGLE>::create(float3(-1.0, 0.0, 1.0), float3(0.0, 2.0, 0.0), float3(2.0, 0.0, 0.0), 0u, SceneBase::light_id_type::INVALID_ID),  // back, -z
    Shape<float, PST_RECTANGLE>::create(float3(1.0, 0.0, -1.0), float3(0.0, 0.0, 2.0), float3(0.0, 2.0, 0.0), 1u, SceneBase::light_id_type::INVALID_ID),  // x=+1 (screen left), red, -x
    Shape<float, PST_RECTANGLE>::create(float3(-1.0, 0.0, -1.0), float3(0.0, 2.0, 0.0), float3(0.0, 0.0, 2.0), 2u, SceneBase::light_id_type::INVALID_ID)  // x=-1 (screen right), green, +x
};
#else
const Shape<float, PST_SPHERE> SceneBase::scene_spheres[SCENE_SPHERE_COUNT] = {
    Shape<float, PST_SPHERE>::create(float3(0.0, -100.5, -1.0), 100.0, 0u, SceneBase::light_id_type::INVALID_ID),
#ifndef SCENE1
    Shape<float, PST_SPHERE>::create(float3(2.0, 0.0, -1.0), 0.5, 1u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(0.0, 0.0, -1.0), 0.5, 2u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(-2.0, 0.0, -1.0), 0.5, 3u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(2.0, 0.0, 1.0), 0.5, 4u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(0.0, 0.0, 1.0), 0.5, 4u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(-2.0, 0.0, 1.0), 0.5, 5u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(0.5, 1.0, 0.5), 0.5, 6u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(-4.0, 0.0, 1.0), 0.5, 7u, SceneBase::light_id_type::INVALID_ID),
    Shape<float, PST_SPHERE>::create(float3(-4.0, 0.0, -1.0), 0.5, 8u, SceneBase::light_id_type::INVALID_ID),
#endif
};
#endif

using spectral_t = vector<float, 3>;
using bxdfnode_type = BxDFNode<spectral_t>;

#if PT_CORNELL_BOX
// the emissive one must stay last, the lights use SCENE_BXDF_COUNT-1
static const bxdfnode_type bxdfs[SceneBase::SCENE_BXDF_COUNT] = {
    bxdfnode_type::create(MaterialType::DIFFUSE, false, float2(0,0), spectral_t(0.73,0.73,0.73)),   // white
    bxdfnode_type::create(MaterialType::DIFFUSE, false, float2(0,0), spectral_t(0.63,0.065,0.05)),  // red
    bxdfnode_type::create(MaterialType::DIFFUSE, false, float2(0,0), spectral_t(0.14,0.45,0.091)),  // green
    bxdfnode_type::create(MaterialType::CONDUCTOR, false, float2(0,0), spectral_t(1.02,1.02,1.3), spectral_t(1.0,1.0,2.0)), // mirror
    bxdfnode_type::create(MaterialType::DIELECTRIC, false, float2(0.0625,0.0625), spectral_t(1,1,1), spectral_t(1.4,1.45,1.5)), // glass
    bxdfnode_type::create(MaterialType::EMISSIVE, LightEminence)
};
#else
static const bxdfnode_type bxdfs[SceneBase::SCENE_BXDF_COUNT] = {
    bxdfnode_type::create(MaterialType::CONDUCTOR, false, float2(0.1, 0.1), spectral_t(1.02,1.02,1.3), spectral_t(1.0,1.0,2.0)),
    // bxdfnode_type::create(MaterialType::DIFFUSE, false, float2(0,0), spectral_t(0.8,0.8,0.8)),
    bxdfnode_type::create(MaterialType::DIFFUSE, false, float2(0,0), spectral_t(0.8,0.4,0.4)),
    bxdfnode_type::create(MaterialType::DIFFUSE, false, float2(0,0), spectral_t(0.4,0.8,0.4)),
    bxdfnode_type::create(MaterialType::CONDUCTOR, false, float2(0,0), spectral_t(1.02,1.02,1.3), spectral_t(1.0,1.0,2.0)),
    bxdfnode_type::create(MaterialType::CONDUCTOR, false, float2(0,0), spectral_t(1.02,1.3,1.02), spectral_t(1.0,2.0,1.0)),
    bxdfnode_type::create(MaterialType::CONDUCTOR, false, float2(0.15,0.15), spectral_t(1.02,1.3,1.02), spectral_t(1.0,2.0,1.0)),
    bxdfnode_type::create(MaterialType::DIELECTRIC, false, float2(0.0625,0.0625), spectral_t(1,1,1), spectral_t(1.4,1.45,1.5)),
    bxdfnode_type::create(MaterialType::IRIDESCENT_CONDUCTOR, false, 0.0, 505.0, spectral_t(1.39,1.39,1.39), spectral_t(1.2,1.2,1.2), spectral_t(0.5,0.5,0.5)),
    bxdfnode_type::create(MaterialType::IRIDESCENT_DIELECTRIC, false, 0.0, 400.0, spectral_t(1.7,1.7,1.7), spectral_t(1.0,1.0,1.0), spectral_t(0,0,0)),
    bxdfnode_type::create(MaterialType::EMISSIVE, LightEminence)
};
#endif

#undef PATHTRACER_SCENE_BASE_EMIT_BODY
#endif
