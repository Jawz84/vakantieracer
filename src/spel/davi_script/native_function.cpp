// The functions of the program that a script can call.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"
#include "items.h"
#include "stream.h"

// FUNCTION: SPEL 0x004ab460
std::ostream& NativeFunction::Print(std::ostream& out) const
{
    return out << GetFullName() << "(" << m_parameters << ")\n";
}

// FUNCTION: SPEL 0x004ab530
void NativeFunction::Call(ScriptStack& stack)
{
    ScriptStackValue result = m_function(stack.PopArguments(m_parameters.size()));
    if (!result.IsVoid())
        stack.Push(ScriptStackValue(result));
}

// FUNCTION: SPEL 0x004ab610
NativeFunction::NativeFunction(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptFunction(TAG_NATIVE_FUNCTION)
{
    ScriptFunction::Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004ab740
int NativeFunction::Bind(ScriptItems& items)
{
    return !items.Find(0, m_name.c_str(), (void**)&m_function, 0);
}

// SYNTHETIC: SPEL 0x004ab770
// $CRT_CPP_Initializer
