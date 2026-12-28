#include "stdafx.h"
#include "Game.h"
#include "EventDispatcher.h"
#include "Input.h"
#include "Camera.h"
#include "Timer.h"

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
			m_timer->Tick();

			m_window->PollEvents();

			EventDispatcher::Process();

			// cleaner to move these somewhere else
			//	|
			//	v

			auto& keyboard = Input::GetState<KeyboardState>();
			auto& mouse = Input::GetState<MouseState>();
			if (keyboard.IsKeyPressed(Key::Escape))
			{
				Close();
			}

			if (keyboard.IsKeyPressed(Key::F11))
			{
				OutputDebugStringA("F11 pressed\n");
				m_window->ToggleFullscreen();
			}

			const auto delta = mouse.Delta();

			m_camera->Rotate(delta.first, -delta.second);

			if (keyboard.IsKeyDown(Key::W))
			{
				m_camera->MoveZ(0.5f);
			}
			if (keyboard.IsKeyDown(Key::S))
			{
				m_camera->MoveZ(-0.5f);
			}
			if (keyboard.IsKeyDown(Key::A))
			{
				m_camera->MoveX(-0.5f);
			}
			if (keyboard.IsKeyDown(Key::D))
			{
				m_camera->MoveX(0.5f);
			}

			//	^
			//	|

			DoFrame();

			Input::Update();			
		}

		return 0;
	}

	bool Game::Init()
	{
		m_timer = std::make_unique<Timer>();
		if (!m_timer)
		{
			return false;
		}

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

		m_window->DisableCursor();

		m_camera = std::make_unique<Camera>(DirectX::XMFLOAT3{ 0.0f, 0.0f, -5.0f });

		return true;
	}

	void Game::DoFrame()
	{
		if (m_canRender)
		{
			m_renderer->Render(*m_camera);
		}
	}

}
