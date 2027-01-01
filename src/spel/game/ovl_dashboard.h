// The dashboard. Original file: RED\Game\prog\Ovl_Dashboard.cpp. The names are ours.
#ifndef OVL_DASHBOARD_H
#define OVL_DASHBOARD_H

#include "ovl_element.h"

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0c94
class COverlayDashboard : public COverlayElement
{
public:
    COverlayDashboard(CHudManager* manager); // 0x0046b9d0

    void Init();            // 0x0046bcf0
    void Exit() {}
    void Update(int state); // 0x0046c280

private:
    char m_unk0x18[0x54 - 0x18];
};

#pragma pack(pop)

#endif
