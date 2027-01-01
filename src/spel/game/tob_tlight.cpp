// The traffic lights. The file has no known name, so this one is ours, like the other names.
#include "../engine/object.h"
#include "gm_clock.h"

// 0 red, 3 green, 2 amber. The colors are a guess from the order and the times. It is 0xffff
// until InitTrafficLights.
// GLOBAL: SPEL 0x004feaac
int g_trafficLight = 0xffff;

void UpdateTrafficLights();

// FUNCTION: SPEL 0x0043fed0
int HandleTrafficLight(int object)
{
    switch (g_trafficLight)
    {
    case 3:
        g_objectTypes[g_objects[object].m_type].m_index = 0;
        break;
    case 2:
        g_objectTypes[g_objects[object].m_type].m_index = 1;
        break;
    case 0:
        g_objectTypes[g_objects[object].m_type].m_index = 2;
        break;
    }
    UpdateTrafficLights();
    return 1;
}

// FUNCTION: SPEL 0x0043ff90
void UpdateTrafficLights()
{
    if (IsTimerExpired(1))
    {
        switch (g_trafficLight)
        {
        case 3:
            SetTimerLimit(1, 500);
            g_trafficLight = 2;
            break;
        case 2:
            SetTimerLimit(1, 5000);
            g_trafficLight = 0;
            break;
        case 0:
            SetTimerLimit(1, 5000);
            g_trafficLight = 3;
            break;
        }
    }
}

// FUNCTION: SPEL 0x00440000
void InitTrafficLights()
{
    CreateTimer(1, 5000, 1);
    ResetTimer(1);
    g_trafficLight = 0;
}

// SYNTHETIC: SPEL 0x00440030
// $CRT_CPP_Initializer
