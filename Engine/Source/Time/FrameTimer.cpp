#pragma once
#include <chrono>
#include "Include/Time/FrameTimer.h"
namespace Origin
{

	void FrameTimer::Start()
	{
		previousTime_ = std::chrono::steady_clock::now();
		deltaTime_ = std::chrono::duration<double>::zero();
	}
	void FrameTimer::Update()
	{
		auto currentTime = std::chrono::steady_clock::now();
		deltaTime_ = currentTime - previousTime_;
		previousTime_ = currentTime;
	}
	float FrameTimer::GetDeltaTime() const
	{
		return static_cast<float>(deltaTime_.count());
	}
	float FrameTimer::GetFrameTimeMs() const
	{
		return static_cast<float>(deltaTime_.count()) * 1000.0f;
	}
	float FrameTimer::GetFrameRate() const
	{
		if (GetDeltaTime() == 0.0f) {
			return 0.0f;
		}
		return 1.0f / GetDeltaTime();
	}

}