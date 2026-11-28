#pragma once
#include <filesystem>
namespace Origin
{
    class IProjectPathProvider
    {
    public:
        virtual ~IProjectPathProvider() = default;

        virtual std::filesystem::path GetCurrentProjectRootPath() const = 0;
    };
}