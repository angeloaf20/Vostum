#pragma once

#include "EventListener.h"

using VertexBuffer = ComPtr<ID3D11Buffer>;
using IndexBuffer = ComPtr<ID3D11Buffer>;

namespace ve {
	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		void Render();

		ComPtr<ID3D11Device5>				GetDevice() const { return m_d3dDevice; }
		ComPtr<ID3D11DeviceContext4>		GetDeviceContext() const { return m_d3dDeviceContext; }
		ComPtr<IDXGISwapChain4>				GetSwapChain() const { return m_dxgiSwapChain; }

		template<typename VertexType>
		VertexBuffer						CreateVertexBuffer(std::vector<VertexType>& vertices);

		IndexBuffer							CreateIndexBuffer(std::vector<uint16_t>& indices);
		bool								CompileShader(const std::wstring& fileName, const std::string& entryPoint, const std::string& profile, ComPtr<ID3DBlob>& shaderBlob) const;
		ComPtr<ID3D11VertexShader>			CreateVertexShader(const std::wstring& fileName, ComPtr<ID3DBlob>& vertexShaderBlob) const;
		ComPtr<ID3D11PixelShader>			CreatePixelShader(const std::wstring& fileName, ComPtr<ID3DBlob>& pixelShaderBlob) const;
		ComPtr<ID3D11Texture2D>				CreateTexture2D(const std::string& fileName);
		std::vector<ComPtr<ID3D11Buffer>>	CreateVertexConstantBuffers(ComPtr<ID3D11VertexShader>& shader, ComPtr<ID3DBlob>& blob);
		std::vector<ComPtr<ID3D11Buffer>>	CreatePixelConstantBuffers(ComPtr<ID3D11PixelShader>& shader, ComPtr<ID3DBlob>& blob);

		template<size_t InputElementCount>
		ComPtr<ID3D11InputLayout>			CreateInputLayout(ComPtr<ID3DBlob>& shaderBlob, const std::array<D3D11_INPUT_ELEMENT_DESC, InputElementCount>& inputElements);

	private:
		void InitDevice();
		void CreateSwapChainResources();
		void Resize(int width, int height);

	private:
		std::shared_ptr<EventListener<WindowResizeEvent>> m_eventListener;

		ComPtr<IDXGIFactory7> 			m_dxgiFactory;

		ComPtr<ID3D11Device5>			m_d3dDevice;
		ComPtr<ID3D11DeviceContext4>	m_d3dDeviceContext;
		ComPtr<IDXGISwapChain4>			m_dxgiSwapChain;

		ComPtr<ID3D11RenderTargetView>	m_d3dRenderTargetView;
		ComPtr<ID3D11DepthStencilView>	m_d3dDepthStencilView;
		int m_width, m_height;
	};

	template<typename VertexType>
	inline VertexBuffer Renderer::CreateVertexBuffer(std::vector<VertexType>& vertices)
	{
		VertexBuffer result;

		D3D11_BUFFER_DESC desc{};
		desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_VERTEX_BUFFER;
		desc.ByteWidth = static_cast<UINT>(sizeof(VertexType));
		desc.Usage = D3D11_USAGE_DEFAULT;

		D3D11_SUBRESOURCE_DATA data{};
		data.pSysMem = vertices.data();

		m_d3dDevice->CreateBuffer(&desc, &data, result.ReleaseAndGetAddressOf());

		return result;
	}

	template<size_t InputElementCount>
	inline ComPtr<ID3D11InputLayout> Renderer::CreateInputLayout(ComPtr<ID3DBlob>& shaderBlob, const std::array<D3D11_INPUT_ELEMENT_DESC, InputElementCount>& inputElements)
	{
		ComPtr<ID3D11InputLayout> result;

		if (FAILED(m_d3dDevice->CreateInputLayout(
			inputElements.data(),
			InputElementCount,
			shaderBlob->GetBufferPointer(),
			shaderBlob->GetBufferSize(),
			result.ReleaseAndGetAddressOf())))
		{
			return nullptr;
		}

		return result;
	}
}
