#pragma once
#include "include/Renderer/Object/Object.h"
#include <memory>

namespace Origin
{
    struct SceneObjectEntry
    {
        uint32_t id;
        std::unique_ptr<Object> object;
    };
}