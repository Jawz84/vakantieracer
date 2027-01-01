// The dashboard. Original file: RED\Game\prog\Ovl_Dashboard.cpp. The names are ours.
#ifndef OVL_DASHBOARD_H
#define OVL_DASHBOARD_H

#include "hud_object.h"
#include "ovl_element.h"

#pragma pack(push, 1)

// The counter of the sunnies. Its digits turn to the next number.
class CSunnyCounter
{
public:
    CSunnyCounter(); // 0x0046b4b0

    void Init(CHudManager* manager); // 0x0046b500
    void Update(int state);          // 0x0046b9a0: an OverlayState

private:
    void SetCount(int count);        // 0x0046b6f0
    void Turn();                     // 0x0046b7a0
    void SetVisible(bool isVisible); // 0x0046b970

    enum
    {
        DIGIT_COUNT = 4
    };

    // The names of the parts in overlay.ini. That they are members is a guess: the constructor of the
    // dashboard does not match when they are static in the file.
    static const char* const DIGITS[DIGIT_COUNT];
    static const char* const SOUND;

    CHudList<CHudElement*> m_digits;
    float m_digitAngle; // from one number to the next
    int m_count;        // what the digits show
    int m_target;       // what the player has
    int m_sample;       // the number of the sound "SUNNIES"
    float m_turned;     // how far the last digit has turned to the next number
};

// VTABLE: SPEL 0x004e0c94
class COverlayDashboard : public COverlayElement
{
public:
    COverlayDashboard(CHudManager* manager); // 0x0046b9d0

    void Init();            // 0x0046bcf0
    void Exit() {}
    void Update(int state); // 0x0046c280

private:
    void FindObjects();              // 0x0046bb00
    Vector3 GetIndicatorRotation();  // 0x0046c100
    Vector3 GetDamageRotation();     // 0x0046c170
    Vector3 GetTurboRotation();      // 0x0046c1d0
    void SetVisible(bool isVisible); // 0x0046c230

    enum
    {
        OBJECT_COUNT = 7
    };

    static const char* const OBJECTS[OBJECT_COUNT];
    static const char* const DAMAGE;
    static const char* const TURBO;
    static const char* const INDICATOR;
    static const char* const NAME;

    CSunnyCounter m_sunnies;         // 0x18
    CHudElement* m_damage;           // 0x34: OVL_SPEED_DAMAGE
    CHudElement* m_turbo;            // 0x38: OVL_SPEED_TURBO
    CHudElement* m_indicator;        // 0x3c: OVL_SPEED_INDICATOR
    CHudList<CHudObject*> m_objects; // 0x40: the other ones
    float m_indicatorAngle;          // 0x48: how far each of the three turns at most
    float m_damageAngle;             // 0x4c
    float m_turboAngle;              // 0x50
};

#pragma pack(pop)

#endif
