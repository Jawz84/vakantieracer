// The arguments of a function of a script. The names are ours.
#ifndef DAVI_SCRIPT_ARGS_H
#define DAVI_SCRIPT_ARGS_H

#include <vector>

#include "value.h"

class ScriptArgs : public std::vector<ScriptValue>
{
public:
    ScriptArgs();                            // 0x0049cce0
    ~ScriptArgs();                           // 0x0049d510
    void AddFront(const ScriptValue& value); // 0x0049cd00
    int GetCount() const;                    // 0x0049cf10
    ScriptValue Get(int index) const;        // 0x0049cf30
};

#endif
