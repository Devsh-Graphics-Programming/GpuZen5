// Temporary, will be removed after gpu-zen build is available
#ifndef _GPUZEN_NBL_ENVMAP_WARP_H_
#define _GPUZEN_NBL_ENVMAP_WARP_H_

#include "nabla.h"

#pragma push_macro("NBL_API2")
#undef NBL_API2
#define NBL_API2
#include "nbl/video/sampling/CEnvmapWarpGenerator.h"
#pragma pop_macro("NBL_API2")

#include "nbl/envmap_warp/builtin/CArchive.h"

#endif
