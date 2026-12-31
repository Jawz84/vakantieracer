// The functions of a script. The names are ours.
#ifndef DAVI_SCRIPT_FUNCTION_H
#define DAVI_SCRIPT_FUNCTION_H

#include "instruction.h"
#include "module.h"

// VTABLE: SPEL 0x004e1228
class ScriptCallable
{
public:
    // FUNCTION: SPEL 0x004a9220
    ~ScriptCallable() {}

    virtual void Call(ScriptStack& stack) = 0;
};

// The third base class of a function. Nothing found so far reads its member.
class ScriptFlag
{
public:
    ScriptFlag() : m_unk0x00(false) {}
    ~ScriptFlag() {}

private:
    bool m_unk0x00;
};

// VTABLE: SPEL 0x004e120c ScriptSymbol
// VTABLE: SPEL 0x004e1208 ScriptCallable
class ScriptFunction : public ScriptSymbol, public ScriptCallable, public ScriptFlag
{
public:
    virtual void Write(std::ostream& out) const;                                                // 0x004a9760
    virtual void Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a9780
    virtual std::ostream& Print(std::ostream& out) const;                                       // 0x004a97c0
    virtual std::string GetFullName() const { return m_name; }                                  // the code of 0x004a9230
    virtual bool HasCode() const;                                                               // 0x004a9360

    void CheckArguments(const ScriptArgs& args) const; // 0x004a9370
    void CheckNoArguments() const;                     // 0x004a95b0

    ScriptSymbolList m_parameters;
};

#endif
