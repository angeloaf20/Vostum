#include "stdafx.h"
#include "Game.h"

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{
#ifdef _DEBUG
	assert(AllocConsole());
	SetConsoleTitleW(L"Vostum debug");
	auto fp = freopen("CONOUT$", "w", stdout);
#endif

	return ve::Game::Get().Run();
}
