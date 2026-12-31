// The nodes of the tree that a script is parsed into. Nothing in the game makes one; they look like a
// part of the compiler that came along. The original has no path of this file; its name and all the
// names in it are ours.
#include "node.h"
#include "stream.h"

// Nothing found so far shows what the second argument is for.
// FUNCTION: SPEL 0x004a9a80
std::ostream& ScriptNode::Print(std::ostream& out, int) const
{
    return out << GetNodeName(m_type);
}
