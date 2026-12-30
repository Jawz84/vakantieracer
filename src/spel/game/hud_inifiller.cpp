// Fills the HUD with what an INI file says. Original file: RED\Game\prog\Hud_IniFiller.cpp.
#include "hud_inifiller.h"

#include "hud_utils.h"

// GLOBAL: SPEL 0x004e0a64
static const char* const KEY_SCALE = "Scale";
// GLOBAL: SPEL 0x004e0a68
static const char* const KEY_ROTATION = "Rotation";
// GLOBAL: SPEL 0x004e0a6c
static const char* const KEY_WIDTH = "Width";
// GLOBAL: SPEL 0x004e0a70
static const char* const KEY_HEIGHT = "Height";
static const float DEGREES = 360.0f;
static const float ANGLES = 4096.0f;

// GLOBAL: SPEL 0x00563984
static float g_anglesPerDegree = ANGLES / DEGREES;

// FUNCTION: SPEL 0x00461030
CHudIniFiller::CHudIniFiller(CHudManager* manager, const std::string& fileName)
    : CHudFiller(manager), m_fileName(fileName), m_screenWidth(640.0f), m_screenHeight(480.0f)
{
}

// FUNCTION: SPEL 0x00462b40
void CHudIniFiller::FillScale(CHudObject* object)
{
    Vector3 scale(1.0f, 1.0f, 1.0f);
    ReadVector(object->GetName(), KEY_SCALE, &scale);
    object->SetScale(scale);
}

// FUNCTION: SPEL 0x00462c50
void CHudIniFiller::FillSize(CHudObject* object)
{
    CHudComposite* composite = object->AsComposite();
    if (composite)
    {
        std::string text = ReadIniString(object->GetName(), KEY_WIDTH);
        if (!text.empty())
        {
            float width = ReadIniFloat(object->GetName(), KEY_WIDTH);
            composite->SetWidth(width / m_screenWidth);
        }
        text = ReadIniString(object->GetName(), KEY_HEIGHT);
        if (!text.empty())
        {
            float height = ReadIniFloat(object->GetName(), KEY_HEIGHT);
            composite->SetHeight(height / m_screenHeight);
        }
    }
}

// FUNCTION: SPEL 0x00462f50
void CHudIniFiller::FillRotation(CHudObject* object)
{
    Vector3 rotation(0.0f, 0.0f, 0.0f);
    ReadVector(object->GetName(), KEY_ROTATION, &rotation);
    rotation = rotation * g_anglesPerDegree;
    object->SetRotation(rotation);
}
