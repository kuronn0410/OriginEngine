#include "Include/EditorUI/SceneEditorPanel.h"
#include "Include/SceneEditing/SceneObjectData.h"
#include "Include/Scenes/SceneObjectManager.h"
#include "Include/Scenes/SceneManager.h"
#include "External/imgui/imgui.h"
namespace Origin::Editor
{
	bool SceneEditorPanel::Initialize()
	{
		return true;
	}

    void SceneEditorPanel::Draw()
    {
        ImGui::Begin("Scene Editor");

        // 現在のSceneを取得
        Scene* scene = gameContext_.sceneManager->GetCurrentScene();

        // Scene切り替え時は選択状態を解除
        if (selectedScene_ != scene)
        {
            selectedScene_ = scene;
            selectedObjectId_.reset();
            editingSceneObjectData_.reset();
        }

        if (!scene)
        {
            ImGui::TextDisabled("No Scene");
            ImGui::End();
            return;
        }

        SceneObjectManager* sceneObjectManager =
            scene->GetSceneObjectManager();

        if (!sceneObjectManager)
        {
            ImGui::End();
            return;
        }

        std::vector<SceneObjectData> sceneObjectDatas =
            sceneObjectManager->GetAllSceneObjectData();

        // ===================Hierarchy=======================
        ImGui::Text("Hierarchy");
        ImGui::Separator();

        for (const auto& sceneObjectData : sceneObjectDatas)
        {
            const bool isSelected =
                selectedObjectId_ == sceneObjectData.id;

            std::string label =
                "Object: " + std::to_string(sceneObjectData.id);

            if (ImGui::Selectable(label.c_str(), isSelected))
            {
                selectedObjectId_ = sceneObjectData.id;
                editingSceneObjectData_ = sceneObjectData;
            }
        }

        // ==================================================
        

        // ==================Inspector========================

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Text("Inspector");

        if (editingSceneObjectData_.has_value())
        {
            // 対象Objectが現在のSceneに存在するか確認
            bool objectExists = false;

            for (const auto& sceneObjectData : sceneObjectDatas)
            {
                if (sceneObjectData.id == editingSceneObjectData_->id)
                {
                    objectExists = true;
                    break;
                }
            }

            if (!objectExists)
            {
                selectedObjectId_.reset();
                editingSceneObjectData_.reset();
            }
            else
            {
                SceneObjectData& data = editingSceneObjectData_.value();
                Transform& transform = data.transform;

                ImGui::Text("Object ID: %u", data.id);

                ImGui::Spacing();

                // Position
                ImGui::DragFloat3(
                    "Position",
                    &transform.position.x,
                    0.1f
                );

                const bool positionFinished =
                    ImGui::IsItemDeactivatedAfterEdit();

                // Rotation
                ImGui::DragFloat3(
                    "Rotation",
                    &transform.rotation.x,
                    0.1f
                );

                const bool rotationFinished =
                    ImGui::IsItemDeactivatedAfterEdit();

                // Scale
                ImGui::DragFloat3(
                    "Scale",
                    &transform.scale.x,
                    0.1f
                );

                const bool scaleFinished =
                    ImGui::IsItemDeactivatedAfterEdit();

                // 操作終了時に実際のObjectへ反映
                if (positionFinished ||
                    rotationFinished ||
                    scaleFinished)
                {
                  
                  gameContext_.sceneManager->SaveUpdatedSceneObjectData(data);
                }
            }
         // ==================================================
        }
        else
        {
            ImGui::TextDisabled("No Object Selected");
        }

        ImGui::End();
    }
}
