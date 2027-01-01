// The console of the race. Original file: RED\Game\prog\RaceConsole.cpp. The names of the functions
// are ours.
#include <iostream>

// GLOBAL: SPEL 0x00563955
// _Ios_init

// GLOBAL: SPEL 0x00563954
// _Wios_init

#include "raceconsole.h"

#include "../dxdraw/initlib.h"

// GLOBAL: SPEL 0x00563958
RaceConsole* RaceConsole::g_instance;

// FUNCTION: SPEL 0x004590b0
RaceConsole::RaceConsole()
{
    g_instance = 0;
}

// FUNCTION: SPEL 0x00459120
RaceConsole::~RaceConsole()
{
}

// FUNCTION: SPEL 0x00459190
void RaceConsole::Init()
{
    Console::Init();
    m_intType.SetName("RInt");
    m_variables.AddType(&m_intType);
    m_floatType.SetName("RFloat");
    m_variables.AddType(&m_floatType);
    m_funcType.SetName("RFunc");
    m_variables.AddType(&m_funcType);
}

// FUNCTION: SPEL 0x00459380
void RaceConsole::Create()
{
    if (!g_instance)
    {
        g_instance = new RaceConsole;
        if (!g_instance)
            FatalError("%s (%d) Could not create console: not enough memory!",
                       "D:\\Work\\RED\\Game\\prog\\RaceConsole.cpp", 60);
    }
}

// FUNCTION: SPEL 0x00459400
void RaceConsole::Destroy()
{
    if (g_instance)
    {
        delete g_instance;
        g_instance = 0;
    }
}

// FUNCTION: SPEL 0x00459420
RaceConsole* RaceConsole::Get()
{
    if (!g_instance)
        FatalError("%s (%d) Console not created yet!", "D:\\Work\\RED\\Game\\prog\\RaceConsole.cpp", 78);
    return g_instance;
}

// SYNTHETIC: SPEL 0x00459450
// $CRT_CPP_Initializer
