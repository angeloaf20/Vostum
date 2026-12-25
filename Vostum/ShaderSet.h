#pragma once

namespace ve {
	class ShaderSet
	{
	public:
		ShaderSet(const std::wstring& vertexPath, const std::wstring& pixelPath);
		~ShaderSet();

		void Bind();

	private:
		ComPtr<ID3D11VertexShader>	m_vertexShader;
		ComPtr<ID3D11PixelShader>	m_pixelShader;
		ComPtr<ID3D11InputLayout>	m_inputLayout;
		
	};
}
