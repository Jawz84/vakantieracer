// Fills the HUD with what an INI file says. Defined in hud_inifiller.cpp; the names are ours.
#ifndef HUD_INIFILLER_H
#define HUD_INIFILLER_H

#include "hud_filler.h"
#include "hud_manager.h"

#pragma pack(push, 1)
struct HudCharacterName
{
    const char* m_key;
    char m_character;
};
#pragma pack(pop)

// VTABLE: SPEL 0x004e0b9c
class CHudIniFiller : public CHudFiller
{
public:
    CHudIniFiller(CHudManager* manager, const std::string& fileName);

    void Fill();
    void SetScreenWidth(float width);
    void SetScreenHeight(float height);

private:
    void FillComposites();
    void FillElements();
    CHudComposite* FindParent(const std::string& name);
    void FillObject(CHudObject* object);
    void FillVisible(CHudObject* object);
    CHudElement* AddElement(const std::string& name, CHudComposite* parent);
    void FillElementPosition(CHudElement* element);
    void FillCompositePosition(CHudComposite* composite);
    void FillStringPosition(CHudString* string);
    void FillScale(CHudObject* object);
    void FillSize(CHudObject* object);
    void FillRotation(CHudObject* object);
    void FillColor(CHudObject* object);
    bool ReadVector(const std::string& section, const std::string& key, Vector3* vector);
    void ReadXYZ(const std::string& text, float* x, float* y, float* z);
    void FillFonts();
    void AddFont(const std::string& name);
    void AddNamedCharacter(CHudFont* font, const HudCharacterName& name);
    void AddCharacters(CHudFont* font);
    void AddCharacter(const std::string& text, char character, CHudFont* font);
    void FillStrings();
    void AddString(const std::string& name);
    int CreateCharacter(float x, float y, float width, float height, const std::string& texture);

    std::string m_fileName;
    float m_screenWidth;
    float m_screenHeight;
};

// SYNTHETIC: SPEL 0x00465fa0
// ??_ECHudIniFiller@@UAEPAXI@Z

// SYNTHETIC: SPEL 0x00465fc0
// ??1CHudIniFiller@@UAE@XZ

#endif
