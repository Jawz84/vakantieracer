// What every text of the HUD has. Original file: RED\Game\prog\Hud_String.cpp. The names are ours.
#include "hud_manager.h"
#include "hud_string.h"
#include "hud_utils.h"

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

// One element per character, named after the text and its place.
// FUNCTION: SPEL 0x004696e0
void CHudString::CreateCharacters(CHudManager* manager)
{
    for (int i = 0; i < m_length; i++)
    {
        std::string name = m_name + IntToString(i);
        CHudElement* character = manager->AddElement(this, name);
        character->SetVisible(true);
        m_characters.Add(character);
    }
}
