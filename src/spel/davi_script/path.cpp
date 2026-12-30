// The way to a symbol of a script.
// The original has no path of this file; its name and all the names in it are ours.
#include "stream.h"
#include "symbol.h"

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
