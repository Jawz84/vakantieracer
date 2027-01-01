// A part of the HUD with other parts in it. Original file: RED\Game\prog\Hud_Composite.cpp.
#include "../dxdraw/initlib.h"
#include "hud_object.h"
#include "hud_utils.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_Composite.cpp"

// FUNCTION: SPEL 0x0045e580
CHudComposite::CHudComposite(const std::string& name) : CHudObject(name, true)
{
    m_width = 1.0f;
    m_height = 1.0f;
}

// FUNCTION: SPEL 0x0045e610
CHudComposite::~CHudComposite()
{
    int count = m_children.GetCount();
    for (int i = 0; i < count; i++)
    {
        delete m_children[i];
        m_children[i] = 0;
    }
}

// FUNCTION: SPEL 0x0045e700
void CHudComposite::Draw(const HudTransform& parent)
{
    if (!IsVisible())
        return;

    SetTransform(parent);
    int count = m_children.GetCount();
    for (int i = 0; i < count; i++)
    {
        CHudObject* child = m_children[i];
        CheckPointer(child, "NULL Component in Child Component list " + m_name, SOURCE, 63);
        child->DrawObject(m_transform);
    }
}

// FUNCTION: SPEL 0x0045e8a0
void CHudComposite::Add(CHudObject* object)
{
    if (object->Find(m_name))
        throw CHudException("Invalid Add: Component " + object->GetName() + " contains " + m_name);
    m_children.Add(object);
}

// FUNCTION: SPEL 0x0045e9b0
void CHudComposite::SetTransform(const HudTransform& parent)
{
    m_transform.m_width = m_width * parent.m_width;
    m_transform.m_screenWidth = parent.m_screenWidth;
    m_transform.m_height = m_height * parent.m_height;
    m_transform.m_position.x = GetPosition().x * parent.m_width + parent.m_position.x;
    m_transform.m_position.y = GetPosition().y * parent.m_height + parent.m_position.y;
    m_transform.m_position.z = GetPosition().z + parent.m_position.z;
    m_transform.m_scale = parent.m_scale * GetScale();
    m_transform.m_rotation = parent.m_rotation + GetRotation();
}

// This one compares without case, and the one below with it.
// FUNCTION: SPEL 0x0045ea90
CHudObject* CHudComposite::Find(const std::string& name)
{
    if (!_stricmp(name.c_str(), m_name.c_str()))
        return this;

    int count = m_children.GetCount();
    for (int i = 0; i < count; i++)
    {
        CHudObject* object = m_children[i]->Find(name);
        if (object)
            return object;
    }
    return 0;
}

// FUNCTION: SPEL 0x0045eb00
const CHudObject* CHudComposite::Find(const std::string& name) const
{
    if (name == m_name)
        return this;

    int count = m_children.GetCount();
    for (int i = 0; i < count; i++)
    {
        const CHudObject* object = m_children[i]->Find(name);
        if (object)
            return object;
    }
    return 0;
}

// FUNCTION: SPEL 0x0045eb80
CHudComposite* CHudComposite::AsComposite()
{
    return this;
}

// FUNCTION: SPEL 0x0045eb90
const CHudComposite* CHudComposite::AsComposite() const
{
    return this;
}

// FUNCTION: SPEL 0x0045eba0
float CHudComposite::GetWidth() const
{
    return m_width;
}

// FUNCTION: SPEL 0x0045ebb0
float CHudComposite::GetHeight() const
{
    return m_height;
}

// FUNCTION: SPEL 0x0045ebc0
void CHudComposite::SetWidth(float width)
{
    m_width = width;
}

// FUNCTION: SPEL 0x0045ebd0
void CHudComposite::SetHeight(float height)
{
    m_height = height;
}

// FUNCTION: SPEL 0x0045ebe0
void CHudComposite::SetColor(const HudColor& color)
{
    if (!g_isHudColored)
        return;

    int count = m_children.GetCount();
    for (int i = 0; i < count; i++)
        m_children[i]->SetColor(color);
    CHudObject::SetColor(color);
}

// FUNCTION: SPEL 0x0045ec30
void CHudComposite::Print() const
{
    Log("Name = %s (Composite)\n", m_name.c_str());
    for (int i = 0; i < m_children.GetCount(); i++)
    {
        CHudObject* child = m_children[i];
        CheckPointer(child, "NULL Component in Child Component list " + m_name, SOURCE, 295);
        child->Print();
    }
}

// SYNTHETIC: SPEL 0x0045edc0
// $CRT_CPP_Initializer

// Template code of <vector> for the children.
// TEMPLATE: SPEL 0x004b3e10
// ?insert@?$vector@PAVCHudObject@@V?$allocator@PAVCHudObject@@@std@@@std@@QAEXPAPAVCHudObject@@IABQAV3@@Z

// TEMPLATE: SPEL 0x0045efc0
// ??1?$CHudList@PAVCHudObject@@@@QAE@XZ
