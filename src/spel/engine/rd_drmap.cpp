// The map with the waypoints. Original file: RED\Engine\prog\rd_drmap.cpp. The names are ours.
#include "../dxdraw/initlib.h"
#include "waypoint.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\rd_drmap.cpp"

// GLOBAL: SPEL 0x00565aa0
// g_waypointArray
T_ARRAY<Waypoint> g_waypointArray("g_driver_map", "c_waypoint");

// FUNCTION: SPEL 0x00478140
int Waypoint::GetObject(int index)
{
    if (index < 0 || index > 10)
        FatalError("%s(%d) - obstacle (%d) waypoint overflow (max %d)\n", SOURCE, 237, index, 10);
    return m_objects[index];
}
