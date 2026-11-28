#pragma once
#include <string>
#include <vector>
#include <filesystem>
#include "include/SceneEditing/SceneObjectData.h"
#include "include/SceneEditing/IProjectPathProvider.h"
#include "Include/Scenes/Scene.h"
namespace Origin
{
	/// <summary>
	/// 保存・読み込み
	/// プロジェクトのパスを設定して指定のフォルダへのシーンの保存・
	/// 指定のフォルダからの読み込みを行う
	/// </summary>
	class SceneSerializer
	{
	public:
		//現在のプロジェクトのパスを設定して、保持してるデータをリセットする
		void SetCurrentScene(const std::string& sceneName)
		{
			currentSceneName_ = sceneName;
		}
		void SetProjectPathProvider(IProjectPathProvider* provider)
		{
			projectPathProvider_ = provider;
		}

		//保存されてない場合は新規保存する、既にある場合は上書き保存する
		bool SaveScene(SceneObjectData sceneData);
		//Jsonファイルに保存されていないオブジェクトを保存する
		bool SaveUnregisteredObjects(SceneObjectData sceneData);
		//指定のシーンを読み込みシーンの状態を復元する
		std::vector<SceneObjectData> LoadScene();
	private:
		bool SaveSceneInternal();
		bool SearchSceneFile();
		bool CreateSceneJSONFile();
		std::filesystem::path currentSceneName_ = "";//現在のシーンの名前
		IProjectPathProvider* projectPathProvider_ = nullptr;
	};
}