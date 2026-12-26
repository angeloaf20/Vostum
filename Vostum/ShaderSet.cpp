#include "stdafx.h"
#include "ShaderSet.h"
#include "Game.h"

namespace ve {
	ShaderSet::ShaderSet(const std::wstring& vertexPath, const std::wstring& pixelPath, Renderer& renderer) :
		m_renderer{ renderer }
	{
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

	void ShaderSet::Bind()
	{ 
		const auto& deviceContext = m_renderer.GetDeviceContext();
		deviceContext->VSSetShader(m_vertexShader.Get(), nullptr, 0);
		deviceContext->PSSetShader(m_pixelShader.Get(), nullptr, 0);
		deviceContext->IASetInputLayout(m_inputLayout.Get());
		deviceContext->VSSetConstantBuffers(0, MAX_BOUND_CB_COUNT, &m_vertexConstantBuffers[0]);
	}
}