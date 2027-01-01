// The variables that a script declares itself.
// The original has no path of this file; its name and all the names in it are ours.
#include "stream.h"
#include "variable.h"
#include "warning.h"

// FUNCTION: SPEL 0x004ac620
std::ostream& LocalVariable::Print(std::ostream& out) const
{
    return out << "Var " << GetType() << " " << m_name << std::endl;
}

// FUNCTION: SPEL 0x004ac700
std::string LocalVariable::Check() const
{
    if (!m_used)
    {
        if (m_assigned)
            return GetWarning(2, "%svariable %s assigned but not referenced", GetPath().c_str(), m_name.c_str());
        else
            return GetWarning(3, "%svariable %s not used", GetPath().c_str(), m_name.c_str());
    }
    return "";
}

// FUNCTION: SPEL 0x004ac8d0
LocalVariable::LocalVariable(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptVariable(TAG_VARIABLE)
{
    ScriptSymbol::Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004aca30
void LocalVariable::Push(ScriptFrame& frame)
{
    frame.m_stack->Push(frame.m_stack->Get(GetPlace(frame)));
}

// FUNCTION: SPEL 0x004acab0
void LocalVariable::Pop(ScriptFrame& frame)
{
    frame.m_stack->Set(GetPlace(frame), frame.m_stack->Pop());
}

// FUNCTION: SPEL 0x004acb30
void LocalVariable::Set(ScriptFrame& frame, const ScriptValue& value)
{
    frame.m_stack->Set(GetPlace(frame), value);
}

// FUNCTION: SPEL 0x004acb60
void LocalVariable::Update(int operation, ScriptFrame& frame, const ScriptValue& value)
{
    Set(frame, ScriptStackValue(ScriptValue::Calculate(
                   m_type.GetBase(), operation, frame.m_stack->Get(GetPlace(frame)),
                   value.IsVoid() ? (const ScriptValue&)frame.m_stack->Pop() : value)));
}

// SYNTHETIC: SPEL 0x004acc70
// $CRT_CPP_Initializer
