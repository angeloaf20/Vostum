#ifndef RENDER_WINDOW_HPP
#define RENDER_WINDOW_HPP

#include "window_handle.hpp"

class RenderWindow
{
public:
	RenderWindow();
	~RenderWindow();

private:
	WindowHandle m_windowHandle;
};

#endif
