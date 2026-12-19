#pragma once

#include "Window.h"

namespace ve {
	class Game
	{
		Game();
		~Game();

		

		Window& GetWindow() const { return *m_window; }

	private:
		std::unique_ptr<Window> m_window;
	};
}
