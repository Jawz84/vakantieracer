// A script of the game: what the program outside the script runtime uses. The names are ours.
#ifndef DAVI_SCRIPT_PROGRAM_H
#define DAVI_SCRIPT_PROGRAM_H

#include "args.h"

class ScriptFunction;
class ScriptItems;
class ScriptUnit;

class ScriptProgram
{
public:
    ScriptProgram();                                        // 0x0048c090
    void Load(const std::string& file, ScriptItems& items); // 0x0049d8f0
    ~ScriptProgram();                                       // 0x0049dbb0

    // 0x0049dbe0
    bool CallMethod(const void* object, const std::string& className, const std::string& name, ScriptArgs& args);
    // 0x0049dc20
    bool CallMethod(const void* object, const std::string& className, const std::string& name);
    void CallMethod(const void* object, ScriptFunction* method);                       // 0x0049dc60
    ScriptFunction* FindMethod(const std::string& className, const std::string& name); // 0x0049dc80

private:
    ScriptUnit* m_unit;
};

#endif
