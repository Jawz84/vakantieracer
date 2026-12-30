// What all the instructions of a script share.
// The original has no path of this file; its name and all the names in it are ours.
#include "instruction.h"

#include <iomanip>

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
