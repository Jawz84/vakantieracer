// The lights. Original file: C:\libraries\dx3d\Light.cpp. InitLights lies between D3dinfo.cpp and it, and
// Light::Release between it and Initlib.cpp; that they belong here is a guess. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "light.h"

#include "../t_array.h"
#include "vector.h" // before d3d.h, for the operators

#include <d3d.h>

#define SOURCE "C:\\libraries\\dx3d\\Light.cpp"

class Light
{
public:
    ~Light() { Release(); }
    void Release();

private:
    char m_unk0x00[0x58];
    IDirect3DLight* m_light;
};

// GLOBAL: SPEL 0x0058b3a8
// g_lights
T_ARRAY<Light*> g_lights("light_ptr", "light_t");

// FUNCTION: SPEL 0x004911a0
int InitLights(int count)
{
    g_lights.Allocate(count);
    return 0;
}

// FUNCTION: SPEL 0x004912a0
void CloseLights()
{
    Log("exit lights\n");
    for (int i = 0; i < g_lights.m_count; i++)
        if (g_lights.IsUsed(i))
            delete g_lights.GetData(i, SOURCE, 30);
    g_lights.Delete();
}

// FUNCTION: SPEL 0x00491410
void Light::Release()
{
    if (m_light)
    {
        m_light->Release();
        m_light = 0;
    }
}
