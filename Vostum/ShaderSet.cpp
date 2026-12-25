#include "stdafx.h"
#include "ShaderSet.h"
#include "Game.h"

namespace ve {
	ShaderSet::ShaderSet(const std::wstring& vertexPath, const std::wstring& pixelPath)
	{
		auto& renderer = Game::Get().GetRenderer();
		ComPtr<ID3DBlob> vertexBlob, pixelBlob;
		m_vertexShader = renderer.CreateVertexShader(vertexPath, vertexBlob);
		m_pixelShader = renderer.CreatePixelShader(pixelPath, pixelBlob);
		m_inputLayout = renderer.CreateInputLayout(vertexBlob, std::array{
			D3D11_INPUT_ELEMENT_DESC{ "POS", 0, DXGI_FORMAT_R32G32B32_FLOAT,	0,								0,	D3D11_INPUT_CLASSIFICATION::D3D11_INPUT_PER_VERTEX_DATA },
			D3D11_INPUT_ELEMENT_DESC{ "NORM", 0, DXGI_FORMAT_R32G32B32_FLOAT,	0,	D3D11_APPEND_ALIGNED_ELEMENT,	D3D11_INPUT_CLASSIFICATION::D3D11_INPUT_PER_VERTEX_DATA },
			D3D11_INPUT_ELEMENT_DESC{ "TEX", 0, DXGI_FORMAT_R32G32_FLOAT,		0,	D3D11_APPEND_ALIGNED_ELEMENT,	D3D11_INPUT_CLASSIFICATION::D3D11_INPUT_PER_VERTEX_DATA },
		});
	}

	ShaderSet::~ShaderSet()
	{
	}
}