// Finds what a script uses of the program. The original has no path of this file;
// its name and all the names in it are ours.
#include <string.h>

#include "items.h"
#include "log.h"

// FUNCTION: SPEL 0x0049d660
ScriptItems::ScriptItems(const ScriptItem* items, ScriptFindItem findItem)
    : m_items(items), m_findItem(findItem)
{
}

static inline bool IsItem(const ScriptItem* item, const char* className, const char* name)
{
    if (_stricmp(name, item->m_name) != 0)
        return false;
    if (!className)
        return item->m_class == 0;
    if (!item->m_class)
        return false;
    return _stricmp(className, item->m_class) == 0;
}

static inline bool FindItem(const ScriptItem* items, const char* className, const char* name,
                            void** get, void** set)
{
    if (!items)
        return false;
    for (; items->m_name; items++)
        if (IsItem(items, className, name))
        {
            *get = items->m_get;
            if (set)
                *set = items->m_set;
            return true;
        }
    return false;
}

// FUNCTION: SPEL 0x0049d680
bool ScriptItems::Find(const char* className, const char* name, void** get, void** set)
{
    if (FindItem(m_items, className, name, get, set) ||
        FindItem(g_scriptBuiltins, className, name, get, set) ||
        (m_findItem && m_findItem(className, name, get, set)))
        return true;
    PrintScriptError("Davi-script: Link: Item not found: " + std::string(name));
    return false;
}

// SYNTHETIC: SPEL 0x0049d8d0
// $CRT_CPP_Initializer
