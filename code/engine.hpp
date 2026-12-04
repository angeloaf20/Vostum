#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "service_locator.hpp"
#include "event.hpp"
#include "event_listener.hpp"

namespace ve {
	class Engine{
	public:
		Engine();
		~Engine();

		int Run();
		
	private:
		bool InitSubsystems();

		std::unique_ptr<ServiceLocator> m_serviceLocator;
		EventListener<WindowCloseEvent> m_closeListener;
		bool m_running = true;
	};

	
}



#endif
