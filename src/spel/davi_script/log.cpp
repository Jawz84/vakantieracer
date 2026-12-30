// The error messages of the script runtime. The original has no path of this file; its name and
// all the names in it are ours.
#include <iostream>

#include "log.h"
#include "stream.h"

// A copy of std::cout.
// GLOBAL: SPEL 0x0059b3a8
static std::ostream s_output = std::cout;

// FUNCTION: SPEL 0x0049f720
void PrintScriptError(std::string text)
{
    if (!text.empty())
    {
        s_output << text.c_str();
        s_output << std::endl;
        WriteScriptLog(text + "\r\n");
    }
}

// FUNCTION: SPEL 0x0049f830
void ThrowScriptError(const char* format, ...)
{
    throw "Fatal error: " + FormatArguments(&format);
}
