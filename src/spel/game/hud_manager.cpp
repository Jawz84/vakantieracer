// The manager of the head-up display's overlay strings. Original file: RED\Game\prog\Hud_Manager.cpp.
// The names of the functions are ours.
//
// An exception gets the path and the line of the original source, so they are written out here.
#include "hud_manager.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_Manager.cpp"

#define HUD_THROW(line, message)                                                                         \
    throw CHudException(std::string("HeadUp Display exception in: ") + std::string(SOURCE) + " " +      \
                        IntToString(line) + std::string(" (") + message + ")")

// Creates an overlay string of a type (0 fixed, 1 proportional) and adds it to a composite.
// FUNCTION: SPEL 0x00467ad0
CHudString* CHudManager::AddString(CHudComposite* composite, const std::string& name, int unk1, int unk2,
                                   int type)
{
    if (FindString(name)) {
        HUD_THROW(437, "Trying to add string with duplicate name " + name);
    }

    CHudString* string;
    switch (type) {
    case 0:
        string = new CHudFixedString(name, unk1, unk2, 2);
        break;
    case 1:
        string = new CHudPropString(name, unk1, unk2, 0);
        break;
    default:
        HUD_THROW(451, "Unknown string type for " + name);
    }

    if (string == NULL) {
        HUD_THROW(456, "Unable to create new overlay string " + name);
    }

    AddToComposite(composite, string);
    string->Unk0x40(this);
    m_strings.Add(string);
    return string;
}

// The comparison needs these stubs: AddString calls six functions that are not written yet, and without them
// those calls look the same. FindString (0x004681c0) is left out, as the first of them.

// STUB: SPEL 0x00466d00
void CHudManager::AddToComposite(CHudComposite* composite, CHudString* string)
{
}

// It lies between Hud_Element.cpp and Hud_FixedString.cpp.
// STUB: SPEL 0x0045fc90
CHudFixedString::CHudFixedString(const std::string& name, int unk1, int unk2, int kind)
    : CHudString(name, unk1, unk2, kind)
{
}

// It lies between Hud_Manager.cpp and Hud_PropString.cpp.
// STUB: SPEL 0x00468920
CHudPropString::CHudPropString(const std::string& name, int unk1, int unk2, int kind)
    : CHudString(name, unk1, unk2, kind)
{
}

// It lies between Hud_String.cpp and Hud_Utils.cpp.
// STUB: SPEL 0x00469a60
std::string IntToString(int value)
{
    return std::string();
}

// It lies between CInputManager.cpp and CKeyboardDevice.cpp, so it is probably the code of a template that
// both use.
// STUB: SPEL 0x004b3b50
CHudString*& CHudStringList::Add(CHudString* const& item)
{
    return (*m_items)[0];
}
