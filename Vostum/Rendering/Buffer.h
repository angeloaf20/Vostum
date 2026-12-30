#pragma once

#include "Handle.h"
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
			VertexBuffer(ComPtr<ID3D11Device> device);

		private:
			ComPtr<ID3D11Buffer> m_buffer;
		};


	}

}