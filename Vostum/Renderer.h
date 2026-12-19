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
		ComPtr<ID3D11Device5>			m_d3dDevice;
		ComPtr<ID3D11DeviceContext4>	m_d3dDeviceContext;
		ComPtr<IDXGISwapChain4>			m_dxgiSwapChain;

		ComPtr<ID3D11RenderTargetView>	m_d3dRenderTargetView;
	};
}
