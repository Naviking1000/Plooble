#include "graphics.cuh"
#include "kernels.inl"

int Graphics::Init(sf::Texture* tex)
{
	imageSize = dim.x * dim.y * 4;

	if (cudaSuccess != cudaGraphicsGLRegisterImage(&this->res,
				tex->getNativeHandle(),
				GL_TEXTURE_2D,
				cudaGraphicsRegisterFlagsSurfaceLoadStore))
		return 1;

	cudaGraphicsMapResources(1, &res, 0);

	cudaArray_t bufArray;
	cudaGraphicsSubResourceGetMappedArray(&bufArray, res, 0, 0);

	cudaResourceDesc resDesc = {};
	resDesc.resType = cudaResourceTypeArray;
	resDesc.res.array.array = bufArray;

	cudaCreateSurfaceObject(&buf, &resDesc);

	cudaGraphicsUnmapResources(1, &res, 0);

	return 0;
}

void Graphics::draw()
{
	dim3 bSize = dim3(8, 8);
	dim3 gSize = dim3((dim.x + bSize.x - 1) / bSize.x,
			(dim.y + bSize.y - 1) / bSize.y);

	PloobleFrame<<<gSize, bSize>>>(buf, dim);
}

size_t Graphics::getBufSize()
{
	return imageSize;
}

void Graphics::End()
{
	cudaGraphicsUnregisterResource(res);
	cudaDestroySurfaceObject(buf);
}

Graphics::Graphics(int width, int height)
{
	this->dim = { width, height };
}
