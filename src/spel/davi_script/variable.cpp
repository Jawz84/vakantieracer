// What all the variables of a script share.
// The original has no path of this file; its name and all the names in it are ours.
#include "stream.h"
#include "variable.h"

// FUNCTION: SPEL 0x004a9b20
std::ostream& ScriptVariable::Print(std::ostream& out) const
{
    return out << m_type << " " << m_name;
}

// Reads the next variable; 0 for a symbol that is something else.
// FUNCTION: SPEL 0x004a9b70
ScriptSymbol* ReadVariable(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    switch (PeekTag(in))
    {
    case TAG_MEMBER:
        return new ScriptMember(in, links, parent, index);
    case TAG_CONSTANT:
        return new ScriptConstant(in, links, parent, index);
    case TAG_PARAMETER:
        return new ScriptParameter(in, links, parent, index);
    case TAG_VARIABLE:
        return new LocalVariable(in, links, parent, index);
    case TAG_NATIVE_VARIABLE:
        return new NativeVariable(in, links, parent, index);
    default:
        return 0;
    }
}

// SYNTHETIC: SPEL 0x004a9d20
// $CRT_CPP_Initializer
