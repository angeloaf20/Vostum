#pragma once

#include "Vertex.h"

namespace ve {

	namespace gfx {

		enum class BufferType : uint8_t
		{
			None = 0,
			Vertex,
			Index,
			Count_
		};

		struct BufferDesc
		{
			BufferType Type;
			size_t Size;
			void* Data;
		};

		class VertexBuffer
		{
		public:
			VertexBuffer() = default;
			VertexBuffer(ComPtr<ID3D11Device5>& device, std::vector<Vertex>& vertices);
			VertexBuffer(const VertexBuffer&) noexcept;
			VertexBuffer& operator=(const VertexBuffer&) noexcept;

		private:
			ComPtr<ID3D11Buffer> m_buffer;
		};

		class IndexBuffer
		{
		public:
			IndexBuffer() = default;
			IndexBuffer(ComPtr<ID3D11Device5>& device, std::vector<uint32_t>& indices);
			IndexBuffer(const IndexBuffer&) noexcept;
			IndexBuffer& operator=(const IndexBuffer&) noexcept;

		private:
			ComPtr<ID3D11Buffer> m_buffer;
		};
	}

}