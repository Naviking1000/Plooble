#pragma once
#include <SFML/Graphics.hpp>
#include "cuda_runtime.h"
#include "cuda_gl_interop.h"
#include "device_launch_parameters.h"

class Graphics 
{
private:
    int2 dim;
    size_t imageSize;
		cudaGraphicsResource_t res;
		cudaSurfaceObject_t buf = 0;
public:
    int Init(sf::Texture* tex);
    void draw();
    size_t getBufSize();
    void End();
    Graphics(int width, int height);
};
