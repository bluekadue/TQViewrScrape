// dllmain.cpp : Definiuje punkt wejścia dla aplikacji DLL.
#include "pch.h"
#include "scraper.h"
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

const std::wstring username = [] {
    const DWORD requiredSize = GetEnvironmentVariableW(L"USERPROFILE", nullptr, 0);
    if (requiredSize == 0) {
        return std::wstring{};
    }

    std::wstring value(requiredSize, L'\0');
    const DWORD copiedSize = GetEnvironmentVariableW(L"USERPROFILE", value.data(), requiredSize);
    if (copiedSize == 0 || copiedSize >= requiredSize) {
        return std::wstring{};
    }

    value.resize(copiedSize);
    return value;
}();

bool CopySelectedFiles(const std::vector<std::wstring>& files,
    const std::wstring& destFolder) {
    for (const auto& from : files) {
        size_t slash = from.find_last_of(L"\\/");
        std::wstring name = from.substr(slash == std::wstring::npos ? 0 : slash + 1);
        std::wstring to = destFolder + L"\\" + name;
        if (!CopyFileW(from.c_str(), to.c_str(), FALSE)) {
            std::wcerr << L"Could not copy " << from << L" (error " << GetLastError() << L")\n";
            return false;
        }
    }
    return true;
}

int main() {
    std::vector<std::wstring> files = {
        L"C:\\A\\one.txt",
        L"D:\\B\\two.txt"
    };

    if (username.empty()) {
        std::wcerr << L"Could not determine the current user's profile path.\n";
        return 1;
    }

    const std::filesystem::path destination = std::filesystem::path(username) / L"Music" / L"Scraper";
    std::error_code error;
    std::filesystem::create_directories(destination, error);
    if (error) {
        std::wcerr << L"Could not create destination directory (error " << error.value() << L").\n";
        return 1;
    }

    return CopySelectedFiles(files, destination.wstring()) ? 0 : 1;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}
