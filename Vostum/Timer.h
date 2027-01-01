#pragma once

namespace ve {
	class Timer
	{
	public:
		Timer();
		~Timer();

		void Tick();
		double GetDeltaTime() const;
		double GetTotalTime() const;

	private:
		double m_deltaTime;
		LARGE_INTEGER m_frequency;
		LARGE_INTEGER m_baseTime;
		LARGE_INTEGER m_lastTime;
		LARGE_INTEGER m_currentTime;
	};
}

