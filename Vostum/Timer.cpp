#include "stdafx.h"
#include "Timer.h"

namespace ve {
	Timer::Timer()
	{
		if (!QueryPerformanceFrequency(&m_frequency))
		{
			throw new std::runtime_error(std::format("QueryPerformanceFrequency failed: {}", GetLastError()));
		}

		QueryPerformanceCounter(&m_baseTime);
		QueryPerformanceCounter(&m_lastTime);
		
	}

	Timer::~Timer()
	{
	}

	void Timer::Tick()
	{
		QueryPerformanceCounter(&m_currentTime);
		m_deltaTime = static_cast<double>((m_currentTime.QuadPart - m_lastTime.QuadPart)) / static_cast<double>(m_frequency.QuadPart);
		m_lastTime = m_currentTime;

		std::println("{}", m_deltaTime);
	}

	double Timer::GetDeltaTime() const
	{
		return m_deltaTime;
	}

	double Timer::GetTotalTime() const
	{
		return static_cast<double>(m_currentTime.QuadPart) / static_cast<double>(m_frequency.QuadPart);
	}


}
