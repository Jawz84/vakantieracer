// The map with the waypoints. Original file: RED\Engine\prog\rd_drmap.cpp. The names are ours.
#include "../dxdraw/initlib.h"
#include "waypoint.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\rd_drmap.cpp"

// FUNCTION: SPEL 0x00478140
int Waypoint::GetObject(int index)
{
    if (index < 0 || index > 10)
        FatalError("%s(%d) - obstacle (%d) waypoint overflow (max %d)\n", SOURCE, 237, index, 10);
    return m_objects[index];
}
