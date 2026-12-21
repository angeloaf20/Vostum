#include "stdafx.h"
#include "Renderer.h"
#include "Game.h"

namespace ve {
	Renderer::Renderer() :
        m_width{ Game::Get().GetWindow().GetHeight() },
        m_height{ Game::Get().GetWindow().GetHeight() }
	{

	}

	Renderer::~Renderer()
	{
	}

	void Renderer::Clear(DirectX::XMVECTOR color)
	{

	}

    void Renderer::InitDevice()
    {
        HRESULT hr;
        {
            ComPtr<IDXGIFactory2> factory;
            hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(factory.ReleaseAndGetAddressOf()));
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::string("CreateDXGIFactory2 failed: {}", hr));
            }

            factory.As(&m_dxgiFactory);
        }

        {
            UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

#ifdef _DEBUG
            flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

            D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };
            ComPtr<ID3D11Device> tempDevice;
            ComPtr<ID3D11DeviceContext> tempDeviceContext;

            hr = D3D11CreateDevice(
                nullptr,
                D3D_DRIVER_TYPE_HARDWARE,
                nullptr,
                flags,
                featureLevels,
                ARRAYSIZE(featureLevels),
                D3D11_SDK_VERSION,
                tempDevice.GetAddressOf(),
                nullptr,
                tempDeviceContext.GetAddressOf()
            );

            if (FAILED(hr))
            {
                throw new std::runtime_error(std::string("D3D11CreateDevice failed: {}", hr));
            }

            hr = tempDevice.As(&m_d3dDevice);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::string("ID3D11Device::As failed: {}", hr));
            }

            hr = tempDeviceContext.As(&m_d3dDeviceContext);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::string("ID3D11DeviceContext::As failed: {}", hr));
            }
        }

        {
            const HWND window = Game::Get().GetWindow().GetHWND();

            ComPtr<IDXGISwapChain1> tempSwapChain;
            DXGI_SWAP_CHAIN_DESC1 swapChainDescriptor{};
            swapChainDescriptor.Width = m_width;
            swapChainDescriptor.Height = m_height;
            swapChainDescriptor.Format = DXGI_FORMAT::DXGI_FORMAT_R8G8B8A8_UNORM;
            swapChainDescriptor.SampleDesc.Count = 1;
            swapChainDescriptor.SampleDesc.Quality = 0;
            swapChainDescriptor.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            swapChainDescriptor.BufferCount = 2;
            swapChainDescriptor.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
            swapChainDescriptor.Scaling = DXGI_SCALING_NONE;
            swapChainDescriptor.Flags = {};

            DXGI_SWAP_CHAIN_FULLSCREEN_DESC swapChainFullscreenDescriptor{};
            swapChainFullscreenDescriptor.Windowed = true;

            hr = m_dxgiFactory->CreateSwapChainForHwnd(m_d3dDevice.Get(), window, &swapChainDescriptor,
                &swapChainFullscreenDescriptor, nullptr,
                tempSwapChain.GetAddressOf());
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::string("IDXGIFactory7::CreateSwapChainForHwnd failed: {}", hr));
            }

            hr = tempSwapChain.As(&m_dxgiSwapChain);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::string("IDXGISwapChain1::As failed: {}", hr));
            }
        }
    }

    void Renderer::CreateSwapChainResources(int width, int height)
    {
    }
}
