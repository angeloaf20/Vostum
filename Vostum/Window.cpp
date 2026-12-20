#include "stdafx.h"
#include "Window.h"

namespace ve {
	Window::Window(int width, int height) :
		m_width{ width },
		m_height{ height },
		m_hInstance{ GetModuleHandleW(nullptr) },
		m_hWnd{ nullptr }
	{
		const WNDCLASSEXW wc{
			.cbSize = sizeof(WNDCLASSEXW),
			.style = CS_VREDRAW | CS_HREDRAW,
			.lpfnWndProc = Window::WndProcInit,
			.cbClsExtra = 0,
			.cbWndExtra = 0,
			.hInstance = m_hInstance,
			.hIcon = LoadIconW(nullptr, IDI_APPLICATION),
			.hCursor = LoadCursorW(nullptr, IDC_ARROW),
			.lpszMenuName = nullptr,
			.lpszClassName = L"GameWC"
		};

		if (!::RegisterClassExW(&wc))
		{
			throw new std::runtime_error(std::string("RegisterClassExW failed: {}", GetLastError()));
		}

		m_hWnd = CreateWindowExW(
			0,
			wc.lpszClassName,
			L"Vostum",
			WS_OVERLAPPEDWINDOW | WS_VISIBLE,
			100, 100, m_width, m_height,
			nullptr, nullptr, m_hInstance, this
		);

		if (!m_hWnd)
		{
			auto err = GetLastError();
			throw new std::runtime_error(std::string("CreateWindowExW failed: {}", err));
		}
	}

	Window::~Window()
	{
		::DestroyWindow(m_hWnd);
	}
	
	void Window::PollEvents()
	{
		MSG msg;
		while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
		{

		}
	}

	LRESULT Window::WndProcInit(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		return LRESULT();
	}

	LRESULT Window::WndProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		return LRESULT();
	}
}