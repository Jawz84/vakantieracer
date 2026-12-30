// The instruction that works on the one value on top of the stack.
// The original has no path of this file; its name and all the names in it are ours.
#include "instruction.h"
#include "stream.h"

// BinaryInstruction has the same Write and Read. The linker kept these for both classes, so the other
// two are only declared.
// FUNCTION: SPEL 0x004af7f0
void UnaryInstruction::Write(std::ostream& out) const
{
    ScriptInstruction::Write(out);
    PutByte(out, m_operator);
    WriteByte(out, m_type);
}

// FUNCTION: SPEL 0x004af820
void UnaryInstruction::Read(std::istream& in, ScriptLinks& links)
{
    ScriptInstruction::Read(in, links);
    m_operator = in.get();
    ReadByte(in, (int&)m_type);
}
