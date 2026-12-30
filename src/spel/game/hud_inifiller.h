// Fills the HUD with what an INI file says. Defined in hud_inifiller.cpp; the names are ours.
#ifndef HUD_INIFILLER_H
#define HUD_INIFILLER_H

#include "hud_filler.h"
#include "hud_manager.h"

// VTABLE: SPEL 0x004e0b9c
class CHudIniFiller : public CHudFiller
{
public:
    CHudIniFiller(CHudManager* manager, const std::string& fileName);

    void Fill();

private:
    void FillScale(CHudObject* object);
    void FillSize(CHudObject* object);
    void FillRotation(CHudObject* object);
    bool ReadVector(const std::string& section, const std::string& key, Vector3* vector);
    void AddString(const std::string& name);

    std::string m_fileName;
    float m_screenWidth;
    float m_screenHeight;
};

// SYNTHETIC: SPEL 0x00465fc0
// ??1CHudIniFiller@@UAE@XZ

#endif
