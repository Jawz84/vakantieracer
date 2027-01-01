// The lap and the race time. Original file: RED\Game\prog\Ovl_Statistics.cpp. The names are ours.
#include <stdio.h>

#include "../davisupportlib/format.h"
#include "gm_clock.h"
#include "hud_utils.h"
#include "overlay.h"
#include "ovl_statistics.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Ovl_Statistics.cpp"

std::string FormatTime(int time);
void SplitTime(int time, int* minutes, int* seconds, int* hundredths);

// GLOBAL: SPEL 0x004e0d60
const char* const COverlayStatistics::LAP = "STRING_CUR_LAP";
// GLOBAL: SPEL 0x004e0d64
const char* const COverlayStatistics::TIME_LABEL = "STRING_RACE_TIME";
// GLOBAL: SPEL 0x004e0d68
const char* const COverlayStatistics::TIME = "STRING_RACE_TIME_VALUE";
// GLOBAL: SPEL 0x004e0d6c
const char* const COverlayStatistics::NAME = "OVL_STATISTICS";

// FUNCTION: SPEL 0x0046fdf0
COverlayStatistics::COverlayStatistics(CHudManager* manager) : COverlayElement(manager, NAME)
{
}

// FUNCTION: SPEL 0x0046fed0
void COverlayStatistics::Init()
{
    m_lap = m_manager->FindString(LAP);
    m_timeLabel = m_manager->FindString(TIME_LABEL);
    m_time = m_manager->FindString(TIME);
    CheckElements();
    UpdateText();
}

// FUNCTION: SPEL 0x004700a0
void COverlayStatistics::UpdateText()
{
    m_lap->SetText(FormatString("Ronde %d/%d", g_lap + 1, g_lapCount));
    std::string time = FormatTime(GetTimer(0));
    m_time->SetText(time);
}

// FUNCTION: SPEL 0x004701a0
void COverlayStatistics::SetVisible(bool isVisible)
{
    m_lap->SetVisible(isVisible);
    m_time->SetVisible(isVisible);
    m_timeLabel->SetVisible(isVisible);
}

// FUNCTION: SPEL 0x004701d0
void COverlayStatistics::Update(int state)
{
    if (state == OVERLAY_WAIT_SCREEN || state == OVERLAY_FINISH)
        SetVisible(false);
    else
        SetVisible(true);
    CheckElements();
    UpdateText();
}

// FUNCTION: SPEL 0x00470200
void COverlayStatistics::CheckElements()
{
    CheckPointer(m_lap, "Current Lap string not found in overlay", SOURCE, 103);
    CheckPointer(m_time, "RaceTimeValue string not found in overlay", SOURCE, 104);
    CheckPointer(m_timeLabel, "RaceTime string not found in overlay", SOURCE, 105);
}

// FUNCTION: SPEL 0x00470540
std::string FormatTime(int time)
{
    int minutes;
    int seconds;
    int hundredths;
    SplitTime(time, &minutes, &seconds, &hundredths);
    char text[12];
    _snprintf(text, 11, "%02d:%02d:%d", minutes, seconds, hundredths);
    text[11] = 0;
    return text;
}

// A time in milliseconds as minutes, seconds and hundredths.
// FUNCTION: SPEL 0x00470650
void SplitTime(int time, int* minutes, int* seconds, int* hundredths)
{
    int value = time / 60000;
    *minutes = value;
    time -= value * 60000;
    value = time / 1000;
    *seconds = value;
    time -= value * 1000;
    *hundredths = time / 100;
}

// SYNTHETIC: SPEL 0x004706c0
// $CRT_CPP_Initializer
