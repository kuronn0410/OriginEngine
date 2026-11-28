#include "Include/Editor.h"
#include "Include/Graphics/Graphics.h"
#include "Include/ImGuiRenderer/ImGuiRenderer.h"
#include "External/imgui/imgui.h"
#include "Include/Window/WindowHandle.h"
#include "Include/GameProject/ProjectManager.h"
#include <Windows.h>
#include <dxgiformat.h>
#include "Include/EditorUI/DesignSupportPanel.h"
/*--- テスト---*/
#include "Include/EditorUI/GameContext.h"
#include <Windows.h>
// 前方宣言
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
	HWND hWnd,
	UINT msg,
	WPARAM wParam,
	LPARAM lParam
);

namespace Origin::Editor
{
	bool Editor::Initialize(
		int numFramesInFlight,
		DXGI_FORMAT rtvFormat,
		//ウィンドウ側
		WindowHandle windowHandle
	)
	{
		projectManager_.Initialize();

		editorPanelManager_.Initialize(
			projectManager_, 
			gameModuleLoader_
		);

		windowHandle_ = windowHandle;
		// ImGuiRendererの初期化
		imguiRenderer_.Initialize(
			graphics_.GetDevice(),
			graphics_.GetCommandQueue(),
			numFramesInFlight,
			rtvFormat,
			windowManager_.GetHwnd(windowHandle_)
		);


		//メッセージハンドラを登録する
		if (!windowManager_.SetMessageHandler(
			windowHandle_,
			[](HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)-> bool
			{
				if (msg == WM_LBUTTONDOWN)
				{
					SetFocus(hwnd);
				}
				ImGui_ImplWin32_WndProcHandler(
					hwnd, msg, wp, lp
				);
				return false;
			}
		))
		{
			imguiRenderer_.Shutdown();
			return false;
		}

		return true;
	}
	void Editor::Update()
	{
		/*---テスト----*/
		//if (GetAsyncKeyState('5') & 0x0001)
		//{
		//	SceneObjectData sceneData;
		//	sceneData = { 
		//		1,
		//		{ 
		//			{ 0.0f, 0.0f, 0.0f },
		//			{ 0.0f, 0.0f, 0.0f },
		//			{ 1.0f, 1.0f, 1.0f } 
		//		}
		//		
		//	};
		//	// Scene保存処理
		//	bool result = SceneSave(sceneData);
		//}

		//if(GetAsyncKeyState('6') & 0x0001)
		//{
		//	// Scene読み込み処理
		//	auto sceneData = SceneLoad();
		//}
		/*-------------*/
		if (!gameModuleLoader_.HasOpenRequest())
		{
			return;
		}

		// GPU待機と、初期化用のコマンド記録開始
		if (!graphics_.BeginCommands())
		{
			OutputDebugStringA("BeginInitializationCommands failed.\n");
			return;
		}

		const bool opened = gameModuleLoader_.ProcessOpenRequest();

		// 新ゲームが登録したメッシュ・テクスチャの転送を実行
		const bool submitted = graphics_.EndCommands();
		//graphics.Present(*swapChainManager.GetContext(gameWindowHandle));
		if (!opened || !submitted)
		{
			OutputDebugStringA("Open Game failed.\n");
		}
	}

	

	void Editor::RenderOffscreen()
	{
		// Game ViewのTextureに描画
		// Scene ViewのTextureに描画
		editorPanelManager_.RenderOffscreen();
	}
	void Editor::Draw()
	{
		imguiRenderer_.BeginFrame(graphics_.GetCommandList(), graphics_.GetSRVHeap());
		editorPanelManager_.Draw();
		imguiRenderer_.Render(*graphics_.GetCommandList());
	}
	void Editor::Shutdown()
	{
		// 1. Windowの入力コールバックを解除
		windowManager_.SetMessageHandler(
			windowHandle_,
			{}
		);

		// 2. ImGuiの終了処理
		imguiRenderer_.Shutdown();
	}
	/*
	 * ゲームの初期化を行う
	 * @param sceneRequest シーン変更リクエスト
	 * @param resourceManager リソースマネージャ
	 */
	void Editor::GameInitialize(SceneChangeRequest& sceneRequest, ResourceManager& resourceManager)
	{
		gameModuleLoader_.SetGameInitialize(sceneRequest, resourceManager);
	}

	void Editor::AddGamePanel(GameContext& gameContext)
	{
		sceneSerializer_.SetProjectPathProvider(&projectManager_);
		if (!sceneManager_)
		{
			sceneManager_ = gameContext.sceneManager;
		}
		editorPanelManager_.AddGamePanel(gameContext, graphics_);
	}

	/*
	* シーンの保存・読み込みを行うためのSceneSerializerを取得する
	*/
	//bool Editor::SceneSave(SceneObjectData sceneData)
	//{
	//	if (!sceneManager_ || !sceneManager_->GetCurrentScene())
	//	{
	//		return false;
	//	}
	//	sceneSerializer_.SetSaveDestination(
	//		projectManager_.GetCurrentProject()->rootPath,
	//		sceneManager_->GetCurrentScene()->GetSceneName()
	//	);
	//	return sceneSerializer_.SaveScene(sceneData);
	//}
	//std::vector<SceneObjectData> Editor::SceneLoad()
	//{
	//	if (!sceneManager_ || !sceneManager_->GetCurrentScene())
	//	{
	//		return std::vector<SceneObjectData>{};
	//	}
	//	sceneSerializer_.SetSaveDestination(
	//		projectManager_.GetCurrentProject()->rootPath,
	//		sceneManager_->GetCurrentScene()->GetSceneName()
	//	);
	//	const auto sceneData = sceneSerializer_.LoadScene();
	//	return sceneData;
	//}
}