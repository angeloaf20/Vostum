#include "stdafx.h"
#include "Buffer.h"

namespace ve {
	namespace gfx {
		VertexBuffer::VertexBuffer(ComPtr<ID3D11Device5>& device, std::vector<Vertex>& vertices) 
			: m_buffer{ nullptr }
		{
			D3D11_BUFFER_DESC desc{};
			desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_VERTEX_BUFFER;
			desc.ByteWidth = static_cast<UINT>(sizeof(Vertex) * vertices.size());
			desc.Usage = D3D11_USAGE_DEFAULT;

			D3D11_SUBRESOURCE_DATA data{};
			data.pSysMem = vertices.data();

			HRESULT hr = device->CreateBuffer(&desc, &data, m_buffer.ReleaseAndGetAddressOf());

			if (FAILED(hr))
			{
				std::println("ID3D11Device::CreateBuffer failed: {}", hr);
				throw new std::runtime_error(std::format("ID3D11Device::CreateBuffer failed: {}", hr));
			}
		}

		VertexBuffer::VertexBuffer(const VertexBuffer& other) noexcept
			: m_buffer{ other.m_buffer }
		{
		}

		VertexBuffer& VertexBuffer::operator=(const VertexBuffer& other) noexcept
		{
			m_buffer = other.m_buffer;
			return *this;
		}


		IndexBuffer::IndexBuffer(ComPtr<ID3D11Device5>& device, std::vector<uint32_t>& indices)
		{
			D3D11_BUFFER_DESC desc{};
			desc.BindFlags = D3D11_BIND_FLAG::D3D11_BIND_INDEX_BUFFER;
			desc.ByteWidth = static_cast<UINT>(sizeof(uint32_t) * indices.size());
			desc.Usage = D3D11_USAGE_DEFAULT;

			D3D11_SUBRESOURCE_DATA data{};
			data.pSysMem = indices.data();

			HRESULT hr = device->CreateBuffer(&desc, &data, m_buffer.ReleaseAndGetAddressOf());

			if (FAILED(hr))
			{
				std::println("ID3D11Device::CreateBuffer failed: {}", hr);
				throw new std::runtime_error(std::format("ID3D11Device::CreateBuffer failed: {}", hr));
			}
		}

		IndexBuffer::IndexBuffer(const IndexBuffer& other) noexcept
			: m_buffer{ other.m_buffer }
		{
		}

		IndexBuffer& IndexBuffer::operator=(const IndexBuffer& other) noexcept
		{
			m_buffer = other.m_buffer;
			return *this;
		}

	}
}
