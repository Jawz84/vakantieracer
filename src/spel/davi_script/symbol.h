// The symbols of a script: classes, functions, variables and constants. The names are ours.
#ifndef DAVI_SCRIPT_SYMBOL_H
#define DAVI_SCRIPT_SYMBOL_H

#include <string>

#include "args.h"
#include "links.h"
#include "stack.h"
#include "value.h"

// What a symbol is, as a compiled script writes it.
enum ScriptSymbolTag
{
    TAG_MEMBER = 0x32,
    TAG_CONSTANT,
    TAG_PARAMETER,
    TAG_VARIABLE,
    TAG_NATIVE_VARIABLE,
    TAG_FUNCTION,
    TAG_NATIVE_METHOD,
    TAG_METHOD,
    TAG_NATIVE_FUNCTION,
    TAG_CLASS,
    TAG_PROGRAM
};

// The type of a variable or of the result of a function.
class ScriptVariableType
{
public:
    ScriptVariableType();                // 0x004a8d90
    ScriptVariableType(ScriptType base); // 0x004a8da0
    ~ScriptVariableType() {}
    ScriptValue GetDefault() const;                  // 0x004a8980
    std::string GetName() const;                     // 0x004a8b90
    void Read(std::istream& in, ScriptLinks& links); // 0x004a8d30
    void Write(std::ostream& out) const;             // 0x004a8d60

    ScriptSymbol* m_class; // of an object
    ScriptType m_base;
};

bool operator==(const ScriptVariableType& left, const ScriptVariableType& right); // 0x004a8950
std::ostream& operator<<(std::ostream& out, const ScriptVariableType& type);      // 0x004a8dc0
std::string GetTypeName(ScriptType type);                                         // 0x004a8a20

class ScriptItems;

// VTABLE: SPEL 0x004e11c0
class ScriptSymbol
{
public:
    ScriptSymbol(int tag)
    {
        m_tag = tag;
        m_parent = 0;
        m_type = SCRIPT_VOID;
        m_name = "";
        m_index = -1;
    }

    // FUNCTION: SPEL 0x004a3ff0
    ~ScriptSymbol() {}

    // FUNCTION: SPEL 0x004a1140
    virtual std::string Check() const { return ""; }

    // FUNCTION: SPEL 0x004a1210
    virtual int Bind(ScriptItems& items) { return 0; }

    virtual void Write(std::ostream& out) const;                                                // 0x004a1660
    virtual void Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a1690
    virtual std::ostream& Print(std::ostream& out) const;                                       // 0x004a16f0

    // FUNCTION: SPEL 0x004a1120
    ScriptVariableType GetType() const { return m_type; }

    // FUNCTION: SPEL 0x004a9230
    std::string GetName() const { return m_name; }

    bool IsFunction() const;     // 0x004a17a0
    std::string GetPath() const; // 0x004a18b0

    int m_tag;
    ScriptSymbol* m_parent;
    std::string m_name;
    ScriptVariableType m_type;
    short m_index;
};

std::ostream& operator<<(std::ostream& out, const ScriptSymbol& symbol);                             // 0x004a18a0
int PeekTag(std::istream& in);                                                                       // 0x004a16e0
bool IsFunctionTag(int tag);                                                                         // 0x004a1780
ScriptSymbol* ReadSymbol(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index);   // 0x004a17c0
ScriptSymbol* ReadFunction(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a9890
ScriptSymbol* ReadVariable(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index); // 0x004a9b70

// Where a running function is.
struct ScriptFrame
{
    ScriptStack* m_stack;
    int m_base; // of the arguments and variables in the stack
    int m_next; // instruction
};

class ScriptVariable : public ScriptSymbol
{
public:
    virtual void Pop(ScriptFrame& frame) = 0;
    virtual void Set(ScriptFrame& frame, const ScriptValue& value) = 0;
    virtual void Push(ScriptFrame& frame) = 0;
    virtual void Update(int operation, ScriptFrame& frame, const ScriptValue& value) = 0;
};

class ScriptCallable
{
public:
    virtual void Call(ScriptStack& stack) = 0;
};

class ScriptFunction : public ScriptSymbol, public ScriptCallable
{
public:
    virtual std::string GetFullName() const = 0;
    virtual bool IsEventHandler() const; // 0x004a9360

    void CheckArguments(const ScriptArgs& args) const; // 0x004a9370
    void CheckNoArguments() const;                     // 0x004a95b0
};

#endif
