// The instruction that puts a constant on the stack.
// The original has no path of this file; its name and all the names in it are ours.
#include "instruction.h"

// FUNCTION: SPEL 0x004aeb10
void PushConstantInstruction::Write(std::ostream& out) const
{
    ScriptInstruction::Write(out);
    m_value.Write(out);
}

// FUNCTION: SPEL 0x004aeb30
void PushConstantInstruction::Read(std::istream& in, ScriptLinks& links)
{
    ScriptInstruction::Read(in, links);
    m_value.Read(in);
}

// FUNCTION: SPEL 0x004aeb60
void PushConstantInstruction::Execute(ScriptFrame& frame)
{
    frame.m_stack->Push(m_value);
}

// FUNCTION: SPEL 0x004aeb80
void PushConstantInstruction::Describe(std::string& operation, std::string& operands) const
{
    operation = "PUSHCONST";
    operands = m_value.ToString();
}

// SYNTHETIC: SPEL 0x004aed00
// $CRT_CPP_Initializer
