// The messages over the race, such as the pause. Original file: RED\Game\prog\Ovl_Requestors.cpp. The names are ours.
#ifndef OVL_REQUESTORS_H
#define OVL_REQUESTORS_H

#include "hud_string.h"
#include "ovl_element.h"

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0d50
class COverlayRequestors : public COverlayElement
{
public:
    COverlayRequestors(CHudManager* manager); // 0x0046ead0

    void Init();            // 0x0046ebc0
    void Exit() {}
    void Update(int state); // 0x0046f570

private:
    CHudElement* m_body;            // 0x18: OVL_REQUESTOR_BODY
    CHudElement* m_frozenFrame;     // 0x1c: OVL_FROZEN_FRAME
    CHudElement* m_turnaroundFrame; // 0x20: OVL_TURNAROUND_FRAME
    CHudString* m_pauseHeader;      // 0x24: STRING_PAUZE_HEADER
    CHudString* m_pauseText;        // 0x28: STRING_PAUZE_TEXT
    CHudString* m_quitHeader;       // 0x2c: STRING_QUIT_HEADER
    CHudString* m_quitText;         // 0x30: STRING_QUIT_TEXT
    CHudString* m_gameText;         // 0x34: STRING_GAME_TEXT
    CHudString* m_raceOver;         // 0x38: STRING_RACE_OVER
    CHudString* m_totalLoss;        // 0x3c: STRING_TOTAL_LOSS
    CHudString* m_arrested;         // 0x40: STRING_ARRESTED
    float m_fadeTime;               // 0x44: of the frozen frame, in seconds
    float m_fadeStart;              // 0x48
    int m_fadeState;                // 0x4c
    float m_gameTextStart;          // 0x50
    int m_message;                  // 0x54: the number of the game text, or -1
};

#pragma pack(pop)

#endif
