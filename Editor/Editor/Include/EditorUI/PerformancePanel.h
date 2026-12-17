#pragma once
#include "Include/EditorUI/IEditorPanel.h"
#include "Include/Performance/PerformanceData.h"
#include <array>
namespace Origin::Editor
{
	class PerformancePanel :public IEditorPanel
	{
	public:
		PerformancePanel(const PerformanceData& performanceData_):
		performanceData_(performanceData_)
		{
		}
		bool Initialize() override;
		void Draw() override;
		

	private:
		float CalculateAverage(
			const std::array<float, 120>& history,
			int sampleCount);
		const PerformanceData& performanceData_;
	};
}

