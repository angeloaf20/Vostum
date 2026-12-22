#pragma once

#include "EventListener.h"

namespace ve {
	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		void Clear(DirectX::XMVECTOR color);
		void Present();

		ComPtr<ID3D11Device5>			GetDevice() const { return m_d3dDevice; }
		ComPtr<ID3D11DeviceContext4>	GetDeviceContext() const { return m_d3dDeviceContext; }
		ComPtr<IDXGISwapChain4>			GetSwapChain() const { return m_dxgiSwapChain; }

		template<typename VertexType>
		ComPtr<ID3D11Buffer>			CreateVertexBuffer(std::vector<VertexType>& vertices);
		ComPtr<ID3D11Buffer>			CreateIndexBuffer(std::vector<uint16_t>& indices);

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
	inline ComPtr<ID3D11Buffer> Renderer::CreateVertexBuffer(std::vector<VertexType>& vertices)
	{
		ComPtr<ID3D11Buffer> result;

		D3D11_BUFFER_DESC desc{};
		desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_VERTEX_BUFFER;
		desc.ByteWidth = static_cast<UINT>(sizeof(VertexType));
		desc.Usage = D3D11_USAGE_DEFAULT;

		D3D11_SUBRESOURCE_DATA data{};
		data.pSysMem = vertices.data();

		m_d3dDevice->CreateBuffer(&desc, &data, result.ReleaseAndGetAddressOf());

		return result;
	}
}
