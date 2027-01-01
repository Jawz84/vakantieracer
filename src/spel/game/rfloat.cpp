// A variable of the console with a fraction. The file is a guess: it lies between RaceConsole.cpp
// and script.cpp. The names are ours.
#include "rvar.h"

// SYNTHETIC: SPEL 0x00459e50
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x00459c60
RFloat::RFloat(const std::string& name, float* variable) : RVar(name)
{
    m_variable = variable;
}

// FUNCTION: SPEL 0x00459c80
float RFloat::GetValue()
{
    return *m_variable;
}

// FUNCTION: SPEL 0x00459c90
void RFloat::SetValue(float value)
{
    *m_variable = value;
}

// FUNCTION: SPEL 0x00459ca0
float* RFloat::GetVariable() const
{
    return m_variable;
}

// FUNCTION: SPEL 0x00459cb0
RFloatType::RFloatType(const std::string& name) : RVarType(name)
{
}

// FUNCTION: SPEL 0x00459cd0
RVar* RFloatType::Create(const RVar* variable)
{
    std::string name = variable->GetName();
    return new RFloat(name, ((const RFloat*)variable)->GetVariable());
}

// FUNCTION: SPEL 0x00459e40
void RFloatType::Unk0x04()
{
}
