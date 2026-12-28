#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <file\file.h>
#include <convert\convert.h>

LRESULT CALLBACK Process(HWND HWND, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch(msg)
    {
        case WM_CREATE:
        {
            CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | ES_MULTILINE | ES_WANTRETURN,
            20, 20, 745, 800, HWND, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1001)), nullptr, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Save", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBOX | BS_CENTER,
            20, 830, 60, 20, HWND, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1002)), nullptr, nullptr);
            CreateWindowExW(0, L"BUTTON", L"Load", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBOX | BS_CENTER,
            705, 830, 60, 20, HWND, reinterpret_cast<HMENU>(static_cast<INT_PTR>(1003)), nullptr, nullptr);
            return 0;
        }
        case WM_COMMAND:
        {
            const int id = LOWORD(wParam);
            const int code = HIWORD(wParam);

            if (id == 1002 && code == BN_CLICKED)
            {
                const int editLength = static_cast<size_t>(GetWindowTextLengthW(GetDlgItem(HWND, 1001))) + 1;
                std::wstring editText(static_cast<size_t>(editLength) + 1, L'\0');
                GetDlgItemTextW(HWND, 1001, editText.data(), static_cast<size_t>(editLength) + 1);
                return Save(L"savedtext.txt", editText);
            }

            if (id == 1003 && code == BN_CLICKED)
            {
                std::wstring text;
                if (Load(L"savedtext.txt", text)) SetDlgItemTextW(HWND, 1001, text.c_str());
                else MessageBoxW(HWND, L"File \"savedtext.txt\" not \nfound in the app root.", L"", MB_ICONERROR);
                return 0;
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
            return DefWindowProcW(HWND, msg, wParam, lParam);
        }
    }
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow)
{
    const wchar_t* className = L"Textline";

    HICON icon = static_cast<HICON>(LoadIconW(
        hInst, L"APPICON"
    ));

    WNDCLASSW wc{};
    wc.lpfnWndProc = Process;
    wc.hInstance = hInst;
    wc.lpszClassName = className;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.hIcon = icon;
    if (!RegisterClassW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(
        0, className, L"Textline",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        800, 900, nullptr, nullptr, hInst, nullptr
    );
    if (!hwnd) return 1;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}