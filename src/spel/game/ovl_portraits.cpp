// The portraits. Original file: RED\Game\prog\Ovl_Portraits.cpp. The names are ours.
//
// The checks and FatalError get the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x00563a39
// _Ios_init

// GLOBAL: SPEL 0x00563a38
// _Wios_init

#include "../davisupportlib/format.h"
#include "../dxdraw/initlib.h"
#include "../engine/math3d.h"
#include "../engine/timing.h"
#include "ai.h"
#include "hud_utils.h"
#include "ovl_portraits.h"
#include "overlay.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Ovl_Portraits.cpp"

// GLOBAL: SPEL 0x004e0cb4
static const float MOVE_TIME = 0.6f;
// GLOBAL: SPEL 0x004e0cb8
static const float MOVE_DEPTH = 0.03f;
// GLOBAL: SPEL 0x004e0cbc
static const float WINNER_FINISH_TIME = 1.2f;
// GLOBAL: SPEL 0x004e0cc0
static const float FINISH_TIME = 0.6f;
// GLOBAL: SPEL 0x004e0cc4
static const float FINISH_INTERVAL = 0.2f;
// GLOBAL: SPEL 0x004e0cc8
static const float FINISH_X = -0.4f;
// GLOBAL: SPEL 0x004e0ccc
static const float FINISH_STRING_X = 0.1f;
// GLOBAL: SPEL 0x004e0cd0
static const float FINISH_DEPTH = 0.4f;
// GLOBAL: SPEL 0x004e0ce4
static const char* const ELEMENT_NAME = "OVL_PORTRAIT_MGR";

// A place without a portrait.
// GLOBAL: SPEL 0x00563a40
static Vector3 g_noPosition = Vector3(10000.0f, 10000.0f, 10000.0f);

// FUNCTION: SPEL 0x0046c830
CPortrait::CPortrait(CHudManager* manager)
{
    m_manager = manager;
    m_state = PORTRAIT_RACES;
    m_element = NULL;
    m_firstPosition = Vector3(-1.0f, -1.0f, -1.0f);
    m_time = 0.0f;
    m_finishString = NULL;
}

// FUNCTION: SPEL 0x0046c880
void CPortrait::Init(const std::string& name, int place)
{
    m_element = m_manager->FindElement(name);
    CheckPointer(m_element, FormatString("Element %s not found", name.c_str()), std::string(SOURCE), 86);
    m_position = m_firstPosition = m_element->GetPosition();
    m_place = place;
}

// FUNCTION: SPEL 0x0046ca00
void CPortrait::Exit()
{
}

// FUNCTION: SPEL 0x0046ca10
void CPortrait::SetVisible(bool isVisible)
{
    if (m_element)
        m_element->SetVisible(isVisible);
}

// FUNCTION: SPEL 0x0046ca30
void CPortrait::SetPosition(Vector3 position)
{
    if (!m_element)
        FatalError("%s (%d) Element not initted yet!", SOURCE, 110);
    m_position = position;
    m_element->SetPosition(m_position);
}

// FUNCTION: SPEL 0x0046ca80
void CPortrait::StartMove(int place, Vector3 target)
{
    m_state = PORTRAIT_MOVES;
    m_newPlace = place;
    m_start = m_position;
    m_target = target;
    m_depthAngle = 0.0f;
    m_moveAngle = 0.0f;
    m_time = 0.0f;
}

// FUNCTION: SPEL 0x0046cad0
void CPortrait::StartFinish(int place, CHudString* finishString)
{
    Vector3 target(FINISH_X, 0.5f - 1.5f / (g_opponentCount + 1) * place, 0.0f);
    m_state = PORTRAIT_FINISHES;
    m_target = target;
    m_start = m_position;
    m_newPlace = place;
    m_depthAngle = 0.0f;
    m_moveAngle = 0.0f;
    m_finishString = finishString;
    m_stringStart = target;
    m_stringStart.x = 1.0f;
    m_stringTarget = target;
    m_stringTarget.x = FINISH_STRING_X;
    m_finishString->SetPosition(m_stringStart);
    if (place == 0)
        m_time = 0.0f;
    else
        m_time = -WINNER_FINISH_TIME - place * FINISH_INTERVAL;
    SetColor(HudColor(0xffffffff));
}

// FUNCTION: SPEL 0x0046cbe0
void CPortrait::SetPlace(int place, Vector3 position)
{
    if (place != m_place)
        StartMove(place, position);
}

// FUNCTION: SPEL 0x0046cc10
void CPortrait::Move()
{
    if (!m_element)
        FatalError("%s (%d) Element not initted yet!", SOURCE, 183);
    Vector3 distance = m_target - m_start;
    m_moveAngle += g_sineScale * 0.25f / (MOVE_TIME / g_timing.GetUnk0x0c());
    m_depthAngle += g_sineScale * 0.5f / (MOVE_TIME / g_timing.GetUnk0x0c());
    distance = distance * Sine(m_moveAngle);
    if (m_newPlace < m_place)
        distance.z = -(Sine(m_depthAngle) * MOVE_DEPTH);
    else
        distance.z = Sine(m_depthAngle) * MOVE_DEPTH;
    m_position = distance + m_start;
    m_element->SetPosition(m_position);
    m_time += g_timing.GetUnk0x0c();
    if (m_time >= MOVE_TIME)
    {
        m_place = m_newPlace;
        m_depthAngle = 0.0f;
        m_moveAngle = 0.0f;
        m_state = PORTRAIT_RACES;
        m_time = 0.0f;
        m_position = m_target;
        m_element->SetPosition(m_position);
    }
}

// The vectors are written out at some places because the code of the strings depends on how many inline
// functions the whole function calls. The brackets around the depth count as well.
// FUNCTION: SPEL 0x0046cdc0
void CPortrait::Finish()
{
    Vector3 rotation;
    Vector3 scale;
    if (!m_element)
        FatalError("%s (%d) Element not initted yet!", SOURCE, 230);
    float duration;
    if (m_newPlace == 0)
        duration = WINNER_FINISH_TIME;
    else
        duration = FINISH_TIME;
    m_time += g_timing.GetUnk0x0c();
    if (m_time < 0.0f)
        return;
    if (m_time >= duration)
    {
        m_element->SetPosition(m_target);
        m_element->SetRotation(Vector3(0.0f, 0.0f, 0.0f));
        return;
    }
    float steps = duration / g_timing.GetUnk0x0c();
    Vector3 distance(m_target.x - m_start.x, m_target.y - m_start.y, m_target.z - m_start.z);
    m_moveAngle += g_sineScale * 0.25f / steps;
    m_depthAngle += g_sineScale * 0.5f / steps;
    float sine = Sine(m_moveAngle);
    distance = distance * sine;
    distance.z = (Sine(m_depthAngle) * FINISH_DEPTH);
    m_position = Vector3(distance.x + m_start.x, distance.y + m_start.y, distance.z + m_start.z);
    m_element->SetPosition(m_position);
    if (m_newPlace == 0)
    {
        rotation = m_element->GetRotation();
        rotation.z += g_sineScale * 2.0f / steps;
        m_element->SetRotation(rotation);
        scale.y = scale.x = Sine(m_moveAngle) * 0.3f + 1.0f;
        scale.z = 1.0f;
        m_element->SetScale(scale);
    }
    CheckPointer(m_finishString, std::string("m_FinStrElement not initialised"), std::string(SOURCE), 283);
    Vector3 stringDistance(m_stringTarget.x - m_stringStart.x, m_stringTarget.y - m_stringStart.y,
                           m_stringTarget.z - m_stringStart.z);
    stringDistance = stringDistance * Sine(m_moveAngle);
    stringDistance.z = 0.0f;
    Vector3 position = stringDistance + m_stringStart;
    m_finishString->SetVisible(true);
    m_finishString->SetPosition(position);
}

// FUNCTION: SPEL 0x0046d1e0
void CPortrait::Update(int place, Vector3 position)
{
    switch (m_state)
    {
        case PORTRAIT_RACES:
            SetPlace(place, position);
            break;
        case PORTRAIT_MOVES:
            Move();
            break;
        case PORTRAIT_FINISHES:
            Finish();
            break;
        default:
            FatalError("%s (%d) Illegal state for portrait!", SOURCE, 312);
            break;
    }
}

// FUNCTION: SPEL 0x0046d240
void CPortrait::SetColor(const HudColor& color)
{
    if (!m_element)
        FatalError("%s (%d) Element not initted yet!", SOURCE, 321);
    m_element->SetColor(color);
}

// FUNCTION: SPEL 0x0046d280
COverlayPortraits::COverlayPortraits(CHudManager* manager) : COverlayElement(manager, ELEMENT_NAME)
{
    m_positionCount = 0;
    m_player = NULL;
    m_outline = NULL;
    m_isOutlineGettingLighter = true;
    m_outlineTime = 0.0f;
    m_positions = NULL;
    m_state = OVERLAY_WAIT_SCREEN;
}

// FUNCTION: SPEL 0x0046d710
void COverlayPortraits::CreatePositions()
{
    m_positionCount = g_opponentCount + 1;
    m_positions = new Vector3[m_positionCount];
    if (!m_positions)
        FatalError("%s (%d) Not enough memory for original position table!", SOURCE, 388);
    for (int i = 0; i < m_positionCount; i++)
        m_positions[i] = g_noPosition;
}

// FUNCTION: SPEL 0x0046d7a0
void COverlayPortraits::DeletePositions()
{
    if (m_positions)
        delete[] m_positions;
}

// FUNCTION: SPEL 0x0046d7b0
void COverlayPortraits::SetPosition(int place, Vector3 position)
{
    if (place < 0 || place >= m_positionCount)
        FatalError("%s (%d) Illegal index in OrigPosTable!a_PosIndex:%d, Size:%d", SOURCE, 426, place,
                   m_positionCount);
    m_positions[place] = position;
}

// FUNCTION: SPEL 0x0046d800
Vector3 COverlayPortraits::GetPosition(int place)
{
    if (place < 0 || place >= m_positionCount)
        FatalError("%s (%d) Illegal index in OrigPosTable!a_Position:%d, Size:%d", SOURCE, 437, place,
                   m_positionCount);
    if (m_positions[place] == g_noPosition)
        FatalError("%s (%d) Trying to get a position from the m_OrigPosTable that is not valid!Pos: %d, Size: %d",
                   SOURCE, 444, place, m_positionCount);
    return m_positions[place];
}

// SYNTHETIC: SPEL 0x0046e940
// ??_GCOverlayPortraits@@UAEPAXI@Z

// SYNTHETIC: SPEL 0x0046e960
// ??1COverlayPortraits@@UAE@XZ

// TEMPLATE: SPEL 0x0046ea10
// ??1?$Container@PAVCPortrait@@@@QAE@XZ

// VTABLE: SPEL 0x004e0d0c
// class Container<CPortrait *>
