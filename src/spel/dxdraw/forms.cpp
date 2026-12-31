// The controls in a window. Original file: C:\libraries\dxdraw\Forms.cpp. The names dispatch_form_message and
// get_control_index are original, the others are ours. Nothing in the game makes a control.
#include <windows.h>

#include "forms.h"
#include "initlib.h"

#define SOURCE "C:\\libraries\\dxdraw\\Forms.cpp"

struct FormControl
{
    int m_unk0x00[2];
    int m_type; // its place in g_formControlTypes; -1 ends the list
    int m_unk0x0c[3];
    HWND m_window;
};

struct FormControlType
{
    bool m_isUsed;
    int m_unk0x04[5];
    WNDPROC m_handleMessage;
};

int get_control_index(HWND window); // 0x0049c6c0

// GLOBAL: SPEL 0x0059ae70
FormControl* g_formControls = 0;

// GLOBAL: SPEL 0x0059ae74
int g_visibleScreen = 0;

// The number is a guess: up to the next variable that is known there is room for 31.
// GLOBAL: SPEL 0x0059ae78
FormControlType g_formControlTypes[20] = {0};

// Lets the control answer the message itself.
// FUNCTION: SPEL 0x0049c630
LRESULT dispatch_form_message(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    int type = g_formControls[get_control_index(window)].m_type;
    if (type != -1 && g_formControlTypes[type].m_isUsed)
    {
        if (g_formControlTypes[type].m_handleMessage)
            return g_formControlTypes[type].m_handleMessage(window, message, wParam, lParam);
    }
    else
    {
        FatalError(" %s(%d) : (dispatch_form_message) Unused control type found (%d) ", SOURCE, 60, type);
    }
    return 0;
}

// FUNCTION: SPEL 0x0049c6b0
int GetVisibleScreen()
{
    return g_visibleScreen;
}

// FUNCTION: SPEL 0x0049c6c0
int get_control_index(HWND window)
{
    for (int i = 0; g_formControls[i].m_type != -1; i++)
    {
        if (g_formControls[i].m_window == window)
            return i;
    }
    FatalError(" %s(%d) : (get_control_index) window isn't a control (%d) ", SOURCE, 751, window);
    return -1;
}
