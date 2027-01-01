// The parameters of the functions of a script.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"
#include "stream.h"
#include "warning.h"

// The parameter of a method that is the object itself.
// GLOBAL: SPEL 0x0050eb90
const char* g_selfName = "@self";

// The arguments lie below the variables of the function in the stack.
inline int ScriptParameter::GetPlace(const ScriptFrame& frame) const
{
    const ScriptFunction* function = (const ScriptFunction*)m_parent;
    return frame.m_base + m_index - function->m_parameters.size();
}

// FUNCTION: SPEL 0x004acc90
std::ostream& ScriptParameter::Print(std::ostream& out) const
{
    return out << GetType() << " " << m_name;
}

// FUNCTION: SPEL 0x004acd10
std::string ScriptParameter::Check() const
{
    if (m_used || m_assigned || m_name == g_selfName)
        return "";
    return GetWarning(4, "%sargument %s not used", GetPath().c_str(), m_name.c_str());
}

// FUNCTION: SPEL 0x004ace40
ScriptParameter::ScriptParameter(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptVariable(TAG_PARAMETER)
{
    ScriptSymbol::Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004acfa0
void ScriptParameter::Push(ScriptFrame& frame)
{
    frame.m_stack->Push(frame.m_stack->Get(GetPlace(frame)));
}

// FUNCTION: SPEL 0x004ad020
void ScriptParameter::Pop(ScriptFrame& frame)
{
    Set(frame, frame.m_stack->Pop());
}

// FUNCTION: SPEL 0x004ad090
void ScriptParameter::Update(int operation, ScriptFrame& frame, const ScriptValue& value)
{
    Set(frame, ScriptStackValue(ScriptValue::Calculate(
                   m_type.GetBase(), operation, frame.m_stack->Get(GetPlace(frame)),
                   value.IsVoid() ? (const ScriptValue&)frame.m_stack->Pop() : value)));
}

// FUNCTION: SPEL 0x004ad1b0
void ScriptParameter::Set(ScriptFrame& frame, const ScriptValue& value)
{
    frame.m_stack->Set(GetPlace(frame), value);
}

// SYNTHETIC: SPEL 0x004ad1f0
// $CRT_CPP_Initializer
