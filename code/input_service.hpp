#ifndef INPUT_SERVICE_HPP
#define INPUT_SERVICE_HPP

#include "service.hpp"
#include "event_listener.hpp"
#include <bitset>
#include <unordered_map>
#include <glm/glm.hpp>

namespace ve {
	class IKeyboardService : public IService
	{
	};

	class KeyboardService : public BaseService<IKeyboardService>
	{
	public:
		KeyboardService();

	private:
		std::bitset<512> m_currentKeys;
		std::bitset<512> m_previousKeys;
		EventListener<KeyEvent> m_keyListener;
	};

	class IMouseService : public IService
	{
	};

	class MouseService : public BaseService<IMouseService>
	{
	public:
		MouseService();

		glm::vec2 Position() const;
		glm::vec2 Delta() const;

	private:
		EventListener<MouseButtonEvent> m_mouseButtonListener;
		EventListener<MouseMoveEvent> m_mouseMoveListener;
		std::bitset<5> m_currentButtons;
		std::bitset<5> m_previousButtons;
		glm::vec2 m_position;
		glm::vec2 m_lastPosition;
		glm::vec2 m_deltaPosition;
	};

	class IInputService : public IService
	{	
	};

	class InputService : BaseService<IInputService>
	{
	public:
		InputService();

		void AddBinding();
		void RemoveBinding();

	private:
		std::unordered_map<std::string, int> m_bindings;
	};
}

#endif
