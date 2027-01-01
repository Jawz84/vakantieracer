// The texts of the game in the language of the player. Original file: RED\Game\prog\lan_main.cpp.
// The names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <windows.h>

#include "../dxdraw/inifile.h"
#include "../dxdraw/initlib.h"
#include "gm_config.h"
#include "lan_main.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\lan_main.cpp"

// Set when the texts are read. Nothing reads it.
// GLOBAL: SPEL 0x0054e598
int g_areTextsLoaded;

// GLOBAL: SPEL 0x0054e59c
int g_language;

// GLOBAL: SPEL 0x0054e5a0
int g_textCount;

// GLOBAL: SPEL 0x0054e5a4
char g_texts[MAX_TEXTS][TEXT_SIZE];

// SYNTHETIC: SPEL 0x00441c70
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x004421e0
int CheckTextIndex(int index)
{
    if (index < 0 || index >= g_textCount)
        FatalError("%s (%d) Text index incorrect! \nIndex :%d, texts read: %d", SOURCE, 43, index, g_textCount);
    return index;
}

// FUNCTION: SPEL 0x00442210
void LoadTexts()
{
    char number[20];
    char language[64];
    char text[TEXT_SIZE];
    g_configFiles.Register("LANGUAGE.INI", "Language Settings");
    set_ini_filename(g_configFiles.Find("Language Settings")->c_str());
    g_language = read_ini_value_setting("SETTINGS", "language");
    switch (g_language)
    {
    case 0:
        strcpy(language, "NEDERLANDS");
        break;
    case 1:
        strcpy(language, "ENGELS");
        break;
    case 2:
        strcpy(language, "DUITS");
        break;
    default:
        FatalError("%s (%d) Illegal language set in language.ini \n Setting was: %d", SOURCE, 87, g_language);
        break;
    }
    int count = read_ini_value_setting("SETTINGS", "text_count");
    if (count < 0 || count > MAX_TEXTS)
        FatalError("%s (%d) Illegal value for nr. of texts! Value was: %d", SOURCE, 97, count);
    g_textCount = count;
    for (int i = 0; i < count; i++)
    {
        wsprintf(number, "%d", i);
        read_ini_string_setting(language, number, text, TEXT_SIZE - 1);
        if (strlen(text) == 0)
            FatalError("%s (%d) Couldn't find text for index %d, language: %s", SOURCE, 113, i, language);
        strcpy(GET_TEXT(i), text);
    }
    g_areTextsLoaded = 1;
}
