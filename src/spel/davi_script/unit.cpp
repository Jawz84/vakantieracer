// A script that is loaded and can run. The original has no path of this file; its name and all
// the names in it are ours.
#include "log.h"
#include "unit.h"

// FUNCTION: SPEL 0x004a1220
ScriptUnit::~ScriptUnit()
{
}

// FUNCTION: SPEL 0x004a12c0
void ScriptUnit::Execute(const char* name)
{
    ScriptFunction* function = FindFunction(name);
    if (function)
        function->Call(m_stack);
    else
        LogScript("Execute skipped: function %s not defined\n", name);
}

// FUNCTION: SPEL 0x004a13d0
void ScriptUnit::CallMethod(const void* object, ScriptFunction* method, ScriptArgs& args)
{
    method->CheckArguments(args);
    m_stack.PushArguments(args);
    m_stack.Push(object);
    method->Call(m_stack);
}

// FUNCTION: SPEL 0x004a1460
void ScriptUnit::CallMethod(const void* object, ScriptFunction* method)
{
    method->CheckNoArguments();
    m_stack.Push(object);
    method->Call(m_stack);
}
