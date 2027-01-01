// A part of the HUD that is one object of the engine. Original file:
// RED\Game\prog\Hud_Element.cpp.
#include "../dxdraw/initlib.h"
#include "../engine/animsys.h"
#include "../engine/math3d.h"
#include "../engine/mesh.h"
#include "../engine/mesh_list.h"
#include "../engine/object.h"
#include "../engine/object3d.h"
#include "hud_object.h"
#include "hud_utils.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Hud_Element.cpp"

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

// FUNCTION: SPEL 0x0045f490
void CHudElement::SetAnimation(const std::string& name)
{
    SetAnimation(g_animSystem.Find(name.c_str()));
}

// Makes the object of the engine the first time.
// FUNCTION: SPEL 0x0045f4c0
void CHudElement::SetAnimation(int animation)
{
    if (m_object == -1)
    {
        m_object = CreateObjectType(animation, 0, DoNothing);
        if (m_object == -1)
            HUD_THROW(183, "Unable to create object for animation " + IntToString(animation));
        if (g_alphaBlending)
            g_objectTypes[m_object].m_shadeMode = 1;
        g_objectTypes[m_object].m_isVisible = 1;
    }
    if (g_objectTypes[m_object].m_list != animation)
        g_objectTypes[m_object].m_list = animation;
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

// Colors the corners of each mesh that has a color for its corners.
// FUNCTION: SPEL 0x0045f800
void CHudElement::SetColor(const HudColor& color)
{
    if (m_object != -1)
    {
        ObjectType& object = g_objectTypes[m_object];
        switch (object.m_kind)
        {
        case 1:
        {
            int value = color.m_value;
            Mesh& mesh = g_meshes[object.m_mesh];
            if (mesh.m_vertexType == MESH_LVERTEX)
            {
                for (int i = 0; i < mesh.m_vertexCount; i++)
                    mesh.m_vertices[i].color = value;
            }
            break;
        }
        case 2:
        {
            int list = object.m_list;
            int count = g_meshLists[list].m_count;
            for (int i = 0; i < count; i++)
            {
                int value = color.m_value;
                Mesh& mesh = g_meshes[g_meshItems[g_meshLists[list].m_items[i]].m_mesh];
                if (mesh.m_vertexType == MESH_LVERTEX)
                {
                    for (int j = 0; j < mesh.m_vertexCount; j++)
                        mesh.m_vertices[j].color = value;
                }
            }
            break;
        }
        default:
            HUD_THROW(299, "Unreachable code reached: " + GetName() + ": Unknown object type (" +
                               IntToString(object.m_kind) + ")");
        }
    }
    CHudObject::SetColor(color);
}

// FUNCTION: SPEL 0x0045f7e0
void CHudElement::Print() const
{
    Log("Name = %s (Element)\n", m_name.c_str());
}

// SYNTHETIC: SPEL 0x0045fbb0
// $CRT_CPP_Initializer
