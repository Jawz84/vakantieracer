// Messages. Original file: Initlib.cpp of Davilex's dxdraw library. The functions lie between
// Light.cpp and it. The names are ours.
#include "initlib.h"

#include <stdio.h>
#include <windows.h>

// GLOBAL: SPEL 0x0050a9c8
int g_screenWidth = 640;

// GLOBAL: SPEL 0x0050a9cc
int g_screenHeight = 480;

// GLOBAL: SPEL 0x0058b46c
HWND g_window = 0;

// GLOBAL: SPEL 0x0058b4b0
int g_logEnabled = 0;

// 0 for debug.txt, 1 for the debugger.
// GLOBAL: SPEL 0x0058b4b4
int g_logTarget = 0;

int HandleMessages(); // 0x0049ae00

// FUNCTION: SPEL 0x00491450
void SetLog(int target, int enabled)
{
    g_logEnabled = enabled;
    g_logTarget = target;
}

// Writes a line to the log. For the debugger it sends the buffer without filling it.
// FUNCTION: SPEL 0x00491470
void Log(const char* format, ...)
{
    char text[1024];
    if (g_logEnabled == 1)
    {
        switch (g_logTarget)
        {
        case 0:
        {
            FILE* file = fopen("debug.txt", "at+");
            if (file)
            {
                va_list args;
                va_start(args, format);
                text[1023] = 0;
                _vsnprintf(text, 1023, format, args);
                fprintf(file, text);
                fclose(file);
            }
            break;
        }
        case 1:
            OutputDebugString(text);
            break;
        }
    }
}

// The comparison needs this stub: FatalError calls two functions that are not written yet.
// STUB: SPEL 0x00491510
void CloseDirectDraw()
{
}

// Shows the message and stops the program.
// FUNCTION: SPEL 0x00491620
void FatalError(const char* format, ...)
{
    char text[400];
    va_list args;
    va_start(args, format);
    vsprintf(text, format, args);
    SetLog(0, 1);
    Log("[%d] %s\n", 0, text);
    ShowWindow(g_window, SW_MINIMIZE);
    while (HandleMessages())
        ;
    MessageBoxEx(0, text, "Fout", MB_ICONERROR | MB_SETFOREGROUND, 0);
    ExitProcess(1);
    CloseDirectDraw();
    exit(0);
}
