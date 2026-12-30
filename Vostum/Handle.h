#pragma once

#include <cstdint>

namespace ve {

	struct Handle
	{
		uint32_t Index;
		uint32_t Gen;

		static constexpr inline uint32_t INVALID_INDEX = ~0;
		static constexpr inline uint32_t INVALID_GEN = ~0;
	};
}