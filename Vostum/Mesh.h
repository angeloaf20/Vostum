#pragma once

#include "Vertex.h"

namespace ve {
	class Renderer;

	class Mesh
	{
	public:
		Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);

		void Draw();

	private:
		Renderer& m_renderer;
		std::vector<Vertex> m_vertices;
		std::vector<uint32_t> m_indices;
		ComPtr<ID3D11Buffer> m_vertexBuffer;
		ComPtr<ID3D11Buffer> m_indexBuffer;
	};
}
