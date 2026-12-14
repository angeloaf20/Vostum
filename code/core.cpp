#include "core.hpp"
#include <vulkan/vulkan.hpp>
#include "engine.hpp"
#include <print>

namespace ve {
	void DebugLogger::Log(const std::string& msg) {
		std::println("{}\n", msg);
	}

	void ConsoleLogger::Log(const std::string& msg) {

	}

	FileLogger::FileLogger()
	{
		m_logFile = std::ofstream{ "Logs.txt" };
	}

	void FileLogger::Log(const std::string& msg) {
		m_logFile << msg << "\n";	
	}
}
