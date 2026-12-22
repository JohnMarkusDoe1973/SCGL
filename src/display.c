#include <windows.h>
#include <stdbool.h>
#include <windowsx.h>
#include "display.h"
#include "internal_keyboard.h"
#include "internal_mouse.h"

typedef BOOL (WINAPI *SwapIntervalProc)(int);

static HWND hwnd = NULL;
static HINSTANCE instance = NULL;
static bool close_requested = false;
static HDC hdc = NULL;
static HGLRC hglrc = NULL;
static bool fullscreen;
static WINDOWPLACEMENT saved;
static SwapIntervalProc swap_interval = NULL;

static const char class_name[] = "SCGLWindow";

// Normal display boilerplate

static LRESULT CALLBACK WndProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
        case WM_CLOSE:
            close_requested = true;
            return 0;

        case WM_KEYDOWN:
            scgl_keyboard_update_key((int)wParam, true);
            return 0;

        case WM_KEYUP:
            scgl_keyboard_update_key((int)wParam, false);
            return 0;

        case WM_MOUSEMOVE:
            scgl_mouse_update_position(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;

        case WM_LBUTTONDOWN:
            scgl_mouse_update_status(0, true);
            return 0;

        case WM_LBUTTONUP:
            scgl_mouse_update_status(0, false);
            return 0;

        case WM_MBUTTONDOWN:
            scgl_mouse_update_status(1, true);
            return 0;

        case WM_MBUTTONUP:
            scgl_mouse_update_status(1, false);
            return 0;

        case WM_RBUTTONDOWN:
            scgl_mouse_update_status(2, true);
            return 0;

        case WM_RBUTTONUP:
            scgl_mouse_update_status(2, false);
            return 0;

        case WM_MOUSEWHEEL:
            scgl_mouse_set_dwheel(GET_WHEEL_DELTA_WPARAM(wParam));
            return 0;

        default:
            return DefWindowProcA(
                hwnd, msg, wParam, lParam
            );
    }

}

HWND scgl_display_get_hwnd(void) {
    return hwnd;
}

bool scgl_display_is_close_requested(void)
{
    return close_requested;
}

void scgl_display_destroy(void)
{
    if (hglrc != NULL)
    {
        wglMakeCurrent(hdc, NULL); // Both (NULL, NULL) and (hdc, NULL) work. I'll go with the latter.
        wglDeleteContext(hglrc);
        hglrc = NULL;
    }
    if (hwnd != NULL)
    {
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    if (hdc != NULL)
    {
        hdc = NULL;
    }
    if (swap_interval != NULL)
    {
        swap_interval = NULL;
    }
    UnregisterClassA(class_name, instance);
}

bool scgl_display_create(
    int width,
    int height,
    const char *title)
{
    WNDCLASSEXA wc = {0};

    instance = GetModuleHandleA(NULL);

    // Register the window class here.

    wc.cbSize        = sizeof(wc);
    wc.style         = CS_OWNDC;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = instance;
    wc.hIcon         = LoadIconA(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = class_name;
    wc.hIconSm       = LoadIconA(NULL, IDI_APPLICATION);

    if(!RegisterClassExA(&wc))
    {
        MessageBoxA(NULL, "Window Registration Failed!", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    // Create the window here.

    RECT rect = {0, 0, width, height};
    DWORD style = WS_OVERLAPPEDWINDOW;
    DWORD ex_style = WS_EX_CLIENTEDGE;
    if(AdjustWindowRectEx(&rect, style, 0, ex_style))
    {
    width = rect.right-rect.left;
    height = rect.bottom-rect.top;
    }
    hwnd = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        class_name,
        title,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        NULL, NULL, instance, NULL);

    if(hwnd == NULL)
    {
        MessageBoxA(NULL, "Window Creation Failed!", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        return false;
    }

    // GL boilerplate

    hdc = GetDC(hwnd);

    if(hdc == NULL)
    {
        MessageBoxA(NULL, "OpenGL Display Initialization Failed! (Could Not Get HDC)", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        scgl_display_destroy();
        return false;
    }

    PIXELFORMATDESCRIPTOR pfd = {0};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW |
                  PFD_SUPPORT_OPENGL |
                  PFD_DOUBLEBUFFER;
    int pixel_format;
    pixel_format = ChoosePixelFormat(hdc, &pfd);
    if(pixel_format == 0)
    {
        MessageBoxA(NULL, "OpenGL Display Initialization Failed! (Could Not Choose Pixel Format)", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        scgl_display_destroy();
        return 0;
    }
    if(!SetPixelFormat(hdc, pixel_format, &pfd)) {
        MessageBoxA(NULL, "OpenGL Display Initialization Failed! (Could Not Set Pixel Format)", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        scgl_display_destroy();
        return 0;
    }

    // Create wgl context

    hglrc = wglCreateContext(hdc); // typing hglrc over and over again is fatiguing me.

    if(hglrc == NULL) {
        MessageBoxA(NULL, "OpenGL Display Initialization Failed! (Could Not Create Context)", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        scgl_display_destroy();
        return 0;
    }

    if(!wglMakeCurrent(hdc, hglrc))
    {
        MessageBoxA(NULL, "OpenGL Display Initialization Failed! (Could Not Make Current)", "Error!",
            MB_ICONEXCLAMATION | MB_OK);
        scgl_display_destroy();
        return 0;
    }

    swap_interval = (SwapIntervalProc)wglGetProcAddress("wglSwapIntervalEXT");

    // Show the window here.

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    close_requested = false;
    return true;
}

void scgl_display_poll_events(void)
{
    MSG msg;

    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            close_requested = true;
            break;
        }

        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

void scgl_display_set_title(const char *title) {
    SetWindowTextA(hwnd, title);
}

void scgl_display_set_size(int width, int height)
{
    DWORD style = GetWindowLongPtr(hwnd, GWL_STYLE);
    DWORD ex_style = GetWindowLongPtr(hwnd, GWL_EXSTYLE);

    RECT rect = {0, 0, width, height};

    if (AdjustWindowRectEx(&rect, style, GetMenu(hwnd) != NULL, ex_style))
    {
            SetWindowPos(hwnd, HWND_TOP, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOMOVE | SWP_NOZORDER);
    }
}

int scgl_display_get_width(void) {
    RECT rect;
    if(GetClientRect(hwnd, &rect))
    {
      return rect.right - rect.left;
    } else return -1;
}
int scgl_display_get_height(void) {
    RECT rect;
    if(GetClientRect(hwnd, &rect))
    {
      return rect.bottom - rect.top;
    } else return -1;
}

void scgl_display_swap_buffers(void) {
    SwapBuffers(hdc);
}

bool scgl_display_is_fullscreen(void) {
    return fullscreen;
}

void scgl_display_set_fullscreen(bool status)
{
    if (fullscreen != status)
    {
        if (!fullscreen)
        {
            HMONITOR display = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFO info = {0};
            info.cbSize = sizeof info;
            saved.length = sizeof saved;
            if (!GetMonitorInfoW(display, &info) || !GetWindowPlacement(hwnd, &saved)) return;
            SetWindowLongPtrW(hwnd, GWL_STYLE, (WS_VISIBLE | WS_POPUP));
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, 0);
            RECT r = info.rcMonitor;
            SetWindowPos(hwnd, NULL, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        else
        {
            SetWindowLongPtrW(hwnd, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, WS_EX_CLIENTEDGE);
            SetWindowPlacement(hwnd, &saved);
            SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        fullscreen = status;
    }
}

void scgl_display_toggle_fullscreen(void)
{
    scgl_display_set_fullscreen(!fullscreen);
}
bool scgl_display_is_active(void)
{
    return (GetForegroundWindow() == hwnd && hwnd != NULL);
}

bool scgl_display_is_minimized(void)
{
    return(hwnd != NULL && IsIconic(hwnd) != 0);
}

void scgl_display_set_visible(bool visible)
{
    ShowWindow(hwnd, SW_SHOW * visible); // Clever.
}

void scgl_display_set_vsync(bool enabled)
{
    if (swap_interval != NULL)
    {
        swap_interval(enabled);
    }
}
