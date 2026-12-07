#include "common.hlsl"

[[vk::push_constant]] PushConstants pc;

[[vk::binding(0, 0)]] [[vk::image_format("rgba16f")]] RWTexture2D<float32_t4> outImage;
[[vk::binding(1, 0)]] Texture2D<float32_t4> envMap;

[numthreads(WorkgroupSizeX, WorkgroupSizeY, 1)]
[shader("compute")]
void main(uint32_t3 id : SV_DispatchThreadID)
{
	if (id.x >= pc.width || id.y >= pc.height)
		return;

	uint32_t envWidth, envHeight;
	envMap.GetDimensions(envWidth, envHeight);
	const float32_t2 uv = (float32_t2(id.xy) + 0.5f) / float32_t2(pc.width, pc.height);
	const uint32_t2 texel = min(uint32_t2(uv * float32_t2(envWidth, envHeight)), uint32_t2(envWidth - 1, envHeight - 1));

	const float32_t3 radiance = envMap.Load(int32_t3(texel, 0)).rgb;
	outImage[id.xy] = float32_t4(radiance * pc.exposure, 1.0f);
}
