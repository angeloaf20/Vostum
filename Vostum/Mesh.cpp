#include "stdafx.h"
#include "Mesh.h"
#include "Game.h"

namespace ve {
	Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<uint16_t>& indices) :
		m_vertices{ vertices },
		m_indices{ indices }
	{
		m_vertexBuffer = Game::Get().GetRenderer().CreateVertexBuffer<Vertex>(m_vertices);
		m_indexBuffer = Game::Get().GetRenderer().CreateIndexBuffer(m_indices);
	}
}
