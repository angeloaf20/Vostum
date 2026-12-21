#pragma once

namespace ve {
	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		void Clear(DirectX::XMVECTOR color);

	private:
		void InitDevice();
		void CreateSwapChainResources(int width, int height);

	private:
		ComPtr<IDXGIFactory7> 			m_dxgiFactory;
		ComPtr<ID3D11Device5>			m_d3dDevice;
		ComPtr<ID3D11DeviceContext4>	m_d3dDeviceContext;
		ComPtr<IDXGISwapChain4>			m_dxgiSwapChain;

		ComPtr<ID3D11RenderTargetView>	m_d3dRenderTargetView;
		ComPtr<ID3D11DepthStencilView>	m_d3dDepthStencilView;
		int m_width, m_height;
	};
}
