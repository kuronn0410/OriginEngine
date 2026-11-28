#include "Include/SceneEditing/SceneSerializer.h"
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace Origin
{
	//保存されてない場合は新規保存する、既にある場合は上書き保存する
	bool SceneSerializer::SaveScene(SceneObjectData sceneData)
	{
		namespace fs = std::filesystem;
		if (!projectPathProvider_)
		{
			return false;
		}
		
		fs::path directory = projectPathProvider_->GetCurrentProjectRootPath()/ "Game/Include/Scene";

		fs::path jsonPath =
			directory / (currentSceneName_.string() + ".json");

		json data;

		if (fs::exists(jsonPath))
		{
			// ifstreamで既存JSONを読み込む
			std::ifstream ifs(jsonPath);
			if (ifs)
			{
				try
				{
					data = json::parse(ifs);
				}
				catch (const json::exception& e)
				{
					return false;
				}
			}
		}
		else
		{
			data["sceneObjectData"] = json::object();
		}
		//ofstreamでファイルを開くと、通常は元の内容が消えるため、先に読み込んでから書き込む必要がある
		std::ofstream ofs(
			jsonPath
		);

		if (!ofs)
		{
			return false;
		}
		//data["currentProjectPath"] = pathText;
		const std::string id = std::to_string(sceneData.id);
		data["sceneObjectData"][id]["position"] = {
			sceneData.transform.position.x,
			sceneData.transform.position.y,
			sceneData.transform.position.z
		};
			
		data["sceneObjectData"][id]["rotation"] = {
			sceneData.transform.rotation.x, 
			sceneData.transform.rotation.y, 
			sceneData.transform.rotation.z
		};
		data["sceneObjectData"][id]["scale"] = {
			sceneData.transform.scale.x, 
			sceneData.transform.scale.y, 
			sceneData.transform.scale.z
		};

		ofs << data.dump(4);

		return static_cast<bool>(ofs);

	}



	bool SceneSerializer::SaveUnregisteredObjects(SceneObjectData sceneData)
	{
		namespace fs = std::filesystem;
		if (!projectPathProvider_)
		{
			return false;
		}

		fs::path directory = projectPathProvider_->GetCurrentProjectRootPath() / "Game/Include/Scene";
		fs::path jsonPath =
			directory / (currentSceneName_.string() + ".json");

		json data;

		if (fs::exists(jsonPath))
		{
			// ifstreamで既存JSONを読み込む
			std::ifstream ifs(jsonPath);
			if (ifs)
			{
				try
				{
					data = json::parse(ifs);
				}
				catch (const json::exception& e)
				{
					return false;
				}
			}
		}
		else
		{
			data["sceneObjectData"] = json::object();
		}
		// IDを文字列に変換
		const std::string id = std::to_string(sceneData.id);

		// 既存IDが存在する場合は保存しない
		if (data["sceneObjectData"].contains(id))
		{
			return false;
		}

		//ofstreamでファイルを開くと、通常は元の内容が消えるため、先に読み込んでから書き込む必要がある
		std::ofstream ofs(
			jsonPath
		);

		if (!ofs)
		{
			return false;
		}
		data["sceneObjectData"][id]["position"] = {
			sceneData.transform.position.x,
			sceneData.transform.position.y,
			sceneData.transform.position.z
		};

		data["sceneObjectData"][id]["rotation"] = {
			sceneData.transform.rotation.x,
			sceneData.transform.rotation.y,
			sceneData.transform.rotation.z
		};
		data["sceneObjectData"][id]["scale"] = {
			sceneData.transform.scale.x,
			sceneData.transform.scale.y,
			sceneData.transform.scale.z
		};

		ofs << data.dump(4);

		return static_cast<bool>(ofs);
	}
	//指定のシーンを読み込みシーンの状態を復元する
	std::vector<SceneObjectData> SceneSerializer::LoadScene()
	{
		std::vector <SceneObjectData> sceneData;
		namespace fs = std::filesystem;
		if (!projectPathProvider_)
		{
			return std::vector<SceneObjectData>{};
		}

		fs::path directory = projectPathProvider_->GetCurrentProjectRootPath() / "Game/Include/Scene";
		if(!SearchSceneFile())
		{
			return std::vector<SceneObjectData>{};
		}
		std::ifstream ifs(directory / (currentSceneName_.string() + ".json"));//JSONファイルを開く
		if (!ifs)
		{
			return std::vector<SceneObjectData>{};
		}
		try
		{
			json data = json::parse(ifs);
			// ⑤ sceneObjectDataキーが存在するか確認
			if (!data.contains("sceneObjectData") ||
				!data["sceneObjectData"].is_object())
			{
				return std::vector<SceneObjectData>{};
			}
			const auto& objects = data.at("sceneObjectData");

			for (const auto& [id, objectData] : objects.items())
			{
				SceneObjectData sceneObject{};
				sceneObject.id = static_cast<uint32_t>(std::stoul(id));
				const auto& position = objectData.at("position");
				sceneObject.transform.position.x = position.at(0).get<float>();
				sceneObject.transform.position.y = position.at(1).get<float>();
				sceneObject.transform.position.z = position.at(2).get<float>();
				const auto& rotation = objectData.at("rotation");
				sceneObject.transform.rotation.x = rotation.at(0).get<float>();
				sceneObject.transform.rotation.y = rotation.at(1).get<float>();
				sceneObject.transform.rotation.z = rotation.at(2).get<float>();
				const auto& scale = objectData.at("scale");
				sceneObject.transform.scale.x = scale.at(0).get<float>();
				sceneObject.transform.scale.y = scale.at(1).get<float>();
				sceneObject.transform.scale.z = scale.at(2).get<float>();

				sceneData.push_back(sceneObject);
			}
			
		}
		catch (const json::exception& e)
		{
			return std::vector<SceneObjectData>{};
		}
		catch (const std::invalid_argument& e)
		{
			return {};
		}
		catch (const std::out_of_range& e)
		{
			return {};
		}
		return sceneData;
	}
	bool SceneSerializer::SearchSceneFile()
	{
		namespace fs = std::filesystem;
		if (!projectPathProvider_)
		{
			return false;
		}

		fs::path directory = projectPathProvider_->GetCurrentProjectRootPath() / "Game/Include/Scene";
		fs::path jsonPath =
			directory / (currentSceneName_.string() + ".json");

		if (!fs::exists(jsonPath))
		{
			return false;
		}
	
		return true;
	}
	//シーンのJSONファイルを生成する・
	bool SceneSerializer::CreateSceneJSONFile()
	{
		namespace fs = std::filesystem;
		if (!projectPathProvider_)
		{
			return false;
		}
		fs::path directory = projectPathProvider_->GetCurrentProjectRootPath() / "Game/Include/Scene";
		fs::create_directories(directory);
		fs::path jsonPath =
			directory / (currentSceneName_.string() + ".json");
		std::ofstream ofs(
			jsonPath
		);

		if (!ofs)
		{
			return false;
		}
		return true;
	}
}