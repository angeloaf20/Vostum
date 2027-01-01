#pragma once

#include "Handle.h"

namespace ve {
	namespace core {

        struct Handle
        {
            size_t idx;
            size_t gen;

            static constexpr size_t INVALID = ~0;
        };

        using Key = Handle;
        using Slot = Handle;

        template<typename T, size_t Capacity>
        struct SlotMap
        {
            std::array<Slot, Capacity> m_slots = {};
            std::array<T, Capacity> m_data = {};
            std::array<size_t, Capacity> m_erase = {};
            size_t m_nextfree;
            size_t m_count;
            size_t m_gen;

            void Clear()
            {
                for (size_t i{}; i < Capacity; i++)
                {
                    m_slots[i] = {
                        .idx = i + 1,
                        .gen = Slot::INVALID
                    };
                }

                m_nextfree = 0;
                m_count = 0;
            }

            Key Emplace(T&& newdata)
            {
                size_t nextidx = m_nextfree;
                m_nextfree = m_slots[nextidx].idx;

                Slot& s = m_slots[nextidx];
                s.idx = m_count++;
                s.gen = m_gen++;

                m_data[s.idx] = std::move(newdata);
                m_erase[s.idx] = nextidx;

                return { s.idx, s.gen };
            }

            Key Emplace(const T& newdata)
            {
                return Emplace(T{newdata});
            }

            void Remove(Key& k)
            {
                Slot& s = m_slots[k.idx];
                size_t dataidx = s.idx;

                s.idx = m_nextfree;
                s.gen = Slot::INVALID;
                m_nextfree = k.idx;

                if (dataidx != m_count - 1)
                {
                    m_data[dataidx] = m_data[m_count - 1];
                    m_erase[dataidx] = m_erase[m_count - 1];
                    m_slots[m_erase[dataidx]].idx = dataidx;
                }

                --m_count;
                ++m_gen;
            }


            T* Get(Key& k)
            {
                Slot s = m_slots[k.idx];
                if (s.gen != k.gen)
                {
                    return nullptr;
                }

                return &m_data[s.idx];
            }

            SlotMap()
                : m_nextfree{ 0 }
                , m_count{ 0 }
                , m_gen{ 0 }
            {
                Clear();
            }
        };

	}
}