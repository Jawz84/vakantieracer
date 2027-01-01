// The lap and the race time. Original file: RED\Game\prog\Ovl_Statistics.cpp. The names are ours.
#ifndef OVL_STATISTICS_H
#define OVL_STATISTICS_H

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
    char m_unk0x18[0x24 - 0x18];
};

#pragma pack(pop)

#endif
