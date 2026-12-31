// A part of the HUD that is one object of the engine. Original file:
// RED\Game\prog\Hud_Element.cpp.
#include "../dxdraw/initlib.h"
#include "../engine/math3d.h"
#include "../engine/object.h"
#include "../engine/object3d.h"
#include "hud_object.h"
#include "settings.h"

// GLOBAL: SPEL 0x00563978
Vector3 g_hudScale = Vector3(0.0025651786f, 0.0025651786f, 1.0f);

// FUNCTION: SPEL 0x0045f180
CHudElement::CHudElement(const std::string& name) : CHudObject(name, false), m_object(-1)
{
    SetScale(Vector3(1.0f, 1.0f, 1.0f));
}

// FUNCTION: SPEL 0x0045f200
void CHudElement::Draw(const HudTransform& parent)
{
    if (!IsVisible() || m_object == -1)
        return;

    Vector3 position = GetPosition();
    position.x = GetPosition().x * parent.m_width + parent.m_position.x;
    position.y = GetPosition().y * parent.m_height + parent.m_position.y;
    position.z += parent.m_position.z; position.z += 1.0;
    g_objectTypes[m_object].m_position = position;
    Vector3 scale = GetScale(); // not used
    g_objectTypes[m_object].m_scale = parent.m_scale * GetScale();
    g_objectTypes[m_object].GetAngles() = GetRotation() + parent.m_rotation;
    g_objectTypes[m_object].Update();
    g_objectTypes[m_object].Draw();
}

// The scale of the engine for a screen of 640 by 480, times the scale of the element.
// FUNCTION: SPEL 0x0045f3a0
void CHudElement::SetScale(const Vector3& scale)
{
    float angle = PI * 0.5f;
    float size = tan(angle * 0.5f) * 0.99f;
    g_hudScale.x = size * 0.003125f;
    g_hudScale.z = g_hudScale.x;
    g_hudScale.y = (float)g_screenHeight / g_screenWidth * size * 0.00416666667f;
    Vector3 elementScale = Vector3(g_hudScale.x * scale.x, g_hudScale.y * scale.y, g_hudScale.x * scale.z);
    CHudObject::SetScale(elementScale);
}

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
