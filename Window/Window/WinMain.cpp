#include <windows.h>

#define WIN32_LEAN_AND_MEAN
#define UNICODE

LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM w_param, LPARAM l_param)
{
    switch (message)
    {
        case WM_KEYDOWN:
            switch (w_param)
            {
                // "o" exits the program
                case 'O':
                    DestroyWindow(window);
            }
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(window, message, w_param, l_param);
    }

    return 0;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE prev_instance, PWSTR cmd_line, int cmd_show)
{
    // window creation

    WNDCLASS window_class = {};

    const wchar_t class_name[] = L"MyWindowClass";

    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.lpszClassName = class_name;
    window_class.hCursor = LoadCursor(0, IDC_CROSS);

    if (!RegisterClass(&window_class))
    {
        MessageBox(0, L"RegisterClass failed", 0, 0);

        return GetLastError();
    }

    HWND window = CreateWindowEx(0, class_name, L"Test", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, 0, 0, instance, 0);

    if (!window)
    {
        MessageBox(0, L"CreateWindowEx failed", 0, 0);

        return GetLastError();
    }

    // loop

    bool running = true;

    while (running)
    {
        MSG msg;

        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                running = false;
            }

            TranslateMessage(&msg);

            DispatchMessage(&msg);
        }
    }

    return 0;
}