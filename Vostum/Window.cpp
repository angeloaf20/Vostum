#include "stdafx.h"
#include "Window.h"
#include "Game.h"
#include "Input.h"
#include "EventDispatcher.h"


static ve::Key VirtualKeyToKey(const uint32_t vk)
{
	if (vk >= 'A' && vk <= 'Z') {
		return static_cast<ve::Key>(
			static_cast<uint32_t>(ve::Key::A) + (vk - 'A')
			);
	}

	if (vk >= '0' && vk <= '9') {
		return static_cast<ve::Key>(
			static_cast<uint32_t>(ve::Key::NR0) + (vk - '0')
			);
	}

	switch (vk) {
	case VK_ESCAPE:
		return ve::Key::Escape;

	case VK_TAB:
		return ve::Key::Tab;

	case VK_RETURN:
		return ve::Key::Enter;

	case VK_SPACE:
		return ve::Key::Space;

	default:
		return ve::Key::None;
	}
}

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

		SetProcessDPIAware();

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
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
	}

	LRESULT Window::WndProcInit(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		Window* pThis = nullptr;

		if (uMsg == WM_NCCREATE)
		{
			CREATESTRUCTW* pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
			pThis = reinterpret_cast<Window*>(pCreate->lpCreateParams);
			SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
			pThis->m_hWnd = hWnd;
		}
		else
		{
			pThis = reinterpret_cast<Window*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
		}

		if (pThis)
		{
			return pThis->WndProc(uMsg, wParam, lParam);
		}
		else
		{
			return DefWindowProcW(hWnd, uMsg, wParam, lParam);
		}
	}

	LRESULT Window::WndProc(UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		switch (uMsg)
		{
			case WM_CLOSE:
			{
				Game::Get().Close();
				PostQuitMessage(0);
			} break;

			case WM_KEYDOWN:
			case WM_KEYUP:
			{
				EventDispatcher::PushEvent(std::make_shared<KeyEvent>(VirtualKeyToKey(wParam), uMsg == WM_KEYDOWN));
			} break;

			case WM_INPUT:
			case WM_MOUSEMOVE:
			{
				auto x = GET_X_LPARAM(lParam);
				auto y = GET_Y_LPARAM(lParam);

				UINT dwSize = sizeof(RAWINPUT);
				static BYTE lpb[sizeof(RAWINPUT)];

				GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER));

				RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(lpb);

				auto dx = 0, dy = 0;
				if (raw->header.dwType == RIM_TYPEMOUSE)
				{
					dx = raw->data.mouse.lLastX;
					dy = raw->data.mouse.lLastY;
				}

				EventDispatcher::PushEvent(std::make_shared<MouseMoveEvent>(static_cast<float>(x), static_cast<float>(y), static_cast<float>(dx), static_cast<float>(dy)));
			} break;
		}

		return DefWindowProcW(m_hWnd, uMsg, wParam, lParam);
	}
}