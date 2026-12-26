#pragma once

namespace ve {
	class Renderer;

	class ShaderSet
	{
	public:
		ShaderSet(const std::wstring& vertexPath, const std::wstring& pixelPath, Renderer& renderer, bool useDynamicBuffers = true);
		~ShaderSet();

		void Bind();

		template<typename DataType>
		void UpdateUniform(int location, DataType* data);

	private:
		static constexpr inline UINT		MAX_BOUND_CB_COUNT = 8U;
		Renderer&							m_renderer;
		ComPtr<ID3D11VertexShader>			m_vertexShader;
		ComPtr<ID3D11PixelShader>			m_pixelShader;
		ComPtr<ID3D11InputLayout>			m_inputLayout;
		std::vector<ComPtr<ID3D11Buffer>>	m_vertexConstantBuffers;
		std::vector<ComPtr<ID3D11Buffer>>	m_pixelConstantBuffers;
	};

	template<typename DataType>
	inline void ShaderSet::UpdateUniform(int location, DataType * data)
	{
		
	}
}
