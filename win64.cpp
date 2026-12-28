#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <vector>

std::vector<std::wstring> saveSlots(10, L"");
std::wstring lastUnsavedText = L"";
std::wstring lastText = L"";
int save = 1;
int load = 1;

std::wstring GetTextFromEdit(HWND hwnd)
{
    const int textLength = GetWindowTextLengthW(hwnd);
    if (textLength <= 0) return {};

    std::wstring result(static_cast<size_t>(textLength), L'\0');
    GetWindowTextW(hwnd, result.data(), textLength + 1);
    result.resize(static_cast<size_t>(textLength));
    return result;
}

LRESULT CALLBACK Process(HWND hwnd, UINT smg, WPARAM wParam, LPARAM lParam)
{
    switch (smg)
    {
        case WM_CREATE:
        {
            CreateWindowExW(
                WS_EX_CLIENTEDGE, L"EDIT",
                L"",
                WS_CHILD |  WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                20, 20,
                150, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1001)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"STATIC",
                L"Введите Текст!",
                WS_VISIBLE | WS_CHILD | SS_LEFT,
                20, 40,
                150, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1002)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"BUTTON",
                L"<",
                WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
                170, 20,
                20, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1003)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"STATIC",
                std::to_wstring(save).c_str(),
                WS_VISIBLE | WS_CHILD | SS_LEFT,
                190, 20,
                20, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1004)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"BUTTON",
                L">",
                WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
                210, 20,
                20, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1005)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"BUTTON",
                L"<",
                WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
                170, 40,
                20, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1006)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"STATIC",
                std::to_wstring(load).c_str(),
                WS_VISIBLE | WS_CHILD | SS_LEFT,
                190, 40,
                20, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1007)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"BUTTON",
                L">",
                WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
                210, 40,
                20, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1008)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"BUTTON",
                L"Сохранить",
                WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
                230, 20,
                70, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1009)),
                nullptr, nullptr
            );
            CreateWindowExW(
                0, L"BUTTON",
                L"Загрузить",
                WS_VISIBLE | WS_CHILD | WS_TABSTOP | BS_PUSHBUTTON,
                230, 40,
                70, 20,
                hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1010)),
                nullptr, nullptr
            );

            return 0;
        }
        case WM_COMMAND:
        {
            const int id = LOWORD(wParam);
            const int code = HIWORD(wParam);
            const HWND button = reinterpret_cast<HWND>(lParam);

            if (id == 1001 && code == EN_CHANGE)
            {
                lastUnsavedText = GetTextFromEdit(button);
            }
            if (id == 1003)
            {
                std::wstring saveText = GetTextFromEdit(GetDlgItem(hwnd, 1004));
                int number = std::stoi(saveText);
                if (number == save && save - 1 != 0)
                {
                    save--;
                    std::wstring newText = std::to_wstring(save);
                    SetDlgItemTextW(hwnd, 1004, newText.c_str());
                }
            }
            if (id == 1005)
            {
                std::wstring saveText = GetTextFromEdit(GetDlgItem(hwnd, 1004));
                int number = std::stoi(saveText);
                if (number == save && save + 1 != 11)
                {
                    save++;
                    std::wstring newText = std::to_wstring(save);
                    SetDlgItemTextW(hwnd, 1004, newText.c_str());
                }
            }
            if (id == 1006)
            {
                std::wstring loadText = GetTextFromEdit(GetDlgItem(hwnd, 1007));
                int number = std::stoi(loadText);
                if (number == load && load - 1 != 0)
                {
                    load--;
                    std::wstring newText = std::to_wstring(load);
                    SetDlgItemTextW(hwnd, 1007, newText.c_str());
                }
            }
            if (id == 1008)
            {
                std::wstring loadText = GetTextFromEdit(GetDlgItem(hwnd, 1007));
                int number = std::stoi(loadText);
                if (number == load && load + 1 != 11)
                {
                    load++;
                    std::wstring newText = std::to_wstring(load);
                    SetDlgItemTextW(hwnd, 1007, newText.c_str());
                }
            }
            if (id == 1009)
            {
                const int index = (std::stoi(GetTextFromEdit(GetDlgItem(hwnd, 1004)))) - 1;
                const std::wstring text = lastText;
                saveSlots[index] = text;
            }
            if (id == 1010)
            {
                const int index = (std::stoi(GetTextFromEdit(GetDlgItem(hwnd, 1007)))) - 1;
                const std::wstring text = saveSlots[index];
                SetDlgItemTextW(hwnd, 1001, text.c_str());
            }

            return 0;
        }
        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }
        default:
        {
            return DefWindowProcW(hwnd, smg, wParam, lParam);
        }
    }
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int cmd)
{
    const wchar_t* className = L"Textline";

    WNDCLASSW wc{};
    wc.lpfnWndProc = Process;
    wc.hInstance = hInst;
    wc.lpszClassName = className;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(
        0,
        className,
        L"Textline",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        340, 150,
        nullptr, nullptr,
        hInst, nullptr
    );
    if (!hwnd) return 1;

    ShowWindow(hwnd, cmd);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        if (msg.message == WM_KEYDOWN)
        {
            if (msg.wParam == VK_RETURN)
            {
                lastText = lastUnsavedText;
                lastUnsavedText.clear();
                SetDlgItemTextW(hwnd, 1002, lastText.c_str());
                continue;
            }
        }

        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}