#pragma once
#include "include/Scenes/Scene.h"
#include "include/Renderer/Object/Object.h"
#include "include/Renderer/Camera/Camera.h"
#include "include/Scene/GameResources.h"
#include "include/Scenes/SceneObjectManager.h"
namespace Origin
{
    class SceneChangeRequest;
    class Renderer;
    class Graphics;
}



namespace Game
{
    class TitleScene : public Origin::Scene
    {
    public:
        TitleScene(Origin::SceneChangeRequest& sceneRequest, GameResources* gameResources) :
            Scene(sceneRequest),
            gameResources_(gameResources)
        {
        }
        bool Initialize(Origin::Graphics& graphics);
		void  SetCamera(Origin::Renderer& renderer) override;
        void Update() override;
        void Render(Origin::Renderer& renderer) override;
        std::string GetSceneName() const override {
            return sceneName_;
        }
        Origin::SceneObjectManager* GetSceneObjectManager() override
        {
            return &sceneObjectManager_;
        }
    private:
		Origin::SceneObjectManager sceneObjectManager_;
        Origin::Camera camera_;
        GameResources* gameResources_ = nullptr;
		std::string sceneName_ = "TitleScene";
    };
}