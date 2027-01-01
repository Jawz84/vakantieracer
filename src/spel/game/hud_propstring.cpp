// A text of the HUD in which every character takes its own width. Original file:
// RED\Game\prog\Hud_PropString.cpp.
#include "hud_string.h"

// The constructor (0x00468920) is in hud_manager.cpp for now.

// FUNCTION: SPEL 0x00468950
void CHudPropString::SetText(const std::string& text)
{
    if (m_text != text)
    {
        m_text = text;
        Layout();
    }
}

// SYNTHETIC: SPEL 0x00469340
// $CRT_CPP_Initializer
