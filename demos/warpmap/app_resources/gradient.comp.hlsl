#include "common.hlsl"

[[vk::push_constant]] PushConstants pc;

[[vk::binding(0, 0)]] [[vk::image_format("rgba16f")]] RWTexture2D<float32_t4> outImage;

[numthreads(WorkgroupSizeX, WorkgroupSizeY, 1)]
[shader("compute")]
void main(uint32_t3 id : SV_DispatchThreadID)
{
	if (id.x >= pc.width || id.y >= pc.height)
		return;

	const float32_t2 uv = (float32_t2(id.xy) + 0.5f) / float32_t2(pc.width, pc.height);

	// horizontal red ramp, vertical green ramp, blue slowly pulses over time
	const float32_t blue = 0.5f + 0.5f * sin(pc.time);
	outImage[id.xy] = float32_t4(uv.x, uv.y, blue, 1.0f);
}
