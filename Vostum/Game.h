#pragma once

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

		void Close() { m_running = false; }

	private:
		bool InitSubsystems();
		bool Init();
		void DoFrame();
		void DoRender();

	private:
		std::unique_ptr<Window> m_window;
		std::unique_ptr<Renderer> m_renderer;

		bool m_running = true;
	};
}
