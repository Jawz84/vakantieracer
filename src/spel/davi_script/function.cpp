// What all the functions of a script share.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"
#include "log.h"
#include "stream.h"

// FUNCTION: SPEL 0x004a9360
bool ScriptFunction::HasCode() const
{
    return false;
}

// Throws a text when the arguments are not what an event handler wants. The object is a parameter as well.
// Two bugs of the original: it compares every argument with the type of the first parameter, and its message gets no
// value for %d and gets the names of the types as std::string objects.
// FUNCTION: SPEL 0x004a9370
void ScriptFunction::CheckArguments(const ScriptArgs& args) const
{
    if (args.GetCount() + 1 != m_parameters.size())
    {
        WriteScriptLog("Davi-script: incorrect number of arguments to eventhandler " + GetName());
        throw "Davi-script: incorrect number of arguments to eventhandler " + GetName();
    }
    ScriptSymbolList::const_iterator parameter = m_parameters.begin();
    for (ScriptArgs::const_iterator arg = args.begin(); arg != args.end(); ++arg)
    {
        if ((*parameter)->m_type.GetBase() != arg->GetType())
        {
            std::string message =
                FormatScriptText("Davi-script: Bad call to eventhandler %s: arg %d has type '%s' instead of '%s'",
                                 m_name.c_str(), GetTypeName(arg->GetType()),
                                 GetTypeName((*parameter)->m_type.GetBase()));
            WriteScriptLog(message + "\n");
            throw message;
        }
    }
}

// FUNCTION: SPEL 0x004a95b0
void ScriptFunction::CheckNoArguments() const
{
    if (m_parameters.size() != 1)
    {
        WriteScriptLog("Davi-script: incorrect number of arguments to eventhandler " + GetName());
        throw "Davi-script: incorrect number of arguments to eventhandler " + GetName();
    }
}

// FUNCTION: SPEL 0x004a96b0
ScriptFunction::~ScriptFunction()
{
    m_parameters.Unk0x004b80b0();
}

// FUNCTION: SPEL 0x004a9760
void ScriptFunction::Write(std::ostream& out) const
{
    ScriptSymbol::Write(out);
    m_parameters.Write(out);
}

// FUNCTION: SPEL 0x004a9780
void ScriptFunction::Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    ScriptSymbol::Read(in, links, parent, index);
    m_parameters.Read(in, links, this);
}

// FUNCTION: SPEL 0x004a97c0
std::ostream& ScriptFunction::Print(std::ostream& out) const
{
    return out << GetFullName() << "(" << m_parameters << ")\n";
}

// Reads the next function; 0 for a symbol that is something else.
// FUNCTION: SPEL 0x004a9890
ScriptSymbol* ReadFunction(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    switch (PeekTag(in))
    {
    case TAG_FUNCTION:
        return new CodeFunction(in, links, parent, index);
    case TAG_NATIVE_METHOD:
        return new NativeMethod(in, links, parent, index);
    case TAG_METHOD:
        return new ScriptMethod(in, links, parent, index);
    case TAG_NATIVE_FUNCTION:
        return new NativeFunction(in, links, parent, index);
    default:
        return 0;
    }
}

// SYNTHETIC: SPEL 0x004a9a00
// $CRT_CPP_Initializer
