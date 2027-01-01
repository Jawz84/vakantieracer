// The functions that every script can call. The original has no path of this file; its name and
// all the names in it are ours, but the scripts know the functions by the names in the table.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "args.h"
#include "items.h"

// FUNCTION: SPEL 0x0049fe90
static ScriptValue Sin(ScriptArgs& args)
{
    return ScriptValue(sin(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x0049ff10
static ScriptValue Cos(ScriptArgs& args)
{
    return ScriptValue(cos(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x0049ff90
static ScriptValue Acos(ScriptArgs& args)
{
    return ScriptValue(acos(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x004a0010
static ScriptValue Asin(ScriptArgs& args)
{
    return ScriptValue(asin(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x004a0090
static ScriptValue Atan(ScriptArgs& args)
{
    return ScriptValue(atan(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x004a0110
static ScriptValue Tan(ScriptArgs& args)
{
    return ScriptValue(tan(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x004a0190
static ScriptValue Log(ScriptArgs& args)
{
    return ScriptValue(log(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x004a0210
static ScriptValue Log10(ScriptArgs& args)
{
    return ScriptValue(log10(args.Get(0).GetDouble()));
}

// FUNCTION: SPEL 0x004a0290
static ScriptValue Exp(ScriptArgs& args)
{
    return ScriptValue(exp(args.Get(0).GetDouble()));
}

// A plain "" becomes an object and not a text, in this function and the next two.
// FUNCTION: SPEL 0x004a0320
static ScriptValue Left(ScriptArgs& args)
{
    std::string text = args.Get(0).GetString();
    int count = args.Get(1).GetInt();
    if (count <= 0)
        return ScriptValue("");
    return ScriptValue(std::string(text, 0, count));
}

// FUNCTION: SPEL 0x004a0470
static ScriptValue Right(ScriptArgs& args)
{
    std::string text = args.Get(0).GetString();
    int length = text.length();
    int count = args.Get(1).GetInt();
    if (count <= 0)
        return ScriptValue("");
    if (count <= length)
        return ScriptValue(std::string(text, length - count, count));
    return ScriptValue(text);
}

// This counts from the end of the text instead of from the start when the part fits in it.
// FUNCTION: SPEL 0x004a05e0
static ScriptValue Mid(ScriptArgs& args)
{
    std::string text = args.Get(0).GetString();
    int length = text.length();
    int start = args.Get(1).GetInt();
    if (start <= 0)
        start = 0;
    int count = args.Get(2).GetInt();
    if (count <= 0)
        return ScriptValue("");
    if (start + count <= length)
        return ScriptValue(std::string(text, length - count - start, count));
    else
        return ScriptValue(std::string(text, start, length - start));
}

// FUNCTION: SPEL 0x004a07f0
static ScriptValue Strlen(ScriptArgs& args)
{
    int length = args.Get(0).GetString().length();
    return ScriptValue(length);
}

// FUNCTION: SPEL 0x004a08a0
static ScriptValue Strcmp(ScriptArgs& args)
{
    return ScriptValue(strcmp(args.Get(0).GetString().c_str(), args.Get(1).GetString().c_str()));
}

// FUNCTION: SPEL 0x004a0a00
static ScriptValue Stricmp(ScriptArgs& args)
{
    return ScriptValue(_stricmp(args.Get(0).GetString().c_str(), args.Get(1).GetString().c_str()));
}

// FUNCTION: SPEL 0x004a0b40
static ScriptValue Strnicmp(ScriptArgs& args)
{
    return ScriptValue(_strnicmp(args.Get(0).GetString().c_str(), args.Get(1).GetString().c_str(),
                                 args.Get(2).GetInt()));
}

// FUNCTION: SPEL 0x004a0cb0
static ScriptValue Strncmp(ScriptArgs& args)
{
    return ScriptValue(strncmp(args.Get(0).GetString().c_str(), args.Get(1).GetString().c_str(), args.Get(2).GetInt()));
}

// FUNCTION: SPEL 0x004a0e20
static ScriptValue Puts(ScriptArgs& args)
{
    puts(args.Get(0).GetString().c_str());
    return ScriptValue();
}

// FUNCTION: SPEL 0x004a0ee0
static ScriptValue Rand(ScriptArgs& args)
{
    return ScriptValue(rand());
}

// It does nothing.
// FUNCTION: SPEL 0x004a0f00
static ScriptValue PlayWav(ScriptArgs& args)
{
    return ScriptValue();
}

// GLOBAL: SPEL 0x0050e4b8
const ScriptItem g_scriptBuiltins[] = {
    {0, "sin", Sin},
    {0, "cos", Cos},
    {0, "tan", Tan},
    {0, "acos", Acos},
    {0, "atan", Atan},
    {0, "asin", Asin},
    {0, "exp", Exp},
    {0, "log", Log},
    {0, "log10", Log10},
    {0, "left", Left},
    {0, "right", Right},
    {0, "mid", Mid},
    {0, "strlen", Strlen},
    {0, "strcmp", Strcmp},
    {0, "stricmp", Stricmp},
    {0, "strnicmp", Strnicmp},
    {0, "strncmp", Strncmp},
    {0, "puts", Puts},
    {0, "rand", Rand},
    {0, "PlayWav", PlayWav},
    {0, 0, 0},
};

// SYNTHETIC: SPEL 0x004a0f20
// $CRT_CPP_Initializer
