#include "app.h"
#include <windowsx.h>

#include "eye_math.h"
#include "paint.h"

#define APP_CLASS_NAME L"XEyesPetWindow"
#define APP_TITLE L"xeyes desktop pet"
#define APP_TIMER_ID 1
#define APP_TIMER_MS 16
#define APP_MENU_EXIT 1001

typedef struct AppState
{
    EyeScene scene;
} AppState;

static const COLORREF k_transparent_color = RGB(255, 0, 255);

static void enable_dpi_awareness(void)
{
    HMODULE user32;
    BOOL(WINAPI * set_process_dpi_aware)(void);

    user32 = LoadLibraryW(L"user32.dll");
    if (!user32)
    {
        return;
    }

    set_process_dpi_aware = (BOOL(WINAPI *)(void))GetProcAddress(user32, "SetProcessDPIAware");
    if (set_process_dpi_aware)
    {
        set_process_dpi_aware();
    }

    FreeLibrary(user32);
}

static void update_scene_from_cursor(HWND hwnd, AppState *state)
{
    POINT cursor;

    GetCursorPos(&cursor);
    ScreenToClient(hwnd, &cursor);
    EyeScene_UpdateMouse(&state->scene, cursor.x, cursor.y);
}

static void show_context_menu(HWND hwnd, int x, int y)
{
    HMENU menu;
    UINT command;

    menu = CreatePopupMenu();
    if (!menu)
    {
        return;
    }

    AppendMenuW(menu, MF_STRING, APP_MENU_EXIT, L"Exit");
    SetForegroundWindow(hwnd);
    command = TrackPopupMenu(menu,
                             TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                             x, y,
                             0,
                             hwnd,
                             NULL);
    DestroyMenu(menu);

    if (command == APP_MENU_EXIT)
    {
        DestroyWindow(hwnd);
    }
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    AppState *state;

    state = (AppState *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

    switch (message)
    {
    case WM_NCCREATE:
    {
        CREATESTRUCTW *create_struct;
        create_struct = (CREATESTRUCTW *)lparam;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)create_struct->lpCreateParams);
        return TRUE;
    }

    case WM_CREATE:
        SetLayeredWindowAttributes(hwnd, k_transparent_color, 0, LWA_COLORKEY);
        SetTimer(hwnd, APP_TIMER_ID, APP_TIMER_MS, NULL);
        return 0;

    case WM_SIZE:
        if (state)
        {
            RECT client_rect;
            GetClientRect(hwnd, &client_rect);
            EyeScene_Resize(&state->scene,
                            client_rect.right - client_rect.left,
                            client_rect.bottom - client_rect.top);
            update_scene_from_cursor(hwnd, state);
        }
        InvalidateRect(hwnd, NULL, TRUE);
        return 0;

    case WM_MOVE:
        if (state)
        {
            update_scene_from_cursor(hwnd, state);
        }
        InvalidateRect(hwnd, NULL, TRUE);
        return 0;

    case WM_TIMER:
        if (wparam == APP_TIMER_ID && state)
        {
            update_scene_from_cursor(hwnd, state);
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        if (state)
        {
            PAINTSTRUCT paint;
            RECT client_rect;
            HDC paint_dc;

            GetClientRect(hwnd, &client_rect);
            paint_dc = BeginPaint(hwnd, &paint);
            PaintScene(paint_dc, &client_rect, &state->scene);
            EndPaint(hwnd, &paint);
        }
        return 0;

    case WM_LBUTTONDOWN:
        ReleaseCapture();
        SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
        return 0;

    case WM_RBUTTONUP:
    {
        POINT point;
        point.x = GET_X_LPARAM(lparam);
        point.y = GET_Y_LPARAM(lparam);
        ClientToScreen(hwnd, &point);
        show_context_menu(hwnd, point.x, point.y);
        return 0;
    }

    case WM_KEYDOWN:
        if (wparam == VK_ESCAPE)
        {
            DestroyWindow(hwnd);
        }
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, APP_TIMER_ID);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wparam, lparam);
}

static int register_window_class(HINSTANCE instance)
{
    WNDCLASSEXW window_class;

    ZeroMemory(&window_class, sizeof(window_class));
    window_class.cbSize = sizeof(window_class);
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorW(NULL, IDC_ARROW);
    window_class.hbrBackground = NULL;
    window_class.lpszClassName = APP_CLASS_NAME;

    return RegisterClassExW(&window_class) ? 1 : 0;
}

static HWND create_main_window(HINSTANCE instance, AppState *state)
{
    RECT work_area;
    int window_width;
    int window_height;
    int window_x;
    int window_y;

    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work_area, 0);
    window_width = 220;
    window_height = 140;
    window_x = work_area.right - window_width - 32;
    window_y = work_area.bottom - window_height - 48;

    return CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                           APP_CLASS_NAME,
                           APP_TITLE,
                           WS_POPUP,
                           window_x,
                           window_y,
                           window_width,
                           window_height,
                           NULL,
                           NULL,
                           instance,
                           state);
}

int RunApp(HINSTANCE instance, int show_command)
{
    AppState state;
    HWND hwnd;
    MSG message;

    enable_dpi_awareness();

    ZeroMemory(&state, sizeof(state));
    EyeScene_Init(&state.scene);

    if (!register_window_class(instance))
    {
        return 1;
    }

    hwnd = create_main_window(instance, &state);
    if (!hwnd)
    {
        return 1;
    }

    ShowWindow(hwnd, show_command == 0 ? SW_SHOWNORMAL : show_command);
    UpdateWindow(hwnd);

    while (GetMessageW(&message, NULL, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return (int)message.wParam;
}
