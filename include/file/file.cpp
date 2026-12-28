#include <file\file.h>
#include <string>
#include <windows.h>
#include <convert\convert.h>

bool Save(const wchar_t* path, const std::wstring& text)
{
    HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    std::string result = WideToString(text);
    DWORD bytes = 0;
    BOOL answer = WriteFile(file, result.data(), static_cast<DWORD>(result.size()), &bytes, nullptr) && (bytes == result.size());
    CloseHandle(file);
    return answer != FALSE;
}

bool Load(const wchar_t* path, std::wstring& text)
{
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(file, &fileSize)) { CloseHandle(file); return false; }
    if (fileSize.QuadPart == 0) { CloseHandle(file); text.clear(); return false; }
    std::string result(static_cast<size_t>(fileSize.QuadPart), '\0');
    DWORD bytes = 0;
    BOOL answer = ReadFile(file, result.data(), static_cast<DWORD>(result.size()), &bytes, nullptr);
    CloseHandle(file);
    if (!answer) return false;
    result.resize(bytes);
    text = StringToWide(result);
    return true;
}