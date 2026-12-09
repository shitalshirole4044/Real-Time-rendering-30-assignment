
#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include <chrono>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "winmm.lib")

HDC SS_deviceContext = NULL;
HGLRC SS_renderContext = NULL;

const float SS_PI = 3.14159265f;

float SS_extentX = 1.0f;
float SS_extentY = 1.0f;
float SS_elapsed = 0.0f;

void SS_initialize()
{
    glClearColor(0, 0, 0, 1);

    PlaySoundA(
        "hallows.wav",
        NULL,
        SND_FILENAME |
        SND_ASYNC |
        SND_LOOP |
        SND_NODEFAULT
    );
}

void SS_resize(int SS_width, int SS_height)
{
    if (SS_width < 1)
        SS_width = 1;

    if (SS_height < 1)
        SS_height = 1;

    glViewport(0, 0, SS_width, SS_height);

    float SS_aspect = (float)SS_width / SS_height;

    SS_extentX = 1.0f;
    SS_extentY = 1.0f;

    if (SS_aspect >= 1.0f)
        SS_extentX = SS_aspect;
    else
        SS_extentY = 1.0f / SS_aspect;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(
        -SS_extentX, SS_extentX,
        -SS_extentY, SS_extentY,
        -10, 10
    );

    glMatrixMode(GL_MODELVIEW);
}

void SS_drawTriangle()
{
    glBegin(GL_LINE_LOOP);

    glVertex2f( 0.00000f,  0.8f);
    glVertex2f(-0.69282f, -0.4f);
    glVertex2f( 0.69282f, -0.4f);

    glEnd();
}

void SS_drawCircle()
{
    float SS_radius = 0.4f;

    glBegin(GL_LINE_LOOP);

    for (int SS_i = 0; SS_i < 360; SS_i++)
    {
        float SS_angle = SS_i * SS_PI / 180.0f;

        float SS_x = SS_radius * std::cos(SS_angle);
        float SS_y = SS_radius * std::sin(SS_angle);

        glVertex2f(SS_x, SS_y);
    }

    glEnd();
}

void SS_drawLine()
{
    glBegin(GL_LINES);

    glVertex2f(0.0f,  0.8f);
    glVertex2f(0.0f, -0.4f);

    glEnd();
}

float SS_getProgress(float SS_startTime)
{
    float SS_progress =
        (SS_elapsed - SS_startTime) / 3.0f;

    if (SS_progress < 0.0f)
        SS_progress = 0.0f;

    if (SS_progress > 1.0f)
        SS_progress = 1.0f;

    return SS_progress;
}

void SS_animateTriangle()
{
    float SS_progress = SS_getProgress(0.0f);

    float SS_x =
        -(SS_extentX + 1.0f) * (1.0f - SS_progress);

    float SS_y =
        -(SS_extentY + 1.0f) * (1.0f - SS_progress);

    glPushMatrix();

    glTranslatef(SS_x, SS_y, 0.0f);
    glRotatef(SS_elapsed * 90.0f, 0, 1, 0);

    SS_drawTriangle();

    glPopMatrix();
}

void SS_animateCircle()
{
    if (SS_elapsed < 3.0f)
        return;

    float SS_progress = SS_getProgress(3.0f);

    float SS_x =
        (SS_extentX + 1.0f) * (1.0f - SS_progress);

    float SS_y =
        -(SS_extentY + 1.0f) * (1.0f - SS_progress);

    glPushMatrix();

    glTranslatef(SS_x, SS_y, 0.0f);
    glRotatef(SS_elapsed * 90.0f, 0, 1, 0);

    SS_drawCircle();

    glPopMatrix();
}

void SS_animateLine()
{
    if (SS_elapsed < 6.0f)
        return;

    float SS_progress = SS_getProgress(6.0f);

    float SS_y =
        (SS_extentY + 1.0f) * (1.0f - SS_progress);

    glPushMatrix();

    glTranslatef(0.0f, SS_y, 0.0f);
    glRotatef(SS_elapsed * 90.0f, 0, 1, 0);

    SS_drawLine();

    glPopMatrix();
}

void SS_display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glColor3f(1.0f, 0.8f, 0.1f);
    glLineWidth(3.0f);

    SS_animateTriangle();
    SS_animateCircle();
    SS_animateLine();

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
        "Shital RTR7 Dynamic Deathly Hallows",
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

    auto SS_startTime =
        std::chrono::steady_clock::now();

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
            auto SS_currentTime =
                std::chrono::steady_clock::now();

            SS_elapsed =
                std::chrono::duration<float>(
                    SS_currentTime - SS_startTime
                ).count();

            SS_display();

            Sleep(16);
        }
    }

    PlaySoundA(NULL, NULL, 0);

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(SS_renderContext);

    SS_renderContext = NULL;

    ReleaseDC(SS_hwnd, SS_deviceContext);
    DestroyWindow(SS_hwnd);

    return 0;
}
