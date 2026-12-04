#include "core.hpp"
#include <vulkan/vulkan.hpp>

namespace ve {
	void Check(bool res) {
		if (!res) {
			Log("Fail check");
			std::exit(1);
		}
	}

	void Check(vk::Result res) {
		if (vk::Result::eSuccess != res) {
			std::exit(1);
		}
	}

	void Log(const std::string& msg) {

	}
}
