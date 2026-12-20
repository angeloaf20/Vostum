#pragma once

namespace ve {
	class Window
	{
	public:
		Window(int width, int height);
		~Window();

		void PollEvents();

	private:
		static LRESULT CALLBACK WndProcInit(HWND, UINT, WPARAM, LPARAM);
		LRESULT CALLBACK WndProc(UINT uMsg, WPARAM wParam, LPARAM lParam);

	private:
		HWND m_hWnd;
		HINSTANCE m_hInstance;
		int m_width, m_height;
	};
}

