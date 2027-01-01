// Checks that stop the program. Original file: C:\work\sound_lib\misc.cpp. The functions before
// ClipValue lie between csndeng.cpp and it, so for these the file is a guess. The name ClipValue is
// in its message, the others are ours.
#include "misc.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string> // the original has its start-up function here (0x00472c30)
#include <windows.h>

#include "../dxdraw/initlib.h"

extern HWND g_window;                 // 0x0058b46c
int HandleMessages();                 // 0x0049ae00
void SetLog(int target, int enabled); // 0x00491450
void CloseDirectDraw();               // 0x00491510
void ShowAssertion(const char* text);

// FUNCTION: SPEL 0x00472b00
void CheckRange(int value, int minimum, int maximum, const char* file, int line)
{
    char text[256];
    if (value < minimum || value > maximum)
    {
        sprintf(text, "Value out of range in \nFile: %s\nLine %d.\n Value:%d, Range: (%d - %d)", file, line, value,
                minimum, maximum);
        ShowAssertion(text);
    }
}

// FUNCTION: SPEL 0x00472b50
void Check(int condition, const char* format, ...)
{
    char text[256];
    if (!condition)
    {
        va_list args;
        va_start(args, format);
        vsprintf(text, format, args);
        ShowAssertion(text);
    }
}

// FUNCTION: SPEL 0x00472b90
void ShowAssertion(const char* text)
{
    SetLog(0, 1);
    Log("%s\n", text);
    ShowWindow(g_window, SW_MINIMIZE);
    while (HandleMessages())
        ;
    MessageBoxEx(0, text, "Assertion failure", MB_ICONERROR | MB_SETFOREGROUND, 0);
    CloseDirectDraw();
    exit(0);
}

// FUNCTION: SPEL 0x00472bf0
void ClipValue(int* value, int minimum, int maximum)
{
    Check(value != 0, "%s (%d) NULL pointer passed to ClipValue!", "C:\\work\\sound_lib\\misc.cpp", 157);
    if (*value < minimum)
        *value = minimum;
    if (*value > maximum)
        *value = maximum;
}

// SYNTHETIC: SPEL 0x00472c30
// $CRT_CPP_Initializer
