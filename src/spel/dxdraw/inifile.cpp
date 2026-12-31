// Reading and writing INI files. Original file: C:\libraries\dxdraw\Inifile.cpp.
// The function names come from the messages, the variable names are ours.
#include <direct.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "initlib.h"

const int MAX_ARGUMENTS = 100;
const int ARGUMENT_SIZE = 200;

// GLOBAL: SPEL 0x0050b984
static char g_source[] = "C:\\libraries\\dxdraw\\Inifile.cpp";

// GLOBAL: SPEL 0x0058b4c0
char g_iniArguments[MAX_ARGUMENTS][ARGUMENT_SIZE];

// GLOBAL: SPEL 0x005902e0
char g_iniPath[280];

// GLOBAL: SPEL 0x0059040c
int g_iniPathSet;

// GLOBAL: SPEL 0x00590410
int g_iniArgumentCount;

// The file is in the current folder. Its name has at most 15 characters.
// FUNCTION: SPEL 0x00492d50
void set_ini_filename(const char* name)
{
    if (strlen(name) == 0 || strlen(name) > 15)
        FatalError("(set_ini_filename) %s(%d) : filename has incorrect lenght.", g_source, 64);

    _getcwd(g_iniPath, sizeof(g_iniPath));
    if (g_iniPath[strlen(g_iniPath) - 1] != '\\')
        strcat(g_iniPath, "\\");
    strcat(g_iniPath, name);
    g_iniPathSet = 1;
}

// FUNCTION: SPEL 0x00492e20
void write_ini_string_setting(const char* section, const char* key, const char* value)
{
    if (!g_iniPathSet)
        FatalError("(write_ini_string_setting) %s(%d) : No ini file set, use set_ini_filename .", g_source, 116);
    WritePrivateProfileStringA(section, key, value, g_iniPath);
}

// FUNCTION: SPEL 0x00492e60
void write_ini_value_setting(const char* section, const char* key, int value)
{
    char text[36];

    if (!g_iniPathSet)
        FatalError("(write_ini_value_setting) %s(%d) : No ini file set, use set_ini_filename .", g_source, 140);
    _itoa(value, text, 10);
    WritePrivateProfileStringA(section, key, text, g_iniPath);
}

// FUNCTION: SPEL 0x00492ec0
unsigned int read_ini_value_setting(const char* section, const char* key)
{
    if (!g_iniPathSet)
        FatalError("(read_ini_value_setting) %s(%d) : No ini file set, use set_ini_filename .", g_source, 164);
    return GetPrivateProfileIntA(section, key, 0, g_iniPath);
}

// Without the key, the result is an empty text.
// FUNCTION: SPEL 0x00492f00
void read_ini_string_setting(const char* section, const char* key, char* text, int size)
{
    if (!g_iniPathSet)
        FatalError("(read_ini_string_setting) %s(%d) : No ini file set, use set_ini_filename .", g_source, 186);
    // STRING: SPEL 0x00563a50
    GetPrivateProfileStringA(section, key, "", text, size, g_iniPath);
}

// Puts the parts of the line in g_iniArguments and returns how many there are.
// FUNCTION: SPEL 0x00492f50
int get_ini_arguments_online(const char* line, const char* separators)
{
    char letter[] = " ";
    char defaultSeparators[] = ",=:";
    char argument[ARGUMENT_SIZE];
    int count = 0;
    int length = 0;

    if (!separators)
        separators = defaultSeparators;

    while (*line)
    {
        letter[0] = *line;
        letter[1] = 0;
        if (strstr(separators, letter))
        {
            argument[length] = 0;
            strcpy(g_iniArguments[count], argument);
            line++;
            count++;
            if (count > MAX_ARGUMENTS)
                FatalError("(get_ini_arguments_online) %s(%d) : to many arguments on a line (max. %d).", g_source, 231,
                           MAX_ARGUMENTS);
            length = 0;
        }
        else
        {
            argument[length] = *line++;
            length++;
            if (length > ARGUMENT_SIZE - 2)
                FatalError("(get_ini_arguments_online) %s(%d) : the lenght of an argument is to big (max. %d).", g_source, 245,
                           ARGUMENT_SIZE - 2);
        }
    }
    argument[length] = 0;
    strcpy(g_iniArguments[count], argument);
    count++;
    g_iniArgumentCount = count;
    return count;
}

// FUNCTION: SPEL 0x004930b0
int get_ini_argument_value(int index)
{
    if (index < 0 || index > g_iniArgumentCount)
        FatalError("(get_ini_argument_value) %s(%d) : index is invalid (%d) (max.%d).", g_source, 271, index,
                   g_iniArgumentCount);
    return atoi(g_iniArguments[index]);
}

// The message names the function above: a copy that was not changed. The name is ours.
// FUNCTION: SPEL 0x00493100
void get_ini_argument_string(int index, char* text, int size)
{
    if (index < 0 || index > g_iniArgumentCount)
        FatalError("(get_ini_argument_value) %s(%d) : index is invalid (%d) (max.%d).", g_source, 291, index,
                   g_iniArgumentCount);
    strncpy(text, g_iniArguments[index], size);
}

// 0x100 in the number of the key means: together with Shift. Without it Shift has to be up. The function lies
// between Inifile.cpp and Fileio.cpp; that it belongs here is a guess.
// FUNCTION: SPEL 0x00493150
int IsKeyDown(int key)
{
    if (key & 0x100)
    {
        if (GetAsyncKeyState(VK_SHIFT) < 0)
            return GetAsyncKeyState(key) < 0 ? -1 : 0;
    }
    else
    {
        if (GetAsyncKeyState(VK_SHIFT) >= 0)
            return GetAsyncKeyState(key) < 0 ? -1 : 0;
    }
    return 0;
}
