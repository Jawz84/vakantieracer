// The conditions that the rules of the opponents and the police cars test. Original file:
// RED\Game\prog\ai_cfun.cpp. The names are ours.
#include <iostream>

// GLOBAL: SPEL 0x005129c5
// _Ios_init

// GLOBAL: SPEL 0x005129c4
// _Wios_init

#include <math.h>

#include "../dxdraw/initlib.h"
#include "../engine/object.h"
#include "ai.h"

// The direction in which the object sees the point: 4096 is a full turn. The divisor never
// becomes 0. It lies between ai_carc.cpp and ai_cfun.cpp, so the file is a guess.
// FUNCTION: SPEL 0x00401e20
int GetBearing(int object, Vector3 position)
{
    float x, z, angle, bearing;
    if (g_objectTypes[g_objects[object].m_type].m_angle >= 4096.0f)
        g_objectTypes[g_objects[object].m_type].m_angle -= 4096.0f;
    if (g_objectTypes[g_objects[object].m_type].m_angle < 0.0f)
        g_objectTypes[g_objects[object].m_type].m_angle += 4096.0f;
    x = position.x - g_objectTypes[g_objects[object].m_type].m_position.x;
    z = position.z - g_objectTypes[g_objects[object].m_type].m_position.z;
    if (x == 0.0f)
        x = 0.1f;
    else if (x > 0.0f && x < 0.1f)
        x = 0.1f;
    else if (x < 0.0f && x > -0.1f)
        x = -0.1f;
    Log("delta x:%f z:%f\n", x, z);
    angle = (float)atan(z / x) * 0.15915494f; // 1 / (2 * pi)
    angle = angle * 4096.0f;
    Log("hoek: %f\n", angle);
    if (x > 0.0f)
        bearing = angle + 3072.0f;
    else
        bearing = angle + 1024.0f;
    bearing -= g_objectTypes[g_objects[object].m_type].m_angle;
    Log("Diff: %f\n", bearing);
    if (bearing > 4096.0f)
        bearing -= 4096.0f;
    if (bearing < 0.0f)
        bearing += 4096.0f;
    Log("Diff: %f\n", bearing);
    return (int)bearing;
}
