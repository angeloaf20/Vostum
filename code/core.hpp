#ifndef CORE_HPP
#define CORE_HPP

#include <string>
#include "service.hpp"

namespace vk {
	enum class Result;
}

namespace ve {
	class ILogger : IService
	{
	public:
		virtual ~ILogger() {}

		virtual void Log(const std::string &msg) = 0;
	};

	class DebugLogger : public BaseService<ILogger>
	{
	public:
		DebugLogger();
		~DebugLogger();	

		virtual void Log(const std::string& msg) override;
	};

	class ConsoleLogger : public BaseService<ILogger>
	{
	public:
		ConsoleLogger();
		
		virtual void Log(const std::string& msg) override;
	};

	class FileLogger : public BaseService<ILogger>
	{
	public:
		FileLogger();

		virtual void Log(const std::string& msg) override;

	private:
		FILE* m_logFile;
	};

}

#endif
