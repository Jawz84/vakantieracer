// How the cars stand on the road. Original file: RED\Game\prog\car_phys.cpp. The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x0051980d
// _Ios_init

// GLOBAL: SPEL 0x0051980c
// _Wios_init

#include "../dxdraw/initlib.h"
#include "../engine/d3dutils.h"
#include "../engine/mesh.h"
#include "../engine/object.h"
#include "../engine/rd_main.h"
#include "../engine/waypoint.h"
#include "ai.h"
#include "car_data.h"
#include "plr_car.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\car_phys.cpp"

int FindOpponent(int object); // 0x0040b040

// For each opponent, and the last for the player.
// GLOBAL: SPEL 0x005197f0
int g_wheelsOnGround[OPPONENT_COUNT + 1] = {0};

// SYNTHETIC: SPEL 0x0041afd0
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x0041c960
int CountWheelsOnGround(int object)
{
    int car;
    if (object == g_playerObject)
        car = OPPONENT_COUNT;
    else
    {
        car = FindOpponent(object);
        if (car == -1)
            FatalError("(%s):%d Request for wheels on ground by a non-player and non-racer", SOURCE, 591);
    }
    return g_wheelsOnGround[car];
}

// Puts the four lower corners of an object on the road, and turns the object the way that they then lie.
// A corner that is 25 or more below the road stays there.
// FUNCTION: SPEL 0x0041c9b0
int DropOnGround(int object)
{
    Vector3 corners[4], points[4];
    int mesh = g_objects[object].GetMesh();
    int type = g_objects[object].m_type;
    corners[0].x = g_meshes[mesh].m_bounds.m_corners[0].x;
    corners[0].y = g_meshes[mesh].m_bounds.m_corners[0].y;
    corners[0].z = g_meshes[mesh].m_bounds.m_corners[6].z;
    corners[1].x = g_meshes[mesh].m_bounds.m_corners[6].x;
    corners[1].y = g_meshes[mesh].m_bounds.m_corners[0].y;
    corners[1].z = g_meshes[mesh].m_bounds.m_corners[6].z;
    corners[2].x = g_meshes[mesh].m_bounds.m_corners[0].x;
    corners[2].y = g_meshes[mesh].m_bounds.m_corners[0].y;
    corners[2].z = g_meshes[mesh].m_bounds.m_corners[0].z;
    corners[3].x = g_meshes[mesh].m_bounds.m_corners[6].x;
    corners[3].y = g_meshes[mesh].m_bounds.m_corners[0].y;
    corners[3].z = g_meshes[mesh].m_bounds.m_corners[0].z;
    for (int i = 0; i < 4; i++)
    {
        points[i] = RotateVector(corners[i], g_objectTypes[type].m_matrix);
        points[i] += g_objectTypes[g_objects[object].m_type].m_position;
        int index, kind, triangle;
        int chunk = g_road.FindChunk(g_objects[object].m_chunk, points[i]);
        FindGroundTriangle(&chunk, 2, points[i], &index, &kind, &triangle);
        float height = g_chunks[chunk].GetTriangleHeight(points[i], kind, triangle);
        if (height > points[i].y)
        {
            if (height < points[i].y + 25.0f)
                points[i].y = height;
        }
        else
            points[i].y = height;
    }
    g_objectTypes[g_objects[object].m_type].m_position.y = points[0].y + points[1].y + points[2].y + points[3].y;
    g_objectTypes[g_objects[object].m_type].m_position.y *= 0.25f;
    Vector3 forward = points[0] - points[2];
    forward += points[1] - points[3];
    Vector3 side = points[1] - points[0];
    side += points[3] - points[2];
    Vector3 up = CrossProduct(forward, side);
    forward = Normalize(forward);
    up = Normalize(up);
    side = Normalize(side);
    g_objectTypes[type].m_matrix(0, 0) = side.x;
    g_objectTypes[type].m_matrix(0, 1) = side.y;
    g_objectTypes[type].m_matrix(0, 2) = side.z;
    g_objectTypes[type].m_matrix(1, 0) = up.x;
    g_objectTypes[type].m_matrix(1, 1) = up.y;
    g_objectTypes[type].m_matrix(1, 2) = up.z;
    g_objectTypes[type].m_matrix(2, 0) = forward.x;
    g_objectTypes[type].m_matrix(2, 1) = forward.y;
    g_objectTypes[type].m_matrix(2, 2) = forward.z;
    return 0;
}
