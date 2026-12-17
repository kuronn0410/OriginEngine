#pragma once
#include <array>
#include <vector>
#include "ProcessTimeData.h"
namespace Origin
{
	struct PerformanceData
	{
		float frameTime = 0.0f;
		std::array<float, 120> frameTimeHistory{};
		int writeIndex = 0;
		int sampleCount = 0;

		std::vector<ProcessTimeData> processTimeDatas;
		std::vector<ProcessTimeData> gpuProcessTimeDatas;
	};
}