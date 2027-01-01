// The messages over the race, such as the pause. Original file: RED\Game\prog\Ovl_Requestors.cpp. The names are ours.
#ifndef OVL_REQUESTORS_H
#define OVL_REQUESTORS_H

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
    char m_unk0x18[0x58 - 0x18];
};

#pragma pack(pop)

#endif
