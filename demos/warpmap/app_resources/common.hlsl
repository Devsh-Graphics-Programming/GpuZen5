#ifndef _WARPMAP_COMMON_HLSL_INCLUDED_
#define _WARPMAP_COMMON_HLSL_INCLUDED_

#include "nbl/builtin/hlsl/cpp_compat.hlsl"

NBL_CONSTEXPR uint32_t WorkgroupSizeX = 16;
NBL_CONSTEXPR uint32_t WorkgroupSizeY = 16;

NBL_CONSTEXPR uint32_t ViewEnvMap = 0;
NBL_CONSTEXPR uint32_t ViewWarpMap = 1;

struct PushConstants
{
	uint32_t width;
	uint32_t height;
	float32_t exposure;
	uint32_t view;
};

#endif
