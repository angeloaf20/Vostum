#pragma once

#include "EventListener.h"

namespace ve {
	enum class Key {
		None = 0,
		Escape, Tab, LeftShift, LeftControl, LeftAlt, Space,
		RightAlt, RightControl, RightShift, Enter,
		F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, 
		NR0, NR1, NR2, NR3, NR4, NR5, NR6, NR7, NR8, NR9,
		A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
		Left, Right, Up, Down,
	};

	enum class MouseButton {
		None = 0,
		Left,
		Middle,
		Right,
		Extra1,
		Extra2
	};

	class KeyboardState
	{
		friend class Input;
	public:
		KeyboardState();

		bool IsKeyDown(Key key) const;
		bool IsKeyPressed(Key key) const;
		bool IsKeyUp(Key key) const;
		bool IsKeyReleased(Key key) const;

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

		std::pair<float, float> Position() const;
		std::pair<float, float> Delta() const;

		bool IsButtonDown(MouseButton button) const;
		bool IsButtonPressed(MouseButton button) const;
		bool IsButtonUp(MouseButton button) const;
		bool IsButtonReleased(MouseButton button) const;

		bool IsCursorEnabled() const { return m_isEnabled; }

	private:
		void Update();

		EventListener<MouseButtonEvent> m_mouseButtonListener;
		EventListener<MouseMoveEvent> m_mouseMoveListener;
		std::bitset<5> m_currentButtons;
		std::bitset<5> m_previousButtons;
		std::pair<float, float> m_position;
		std::pair<float, float> m_deltaPosition;

		bool m_isEnabled;
	};

	class Input
	{
		friend class Window;

	public:
		static void AddBinding();
		static void RemoveBinding();
		static void Update();

		template<typename T>
		static T& GetState();

	private:
		Input() = default;

		static void SetKey(Key key, bool value);
		static void SetMouseButton(MouseButton button, bool value);
		static void SetMousePosition(const std::pair<float, float>& position);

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

