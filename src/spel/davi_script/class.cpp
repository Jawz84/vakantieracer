// The classes of a compiled script. The original has no path of this file; its name and all the
// names in it are ours.
#include "module.h"

// FUNCTION: SPEL 0x004a3d50
std::ostream& ScriptClass::Print(std::ostream& out) const
{
    return out << "Class " << m_name << std::endl << m_members << m_methods;
}

// FUNCTION: SPEL 0x004a3df0
void ScriptClass::Write(std::ostream& out) const
{
    ScriptSymbol::Write(out);
    m_members.Write(out);
    m_methods.Write(out);
}

// It is inline because the constructor has this code in it and not a call.
// FUNCTION: SPEL 0x004a3e20
inline void ScriptClass::Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    ScriptSymbol::Read(in, links, parent, index);
    m_members.Read(in, links, this);
    m_methods.Read(in, links, this);
}

// FUNCTION: SPEL 0x004a3e60
ScriptClass::ScriptClass(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptSymbol(TAG_CLASS)
{
    ScriptClass::Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004a4040
ScriptSymbol* ScriptClass::FindMethod(const std::string& name) const
{
    return m_methods.Find(name);
}

// FUNCTION: SPEL 0x004a4050
int ScriptClass::Bind(ScriptItems& items)
{
    int errors = m_methods.Bind(items);
    return errors + m_members.Bind(items);
}

// SYNTHETIC: SPEL 0x004a4080
// $CRT_CPP_Initializer
