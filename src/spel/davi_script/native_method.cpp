// The methods of the program that a script can call.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"
#include "items.h"
#include "stream.h"

// FUNCTION: SPEL 0x004ab790
std::string NativeMethod::GetFullName() const
{
    return m_parent->GetName() + "." + m_name;
}

// FUNCTION: SPEL 0x004ab870
std::ostream& NativeMethod::Print(std::ostream& out) const
{
    return out << "Method " << GetFullName() << "(" << m_parameters << ")\n";
}

// FUNCTION: SPEL 0x004ab940
int NativeMethod::Bind(ScriptItems& items)
{
    return !items.Find(m_parent->GetName().c_str(), m_name.c_str(), (void**)&m_function, 0);
}

// The object is on top of the stack.
// FUNCTION: SPEL 0x004ab9e0
void NativeMethod::Call(ScriptStack& stack)
{
    const void* object = stack.PopObject();
    ScriptStackValue result = m_function(object, stack.PopArguments(m_parameters.size() - 1));
    if (!result.IsVoid())
        stack.Push(ScriptStackValue(result));
}

// FUNCTION: SPEL 0x004abad0
NativeMethod::NativeMethod(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptFunction(TAG_NATIVE_METHOD)
{
    ScriptFunction::Read(in, links, parent, index);
}

// SYNTHETIC: SPEL 0x004abc00
// $CRT_CPP_Initializer
