#include "graphics.hpp"
#include <iostream>
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#include <GL/wgl.h>
#else
#include <GL/glx.h>
#endif

int Graphics::Init(sf::Texture* tex)
{
	imageSize = dim.x * dim.y;

	std::vector<cl::Platform> plats;
	cl::Platform::get(&plats);
	if (plats.size() < 1)
	{
		std::cout << "No platform" << std::endl;
		return 1;
	}

	// Get the primary platform
	auto plat = plats[0];

	std::cout << "Using platform: " << plat.getInfo<CL_PLATFORM_NAME>() << std::endl;

	std::vector<cl::Device> devs;
	plat.getDevices(CL_DEVICE_TYPE_ALL, &devs);
	if (devs.size() < 1)
	{
		std::cout << "No device" << std::endl;
		return 1;
	}

	// Get the primary device
	dev = devs[0];

	std::cout << "With device: " << dev.getInfo<CL_DEVICE_NAME>() << std::endl;

#ifdef _WIN32
	cl_context_properties props[] = {
		CL_CONTEXT_PLATFORM,  (cl_context_properties)plat(),
		CL_GL_CONTEXT_KHR,    (cl_context_properties)wglGetCurrentContext(),
		CL_WGL_HDC_KHR,       (cl_context_properties)wglGetCurrentDC(),
		0
	};
#else
	cl_context_properties props[] = {
		CL_CONTEXT_PLATFORM,  (cl_context_properties)plat(),
		CL_GL_CONTEXT_KHR,    (cl_context_properties)glXGetCurrentContext(),
		CL_GLX_DISPLAY_KHR,   (cl_context_properties)glXGetCurrentDisplay(),
		0
	};
#endif

	cl_int err = 0;
	// Create openCL context with selected device
	ctx = cl::Context(dev, props, nullptr, nullptr, &err);
	if (err != CL_SUCCESS) 
	{
		std::cout << "OpenCL context creation failed: " << err << std::endl;
		return 1;
	}

	glFinish();
	// Register frame buffer with OpenCL
	frame = cl::ImageGL(ctx, CL_MEM_READ_WRITE, GL_TEXTURE_2D, 0, tex->getNativeHandle(), &err);
	if (err != CL_SUCCESS)
	{
		std::cout << "OpenCL image creation failed: " << err << std::endl;
		return 1;
	}

	std::ifstream sourceFile;
	std::string sourceCode;
	sourceFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try
	{
		sourceFile.open("graphics/kernel.cl");
		std::stringstream stream;
		stream << sourceFile.rdbuf();
		sourceFile.close();
		sourceCode = stream.str();
	} catch (const std::ifstream::failure& e)
	{
		std::cout << "Error opening file: " << e.what() << std::endl;
		return 1;
	}

	cl::Program::Sources source;
	source.push_back(sourceCode);

	// Make program from the source code
	cl::Program program = cl::Program(ctx, source);

	// Build the program for the device
	if (program.build(dev) != CL_SUCCESS)
	{
		std::cout << "Error building: " << program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(dev) << std::endl;
		return 1;
	}

	kern = cl::Kernel(program, "draw", &err);
	if (err != CL_SUCCESS)
	{
		std::cout << "Kernel creation failed: " << err << std::endl;
		return 1;
	}

	kern.setArg(0, frame);

	glObj.push_back(frame);

	queue = cl::CommandQueue(ctx, dev);

	return 0;
}

void Graphics::draw()
{
	glFinish();
	queue.enqueueAcquireGLObjects(&glObj);

	cl::NDRange workSize(dim.x, dim.y);

	queue.enqueueNDRangeKernel(kern, cl::NullRange, workSize, cl::NDRange(1));
	queue.enqueueReleaseGLObjects(&glObj);
	queue.finish();
}

size_t Graphics::getBufSize()
{
	return imageSize;
}

Graphics::Graphics(int width, int height)
{
	this->dim = { width, height };
}
