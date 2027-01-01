// The arguments that a script gives to a function. The original has no path of this file; its name
// and all the names in it are ours.
#include "args.h"

// FUNCTION: SPEL 0x0049cce0
ScriptArgs::ScriptArgs()
{
}

// The arguments come off the stack in reverse order.
// FUNCTION: SPEL 0x0049cd00
void ScriptArgs::AddFront(const ScriptValue& value)
{
    insert(begin(), value);
}

// FUNCTION: SPEL 0x0049cf10
int ScriptArgs::GetCount() const
{
    return size();
}

// FUNCTION: SPEL 0x0049cf30
ScriptValue ScriptArgs::Get(int index) const
{
    return at(index);
}

// FUNCTION: SPEL 0x0049d510
ScriptArgs::~ScriptArgs()
{
}

// Template code of <vector> for the arguments.
// TEMPLATE: SPEL 0x0049d550
// ?_Destroy@?$vector@VScriptValue@@V?$allocator@VScriptValue@@@std@@@std@@IAEXPAVScriptValue@@0@Z

// TEMPLATE: SPEL 0x0049d580
// ?_Ucopy@?$vector@VScriptValue@@V?$allocator@VScriptValue@@@std@@@std@@IAEPAVScriptValue@@PBV3@0PAV3@@Z

// TEMPLATE: SPEL 0x0049d5c0
// ?_Ufill@?$vector@VScriptValue@@V?$allocator@VScriptValue@@@std@@@std@@IAEXPAVScriptValue@@IABV3@@Z

// TEMPLATE: SPEL 0x0049d5f0
// ?_Construct@std@@YAXPAVScriptValue@@ABV2@@Z

// SYNTHETIC: SPEL 0x0049d640
// $CRT_CPP_Initializer
