// The objects beside and on the road. Original file: RED\Game\prog\tob_main.cpp. Everything up to
// 0x0043eec0 and from 0x0043fca0 on lies in files whose names are not known; it is here because the
// table of this file with the functions for each type of object uses it. The names are ours.
//
// The number in a name is the type, the row of the table at 0x004fe390. It has two functions for a
// type: the handler, and one for a collision, which here only returns 1.
#include <iostream>

// GLOBAL: SPEL 0x0054d33d
// _Ios_init

// GLOBAL: SPEL 0x0054d33c
// _Wios_init

#include "../engine/ifc_main.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "car_data.h"
#include "gm_clock.h"
#include "plr_car.h"
#include "plr_main.h"
#include "tob_main.h"

int FlyObject(int object, int, float height);
int RollObject(int object, int angle);
void RemoveSpeedCamera(int object);

// GLOBAL: SPEL 0x0054d334
bool g_isBonusInvulnerable = false;

// FUNCTION: SPEL 0x0043d000
int CollideType23(int)
{
    return 1;
}

// Nothing calls these ten. They look like what a bonus gives, and what ends it.
// FUNCTION: SPEL 0x0043d040
void GiveMoney()
{
    AddMoney(1000);
}

// FUNCTION: SPEL 0x0043d050
void EndMoney()
{
}

// FUNCTION: SPEL 0x0043d060
void GiveRepair()
{
    SubtractUnk0x0054cff8(30);
}

// FUNCTION: SPEL 0x0043d070
void EndRepair()
{
}

// FUNCTION: SPEL 0x0043d080
void GiveUnk0x0054d00c()
{
    AddUnk0x0054d00c(10);
}

// FUNCTION: SPEL 0x0043d090
void EndUnk0x0054d00c()
{
}

// FUNCTION: SPEL 0x0043d0a0
void GiveTime()
{
    SetTimerLimit(0, GetTimer(0) + 10000);
}

// FUNCTION: SPEL 0x0043d0c0
void EndTime()
{
}

// FUNCTION: SPEL 0x0043d0d0
void GiveUnk0x0054d010()
{
    AddUnk0x0054d010(10);
}

// FUNCTION: SPEL 0x0043d0e0
void EndUnk0x0054d010()
{
}

// FUNCTION: SPEL 0x0043d260
void TurnBonus(int object)
{
    g_objectTypes[g_objects[object].m_type].Turn(g_objects[object].GetTurnSpeed());
}

// FUNCTION: SPEL 0x0043d4e0
int CollideType25(int)
{
    return 1;
}

inline void ExtendTimer(int index, float seconds)
{
    float limit = g_timers[CheckTimerIndex(index)].m_limit + seconds * 1000.0f;
    if (limit <= 0.0f)
        limit = 0.0f;
    CreateTimer(index, (int)limit, 1);
    ResetTimer(index);
}

// FUNCTION: SPEL 0x0043d4f0
void MakeInvulnerable(float seconds)
{
    g_isBonusInvulnerable = true;
    ExtendTimer(15, seconds);
}

// FUNCTION: SPEL 0x0043d550
void UpdateInvulnerable()
{
    if (g_isBonusInvulnerable == true && IsTimerExpired(15))
    {
        g_isBonusInvulnerable = false;
        SetTimerLimit(15, 0);
    }
}

// FUNCTION: SPEL 0x0043d580
void FreezeRacers(float seconds)
{
    SetFreezeWanted(true);
    ExtendTimer(16, seconds);
}

// FUNCTION: SPEL 0x0043d610
void FastForward(float seconds, float force)
{
    SetExtraForce(force);
    ExtendTimer(17, seconds);
}

// FUNCTION: SPEL 0x0043dc30
int CollideType27(int)
{
    return 1;
}

// FUNCTION: SPEL 0x0043dd10
void RemoveSpeedCamera(int object)
{
    int chunk = g_objects[object].m_chunk;
    if (chunk < 0 || chunk > g_chunkCount)
        chunk = g_objects[g_playerObject].m_chunk;
    for (int i = 0; i < 20; i++)
    {
        int index = WrapChunk(chunk + i);
        int trigger = g_chunks[g_chunkOrder[index]].m_triggers[0];
        int oppositeTrigger = g_chunks[g_chunkOrder[index]].m_triggers[1];
        if (trigger == 1)
            g_chunks[g_chunkOrder[index]].m_triggers[0] = 0;
        if (oppositeTrigger == 1)
            g_chunks[g_chunkOrder[index]].m_triggers[1] = 0;
    }
}

inline Vector3 GetDrag(int object, float factor)
{
    return -g_objects[object].GetVelocity() * factor;
}

// Moves an object that was hit, until it lies on the road. Here m_fadeOutTime is the acceleration of
// the fall, which HitObject sets to -45.
// FUNCTION: SPEL 0x0043e540
int FlyObject(int object, int, float height)
{
    int isDown = 0;
    Vector3 drag = GetDrag(object, 0.6f);
    g_objects[object].m_sideSpeed += g_timing.GetUnk0x0c() * drag.x;
    g_objects[object].m_speed += g_timing.GetUnk0x0c() * drag.z;
    float& upSpeed = g_objects[object].m_unk0xb4;
    upSpeed += g_timing.GetUnk0x0c() * g_objects[object].m_gravity;
    g_objectTypes[g_objects[object].m_type].m_position += g_objects[object].GetVelocity();
    UpdateChunk(object);

    float ground = g_chunks[g_chunkOrder[g_objects[object].m_chunk]].GetHeight(
        g_objectTypes[g_objects[object].m_type].m_position.x, g_objectTypes[g_objects[object].m_type].m_position.z);
    int mesh = g_objects[object].GetMesh();
    float distance = g_objectTypes[g_objects[object].m_type].m_position.y - ground;
    if (distance * distance < g_meshes[mesh].m_radius * g_meshes[mesh].m_radius)
    {
        g_objects[object].m_unk0xb4 *= -0.7f;
        g_objects[object].m_pitchSpeed *= -1.0f;
        g_objects[object].m_rollSpeed *= -1.0f;
        g_objectTypes[g_objects[object].m_type].m_position.y = ground + height;
        if (g_objects[object].m_unk0xb4 < height)
        {
            g_objectTypes[g_objects[object].m_type].m_position.y = ground + height;
            g_objects[object].m_state = 3;
        }
        isDown = 1;
    }
    float& pitch = g_objectTypes[g_objects[object].m_type].m_pitch;
    pitch += g_timing.GetUnk0x0c() * g_objects[object].m_rollSpeed * 80.0f;
    float& roll = g_objectTypes[g_objects[object].m_type].m_roll;
    roll -= g_timing.GetUnk0x0c() * g_objects[object].m_pitchSpeed * 80.0f;
    g_objectTypes[g_objects[object].m_type].UpdateMatrix();
    return isDown;
}

// Lets an object that came down fall over, until it lies at the angle.
// FUNCTION: SPEL 0x0043e890
int RollObject(int object, int angle)
{
    Vector3 drag = GetDrag(object, 0.8f);
    g_objects[object].m_sideSpeed += g_timing.GetUnk0x0c() * drag.x;
    g_objects[object].m_speed += g_timing.GetUnk0x0c() * drag.z;
    g_objectTypes[g_objects[object].m_type].m_position.x += g_objects[object].m_sideSpeed;
    g_objectTypes[g_objects[object].m_type].m_position.z += g_objects[object].m_speed;
    g_objects[object].m_pitchSpeed *= 1.15f;
    g_objects[object].m_rollSpeed *= 1.15f;
    float& pitch = g_objectTypes[g_objects[object].m_type].m_pitch;
    pitch += g_timing.GetUnk0x0c() * g_objects[object].m_rollSpeed * 50.0f;
    float& roll = g_objectTypes[g_objects[object].m_type].m_roll;
    roll -= g_timing.GetUnk0x0c() * g_objects[object].m_pitchSpeed * 50.0f;
    g_objectTypes[g_objects[object].m_type].UpdateMatrix();

    if (g_objectTypes[g_objects[object].m_type].m_pitch > angle || g_objectTypes[g_objects[object].m_type].m_roll > angle
        || g_objectTypes[g_objects[object].m_type].m_pitch < -angle
        || g_objectTypes[g_objects[object].m_type].m_roll < -angle)
    {
        if (g_objectTypes[g_objects[object].m_type].m_pitch > angle)
        {
            g_objectTypes[g_objects[object].m_type].m_pitch = angle;
            g_objectTypes[g_objects[object].m_type].m_roll = 0.0f;
        }
        if (g_objectTypes[g_objects[object].m_type].m_pitch < -angle)
        {
            g_objectTypes[g_objects[object].m_type].m_pitch = -angle;
            g_objectTypes[g_objects[object].m_type].m_roll = 0.0f;
        }
        if (g_objectTypes[g_objects[object].m_type].m_roll > angle)
        {
            g_objectTypes[g_objects[object].m_type].m_pitch = 0.0f;
            g_objectTypes[g_objects[object].m_type].m_roll = angle;
        }
        if (g_objectTypes[g_objects[object].m_type].m_roll < -angle)
        {
            g_objectTypes[g_objects[object].m_type].m_pitch = 0.0f;
            g_objectTypes[g_objects[object].m_type].m_roll = -angle;
        }
        g_objects[object].m_state = 2;
        return 1;
    }
    return 0;
}

// FUNCTION: SPEL 0x0043ece0
int CollideType18(int)
{
    return 1;
}

// FUNCTION: SPEL 0x0043edb0
int CollideType24(int)
{
    return 1;
}
