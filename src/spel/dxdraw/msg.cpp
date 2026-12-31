// The messages of Windows. Original file: C:\libraries\dxdraw\Msg.cpp. The functions lie
// between Filepath.cpp and the first one that is known to be in Msg.cpp. The names are ours.
#include <stdlib.h>
#include <windows.h>

// GLOBAL: SPEL 0x0059090c
void (*g_onQuit)() = 0;

// GLOBAL: SPEL 0x00590920
int g_ignoreQuit = 0;

int handle_mouse(); // 0x0049c4d0

// Returns 1 when the program has to stop.
// FUNCTION: SPEL 0x0049ad80
int HandleMessages2()
{
    MSG msg;
    while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            if (!g_ignoreQuit)
                return 1;
            g_onQuit();
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

// The same code as the function above.
// FUNCTION: SPEL 0x0049ae00
int HandleMessages()
{
    MSG msg;
    while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            if (!g_ignoreQuit)
                return 1;
            g_onQuit();
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

// Handles one message, or the mouse when there is none.
// FUNCTION: SPEL 0x0049ae80
int HandleMessageOrMouse()
{
    MSG msg;
    if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
            exit(0);
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        return 0;
    }
    handle_mouse();
    return 0;
}
