// The mouse: the one of Windows, or an animation that the program draws. Original file:
// C:\libraries\dxdraw\Mouse.cpp. The names that are not in its messages are ours.
#include <windows.h>

#include <ddraw.h>

#include "inifile.h"
#include "initlib.h"
#include "sprite.h"
#include "surface.h"

#define SOURCE "C:\\libraries\\dxdraw\\Mouse.cpp"

const int MOUSE_WINDOWS = 1;
const int MOUSE_ANIMATION = 2;

void DrawImage(int screen, int image, int x, int y, int flags); // 0x00497cb0
int GetVisibleScreen();                                         // 0x0049c6b0

extern HWND g_window; // 0x0058b46c

// Where the mouse was drawn, and where it was before that.
// GLOBAL: SPEL 0x0050df90
int g_drawnMouseX = -1;

// GLOBAL: SPEL 0x0050df94
int g_drawnMouseY = -1;

// GLOBAL: SPEL 0x0050df98
int g_previousMouseX = -1;

// GLOBAL: SPEL 0x0050df9c
int g_previousMouseY = -1;

// GLOBAL: SPEL 0x0050dfac
int g_mouseAnimation = -1;

// GLOBAL: SPEL 0x0050dfb0
int g_mouseFrame = -1;

// GLOBAL: SPEL 0x0050dfb4
int g_mouseType = MOUSE_WINDOWS;

// GLOBAL: SPEL 0x0059ae04
int g_mouseX = 0;

// GLOBAL: SPEL 0x0059ae08
int g_mouseY = 0;

// GLOBAL: SPEL 0x0059ae0c
int g_mouseIsReady = 0;

// GLOBAL: SPEL 0x0059ae10
int g_unk0x0059ae10 = 0;

// GLOBAL: SPEL 0x0059ae14
int g_mouseAnimationIsSet = 0;

// GLOBAL: SPEL 0x0059ae18
int g_unk0x0059ae18 = 0;

// GLOBAL: SPEL 0x0059ae2c
HCURSOR g_mouseCursor = 0;

// GLOBAL: SPEL 0x0059ae30
IDirectDrawSurface* g_mouseBackground = 0;

// FUNCTION: SPEL 0x0049bde0
int get_mouse_type()
{
    if (!g_mouseIsReady)
        FatalError(" %s(%d) : (get_mouse_type) mouse not initialised", SOURCE, 64);
    return g_mouseType;
}

// FUNCTION: SPEL 0x0049be10
int IsMouseVisible()
{
    return g_unk0x0059ae10 && g_unk0x0059ae18;
}

// The position in the window, and the buttons: 1 is left, 2 is right.
// FUNCTION: SPEL 0x0049be30
void get_mouse_pos(int* x, int* y, int* buttons)
{
    POINT point;
    if (!g_mouseIsReady)
        FatalError(" %s(%d) : (get_mouse_pos) Mouse is not initialised", SOURCE, 469);
    GetCursorPos(&point);
    ScreenToClient(g_window, &point);
    *x = point.x;
    *y = point.y;
    *buttons = 0;
    if (IsKeyDown(VK_LBUTTON))
        *buttons = 1;
    if (IsKeyDown(VK_RBUTTON))
        *buttons += 2;
}

// Keeps the part of the screen that the mouse is going to cover.
// FUNCTION: SPEL 0x0049bec0
void store_mouse_button(int screen)
{
    int index = g_animations[g_mouseAnimation].m_frames[g_mouseFrame].m_image;
    int left = g_mouseX;
    int top = g_mouseY;
    int right = g_mouseX + g_images[index].m_width;
    int bottom = g_mouseY + g_images[index].m_height;
    if (right < 0 || g_mouseX > g_screenWidth || bottom < 0 || g_mouseY > g_screenHeight)
        return;
    if (g_mouseX < 0)
        left = 0;
    if (g_mouseY < 0)
        top = 0;
    if (bottom > g_screenHeight)
        bottom = g_screenHeight;
    if (right > g_screenWidth)
        right = g_screenWidth;
    if (left >= right || top >= bottom)
        return;
    RECT screenArea;
    screenArea.left = left;
    screenArea.top = top;
    screenArea.right = right;
    screenArea.bottom = bottom;
    RECT savedArea;
    savedArea.left = 0;
    savedArea.top = 0;
    savedArea.right = right - left;
    savedArea.bottom = bottom - top;
    HRESULT result;
    switch (screen)
    {
    case SCREEN_FRONT:
        RestoreSurface(g_frontSurface);
        result = g_mouseBackground->Blt(&savedArea, g_frontSurface, &screenArea, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : (store_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, "
                       "by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)",
                       SOURCE, 578, GetDirectDrawError(result),
                       screenArea.left, screenArea.top, screenArea.right, screenArea.bottom,
                       savedArea.left, savedArea.top, savedArea.right, savedArea.bottom);
        break;
    case SCREEN_BACK:
        RestoreSurface(g_backSurface);
        result = g_mouseBackground->Blt(&savedArea, g_backSurface, &screenArea, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : (store_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, "
                       "by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)",
                       SOURCE, 588, GetDirectDrawError(result),
                       screenArea.left, screenArea.top, screenArea.right, screenArea.bottom,
                       savedArea.left, savedArea.top, savedArea.right, savedArea.bottom);
        break;
    case SCREEN_BUFFER:
        RestoreSurface(g_bufferScreen);
        result = g_mouseBackground->Blt(&savedArea, g_bufferScreen, &screenArea, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : (store_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, "
                       "by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)",
                       SOURCE, 598, GetDirectDrawError(result),
                       screenArea.left, screenArea.top, screenArea.right, screenArea.bottom,
                       savedArea.left, savedArea.top, savedArea.right, savedArea.bottom);
        break;
    }
    g_previousMouseX = g_drawnMouseX;
    g_previousMouseY = g_drawnMouseY;
    g_drawnMouseX = g_mouseX;
    g_drawnMouseY = g_mouseY;
}

// FUNCTION: SPEL 0x0049c140
void restore_mouse_button(int screen)
{
    int index = g_animations[g_mouseAnimation].m_frames[g_mouseFrame].m_image;
    int left = g_drawnMouseX;
    int top = g_drawnMouseY;
    int right = g_drawnMouseX + g_images[index].m_width;
    int bottom = g_drawnMouseY + g_images[index].m_height;
    if (right < 0 || left > g_screenWidth || bottom < 0 || top > g_screenHeight)
        return;
    if (g_drawnMouseX < 0)
        left = 0;
    if (g_drawnMouseY < 0)
        top = 0;
    if (bottom > g_screenHeight)
        bottom = g_screenHeight;
    if (right > g_screenWidth)
        right = g_screenWidth;
    if (left >= right || top >= bottom)
        return;
    RECT savedArea;
    savedArea.left = 0;
    savedArea.top = 0;
    savedArea.right = right - left;
    savedArea.bottom = bottom - top;
    RECT screenArea;
    screenArea.left = left;
    screenArea.top = top;
    screenArea.right = right;
    screenArea.bottom = bottom;
    HRESULT result;
    switch (screen)
    {
    case SCREEN_FRONT:
        RestoreSurface(g_frontSurface);
        result = g_frontSurface->Blt(&screenArea, g_mouseBackground, &savedArea, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : (restore_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, "
                       "by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)",
                       SOURCE, 675, GetDirectDrawError(result),
                       savedArea.left, savedArea.top, savedArea.right, savedArea.bottom,
                       screenArea.left, screenArea.top, screenArea.right, screenArea.bottom);
        break;
    case SCREEN_BACK:
        RestoreSurface(g_backSurface);
        result = g_backSurface->Blt(&screenArea, g_mouseBackground, &savedArea, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : (restore_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, "
                       "by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)",
                       SOURCE, 685, GetDirectDrawError(result),
                       savedArea.left, savedArea.top, savedArea.right, savedArea.bottom,
                       screenArea.left, screenArea.top, screenArea.right, screenArea.bottom);
        break;
    case SCREEN_BUFFER:
        RestoreSurface(g_bufferScreen);
        result = g_bufferScreen->Blt(&screenArea, g_mouseBackground, &savedArea, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : (restore_mouse_button) blitting error %s (source -> x: %d, y: %d, bx: %d, "
                       "by: %d : dest -> x: %d, y: %d, bx: %d, by: %d)",
                       SOURCE, 695, GetDirectDrawError(result),
                       savedArea.left, savedArea.top, savedArea.right, savedArea.bottom,
                       screenArea.left, screenArea.top, screenArea.right, screenArea.bottom);
        break;
    }
}

// FUNCTION: SPEL 0x0049c390
void EraseMouse(int screen)
{
    if (!g_mouseIsReady)
        FatalError(" %s(%d) : (draw_mouse) Mouse is not initialised", SOURCE, 706);
    if (g_mouseType == MOUSE_WINDOWS)
        FatalError(" %s(%d) : (draw_mouse) You can't change the windows default mouse", SOURCE, 711);
    if (g_mouseType == MOUSE_ANIMATION && !g_mouseAnimationIsSet)
        FatalError(" %s(%d) : (draw_mouse) No mouse animation is set", SOURCE, 716);
    if (g_drawnMouseX != -1 && g_drawnMouseY != -1)
        restore_mouse_button(screen);
}

// FUNCTION: SPEL 0x0049c420
void draw_mouse(int screen)
{
    if (!g_mouseIsReady)
        FatalError(" %s(%d) : (draw_mouse) Mouse is not initialised", SOURCE, 734);
    if (g_mouseType == MOUSE_WINDOWS)
        FatalError(" %s(%d) : (draw_mouse) You can't change the windows default mouse", SOURCE, 739);
    if (g_mouseType == MOUSE_ANIMATION && !g_mouseAnimationIsSet)
        FatalError(" %s(%d) : (draw_mouse) No mouse animation is set", SOURCE, 744);
    int image = g_animations[g_mouseAnimation].m_frames[g_mouseFrame].m_image;
    store_mouse_button(screen);
    DrawImage(screen, image, g_mouseX, g_mouseY, 3);
}

// FUNCTION: SPEL 0x0049c4d0
int handle_mouse()
{
    int buttons;
    if (!g_mouseIsReady)
        FatalError(" %s(%d) : (handle_mouse) Mouse is not initialised", SOURCE, 772);
    get_mouse_pos(&g_mouseX, &g_mouseY, &buttons);
    if (g_unk0x0059ae10 && g_unk0x0059ae18)
    {
        switch (g_mouseType)
        {
        case MOUSE_WINDOWS:
            SetCursor(g_mouseCursor);
            break;
        case MOUSE_ANIMATION:
            if (g_drawnMouseX != g_mouseX || g_drawnMouseY != g_mouseY)
            {
                EraseMouse(GetVisibleScreen());
                draw_mouse(GetVisibleScreen());
            }
            break;
        }
    }
    return 0;
}
