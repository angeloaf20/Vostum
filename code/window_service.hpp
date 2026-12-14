#ifndef RENDER_WINDOW_HPP
#define RENDER_WINDOW_HPP

#include "window_handle.hpp"

namespace ve {
	class RenderWindow
	{
	public:
		RenderWindow(int width, int height);
		~RenderWindow();

		void PollEvents();
		int GetWidth() const;
		int GetHeight() const;
		WindowHandle Handle() const;

	private:
		WindowHandle m_windowHandle = nullptr;
		int m_width;
		int m_height;
	};
}


#endif
