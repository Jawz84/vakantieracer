// The messages over the race, such as the pause. Original file: RED\Game\prog\Ovl_Requestors.cpp. The names are ours.
#ifndef OVL_REQUESTORS_H
#define OVL_REQUESTORS_H

#include "hud_string.h"
#include "ovl_element.h"

// What the frozen frame does.
enum FadeState
{
    FADE_IN,
    FADE_OUT,
    FADE_NONE
};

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
    void FadeIn();             // 0x0046f090
    void FadeOut();            // 0x0046f140
    void StartFade();          // 0x0046f1f0
    void UpdateFrozenFrame();  // 0x0046f210
    void UpdateGameText();     // 0x0046f260
    void ShowState(int state); // 0x0046f3f0
    void CheckElements();      // 0x0046f590

    // The names of the parts in overlay.ini, and its own. That they are members is a guess: the constructor
    // does not match when they are static in the file.
    static const char* const BODY;
    static const char* const FROZEN_FRAME;
    static const char* const TURNAROUND_FRAME;
    static const char* const NAME;
    static const char* const PAUSE_HEADER;
    static const char* const PAUSE_TEXT;
    static const char* const QUIT_HEADER;
    static const char* const QUIT_TEXT;
    static const char* const GAME_TEXT;
    static const char* const RACE_OVER;
    static const char* const TOTAL_LOSS;
    static const char* const ARRESTED;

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
    int m_fadeState;                // 0x4c: a FadeState
    float m_gameTextStart;          // 0x50
    int m_message;                  // 0x54: the number of the game text, or -1
};

#pragma pack(pop)

#endif
