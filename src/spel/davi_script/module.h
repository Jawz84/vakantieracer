// The classes, functions and variables of a compiled script (.dso). The names are ours.
#ifndef DAVI_SCRIPT_MODULE_H
#define DAVI_SCRIPT_MODULE_H

#include <time.h>

#include "symbol.h"

class ScriptSymbolList : public std::vector<ScriptSymbol*>
{
public:
    ScriptSymbolList();
    ~ScriptSymbolList(); // 0x004a4e60

    void Add(ScriptSymbol* symbol)
    {
        symbol->m_index = size();
        push_back(symbol);
    }

    ScriptSymbol* Find(const std::string& name) const;                     // 0x004a4ee0
    void Write(std::ostream& out) const;                                   // 0x004a4fe0
    void Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent); // 0x004a5030
    std::string Check() const;                                             // 0x004a5120
    int Bind(ScriptItems& items);                                          // 0x004a52f0
};

std::ostream& operator<<(std::ostream& out, const ScriptSymbolList& list); // 0x004a4f90

// VTABLE: SPEL 0x004e11ac
class ScriptClass : public ScriptSymbol
{
public:
    ScriptClass(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a3e60

    virtual int Bind(ScriptItems& items);                                                       // 0x004a4050
    virtual void Write(std::ostream& out) const;                                                // 0x004a3df0
    virtual void Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a3e20
    virtual std::ostream& Print(std::ostream& out) const;                                       // 0x004a3d50

private:
    ScriptSymbolList m_members;
    ScriptSymbolList m_methods;
};

#endif
