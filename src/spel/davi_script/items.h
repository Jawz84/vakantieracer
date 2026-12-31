// What scripts can use of the program. The names are ours.
#ifndef DAVI_SCRIPT_ITEMS_H
#define DAVI_SCRIPT_ITEMS_H

// A member of a class or, without a class, a function. The last one in a list has no m_name.
struct ScriptItem
{
    const char* m_class;
    const char* m_name;
    void* m_get; // or the function
    void* m_set;
};

typedef bool (*ScriptFindItem)(const char* className, const char* name, void** get, void** set);

class ScriptItems
{
public:
    ScriptItems(const ScriptItem* items, ScriptFindItem findItem);              // 0x0049d660
    ~ScriptItems() {}
    bool Find(const char* className, const char* name, void** get, void** set); // 0x0049d680

private:
    const ScriptItem* m_items;
    ScriptFindItem m_findItem;
};

extern const ScriptItem g_scriptBuiltins[]; // 0x0050e4b8

#endif
