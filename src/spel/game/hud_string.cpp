// What every text of the HUD has. Original file: RED\Game\prog\Hud_String.cpp. The names are ours.
#include "hud_string.h"

// FUNCTION: SPEL 0x00469870
CHudFont* CHudString::GetFont() const
{
    return m_font;
}

// FUNCTION: SPEL 0x00469880
int CHudString::GetAlignment() const
{
    return m_alignment;
}

// FUNCTION: SPEL 0x004698b0
CHudList<CHudElement*>& CHudString::GetCharacters()
{
    return m_characters;
}
