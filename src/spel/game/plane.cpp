// A plane that cuts polygons. The file is a guess: it lies between script.cpp and Hud_Composite.cpp,
// and only the functions of the shadows, gfx_shdw.cpp and before it, use it. The names are ours.
#include "plane.h"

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

// FUNCTION: SPEL 0x0045cab0
void CPlane::Set(const Vector3& a, const Vector3& b, const Vector3& c)
{
    m_normal = CrossProduct(c - b, a - b);
    m_normal = m_normal / Magnitude(m_normal);
    m_distance = DotProduct(b, m_normal);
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
