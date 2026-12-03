#ifndef RENDER_H
#define RENDER_H

#include <vulkan/vulkan.hpp>

class Renderer
{
public:
	Renderer();
	~Renderer();

private:
	std::unique_ptr<RenderWindow> m_window;

};

#endif
