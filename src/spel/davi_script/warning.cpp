// The warnings about a script.
// The original has no path of this file; its name and all the names in it are ours.
#include <vector>

#include "stream.h"
#include "warning.h"

// The numbers of the warnings that are not shown. Nothing in the game fills this list.
// GLOBAL: SPEL 0x0059b400
static std::vector<int> s_hiddenWarnings;

// Hides all warnings, but nothing in the game sets it.
// GLOBAL: SPEL 0x0059b410
static bool s_hidesWarnings;

static inline bool IsHidden(int number)
{
    for (std::vector<int>::iterator hidden = s_hiddenWarnings.begin(); hidden != s_hiddenWarnings.end(); ++hidden)
        if (*hidden == number)
            return true;
    return false;
}

// FUNCTION: SPEL 0x004af1a0
std::string GetWarning(int number, const char* format, ...)
{
    return s_hidesWarnings || IsHidden(number)
               ? ""
               : "Warning W" + FormatInt(number) + ": " + FormatArguments(&format) + "\n";
}

// SYNTHETIC: SPEL 0x004af490
// $CRT_CPP_Initializer
