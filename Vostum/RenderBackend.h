#pragma once

namespace ve {

	template<size_t N1, size_t N2>
	struct Handle
	{
		unsigned int index : N1;
		unsigned int parity : N2;
	};

	using VertexBufferHandle = Handle<12, 20>;

	enum class SortKey : unsigned int {};

	namespace gfx {

		class Backend
		{
		public:
			enum {
				None = 0,
				D3D11,

				Count
			};

			VertexBufferHandle CreateVertexBuffer();
		};

		class IBuffer
		{
		public:
			virtual void Bind() = 0;
		};

		template<typename VertexType>
		class VertexBuffer : public IBuffer
		{
		public:
			VertexBuffer(const std::vector<VertexType>& vertices);

		private:
			std::vector<VertexType> m_vertices;
		};
	}
}
