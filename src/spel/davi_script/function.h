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
    ScriptFunction(int tag) : ScriptSymbol(tag) {}
    ~ScriptFunction(); // 0x004a96b0

    virtual void Write(std::ostream& out) const;                                                // 0x004a9760
    virtual void Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a9780
    virtual std::ostream& Print(std::ostream& out) const;                                       // 0x004a97c0
    virtual std::string GetFullName() const { return m_name; }                                  // the code of 0x004a9230
    virtual bool HasCode() const;                                                               // 0x004a9360

    ScriptSymbol* GetParameter(int index) const { return m_parameters.at(index); }
    void CheckArguments(const ScriptArgs& args) const; // 0x004a9370
    void CheckNoArguments() const;                     // 0x004a95b0

    ScriptSymbolList m_parameters;
};

// A function that is written in the script.
// VTABLE: SPEL 0x004e1284 ScriptSymbol
// VTABLE: SPEL 0x004e1280 ScriptCallable
class CodeFunction : public ScriptFunction
{
public:
    CodeFunction(int tag) : ScriptFunction(tag) {}
    CodeFunction(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index);      // 0x004ab270
    ~CodeFunction();                                                                            // 0x004ab3c0
    virtual std::string Check() const;                                                          // 0x004aace0
    virtual void Write(std::ostream& out) const;                                                // 0x004aaef0
    virtual void Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004aaf20
    virtual std::ostream& Print(std::ostream& out) const;                                       // 0x004aaf60
    virtual bool HasCode() const;                                                               // 0x004aacb0
    virtual void Call(ScriptStack& stack);                                                      // 0x004ab040

    ScriptSymbol* GetVariable(int index) const { return m_variables.at(index); }

protected:
    ScriptSymbolList m_variables;
    ScriptInstructionList m_code;
};

// A method of a class of the script.
// VTABLE: SPEL 0x004e11ec ScriptSymbol
// VTABLE: SPEL 0x004e11e8 ScriptCallable
class ScriptMethod : public CodeFunction
{
public:
    ScriptMethod(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a90f0
    virtual std::ostream& Print(std::ostream& out) const;                                  // 0x004a9010
    virtual std::string GetFullName() const;                                               // 0x004a8e70
};

// A function of the program itself.
// VTABLE: SPEL 0x004e12a4 ScriptSymbol
// VTABLE: SPEL 0x004e12a0 ScriptCallable
class NativeFunction : public ScriptFunction
{
public:
    NativeFunction(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004ab610
    virtual int Bind(ScriptItems& items);                                                    // 0x004ab740
    virtual std::ostream& Print(std::ostream& out) const;                                    // 0x004ab460
    virtual void Call(ScriptStack& stack);                                                   // 0x004ab530

private:
    ScriptStackValue (*m_function)(const ScriptArgs& args);
};

// A method of a class of the program itself.
// VTABLE: SPEL 0x004e12c4 ScriptSymbol
// VTABLE: SPEL 0x004e12c0 ScriptCallable
class NativeMethod : public ScriptFunction
{
public:
    NativeMethod(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004abad0
    virtual int Bind(ScriptItems& items);                                                  // 0x004ab940
    virtual std::ostream& Print(std::ostream& out) const;                                  // 0x004ab870
    virtual std::string GetFullName() const;                                               // 0x004ab790
    virtual void Call(ScriptStack& stack);                                                 // 0x004ab9e0

private:
    ScriptStackValue (*m_function)(const void* object, const ScriptArgs& args);
};

#endif
