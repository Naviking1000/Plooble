#pragma once
#ifndef GRAPHICS_HPP
#define GRAPHICS_HPP

#include <SFML/Graphics.hpp>

#define CL_HPP_TARGET_OPENCL_VERSION 200
#include <CL/opencl.hpp>

#define int2 cl_int2

class Graphics 
{
private:
    int2 dim;
		cl::Device dev;
		cl::Context ctx;
		cl::CommandQueue queue;
		cl::Kernel kern;
		cl::ImageGL frame;
		std::vector<cl::Memory> glObj;
    size_t imageSize;
public:
    int Init(sf::Texture* tex);
    void draw();
    size_t getBufSize();
    Graphics(int width, int height);
};

#endif
