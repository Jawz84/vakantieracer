// The lists of symbols in a compiled script. The original has no path of this file; its name and all
// the names in it are ours.
#include <string.h>

#include "module.h"
#include "stream.h"

// The code is that of the constructor of ScriptArgs, and the linker kept only one of the two.
ScriptSymbolList::ScriptSymbolList()
{
}

// FUNCTION: SPEL 0x004a4e60
ScriptSymbolList::~ScriptSymbolList()
{
    for (iterator symbol = begin(); symbol != end(); ++symbol)
        delete *symbol;
}

// FUNCTION: SPEL 0x004a4ee0
ScriptSymbol* ScriptSymbolList::Find(const std::string& name) const
{
    for (const_iterator symbol = begin(); symbol != end(); ++symbol)
        if (_stricmp(name.c_str(), (*symbol)->GetName().c_str()) == 0)
            return *symbol;
    return 0;
}

// FUNCTION: SPEL 0x004a4f90
std::ostream& operator<<(std::ostream& out, const ScriptSymbolList& list)
{
    for (ScriptSymbolList::const_iterator symbol = list.begin(); symbol != list.end(); ++symbol)
    {
        if (symbol != list.begin())
            out << ", ";
        out << **symbol;
    }
    return out;
}

// FUNCTION: SPEL 0x004a4fe0
void ScriptSymbolList::Write(std::ostream& out) const
{
    WriteInt(out, size());
    for (const_iterator symbol = begin(); symbol != end(); ++symbol)
        (*symbol)->Write(out);
}

// The test of the capacity is the wrong way round, so the original never reserves anything.
// FUNCTION: SPEL 0x004a5030
void ScriptSymbolList::Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent)
{
    int count = ReadInt(in);
    if (capacity() > count)
        reserve(count);
    for (int i = 0; i < count; i++)
        Add(ReadSymbol(in, links, parent, i));
}

// FUNCTION: SPEL 0x004a5120
std::string ScriptSymbolList::Check() const
{
    std::string errors("");
    for (const_iterator symbol = begin(); symbol != end(); ++symbol)
        errors += (*symbol)->Check();
    return errors;
}

// FUNCTION: SPEL 0x004a52f0
int ScriptSymbolList::Bind(ScriptItems& items)
{
    int errors = 0;
    for (iterator symbol = begin(); symbol != end(); ++symbol)
        errors += (*symbol)->Bind(items);
    return errors;
}

// SYNTHETIC: SPEL 0x004a5330
// $CRT_CPP_Initializer
