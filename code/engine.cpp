#include "engine.hpp"
#include "render_service.hpp"
#include "window_service.hpp"

namespace ve {
	Engine::Engine() {}

	Engine::~Engine() {}

	int Engine::Run() {
		if (!InitSubsystems()) {
			return 1;
		}

		auto window = GetService<IWindowService>();
		while (m_running) {
			window->PollEvents();
		}

		return 0;
	}

	bool Engine::InitSubsystems() {
		auto window = std::make_shared<RenderWindow>();
		auto renderer = std::make_shared<RenderService>(window);

		if (!window) {
			return false;
		}

		if (!renderer) {
			return false;
		}

		RegisterService(window);
		RegisterService(renderer);

		return true;
	}
}
