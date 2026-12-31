// The statistics screen of the HUD: the lap and the time of the race. Original file:
// RED\Game\prog\Ovl_Statistics.cpp. The names are ours.
#include <stdio.h>

#include "../davisupportlib/format.h"
#include "gm_clock.h"
#include "hud_string.h"
#include "hud_utils.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Ovl_Statistics.cpp"

// What is before 0x18 is not known yet.
class StatisticsOverlay
{
public:
    void UpdateLap();
    void SetVisible(bool isVisible);
    void SetState(int state);
    void Update();

private:
    char m_unk0x00[0x18];
    CHudString* m_lap;
    CHudObject* m_unk0x1c;
    CHudString* m_time;
};

std::string FormatTime(int time);
void SplitTime(int time, int* minutes, int* seconds, int* hundredths);

// Does not match yet (67.5%): after the first text is destroyed, the original still sets its pointer and
// lengths to zero, and keeps 0 in ebx; this source does neither. SetState needs the stub.
// STUB: SPEL 0x004700a0
void StatisticsOverlay::UpdateLap()
{
    m_lap->SetText(FormatString("Ronde %d/%d", g_lap + 1, g_lapCount));
    m_time->SetText(FormatTime(GetTimer(0)));
}

// FUNCTION: SPEL 0x004701a0
void StatisticsOverlay::SetVisible(bool isVisible)
{
    m_lap->SetVisible(isVisible);
    m_time->SetVisible(isVisible);
    m_unk0x1c->SetVisible(isVisible);
}

// FUNCTION: SPEL 0x004701d0
void StatisticsOverlay::SetState(int state)
{
    if (state == 0 || state == 5)
        SetVisible(false);
    else
        SetVisible(true);
    Update();
    UpdateLap();
}

// FUNCTION: SPEL 0x00470200
void StatisticsOverlay::Update()
{
    CheckPointer(m_lap, "Current Lap string not found in overlay", SOURCE, 103);
    CheckPointer(m_time, "RaceTimeValue string not found in overlay", SOURCE, 104);
    CheckPointer(m_unk0x1c, "RaceTime string not found in overlay", SOURCE, 105);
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
