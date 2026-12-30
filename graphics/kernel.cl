__kernel void draw(__write_only image2d_t out)
{
	const int2 coord = (int2)(get_global_id(0), get_global_id(1));
	// const float2 pixelCoord = (float2)(coord.x / (float)dim.x, coord.y / (float)dim.y);
	float4 pixelColor = (float4)(0.0f);

#include "graphics/draw3D.inl"

	write_imagef(out, coord, pixelColor);
}
