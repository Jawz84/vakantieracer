// Loads a compiled script and calls the event handlers in it. The original has no path of this
// file; its name and all the names in it are ours.
#include <fstream>

#include "function.h"
#include "log.h"
#include "program.h"
#include "unit.h"

// The original has one function for this and Bounds::Bounds of Mesh.cpp, 0x0048c090.
ScriptProgram::ScriptProgram()
{
    m_unit = 0;
}

// FUNCTION: SPEL 0x0049d8f0
void ScriptProgram::Load(const std::string& file, ScriptItems& items)
{
    m_unit = 0;
    std::ifstream stream(file.c_str(), std::ios::in | std::ios::binary);
    if (!stream.good())
        throw "Davi-script: cannot open objectfile: " + file;
    ScriptUnit* unit = new ScriptUnit(stream, items);
    m_unit = unit;
    if (g_scriptLog)
        *g_scriptLog << *unit;
    unit->Execute("@init");
    unit->Execute("OnLoad");
}

// FUNCTION: SPEL 0x0049dbb0
ScriptProgram::~ScriptProgram()
{
    m_unit->Execute("OnUnLoad");
    delete m_unit;
}

// FUNCTION: SPEL 0x0049dbe0
bool ScriptProgram::CallMethod(const void* object, const std::string& className, const std::string& name,
                               ScriptArgs& args)
{
    ScriptFunction* method = FindMethod(className, name);
    if (!method)
        return false;
    m_unit->CallMethod(object, method, args);
    return true;
}

// FUNCTION: SPEL 0x0049dc20
bool ScriptProgram::CallMethod(const void* object, const std::string& className, const std::string& name)
{
    ScriptFunction* method = FindMethod(className, name);
    if (!method)
        return false;
    m_unit->CallMethod(object, method);
    return true;
}

// FUNCTION: SPEL 0x0049dc60
void ScriptProgram::CallMethod(const void* object, ScriptFunction* method)
{
    m_unit->CallMethod(object, method);
}

// FUNCTION: SPEL 0x0049dc80
ScriptFunction* ScriptProgram::FindMethod(const std::string& className, const std::string& name)
{
    ScriptClass* scriptClass = m_unit->FindClass(className);
    if (!scriptClass)
        throw "Davi-script: GetEvHndl: unknown class '" + className + "'";
    ScriptSymbol* symbol = scriptClass->FindMethod(name);
    if (symbol && symbol->m_tag == TAG_METHOD && ((ScriptFunction*)symbol)->HasCode())
        return (ScriptFunction*)symbol;
    return 0;
}

// SYNTHETIC: SPEL 0x0049f5a0
// $CRT_CPP_Initializer
