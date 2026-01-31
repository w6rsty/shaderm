#pragma once

#include <filesystem>

namespace shaderm
{

    struct FileSystem
    {
        static std::filesystem::path GetExecutableDir();
    };

} // namespace shaderm
