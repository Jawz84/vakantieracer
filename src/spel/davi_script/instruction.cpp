// What all the instructions of a script share.
// The original has no path of this file; its name and all the names in it are ours.
#include "instruction.h"

#include <iomanip>

// Reads the next instruction; 0 for one that is unknown.
// FUNCTION: SPEL 0x004adf90
ScriptInstruction* ReadInstruction(std::istream& in, ScriptLinks& links)
{
    switch (in.peek())
    {
    case OPCODE_JUMP:
        return new JumpInstruction(in, links);
    case OPCODE_CALL:
        return new CallInstruction(in, links);
    case OPCODE_ASSIGN:
        return new AssignInstruction(in, links);
    case OPCODE_PUSH_VARIABLE:
        return new PushVariableInstruction(in, links);
    case OPCODE_PUSH_CONSTANT:
        return new PushConstantInstruction(in, links);
    case OPCODE_POP:
        return new PopInstruction(in, links);
    case OPCODE_BINARY:
        return new BinaryInstruction(in, links);
    case OPCODE_UNARY:
        return new UnaryInstruction(in, links);
    default:
        return 0;
    }
}

// FUNCTION: SPEL 0x004ae250
std::ostream& ScriptInstruction::Print(std::ostream& out) const
{
    std::string operation, operands;
    Describe(operation, operands);
    return out << std::setiosflags(std::ios::left) << std::setw(20) << operation << operands;
}

// FUNCTION: SPEL 0x004ae3a0
void ScriptInstruction::Write(std::ostream& out) const
{
    out.put(m_opcode);
}

// FUNCTION: SPEL 0x004ae3b0
void ScriptInstruction::Read(std::istream& in, ScriptLinks&)
{
    m_opcode = in.get();
}

// SYNTHETIC: SPEL 0x004ae3d0
// $CRT_CPP_Initializer
