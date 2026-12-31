// The progress bar while a race is loaded. Each step of the loading has its part of the whole time in
// an INI file, and with the setting CALCULATE the game measures those parts again. Original file:
// RED\Game\prog\gfx_pbar.cpp. The names are ours, except g_nr_times_called, which is in the messages.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <windows.h>

#include "../dxdraw/clipblit.h"
#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "../dxdraw/rcpcx.h"
#include "../dxdraw/sprite.h"
#include "../dxdraw/surface.h"
#include "../engine/d3dev.h"
#include "gfx_main.h"
#include "gm_config.h"
#include "overlay.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\gfx_pbar.cpp"

const int MAX_STEPS = 1000;
const int PROGRESS_BAR_ITEM = 14; // of g_overlayItems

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

// How far the loading is, in percent.
// GLOBAL: SPEL 0x0051f3a4
int g_progress = 0;

void ShowFrame(); // 0x00439c20
void ShowWaitScreen();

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

// The next step of the loading: measures when it is reached, or shows how far the loading is.
// main.cpp calls it handle_progress_bar in a message. It does not match yet, only because g_overlay is
// not defined anywhere.
// FUNCTION: SPEL 0x0042e2c0
void ShowNextStep()
{
    if (g_isMeasuring)
    {
        if (g_nr_times_called < 0 || g_nr_times_called >= MAX_STEPS)
            FatalError("%s (%d) g_nr_times_called incorrect: %d!", SOURCE, 226, g_nr_times_called);
        g_stepTimes[g_nr_times_called] = GetTickCount() - g_loadStart;
        g_nr_times_called++;
    }
    else
    {
        if (g_nr_times_called < 0 || g_nr_times_called >= MAX_STEPS)
            FatalError("%s (%d) g_nr_times_called incorrect: %d!", SOURCE, 241, g_nr_times_called);
        int percent = g_stepPercents[g_nr_times_called];
        if (percent < 0)
            percent = 0;
        else if (percent > 100)
            percent = 100;
        g_progress = percent;
        ShowWaitScreen();
        int error = GetDevice()->BeginScene();
        if (error)
            FatalError(" %s(%d) : D3DError Begin Scene : %s\n", SOURCE, 262, GetDirect3DError(error));
        g_overlay.Draw();
        error = GetDevice()->EndScene();
        if (error)
            FatalError(" %s(%d) : D3DError End Scene : %s\n", SOURCE, 267, GetDirect3DError(error));
        ShowFrame();
        g_nr_times_called++;
    }
}

// The picture of the stage, over the whole screen.
// FUNCTION: SPEL 0x0042e3d0
void ShowWaitScreen()
{
    int width, height;
    GetPictureSize(g_waitScreens[g_stage], &width, &height);
    DrawWaitScreen(SCREEN_BUFFER, g_stage);
    StretchScreen(SCREEN_BUFFER, SCREEN_BACK, 0, 0, width, height, 0, 0, g_screenWidth, g_screenHeight, 0);
}

// Nothing calls it. A bug of the original: it takes the place with the resolution as the first index
// of g_overlayItems, which has only two tables, for 256 colors and for high color.
// FUNCTION: SPEL 0x0042e440
void ShowProgressBar(int percent)
{
    int animation = g_overlayItems[!g_isPaletteMode][PROGRESS_BAR_ITEM].m_animation;
    int x = g_overlayItems[g_resolution][PROGRESS_BAR_ITEM].m_x;
    int y = g_overlayItems[g_resolution][PROGRESS_BAR_ITEM].m_y;
    int image = GetFrameImage(SOURCE, 317, animation, 0);
    IDirectDrawSurface* surface = g_images[image].m_surface;
    int width = g_images[image].m_width;
    int height = g_images[image].m_height;
    int filled = width * percent / 100;
    if (filled <= 1)
        filled = 2;
    if (filled > width)
        filled = width;
    ShowWaitScreen();
    if (percent > 0)
        CopySurface(surface, g_backSurface, 0, 0, filled, height - 1, x, y, x + filled, y + height - 1, 0);
    ShowBackScreen();
}
