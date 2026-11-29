#include "Include/EditorUI/SceneViewPanel.h"
#include "External/imgui/imgui.h"
#include <d3d12.h>
#include <DirectXMath.h>
#include <algorithm>
namespace Origin::Editor
{
	bool SceneViewPanel::Initialize()
	{
		offscreenHandle_ = gameContext_.offscreenRenderTargetManager->CreateOffscreenRenderTarget(680, 380);
		camera_.SetTransform({
			{ 0.0f, 0.0f, -5.0f },
			{ 0.0f, 0.0f, 0.0f }//縦、横
			});

		camera_.SetProjectionSettings({
			60.0f,//fov
			1280.0f / 720.0f,//aspectRatio
			0.1f,//nearPlane
			100.0f//farPlane
			});
		return true;
	}
	void SceneViewPanel::RenderOffscreen()
	{
		// ① HandleからOffscreenRenderTargetを取得
		OffscreenRenderTarget* offscreenRenderTarget = gameContext_.offscreenRenderTargetManager->GetOffscreenRenderTarget(offscreenHandle_);
		// ② nullptrを確認
		if (!offscreenRenderTarget)
		{
			return;
		}
		if(isEditing_)
		{
			Update();
		}
		// ③ graphics_.BeginOffscreenRender()
		graphics_.BeginOffscreenRender(*offscreenRenderTarget);
		//gameContext_.renderer->BeginFrame(graphics_.GetCommandList(), graphics_.GetSRVHeap());
		gameContext_.renderer->SetCamera(camera_);
		gameContext_.sceneManager->Render(*gameContext_.renderer);
		// ④ graphics_.EndOffscreenRender()
		graphics_.EndOffscreenRender(*offscreenRenderTarget);
	}

	void SceneViewPanel::Update()
	{
		// ここに更新処理を書く
		/*----Cameraの更新------*/
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
		{
			camera_.GetTransform().rotation.y += 0.3f;
		}

		if (GetAsyncKeyState(VK_LEFT) & 0x8000)
		{
			camera_.GetTransform().rotation.y -= 0.3f;
		}

		if (GetAsyncKeyState(VK_UP) & 0x8000)
		{
			camera_.GetTransform().position.y += 0.03f;
		}

		if (GetAsyncKeyState(VK_DOWN) & 0x8000)
		{
			camera_.GetTransform().position.y -= 0.03f;
		}

		if (GetAsyncKeyState(VK_SPACE) & 0x8000)
		{
			camera_.GetTransform().rotation.x += 0.4f;
		}
		if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
		{
			camera_.GetTransform().rotation.x -= 0.4f;
		}
		//移動
		if (GetAsyncKeyState('W') & 0x8000)
		{
			camera_.GetTransform().position.z += 0.1f;
		}
		if (GetAsyncKeyState('S') & 0x8000)
		{
			camera_.GetTransform().position.z -= 0.1f;
		}
		if (GetAsyncKeyState('A') & 0x8000)
		{
			camera_.GetTransform().position.x -= 0.1f;
		}
		if (GetAsyncKeyState('D') & 0x8000)
		{
			camera_.GetTransform().position.x += 0.1f;
		}

	}
	void SceneViewPanel::Draw()
	{
		ImGui::Begin("Scene View");
		if (ImGui::Button("Edit"))
		{
			isEditing_ = true;
		}

		ImGui::SameLine();

		if (ImGui::Button("Pause"))
		{
			isEditing_ = false;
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