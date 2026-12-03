#ifndef ENGINE_HPP
#define ENGINE_HPP

#include <memory>
#include "renderer.hpp"

class Engine{
public:
	Engine();
	~Engine();

private:
	std::unique_ptr<Renderer> m_renderer;
};

#endif
