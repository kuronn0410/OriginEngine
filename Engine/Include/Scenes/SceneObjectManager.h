#pragma once
#include "include/Renderer/Object/Object.h"
#include "include/SceneEditing/SceneObjectData.h"
#include "include/Scenes/SceneObjectEntry.h"
#include <vector>

namespace Origin
{
	class SceneObjectManager
	{
	public:
		bool AddObject(const RenderObject& renderObject, const uint32_t id);
		Object* GetObjectById(const uint32_t id);
		RenderObject& GetRenderObjectById(const uint32_t id);
		bool SetSceneObjectData(const SceneObjectData& data);
		std::vector<SceneObjectData> GetAllSceneObjectData() const { return sceneObjectData_; }	
	private:
		Transform GetTransformById(const uint32_t id);
		bool CheckObjectExists(const uint32_t id);
	 std::vector<SceneObjectEntry> sceneObjects_;
	 std::vector<SceneObjectData> sceneObjectData_;
	};
}