#pragma once
#include <cassert>
#include "PerformanceData.h"
#include <string>
namespace Origin
{
	class PerformanceMonitor
	{
	public:
		/*====== パフォーマンスデータの登録 =========*/
		void RegisterFrameTime(float frameTimeMs)
		{
			performanceData_.frameTime = frameTimeMs;
			performanceData_.frameTimeHistory[performanceData_.writeIndex] = frameTimeMs;
			performanceData_.writeIndex = (performanceData_.writeIndex + 1) % performanceData_.frameTimeHistory.size();
			if (performanceData_.sampleCount < performanceData_.frameTimeHistory.size())
			{
				performanceData_.sampleCount++;
			}
		}

		void AddProcessTimeData(const std::string& name)
		{
			if (CheckProcessTimeDataExists(name))
			{
				return;
			}
			ProcessTimeData processTimeData;
			processTimeData.name = name;
			performanceData_.processTimeDatas.push_back(processTimeData);
		}
		void RegisterProcessTimeData(const std::string& name, float elapsedTimeMs)
		{
			ProcessTimeData* processTimeData = GetProcessTimeData(name);
			assert(processTimeData != nullptr && "ProcessTimeData not found");
			if (!processTimeData)
			{
				return;
			}
			processTimeData->elapsedTimeMs = elapsedTimeMs;
			processTimeData->history[processTimeData->writeIndex] = elapsedTimeMs;
			processTimeData->writeIndex = (processTimeData->writeIndex + 1) % processTimeData->history.size();
			if (processTimeData->sampleCount < processTimeData->history.size())
			{
				processTimeData->sampleCount++;
			}
		}	
		void AddGPUTimeData(const std::string& name)
		{
			if (CheckGPUTimeDataExists(name))
			{
				return;
			}
			ProcessTimeData processTimeData;
			processTimeData.name = name;
			performanceData_.gpuProcessTimeDatas.push_back(processTimeData);
		}



		void RegisterGPUTimeData(const std::string& name, float elapsedTimeMs)
		{
			ProcessTimeData* processTimeData = GetGPUTimeData(name);
			assert(processTimeData != nullptr && "ProcessTimeData not found");
			if (!processTimeData)
			{
				return;
			}
			processTimeData->elapsedTimeMs = elapsedTimeMs;
			processTimeData->history[processTimeData->writeIndex] = elapsedTimeMs;
			processTimeData->writeIndex = (processTimeData->writeIndex + 1) % processTimeData->history.size();
			if (processTimeData->sampleCount < processTimeData->history.size())
			{
				processTimeData->sampleCount++;
			}
		}
		/*====== パフォーマンスデータの取得 =========*/
		const PerformanceData& GetPerformanceData() const
		{
			return performanceData_;
		}	
	private:
		ProcessTimeData* GetProcessTimeData(const std::string& name)
		{
			for (auto& data : performanceData_.processTimeDatas)
			{
				if (data.name == name)
				{
					return &data;
				}
			}
			return nullptr;
		}
		bool CheckProcessTimeDataExists(const std::string& name) const
		{
			for (const auto& data : performanceData_.processTimeDatas)
			{
				if (data.name == name)
				{
					return true;
				}
			}
			return false;
		}

		ProcessTimeData* GetGPUTimeData(const std::string& name)
		{
			for (auto& data : performanceData_.gpuProcessTimeDatas)
			{
				if (data.name == name)
				{
					return &data;
				}
			}
			return nullptr;
		}
		bool CheckGPUTimeDataExists(const std::string& name) const
		{
			for (const auto& data : performanceData_.gpuProcessTimeDatas)
			{
				if (data.name == name)
				{
					return true;
				}
			}
			return false;
		}
		PerformanceData performanceData_{}; //パフォーマンスデータ

	};
}
