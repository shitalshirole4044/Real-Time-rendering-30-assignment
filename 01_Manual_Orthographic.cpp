#define NOMINMAX

#include <windows.h>
#include <GL/gl.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

HDC SS_deviceContext = NULL;
HGLRC SS_renderContext = NULL;

GLfloat SS_identityMatrix[16] = {
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1
};

GLfloat SS_orthographicMatrix[16] = {0};

void SS_initialize()
{
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);

    for (int SS_i = 0; SS_i < 16; SS_i++)
    {
        SS_orthographicMatrix[SS_i] =
            SS_identityMatrix[SS_i];
    }
}

void SS_resize(int SS_width, int SS_height)
{
    if (SS_height <= 0)
        SS_height = 1;

    if (SS_width <= 0)
        SS_width = 1;

    glViewport(0, 0, SS_width, SS_height);

    float SS_aspect = (float)SS_width / SS_height;

    float SS_left   = -1.0f;
    float SS_right  =  1.0f;
    float SS_bottom = -1.0f;
    float SS_top    =  1.0f;
    float SS_near   = -10.0f;
    float SS_far    =  10.0f;

    if (SS_width >= SS_height)
    {
        SS_left  = -SS_aspect;
        SS_right =  SS_aspect;
    }
    else
    {
        SS_bottom = -1.0f / SS_aspect;
        SS_top    =  1.0f / SS_aspect;
    }

    for (int SS_i = 0; SS_i < 16; SS_i++)
    {
        SS_orthographicMatrix[SS_i] = 0.0f;
    }

    SS_orthographicMatrix[0] =
        2.0f / (SS_right - SS_left);

    SS_orthographicMatrix[5] =
        2.0f / (SS_top - SS_bottom);

    SS_orthographicMatrix[10] =
        -2.0f / (SS_far - SS_near);

    SS_orthographicMatrix[12] =
        -(SS_right + SS_left) / (SS_right - SS_left);

    SS_orthographicMatrix[13] =
        -(SS_top + SS_bottom) / (SS_top - SS_bottom);

    SS_orthographicMatrix[14] =
        -(SS_far + SS_near) / (SS_far - SS_near);

    SS_orthographicMatrix[15] = 1.0f;

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(SS_identityMatrix);
    glMultMatrixf(SS_orthographicMatrix);

    glMatrixMode(GL_MODELVIEW);
}

void SS_display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(SS_identityMatrix);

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
            if (SS_renderContext != NULL)
            {
                SS_resize(
                    LOWORD(SS_lParam),
                    HIWORD(SS_lParam)
                );
            }
            return 0;

        case WM_KEYDOWN:
            if (SS_wParam == VK_ESCAPE)
                PostQuitMessage(0);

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
        "Shital_RTR7_Manual Orthographic",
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

    SS_resize(SS_rect.right, SS_rect.bottom);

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
