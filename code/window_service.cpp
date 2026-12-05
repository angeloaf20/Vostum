#include "window_service.hpp"
#include "SDL3/SDL_events.h"
#include "event_dispatcher.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <stdexcept>
#include <string>

namespace ve {
	RenderWindow::RenderWindow(ServiceLocator* serviceLocator, int width, int height) :
		m_serviceLocator{ serviceLocator },
		m_width{ width },
		m_height{ height }
	{
		if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
			throw std::runtime_error(std::string("SDL_InitSubsystem failed: {}", SDL_GetError()));	
		}

		m_windowHandle = SDL_CreateWindow("Vostum", m_width, m_height, SDL_WINDOW_VULKAN);

		SDL_Vulkan_LoadLibrary(nullptr);
	}

	RenderWindow::~RenderWindow()
	{
		SDL_DestroyWindow(m_windowHandle);
		SDL_QuitSubSystem(SDL_INIT_VIDEO);
	}

    void RenderWindow::PollEvents()
    {
		auto dispatcher = std::static_pointer_cast<EventDispatcherService>(m_serviceLocator->GetService<IEventDispatcherService>());

		SDL_Event ev;
		while (SDL_PollEvent(&ev))
		{
			switch (ev.type)
			{
				case SDL_EVENT_QUIT:
				{
					auto event = std::make_shared<WindowCloseEvent>();
					dispatcher->Trigger(event);
				} break;

				case SDL_EVENT_KEY_UP:
				case SDL_EVENT_KEY_DOWN:
				{
					auto event = std::make_shared<KeyEvent>(ev.key.scancode, ev.key.down);
					dispatcher->PushEvent(event);
				} break;

				case SDL_EVENT_MOUSE_BUTTON_DOWN:
				case SDL_EVENT_MOUSE_BUTTON_UP:
				{
					MouseButtonEvent mouse{ ev.button.down, ev.button.down};
					dispatcher->PushEvent(std::make_shared<MouseButtonEvent>(mouse));
				} break;

				case SDL_EVENT_MOUSE_MOTION:
				{ 
					MouseMoveEvent mouse{ ev.motion.x, ev.motion.y, ev.motion.xrel, ev.motion.yrel };
					dispatcher->PushEvent(std::make_shared<MouseMoveEvent>(mouse));
				} break;
				
				case SDL_EVENT_MOUSE_WHEEL:
				{
					MouseWheelEvent event{ ev.wheel.mouse_y };
					dispatcher->PushEvent(std::make_shared<MouseWheelEvent>(event));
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
}
