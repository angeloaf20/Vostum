#include "stdafx.h"
#include "Game.h"
#include "EventDispatcher.h"
#include "Input.h"

namespace ve {
	Game::Game() :
		m_window{ nullptr },
		m_renderer{ nullptr }
	{
	}

	Game::~Game()
	{
	}

	int Game::Run()
	{
		if (!Init())
		{
			return 1;
		}

		while (m_running)
		{
			m_window->PollEvents();

			EventDispatcher::Process();

			auto& keyboard = Input::GetState<KeyboardState>();
			if (keyboard.IsKeyPressed(ve::Key::Escape))
			{
				Close();
			}

			Sleep(16);
		}

		return 0;
	}

	bool Game::Init()
	{
		m_window = std::make_unique<Window>(1280, 720);
		if (!m_window)
		{
			return false;
		}

		m_renderer = std::make_unique<Renderer>();
		if (!m_renderer)
		{
			return false;
		}

		return true;
	}

}
