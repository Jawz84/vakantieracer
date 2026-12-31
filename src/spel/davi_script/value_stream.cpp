// Prints the values of a script. The functions that read and write them (0x004a9fb0 and 0x004aa030)
// lie between these and are not written yet.
// The original has no path of this file; its name and all the names in it are ours.
#include "stream.h"
#include "value.h"

// FUNCTION: SPEL 0x004a9ee0
std::ostream& operator<<(std::ostream& out, const ScriptValue& value)
{
    switch (value.m_type)
    {
    case SCRIPT_INT:
        return out << value.m_int;
    case SCRIPT_STRING:
        return out << "\"" << *value.m_string << "\"";
    case SCRIPT_DOUBLE:
        return out << value.m_double;
    case SCRIPT_OBJECT:
        return out << "(Obj " << value.m_object << ")";
    case SCRIPT_VOID:
        return out << "<void>";
    default:
        return out;
    }
}

// FUNCTION: SPEL 0x004aa160
std::string ScriptValue::ToString() const
{
    switch (m_type)
    {
    case SCRIPT_INT:
        return FormatScriptText("%d", m_int);
    case SCRIPT_STRING:
        return *m_string;
    case SCRIPT_DOUBLE:
        return FormatScriptText("%lf", m_double);
    case SCRIPT_OBJECT:
        return FormatScriptText("OBJ %p", m_object);
    case SCRIPT_VOID:
        return FormatScriptText("<void>");
    default:
        return "";
    }
}
