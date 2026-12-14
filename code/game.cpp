#include "game.hpp"
#include "event_dispatcher.hpp"
#include "event_listener.hpp"
#include "render_service.hpp"
#include "window_service.hpp"
#include "input_service.hpp"

#include <print>
#include <glm/ext.hpp>
#include <thread>

namespace ve {
	Game::Game() :
		m_closeListener{ [this](const WindowCloseEvent&) { m_running = false; } },
		m_minimizeListener{ [this](const WindowMinimizeEvent&) { m_canDraw = false; } }
	{
	}

	Game::~Game() 
	{
	}

	int Game::Run() 
	{
		if (!InitSubsystems()) 
		{
			return 1;
		}

		EventDispatcher::RegisterListener(std::make_shared<EventListener<WindowCloseEvent>>(m_closeListener));
		EventDispatcher::RegisterListener(std::make_shared<EventListener<WindowMinimizeEvent>>(m_minimizeListener));

		while (m_running) 
		{
			Input::Update();
			m_window->PollEvents();
			EventDispatcher::Process();

			if (m_canDraw)
			{
				m_renderer->Render();
				std::this_thread::sleep_for(std::chrono::milliseconds(16));
			}
			else
			{
				std::this_thread::sleep_for(std::chrono::milliseconds(100));
			}
		}

		return 0;
	}

	bool Game::InitSubsystems() 
	{
		m_window = std::make_unique<RenderWindow>(1280, 720);
		if (!m_window)
		{
			return false;
		}

		m_renderer = std::make_unique<RenderService>();
		if (!m_renderer)
		{
			return false;
		}

		return true;
	}
}
