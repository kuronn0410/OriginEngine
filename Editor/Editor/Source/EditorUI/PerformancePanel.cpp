#include "Include/EditorUI/PerformancePanel.h"
#include "External/imgui/imgui.h"
#include "Include/Performance/PerformanceData.h"
#include <numeric>

namespace Origin::Editor
{
	bool PerformancePanel::Initialize() 
	{
		return true;
	}

	void PerformancePanel::Draw()
	{
        if (ImGui::Begin("Performance"))
        {
            /*====== フレーム全体の計測結果 ======*/

            const float frameTime = CalculateAverage(
                performanceData_.frameTimeHistory,
                performanceData_.sampleCount
            );

            const float fps = frameTime > 0.0f
                ? 1000.0f / frameTime
                : 0.0f;

            ImGui::Text("FPS: %.1f", fps);
            ImGui::Text("Frame Time: %.3f ms", frameTime);

            ImGui::Separator();
            ImGui::Text("Frame Time History");

            const int offset =
                performanceData_.sampleCount ==
                performanceData_.frameTimeHistory.size()
                ? performanceData_.writeIndex
                : 0;

            if (performanceData_.sampleCount > 0)
            {
                ImGui::PlotLines(
                    "##FrameTimeHistory",
                    performanceData_.frameTimeHistory.data(),
                    performanceData_.sampleCount,
                    offset,
                    nullptr,
                    0.0f,
                    50.0f,
                    ImVec2(-1.0f, 100.0f)
                );
            }
            else
            {
                ImGui::TextDisabled("No samples");
            }

            ImGui::TextDisabled("60 FPS = 16.667 ms");

            /*====== 個別の処理時間の共通描画 ======*/

            const auto drawProcessTimes =
                [this](
                    const char* sectionName,
                    const std::vector<ProcessTimeData>& processDatas)
                {
                    ImGui::Separator();
                    ImGui::Text("%s", sectionName);

                    // CPUとGPUのIDを区別する
                    ImGui::PushID(sectionName);

                    for (const auto& data : processDatas)
                    {
                        ImGui::PushID(data.name.c_str());

                        if (ImGui::CollapsingHeader(
                            data.name.c_str(),
                            ImGuiTreeNodeFlags_DefaultOpen))
                        {
                            if (data.sampleCount > 0)
                            {
                                const float averageTime = CalculateAverage(
                                    data.history,
                                    data.sampleCount
                                );

                                ImGui::Text(
                                    "Average Process Time: %.3f ms",
                                    averageTime
                                );

                                const int processOffset =
                                    data.sampleCount == data.history.size()
                                    ? data.writeIndex
                                    : 0;

                                ImGui::PlotLines(
                                    "##ProcessTimeHistory",
                                    data.history.data(),
                                    data.sampleCount,
                                    processOffset,
                                    nullptr,
                                    0.0f,
                                    FLT_MAX,
                                    ImVec2(-1.0f, 80.0f)
                                );
                            }
                            else
                            {
                                ImGui::TextDisabled("No samples");
                            }
                        }

                        ImGui::PopID();
                    }

                    if (processDatas.empty())
                    {
                        ImGui::TextDisabled("No registered processes");
                    }

                    ImGui::PopID();
                };

            /*====== CPU処理時間 ======*/

            drawProcessTimes(
                "CPU Process Time",
                performanceData_.processTimeDatas
            );

            /*====== GPU処理時間 ======*/

            drawProcessTimes(
                "GPU Process Time",
                performanceData_.gpuProcessTimeDatas
            );
        }

        ImGui::End();
	}

    float PerformancePanel::CalculateAverage(
        const std::array<float, 120>& history,
        int sampleCount
    )
    {
        if (sampleCount <= 0)
        {
            return 0.0f;
        }

        float sum = 0.0f;
        for (int i = 0; i < sampleCount; ++i)
        {
            sum += history[i];
        }

        return sum / static_cast<float>(sampleCount);
    }
}

