#include "Include/EditorUI/GameViewPanel.h"
#include "External/imgui/imgui.h"
#include "Include/Performance/PerformanceGlobals.h"
#include "Include/Time/Stopwatch.h"
#include <d3d12.h>

namespace Origin::Editor
{
	bool GameViewPanel::Initialize()
	{
		offscreenHandle_ = gameContext_.offscreenRenderTargetManager->CreateOffscreenRenderTarget(680, 380);
		Origin::g_PerformanceMonitor.AddProcessTimeData("Game View Rendering");
		return true;
	}
	void GameViewPanel::RenderOffscreen()
	{
		// ① HandleからOffscreenRenderTargetを取得
		OffscreenRenderTarget* offscreenRenderTarget = gameContext_.offscreenRenderTargetManager->GetOffscreenRenderTarget(offscreenHandle_);
		// ② nullptrを確認
		if (!offscreenRenderTarget)
		{
			return;
		}
		//一時的な再生状態の管理
		
		if (isPlaying_)
		{
			gameContext_.sceneManager->Update();
		}
		stopwatch_.Start();// パフォーマンス計測開始
		// ③ graphics_.BeginOffscreenRender()
		graphics_.BeginOffscreenRender(*offscreenRenderTarget);
		//gameContext_.renderer->BeginFrame(graphics_.GetCommandList(), graphics_.GetSRVHeap());
		gameContext_.sceneManager->SetSceneCamera(*gameContext_.renderer);
		gameContext_.sceneManager->Render(*gameContext_.renderer);
		// ④ graphics_.EndOffscreenRender()
		graphics_.EndOffscreenRender(*offscreenRenderTarget);
		stopwatch_.Stop();
		Origin::g_PerformanceMonitor.RegisterProcessTimeData("Game View Rendering", stopwatch_.GetElapsedMs());
	}
	void GameViewPanel::Draw()
	{
		ImGui::Begin("Game View");
		if (ImGui::Button("Play"))
		{
			isPlaying_ = true;
		}

		ImGui::SameLine();

		if (ImGui::Button("Pause"))
		{
			isPlaying_ = false;
		}
		// ① HandleからRenderTargetを取得
		OffscreenRenderTarget* target = gameContext_.offscreenRenderTargetManager->GetOffscreenRenderTarget(offscreenHandle_);	
		if (target)
		{
			// ② SRVのGPU Descriptor Handleを取得
			D3D12_GPU_DESCRIPTOR_HANDLE srvHandle = target->GetSRVAllocation().gpuHandle;
			// ③ ImGui::Image()で表示
			ImTextureID textureID =
				static_cast<ImTextureID>(srvHandle.ptr);
			ImGui::Image(textureID, ImVec2(680, 380));
		}
		
		
		ImGui::End();
	}
}