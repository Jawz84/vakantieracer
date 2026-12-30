// The texts of the HUD. The names are ours, after the source files Hud_String.cpp, Hud_FixedString.cpp
// and Hud_PropString.cpp.
#ifndef HUD_STRING_H
#define HUD_STRING_H

#include "hud_font.h"
#include "hud_object.h"

class CHudManager;

#pragma pack(push, 1)

class CHudString : public CHudComposite
{
public:
    CHudString(const std::string& name, int length, CHudFont* font, int alignment); // 0x00469400

    virtual void Layout() = 0;
    virtual void SetAlignment(int alignment);            // 0x00469890
    virtual void CreateCharacters(CHudManager* manager); // 0x004696e0
    virtual void SetText(const std::string& text) = 0;
    virtual void Refresh();                              // 0x004698c0

private:
    char m_unk0x81[0xa9 - 0x81];
};

class CHudFixedString : public CHudString
{
public:
    CHudFixedString(const std::string& name, int length, CHudFont* font, int alignment); // 0x0045fc90

    void Layout();
    void SetText(const std::string& text);
};

class CHudPropString : public CHudString
{
public:
    CHudPropString(const std::string& name, int length, CHudFont* font, int alignment); // 0x00468920

    void Layout();
    void SetText(const std::string& text);
};

#pragma pack(pop)

#endif
