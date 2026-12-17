#include "Include/Time/Stopwatch.h"

namespace Origin
{
	void Stopwatch::Start()
	{
		startTime_ = std::chrono::steady_clock::now();
	}
	void Stopwatch::Stop()
	{
		endTime_ = std::chrono::steady_clock::now();
	}
	float Stopwatch::GetElapsedSeconds() const
	{
		return std::chrono::duration<float>(endTime_ - startTime_).count();
	}
	float Stopwatch::GetElapsedMs() const
	{
		return std::chrono::duration<float, std::milli>(endTime_ - startTime_).count();
	}
}
