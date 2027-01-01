#pragma once

#include "EventListener.h"
#include "Containers/SlotMap.h"
#include "Rendering/Buffer.h"

namespace ve {
	class Camera;

	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		void Render(Camera& camera);

		void Init();

		ComPtr<ID3D11Device5>									GetDevice() const { return m_d3dDevice; }
		ComPtr<ID3D11DeviceContext4>							GetDeviceContext() const { return m_d3dDeviceContext; }
		ComPtr<IDXGISwapChain4>									GetSwapChain() const { return m_dxgiSwapChain; }

		template<typename VertexType>
		ComPtr<ID3D11Buffer>									CreateVertexBuffer(std::vector<VertexType>& vertices);

		ComPtr<ID3D11Buffer>									CreateIndexBuffer(std::vector<uint32_t>& indices);
		bool													CompileShader(const std::wstring& fileName, const std::string& entryPoint, const std::string& profile, ComPtr<ID3DBlob>& shaderBlob) const;
		ComPtr<ID3D11VertexShader>								CreateVertexShader(const std::wstring& fileName, ComPtr<ID3DBlob>& vertexShaderBlob) const;
		ComPtr<ID3D11PixelShader>								CreatePixelShader(const std::wstring& fileName, ComPtr<ID3DBlob>& pixelShaderBlob) const;
		ComPtr<ID3D11Texture2D>									CreateTexture2D(const std::string& fileName);
		std::vector<ComPtr<ID3D11Buffer>>						CreateVertexConstantBuffers(ComPtr<ID3D11VertexShader>& shader, ComPtr<ID3DBlob>& blob, bool useDynamicBuffers);
		std::vector<ComPtr<ID3D11Buffer>>						CreatePixelConstantBuffers(ComPtr<ID3D11PixelShader>& shader, ComPtr<ID3DBlob>& blob, bool useDynamicBuffers);
		ComPtr<ID3D11InputLayout>								CreateInputLayout(ComPtr<ID3D11VertexShader>& vertexShader, ComPtr<ID3DBlob>& shaderBlob);

		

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
		ComPtr<ID3D11RasterizerState>	m_rasterizerState;
		int m_width, m_height;
	};

	template<typename VertexType>
	inline ComPtr<ID3D11Buffer> Renderer::CreateVertexBuffer(std::vector<VertexType>& vertices)
	{
		ComPtr<ID3D11Buffer> result;

		D3D11_BUFFER_DESC desc{};
		desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_VERTEX_BUFFER;
		desc.ByteWidth = static_cast<UINT>(sizeof(VertexType) * vertices.size());
		desc.Usage = D3D11_USAGE_DEFAULT;

		D3D11_SUBRESOURCE_DATA data{};
		data.pSysMem = vertices.data();

		m_d3dDevice->CreateBuffer(&desc, &data, result.ReleaseAndGetAddressOf());

		return result;
	}
}

namespace ve {
	struct Vertex;

	namespace gfx {
		using VertexBufferPool = core::SlotMap<VertexBuffer, (1 << 20)>;
		using IndexBufferPool = core::SlotMap<IndexBuffer, (1 << 20)>;

		class Renderer
		{
			Renderer();

			core::Handle CreateVertexBuffer(std::vector<Vertex>& vertices);
			core::Handle CreateIndexBuffer(std::vector<uint32_t>& indices);

		private:
			std::unique_ptr<VertexBufferPool>	m_vbSlots;
			std::unique_ptr<IndexBufferPool>	m_ibSlots;
			ComPtr<IDXGIFactory7> 				m_dxgiFactory;
			ComPtr<ID3D11Device5>				m_d3dDevice;
			ComPtr<ID3D11DeviceContext4>		m_d3dDeviceContext;
			ComPtr<IDXGISwapChain4>				m_dxgiSwapChain;
		};
	}
}
