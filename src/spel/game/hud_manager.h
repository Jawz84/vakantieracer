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
    // 0x004667d0
    CHudElement* AddElement(CHudComposite* parent, const std::string& animation, const std::string& name);
    CHudElement* AddElement(CHudComposite* parent, const std::string& name);     // 0x00466800
    CHudComposite* AddComposite(CHudComposite* parent, const std::string& name); // 0x00466a80
    void AddToComposite(CHudComposite* composite, CHudString* string);           // 0x00466d00
    CHudObject* Find(const std::string& name);                                   // 0x00467240
    CHudComposite* FindComposite(const std::string& name);                       // 0x00467410
    CHudFont* FindFont(const std::string& name);                                 // 0x004675e0
    CHudFont* AddFont(const std::string& name);                                  // 0x004677b0
    CHudString* AddString(CHudComposite* composite, const std::string& name, int length, CHudFont* font,
                          int type);                                             // 0x00467ad0
    CHudString* FindString(const std::string& name);                             // 0x004681c0

private:
    char m_unk0x00[0x10];
    Container<CHudString*> m_strings; // 0x10
};

#endif
