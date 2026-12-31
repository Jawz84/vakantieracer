// The progress bar while a race is loaded. Each step of the loading has its part of the whole time in
// an INI file, and with the setting CALCULATE the game measures those parts again. Original file:
// RED\Game\prog\gfx_pbar.cpp. The names are ours, except g_nr_times_called, which is in the messages.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <windows.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "gm_config.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\gfx_pbar.cpp"

const int MAX_STEPS = 1000;

// When each step was reached, in milliseconds after the start.
// GLOBAL: SPEL 0x0051d454
int g_stepTimes[MAX_STEPS];

// GLOBAL: SPEL 0x0051e3f4
int g_loadStart;

// GLOBAL: SPEL 0x0051e3f8
int g_nr_times_called;

// GLOBAL: SPEL 0x0051e3fc
int g_stepPercents[MAX_STEPS];

// GLOBAL: SPEL 0x0051f39c
int g_isProgressStarted = 0;

// GLOBAL: SPEL 0x0051f3a0
int g_isMeasuring = 0;

// FUNCTION: SPEL 0x0042e050
void ReadSteps()
{
    set_ini_filename(g_configFiles.Find("System Settings")->c_str());
    g_isMeasuring = read_ini_value_setting("PROGRESS", "CALCULATE");
    int count = read_ini_value_setting("PROGRESS", "COUNT");
    if (count < 0 || count > MAX_STEPS)
        FatalError("%s (%d) nr_percents read incorrect: %d!", SOURCE, 71, count);
    for (int i = 0; i < count; i++)
    {
        char key[64];
        wsprintf(key, "percent%d", i);
        g_stepPercents[i] = read_ini_value_setting("PROGRESS", key);
    }
}

// FUNCTION: SPEL 0x0042e110
void WriteSteps()
{
    set_ini_filename(g_configFiles.Find("System Settings")->c_str());
    write_ini_value_setting("PROGRESS", "COUNT", g_nr_times_called);
    if (g_nr_times_called < 0 || g_nr_times_called > MAX_STEPS)
        FatalError("%s (%d) g_nr_times_called incorrect: %d!", SOURCE, 107, g_nr_times_called);
    for (int i = 0; i < g_nr_times_called; i++)
    {
        char key[64];
        wsprintf(key, "percent%d", i);
        write_ini_value_setting("PROGRESS", key, g_stepPercents[i]);
    }
}

// FUNCTION: SPEL 0x0042e1c0
void StartProgress()
{
    g_isProgressStarted = 1;
    g_loadStart = GetTickCount();
    g_nr_times_called = 0;
    ReadSteps();
}

// FUNCTION: SPEL 0x0042e1f0
void EndProgress()
{
    if (!g_isProgressStarted)
        FatalError("%s (%d) Progress clock wasn't initted!", SOURCE, 161);
    if (g_isMeasuring)
    {
        if (g_nr_times_called < 0 || g_nr_times_called > MAX_STEPS)
            FatalError("%s (%d) g_nr_times_called incorrect: %d!", SOURCE, 172, g_nr_times_called);
        int time = GetTickCount() - g_loadStart;
        for (int i = 0; i < g_nr_times_called; i++)
        {
            int percent = (int)(100.0 / time * g_stepTimes[i]);
            if (percent < 0)
                percent = 0;
            else if (percent > 100)
                percent = 100;
            g_stepPercents[i] = percent;
        }
        WriteSteps();
    }
    g_isProgressStarted = 0;
}
