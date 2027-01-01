// A HUD text with variable character widths. The names are ours.
#ifndef HUD_PROPSTRING_H
#define HUD_PROPSTRING_H

#include "hud_string.h"

#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0bd4
class CHudPropString : public CHudString
{
public:
    CHudPropString(const std::string& name, int length, CHudFont* font, int alignment); // 0x00468920

    void Layout();
    void SetText(const std::string& text);

private:
    void LayoutLeft(const std::string& text, float scale);
    void LayoutCenter(const std::string& text, float scale);
    void LayoutRight(const std::string& text, float scale);
};

#pragma pack(pop)

#endif
