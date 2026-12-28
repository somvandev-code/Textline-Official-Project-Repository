#pragma once
#include <string>

bool Save(const wchar_t* path, const std::wstring& text);
bool Load(const wchar_t* path, std::wstring& text);