// The stack of a running script. The names are ours.
#ifndef DAVI_SCRIPT_STACK_H
#define DAVI_SCRIPT_STACK_H

#include "args.h"

// A value on the stack. The program has the code of std::vector twice, for the stack and for ScriptArgs,
// so the two hold different classes. That one is derived from the other is a guess.
// SYNTHETIC: SPEL 0x004a1090
// ScriptStackValue::~ScriptStackValue
class ScriptStackValue : public ScriptValue
{
public:
    ScriptStackValue(const ScriptValue& value) : ScriptValue(value) {}
};

class ScriptStack
{
public:
    ScriptStackValue Get(int index) const;          // 0x004a5900

private:
    std::vector<ScriptStackValue> m_values;
};

#endif
