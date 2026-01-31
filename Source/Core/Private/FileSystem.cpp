#include "FileSystem.hpp"

#if defined(SHADERM_PLATFORM_WINDOWS)
    #include "windows.h" // IWYU pragma: keep
#elif defined(SHADERM_PLATFORM_MACOS)
    #include "mach-o/dyld.h"
#elif defined(SHADERM_PLATFORM_LINUX)
    #include "unistd.h"
#endif

namespace shaderm
{

    std::filesystem::path FileSystem::GetExecutableDir()
    {
#if defined(SHADERM_PLATFORM_WINDOWS)
        wchar_t buffer[MAX_PATH];
        GetModuleFileNameW(nullptr, buffer, MAX_PATH);
        return std::filesystem::path(buffer).parent_path();
#elif defined(SHADERM_PLATFORM_MACOS)
        char buffer[4096];
        uint32_t size = sizeof(buffer);
        _NSGetExecutablePath(buffer, &size);
        return std::filesystem::path(buffer).parent_path();
#elif defined(SHADERM_PLATFORM_LINUX)
        char buffer[4096];
        ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer));
        return std::filesystem::path(std::string(buffer, len)).parent_path();
#else
        static_assert(false && "Invalid platform");
#endif
    }

} // namespace shaderm