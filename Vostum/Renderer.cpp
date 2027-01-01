#include "stdafx.h"
#include "Renderer.h"
#include "Game.h"
#include "EventDispatcher.h"
#include "ShaderSet.h"
#include "Model.h"
#include "Input.h"
#include <random>
#include "Camera.h"

struct VS_PerObjectCB
{
    DirectX::XMMATRIX world;
};

struct VS_PerFrameCB
{
    DirectX::XMMATRIX view;
    DirectX::XMMATRIX proj;
};

struct PS_PerObjectCB
{
    DirectX::XMFLOAT4 objectColor;
};

struct PS_PerFrameCB
{
    DirectX::XMFLOAT4 lightColor;
    DirectX::XMFLOAT3 lightPosition;
    DirectX::XMFLOAT3 viewPosition;
};

namespace ve {
    std::unique_ptr<ShaderSet> g_shaderSet = nullptr;
    std::unique_ptr<Model> g_model = nullptr;

    std::vector<DirectX::XMFLOAT3> positions;

	Renderer::Renderer() :
        m_width{ Game::Get().GetWindow().GetWidth() },
        m_height{ Game::Get().GetWindow().GetHeight() }
	{
        InitDevice();

        auto callback = [this](const WindowResizeEvent& event)
        {
            Resize(event.width, event.height);
        };
        m_eventListener = std::make_shared<EventListener<WindowResizeEvent>>(callback);
        EventDispatcher::RegisterListener(m_eventListener);

        CreateSwapChainResources();

        {
            D3D11_RASTERIZER_DESC desc{};
            desc.CullMode = D3D11_CULL_BACK;
            desc.FrontCounterClockwise = true;
            desc.FillMode = D3D11_FILL_SOLID;

            m_d3dDevice->CreateRasterizerState(&desc, m_rasterizerState.ReleaseAndGetAddressOf());
        }
    }

	Renderer::~Renderer()
    {
	}

    void Renderer::Render(Camera& camera)
    {
        // Frustum culling
        // Occlusion culling
        // Geometry Buffer pass
        // 

        {
            auto& keyboard = Input::GetState<KeyboardState>();
            auto& mouse = Input::GetState<MouseState>();

        }

        const float colors[] = { 0x64 / 255.0f, 0x95 / 255.0f, 0xED / 255.0f, 1.0f };
        m_d3dDeviceContext->ClearRenderTargetView(m_d3dRenderTargetView.Get(), colors);
        m_d3dDeviceContext->ClearDepthStencilView(m_d3dDepthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
        m_d3dDeviceContext->OMSetRenderTargets(1, m_d3dRenderTargetView.GetAddressOf(), m_d3dDepthStencilView.Get());
        m_d3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        m_d3dDeviceContext->RSSetState(m_rasterizerState.Get());

        g_shaderSet->Bind();

        //{
        //    VS_PerObjectCB data{};
        //    data.world = DirectX::XMMatrixTranslation(0.0f, 0.0f, 2.0f);
        //    g_shaderSet->UpdateVertexConstantBuffer(0, &data, sizeof(VS_PerObjectCB));
        //}

        {

            VS_PerFrameCB data{};
            data.view = camera.ViewMatrix();
            data.proj = camera.ProjectionMatrix();
            g_shaderSet->UpdateVertexConstantBuffer(1, &data, sizeof(VS_PerFrameCB));
        }

        {
            auto t = Game::Get().GetTimer().GetTotalTime();
            static float ypos = 0.0f;
            ypos = sinf(t) * 10.0f;

            PS_PerFrameCB data{};
            data.lightColor = { 1.0f, 1.0f, 1.0f, 1.0f };
            data.lightPosition = { 0.0f, ypos, 0.0f };
            data.viewPosition = camera.Position;
            g_shaderSet->UpdatePixelConstantBuffer(1, &data, sizeof(PS_PerFrameCB));
        }

        static float angle = 0.0f;
        angle += 10.0f * Game::Get().GetTimer().GetDeltaTime();

        for (size_t i = 0; i < 10; i++)
        {
            for (size_t j = 0; j < 10; j++)
            {
                {
                    VS_PerObjectCB data{};
                    data.world = DirectX::XMMatrixRotationY(DirectX::XMConvertToRadians(angle)) * DirectX::XMMatrixTranslation((i * 2) - 10.0f, 0.0f, (j * 2) - 10.0f);
                    g_shaderSet->UpdateVertexConstantBuffer(0, &data, sizeof(VS_PerObjectCB));
                }

                {
                    static float r = static_cast<float>((std::rand() % 255)) + 1.0f;
                    static float g = static_cast<float>((std::rand() % 255)) + 1.0f;
                    static float b = static_cast<float>((std::rand() % 255)) + 1.0f;

                    PS_PerObjectCB data{};
                    data.objectColor = { r / 255.0f, g / 255.0f, b / 255.0f, 1.0f};
                    g_shaderSet->UpdatePixelConstantBuffer(0, &data, sizeof(PS_PerObjectCB));
                }

                g_model->Draw();

            }

        }

        m_dxgiSwapChain->Present(1, 0);
    }

    void Renderer::Init()
    {
        std::srand(std::time({}));
        positions.resize(100);
        
        for (auto& pos : positions)
        {
            float r = static_cast<float>((std::rand() % 255)) + 1.0f;
            float g = static_cast<float>((std::rand() % 255)) + 1.0f;
            float b = static_cast<float>((std::rand() % 255)) + 1.0f;

            pos = { r / 255.0f, g / 255.0f, b / 255.0f };
        }

        g_shaderSet = std::make_unique<ShaderSet>(
            L"Assets/Shaders/standard.vert.hlsl",
            L"Assets/Shaders/standard.pixel.hlsl",
            *this
        );

        g_model = std::make_unique<Model>("Assets/Models/suzanne.gltf");
    }

    ComPtr<ID3D11Buffer> Renderer::CreateIndexBuffer(std::vector<uint32_t>& indices)
    {
        ComPtr<ID3D11Buffer> result;

        D3D11_BUFFER_DESC desc{};
        desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_INDEX_BUFFER;
        desc.ByteWidth = static_cast<UINT>(sizeof(uint32_t) * indices.size());
        desc.Usage = D3D11_USAGE_DEFAULT;

        D3D11_SUBRESOURCE_DATA data{};
        data.pSysMem = indices.data();

        m_d3dDevice->CreateBuffer(&desc, &data, result.ReleaseAndGetAddressOf());

        return result;
    }

    bool Renderer::CompileShader(const std::wstring& fileName, const std::string& entryPoint, const std::string& profile, ComPtr<ID3DBlob>& shaderBlob) const
    {
        constexpr UINT compileFlags = D3DCOMPILE_ENABLE_STRICTNESS;

        ComPtr<ID3DBlob> tempShaderBlob = nullptr;
        ComPtr<ID3DBlob> errorBlob = nullptr;
        if (FAILED(D3DCompileFromFile(
            fileName.data(),
            nullptr,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entryPoint.data(),
            profile.data(),
            compileFlags,
            0,
            tempShaderBlob.ReleaseAndGetAddressOf(),
            errorBlob.ReleaseAndGetAddressOf())))
        {
            if (errorBlob)
            {
                char msg[256];
                snprintf(msg, errorBlob->GetBufferSize(), "%s\n", reinterpret_cast<char*>(errorBlob->GetBufferPointer()));
                OutputDebugStringA(msg);
            }

            return false;
        }

        shaderBlob = std::move(tempShaderBlob);
        return true;
    }

    ComPtr<ID3D11VertexShader> Renderer::CreateVertexShader(const std::wstring& fileName, ComPtr<ID3DBlob>& vertexShaderBlob) const
    {
        if (!CompileShader(fileName, "main", "vs_5_0", vertexShaderBlob))
        {
            return nullptr;
        }

        ComPtr<ID3D11VertexShader> vertexShader;
        if (FAILED(m_d3dDevice->CreateVertexShader(
            vertexShaderBlob->GetBufferPointer(),
            vertexShaderBlob->GetBufferSize(),
            nullptr,
            vertexShader.ReleaseAndGetAddressOf())))
        {  
            return nullptr;
        }

        return vertexShader;
    }

    ComPtr<ID3D11PixelShader> Renderer::CreatePixelShader(const std::wstring& fileName, ComPtr<ID3DBlob>& pixelShaderBlob) const
    {
        if (!CompileShader(fileName, "main", "ps_5_0", pixelShaderBlob))
        {
            return nullptr;
        }

        ComPtr<ID3D11PixelShader> pixelShader;
        if (FAILED(m_d3dDevice->CreatePixelShader(
            pixelShaderBlob->GetBufferPointer(),
            pixelShaderBlob->GetBufferSize(),
            nullptr,
            pixelShader.ReleaseAndGetAddressOf())))
        {
            return nullptr;
        }

        return pixelShader;
    }

    ComPtr<ID3D11Texture2D> Renderer::CreateTexture2D(const std::string &fileName)
    {
        int width, height, nrComponents;
        uint8_t* bytes = stbi_load(fileName.c_str(), &width, &height, &nrComponents, 0);
        if (!bytes)
        {
            return nullptr;
        }

        ComPtr<ID3D11Texture2D> result;

        D3D11_TEXTURE2D_DESC desc{};
        

        return result;
    }

    std::vector<ComPtr<ID3D11Buffer>> Renderer::CreateVertexConstantBuffers(ComPtr<ID3D11VertexShader>& shader, ComPtr<ID3DBlob>& blob, bool useDynamicBuffers)
    {
        std::vector<ComPtr<ID3D11Buffer>> result;

        ComPtr<ID3D11ShaderReflection> vsReflection = nullptr;
        HRESULT hr;

        hr = D3DReflect(blob->GetBufferPointer(), blob->GetBufferSize(), IID_PPV_ARGS(vsReflection.ReleaseAndGetAddressOf()));
        if (FAILED(hr))
        {
            return result;
        }

        D3D11_SHADER_DESC shaderDesc;
        hr = vsReflection->GetDesc(&shaderDesc);
        if (FAILED(hr))
        {
            return result;
        }

        constexpr auto roundup = [](uint32_t val, uint32_t base) -> uint32_t {
            return (val + (base - 1)) & ~(base - 1);
        };

        for (uint32_t i = 0; i < shaderDesc.ConstantBuffers; i++)
        {
            D3D11_SHADER_BUFFER_DESC sbDesc;
            auto cbRefl = vsReflection->GetConstantBufferByIndex(i);
            cbRefl->GetDesc(&sbDesc);

            D3D11_BUFFER_DESC desc{};
            desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_CONSTANT_BUFFER;

            if (useDynamicBuffers)
            {
                desc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;
            }
            else
            {
                desc.Usage = D3D11_USAGE::D3D11_USAGE_DEFAULT;
            }

            desc.CPUAccessFlags = D3D11_CPU_ACCESS_FLAG::D3D11_CPU_ACCESS_WRITE;
            desc.ByteWidth = roundup(sbDesc.Size, 16);

            ComPtr<ID3D11Buffer> cb;
            hr = m_d3dDevice->CreateBuffer(&desc, nullptr, cb.ReleaseAndGetAddressOf());
            if (FAILED(hr))
            {
                return result;
            }

            result.emplace_back(std::move(cb));
        }

        return result;
    }

    std::vector<ComPtr<ID3D11Buffer>> Renderer::CreatePixelConstantBuffers(ComPtr<ID3D11PixelShader>& shader, ComPtr<ID3DBlob>& blob, bool useDynamicBuffers)
    {
        std::vector<ComPtr<ID3D11Buffer>> result;

        ComPtr<ID3D11ShaderReflection> psReflection = nullptr;
        HRESULT hr;

        hr = D3DReflect(blob->GetBufferPointer(), blob->GetBufferSize(), IID_PPV_ARGS(psReflection.ReleaseAndGetAddressOf()));
        if (FAILED(hr))
        {
            return result;
        }

        D3D11_SHADER_DESC shaderDesc;
        hr = psReflection->GetDesc(&shaderDesc);
        if (FAILED(hr))
        {
            return result;
        }

        constexpr auto roundup = [](uint32_t val, uint32_t base) -> uint32_t {
            return (val + (base - 1)) & ~(base - 1);
        };

        for (uint32_t i = 0; i < shaderDesc.ConstantBuffers; i++)
        {
            D3D11_SHADER_BUFFER_DESC sbDesc;
            auto cbRefl = psReflection->GetConstantBufferByIndex(i);
            cbRefl->GetDesc(&sbDesc);

            D3D11_BUFFER_DESC desc{};
            desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_CONSTANT_BUFFER;

            if (useDynamicBuffers)
            {
                desc.Usage = D3D11_USAGE::D3D11_USAGE_DYNAMIC;
            }
            else
            {
                desc.Usage = D3D11_USAGE::D3D11_USAGE_DEFAULT;
            }

            desc.CPUAccessFlags = D3D11_CPU_ACCESS_FLAG::D3D11_CPU_ACCESS_WRITE;
            desc.ByteWidth = roundup(sbDesc.Size, 16);

            ComPtr<ID3D11Buffer> cb;
            hr = m_d3dDevice->CreateBuffer(&desc, nullptr, cb.ReleaseAndGetAddressOf());
            if (FAILED(hr))
            {
                return result;
            }

            result.emplace_back(std::move(cb));
        }

        return result;
    }

    ComPtr<ID3D11InputLayout> Renderer::CreateInputLayout(ComPtr<ID3D11VertexShader>& vertexShader, ComPtr<ID3DBlob>& shaderBlob)
    {
        ComPtr<ID3D11InputLayout> result;

        ComPtr<ID3D11ShaderReflection> vsReflection = nullptr;
        HRESULT hr;

        hr = D3DReflect(shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), IID_PPV_ARGS(vsReflection.GetAddressOf()));
        if (FAILED(hr))
        {
            return nullptr;
        }

        D3D11_SHADER_DESC shaderDesc;
        hr = vsReflection->GetDesc(&shaderDesc);
        if (FAILED(hr))
        {
            return nullptr;
        }

        uint32_t byteOffset = 0;
        std::vector<D3D11_INPUT_ELEMENT_DESC> inputLayoutDesc;
        for (uint32_t i = 0; i < shaderDesc.InputParameters; i++)
        {
            D3D11_SIGNATURE_PARAMETER_DESC paramDesc;
            vsReflection->GetInputParameterDesc(i, &paramDesc);

            D3D11_INPUT_ELEMENT_DESC elementDesc{};
            elementDesc.SemanticName = paramDesc.SemanticName;
            elementDesc.SemanticIndex = paramDesc.SemanticIndex;
            elementDesc.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
            elementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elementDesc.InstanceDataStepRate = 0;

            // determine DXGI format
            if (paramDesc.Mask == 1)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_UINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32_UINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_SINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32_SINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32_FLOAT;
                }
            }
            else if (paramDesc.Mask <= 3)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_UINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32_UINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_SINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32_SINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32_FLOAT;
                }
            }
            else if (paramDesc.Mask <= 7)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_UINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32B32_UINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_SINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32B32_SINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
                }
            }
            else if (paramDesc.Mask <= 15)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_UINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32B32A32_UINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_SINT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32B32A32_SINT;
                }
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32)
                {
                    elementDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
                }
            }


            inputLayoutDesc.emplace_back(elementDesc);
        }

        hr = m_d3dDevice->CreateInputLayout(inputLayoutDesc.data(), inputLayoutDesc.size(), shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), result.GetAddressOf());

        return result;
    }

    void Renderer::InitDevice()
    {
        HRESULT hr;
        {
            ComPtr<IDXGIFactory2> factory;
            hr = CreateDXGIFactory2(DXGI_CREATE_FACTORY_DEBUG, IID_PPV_ARGS(factory.ReleaseAndGetAddressOf()));
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::format("CreateDXGIFactory2 failed: {}", hr));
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
                throw new std::runtime_error(std::format("D3D11CreateDevice failed: {}", hr));
            }

            hr = tempDevice.As(&m_d3dDevice);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::format("ID3D11Device::As failed: {}", hr));
            }

            hr = tempDeviceContext.As(&m_d3dDeviceContext);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::format("ID3D11DeviceContext::As failed: {}", hr));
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
                throw new std::runtime_error(std::format("IDXGIFactory7::CreateSwapChainForHwnd failed: {}", hr));
            }

            hr = tempSwapChain.As(&m_dxgiSwapChain);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::format("IDXGISwapChain1::As failed: {}", hr));
            }

            m_dxgiSwapChain->GetParent(IID_PPV_ARGS(m_dxgiFactory.GetAddressOf()));
            m_dxgiFactory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER);
        }
    }

    void Renderer::CreateSwapChainResources()
    {
        ComPtr<ID3D11Texture2D> framebuffer;
        HRESULT hr = m_dxgiSwapChain->GetBuffer(0, IID_PPV_ARGS(framebuffer.GetAddressOf()));
        if (FAILED(hr)) 
        {
            throw new std::runtime_error(std::string("IDXGISwapChain::GetBuffer failed: {}", hr));
        }

        D3D11_TEXTURE2D_DESC texdesc{};
        framebuffer->GetDesc(&texdesc);

        D3D11_RENDER_TARGET_VIEW_DESC renderTargetViewDesc{};
        renderTargetViewDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        renderTargetViewDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;

        hr = m_d3dDevice->CreateRenderTargetView(framebuffer.Get(), &renderTargetViewDesc, m_d3dRenderTargetView.GetAddressOf());
        if (FAILED(hr)) 
        {
            throw new std::runtime_error(std::string("IDXGISwapChain::GetBuffer failed: {}", hr));
        }

        ComPtr<ID3D11Texture2D> depthStencilBuffer;
        D3D11_TEXTURE2D_DESC depthStencilBufferDesc{};
        depthStencilBufferDesc.Width = m_width;
        depthStencilBufferDesc.Height = m_height;
        depthStencilBufferDesc.ArraySize = 1;
        depthStencilBufferDesc.SampleDesc.Count = 1;
        depthStencilBufferDesc.MipLevels = 1;
        depthStencilBufferDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        depthStencilBufferDesc.Format = DXGI_FORMAT_R32_TYPELESS;
        hr = m_d3dDevice->CreateTexture2D(&depthStencilBufferDesc, nullptr, depthStencilBuffer.GetAddressOf());
        if (FAILED(hr)) 
        {
            throw new std::runtime_error(std::format("ID3D11Device::CreateTexture2D failed: {}", hr));
        }

        D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
        dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
        dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
        hr = m_d3dDevice->CreateDepthStencilView(depthStencilBuffer.Get(), &dsvDesc, m_d3dDepthStencilView.GetAddressOf());
        if (FAILED(hr))
        {
            throw new std::runtime_error(std::format("ID3D11Device::CreateDepthStencilView failed: {}", hr));
        }

        m_d3dDeviceContext->OMSetRenderTargets(1, m_d3dRenderTargetView.GetAddressOf(), m_d3dDepthStencilView.Get());
    }

    void Renderer::Resize(int width, int height)
    {
        if (m_dxgiSwapChain && m_d3dDeviceContext)
        {
            HRESULT hr;

            m_d3dDeviceContext->OMSetRenderTargets(0, nullptr, nullptr);
            m_d3dRenderTargetView.Reset();
            m_d3dDepthStencilView.Reset();

            m_width = width;
            m_height = height;

            hr = m_dxgiSwapChain->ResizeBuffers(0, m_width, m_height, DXGI_FORMAT_UNKNOWN, 0);
            if (FAILED(hr))
            {
                throw new std::runtime_error(std::format("IDXGISwapChain::ResizeBuffers failed: {}", hr));
            }

            CreateSwapChainResources();

            m_d3dDeviceContext->OMSetRenderTargets(1, m_d3dRenderTargetView.GetAddressOf(), m_d3dDepthStencilView.Get());

            D3D11_VIEWPORT vp;
            vp.Width = static_cast<float>(width);
            vp.Height = static_cast<float>(height);
            vp.MinDepth = 0.0f;
            vp.MaxDepth = 1.0f;
            vp.TopLeftX = 0;
            vp.TopLeftY = 0;

            m_d3dDeviceContext->RSSetViewports(1, &vp);
        }
    }
}


namespace ve {
    namespace gfx {

        Renderer::Renderer() :
            m_vbSlots{ std::make_unique<VertexBufferPool>() },
            m_ibSlots{ std::make_unique<IndexBufferPool>() }
        {
        }

        core::Handle Renderer::CreateIndexBuffer(std::vector<uint32_t>& indices)
        {
            IndexBuffer buffer{ m_d3dDevice, indices };
            return m_ibSlots->Emplace(buffer);
        }

        core::Handle Renderer::CreateVertexBuffer(std::vector<Vertex>& vertices)
        {
            VertexBuffer buffer{ m_d3dDevice, vertices };
            return m_vbSlots->Emplace(buffer);
        }
    }
}