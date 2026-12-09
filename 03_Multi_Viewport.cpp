#define NOMINMAX

#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

HDC SS_deviceContext = NULL;
HGLRC SS_renderContext = NULL;

int SS_width = 800;
int SS_height = 600;
int SS_mode = 0;

void SS_initialize()
{
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
}

void SS_resize()
{
    int SS_x = 0;
    int SS_y = 0;
    int SS_viewWidth = SS_width;
    int SS_viewHeight = SS_height;

    int SS_halfWidth = SS_width / 2;
    int SS_halfHeight = SS_height / 2;

    switch (SS_mode)
    {
        case 1:
            SS_viewWidth = SS_halfWidth;
            SS_viewHeight = SS_halfHeight;
            break;

        case 2:
            SS_x = SS_halfWidth;
            SS_viewWidth = SS_halfWidth;
            SS_viewHeight = SS_halfHeight;
            break;

        case 3:
            SS_x = SS_halfWidth;
            SS_y = SS_halfHeight;
            SS_viewWidth = SS_halfWidth;
            SS_viewHeight = SS_halfHeight;
            break;

        case 4:
            SS_y = SS_halfHeight;
            SS_viewWidth = SS_halfWidth;
            SS_viewHeight = SS_halfHeight;
            break;

        case 5:
            SS_viewHeight = SS_halfHeight;
            break;

        case 6:
            SS_y = SS_halfHeight;
            SS_viewHeight = SS_halfHeight;
            break;

        case 7:
            SS_viewWidth = SS_halfWidth;
            break;

        case 8:
            SS_x = SS_halfWidth;
            SS_viewWidth = SS_halfWidth;
            break;

        case 9:
            SS_x = SS_width / 4;
            SS_y = SS_height / 4;
            SS_viewWidth = SS_halfWidth;
            SS_viewHeight = SS_halfHeight;
            break;

        case 0:
            break;
    }

    if (SS_viewWidth < 1)
        SS_viewWidth = 1;

    if (SS_viewHeight < 1)
        SS_viewHeight = 1;

    glViewport(
        SS_x,
        SS_y,
        SS_viewWidth,
        SS_viewHeight
    );

    float SS_aspect =
        (float)SS_viewWidth / SS_viewHeight;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, SS_aspect, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

void SS_display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, -3.0f);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_TRIANGLES);

        glVertex3f( 0.00f,  0.65f, 0.0f);
        glVertex3f(-0.65f, -0.55f, 0.0f);
        glVertex3f( 0.65f, -0.55f, 0.0f);

    glEnd();

    SwapBuffers(SS_deviceContext);
}

LRESULT CALLBACK SS_WndProc(
    HWND SS_hwnd,
    UINT SS_message,
    WPARAM SS_wParam,
    LPARAM SS_lParam)
{
    switch (SS_message)
    {
        case WM_SIZE:

            SS_width = LOWORD(SS_lParam);
            SS_height = HIWORD(SS_lParam);

            if (SS_renderContext != NULL)
                SS_resize();

            return 0;

        case WM_KEYDOWN:

            if (SS_wParam == VK_ESCAPE)
            {
                PostQuitMessage(0);
            }
            else if (SS_wParam >= '0' &&
                     SS_wParam <= '9')
            {
                SS_mode = SS_wParam - '0';
                SS_resize();
            }

            return 0;

        case WM_CLOSE:
            PostQuitMessage(0);
            return 0;

        case WM_ERASEBKGND:
            return 1;
    }

    return DefWindowProc(
        SS_hwnd,
        SS_message,
        SS_wParam,
        SS_lParam
    );
}

int WINAPI WinMain(
    HINSTANCE SS_instance,
    HINSTANCE SS_previousInstance,
    LPSTR SS_commandLine,
    int SS_show)
{
    WNDCLASSA SS_windowClass = {};

    SS_windowClass.style = CS_OWNDC;
    SS_windowClass.lpfnWndProc = SS_WndProc;
    SS_windowClass.hInstance = SS_instance;
    SS_windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    SS_windowClass.lpszClassName = "SS_OpenGLWindow";

    if (!RegisterClassA(&SS_windowClass))
        return 1;

    HWND SS_hwnd = CreateWindowA(
        "SS_OpenGLWindow",
        "Shital RTR7 - Multi Viewport",
        WS_OVERLAPPEDWINDOW,
        100, 100,
        800, 600,
        NULL, NULL,
        SS_instance,
        NULL
    );

    if (SS_hwnd == NULL)
        return 1;

    SS_deviceContext = GetDC(SS_hwnd);

    PIXELFORMATDESCRIPTOR SS_pixelFormat = {};

    SS_pixelFormat.nSize = sizeof(SS_pixelFormat);
    SS_pixelFormat.nVersion = 1;

    SS_pixelFormat.dwFlags =
        PFD_DRAW_TO_WINDOW |
        PFD_SUPPORT_OPENGL |
        PFD_DOUBLEBUFFER;

    SS_pixelFormat.iPixelType = PFD_TYPE_RGBA;
    SS_pixelFormat.cColorBits = 32;

    int SS_format = ChoosePixelFormat(
        SS_deviceContext,
        &SS_pixelFormat
    );

    if (!SS_format || !SetPixelFormat(
        SS_deviceContext,
        SS_format,
        &SS_pixelFormat))
    {
        ReleaseDC(SS_hwnd, SS_deviceContext);
        DestroyWindow(SS_hwnd);
        return 1;
    }

    SS_renderContext =
        wglCreateContext(SS_deviceContext);

    if (!SS_renderContext ||
        !wglMakeCurrent(
            SS_deviceContext,
            SS_renderContext))
    {
        if (SS_renderContext)
            wglDeleteContext(SS_renderContext);

        ReleaseDC(SS_hwnd, SS_deviceContext);
        DestroyWindow(SS_hwnd);
        return 1;
    }

    SS_initialize();

    RECT SS_rect;
    GetClientRect(SS_hwnd, &SS_rect);

    SS_width = SS_rect.right;
    SS_height = SS_rect.bottom;

    SS_resize();

    ShowWindow(SS_hwnd, SS_show);

    MSG SS_message = {};
    bool SS_running = true;

    while (SS_running)
    {
        while (PeekMessage(
            &SS_message, NULL, 0, 0, PM_REMOVE))
        {
            if (SS_message.message == WM_QUIT)
                SS_running = false;

            TranslateMessage(&SS_message);
            DispatchMessage(&SS_message);
        }

        if (SS_running)
        {
            SS_display();
            Sleep(16);
        }
    }

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(SS_renderContext);

    SS_renderContext = NULL;

    ReleaseDC(SS_hwnd, SS_deviceContext);
    DestroyWindow(SS_hwnd);

    return 0;
}