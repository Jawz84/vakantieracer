// The console of the race. Defined in raceconsole.cpp; the names of the functions and members are
// ours.
#ifndef RACECONSOLE_H
#define RACECONSOLE_H

#include "console.h"

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0828
class RaceConsole : public Console
{
public:
    static void Create();
    static void Destroy();
    static RaceConsole* Get();

    virtual void Init();

private:
    RaceConsole();
    virtual ~RaceConsole();

    static RaceConsole* g_instance; // 0x00563958

    RIntType m_intType;
    RFloatType m_floatType;
    RFuncType m_funcType;
};

#pragma pack(pop)

// SYNTHETIC: SPEL 0x00459480
// ??_GRaceConsole@@EAEPAXI@Z

// The compiler made one function of the same code of the three types.
// SYNTHETIC: SPEL 0x004594a0
// ??1RIntType@@QAE@XZ

#endif
