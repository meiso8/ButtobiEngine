#pragma once
#include <windows.h>
#include <filesystem>
#include <string>

namespace PathUtility
{
    inline const std::filesystem::path& GetExeDirectoiry() {
        static const std::filesystem::path exeDir = []() {

            wchar_t exePath[MAX_PATH];
            GetModuleFileNameW(nullptr, exePath, MAX_PATH);
            return std::filesystem::path(exePath).parent_path();
            }();
   
        return exeDir;
    }
    inline std::filesystem::path ResolovePath(const std::filesystem::path& relaticePath) {
        return GetExeDirectoiry() / relaticePath;
    }

};

