#ifndef CORE_HPP
#define CORE_HPP

#include <string>
#include <fstream>

namespace ve {
	class ILogger 
	{
	public:
		virtual ~ILogger() = default;
		
		virtual void Log(const std::string &msg) = 0;
	};

	class DebugLogger : public ILogger
	{
	public:
		virtual void Log(const std::string& msg) override;
	};

	class ConsoleLogger : public ILogger
	{
	public:
		virtual void Log(const std::string& msg) override;
	};

	class FileLogger : public ILogger 
	{
	public:
		FileLogger();

		virtual void Log(const std::string& msg) override;

	private:
		std::ofstream m_logFile;
	};

}

#endif
