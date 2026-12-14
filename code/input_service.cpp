#include "input_service.hpp"
#include "event_dispatcher.hpp"

namespace ve {
	std::unordered_map<std::string, int> Input::s_bindings = {};
	KeyboardState Input::s_keyboardState;
	MouseState Input::s_mouseState;

	KeyboardState::KeyboardState() :
		m_currentKeys{},
		m_previousKeys{},
		m_keyListener{ [this](const KeyEvent& event) {
			m_currentKeys.set(event.key, event.down);
		} }
	{
		EventDispatcher::RegisterListener(std::make_shared<EventListener<KeyEvent>>(m_keyListener));
	}

	bool KeyboardState::IsKeyDown(int key) const
	{
		return m_currentKeys.test(key) || m_previousKeys.test(key);
	}

	bool KeyboardState::IsKeyPressed(int key) const
	{
		return m_currentKeys.test(key) && !m_previousKeys.test(key);
	}

	bool KeyboardState::IsKeyUp(int key) const
	{
		return !m_currentKeys.test(key) && !m_previousKeys.test(key);
	}

	bool KeyboardState::IsKeyReleased(int key) const
	{
		return !m_currentKeys.test(key) && m_previousKeys.test(key);
	}

	void KeyboardState::Update()
	{
		m_previousKeys = m_currentKeys;
	}

	MouseState::MouseState() :
		m_mouseButtonListener{ [this](const MouseButtonEvent& event) {
			m_currentButtons.set(event.button, event.down);			
		} },
		m_mouseMoveListener{ [this](const MouseMoveEvent& event) { 
			m_position = glm::vec2{ event.x, event.y };
			m_deltaPosition = glm::vec2{ event.relX, event.relY };
		} },
		m_position{},
		m_deltaPosition{}
	{
		EventDispatcher::RegisterListener(std::make_shared<EventListener<MouseButtonEvent>>(m_mouseButtonListener));
		EventDispatcher::RegisterListener(std::make_shared<EventListener<MouseMoveEvent>>(m_mouseMoveListener));
	}

	void MouseState::Update()
	{
		m_previousButtons = m_currentButtons;

		m_deltaPosition = {};
	}

	glm::vec2 MouseState::Position() const
	{
		return m_position;
	}

	glm::vec2 MouseState::Delta() const
	{
		return m_deltaPosition;
	}

	bool MouseState::IsButtonDown(int button) const
	{
		return m_currentButtons.test(button) || m_previousButtons.test(button);
	}

	bool MouseState::IsButtonPressed(int button) const
	{
		return m_currentButtons.test(button) || m_previousButtons.test(button);
	}

	bool MouseState::IsButtonUp(int button) const
	{
		return m_currentButtons.test(button) || m_previousButtons.test(button);
	}

	bool MouseState::IsButtonReleased(int button) const
	{
		return m_currentButtons.test(button) || m_previousButtons.test(button);
	}

	void Input::AddBinding()
	{
	}

	void Input::RemoveBinding()
	{
	}

	void Input::Update()
	{
		s_keyboardState.Update();
		s_mouseState.Update();
	}

}
