#include "window_service.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <stdexcept>
#include <string>

namespace ve {
	RenderWindow::RenderWindow(int width, int height) :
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
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
				case SDL_EVENT_QUIT:
				case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
				{
					// TODO: Push event here
					exit(0);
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
