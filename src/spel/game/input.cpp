// The controls of the player. Original file: RED\Game\prog\input.CPP. The names are ours.
#include <iostream>

// GLOBAL: SPEL 0x00563949
// _Ios_init

// GLOBAL: SPEL 0x00563948
// _Wios_init

#include "../dxdraw/initlib.h"
#include "controls.h"

// The input library itself is compiled without this. So m_deviceButtonCount of a joystick is three bytes
// lower here than there, also in the original, and the number of buttons is read wrong.
#pragma pack(push, 1)
#include "../inputlib/cinputmanager.h"
#pragma pack(pop)

#define SOURCE "D:\\Work\\RED\\Game\\prog\\input.CPP"

// GLOBAL: SPEL 0x00502318
const char* g_hornAction = "CarHorn";

// GLOBAL: SPEL 0x0056394c
Controls* g_controls = 0;

// SYNTHETIC: SPEL 0x00451280
// $CRT_CPP_Initializer

// It lies between anm_type.cpp and input.CPP, so the file is a guess.
// FUNCTION: SPEL 0x00451370
Controls::Controls()
{
    g_controls = 0;
    m_kind = -1;
}

// FUNCTION: SPEL 0x004513a0
Controls* GetControls()
{
    if (!g_controls)
    {
        g_controls = new Controls;
        if (!g_controls)
            FatalError("%s (%d) Could not allocate Inputmanager!", SOURCE, 83);
    }
    return g_controls;
}

// Not written yet. The comparison of handle_game needs this stub.
// STUB: SPEL 0x00456fa0
void Controls::UpdateDevices()
{
}
