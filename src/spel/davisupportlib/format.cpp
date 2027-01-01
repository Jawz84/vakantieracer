// Text for messages. The name is ours, and the folder is a guess (see format.h).
#include "format.h"

#include <stdarg.h>
#include <stdio.h>

// The end of Ovl_WaitScreen.cpp. reccmp looks for this pair in the file behind it (docs/MATCHING.md).
// SYNTHETIC: SPEL 0x004709a0
// $CRT_CPP_Initializer

// SYNTHETIC: SPEL 0x004709c0
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x004709e0
std::string FormatString(const char* format, ...)
{
    char text[1024];
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    return text;
}
