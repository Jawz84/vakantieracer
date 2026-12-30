// A part of the HUD that is one object of the engine. Original file:
// RED\Game\prog\Hud_Element.cpp.
#include "../dxdraw/initlib.h"
#include "../engine/object.h"
#include "hud_object.h"
#include "settings.h"

// GLOBAL: SPEL 0x00563978
Vector3 g_hudScale(0.002565f, 0.002565f, 1.0f);

// FUNCTION: SPEL 0x0045f450
void CHudElement::SetObject(int object)
{
    m_object = object;
    if (g_alphaBlending)
        g_objectTypes[object].m_shadeMode = 1;
}

// FUNCTION: SPEL 0x0045f7a0
CHudElement* CHudElement::AsElement()
{
    return this;
}

// FUNCTION: SPEL 0x0045f7b0
const CHudElement* CHudElement::AsElement() const
{
    return this;
}

// Nothing calls it.
// FUNCTION: SPEL 0x0045f7c0
void SetHudScale(const Vector3& scale)
{
    g_hudScale = scale;
}

// FUNCTION: SPEL 0x0045f7e0
void CHudElement::Print() const
{
    Log("Name = %s (Element)\n", m_name.c_str());
}
