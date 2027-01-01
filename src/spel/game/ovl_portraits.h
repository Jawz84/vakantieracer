// The portraits. Original file: RED\Game\prog\Ovl_Portraits.cpp. The names are ours.
#ifndef OVL_PORTRAITS_H
#define OVL_PORTRAITS_H

#include "hud_manager.h"
#include "ovl_element.h"

class CPortrait; // 0x6c bytes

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
    void DeletePositions(); // 0x0046d7a0

    CPortrait* m_player;               // 0x18
    Container<CPortrait*> m_opponents; // 0x1c
    Container<CHudString*> m_places;   // 0x24: the texts "STRING_FINISH_POS_%d"
    CHudElement* m_outline;            // 0x2c: around the portrait of the player
    CHudList<CHudObject*> m_objects;   // 0x30
    bool m_isOutlineGettingLighter;    // 0x38
    float m_outlineTime;               // 0x39
    int m_state;                       // 0x3d: the OverlayState of the last Update
    Vector3* m_positions;              // 0x41: where a portrait is for each place in the race
    int m_positionCount;               // 0x45
};

#pragma pack(pop)

#endif
