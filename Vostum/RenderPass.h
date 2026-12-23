#pragma once

namespace ve {
	class GraphicsPipeline
	{
	public:
		GraphicsPipeline();
		~GraphicsPipeline();

	private:
		ComPtr<ID3D11VertexShader> m_vertexShader;
		ComPtr<ID3D11PixelShader> m_pixelShader;
		ComPtr<ID3D11RasterizerState> m_rasterizerState;
		ComPtr<ID3D11DepthStencilState> m_depthStencilState;
		ComPtr<ID3D11BlendState> m_blendState;
		ComPtr<ID3D11SamplerState> m_samplerState;
	};

	class RenderPass
	{
		void ApplyVertexBuffer(ComPtr<ID3D11Buffer>& buffer);
		void ApplyIndexBuffer(ComPtr<ID3D11Buffer>& buffer);
		void ApplyUniforms();

	private:
		std::unique_ptr<GraphicsPipeline> m_graphicsPipeline;
	};
}

