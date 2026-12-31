// The variables of a script. The names are ours.
#ifndef DAVI_SCRIPT_VARIABLE_H
#define DAVI_SCRIPT_VARIABLE_H

#include "symbol.h"

class ScriptNode;

// VTABLE: SPEL 0x004e123c
class ScriptVariable : public ScriptSymbol
{
public:
    virtual std::ostream& Print(std::ostream& out) const; // 0x004a9b20
    virtual void Pop(ScriptFrame& frame) = 0;
    virtual void Set(ScriptFrame& frame, const ScriptValue& value) = 0;
    virtual void Push(ScriptFrame& frame) = 0;
    virtual void Update(int operation, ScriptFrame& frame, const ScriptValue& value) = 0;

protected:
    ScriptNode* m_unk0x28; // the destructor (0x004a9a20, not written yet) deletes it; nothing found so far sets it
    bool m_used;
    bool m_assigned;
};

#endif
