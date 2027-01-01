// A plane that cuts polygons. The file is a guess: it lies between script.cpp and Hud_Composite.cpp,
// and only the functions of the shadows, gfx_shdw.cpp and before it, use it. The names are ours.
#include <string> // the original has its start-up function here (0x0045d470)

#include "plane.h"

// SYNTHETIC: SPEL 0x0045d470
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x0045c970
CPlane::CPlane()
{
    m_distance = 0.0f;
    m_normal = Vector3(1.0f, 0.0f, 0.0f);
    m_isSet = false;
}

// FUNCTION: SPEL 0x0045c9b0
CPlane::CPlane(const CPolygon& polygon)
{
    Set(polygon);
}

// FUNCTION: SPEL 0x0045c9d0
CPlane::CPlane(const Vector3& a, const Vector3& b, const Vector3& c)
{
    Set(a, b, c);
}

// FUNCTION: SPEL 0x0045ca00
CPlane::~CPlane()
{
}

// FUNCTION: SPEL 0x0045ca10
void CPlane::Set(const CPolygon& polygon)
{
    if (polygon.GetCount() >= 3)
    {
        Vector3 a = polygon.GetCorner(0);
        Vector3 b = polygon.GetCorner(1);
        Vector3 c = polygon.GetCorner(2);
        Set(a, b, c);
    }
}

// FUNCTION: SPEL 0x0045cab0
void CPlane::Set(const Vector3& a, const Vector3& b, const Vector3& c)
{
    m_normal = CrossProduct(c - b, a - b);
    m_normal = m_normal / Magnitude(m_normal);
    // Without this variable the products come in another order.
    float distance = DotProduct(b, m_normal);
    m_distance = distance;
    m_isSet = true;
}

// FUNCTION: SPEL 0x0045cbb0
Vector3 CPlane::GetNormal() const
{
    return m_normal;
}

// FUNCTION: SPEL 0x0045cbd0
float CPlane::GetDistance() const
{
    return m_distance;
}

// Adds the part that lies behind the plane to the result. Sides 1 to 4 also stretch the texture over
// it: x goes from 0 at side 1 to 1 at side 3, and y from 0 at side 2 to 1 at side 4. Returns -2
// without a plane and -1 when the source has no surface.
// FUNCTION: SPEL 0x0045cbe0
int CPlane::Clip(const CPolygon& source, CPolygon& result, int side)
{
    if (!m_isSet)
        return -2;
    int count = source.GetCount();
    if (count < 3)
        return -1;

    for (int i = 0; i < count; i++)
    {
        int next = i + 1;
        if (next >= count)
            next -= count;
        float distance = DotProduct(source.GetCorner(i), m_normal) - m_distance;
        float nextDistance = DotProduct(source.GetCorner(next), m_normal) - m_distance;
        float part; // of the way to the next corner, where the plane cuts the edge
        Vector3 corner;
        Vector3 texture;
        if (distance <= 0.0f)
        {
            switch (side)
            {
            case 0:
                result.Add(source.GetCorner(i));
                break;
            case 1:
                texture = source.GetTexture(i);
                texture.x = distance;
                result.Add(source.GetCorner(i), texture);
                break;
            case 2:
                texture = source.GetTexture(i);
                texture.y = distance;
                result.Add(source.GetCorner(i), texture);
                break;
            case 3:
                texture = source.GetTexture(i);
                texture.x = texture.x / (texture.x + distance);
                result.Add(source.GetCorner(i), texture);
                break;
            case 4:
                texture = source.GetTexture(i);
                texture.y = texture.y / (texture.y + distance);
                result.Add(source.GetCorner(i), texture);
                break;
            }
            if (nextDistance > 0.0f)
            {
                part = distance / (distance - nextDistance);
                corner.x = (source.GetCorner(next).x - source.GetCorner(i).x) * part + source.GetCorner(i).x;
                corner.y = (source.GetCorner(next).y - source.GetCorner(i).y) * part + source.GetCorner(i).y;
                corner.z = (source.GetCorner(next).z - source.GetCorner(i).z) * part + source.GetCorner(i).z;
                switch (side)
                {
                case 0:
                    result.Add(corner);
                    break;
                case 1:
                    texture = source.GetTexture(i);
                    texture.x = 0.0f;
                    texture.y = (source.GetTexture(next).y - source.GetTexture(i).y) * part + texture.y;
                    result.Add(corner, texture);
                    break;
                case 2:
                    texture = source.GetTexture(i);
                    texture.x = (source.GetTexture(next).x - source.GetTexture(i).x) * part + texture.x;
                    texture.y = 0.0f;
                    result.Add(corner, texture);
                    break;
                case 3:
                    texture = source.GetTexture(i);
                    texture.x = 1.0f;
                    texture.y = (source.GetTexture(next).y - source.GetTexture(i).y) * part + texture.y;
                    result.Add(corner, texture);
                    break;
                case 4:
                    texture = source.GetTexture(i);
                    texture.x = (source.GetTexture(next).x - source.GetTexture(i).x) * part + texture.x;
                    texture.y = 1.0f;
                    result.Add(corner, texture);
                    break;
                }
            }
        }
        else if (nextDistance <= 0.0f)
        {
            part = distance / (distance - nextDistance);
            corner.x = (source.GetCorner(next).x - source.GetCorner(i).x) * part + source.GetCorner(i).x;
            corner.y = (source.GetCorner(next).y - source.GetCorner(i).y) * part + source.GetCorner(i).y;
            corner.z = (source.GetCorner(next).z - source.GetCorner(i).z) * part + source.GetCorner(i).z;
            switch (side)
            {
            case 0:
                result.Add(corner);
                break;
            case 1:
                texture = source.GetTexture(i);
                texture.x = 0.0f;
                texture.y = (source.GetTexture(next).y - source.GetTexture(i).y) * part + texture.y;
                result.Add(corner, texture);
                break;
            case 2:
                texture = source.GetTexture(i);
                texture.x = (source.GetTexture(next).x - source.GetTexture(i).x) * part + texture.x;
                texture.y = 0.0f;
                result.Add(corner, texture);
                break;
            case 3:
                texture = source.GetTexture(i);
                texture.x = 1.0f;
                texture.y = (source.GetTexture(next).y - source.GetTexture(i).y) * part + texture.y;
                result.Add(corner, texture);
                break;
            case 4:
                texture = source.GetTexture(i);
                texture.x = (source.GetTexture(next).x - source.GetTexture(i).x) * part + texture.x;
                texture.y = 1.0f;
                result.Add(corner, texture);
                break;
            }
        }
    }
    return 0;
}
