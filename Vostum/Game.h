#pragma once

#include "Timer.h"
#include "Window.h"
#include "Renderer.h"

namespace ve {
	class Game
	{
	public:
		Game();
		~Game();

		static Game& Get() 
		{
			static Game game;
			return game;
		}

		int Run();

		Window& GetWindow() const { return *m_window; }
		Renderer& GetRenderer() const { return *m_renderer; }
		Timer& GetTimer() const { return *m_timer; }

		void Close() { m_running = false; }
		void SetCanRender(bool value) { m_canRender = value; }

	private:
		bool Init();
		void DoFrame();

	private:
		std::unique_ptr<Window> m_window;
		std::unique_ptr<Renderer> m_renderer;
		std::unique_ptr<Timer> m_timer;
		std::unique_ptr<Camera> m_camera{};
		bool m_running = true;
		bool m_canRender = true;
	};
}
