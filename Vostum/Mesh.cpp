#include "stdafx.h"
#include "Mesh.h"
#include "Game.h"

namespace ve {
	Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices) :
		m_vertices{ vertices },
		m_indices{ indices },
		m_renderer{ Game::Get().GetRenderer() }
	{
		m_vertexBuffer = m_renderer.CreateVertexBuffer(m_vertices);
		m_indexBuffer = m_renderer.CreateIndexBuffer(m_indices);
	}

	void Mesh::Draw()
	{
		const auto stride = static_cast<UINT>(sizeof(Vertex));
		const UINT offset = 0;

		const auto& deviceContext = m_renderer.GetDeviceContext();

		deviceContext->IASetIndexBuffer(m_indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
		deviceContext->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);
		deviceContext->DrawIndexed(m_indices.size(), 0, 0);
	}
}
