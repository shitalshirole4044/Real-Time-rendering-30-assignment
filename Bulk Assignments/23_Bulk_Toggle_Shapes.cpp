
#include <windows.h>
#include <GL/gl.h>
#include <cmath>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

HDC SS_deviceContext = NULL;
HGLRC SS_renderContext = NULL;

const float SS_PI = 3.14159265f;

float SS_extentX = 1.0f;
float SS_extentY = 1.0f;

bool SS_showGraph = false;
bool SS_showTriangle = false;
bool SS_showSquare = false;
bool SS_showCircle = false;

void SS_initialize()
{
    glClearColor(0, 0, 0, 1);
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

void SS_drawLine(float SS_x1, float SS_y1,
                 float SS_x2, float SS_y2)
{
    glBegin(GL_LINES);

    glVertex2f(SS_x1, SS_y1);
    glVertex2f(SS_x2, SS_y2);

    glEnd();
}

void SS_drawGraph()
{
    glColor3f(0, 0, 1);

    for (int SS_i = -20; SS_i <= 20; SS_i++)
    {
        if (SS_i == 0)
            continue;

        if (SS_i % 5 == 0)
            glLineWidth(2.0f);
        else
            glLineWidth(1.0f);

        float SS_x = SS_i * SS_extentX / 21.0f;
        float SS_y = SS_i * SS_extentY / 21.0f;

        SS_drawLine(
            -SS_extentX, SS_y,
             SS_extentX, SS_y
        );

        SS_drawLine(
            SS_x, -SS_extentY,
            SS_x,  SS_extentY
        );
    }

    glLineWidth(4.0f);

    glColor3f(1, 0, 0);
    SS_drawLine(-SS_extentX, 0, SS_extentX, 0);

    glColor3f(0, 1, 0);
    SS_drawLine(0, -SS_extentY, 0, SS_extentY);
}

void SS_drawTriangle()
{
    glBegin(GL_LINE_LOOP);

    glVertex2f( 0.0000f,  0.650f);
    glVertex2f(-0.5629f, -0.325f);
    glVertex2f( 0.5629f, -0.325f);

    glEnd();
}

void SS_drawSquare()
{
    glBegin(GL_LINE_LOOP);

    glVertex2f(-0.5f, -0.5f);
    glVertex2f( 0.5f, -0.5f);
    glVertex2f( 0.5f,  0.5f);
    glVertex2f(-0.5f,  0.5f);

    glEnd();
}

void SS_drawCircle()
{
    float SS_radius = 0.5f;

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

void SS_key(WPARAM SS_keyPressed)
{
    switch (SS_keyPressed)
    {
        case 'G':
            SS_showGraph = !SS_showGraph;
            break;

        case 'T':
            SS_showTriangle = !SS_showTriangle;
            break;

        case 'S':
            SS_showSquare = !SS_showSquare;
            break;

        case 'C':
            SS_showCircle = !SS_showCircle;
            break;

        case '0':
            SS_showGraph = false;
            SS_showTriangle = false;
            SS_showSquare = false;
            SS_showCircle = false;
            break;
    }
}

void SS_display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (SS_showGraph)
        SS_drawGraph();

    glColor3f(1, 1, 0);
    glLineWidth(1.0f);

    if (SS_showTriangle)
        SS_drawTriangle();

    if (SS_showSquare)
        SS_drawSquare();

    if (SS_showCircle)
        SS_drawCircle();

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
            {
                PostQuitMessage(0);
            }
            else if (!(SS_lParam & (1L << 30)))
            {
                SS_key(SS_wParam);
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
        "Shital RTR7 Toggle Shapes",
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
