// A text of the HUD in which every character takes the same room. Original file:
// RED\Game\prog\Hud_FixedString.cpp.
#include "hud_string.h"
#include "hud_utils.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_FixedString.cpp"

// The constructor (0x0045fc90) is in hud_manager.cpp for now.

// FUNCTION: SPEL 0x0045fcc0
void CHudFixedString::SetText(const std::string& text)
{
    if (m_text != text)
    {
        int length = m_length < text.length() ? m_length : text.length();
        int i = 0;
        int start;
        switch (GetAlignment())
        {
        case 0:
            start = 0;
            break;
        case 1:
            start = (m_length - length) / 2;
            break;
        case 2:
            start = m_length - length;
            break;
        default:
            HUD_THROW(61, "Unknown alignment in string " + GetName());
        }

        for (; i < start; i++)
        {
            CHudElement* character = GetCharacters()[i];
            CheckPointer(character, "Null character in string", SOURCE, 68);
            character->SetObject(GetFont()->GetAnimation(' '));
        }
        for (; i < start + length; i++)
        {
            CHudElement* character = GetCharacters()[i];
            CheckPointer(character, "Null character in string", SOURCE, 77);
            character->SetObject(GetFont()->GetAnimation(text[i - start]));
        }
        for (; i < m_length; i++)
        {
            CHudElement* character = GetCharacters()[i];
            CheckPointer(character, "Null character in string", SOURCE, 86);
            character->SetObject(GetFont()->GetAnimation(' '));
        }
        m_text = text;
    }
}

// FUNCTION: SPEL 0x00460360
void CHudFixedString::Layout()
{
    int i;
    float distance = m_size / GetFont()->GetMaxWidth() * GetFont()->GetDistance();
    for (i = 0; i < m_length; i++)
    {
        CHudElement* character = GetCharacters()[i];
        CheckPointer(character, "Null character in string", SOURCE, 111);
        switch (GetAlignment())
        {
        case 0:
            character->SetPosition(Vector3((i + 0.5) * (distance + m_size), 0.0f, 0.0f));
            break;
        case 1:
            character->SetPosition(Vector3((i + (1.0 - m_length) * 0.5) * (distance + m_size), 0.0f, 0.0f));
            break;
        case 2:
            character->SetPosition(Vector3(((float)i - m_length + 0.5) * (distance + m_size), 0.0f, 0.0f));
            break;
        default:
            HUD_THROW(125, "Invalid alignment in string " + GetName());
        }
    }
}

// SYNTHETIC: SPEL 0x00460780
// $CRT_CPP_Initializer
