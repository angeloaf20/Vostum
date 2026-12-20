#include "stdafx.h"
#include "Game.h"

namespace ve {
	Game::Game() :
		m_window{ nullptr }
	{
		try
		{
			m_window = std::make_unique<Window>(1280, 720);
		}
		catch (const std::runtime_error& e)
		{
			MessageBoxA(nullptr, e.what(), "Error", MB_OK | MB_ICONERROR);
		}
	}

	Game::~Game()
	{
	}

	int Game::Run()
	{
		if (!Init())
		{
			return 1;
		}

		while (true)
		{
			m_window->PollEvents();
		}

		return 0;
	}

	bool Game::Init()
	{
		return true;
	}

}
