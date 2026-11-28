#include "include/Scenes/SceneObjectManager.h"
#include "include/Renderer/Object/Object.h"
#include "include/Renderer/Object/RenderObject.h"
#include "include/Renderer/Object/Transform.h"
#include "include/SceneEditing/SceneObjectData.h"
#include "include/Scenes/SceneObjectEntry.h"
#include <memory>
#include <vector>

namespace Origin
{
	/// <summary>
	/// オブジェクトをシーンから受け取ったRenderObjectから生成して、
	/// IDと結び付けて保持する
	/// </summary>
	/// <returns></returns>
	bool SceneObjectManager::AddObject(const RenderObject& renderObject, const uint32_t id)
	{
		if (CheckObjectExists(id))
		{
			return false;
		}
		SceneObjectEntry entry;
		entry.id = id;
		entry.object = std::make_unique<Object>();
		entry.object->SetRenderObject(renderObject);
		const Transform transform = entry.object->GetTransform();
		sceneObjects_.push_back(std::move(entry));
		sceneObjectData_.push_back({id, transform});
		return true;
	}

	bool SceneObjectManager::CheckObjectExists(const uint32_t id)
	{
		for (const auto& data : sceneObjectData_)
		{
			if (data.id == id)
			{
				return true;
			}
		}
		return false;
	}
	/// <summary>
	/// IDでオブジェクトを取得する
	/// </summary>
	/// <returns></returns>
	Object* SceneObjectManager::GetObjectById(const uint32_t id)
	{
		for (size_t i = 0; i < sceneObjects_.size(); ++i)
		{
			if (sceneObjects_[i].id == id)
			{
				return sceneObjects_[i].object.get();
			}
		}
		return nullptr;
	}
	bool SceneObjectManager::SetSceneObjectData(const SceneObjectData& data)
	{
		if (!CheckObjectExists(data.id))
		{
			return false;
		}
		for (auto& objData : sceneObjectData_)
		{
			if (objData.id == data.id)
			{
				GetRenderObjectById(data.id).transform = data.transform;
				objData.transform = data.transform;
				return true;
			}
		}
		return false;
	}

	Transform SceneObjectManager::GetTransformById(const uint32_t id)
	{
		for (const auto& data : sceneObjectData_)
		{
			if (data.id == id)
			{
				return data.transform;
			}
		}
		return Transform{};
	}

	RenderObject& SceneObjectManager::GetRenderObjectById(const uint32_t id)
	{
		for (const auto& data : sceneObjects_)
		{
			if (data.id == id)
			{
				return data.object->GetRenderObject();
			}
		}
	}
}