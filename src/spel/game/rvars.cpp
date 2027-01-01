// The list of the variables of the console and their types. The file is a guess: it lies between
// RaceConsole.cpp and script.cpp. The names are ours.
#include "rvar.h"

// SYNTHETIC: SPEL 0x0045a8b0
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x0045a0d0
RVars::RVars()
{
}

// FUNCTION: SPEL 0x0045a160
RVars::~RVars()
{
}

// Adds a copy of the variable, if its type is known.
// FUNCTION: SPEL 0x0045a220
bool RVars::Add(const RVar* variable, std::string type)
{
    RVar* copy;
    for (int i = 0; i < m_types.GetCount(); i++)
    {
        if (m_types[i]->GetName().compare(type) == 0)
        {
            copy = m_types[i]->Create(variable);
            m_variables.Add(copy);
            return true;
        }
    }
    return false;
}

// FUNCTION: SPEL 0x0045a3b0
void RVars::Remove(const RVar* variable)
{
    for (int i = 0; i < m_variables.GetCount(); i++)
    {
        if (variable->HasNameOf(m_variables[i]))
        {
            m_variables.Remove(i);
            return;
        }
    }
}

// Gives the first variable whose name starts with the text.
// FUNCTION: SPEL 0x0045a430
bool RVars::Find(const std::string& name, RVar*& variable)
{
    for (int i = 0; i < m_variables.GetCount(); i++)
    {
        if (m_variables[i]->StartsWith(name))
        {
            variable = m_variables[i];
            return true;
        }
    }
    return false;
}

// Adds a type, unless there is one with that name.
// FUNCTION: SPEL 0x0045a4a0
bool RVars::AddType(RVarType* type)
{
    for (int i = 0; i < m_types.GetCount(); i++)
    {
        if (m_types[i]->GetName().compare(type->GetName()) == 0)
            return false;
    }
    m_types.Add(type);
    return true;
}

// FUNCTION: SPEL 0x0045a590
RVarType::RVarType(const std::string& name)
{
    m_name = name;
}

// FUNCTION: SPEL 0x0045a710
RVarType::~RVarType()
{
}

// FUNCTION: SPEL 0x0045a760
const std::string& RVarType::GetName() const
{
    return m_name;
}

// FUNCTION: SPEL 0x0045a770
void RVarType::SetName(const std::string& name)
{
    m_name = name;
}

// VTABLE: SPEL 0x004e08a8
// class IList<RVar *>

// VTABLE: SPEL 0x004e0898
// class List<RVar *>

// VTABLE: SPEL 0x004e0888
// class IList<RVarType *>

// VTABLE: SPEL 0x004e0878
// class List<RVarType *>

// TEMPLATE: SPEL 0x0045a8e0
// ??1?$List@PAVRVar@@@@QAE@XZ
