#pragma once

#include "Window.h"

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

	private:
		bool InitSubsystems();
		bool Init();

	private:
		std::unique_ptr<Window> m_window;
	};
}
