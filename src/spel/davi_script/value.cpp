// The values that scripts work with. The original has no path of this file; its name and all the
// names in it are ours.
#include "value.h"

// FUNCTION: SPEL 0x0049c710
ScriptValue::ScriptValue(double value) : m_type(SCRIPT_DOUBLE), m_double(value)
{
}

// FUNCTION: SPEL 0x0049c730
ScriptValue::ScriptValue(int value) : m_type(SCRIPT_INT), m_int(value)
{
}

// FUNCTION: SPEL 0x0049c750
ScriptValue::ScriptValue(const void* object) : m_type(SCRIPT_OBJECT), m_object(object)
{
}

// FUNCTION: SPEL 0x0049c770
ScriptValue::ScriptValue(const std::string& value) : m_type(SCRIPT_STRING)
{
    m_string = new std::string(value);
}

// FUNCTION: SPEL 0x0049c920
ScriptValue::ScriptValue() : m_type(SCRIPT_VOID)
{
}

// FUNCTION: SPEL 0x0049c930
ScriptValue::~ScriptValue()
{
    if (m_type == SCRIPT_STRING)
        delete m_string;
}

// FUNCTION: SPEL 0x0049c990
ScriptValue::ScriptValue(const ScriptValue& other) : m_type(other.m_type)
{
    switch (m_type)
    {
    case SCRIPT_DOUBLE:
        m_double = other.m_double;
        break;
    case SCRIPT_INT:
        m_int = other.m_int;
        break;
    case SCRIPT_OBJECT:
        m_object = other.m_object;
        break;
    case SCRIPT_STRING:
        m_string = new std::string(*other.m_string);
        break;
    }
}

// FUNCTION: SPEL 0x0049cb50
ScriptType ScriptValue::GetType() const
{
    return m_type;
}

// FUNCTION: SPEL 0x0049cb60
double ScriptValue::GetDouble() const
{
    return m_double;
}

// FUNCTION: SPEL 0x0049cb70
int ScriptValue::GetInt() const
{
    return m_int;
}

// The code is that of GetInt, and the linker kept only one of the two.
const void* ScriptValue::GetObject() const
{
    return m_object;
}

// FUNCTION: SPEL 0x0049cb80
std::string ScriptValue::GetString() const
{
    return *m_string;
}

// FUNCTION: SPEL 0x0049ccb0
bool ScriptValue::IsVoid() const
{
    return m_type == SCRIPT_VOID;
}

// SYNTHETIC: SPEL 0x0049ccc0
// $CRT_CPP_Initializer
