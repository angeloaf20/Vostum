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
			static constexpr size_t s_chunkSize = ChunkSize;
			std::vector<size_t> m_freeList;
			std::vector<Value> m_values;
			std::vector<Handle> m_indices;
		};

		template<typename Value, size_t ChunkSize>
		inline Handle SlotMap<Value, ChunkSize>::EmplaceBack()
		{
			
		}

		template<typename Value, size_t ChunkSize>
		inline void SlotMap<Value, ChunkSize>::Remove(Handle handle)
		{
		}

		template<typename Value, size_t ChunkSize>
		inline Value SlotMap<Value, ChunkSize>::Get(Handle handle)
		{
			
		}

	}
}