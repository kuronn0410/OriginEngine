
#include <Windows.h>//GetAsyncKeyState
#include "include/Scene/TitleScene.h"
#include "include/Graphics/Graphics.h"
#include "include/Scene/GameSceneType.h"
#include "include/Scenes/SceneChangeRequest.h"
#include "include/Renderer/Render/Renderer.h"
#include "include/Scene/GameResources.h"
#include "include/Renderer/Mesh/MeshHandle.h"
#include "include/Renderer/Object/RenderObject.h"

namespace Game
{ 
    bool TitleScene::Initialize(Origin::Graphics& graphics)
    {
        //1
        Origin::RenderObject renderObject1;
        renderObject1.mesh = gameResources_->CubeMesh;
        renderObject1.texture = gameResources_->clearTexture;
        renderObject1.transform = {
            { 0.0f, 0.0f, 10.5f },//P
            { 0.0f, 180.0f, -90.0f },//R
            { 0.9f, 16.0f, 1.5f }//S
        };
		sceneObjectManager_.AddObject(renderObject1, 1);
        //object_.SetRenderObject(renderObject1);


        /*--------Cameraの初期化----------*/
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
	    // 仮実装
	    return true;
    }

    void TitleScene::SetCamera(Origin::Renderer& renderer)
    {
		renderer.SetCamera(camera_);
    }

    void TitleScene::Render(Origin::Renderer& renderer)
    {

        renderer.Draw(*sceneObjectManager_.GetObjectById(1));
    }

    void TitleScene::Update()
    {
        if (GetAsyncKeyState(VK_SPACE) & 0x8000)
        {
		    camera_.GetTransform().position.z -= 0.1f;
        }

        // ここに更新処理を書く
        if (GetAsyncKeyState('2') & 0x8000)
        {
            sceneRequest_.RequestChangeScene(GameSceneType::Test);
        }
   
    }
}