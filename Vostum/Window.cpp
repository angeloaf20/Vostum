#include "stdafx.h"
#include "Window.h"
#include "Game.h"
#include "Input.h"
#include "EventDispatcher.h"

static ve::Key VirtualKeyToKey(const uint32_t vk)
{
	if (vk >= VK_F1 && vk <= VK_F12)
	{
		return static_cast<ve::Key>(
			static_cast<uint32_t>(ve::Key::F1) + (vk - VK_F1)
			);
	}

	if (vk >= '0' && vk <= '9')
	{
		return static_cast<ve::Key>(
			static_cast<uint32_t>(ve::Key::NR0) + (vk - '0')
			);
	}


	if (vk >= 'A' && vk <= 'Z') 
	{
		return static_cast<ve::Key>(
			static_cast<uint32_t>(ve::Key::A) + (vk - 'A')
		);
	}

	switch (vk) 
	{
		case VK_ESCAPE:
			return ve::Key::Escape;

		case VK_TAB:
			return ve::Key::Tab;

		case VK_RETURN:
			return ve::Key::Enter;

		case VK_SPACE:
			return ve::Key::Space;

		case VK_LCONTROL:
			return ve::Key::LeftControl;

		case VK_RCONTROL:
			return ve::Key::RightControl;

		case VK_LEFT:
			return ve::Key::Left;

		case VK_RIGHT:
			return ve::Key::Right;

		case VK_UP:
			return ve::Key::Up;

		case VK_DOWN:
			return ve::Key::Down;

		default:
			break;
	}

	return ve::Key::None;
}

namespace ve {
	Window::Window(int width, int height, bool fullscreen) :
		m_width{ width },
		m_height{ height },
		m_fullscreen{ fullscreen },
		m_hInstance{ ::GetModuleHandleW(nullptr) },
		m_hWnd{ nullptr }
	{
		const WNDCLASSEXW wc{
			.cbSize = sizeof(WNDCLASSEXW),
			.style = CS_VREDRAW | CS_HREDRAW | CS_OWNDC,
			.lpfnWndProc = Window::WndProcInit,
			.cbClsExtra = 0,
			.cbWndExtra = 0,
			.hInstance = m_hInstance,
			.hIcon = ::LoadIconW(nullptr, IDI_APPLICATION),
			.hCursor = ::LoadCursorW(nullptr, IDC_ARROW),
			.lpszMenuName = nullptr,
			.lpszClassName = L"GameWC"
		};

		if (!::RegisterClassExW(&wc))
		{
			throw new std::runtime_error(std::format("RegisterClassExW failed: {}", ::GetLastError()));
		}

		::SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
		::SetProcessDPIAware();

		m_hWnd = ::CreateWindowExW(
			0,
			wc.lpszClassName,
			L"Vostum",
			WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU  | WS_MINIMIZEBOX,
			100, 100, m_width, m_height,
			nullptr, nullptr, m_hInstance, this
		);

		ShowWindow(m_hWnd, SW_NORMAL);

		if (!m_hWnd)
		{
			auto err = ::GetLastError();
			throw new std::runtime_error(std::format("CreateWindowExW failed: {}", err));
		}

	}

	Window::~Window()
	{
		::DestroyWindow(m_hWnd);
	}
	
	void Window::PollEvents()
	{
		MSG msg;
		while (::PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			::TranslateMessage(&msg);
			::DispatchMessageW(&msg);
		}
	}

	void Window::DisableCursor()
	{
		if (m_cursorEnabled)
		{
			RAWINPUTDEVICE rid{
				.usUsagePage = 0x01,
				.usUsage = 0x02,
				.dwFlags = RIDEV_INPUTSINK,
				.hwndTarget = m_hWnd
			};

			if (!::RegisterRawInputDevices(&rid, 1, sizeof(rid)))
			{
				std::string msg = std::format("RegisterRawInputDevices failed: {}", ::GetLastError());
				::MessageBoxA(nullptr, msg.c_str(), "", MB_OK | MB_ICONWARNING);
			}

			RECT clientRect{};
			::GetClientRect(m_hWnd, &clientRect);

			POINT topLeft = { clientRect.left, clientRect.top };
			::ClientToScreen(m_hWnd, &topLeft);

			LONG width = clientRect.right - clientRect.left;
			LONG height = clientRect.bottom - clientRect.top;

			LONG centerX = topLeft.x + width / 2;
			LONG centerY = topLeft.y + height / 2;
			RECT clipRect = { centerX, centerY, centerX + 1, centerY + 1 };
			::ClipCursor(&clipRect);

			::SetCursor(nullptr);
			m_cursorEnabled = false;
		}
	}

	void Window::EnableCursor()
	{
		if (!m_cursorEnabled)
		{
			RAWINPUTDEVICE rid{
				.usUsagePage = 0x01,
				.usUsage = 0x02,
				.dwFlags = RIDEV_REMOVE,
				.hwndTarget = nullptr
			};

			if (!::RegisterRawInputDevices(&rid, 1, sizeof(rid)))
			{
				std::string msg = std::format("RegisterRawInputDevices failed: {}", ::GetLastError());
				::MessageBoxA(nullptr, msg.c_str(), "", MB_OK | MB_ICONWARNING);
			}

			::SetCursor(LoadCursorW(nullptr, IDC_ARROW));
			m_cursorEnabled = true;
		}
	}

	void Window::ResizeWindow(int width, int height, bool fullscreen)
	{
		if (m_fullscreen)
		{
			UINT windowStyles = WS_POPUP | WS_VISIBLE;

			int monitorWidth = GetSystemMetrics(SM_CXSCREEN);
			int monitorHeight = GetSystemMetrics(SM_CYSCREEN);

			RECT winRect = { 0, 0, monitorWidth, monitorHeight };
			AdjustWindowRect(&winRect, windowStyles, false);
			int x = (monitorWidth - (winRect.right - winRect.left)) / 2;
			int y = (monitorHeight - (winRect.bottom - winRect.top)) / 2;

			SetWindowLongPtrW(m_hWnd, GWL_STYLE, windowStyles);
			MoveWindow(m_hWnd, x, y, monitorWidth, monitorHeight, TRUE);
		}
		else
		{
			m_width = width; m_height = height;

			UINT windowStyles = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
			RECT winRect = { 0, 0, m_width, m_height };
			AdjustWindowRect(&winRect, windowStyles, false);
			int x = (m_width - (winRect.right - winRect.left)) / 2;
			int y = (m_height - (winRect.bottom - winRect.top)) / 2;

			SetWindowLongPtrW(m_hWnd, GWL_STYLE, windowStyles);
			MoveWindow(m_hWnd, x + 100, y + 100, m_width, m_height, TRUE);

			ShowWindow(m_hWnd, SW_NORMAL);
		}

		EventDispatcher::PushEvent(std::make_shared<WindowResizeEvent>(width, height, fullscreen));
	}

	void Window::ToggleFullscreen()
	{
		m_fullscreen = !m_fullscreen;

		static int lastWidth = 0, lastHeight = 0;
		if (m_fullscreen)
		{
			lastWidth = m_width; lastHeight = m_height;

			int width = GetSystemMetrics(SM_CXSCREEN);
			int height = GetSystemMetrics(SM_CYSCREEN);

			ResizeWindow(width, height, true);
		}
		else
		{
			ResizeWindow(lastWidth, lastHeight, false);
		}
	}

	LRESULT Window::WndProcInit(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		Window* pThis = nullptr;

		if (uMsg == WM_NCCREATE)
		{
			CREATESTRUCTW* pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
			pThis = reinterpret_cast<Window*>(pCreate->lpCreateParams);
			::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
			pThis->m_hWnd = hWnd;
		}
		else
		{
			pThis = reinterpret_cast<Window*>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
		}

		if (pThis)
		{
			return pThis->WndProc(uMsg, wParam, lParam);
		}
		else
		{
			return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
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

			case WM_SIZE:
			{
				EventDispatcher::PushEvent(std::make_shared<WindowResizeEvent>(LOWORD(lParam), HIWORD(lParam), false));
			} break;

			case WM_KEYDOWN:
			case WM_KEYUP:
			{
				EventDispatcher::PushEvent(std::make_shared<KeyEvent>(VirtualKeyToKey(static_cast<uint32_t>(wParam)), uMsg == WM_KEYDOWN));

				Input::SetKey(VirtualKeyToKey(static_cast<uint32_t>(wParam)), uMsg == WM_KEYDOWN);
			} break;

			case WM_INPUT:
			{
				UINT dwSize = sizeof(RAWINPUT);
				static BYTE lpb[sizeof(RAWINPUT)];

				::GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER));

				RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(lpb);

				if (raw->header.dwType == RIM_TYPEMOUSE)
				{
					auto dx = raw->data.mouse.lLastX;
					auto dy = raw->data.mouse.lLastY;
					EventDispatcher::PushEvent(std::make_shared<MouseMoveEvent>(0.0f, 0.0f, static_cast<float>(dx), static_cast<float>(dy)));
				}


			} break;

			case WM_LBUTTONDOWN:
			case WM_LBUTTONUP:
			{
				Input::SetMouseButton(ve::MouseButton::Left, uMsg == WM_LBUTTONDOWN);
			} break;

			case WM_MBUTTONDOWN:
			case WM_MBUTTONUP:
			{
				Input::SetMouseButton(ve::MouseButton::Middle, uMsg == WM_LBUTTONDOWN);
			} break;

			case WM_RBUTTONDOWN:
			case WM_RBUTTONUP:
			{
				Input::SetMouseButton(ve::MouseButton::Right, uMsg == WM_LBUTTONDOWN);
			} break;

			case WM_MOUSEMOVE:
			{
				auto x = GET_X_LPARAM(lParam);
				auto y = GET_Y_LPARAM(lParam);

				UINT dwSize = sizeof(RAWINPUT);
				static BYTE lpb[sizeof(RAWINPUT)];

				::GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER));

				RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(lpb);

				auto dx = 0.0f, dy = 0.0f;
				if (raw->header.dwType == RIM_TYPEMOUSE)
				{
					dx = static_cast<float>(raw->data.mouse.lLastX);
					dy = static_cast<float>(raw->data.mouse.lLastY);
				}

				EventDispatcher::PushEvent(std::make_shared<MouseMoveEvent>(static_cast<float>(x), static_cast<float>(y), dx, dy));
			} break;

			case WM_SYSCOMMAND:
			{
				if (wParam == SC_KEYMENU)
				{
					return 0; // maybe change?
				}
			} break;

			case WM_ACTIVATE:
			{
				static bool wasDisabled = false;

				if (wParam == WA_INACTIVE)
				{
					if (!m_cursorEnabled)
					{
						wasDisabled = true;
					}
					else
					{
						wasDisabled = false;
					}
				}

				if (wasDisabled)
				{
					if (wParam == WA_INACTIVE)
					{
						EnableCursor();
					}
					else
					{
 						DisableCursor();
					}
				}
			} break;
		}

		return ::DefWindowProcW(m_hWnd, uMsg, wParam, lParam);
	}
}