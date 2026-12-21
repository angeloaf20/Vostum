#include "stdafx.h"
#include "Input.h"
#include "EventDispatcher.h"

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

	bool KeyboardState::IsKeyDown(Key key) const
	{
		return m_currentKeys.test(static_cast<size_t>(key)) || m_previousKeys.test(static_cast<size_t>(key));
	}

	bool KeyboardState::IsKeyPressed(Key key) const
	{
		return m_currentKeys.test(static_cast<size_t>(key)) && !m_previousKeys.test(static_cast<size_t>(key));
	}

	bool KeyboardState::IsKeyUp(Key key) const
	{
		return !m_currentKeys.test(static_cast<size_t>(key)) && !m_previousKeys.test(static_cast<size_t>(key));
	}

	bool KeyboardState::IsKeyReleased(Key key) const
	{
		return !m_currentKeys.test(static_cast<size_t>(key)) && m_previousKeys.test(static_cast<size_t>(key));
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
			m_position = { event.x, event.y };
			m_deltaPosition = { event.relX, event.relY };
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

	std::pair<float, float> MouseState::Position() const
	{
		return m_position;
	}

	std::pair<float, float> MouseState::Delta() const
	{
		return m_deltaPosition;
	}

	bool MouseState::IsButtonDown(MouseButton button) const
	{
		return m_currentButtons.test(static_cast<size_t>(button)) || m_previousButtons.test(static_cast<size_t>(button));
	}

	bool MouseState::IsButtonPressed(MouseButton button) const
	{
		return m_currentButtons.test(static_cast<size_t>(button)) || m_previousButtons.test(static_cast<size_t>(button));
	}

	bool MouseState::IsButtonUp(MouseButton button) const
	{
		return m_currentButtons.test(static_cast<size_t>(button)) || m_previousButtons.test(static_cast<size_t>(button));
	}

	bool MouseState::IsButtonReleased(MouseButton button) const
	{
		return m_currentButtons.test(static_cast<size_t>(button)) || m_previousButtons.test(static_cast<size_t>(button));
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