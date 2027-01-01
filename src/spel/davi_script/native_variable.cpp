// The variables of the program that a script can use.
// The original has no path of this file; its name and all the names in it are ours.
#include "items.h"
#include "stream.h"
#include "variable.h"

// FUNCTION: SPEL 0x004ac170
void NativeVariable::Write(std::ostream& out) const
{
    ScriptSymbol::Write(out);
}

// It is inline because the constructor has this code in it and not a call.
// FUNCTION: SPEL 0x004ac180
inline void NativeVariable::Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    ScriptSymbol::Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004ac1a0
std::ostream& NativeVariable::Print(std::ostream& out) const
{
    out << "External " << GetType() << " " << m_name << std::endl;
    return out;
}

// FUNCTION: SPEL 0x004ac280
NativeVariable::NativeVariable(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptVariable(TAG_NATIVE_VARIABLE)
{
    Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004ac390
void NativeVariable::Push(ScriptFrame& frame)
{
    ScriptValue value = m_get();
    if (value.GetType() != m_type.GetBase())
    {
        throw "Davi-script: member retrieval function returns incorrect type. member: " + m_name + ". Value: " +
            value.ToString();
    }
    frame.m_stack->Push(value);
}

// FUNCTION: SPEL 0x004ac490
void NativeVariable::Pop(ScriptFrame& frame)
{
    m_set(frame.m_stack->Pop());
}

// FUNCTION: SPEL 0x004ac4f0
void NativeVariable::Update(int operation, ScriptFrame& frame, const ScriptValue& value)
{
    m_set(ScriptValue::Calculate(m_type.GetBase(), operation, m_get(),
                                 value.IsVoid() ? (const ScriptValue&)frame.m_stack->Pop() : value));
}

// FUNCTION: SPEL 0x004ac5c0
void NativeVariable::Set(ScriptFrame&, const ScriptValue& value)
{
    m_set(value);
}

// FUNCTION: SPEL 0x004ac5d0
int NativeVariable::Bind(ScriptItems& items)
{
    return !items.Find(0, m_name.c_str(), (void**)&m_get, (void**)&m_set);
}

// SYNTHETIC: SPEL 0x004ac600
// $CRT_CPP_Initializer
