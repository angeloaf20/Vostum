#include "window_service.hpp"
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
		SDL_Log("RenderWindow::RenderWindow");

		if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
			throw std::runtime_error(std::string("SDL_InitSubsystem failed: {}", SDL_GetError()));	
		}

		m_windowHandle = SDL_CreateWindow("Vostum", m_width, m_height, SDL_WINDOW_VULKAN);

		SDL_Vulkan_LoadLibrary(nullptr);
	}

	RenderWindow::~RenderWindow()
	{
		SDL_Log("RenderWindow::~RenderWindow");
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

				case SDL_EVENT_KEY_DOWN:
				{
					auto event = std::make_shared<KeyDownEvent>(ev.key.scancode);
					dispatcher->PushEvent(event);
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
