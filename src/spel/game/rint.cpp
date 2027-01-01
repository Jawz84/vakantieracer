// A variable of the console without a fraction. The file is a guess: it lies between
// RaceConsole.cpp and script.cpp. The names are ours.
#include "rvar.h"

// SYNTHETIC: SPEL 0x0045a0a0
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x00459ea0
RInt::RInt(const std::string& name, int* variable) : RVar(name)
{
    m_variable = variable;
}

// FUNCTION: SPEL 0x00459ec0
float RInt::GetValue()
{
    return (float)*m_variable;
}

// FUNCTION: SPEL 0x00459ed0
void RInt::SetValue(float value)
{
    *m_variable = (int)value;
}

// FUNCTION: SPEL 0x00459ef0
int* RInt::GetVariable() const
{
    return m_variable;
}

// FUNCTION: SPEL 0x00459f00
RIntType::RIntType(const std::string& name) : RVarType(name)
{
}

// FUNCTION: SPEL 0x00459f20
RVar* RIntType::Create(const RVar* variable)
{
    std::string name = variable->GetName();
    return new RInt(name, ((const RInt*)variable)->GetVariable());
}

// FUNCTION: SPEL 0x0045a090
void RIntType::Unk0x04()
{
}
