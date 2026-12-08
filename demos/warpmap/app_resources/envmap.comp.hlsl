#include "common.hlsl"

[[vk::push_constant]] PushConstants pc;

[[vk::binding(0, 0)]] [[vk::image_format("rgba16f")]] RWTexture2D<float32_t4> outImage;
[[vk::binding(1, 0)]] Texture2D<float32_t4> envMap;
[[vk::binding(2, 0)]] Texture2DArray<float32_t2> warpMap;

[numthreads(WorkgroupSizeX, WorkgroupSizeY, 1)]
[shader("compute")]
void main(uint32_t3 id : SV_DispatchThreadID)
{
	if (id.x >= pc.width || id.y >= pc.height)
		return;

	const float32_t2 uv = (float32_t2(id.xy) + 0.5f) / float32_t2(pc.width, pc.height);

	if (pc.view == ViewWarpMap)
	{
		uint32_t warpWidth, warpHeight, warpLayers;
		warpMap.GetDimensions(warpWidth, warpHeight, warpLayers);
		const uint32_t2 texel = min(uint32_t2(uv * float32_t2(warpWidth, warpHeight)), uint32_t2(warpWidth - 1, warpHeight - 1));
		outImage[id.xy] = float32_t4(warpMap.Load(int32_t4(texel, 0, 0)), 0.0f, 1.0f);
		return;
	}

	uint32_t envWidth, envHeight;
	envMap.GetDimensions(envWidth, envHeight);
	const uint32_t2 texel = min(uint32_t2(uv * float32_t2(envWidth, envHeight)), uint32_t2(envWidth - 1, envHeight - 1));

	const float32_t3 radiance = envMap.Load(int32_t3(texel, 0)).rgb;
	outImage[id.xy] = float32_t4(radiance * pc.exposure, 1.0f);
}
