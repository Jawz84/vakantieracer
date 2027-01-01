// What every text of the HUD has. Original file: RED\Game\prog\Hud_String.cpp. The names are ours.
#include "hud_manager.h"
#include "hud_string.h"
#include "hud_utils.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_String.cpp"

// FUNCTION: SPEL 0x00469400
CHudString::CHudString(const std::string& name, int length, CHudFont* font, int alignment)
    : CHudComposite(name), m_font(font), m_alignment(alignment), m_size(1.0f), m_length(length)
{
    if (m_length <= 0)
        HUD_THROW(34, "Empty string " + name);
}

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

// SYNTHETIC: SPEL 0x004699f0
// $CRT_CPP_Initializer

// TEMPLATE: SPEL 0x00469a20
// ??1?$CHudList@PAVCHudElement@@@@QAE@XZ
