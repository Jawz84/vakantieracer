// The lap and the race time. Original file: RED\Game\prog\Ovl_Statistics.cpp. The names are ours.
#ifndef OVL_STATISTICS_H
#define OVL_STATISTICS_H

#include "hud_string.h"
#include "ovl_element.h"

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0d70
class COverlayStatistics : public COverlayElement
{
public:
    COverlayStatistics(CHudManager* manager); // 0x0046fdf0

    void Init();            // 0x0046fed0
    void Exit() {}
    void Update(int state); // 0x004701d0

private:
    void UpdateText();               // 0x004700a0
    void SetVisible(bool isVisible); // 0x004701a0
    void CheckElements();            // 0x00470200

    // The names of the parts in overlay.ini, and its own. That they are members is a guess: the constructor
    // does not match when they are static in the file.
    static const char* const LAP;
    static const char* const TIME_LABEL;
    static const char* const TIME;
    static const char* const NAME;

    CHudString* m_lap;       // 0x18: STRING_CUR_LAP
    CHudString* m_timeLabel; // 0x1c: STRING_RACE_TIME
    CHudString* m_time;      // 0x20: STRING_RACE_TIME_VALUE
};

#pragma pack(pop)

#endif
