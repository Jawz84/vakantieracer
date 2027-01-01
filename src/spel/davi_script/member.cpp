// The members of the objects of the program that a script can use.
// The original has no path of this file; its name and all the names in it are ours.
#include "items.h"
#include "stream.h"
#include "variable.h"

// FUNCTION: SPEL 0x004ad6e0
std::ostream& ScriptMember::Print(std::ostream& out) const
{
    return out << "Member " << GetType() << " " << m_name << std::endl;
}

// FUNCTION: SPEL 0x004ad7c0
ScriptMember::ScriptMember(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptVariable(TAG_MEMBER)
{
    ScriptSymbol::Read(in, links, parent, index);
}

// The object is on top of the stack.
// FUNCTION: SPEL 0x004ad920
void ScriptMember::Push(ScriptFrame& frame)
{
    ScriptValue value = m_get(frame.m_stack->PopObject());
    if (value.GetType() != m_type.GetBase())
    {
        throw "Davi-script: member retrieval function returns incorrect type. member: " + m_name + ". Value: " +
            value.ToString();
    }
    frame.m_stack->Push(value);
}

// FUNCTION: SPEL 0x004ada20
void ScriptMember::Pop(ScriptFrame& frame)
{
    const void* object = frame.m_stack->PopObject();
    m_set(object, frame.m_stack->Pop());
}

// FUNCTION: SPEL 0x004ada90
void ScriptMember::Set(ScriptFrame& frame, const ScriptValue& value)
{
    m_set(frame.m_stack->PopObject(), value);
}

// FUNCTION: SPEL 0x004adab0
int ScriptMember::Bind(ScriptItems& items)
{
    return !items.Find(m_parent->GetName().c_str(), m_name.c_str(), (void**)&m_get, (void**)&m_set);
}

// FUNCTION: SPEL 0x004adb50
void ScriptMember::Update(int operation, ScriptFrame& frame, const ScriptValue& value)
{
    const void* object = frame.m_stack->PopObject();
    m_set(object, ScriptValue::Calculate(m_type.GetBase(), operation, m_get(object),
                                         value.IsVoid() ? (const ScriptValue&)frame.m_stack->Pop() : value));
}

// SYNTHETIC: SPEL 0x004adc30
// $CRT_CPP_Initializer
