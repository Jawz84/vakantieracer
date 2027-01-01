// The portraits. Original file: RED\Game\prog\Ovl_Portraits.cpp. The names are ours.
#ifndef OVL_PORTRAITS_H
#define OVL_PORTRAITS_H

#include "hud_manager.h"
#include "ovl_element.h"

// What a portrait does.
enum PortraitState
{
    PORTRAIT_RACES,
    PORTRAIT_MOVES,
    PORTRAIT_FINISHES
};

// The portrait of one driver.
class CPortrait
{
public:
    CPortrait(CHudManager* manager); // 0x0046c830

    void Init(const std::string& name, int place);         // 0x0046c880
    void Exit();                                           // 0x0046ca00
    void SetVisible(bool isVisible);                       // 0x0046ca10
    void SetPosition(Vector3 position);                    // 0x0046ca30
    void StartMove(int place, Vector3 target);             // 0x0046ca80
    void StartFinish(int place, CHudString* finishString); // 0x0046cad0
    void SetPlace(int place, Vector3 position);            // 0x0046cbe0
    void Move();                                           // 0x0046cc10
    void Finish();                                         // 0x0046cdc0
    void Update(int place, Vector3 position);              // 0x0046d1e0
    void SetColor(const HudColor& color);                  // 0x0046d240

    Vector3 GetFirstPosition() const { return m_firstPosition; }
    const Vector3& GetPosition() const { return m_position; }

private:
    CHudManager* m_manager;
    CHudElement* m_element;
    CHudString* m_finishString; // the time of the driver: m_FinStrElement in the original
    Vector3 m_firstPosition;    // 0x0c: the one in overlay.ini
    Vector3 m_position;         // 0x18
    Vector3 m_start;            // 0x24: of a move
    Vector3 m_target;           // 0x30
    Vector3 m_stringStart;      // 0x3c
    Vector3 m_stringTarget;     // 0x48
    int m_state;                // 0x54: a PortraitState
    int m_place;                // 0x58: in the race
    int m_newPlace;             // 0x5c
    float m_time;               // 0x60: since the start of a move
    float m_moveAngle;          // 0x64: goes to a quarter of a turn
    float m_depthAngle;         // 0x68: goes to half a turn
};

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
    void AddPlaceArrow();                                              // 0x0046d3e0
    std::string GetElementName(int car);                               // 0x0046d5a0
    void CreatePositions();                                            // 0x0046d710
    void DeletePositions();                                            // 0x0046d7a0
    void SetPosition(int place, Vector3 position);                     // 0x0046d7b0
    Vector3 GetPosition(int place);                                    // 0x0046d800
    void PlacePortraits();                                             // 0x0046d8b0
    void AddPortraits();                                               // 0x0046d940
    void FindOutline();                                                // 0x0046dbb0
    void DeletePortraits();                                            // 0x0046df80
    int Fade(int value, int low, int high, float steps);               // 0x0046e000
    void UpdateOutline();                                              // 0x0046e060
    void SetPortraitsVisible(bool isVisible);                          // 0x0046e1d0
    void SetObjectsVisible(bool isVisible);                            // 0x0046e210
    std::string FormatTime(int time);                                  // 0x0046e250
    void SplitTime(int time, int* minutes, int* seconds, int* tenths); // 0x0046e360
    void UpdateTimes();                                                // 0x0046e3e0
    void StartFinish();                                                // 0x0046e770
    void SetState(int state);                                          // 0x0046e7d0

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
