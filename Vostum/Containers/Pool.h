#pragma once

namespace ve {
	namespace core {

		template<typename T>
		class Pool
		{
		public:
			Pool(size_t size)
				: m_data{ nullptr }
				, m_size{ size }
			{
				m_data = new T[m_size];
			}

		private:
			T* m_data;
			size_t m_size;
		};
	}
}
