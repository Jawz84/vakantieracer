// The instructions of a compiled script. The names are ours.
#ifndef DAVI_SCRIPT_INSTRUCTION_H
#define DAVI_SCRIPT_INSTRUCTION_H

#include "links.h"
#include "stack.h"
#include "symbol.h"

// VTABLE: SPEL 0x004e1260
class ScriptInstruction
{
public:
    ScriptInstruction(int opcode) { m_opcode = opcode; }
    ~ScriptInstruction() {}

    virtual void Execute(ScriptFrame& frame) = 0;
    virtual void Describe(std::string& operation, std::string& operands) const = 0;
    virtual void Write(std::ostream& out) const;             // 0x004ae3a0
    virtual void Read(std::istream& in, ScriptLinks& links); // 0x004ae3b0
    std::ostream& Print(std::ostream& out) const;            // 0x004ae250

private:
    int m_opcode;
};

// VTABLE: SPEL 0x004e1270
class PushConstantInstruction : public ScriptInstruction
{
public:
    virtual void Execute(ScriptFrame& frame);                                   // 0x004aeb60
    virtual void Describe(std::string& operation, std::string& operands) const; // 0x004aeb80
    virtual void Write(std::ostream& out) const;                                // 0x004aeb10
    virtual void Read(std::istream& in, ScriptLinks& links);                    // 0x004aeb30

private:
    ScriptValue m_value;
};

// VTABLE: SPEL 0x004e13b4
class CallInstruction : public ScriptInstruction
{
public:
    virtual void Execute(ScriptFrame& frame);                                   // 0x004af500
    virtual void Describe(std::string& operation, std::string& operands) const; // 0x004af520
    virtual void Write(std::ostream& out) const;                                // 0x004b0600, shared
    virtual void Read(std::istream& in, ScriptLinks& links);                    // 0x004af4d0

private:
    ScriptFunction* m_function;
};

#endif
