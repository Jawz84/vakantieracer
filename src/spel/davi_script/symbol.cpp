// The symbols of a compiled script. The original has no path of this file; its name and all the
// names in it are ours.
#include "module.h"
#include "stream.h"

// FUNCTION: SPEL 0x004a1660
void ScriptSymbol::Write(std::ostream& out) const
{
    out.put(m_tag);
    WriteString(out, m_name);
    m_type.Write(out);
}

// FUNCTION: SPEL 0x004a1690
void ScriptSymbol::Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    m_tag = in.get();
    m_parent = parent;
    ReadString(in, m_name);
    m_type.Read(in, links);
    m_index = index;
}

// FUNCTION: SPEL 0x004a16e0
int PeekTag(std::istream& in)
{
    return in.peek();
}

// FUNCTION: SPEL 0x004a16f0
std::ostream& ScriptSymbol::Print(std::ostream& out) const
{
    return out << m_tag << " " << m_name << std::endl;
}

// FUNCTION: SPEL 0x004a1780
bool IsFunctionTag(int tag)
{
    return tag >= TAG_FUNCTION && tag <= TAG_NATIVE_FUNCTION;
}

// FUNCTION: SPEL 0x004a17a0
bool ScriptSymbol::IsFunction() const
{
    return m_tag >= TAG_FUNCTION && m_tag <= TAG_NATIVE_FUNCTION;
}

// FUNCTION: SPEL 0x004a17c0
ScriptSymbol* ReadSymbol(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    int tag = in.peek();
    if (tag >= TAG_MEMBER && tag <= TAG_NATIVE_VARIABLE)
        return ReadVariable(in, links, parent, index);
    if (tag >= TAG_FUNCTION && tag <= TAG_NATIVE_FUNCTION)
        return ReadFunction(in, links, parent, index);
    return new ScriptClass(in, links, parent, index);
}

// FUNCTION: SPEL 0x004a18a0
std::ostream& operator<<(std::ostream& out, const ScriptSymbol& symbol)
{
    return symbol.Print(out);
}

// Where this symbol stands, for a message.
// FUNCTION: SPEL 0x004a18b0
std::string ScriptSymbol::GetPath() const
{
    if (m_parent->m_tag >= TAG_FUNCTION && m_parent->m_tag <= TAG_NATIVE_FUNCTION)
    {
        if (m_parent->GetType() == SCRIPT_VOID)
            return m_parent->GetPath() + "procedure " + m_parent->m_name + ": ";
        else
            return m_parent->GetPath() + "function " + m_parent->m_name + ": ";
    }
    else if (m_parent->m_tag == TAG_CLASS)
        return "class " + m_parent->m_name + ": ";
    else
        return "";
}

// SYNTHETIC: SPEL 0x004a3b90
// $CRT_CPP_Initializer
