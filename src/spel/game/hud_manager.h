// The manager that keeps the parts of the head-up display. Defined in hud_manager.cpp; the names are ours.
#ifndef HUD_MANAGER_H
#define HUD_MANAGER_H

#include "../davisupportlib/container.h"
#include "hud_font.h"
#include "hud_object.h"
#include "hud_string.h"

class CHudManager
{
public:
    void AddToComposite(CHudComposite* composite, CHudString* string);           // 0x00466d00
    CHudObject* Find(const std::string& name);                                   // 0x00467240
    CHudString* AddString(CHudComposite* composite, const std::string& name, int length, CHudFont* font,
                          int type);                                             // 0x00467ad0
    CHudString* FindString(const std::string& name);                             // 0x004681c0

private:
    char m_unk0x00[0x10];
    Container<CHudString*> m_strings; // 0x10
};

#endif
