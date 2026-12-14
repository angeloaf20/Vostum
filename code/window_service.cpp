#include "window_service.hpp"
#include "SDL3/SDL_events.h"
#include "event_dispatcher.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <stdexcept>
#include <string>

namespace ve {
	RenderWindow::RenderWindow(int width, int height) :
		m_width{ width },
		m_height{ height }
	{
		if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) 
		{
			throw std::runtime_error(std::string("SDL_InitSubsystem failed: {}", SDL_GetError()));	
		}

		m_windowHandle = SDL_CreateWindow("Vostum", m_width, m_height, SDL_WINDOW_VULKAN);
		if (!m_windowHandle)
		{
			throw std::runtime_error(std::string("SDL_CreateWindow failed: {}", SDL_GetError()));
		}

		SDL_Vulkan_LoadLibrary(nullptr);
	}

	RenderWindow::~RenderWindow()
	{
		SDL_DestroyWindow(m_windowHandle);
		SDL_QuitSubSystem(SDL_INIT_VIDEO);
	}

    void RenderWindow::PollEvents()
    {
		SDL_Event ev;
		while (SDL_PollEvent(&ev))
		{
			switch (ev.type)
			{
				case SDL_EVENT_QUIT:
				{
					auto event = std::make_shared<WindowCloseEvent>();
					EventDispatcher::Trigger(event);
				} break;

				case SDL_EVENT_WINDOW_MINIMIZED:
				{
					SDL_Log("Window minimized event\n");
					EventDispatcher::Trigger(std::make_shared<WindowMinimizeEvent>());
				} break;

				case SDL_EVENT_WINDOW_RESIZED:
				{
					SDL_Log("Window resized: %d, %d\n", ev.window.data1, ev.window.data2);
				} break;

				case SDL_EVENT_WINDOW_RESTORED:
				{
					SDL_Log("Window restored\n");
				} break;

				case SDL_EVENT_KEY_UP:
				case SDL_EVENT_KEY_DOWN:
				{
					auto event = std::make_shared<KeyEvent>(ev.key.scancode, ev.key.down);
					EventDispatcher::PushEvent(event);
				} break;

				case SDL_EVENT_MOUSE_BUTTON_DOWN:
				case SDL_EVENT_MOUSE_BUTTON_UP:
				{
					MouseButtonEvent mouse{ ev.button.down, ev.button.down};
					EventDispatcher::PushEvent(std::make_shared<MouseButtonEvent>(mouse));
				} break;

				case SDL_EVENT_MOUSE_MOTION:
				{ 
					MouseMoveEvent mouse{ ev.motion.x, ev.motion.y, ev.motion.xrel, ev.motion.yrel };
					EventDispatcher::PushEvent(std::make_shared<MouseMoveEvent>(mouse));
				} break;
				
				case SDL_EVENT_MOUSE_WHEEL:
				{
					MouseWheelEvent event{ ev.wheel.mouse_y };
					EventDispatcher::PushEvent(std::make_shared<MouseWheelEvent>(event));
				} break;
			}
		}
    }

	int RenderWindow::GetWidth() const
	{
		return m_width;
	}

	int RenderWindow::GetHeight() const
	{
		return m_height;
	}

	WindowHandle RenderWindow::Handle() const
	{
		return m_windowHandle;
	}
}
