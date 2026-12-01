#include "render.h"
#include "system.h"

#include <SDL3/SDL_vulkan.h>
#include <d3d11_4.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#include <glm/glm.hpp>

#include <tiny_obj_loader.h>

#include <stdio.h>
#include <vector>
#include <array>
#include "config.h"

struct Vertex 
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};


static SDL_Window *window;

static void SetupWindow()
{
    window = SDL_CreateWindow("Vostum", GlobalConfig.width, GlobalConfig.height, SDL_WINDOW_VULKAN);
    char msg[256];
    snprintf(msg, 256, "SDL_CreateWindow Failed: %s", SDL_GetError());
    Sys_Check(window != nullptr, msg);
}


static void LoadMesh(const char *path)
{
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    {
        std::string warn, err;

        bool res = (tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path));

        char msg[256];
        snprintf(msg, 256, "tinyobj::LoadObj Failed: %s, %s", warn.c_str(), err.c_str());
        Sys_Check(res, msg);
    }

}

static void DX_InitD3D11()
{
    HRESULT hr;
    char msg[256];

    // Init factory
    {
        IDXGIFactory1 *factory = nullptr;
        hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));

        char msg[256];
        snprintf(msg, 256, "CreateDXGIFactory Failed: 0x%x", hr);
        Sys_Check(S_OK == hr, msg);

        hr = factory->QueryInterface(&RenderGlobals.factory);
        snprintf(msg, 256, "IDXGIFactory::QueryInterface Failed: 0x%x", hr);
        Sys_Check(S_OK == hr, msg);

        factory->Release();
        factory = 0;
    }

    // Init device & device context
    {
        ID3D11Device *device = nullptr;
        ID3D11DeviceContext *deviceContext = nullptr;
        const D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };

        hr = D3D11CreateDevice(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            D3D11_CREATE_DEVICE_DEBUG,
            featureLevels,
            ARRAYSIZE(featureLevels),
            D3D11_SDK_VERSION,
            &device,
            nullptr,
            &deviceContext
        );

        snprintf(msg, 256, "D3D11CreateDevice failed: 0x%x", hr);
        Sys_Check(S_OK == hr, msg);

        hr = device->QueryInterface(IID_PPV_ARGS(&RenderGlobals.device));
        snprintf(msg, 256, "ID3D11Device::QueryInterface failed: 0x%x", hr);
        Sys_Check(S_OK == hr, msg);

        hr = deviceContext->QueryInterface(IID_PPV_ARGS(&RenderGlobals.deviceContext));
        snprintf(msg, 256, "ID3D11DeviceContext::QueryInterface failed: 0x%x", hr);
        Sys_Check(S_OK == hr, msg);

        deviceContext->Release();
        deviceContext = 0;

        device->Release();
        device = 0;
    }
}

static void DX_Shutdown()
{
    RenderGlobals.swapchain->Release();
    RenderGlobals.swapchain = 0;

    RenderGlobals.deviceContext->Release();
    RenderGlobals.deviceContext = 0;

    RenderGlobals.device->Release();
    RenderGlobals.device = 0;

    RenderGlobals.factory->Release();
    RenderGlobals.factory = 0;
}

static void DX_InitSwapchain()
{
    HRESULT hr;
    IDXGISwapChain1 *swapchain = nullptr;
    HWND hwnd = nullptr;
    char msg[256];
    {
        SDL_PropertiesID props = SDL_GetWindowProperties(window);
        hwnd = (HWND)SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
        snprintf(msg, 256, "SDL_GetPointerProperty failed: %s", SDL_GetError());
        Sys_Check(hwnd != nullptr, msg); 
    }

    DXGI_SWAP_CHAIN_DESC1 desc{
        .Width = static_cast<UINT>(GlobalConfig.width),
        .Height = static_cast<UINT>(GlobalConfig.height),
        .Format = DXGI_FORMAT_B8G8R8A8_UNORM,
        .SampleDesc = {
            .Count = 1,
            .Quality = 0,
        },
        .BufferUsage = DXGI_USAGE_BACK_BUFFER,
        .BufferCount = 2,
        .Scaling = DXGI_SCALING_NONE,
        .SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD,
        .Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING 
    };

    DXGI_SWAP_CHAIN_FULLSCREEN_DESC fullscreenDesc{};
    fullscreenDesc.Windowed = true;
   
    hr =  RenderGlobals.factory->CreateSwapChainForHwnd(
        RenderGlobals.device,
        hwnd,
        &desc,
        &fullscreenDesc,
        nullptr, 
        &swapchain
    );

    snprintf(msg, 256, "IDXGIFactory2::CreateSwapChainForHwnd failed: 0x%x", hr);
    Sys_Check(S_OK == hr, msg);

    hr = swapchain->QueryInterface(IID_PPV_ARGS(&RenderGlobals.swapchain));
    snprintf(msg, 256, "IDXGISwapChain1::QueryInterface failed: 0x%x", hr);
    Sys_Check(S_OK == hr, msg);

    swapchain->Release();
    swapchain = 0;
}

void R_Init()
{
    SetupWindow();
    DX_InitD3D11();
    DX_InitSwapchain();
}

void R_End()
{
    DX_Shutdown();
}

void R_BeginFrame()
{
    // RenderGlobals.deviceContext->ClearRenderTargetView();
}

void R_EndFrame()
{
}

