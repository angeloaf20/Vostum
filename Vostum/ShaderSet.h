#pragma once

//#include "Renderer.h"

namespace ve {
	class Renderer;

	class ShaderSet
	{
	public:
		ShaderSet(const std::wstring& vertexPath, const std::wstring& pixelPath, Renderer& renderer, bool useDynamicBuffers = true);
		~ShaderSet();

		void Bind();

		//template<typename DataType>
		//void UpdateVertexConstantBuffer(int location, DataType* data);
		
		
		void UpdateVertexConstantBuffer(UINT location, void* data, size_t size);
		void UpdatePixelConstantBuffer(UINT location, void* data, size_t size);

		//template<typename DataType>
		//void UpdatePixelConstantBuffer(int location, DataType* data);

	private:
		static constexpr inline UINT		MAX_BOUND_CB_COUNT = 8U;
		Renderer&							m_renderer;
		ComPtr<ID3D11VertexShader>			m_vertexShader;
		ComPtr<ID3D11PixelShader>			m_pixelShader;
		ComPtr<ID3D11InputLayout>			m_inputLayout;
		std::vector<ComPtr<ID3D11Buffer>>	m_vertexConstantBuffers;
		std::vector<ComPtr<ID3D11Buffer>>	m_pixelConstantBuffers;
	};

	//template<typename DataType>
	//inline void ShaderSet::UpdateVertexConstantBuffer(int location, DataType * data)
	//{
	//	const auto& deviceContext = m_renderer.GetDeviceContext();
	//	deviceContext->Map(m_vertexConstantBuffers[i].GetAddressOf(), );
	//}

	//template<typename DataType>
	//inline void ShaderSet::UpdatePixelConstantBuffer(int location, DataType * data)
	//{
	//}
}
