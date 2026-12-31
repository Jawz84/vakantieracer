// The interface between the game and the engine. Original file: RED\Engine\prog\Ifc_main.cpp.
#include <stdlib.h>

#include "../dxdraw/initlib.h"
#include "ifc_main.h"
#include "rd_main.h"
#include "waypoint.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\Ifc_main.cpp"

// GLOBAL: SPEL 0x00563dd8
MovingObject g_movingObjects[MOVING_OBJECT_COUNT] = {0};

// GLOBAL: SPEL 0x00565178
Road g_road;

// The first waypoint of a lane. Side 0 are the lanes along the chunks, side 1 the opposite ones.
// FUNCTION: SPEL 0x00476db0
int GetLaneWaypoint(int chunk, int lane, int side)
{
    int waypoint;
    if (chunk < 0 || chunk > g_chunkCount)
        FatalError("(%s):%d Illegal chunk: %d", SOURCE, 334, chunk);
    if (side < 0 || side > 1)
        FatalError("(%s):%d Illegal side: %d", SOURCE, 340, side);
    if (lane < 0)
        FatalError("(%s):%d Illegal lane: %d", SOURCE, 346, lane);
    switch (side)
    {
    case 0:
    {
        int index = g_chunkOrder[chunk];
        if (lane >= g_chunks[index].m_laneCount)
            return 0;
        waypoint = g_chunks[index].m_lanes[lane];
        break;
    }
    case 1:
    {
        int index = g_chunkOrder[chunk];
        if (lane >= g_chunks[index].m_oppositeLaneCount)
            return 0;
        waypoint = g_chunks[index].m_oppositeLanes[lane];
        break;
    }
    }
    return waypoint;
}

// Puts a chunk number back into the track, one lap at most. Name guessed.
// FUNCTION: SPEL 0x004773a0
int WrapChunk(int chunk)
{
    int count = g_chunkCount;
    if (chunk >= count)
        chunk -= count;
    if (chunk < 0)
        chunk = count - abs(chunk);
    return chunk;
}

// The distance between two chunks of a circuit, by the shorter way round. Name guessed.
// FUNCTION: SPEL 0x004773c0
int ChunkDistance(int a, int b)
{
    int distance = abs(a - b);
    if (distance > g_chunkCount / 2)
        return g_chunkCount - distance;
    return distance;
}
