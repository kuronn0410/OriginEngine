#include "include/Scenes/SceneManager.h"
#include <memory>
#include <utility>
#include "include/Scenes/Scene.h"
#include "include/Scenes/SceneObjectManager.h"

namespace Origin
{
    void SceneManager::ChangeScene(std::unique_ptr<Scene> scene)
    {
        currentScene_ = std::move(scene);
        currentScene_->Initialize(graphics_);
		sceneSerializer_.SetCurrentScene(currentScene_->GetSceneName());
        SaveCurrentScene();
        ReloadCurrentSceneData();

    }

    void SceneManager::Update()
    {
        if (currentScene_)
        {
            currentScene_->Update();
        }
    }

    void SceneManager::SetSceneCamera(Renderer& renderer)
    {
        if (currentScene_)
        {
            currentScene_->SetCamera(renderer);
        }
    }

    void SceneManager::Render(Renderer& renderer)
    {
        if (currentScene_)
        {
            currentScene_->Render(renderer);
        }
    }
    //現在のSceneの状態をJSONに保存既にあるIDは保存しない
    bool SceneManager::SaveCurrentScene()
    {
        std::vector<SceneObjectData> sceneObjectData;
        if(currentScene_)
        {
             sceneObjectData = currentScene_->GetSceneObjectManager()->GetAllSceneObjectData();
        }
       
       for(const auto& data : sceneObjectData)
       {
            if (!sceneSerializer_.SaveUnregisteredObjects(data))
            {
                continue;
            }
       }
        return true;
    }
    bool SceneManager::SaveUpdatedSceneObjectData(const SceneObjectData& data)
    {
		if (!currentScene_)
		{
			return false;
		}
		if (!currentScene_->GetSceneObjectManager()->SetSceneObjectData(data))
		{
			return false;
		}
		if (!sceneSerializer_.SaveScene(data))
		{
			return false;
		}
		return true;
    }
    // JSONを読み込み、現在のSceneに反映
    bool SceneManager::ReloadCurrentSceneData()
    {
        if (!currentScene_)
        {
            return false;
        }
        std::vector<SceneObjectData> sceneObjectData = sceneSerializer_.LoadScene();
        for(const auto& data : sceneObjectData)
        {
            if (!currentScene_->GetSceneObjectManager()->SetSceneObjectData(data))
            {
                return false;
            }
        }
        return false;
    }

}