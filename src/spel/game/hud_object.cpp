// What the composites and the elements of the HUD have in common. The file is a guess: it lies between
// script.cpp and Hud_Composite.cpp. The names are ours.
#include "../dxdraw/initlib.h"
#include "hud_object.h"

// Whether SetColor does something.
// GLOBAL: SPEL 0x00563970
bool g_isHudColored;

// Nothing calls it.
// FUNCTION: SPEL 0x0045e110
void PrintTransform(const HudTransform& transform)
{
    Log("\tPosition:    %4.4f %4.4f %4.4f\n", transform.m_position.x, transform.m_position.y, transform.m_position.z);
    Log("\tWidth:       %4.4f\n", transform.m_width);
    Log("\tScreenWidth: %4.4f\n", transform.m_screenWidth);
    Log("\tHeight:      %4.4f\n", transform.m_height);
    Log("\tRotation:    %4.4f %4.4f %4.4f\n", transform.m_rotation.x, transform.m_rotation.y, transform.m_rotation.z);
    Log("\tScale:       %4.4f %4.4f %4.4f\n", transform.m_scale.x, transform.m_scale.y, transform.m_scale.z);
}

// FUNCTION: SPEL 0x0045e1d0
CHudObject::CHudObject(const std::string& name, bool isVisible)
    : m_position(0.0f, 0.0f, 0.0f), m_scale(1.0f, 1.0f, 1.0f), m_rotation(0.0f, 0.0f, 0.0f),
      m_color(-1), m_isVisible(isVisible), m_onDraw(0), m_name(name)
{
}

// FUNCTION: SPEL 0x0045e350
bool CHudObject::IsVisible() const
{
    return m_isVisible;
}

// FUNCTION: SPEL 0x0045e360
const std::string& CHudObject::GetName() const
{
    return m_name;
}

// FUNCTION: SPEL 0x0045e370
const Vector3& CHudObject::GetPosition() const
{
    return m_position;
}

// FUNCTION: SPEL 0x0045e380
const Vector3& CHudObject::GetScale() const
{
    return m_scale;
}

// FUNCTION: SPEL 0x0045e390
const Vector3& CHudObject::GetRotation() const
{
    return m_rotation;
}

// FUNCTION: SPEL 0x0045e3a0
void CHudObject::SetPosition(const Vector3& position)
{
    m_position = position;
}

// FUNCTION: SPEL 0x0045e3c0
void CHudObject::SetScale(const Vector3& scale)
{
    m_scale = scale;
}

// FUNCTION: SPEL 0x0045e3e0
void CHudObject::SetRotation(const Vector3& rotation)
{
    m_rotation = rotation;
}

// FUNCTION: SPEL 0x0045e400
void CHudObject::SetVisible(bool isVisible)
{
    m_isVisible = isVisible;
}

// FUNCTION: SPEL 0x0045e410
void CHudObject::SetOnDraw(void (*onDraw)(CHudObject* object))
{
    m_onDraw = onDraw;
}

// This one compares without case, and the one below with it.
// FUNCTION: SPEL 0x0045e420
const CHudObject* CHudObject::Find(const std::string& name) const
{
    return _stricmp(name.c_str(), m_name.c_str()) ? 0 : this;
}

// FUNCTION: SPEL 0x0045e460
CHudObject* CHudObject::Find(const std::string& name)
{
    if (m_name == name)
        return this;
    return 0;
}

// FUNCTION: SPEL 0x0045e4b0
CHudElement* CHudObject::AsElement()
{
    return 0;
}

// FUNCTION: SPEL 0x0045e4c0
const CHudElement* CHudObject::AsElement() const
{
    return 0;
}

// FUNCTION: SPEL 0x0045e4d0
CHudComposite* CHudObject::AsComposite()
{
    return 0;
}

// FUNCTION: SPEL 0x0045e4e0
const CHudComposite* CHudObject::AsComposite() const
{
    return 0;
}

// FUNCTION: SPEL 0x0045e4f0
void CHudObject::DrawObject(const HudTransform& parent)
{
    if (m_onDraw)
        m_onDraw(this);
    Draw(parent);
}

// FUNCTION: SPEL 0x0045e510
void CHudObject::SetColor(const HudColor& color)
{
    if (g_isHudColored)
        m_color = color;
}

// FUNCTION: SPEL 0x0045e530
const HudColor& CHudObject::GetColor() const
{
    return m_color;
}

// FUNCTION: SPEL 0x0045e540
void SetHudColored(bool isColored)
{
    g_isHudColored = isColored;
}

// SYNTHETIC: SPEL 0x0045e550
// $CRT_CPP_Initializer
