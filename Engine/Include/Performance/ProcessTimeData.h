#pragma once
#include <array>
#include <string>
namespace Origin
{
	struct ProcessTimeData
	{
		std::string name;
		float elapsedTimeMs = 0.0f;
		std::array<float, 120> history{};
		int writeIndex = 0;
		int sampleCount = 0;
	};
}