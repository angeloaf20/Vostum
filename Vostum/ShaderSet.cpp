#include "stdafx.h"
#include "ShaderSet.h"
#include "Game.h"

namespace ve {
	ShaderSet::ShaderSet(const std::wstring& vertexPath, const std::wstring& pixelPath, Renderer& renderer, bool useDynamicBuffers) :
		m_renderer{ renderer }
	{
		ComPtr<ID3DBlob> vertexBlob, pixelBlob;
		m_vertexShader = renderer.CreateVertexShader(vertexPath, vertexBlob);
		m_pixelShader = renderer.CreatePixelShader(pixelPath, pixelBlob);
		m_inputLayout = renderer.CreateInputLayout(m_vertexShader, vertexBlob);
		m_vertexConstantBuffers = renderer.CreateVertexConstantBuffers(m_vertexShader, vertexBlob, useDynamicBuffers);
		m_pixelConstantBuffers = renderer.CreatePixelConstantBuffers(m_pixelShader, pixelBlob, useDynamicBuffers);

		m_vertexConstantBuffers.resize(MAX_BOUND_CB_COUNT);
		m_pixelConstantBuffers.resize(MAX_BOUND_CB_COUNT);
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
		deviceContext->VSSetConstantBuffers(0, MAX_BOUND_CB_COUNT, m_vertexConstantBuffers[0].GetAddressOf());
		deviceContext->PSSetConstantBuffers(0, MAX_BOUND_CB_COUNT, &m_pixelConstantBuffers[0]);
	}

	void ShaderSet::UpdateVertexConstantBuffer(UINT location, void* data, size_t size)
	{
		auto buf = m_vertexConstantBuffers[location].Get();
		const auto& deviceContext = m_renderer.GetDeviceContext();
		D3D11_MAPPED_SUBRESOURCE subrsrc;
		deviceContext->Map(buf, 0, D3D11_MAP::D3D11_MAP_WRITE_DISCARD, 0, &subrsrc);
		memcpy(subrsrc.pData, data, size);
		deviceContext->Unmap(buf, 0);
	}

	void ShaderSet::UpdatePixelConstantBuffer(UINT location, void* data, size_t size)
	{
		const auto& deviceContext = m_renderer.GetDeviceContext();
		D3D11_MAPPED_SUBRESOURCE subrsrc;
		deviceContext->Map(m_pixelConstantBuffers[location].Get(), 0, D3D11_MAP::D3D11_MAP_WRITE_DISCARD, 0, &subrsrc);
		memcpy(subrsrc.pData, data, size);
		deviceContext->Unmap(m_pixelConstantBuffers[location].Get(), 0);
	}
}