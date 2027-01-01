// Reads and writes the parts of a compiled script (.dso). The original has no path of this file;
// its name and all the names in it are ours.
#include <stdarg.h>
#include <stdio.h>
#include <strstream>

#include "stream.h"

// FUNCTION: SPEL 0x004a48a0
std::string FormatInt(int value)
{
    char text[10] = "";
    std::ostrstream stream(text, sizeof(text));
    stream << value;
    return text;
}

// FUNCTION: SPEL 0x004a49b0
void ReadString(std::istream& in, std::string& value)
{
    short length;
    char text[1024];
    in.read((char*)&length, sizeof(length));
    int count = length;
    in.read(text, count);
    text[count] = 0;
    value = std::string(text);
}

// FUNCTION: SPEL 0x004a4b70
void WriteString(std::ostream& out, const std::string& value)
{
    short length = value.length();
    out.write((char*)&length, sizeof(length));
    out.write(value.c_str(), value.length());
}

// FUNCTION: SPEL 0x004a4bb0
void WriteInt(std::ostream& out, int value)
{
    out.write((char*)&value, sizeof(value));
}

// FUNCTION: SPEL 0x004a4bd0
void WriteShort(std::ostream& out, short value)
{
    out.write((char*)&value, sizeof(value));
}

// FUNCTION: SPEL 0x004a4bf0
void WriteDouble(std::ostream& out, double value)
{
    out.write((char*)&value, sizeof(value));
}

// FUNCTION: SPEL 0x004a4c10
void ReadInt(std::istream& in, int& value)
{
    in.read((char*)&value, sizeof(value));
}

// The code is that of ReadInt, and the linker kept only one of the two.
void ReadObject(std::istream& in, const void*& object)
{
    in.read((char*)&object, sizeof(object));
}

// FUNCTION: SPEL 0x004a4c30
int ReadInt(std::istream& in)
{
    int value;
    in.read((char*)&value, sizeof(value));
    return value;
}

// FUNCTION: SPEL 0x004a4c50
void ReadShort(std::istream& in, short& value)
{
    short number;
    in.read((char*)&number, sizeof(number));
    value = number;
}

// FUNCTION: SPEL 0x004a4c70
short ReadShort(std::istream& in)
{
    short value;
    in.read((char*)&value, sizeof(value));
    return value;
}

// FUNCTION: SPEL 0x004a4c90
void ReadDouble(std::istream& in, double& value)
{
    in.read((char*)&value, sizeof(value));
}

// The arguments follow the format in memory.
// FUNCTION: SPEL 0x004a4cb0
std::string FormatArguments(const char** format)
{
    char text[300];
    vsprintf(text, *format, (va_list)(format + 1));
    return text;
}

// FUNCTION: SPEL 0x004a4db0
std::string FormatScriptText(const char* format, ...)
{
    return FormatArguments(&format);
}

// SYNTHETIC: SPEL 0x004a4e00
// $CRT_CPP_Initializer
