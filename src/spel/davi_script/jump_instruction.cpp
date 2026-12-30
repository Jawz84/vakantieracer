// The instruction that jumps to another one or ends the function.
// The original has no path of this file; its name and all the names in it are ours.
#include "instruction.h"
#include "stream.h"

// FUNCTION: SPEL 0x004ae520
void JumpInstruction::Write(std::ostream& out) const
{
    ScriptInstruction::Write(out);
    PutByte(out, m_condition);
    WriteByte(out, m_operator);
    WriteByte(out, m_type);
    WriteInt(out, m_target);
}

// FUNCTION: SPEL 0x004ae560
void JumpInstruction::Read(std::istream& in, ScriptLinks& links)
{
    ScriptInstruction::Read(in, links);
    m_condition = in.get();
    ReadByte(in, m_operator);
    ReadByte(in, (int&)m_type);
    ReadInt(in, m_target);
}
