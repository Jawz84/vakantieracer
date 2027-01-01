// The wait screen with its progress bar. Original file: RED\Game\prog\Ovl_WaitScreen.cpp. The names are ours.
#ifndef OVL_WAITSCREEN_H
#define OVL_WAITSCREEN_H

#include "ovl_element.h"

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
    char m_unk0x18[0x1d - 0x18];
};

#pragma pack(pop)

#endif
