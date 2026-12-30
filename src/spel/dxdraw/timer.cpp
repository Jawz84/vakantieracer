// The timers of Windows that call a function. The functions lie between Bmp.cpp and Mouse.cpp; the name of the
// file is a guess and the other names are ours.
#include <windows.h>

struct WindowsTimer
{
    int m_id;
    int m_interval;
    void (*m_callback)();
};

extern HWND g_window; // 0x0058b46c

// GLOBAL: SPEL 0x0059ab90
WindowsTimer* g_windowsTimers = 0;

// GLOBAL: SPEL 0x0059ab94
int g_timerCount = 0;

// GLOBAL: SPEL 0x0059ab98
int g_timersAreReady = 0;

// A bug of the original: m_id is already -1 when KillTimer gets it, so the timer of Windows goes on.
// FUNCTION: SPEL 0x0049bc00
int StopTimer(int id)
{
    if (!g_timersAreReady)
        return 0;
    for (int i = 0; i < g_timerCount; i++)
    {
        if (g_windowsTimers[i].m_id == id)
        {
            g_windowsTimers[i].m_id = -1;
            g_windowsTimers[i].m_interval = -1;
            g_windowsTimers[i].m_callback = 0;
            KillTimer(g_window, g_windowsTimers[i].m_id);
        }
    }
    return 0;
}

// FUNCTION: SPEL 0x0049bc80
int StopTimers()
{
    if (!g_timersAreReady)
        return 0;
    for (int i = 0; i < g_timerCount; i++)
    {
        if (g_windowsTimers[i].m_id != -1 && g_windowsTimers[i].m_interval != -1 && g_windowsTimers[i].m_callback)
            StopTimer(g_windowsTimers[i].m_id);
    }
    return 0;
}

// FUNCTION: SPEL 0x0049bce0
int RunTimer(int id)
{
    if (!g_timersAreReady)
        return 0;
    for (int i = 0; i < g_timerCount; i++)
    {
        if (g_windowsTimers[i].m_id == id && g_windowsTimers[i].m_interval != -1 && g_windowsTimers[i].m_callback)
            g_windowsTimers[i].m_callback();
    }
    return 0;
}
