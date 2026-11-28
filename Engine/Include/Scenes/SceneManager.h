#pragma once
#include "include/Scenes/Scene.h"
#include "include/Graphics/Graphics.h"
#include "Include/SceneEditing/SceneSerializer.h"
#include <memory>
namespace Origin
{
	class Renderer;
}


namespace Origin
{
	class SceneManager
	{
	public:
		SceneManager(Graphics& graphics, SceneSerializer& sceneSerializer) :
			graphics_(graphics),
			sceneSerializer_(sceneSerializer)
		{
		}
		void Update();
		void ChangeScene(std::unique_ptr<Scene> scene);
		void SetSceneCamera(Renderer& renderer);
		void Render(Renderer& renderer);
		void ClearScene(){currentScene_.reset();}
		Scene* GetCurrentScene() { return currentScene_.get(); }
		// 現在のSceneの状態をJSONに保存
		bool SaveCurrentScene();
		bool SaveUpdatedSceneObjectData(const SceneObjectData& data);
		// JSONを読み込み、現在のSceneに反映
		bool ReloadCurrentSceneData();
	private:
		std::unique_ptr<Scene> currentScene_;
		Graphics& graphics_;
		SceneSerializer& sceneSerializer_;
	};
}