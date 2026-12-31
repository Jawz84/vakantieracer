// The parameters of the functions of a script.
// The original has no path of this file; its name and all the names in it are ours.
#include "function.h"

// The arguments lie below the variables of the function in the stack.
inline int ScriptParameter::GetPlace(const ScriptFrame& frame) const
{
    const ScriptFunction* function = (const ScriptFunction*)m_parent;
    return frame.m_base + m_index - function->m_parameters.size();
}
