// The classes, functions and variables of a compiled script (.dso). The names are ours.
#ifndef DAVI_SCRIPT_MODULE_H
#define DAVI_SCRIPT_MODULE_H

#include <time.h>

#include "symbol.h"

class ScriptFunction;

class ScriptSymbolList : public std::vector<ScriptSymbol*>
{
public:
    ScriptSymbolList();
    ~ScriptSymbolList();  // 0x004a4e60
    void Unk0x004b80b0(); // does nothing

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

    ScriptSymbol* GetMember(int index) const { return m_members.at(index); }
    ScriptSymbol* GetMethod(int index) const { return m_methods.at(index); }
    ScriptSymbol* FindMethod(const std::string& name) const; // 0x004a4040

private:
    ScriptSymbolList m_members;
    ScriptSymbolList m_methods;
};

// VTABLE: SPEL 0x004e11d4
class ScriptModule : public ScriptSymbol
{
public:
    ScriptModule(std::istream& in); // 0x004a40a0
    ~ScriptModule();                // 0x004a4210

    virtual void Write(std::ostream& out) const;          // 0x004a42b0
    virtual std::ostream& Print(std::ostream& out) const; // 0x004a4400
    void Load(std::istream& in);                          // 0x004a4300

    ScriptSymbol* GetClass(int index) const { return m_classes.at(index); }
    ScriptSymbol* GetFunction(int index) const { return m_functions.at(index); }
    ScriptSymbol* GetGlobal(int index) const { return m_globals.at(index); }
    ScriptClass* FindClass(const std::string& name) const;       // 0x004a4590
    ScriptFunction* FindFunction(const std::string& name) const; // 0x004a45a0

protected:
    int m_version;
    time_t m_compileTime;
    ScriptSymbolList m_classes;
    ScriptSymbolList m_functions;
    ScriptSymbolList m_globals;
};

#endif
