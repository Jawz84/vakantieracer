// The functions that are written in the script itself.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"
#include "stream.h"

// FUNCTION: SPEL 0x004aacb0
bool CodeFunction::HasCode() const
{
    return m_code.size() != 0;
}

// FUNCTION: SPEL 0x004aace0
std::string CodeFunction::Check() const
{
    return HasCode() ? m_parameters.Check() + m_variables.Check() : "";
}

// FUNCTION: SPEL 0x004aaef0
void CodeFunction::Write(std::ostream& out) const
{
    ScriptFunction::Write(out);
    m_variables.Write(out);
    m_code.Write(out);
}

// It is inline because the constructor has this code in it and not a call.
// FUNCTION: SPEL 0x004aaf20
inline void CodeFunction::Read(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
{
    ScriptFunction::Read(in, links, parent, index);
    m_variables.Read(in, links, this);
    m_code.Read(in, links);
}

// FUNCTION: SPEL 0x004aaf60
std::ostream& CodeFunction::Print(std::ostream& out) const
{
    return out << GetFullName() << "(" << m_parameters << ")\n" << m_variables << m_code;
}

// FUNCTION: SPEL 0x004ab040
void CodeFunction::Call(ScriptStack& stack)
{
    ScriptFrame frame(stack);
    for (ScriptSymbolList::iterator variable = m_variables.begin(); variable != m_variables.end(); ++variable)
    {
        if ((*variable)->m_tag == TAG_VARIABLE)
            stack.Push((*variable)->GetType().GetDefault());
        else
            stack.Push(ScriptStackValue(ScriptValue()));
    }

    do
    {
        m_code.at(frame.m_next++)->Execute(frame);
    } while (frame.m_next != JUMP_RETURN);

    if (m_type.GetBase() == SCRIPT_VOID)
    {
        stack.Shrink(frame.m_base - m_parameters.size());
    }
    else
    {
        ScriptStackValue result = stack.Pop();
        stack.Shrink(frame.m_base - m_parameters.size());
        stack.Push(result);
    }
}

// FUNCTION: SPEL 0x004ab270
CodeFunction::CodeFunction(std::istream& in, ScriptLinks& links, ScriptSymbol* parent, short index)
    : ScriptFunction(TAG_FUNCTION)
{
    Read(in, links, parent, index);
}

// FUNCTION: SPEL 0x004ab3c0
CodeFunction::~CodeFunction()
{
    m_variables.Unk0x004b80b0();
}

// SYNTHETIC: SPEL 0x004ab440
// $CRT_CPP_Initializer
