// The messages of the script runtime. The names are ours.
#ifndef DAVI_SCRIPT_LOG_H
#define DAVI_SCRIPT_LOG_H

#include <ostream>
#include <string>

extern std::ostream* g_scriptLog; // 0x0059b3f8

void PrintScriptError(std::string text);        // 0x0049f720
void ThrowScriptError(const char* format, ...); // 0x0049f830
void LogScript(const char* format, ...);        // 0x004a3c00
void WriteScriptLog(std::string text);          // 0x004a3c30

#endif
