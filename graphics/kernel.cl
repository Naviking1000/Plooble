__kernel void draw3D(__write_only image2d_t out)
{
	int2 coord = (int2)(get_global_id(0), get_global_id(1));
	float2 pixelCoord = (float2)(coord.x / (float)dim.x, coord.y / (float)dim.y);
	float4 pixelColor = (float4)(0.0f);

	#include "draw3D.inl"

	write_imagef(out, coord, pixelColor);
}
