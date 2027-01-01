// The portraits. Original file: RED\Game\prog\Ovl_Portraits.cpp. The names are ours.
#ifndef OVL_PORTRAITS_H
#define OVL_PORTRAITS_H

#include "ovl_element.h"

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0cfc
class COverlayPortraits : public COverlayElement
{
public:
    COverlayPortraits(CHudManager* manager); // 0x0046d280

    void Init();            // 0x0046dd40
    void Exit();            // 0x0046dfe0
    void Update(int state); // 0x0046e850

private:
    char m_unk0x18[0x49 - 0x18];
};

#pragma pack(pop)

#endif
