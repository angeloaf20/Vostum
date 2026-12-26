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
			Input::Update();

			m_window->PollEvents();

			EventDispatcher::Process();

			// cleaner to move these somewhere else
			//	|
			//	v
			auto& keyboard = Input::GetState<KeyboardState>();
			if (keyboard.IsKeyPressed(Key::Escape))
			{
				Close();
			}

			if (keyboard.IsKeyPressed(Key::F11))
			{
				OutputDebugStringA("F11 pressed\n");
				m_window->ToggleFullscreen();
			}
			//	^
			//	|

			DoFrame();

			Sleep(16);
			
		}

		return 0;
	}

	bool Game::Init()
	{
		m_window = std::make_unique<Window>(1280, 720, false);
		if (!m_window)
		{
			return false;
		}

		m_renderer = std::make_unique<Renderer>();
		if (!m_renderer)
		{
			return false;
		}

		m_renderer->Init();

		//m_window->DisableCursor();

		return true;
	}

	void Game::DoFrame()
	{
		if (m_canRender)
		{
			m_renderer->Render();
		}
	}

}
