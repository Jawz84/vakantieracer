// The symbols that a compiled script names before they are read.
// The original has no path of this file; its name and all the names in it are ours.
#include "links.h"

// Fills in all the names, once everything has been read.
// FUNCTION: SPEL 0x004a9d40
void ScriptLinks::Resolve(ScriptSymbol* program)
{
    for (std::vector<ScriptLink*>::iterator i = m_links.begin(); i != m_links.end(); i++)
    {
        ScriptLink* link = *i;
        *link->m_target = link->m_path.Find(program);
    }
}

// FUNCTION: SPEL 0x004a9d80
ScriptLinks::~ScriptLinks()
{
    for (std::vector<ScriptLink*>::iterator i = m_links.begin(); i != m_links.end(); i++)
        delete *i;
}

// FUNCTION: SPEL 0x004a9de0
void WriteLink(std::ostream& out, const ScriptSymbol* symbol)
{
    ScriptPath path(symbol);
    path.Write(out);
}

// FUNCTION: SPEL 0x004a9e30
void ReadLink(std::istream& in, ScriptSymbol** target, ScriptLinks& links)
{
    ScriptPath path(in);
    links.Add(new ScriptLink(path, target));
}

// SYNTHETIC: SPEL 0x004a9ec0
// $CRT_CPP_Initializer
