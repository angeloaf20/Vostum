#include "engine.hpp"
#include "event_dispatcher.hpp"
#include "event_listener.hpp"
#include "render_service.hpp"
#include "window_service.hpp"

namespace ve {
	Engine::Engine() :
		m_serviceLocator(std::make_unique<ServiceLocator>()),
		m_closeListener{ [this](const WindowCloseEvent&) { m_running = false; printf("CloseListener\n"); } }
	{
	}

	Engine::~Engine() {
	}

	int Engine::Run() {
		if (!InitSubsystems()) {
			return 1;
		}

		auto window = m_serviceLocator->GetService<IWindowService>();
		auto dispatcher = std::static_pointer_cast<EventDispatcherService>(m_serviceLocator->GetService<IEventDispatcherService>());

		dispatcher->RegisterListener(std::make_shared<EventListener<WindowCloseEvent>>(m_closeListener));

		{
			auto listener = EventListener<KeyDownEvent>{ [](const KeyDownEvent& event) { printf("Key: %u\n", event.key); } };
			dispatcher->RegisterListener(std::make_shared<EventListener<KeyDownEvent>>(listener));
		}

		while (m_running) {
			window->PollEvents();
			dispatcher->Process();
		}

		return 0;
	}

	bool Engine::InitSubsystems() {
		auto dispatcher = std::make_shared<EventDispatcherService>();
		auto window = std::make_shared<RenderWindow>(m_serviceLocator.get(), 1280, 720);
		auto renderer = std::make_shared<RenderService>(window);

		if(!dispatcher) {
			return false;
		}

		if (!window) {
			return false;
		}

		if (!renderer) {
			return false;
		}

		m_serviceLocator->RegisterService(dispatcher);
		m_serviceLocator->RegisterService(window);
		m_serviceLocator->RegisterService(renderer);

		return true;
	}
}
