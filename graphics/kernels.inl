__global__ void PloobleFrame(cudaSurfaceObject_t frameBuffer, int2 dim)
{
	int x = threadIdx.x + blockDim.x * blockIdx.x;
	int y = threadIdx.y + blockDim.y * blockIdx.y;
	if (x >= dim.x || y >= dim.y) return;
	int ind = x + y * dim.x;

	surf2Dwrite(make_uchar4(255, 0, 255, 255), frameBuffer, x * 4, y);
}
