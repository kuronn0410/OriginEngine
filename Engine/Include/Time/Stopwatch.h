#pragma once
#include <chrono>
namespace Origin
{
	class Stopwatch
	{
	public:
		void Start();
		void Stop();
		float GetElapsedSeconds() const;
		float GetElapsedMs() const;
	private:
		std::chrono::steady_clock::time_point startTime_;
		std::chrono::steady_clock::time_point endTime_;
	};
}