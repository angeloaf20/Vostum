#pragma once

#include <unordered_map>
#include <memory>
#include <vector>
#include <queue>
#include <typeindex>
#include <functional>
#include <stdexcept>
#include <bitset>
#include <format>
#include <numbers>
#include <cstdio>
#include <array>
#include <filesystem>
#include <print>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <windowsx.h>

#include <d3d11_4.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#include <DirectXMath.h>
#include <DirectXColors.h>

#include <wrl/client.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <stb/stb_image.h>

using namespace Microsoft::WRL;

#pragma comment(lib, "d3d11")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "d3dcompiler")
