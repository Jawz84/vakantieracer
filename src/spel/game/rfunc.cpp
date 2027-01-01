// A function that the console can call. The file is a guess: it lies between RaceConsole.cpp and
// script.cpp. The names are ours.
#include "rvar.h"

// SYNTHETIC: SPEL 0x00459710
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x004594b0
RFunc::RFunc()
{
    m_function = 0;
}

// FUNCTION: SPEL 0x004594d0
RFunc::RFunc(const std::string& name, void (*function)()) : RVar(name)
{
    SetFunction(function);
}

// Reading the variable calls the function.
// FUNCTION: SPEL 0x00459530
float RFunc::GetValue()
{
    if (m_function)
        m_function();
    return 0.0f;
}

// FUNCTION: SPEL 0x00459540
void RFunc::SetFunction(void (*function)())
{
    m_function = function;
}

// FUNCTION: SPEL 0x00459550
void RFunc::SetValue(float value)
{
}

// FUNCTION: SPEL 0x00459560
void (*RFunc::GetFunction() const)()
{
    return m_function;
}

// FUNCTION: SPEL 0x00459570
RFuncType::RFuncType(const std::string& name) : RVarType(name)
{
}

// FUNCTION: SPEL 0x00459590
RVar* RFuncType::Create(const RVar* variable)
{
    std::string name = variable->GetName();
    return new RFunc(name, ((const RFunc*)variable)->GetFunction());
}

// FUNCTION: SPEL 0x00459700
void RFuncType::Unk0x04()
{
}
