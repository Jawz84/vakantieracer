// The types of the variables and functions of a script.
// The original has no path of this file; its name and all the names in it are ours.
#include "stream.h"
#include "symbol.h"

// FUNCTION: SPEL 0x004a8d30
void ScriptVariableType::Read(std::istream& in, ScriptLinks& links)
{
    m_base = (ScriptType)in.get();
    ReadLink(in, &m_class, links);
}

// FUNCTION: SPEL 0x004a8d60
void ScriptVariableType::Write(std::ostream& out) const
{
    PutByte(out, m_base);
    WriteLink(out, m_class);
}

// FUNCTION: SPEL 0x004a8d90
ScriptVariableType::ScriptVariableType() : m_class(0), m_base(SCRIPT_VOID)
{
}

// FUNCTION: SPEL 0x004a8da0
ScriptVariableType::ScriptVariableType(ScriptType base) : m_class(0), m_base(base)
{
}

// FUNCTION: SPEL 0x004a8dc0
std::ostream& operator<<(std::ostream& out, const ScriptVariableType& type)
{
    return out << type.GetName();
}
