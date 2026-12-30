// The stack of a running script. The original has no path of this file; its name and all the names
// in it are ours.
#include <stdlib.h>

#include "log.h"
#include "stack.h"

// The cast in this function and in Set avoids a temporary object, which the original does not make.
// FUNCTION: SPEL 0x004a5350
void ScriptStack::Push(const ScriptValue& value)
{
    m_values.push_back((const ScriptStackValue&)value);
}

// FUNCTION: SPEL 0x004a5560
ScriptStackValue ScriptStack::Pop()
{
    ScriptStackValue value = GetTop();
    m_values.pop_back();
    return value;
}

// FUNCTION: SPEL 0x004a5630
int ScriptStack::PopInt()
{
    ScriptStackValue value = Pop();
    return value.GetInt();
}

// FUNCTION: SPEL 0x004a5690
double ScriptStack::PopDouble()
{
    ScriptStackValue value = Pop();
    return value.GetDouble();
}

// FUNCTION: SPEL 0x004a56f0
const void* ScriptStack::PopObject()
{
    ScriptStackValue value = Pop();
    return value.GetObject();
}

// FUNCTION: SPEL 0x004a5750
std::string ScriptStack::PopString()
{
    ScriptStackValue value = Pop();
    return value.GetString();
}

// FUNCTION: SPEL 0x004a57c0
void ScriptStack::Clear()
{
    while (!m_values.empty())
        m_values.pop_back();
}

// FUNCTION: SPEL 0x004a5830
void ScriptStack::Shrink(unsigned int size)
{
    while (m_values.size() > size)
        m_values.pop_back();
}

// FUNCTION: SPEL 0x004a58b0
void ScriptStack::Set(int index, const ScriptValue& value)
{
    m_values.at(index) = (const ScriptStackValue&)value;
}

// FUNCTION: SPEL 0x004a5900
ScriptStackValue ScriptStack::Get(int index) const
{
    return m_values.at(index);
}

// FUNCTION: SPEL 0x004a59c0
ScriptStackValue ScriptStack::GetTop() const
{
    return m_values.at(m_values.size() - 1);
}

// FUNCTION: SPEL 0x004a5a90
void ScriptStack::PushArguments(const ScriptArgs& args)
{
    for (ScriptArgs::const_iterator arg = args.begin(); arg != args.end(); ++arg)
        m_values.push_back(*arg);
}

// FUNCTION: SPEL 0x004a5b10
void ScriptStack::Log(int count) const
{
    LogScript("Stack: size = %d\n", m_values.size());
    for (int i = 0; i < __min((unsigned int)count, m_values.size()); i++)
        LogScript("Stack [%d]: %s\n", m_values.size() - i, m_values.at(m_values.size() - i - 1).ToString().c_str());
}

// Template code of <vector> for the stack.
// TEMPLATE: SPEL 0x004a14e0
// ??1?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@QAE@XZ

// TEMPLATE: SPEL 0x004a1520
// ?reserve@?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@QAEXI@Z

// TEMPLATE: SPEL 0x004a15f0
// ?_Construct@std@@YAXPAVScriptStackValue@@ABV2@@Z

// TEMPLATE: SPEL 0x004a84f0
// ?_Destroy@?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@IAEXPAVScriptStackValue@@0@Z

// TEMPLATE: SPEL 0x004a8520
// ?_Ucopy@?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@IAEPAVScriptStackValue@@PBV3@0PAV3@@Z

// TEMPLATE: SPEL 0x004a8560
// ?_Xran@?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@IBEXXZ

// TEMPLATE: SPEL 0x004a8640
// ?insert@?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@QAEXPAVScriptStackValue@@IABV3@@Z

// TEMPLATE: SPEL 0x004a8900
// ?_Ufill@?$vector@VScriptStackValue@@V?$allocator@VScriptStackValue@@@std@@@std@@IAEXPAVScriptStackValue@@IABV3@@Z
