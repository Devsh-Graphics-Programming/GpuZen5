#ifndef _WARPMAP_COMMON_HLSL_INCLUDED_
#define _WARPMAP_COMMON_HLSL_INCLUDED_

// Shared between C++ and HLSL
#include "nbl/builtin/hlsl/cpp_compat.hlsl"

NBL_CONSTEXPR uint32_t WorkgroupSizeX = 16;
NBL_CONSTEXPR uint32_t WorkgroupSizeY = 16;

struct PushConstants
{
	uint32_t width;
	uint32_t height;
	float32_t time;
};

#endif
