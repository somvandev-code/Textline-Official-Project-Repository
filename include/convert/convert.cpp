#include <convert\convert.h>
#include <string>
#include <windows.h>

std::string WideToString(const std::wstring& target)
{
    if (target.empty()) return {};
    const int size = WideCharToMultiByte(CP_UTF8, 0, target.data(), static_cast<int>(target.size()), nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, target.data(), static_cast<int>(target.size()), result.data(), size, nullptr, nullptr);
    return result;
}

std::wstring StringToWide(const std::string& target)
{
    if (target.empty()) return {};
    const int size = MultiByteToWideChar(CP_UTF8, 0, target.data(), static_cast<int>(target.size()), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, target.data(), static_cast<int>(target.size()), result.data(), size);
    return result;
}