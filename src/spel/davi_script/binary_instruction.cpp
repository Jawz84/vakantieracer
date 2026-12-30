// The instruction that works on the two values on top of the stack.
// The original has no path of this file; its name and all the names in it are ours.
#include "instruction.h"
#include "stream.h"

// FUNCTION: SPEL 0x004afd10
BinaryInstruction::BinaryInstruction(std::istream& in, ScriptLinks& links) : ScriptInstruction(OPCODE_BINARY)
{
    ScriptInstruction::Read(in, links);
    m_operator = in.get();
    ReadByte(in, (int&)m_type);
}

// This one and the next work on any stream, but they lie between the functions of this class.
// FUNCTION: SPEL 0x004afd80
void WriteByte(std::ostream& out, int value)
{
    out.put(value);
}

// FUNCTION: SPEL 0x004afd90
void ReadByte(std::istream& in, int& value)
{
    value = in.get();
}

// FUNCTION: SPEL 0x004b01f0
void BinaryInstruction::Describe(std::string& operation, std::string& operands) const
{
    operation = "BINOP " + GetOperatorName(m_operator);
    operands = GetTypeName(m_type);
}

// FUNCTION: SPEL 0x004b03c0
void BinaryInstruction::Execute(ScriptFrame& frame)
{
    frame.m_stack->Calculate(m_type, m_operator);
}
