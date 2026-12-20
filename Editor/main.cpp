#include <Windows.h>
#include <filesystem>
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
#include "include/Renderer/Render/GraphicsPipeline.h"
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
/*---計測---*/
#include "Include/Time/FrameTimer.h"
#include "Include/Performance/PerformanceGlobals.h"
#include "Include/Time/GPUTimer.h"
#include <iostream>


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
    std::cout << std::filesystem::current_path() << std::endl;
    bool found = std::filesystem::exists(
        L"Engine/Shader/BasicVS.hlsl"
    );

    //auto vertexShader =
    //    shaderCompiler.CompileFromFile(
    //        L"Engine/Shader/BasicVS.hlsl",
    //        L"vs_6_0"
    //    );
    auto vertexShader =
        shaderCompiler.CompileFromFile(
            L"Engine/Shader/WorldNormalVS/WorldNormalVS.hlsl",
            L"vs_6_0"
        );
	//通常のピクセルシェーダー
    //auto pixelShader =
    //    shaderCompiler.CompileFromFile(
    //        L"Engine/Shader/BasicPS.hlsl",
    //        L"ps_6_0"
    //    );
    
	//赤色で塗りつぶすピクセルシェーダー
    //auto pixelShader =
    //    shaderCompiler.CompileFromFile(
    //        L"Engine/Shader/SolidColorPS/SolidColorPS.hlsl",
    //        L"ps_6_0"
    //    );
    //auto pixelShader =
    //    shaderCompiler.CompileFromFile(
    //        L"Engine/Shader/UVVisualizationPS/UVVisualizationPS.hlsl",
    //        L"ps_6_0"
    //    );

     //auto pixelShader =
     //   shaderCompiler.CompileFromFile(
     //       L"Engine/Shader/NormalVisualizationPS/NormalVisualizationPS.hlsl",
     //       L"ps_6_0"
     //   );
     auto pixelShader =
         shaderCompiler.CompileFromFile(
             L"Engine/Shader/LambertPS/LambertTexturePS.hlsl",
             L"ps_6_0"
         );
    if (!vertexShader || !pixelShader)
    {
        return -1;
    }
    Origin::GraphicsPipeline graphicsPipeline;
    if (!graphicsPipeline.Initialize(*graphics.GetDevice(), *vertexShader.Get(), *pixelShader.Get()))
    {
        return -1;
    }

	Origin::Renderer renderer;
	
    if (!renderer.Initialize(*graphics.GetDevice()))
    {
		return -1;
    }
    renderer.SetGraphicsPipeline(graphicsPipeline);

    
    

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

	Origin::GPUTimer gpuTimer;
	gpuTimer.Initialize(
		graphics.GetDevice(),
		graphics.GetCommandList(),
		graphics.GetCommandQueue()
	);
	Origin::g_PerformanceMonitor.AddGPUTimeData("Editor");
	Origin::FrameTimer frameTimer;
    frameTimer.Start();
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
            // GPU計測開始
            gpuTimer.Start();
			editor.RenderOffscreen();
            graphics.BeginWindowRender(Color(1.0f, 0.0f, 0.0f, 1.0f), windowManager.GetHwnd(editorWindowHandle), *swapChainManager.GetContext(editorWindowHandle));
            editor.Draw();
            graphics.EndWindowRender(*swapChainManager.GetContext(editorWindowHandle));
			
            // GPU計測終了
            gpuTimer.Stop();
            // 計測結果の転送命令を記録
            gpuTimer.Resolve();
            // GPUで命令を実行・完了待機
            if (graphics.EndCommands())
            {
                // GPUの計測結果を取得
                const float gpuTimeMs = gpuTimer.GetElapsedMs();
                Origin::g_PerformanceMonitor.RegisterGPUTimeData("Editor", gpuTimeMs);
                graphics.Present(*swapChainManager.GetContext(editorWindowHandle));
            }
        }
		frameTimer.Update();
		Origin::g_PerformanceMonitor.RegisterFrameTime(frameTimer.GetFrameTimeMs());
    }
   

    windowManager.DestroyAll();

    return 0;
}