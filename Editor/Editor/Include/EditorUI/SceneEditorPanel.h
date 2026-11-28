#pragma once
#include "Include/EditorUI/IEditorPanel.h"
#include "Include/EditorUI/GameContext.h"
#include <optional>
#include <cstdint>
namespace Origin::Editor
{
    class SceneEditorPanel :
        public IEditorPanel
    {
    public:
        SceneEditorPanel(GameContext& gameContext) :
            gameContext_(gameContext)
        {
        };

        bool Initialize() override;
        void Draw() override;
    private:
        std::optional<uint32_t> selectedObjectId_;
        std::optional<SceneObjectData> editingSceneObjectData_;
        Scene* selectedScene_ = nullptr; // シーン切り替え検出用（非所有）
        GameContext& gameContext_;
    };
}