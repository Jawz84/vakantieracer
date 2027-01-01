// Helpers of the HUD. Original file: RED\Game\prog\Hud_Utils.cpp. The names are ours. The functions before
// 0x00469fa0 lie between Hud_String.cpp and this file, so for those the file is a guess.
#include <stdio.h>
#include <string.h>

#include "../dxdraw/inifile.h"
#include "hud_utils.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_Utils.cpp"

const int TEXT_SIZE = 128;

// FUNCTION: SPEL 0x00469a60
std::string IntToString(int value)
{
    char text[TEXT_SIZE];
    _snprintf(text, TEXT_SIZE - 2, "%d", value);
    text[TEXT_SIZE - 1] = 0;
    return text;
}

// FUNCTION: SPEL 0x00469b60
std::string FloatToString(float value)
{
    char text[TEXT_SIZE];
    _snprintf(text, TEXT_SIZE - 2, "%f", value);
    text[TEXT_SIZE - 1] = 0;
    return text;
}

// Nothing calls it. A text that is not a number is thrown as a char*, not as a CHudException.
// FUNCTION: SPEL 0x00469c60
void GetIniArgumentFloat(int index, float* value)
{
    char text[TEXT_SIZE];
    get_ini_argument_string(index, text, TEXT_SIZE - 1);
    if (!sscanf(text, "%f", value))
    {
        strcat(text, " - Bad float");
        throw text;
    }
}

// FUNCTION: SPEL 0x00469cf0
float ReadIniFloat(const std::string& section, const std::string& key)
{
    char text[TEXT_SIZE];
    float value;
    read_ini_string_setting(section.c_str(), key.c_str(), text, TEXT_SIZE - 1);
    if (!sscanf(text, "%f", &value))
    {
        strcat(text, " - Bad float");
        throw text;
    }
    return value;
}

// The text of a long argument gets no zero at the end: get_ini_argument_string copies it with strncpy.
// FUNCTION: SPEL 0x00469da0
std::string GetIniArgument(int index)
{
    char text[TEXT_SIZE];
    get_ini_argument_string(index, text, TEXT_SIZE - 1);
    return text;
}

// FUNCTION: SPEL 0x00469e90
std::string ReadIniString(const std::string& section, const std::string& key)
{
    char text[TEXT_SIZE];
    read_ini_string_setting(section.c_str(), key.c_str(), text, TEXT_SIZE - 1);
    return text;
}

// The file and the line of the caller are not used.
// FUNCTION: SPEL 0x00469fa0
void CheckRange(int value, int low, int high, const std::string&, int)
{
    if (value < low || value > high)
        HUD_THROW(169, "Illegal value " + IntToString(value) + " for range [" + IntToString(low) + "," +
                           IntToString(high) + "]");
}

// FUNCTION: SPEL 0x0046a270
void CheckPointer(const void* pointer, const std::string& message, const std::string& file, int line)
{
    if (!pointer)
        throw CHudException(message + ": Invalid NULL pointer in " + file + " " + IntToString(line));
}

// Where an expression turned out to be false. Nothing calls it. It lies between this file and Overlay.cpp.
// FUNCTION: SPEL 0x0046a390
void ThrowExpressionFailed(const std::string& expression, const std::string& file, int line)
{
    throw CHudException("Expression \"" + expression + "\" failed (" + file + " " + IntToString(line) + ")");
}

// SYNTHETIC: SPEL 0x0046a4e0
// $CRT_CPP_Initializer
