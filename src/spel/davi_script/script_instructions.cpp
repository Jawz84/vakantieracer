// The instructions of a function of a script.
// The original has no path of this file; its name and all the names in it are ours. The name has to come
// after module.cpp: the linker keeps the first copy of num_put::do_put(bool) (0x004a2450), and the one that
// the compiler makes in this file is not that of the original.
#include <iomanip>

#include "instruction.h"
#include "stream.h"

// FUNCTION: SPEL 0x004aa800
void ScriptInstructionList::Write(std::ostream& out) const
{
    WriteShort(out, size());
    for (const_iterator instruction = begin(); instruction != end(); ++instruction)
        (*instruction)->Write(out);
}

// FUNCTION: SPEL 0x004aa850
void ScriptInstructionList::Read(std::istream& in, ScriptLinks& links)
{
    short count;
    ReadShort(in, count);
    reserve(count);
    for (int i = 0; i < count; i++)
        push_back(ReadInstruction(in, links));
}

// FUNCTION: SPEL 0x004aaa90
std::ostream& ScriptInstructionList::Print(std::ostream& out) const
{
    int i = 0;
    for (const_iterator instruction = begin(); instruction != end(); ++instruction)
    {
        out << std::setw(4) << std::setfill('0') << std::setiosflags(std::ios::right) << i++ << "  "
            << std::resetiosflags(std::ios::right) << std::setfill(' ');
        (*instruction)->Print(out);
        out << "\n";
    }
    return out;
}

// FUNCTION: SPEL 0x004aaba0
ScriptInstructionList::~ScriptInstructionList()
{
    for (iterator instruction = begin(); instruction != end(); ++instruction)
        delete *instruction;
}

// FUNCTION: SPEL 0x004aac00
std::ostream& operator<<(std::ostream& out, const ScriptInstructionList& list)
{
    return list.Print(out);
}

// Template code of <vector> for the instructions.
// TEMPLATE: SPEL 0x004688b0
// ?size@?$vector@PAVScriptInstruction@@V?$allocator@PAVScriptInstruction@@@std@@@std@@QBEIXZ

// TEMPLATE: SPEL 0x004688d0
// ?_Ucopy@?$vector@PAVScriptInstruction@@V?$allocator@PAVScriptInstruction@@@std@@@std@@IAEPAPAVScriptInstruction@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: SPEL 0x004aac20
// ?_Ufill@?$vector@PAVScriptInstruction@@V?$allocator@PAVScriptInstruction@@@std@@@std@@IAEXPAPAVScriptInstruction@@IABQAV3@@Z

// SYNTHETIC: SPEL 0x004aac50
// $CRT_CPP_Initializer
