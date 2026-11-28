#include <Windows.h>
#include "Include/Graphics/Graphics.h"
#include "Include/Window/Window.h"
/*--シーン編集--*/
#include "Include/Scenes/SceneManager.h"
#include "include/Scenes/SceneChangeRequest.h"
#include "include/SceneEditing/SceneSerializer.h"
/*--レンダラー--*/
#include "include/Renderer/Render/Renderer.h"
#include "include/Renderer/Render/ShaderCompiler.h"
#include "include/Graphics/Color.h"
//#include "GameMain.h"
#include "Include/Renderer/Resource/ResourceManager.h"
/*--Window・SwapChain---*/
#include "Include/Window/WindowManager.h"
#include "Include/Window/WindowDesc.h"
#include "Include/Window/WindowHandle.h"
#include "Include/Graphics/SwapChainManager.h"
/*--OffscreenRenderTarget---*/
#include "Include/Graphics/OffscreenRenderTargetManager.h"
#include "Include/EditorUI/GameContext.h"
#include "Include/Editor.h"
#include <sal.h>
/*----テスト----*/
#include "include/SceneEditing/SceneSerializer.h"


int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nCmdShow
)
{

	Origin::WindowManager windowManager;
	Origin::WindowHandle mainEditorWindowHandle
		= windowManager.Create(hInstance, Origin::WindowDesc{ L"Editor Window", CW_USEDEFAULT, CW_USEDEFAULT,1600, 940, true, {} });
    Origin::WindowHandle editorWindowHandle
		= windowManager.Create(hInstance, Origin::WindowDesc{ L"Editor Window", 20, 20,1560, 860, false, mainEditorWindowHandle });

    Origin::Graphics graphics;
    if (!graphics.Initialize())
    {
        return -1;
    }

	Origin::OffscreenRenderTargetManager offscreenRenderTargetManager(
        *graphics.GetDescriptorAllocator(),
        *graphics.GetDevice()
    );
    Origin::SwapChainManager swapChainManager(
		*graphics.GetFactory(),
		*graphics.GetDevice(),
		*graphics.GetCommandQueue()
	);

    if (!swapChainManager.Create(mainEditorWindowHandle, windowManager.GetHwnd(mainEditorWindowHandle)))
    {
        return -1;
    }
    if (!swapChainManager.Create(editorWindowHandle, windowManager.GetHwnd(editorWindowHandle)))
    {
        return -1;
    }    

   

    Origin::SceneSerializer sceneSerializer;

    Origin::Editor::Editor editor(graphics, windowManager, sceneSerializer);
    if(!editor.Initialize(
		swapChainManager.GetBufferCount(editorWindowHandle),
        swapChainManager.GetRTVFormat(editorWindowHandle),
        editorWindowHandle
    ))
    {
        return -1;
    }

    if (!graphics.BeginCommands())
    {
        return -1;
    }

    Origin::ShaderCompiler shaderCompiler;
	if (!shaderCompiler.Initialize())
	{
		return -1;
	}
	Origin::Renderer renderer;
    if (!renderer.Initialize(shaderCompiler, *graphics.GetDevice()))
    {
		return -1;
    }
    
    

    Origin::ResourceManager resourceManager(
        *graphics.GetDevice(),
		*graphics.GetCommandList(),
		*graphics.GetDescriptorAllocator()
    );

    Origin::SceneManager sceneManager(graphics, sceneSerializer);
    Origin::Editor::GameContext gameContext;

    gameContext.renderer = &renderer;
    gameContext.sceneManager = &sceneManager;
    gameContext.offscreenRenderTargetManager = &offscreenRenderTargetManager;
	editor.AddGamePanel(gameContext);

    Origin::SceneChangeRequest sceneRequest(sceneManager);

	editor.GameInitialize(sceneRequest, resourceManager);

    renderer.SetResourceManager(resourceManager);

    if (!graphics.EndCommands())
    {
        return -1;
    }
	// メッセージループ用
    MSG msg = {};

    while (!windowManager.IsExitRequested())
    {

        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                break;
            }

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        // ② WindowManagerのイベントを処理
        windowManager.ProcessEvents();

        // ③ 終了要求の確認
        if (windowManager.IsExitRequested())
        {
            break;
        }

        if (windowManager.Exists(mainEditorWindowHandle))
        {
            sceneManager.Update();
            graphics.BeginCommands();
            graphics.BeginWindowRender(Color(0.65f, 0.65f, 0.65f, 1.0f), windowManager.GetHwnd(mainEditorWindowHandle), *swapChainManager.GetContext(mainEditorWindowHandle));
            renderer.BeginFrame(graphics.GetCommandList(), graphics.GetSRVHeap());
            graphics.EndWindowRender(*swapChainManager.GetContext(mainEditorWindowHandle));
			graphics.EndCommands();
            graphics.Present(*swapChainManager.GetContext(mainEditorWindowHandle));
            
        }
        if (windowManager.IsExitRequested())
        {
            break;
        }

        // 前フレームのボタン操作を、描画開始前に処理する
        editor.Update();

        if (windowManager.Exists(editorWindowHandle))
        {
            graphics.BeginCommands();
			editor.RenderOffscreen();
            graphics.BeginWindowRender(Color(1.0f, 0.0f, 0.0f, 1.0f), windowManager.GetHwnd(editorWindowHandle), *swapChainManager.GetContext(editorWindowHandle));
            editor.Draw();
            graphics.EndWindowRender(*swapChainManager.GetContext(editorWindowHandle));
			graphics.EndCommands();
            graphics.Present(*swapChainManager.GetContext(editorWindowHandle));
        }
    }
   

    windowManager.DestroyAll();

    return 0;
}