#ifndef INPUT_SERVICE_HPP
#define INPUT_SERVICE_HPP

#include "event_listener.hpp"
#include <bitset>
#include <unordered_map>
#include <memory>
#include <glm/glm.hpp>

namespace ve {
	class KeyboardState
	{
		friend class Input;
	public:
		KeyboardState();

		bool IsKeyDown(int key) const;
		bool IsKeyPressed(int key) const;
		bool IsKeyUp(int key) const;
		bool IsKeyReleased(int key) const;

	private:		
		void Update();

		EventListener<KeyEvent> m_keyListener;
		std::bitset<512> m_currentKeys;
		std::bitset<512> m_previousKeys;
	};

	class MouseState
	{
		friend class Input;

	public:
		MouseState();

		glm::vec2 Position() const;
		glm::vec2 Delta() const;	

		bool IsButtonDown(int button) const;
		bool IsButtonPressed(int button) const;
		bool IsButtonUp(int button) const;
		bool IsButtonReleased(int button) const;

	private:		
		void Update();

		EventListener<MouseButtonEvent> m_mouseButtonListener;
		EventListener<MouseMoveEvent> m_mouseMoveListener;
		std::bitset<5> m_currentButtons;
		std::bitset<5> m_previousButtons;
		glm::vec2 m_position;
		glm::vec2 m_deltaPosition;
	};

	class Input
	{
	public:
		static void AddBinding();
		static void RemoveBinding();
		static void Update();

		template<typename T>
		static T& GetState();

	private:
		Input() = default;

		static std::unordered_map<std::string, int> s_bindings;
		static KeyboardState s_keyboardState;
		static MouseState s_mouseState;
	};
	
	template<>
	inline KeyboardState& Input::GetState()
	{
		return s_keyboardState;
	}

	template<>
	inline MouseState& Input::GetState()
	{
		return s_mouseState;
	}
}

#endif
