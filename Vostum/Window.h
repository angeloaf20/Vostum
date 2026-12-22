#pragma once

namespace ve {
	class Window
	{
	public:
		Window(int width, int height);
		~Window();

		void PollEvents();

		int GetWidth() const { return m_width; }
		int GetHeight() const { return m_height; }
		HWND GetHWND() const { return m_hWnd; }

		void DisableCursor();
		void EnableCursor();
		bool IsCursorEnabled() const { return m_cursorEnabled; }

	private:
		static LRESULT CALLBACK WndProcInit(HWND, UINT, WPARAM, LPARAM);
		LRESULT CALLBACK WndProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

	private:
		HWND m_hWnd;
		HINSTANCE m_hInstance;
		int m_width, m_height;
		bool m_cursorEnabled = true;
	};
}

