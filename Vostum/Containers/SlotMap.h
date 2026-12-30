#pragma once

#include "Handle.h"

namespace ve {
	namespace core {

		template<typename Value, size_t ChunkSize>
		class SlotMap
		{
		public:
			SlotMap();

			Handle EmplaceBack();	
			void Remove(Handle handle);
			Value Get(Handle handle);

		private:
			static size_t s_chunkSize = ChunkSize;
			std::vector<size_t> m_freeList;
			std::vector<std::vector<Value>> m_values;
		};

		template<typename Value, size_t ChunkSize>
		inline Handle SlotMap<Value, ChunkSize>::EmplaceBack()
		{
			if (m_freeList.empty()) 
			{
				std::vector<Value> values{};


			}
		}

		template<typename Value, size_t ChunkSize>
		inline void SlotMap<Value, ChunkSize>::Remove(Handle handle)
		{
		}

		template<typename Value, size_t ChunkSize>
		inline Value SlotMap<Value, ChunkSize>::Get(Handle handle)
		{
			return Value();
		}

	}
}