// The wait screen with its progress bar. Original file: RED\Game\prog\Ovl_WaitScreen.cpp. The names are ours.
#ifndef OVL_WAITSCREEN_H
#define OVL_WAITSCREEN_H

#include "ovl_element.h"

class CHudElement;

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0d88
class COverlayWaitScreen : public COverlayElement
{
public:
    COverlayWaitScreen(CHudManager* manager); // 0x004706f0

    void Init();            // 0x004707d0
    void Exit() {}
    void Update(int state); // 0x00470940

private:
    // The name of the bar in overlay.ini, and its own. That they are members is a guess: the constructor does
    // not match when they are static in the file.
    static const char* const BAR;
    static const char* const NAME;

    CHudElement* m_bar;   // 0x18: OVL_PROGRESS_BAR
    bool m_isInitialized; // 0x1c: nothing reads it here
};

#pragma pack(pop)

#endif
