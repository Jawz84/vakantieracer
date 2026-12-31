// The manager of the head-up display's overlay strings. Original file: RED\Game\prog\Hud_Manager.cpp.
// The names of the functions are ours.
//
// An exception gets the path and the line of the original source, so they are written out here.
#include "hud_manager.h"
#include "hud_utils.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_Manager.cpp"

// The comparison needs this stub: a function that calls it also calls others that are not written yet.
// STUB: SPEL 0x00466800
CHudElement* CHudManager::AddElement(CHudComposite* parent, const std::string& name)
{
    return 0;
}

// The comparison needs this stub: a function that calls it also calls others that are not written yet.
// STUB: SPEL 0x004675e0
CHudFont* CHudManager::FindFont(const std::string& name)
{
    return 0;
}

// SYNTHETIC: SPEL 0x004687a0
// $CRT_CPP_Initializer

// Creates an overlay string of a type (0 fixed, 1 proportional) and adds it to a composite.
// FUNCTION: SPEL 0x00467ad0
CHudString* CHudManager::AddString(CHudComposite* composite, const std::string& name, int length,
                                   CHudFont* font, int type)
{
    if (FindString(name)) {
        HUD_THROW(437, "Trying to add string with duplicate name " + name);
    }

    CHudString* string;
    switch (type) {
    case 0:
        string = new CHudFixedString(name, length, font, 2);
        break;
    case 1:
        string = new CHudPropString(name, length, font, 0);
        break;
    default:
        HUD_THROW(451, "Unknown string type for " + name);
    }

    if (string == NULL) {
        HUD_THROW(456, "Unable to create new overlay string " + name);
    }

    AddToComposite(composite, string);
    string->CreateCharacters(this);
    m_strings.Add(string);
    return string;
}

// The comparison needs these stubs: AddString calls functions that are not written yet, and without them
// those calls look the same. FindString (0x004681c0) is left out, as the first of them.

// STUB: SPEL 0x00466d00
void CHudManager::AddToComposite(CHudComposite* composite, CHudString* string)
{
}

// It lies between Hud_Element.cpp and Hud_FixedString.cpp.
// STUB: SPEL 0x0045fc90
CHudFixedString::CHudFixedString(const std::string& name, int length, CHudFont* font, int alignment)
    : CHudString(name, length, font, alignment)
{
}

// It lies between Hud_Manager.cpp and Hud_PropString.cpp.
// STUB: SPEL 0x00468920
CHudPropString::CHudPropString(const std::string& name, int length, CHudFont* font, int alignment)
    : CHudString(name, length, font, alignment)
{
}

// It lies between CInputManager.cpp and CKeyboardDevice.cpp, so it is probably the code of a template that
// both use.
// TEMPLATE: SPEL 0x004b3b50
// ?Add@?$Container@PAVCHudString@@@@QAEAAPAVCHudString@@ABQAV2@@Z
