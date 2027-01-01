// The way to a symbol of a script.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"
#include "stream.h"

// What a compiled script has for the path of no symbol.
const int NO_PATH = 0xff;

// FUNCTION: SPEL 0x004adc50
ScriptPath::ScriptPath(const ScriptSymbol* symbol)
{
    if (symbol == 0)
    {
        m_count = NO_PATH;
        return;
    }
    m_count = 0;
    while (symbol->m_tag != TAG_PROGRAM)
    {
        m_indices[m_count] = symbol->m_index;
        m_tags[m_count] = symbol->m_tag;
        m_count++;
        symbol = symbol->m_parent;
    }
}

// FUNCTION: SPEL 0x004adca0
ScriptPath::ScriptPath(const ScriptPath& other)
{
    *this = other;
}

// FUNCTION: SPEL 0x004adcc0
ScriptPath::ScriptPath(std::istream& in)
{
    m_count = in.get();
    if (m_count != NO_PATH)
    {
        for (short i = 0; i < m_count; i++)
        {
            m_tags[i] = in.get();
            m_indices[i] = ReadShort(in);
        }
    }
}

// FUNCTION: SPEL 0x004add20
void ScriptPath::Write(std::ostream& out) const
{
    out.put(m_count);
    if (m_count != NO_PATH)
    {
        for (short i = 0; i < m_count; i++)
        {
            out.put(m_tags[i]);
            WriteShort(out, m_indices[i]);
        }
    }
}

// FUNCTION: SPEL 0x004add70
ScriptSymbol* ScriptPath::Find(ScriptSymbol* program) const
{
    if (m_count == NO_PATH)
        return 0;
    ScriptSymbol* symbol = program;
    for (short i = m_count - 1; i >= 0; i--)
    {
        int tag = symbol->m_tag;
        if (tag == TAG_PROGRAM)
        {
            switch (m_tags[i])
            {
            case TAG_CLASS:
                symbol = ((ScriptModule*)symbol)->GetClass(m_indices[i]);
                break;
            case TAG_CONSTANT:
            case TAG_VARIABLE:
            case TAG_NATIVE_VARIABLE:
                symbol = ((ScriptModule*)symbol)->GetGlobal(m_indices[i]);
                break;
            case TAG_FUNCTION:
            case TAG_NATIVE_FUNCTION:
                symbol = ((ScriptModule*)symbol)->GetFunction(m_indices[i]);
                break;
            }
        }
        else if (IsFunctionTag(tag))
        {
            switch (m_tags[i])
            {
            case TAG_PARAMETER:
                symbol = ((CodeFunction*)symbol)->GetParameter(m_indices[i]);
                break;
            case TAG_CONSTANT:
            case TAG_VARIABLE:
                symbol = ((CodeFunction*)symbol)->GetVariable(m_indices[i]);
                break;
            }
        }
        else if (tag == TAG_CLASS)
        {
            switch (m_tags[i])
            {
            case TAG_MEMBER:
                symbol = ((ScriptClass*)symbol)->GetMember(m_indices[i]);
                break;
            case TAG_NATIVE_METHOD:
            case TAG_METHOD:
                symbol = ((ScriptClass*)symbol)->GetMethod(m_indices[i]);
                break;
            }
        }
    }
    return symbol;
}

// TEMPLATE: SPEL 0x004ade90
// ?_Xran@?$vector@PAVScriptSymbol@@V?$allocator@PAVScriptSymbol@@@std@@@std@@IBEXXZ

// SYNTHETIC: SPEL 0x004adf70
// $CRT_CPP_Initializer
