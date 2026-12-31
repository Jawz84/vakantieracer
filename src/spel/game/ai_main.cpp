// Cars that follow the waypoints. Original file: RED\Game\prog\ai_main.CPP. The names are ours.
// The start-up functions of this file (0x00406780) and of ai_new.cpp (0x00409e80) mark where its
// functions begin and end.
#include <iostream>

// GLOBAL: SPEL 0x0051580f
// _Ios_init

// GLOBAL: SPEL 0x0051580e
// _Wios_init

#include <stdlib.h>

#include "../dxdraw/initlib.h"
#include "../engine/d3dutils.h"
#include "../engine/ifc_main.h"
#include "../engine/object.h"
#include "../engine/rd_main.h"
#include "../engine/timing.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "ai_main.h"
#include "plr_car.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\ai_main.CPP"

extern int g_trafficLight; // 0x004feaac: 0 red, 3 green, 2 amber

void FindLastTriggers(int object, int* speedTrigger, int* laneTrigger);
void ApplyTrigger(int ai, int side, int trigger);
int trigger_find_start_position(); // 0x004406d0

// The name of each array and of its type, for the messages. As macros, because the comparison does
// not read a definition with a text in it.
#define BEHAVIORS_NAMES "AI Behaviors", "t_ai_behavior"
#define STATES_NAMES "AI_States", "t_ai_state"

// GLOBAL: SPEL 0x00515810
T_ARRAY<t_ai_behavior> g_behaviorTable(BEHAVIORS_NAMES);

// GLOBAL: SPEL 0x005157c8
T_ARRAY<t_ai_state> g_aiStates(STATES_NAMES);

// The chunk with the finish, -1 while it is unknown.
// GLOBAL: SPEL 0x004f1250
int g_startPosition = -1;

// The names of bh_top_speed, bh_brake_speed and ai_chosen_speed are in the messages.
inline float bh_top_speed(int behavior)
{
    return g_behaviorTable[behavior].m_topSpeed;
}

inline float ai_chosen_speed(int ai)
{
    return g_aiStates[ai].m_chosenSpeed;
}

inline float GetWaypointTime(int ai)
{
    return g_aiStates[ai].m_waypointTime;
}

// Lets a car follow the waypoints from here on.
// FUNCTION: SPEL 0x00407d00
void AddAi(int object, int behavior, int waypoint, int lane)
{
    if (g_startPosition == -1)
        g_startPosition = trigger_find_start_position();
    int ai = g_aiStates.New();
    g_aiStates[ai].m_unk0x5c = 1.0f;
    int speedTrigger = 8;
    int laneTrigger;
    if (g_objects[object].m_isOpposite != 1 && g_objects[object].m_isOpposite != 0)
        FatalError("%s(%d): obj_side(%d) = %d is illegal!.\n", SOURCE, 630, object, g_objects[object].m_isOpposite);
    if (g_objects[object].m_isOpposite == 1)
        laneTrigger = 18;
    if (g_objects[object].m_isOpposite == 0)
        laneTrigger = 40;
    Log("Adding ai to object %d, at waypoint %d. AI-INDEX = %d, behavior = %d\n", object, waypoint, ai, behavior);
    g_aiStates[ai].m_behavior = behavior;
    g_aiStates[ai].m_waypoint = waypoint;
    g_aiStates[ai].m_previousWaypoint = waypoint;
    if (behavior == 0)
        g_aiStates[ai].m_maxSpeed = 0.0f;
    else
        g_aiStates[ai].m_maxSpeed = 500.0f;
    g_aiStates[ai].m_unk0x20 = 15;
    Log("bh_top_speed(p_behavior) = %f.\n", bh_top_speed(behavior));
    g_aiStates[ai].m_chosenSpeed = bh_top_speed(behavior);
    Log("ai_chosen_speed(l_ai) = %f.\n", ai_chosen_speed(ai));
    g_aiStates[ai].m_chosenLane = lane;
    g_aiStates[ai].m_unk0x10 = 10;
    g_aiStates[ai].m_unk0x08 = 0;
    g_aiStates[ai].m_waypointTime = 0.0f;
    g_aiStates[ai].m_hasCollided = 0;
    g_aiStates[ai].m_collisionTime = 0.0f;
    g_aiStates[ai].m_unk0x34 = 0;
    g_aiStates[ai].m_unk0x38 = 1;
    g_aiStates[ai].m_unk0x40 = 0;
    g_aiStates[ai].m_laneCount = 2;
    g_objects[object].m_ai = ai;
    g_objects[object].m_unk0x5c = 1;
    if (behavior >= 2 && behavior <= 5)
    {
        FindLastTriggers(object, &speedTrigger, &laneTrigger);
        ApplyTrigger(ai, g_objects[object].m_isOpposite, speedTrigger);
        ApplyTrigger(ai, g_objects[object].m_isOpposite, laneTrigger);
        g_aiStates[ai].m_unk0x5c = (rand() / 32767.0f) * 0.2f + 0.9f;
    }
    if (behavior == 14)
        g_aiStates[ai].m_maxSpeed = 0.0f;
    else
        g_aiStates[ai].m_unk0x44 = -1;
    g_aiStates[ai].m_unk0x48 = g_objects[object].m_sample;
    g_aiStates[ai].m_unk0x4c = 1;
    g_aiStates[ai].m_unk0x50 = 0.0f;
    g_aiStates[ai].m_unk0x54 = 0;
    g_aiStates[ai].m_collisionCount = 0;
    g_aiStates[ai].m_chunksDriven = GetChunkDifference(g_objects[object].m_chunk, g_objects[g_playerObject].m_chunk);
    g_aiStates[ai].m_chunk = g_objects[object].m_chunk;
    g_aiStates[ai].m_unk0x68 = 0;
}

// To the lane on the right. Returns 0 when there is none. The original sets m_previousWaypoint to
// the value that it has already.
// FUNCTION: SPEL 0x004081f0
int ChangeLaneRight(int ai)
{
    int waypoint = g_aiStates[ai].m_waypoint;
    int behind = g_waypoints[waypoint].m_behind;
    if (behind != -1)
    {
        int next = g_waypoints[behind].m_unk0x18;
        if (next != -1 && waypoint != next)
        {
            if (g_aiStates[ai].m_previousWaypoint == waypoint)
                g_aiStates[ai].m_previousWaypoint = waypoint;
            g_aiStates[ai].m_waypoint = next;
            g_aiStates[ai].m_waypointTime = 0.0f;
            return 1;
        }
    }
    return 0;
}

// The same for the left.
// FUNCTION: SPEL 0x00408270
int ChangeLaneLeft(int ai)
{
    int waypoint = g_aiStates[ai].m_waypoint;
    int behind = g_waypoints[waypoint].m_behind;
    if (behind != -1)
    {
        int next = g_waypoints[behind].m_unk0x1c;
        if (next != -1 && waypoint != next)
        {
            if (g_aiStates[ai].m_previousWaypoint == waypoint)
                g_aiStates[ai].m_previousWaypoint = waypoint;
            g_aiStates[ai].m_waypoint = next;
            g_aiStates[ai].m_waypointTime = 0.0f;
            return 1;
        }
    }
    return 0;
}

// Whether a car is so close to its waypoint that it can go on to the next one.
// FUNCTION: SPEL 0x004082f0
int check_for_new_target_waypoint(float range, int waypoint, const Vector3& position, float interval)
{
    Log("START --> check_for_new_target_waypoint()\n");
    Log("p_range = %f, p_next_wp = %d, p_interval = %f.\n", range, waypoint, interval);
    Vector3 target = g_waypoints[waypoint].m_position;
    Vector3 difference = target - position;
    float delta = 128.0f - interval;
    Log("l_delta = %f.\n", delta);
    if (delta < 0.0f)
        delta *= -1.0f;
    Log("l_delta = %f.\n", delta);
    if (delta > 8.0f)
        delta = 8.0f;
    Log("l_delta = %f.\n", delta);
    float factor = ((8.0f - delta) * 0.125f) * 0.5f + 1.0f;
    Log("l_factor = %f.\n", factor);
    range *= factor;
    Log("p_range = %f.\n", range);
    if (Magnitude(difference) < range * interval)
    {
        Log("Switching to next waypoint.\n");
        return 1;
    }
    Log("FINISH -> check_for_new_target_waypoint()\n");
    return 0;
}

// The turn that a car makes towards a waypoint.
// FUNCTION: SPEL 0x004084a0
float GetSteering(int object, int waypoint, int ai)
{
    int behavior = g_aiStates[ai].m_behavior;
    int type = g_objects[object].m_type;
    Vector3 target = g_waypoints[waypoint].m_position;
    Vector3 position = g_objectTypes[type].m_position;
    Vector3 way = target - position;
    Vector3 front = GetAxisZ(g_objectTypes[type].m_matrix);
    Vector3 wayDirection = way / Magnitude(way);
    Vector3 frontDirection = front / Magnitude(front);
    float cross = wayDirection.z * frontDirection.x - frontDirection.z * wayDirection.x;
    cross *= g_behaviorTable[behavior].m_steering;
    return cross;
}

// The speed of turning that points a car at a position in one frame.
// FUNCTION: SPEL 0x004085f0
float GetTurnSpeedTo(int object, const Vector3& point)
{
    int type = g_objects[object].m_type;
    Vector3 position = g_objectTypes[type].m_position;
    Vector3 way = point - position;
    Vector3 front = GetAxisZ(g_objectTypes[type].m_matrix);
    Vector3 wayDirection = way / Magnitude(way);
    Vector3 frontDirection = front / Magnitude(front);
    float angle = (float)asin(wayDirection.z * frontDirection.x - frontDirection.z * wayDirection.x);
    return angle / g_timing.GetUnk0x0c();
}

// The waypoint that lies this many further.
// FUNCTION: SPEL 0x00408bd0
int GetWaypointAhead(int waypoint, int count, int* laneModifier)
{
    int next = waypoint;
    for (int i = 0; i < count; i++)
        next = GetNextWaypoint(next, laneModifier);
    return next;
}

// Where a car drives to. It goes from one waypoint to the next in two seconds.
// FUNCTION: SPEL 0x00408c00
Vector3 calc_target_pos(int ai)
{
    Log("calc_target_pos() START\n");
    int waypoint = g_aiStates[ai].m_waypoint;
    int previous = g_aiStates[ai].m_previousWaypoint;
    if (waypoint == previous)
    {
        Log("No switch.\n");
        return g_waypoints[waypoint].m_position;
    }
    g_aiStates[ai].m_waypointTime += g_timing.GetUnk0x0c();
    Log("Timer value = %f.\n", GetWaypointTime(ai));
    if (GetWaypointTime(ai) > 2.0f)
    {
        g_aiStates[ai].m_previousWaypoint = waypoint;
        g_aiStates[ai].m_waypointTime = 0.0f;
        return g_waypoints[waypoint].m_position;
    }
    Vector3 to = g_waypoints[waypoint].m_position;
    Vector3 from = g_waypoints[previous].m_position;
    float part = GetWaypointTime(ai) * 0.5f;
    part *= 0.75f;
    part += 0.25f;
    return (to - from) * part + from;
}

// The distance between two waypoints.
// FUNCTION: SPEL 0x00408da0
float GetWaypointDistance(int a, int b)
{
    Vector3 to = g_waypoints[b].m_position;
    Vector3 from = g_waypoints[a].m_position;
    return Magnitude(from - to);
}

// Whether a move went forward along the road, also across the start line.
// FUNCTION: SPEL 0x00408e30
int IsMovedForward(int from, int to)
{
    int count = g_chunkOrderCount;
    if (from > to && from - to < count / 2)
        return 1;
    if (from < to && to - from > count / 2)
        return 1;
    return 0;
}

// Does what a trigger on the road says: a speed limit, a red light, or the number of lanes
// on the car's side.
// FUNCTION: SPEL 0x00409300
void ApplyTrigger(int ai, int side, int trigger)
{
    switch (trigger)
    {
    case 4:
        g_aiStates[ai].m_maxSpeed = 16.67f;
        break;
    case 5:
        g_aiStates[ai].m_maxSpeed = 22.22f;
        break;
    case 6:
        g_aiStates[ai].m_maxSpeed = 33.33f;
        break;
    case 8:
        g_aiStates[ai].m_maxSpeed = 500.0f;
        break;
    case 10:
        if (g_trafficLight == 0)
        {
            g_aiStates[ai].m_maxSpeed = 0.0f;
            g_aiStates[ai].m_unk0x08 = 1;
        }
        break;
    }
    if (side == 1)
    {
        switch (trigger)
        {
        case 18:
            Log("\n1-baans\n");
            g_aiStates[ai].m_laneCount = 1;
            break;
        case 19:
            Log("\n2-baans\n");
            g_aiStates[ai].m_laneCount = 2;
            break;
        case 20:
            Log("\n3-baans\n");
            g_aiStates[ai].m_laneCount = 3;
            break;
        case 21:
            Log("\n4-baans\n");
            g_aiStates[ai].m_laneCount = 4;
            break;
        }
    }
    else if (side == 0)
    {
        switch (trigger)
        {
        case 40:
            Log("\n1-baans\n");
            g_aiStates[ai].m_laneCount = 1;
            break;
        case 41:
            Log("\n2-baans\n");
            g_aiStates[ai].m_laneCount = 2;
            break;
        case 42:
            Log("\n3-baans\n");
            g_aiStates[ai].m_laneCount = 3;
            break;
        case 43:
            Log("\n4-baans\n");
            g_aiStates[ai].m_laneCount = 4;
            break;
        }
    }
}

// The last speed limit and the last number of lanes that the car passed. The comparison needs this
// stub: functions that call it also call others that are not written yet.
// STUB: SPEL 0x00409780
void FindLastTriggers(int object, int* speedTrigger, int* laneTrigger)
{
}

// Slows a car down while it hits something.
// FUNCTION: SPEL 0x00409b20
void HandleCollision(int object)
{
    Log("FRAME: %06d.\n", g_frame);
    Log("Handling collision for object %d.\n", object);
    Log("Object speed: (%f,%f,%f).\n", g_objects[object].m_sideSpeed, g_objects[object].m_unk0xb4, g_objects[object].m_speed);
    g_objects[object].m_sideSpeed *= 0.95f;
    g_objects[object].m_unk0xb4 *= 0.95f;
    g_objects[object].m_speed *= 0.95f;
    Log("After handling:\n");
    Log("Object speed: (%f,%f,%f).\n", g_objects[object].m_sideSpeed, g_objects[object].m_unk0xb4, g_objects[object].m_speed);
}

// The second message does not get the number of the object that it prints.
// FUNCTION: SPEL 0x00409c20
void FinishCollision(int object)
{
    Log("FRAME: %06d.\n", g_frame);
    Log("Finishing collision for object %d.\n");
    g_objects[object].m_sideSpeed = 0.0f;
    g_objects[object].m_unk0xb4 = 0.0f;
    g_objects[object].m_speed = 0.0f;
    g_objects[object].m_turnSpeed = 0.0f;
}

// Brings a car that hit something back to the road.
// FUNCTION: SPEL 0x00409c90
void CheckCollisions(int object)
{
    int ai = g_objects[object].m_ai;
    Log("FRAME: %06d.\n", g_frame);
    Log("Checking collisions for object %d.\n", object);
    if (g_aiStates[ai].m_hasCollided == 1)
    {
        Log("AI Collision (object %d) is true.\n", object);
        Log("Ontrack = %d.\n", g_objects[object].m_unk0x5c);
        if (g_aiStates[ai].m_collisionCount == -1)
        {
            g_aiStates[ai].m_unk0x50 += g_timing.GetUnk0x0c();
            if (g_aiStates[ai].m_unk0x50 > 5.0f)
            {
                g_aiStates[ai].m_collisionCount = 0;
                FinishCollision(object);
            }
        }
        else if (g_objects[object].m_isHit == 0)
        {
            Log("Object collision is false.\n");
            g_aiStates[ai].m_collisionTime += g_timing.GetUnk0x0c();
            Log("New timer value = %f.\n", g_aiStates[ai].m_collisionTime);
            HandleCollision(object);
            if (g_aiStates[ai].m_collisionTime > 0.5f)
            {
                g_objects[object].m_unk0x5c = 1;
                g_aiStates[ai].m_hasCollided = 0;
                g_aiStates[ai].m_collisionTime = 0.0f;
                FinishCollision(object);
            }
            g_aiStates[ai].m_collisionCount = 0;
        }
        else
        {
            Log("Object %d collision is true. Resetting timer.\n", object);
            g_aiStates[ai].m_collisionTime = 0.0f;
            g_aiStates[ai].m_collisionCount++;
            if (g_aiStates[ai].m_collisionCount > 5)
            {
                g_objects[object].m_unk0x5c = 1;
                g_objects[object].m_speed = -3.0f;
                g_aiStates[ai].m_collisionCount = -1;
            }
        }
    }
}
