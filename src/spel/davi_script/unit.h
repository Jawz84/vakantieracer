// A script that is loaded and can run. The names are ours.
#ifndef DAVI_SCRIPT_UNIT_H
#define DAVI_SCRIPT_UNIT_H

#include "args.h"
#include "module.h"

// VTABLE: SPEL 0x004e1198
class ScriptUnit : public ScriptModule
{
public:
    ScriptUnit(std::istream& stream, ScriptItems& items); // 0x004a0f40
    ~ScriptUnit();                                        // 0x004a1220

    void Execute(const char* name);                                                // 0x004a12c0
    void CallMethod(const void* object, ScriptFunction* method, ScriptArgs& args); // 0x004a13d0
    void CallMethod(const void* object, ScriptFunction* method);                   // 0x004a1460

private:
    ScriptStack m_stack;
};

#endif
