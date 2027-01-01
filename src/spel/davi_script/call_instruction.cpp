// The instruction that calls a function.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"

// PushVariableInstruction has the same Read and Write. The linker kept this Read for both classes, and
// the Write in variable_instruction.cpp, so the other two are only declared.
// FUNCTION: SPEL 0x004af4d0
void CallInstruction::Read(std::istream& in, ScriptLinks& links)
{
    ScriptInstruction::Read(in, links);
    ReadLink(in, (ScriptSymbol**)&m_function, links);
}

// FUNCTION: SPEL 0x004af500
void CallInstruction::Execute(ScriptFrame& frame)
{
    m_function->Call(*frame.m_stack);
}

// FUNCTION: SPEL 0x004af520
void CallInstruction::Describe(std::string& operation, std::string& operands) const
{
    operation = "CALL";
    operands = m_function->GetFullName();
}

// SYNTHETIC: SPEL 0x004af6a0
// $CRT_CPP_Initializer
