#ifndef GAME_HPP
#define GAME_HPP

#include "event.hpp"
#include "event_listener.hpp"
#include "window_service.hpp"
#include "render_service.hpp"
#include <memory>

namespace ve {
	class Game{
	public:
		static Game& Get()
		{
			static Game instance;
			return instance;
		}

		RenderWindow& GetWindow() const { return *m_window; }
		RenderService& GetRenderer() const { return *m_renderer; }

		int Run();
		
	private:
		Game();
		~Game();

		bool InitSubsystems();

	private:
		std::unique_ptr<RenderWindow> m_window;
		std::unique_ptr<RenderService> m_renderer;
		
		EventListener<WindowCloseEvent> m_closeListener;
		EventListener<WindowMinimizeEvent> m_minimizeListener;
		bool m_running = true;
		bool m_canDraw = true;
	};

	
}



#endif
