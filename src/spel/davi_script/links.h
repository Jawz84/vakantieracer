// The places in a compiled script that name a symbol, which may not have been read yet. The names
// are ours.
#ifndef DAVI_SCRIPT_LINKS_H
#define DAVI_SCRIPT_LINKS_H

#include <istream>
#include <ostream>
#include <vector>

class ScriptSymbol;

// The way to a symbol: the kinds and numbers of the symbols around it, itself first.
struct ScriptPath
{
    ScriptPath(const ScriptSymbol* symbol); // 0x004adc50
    ScriptPath(const ScriptPath& other);    // 0x004adca0
    ScriptPath(std::istream& in);           // 0x004adcc0
    ~ScriptPath() {}
    void Write(std::ostream& out) const;             // 0x004add20
    ScriptSymbol* Find(ScriptSymbol* program) const; // 0x004add70

    short m_count;
    int m_tags[5];
    short m_indices[5];
};

struct ScriptLink
{
    ScriptLink(const ScriptPath& path, ScriptSymbol** target) : m_path(path), m_target(target) {}

    ScriptPath m_path;
    ScriptSymbol** m_target;
};

class ScriptLinks
{
public:
    void Resolve(ScriptSymbol* program); // 0x004a9d40
    ~ScriptLinks();                      // 0x004a9d80
    void Add(ScriptLink* link) { m_links.push_back(link); }

    std::vector<ScriptLink*> m_links;
};

void WriteLink(std::ostream& out, const ScriptSymbol* symbol);              // 0x004a9de0
void ReadLink(std::istream& in, ScriptSymbol** target, ScriptLinks& links); // 0x004a9e30

#endif
