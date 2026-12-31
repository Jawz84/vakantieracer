// A space between planes. The file is a guess: it lies between script.cpp and Hud_Composite.cpp, and
// only the functions of the shadows, gfx_shdw.cpp and before it, use it. The names are ours.
#include "planes.h"

// FUNCTION: SPEL 0x0045db20
CPlanes::CPlanes()
{
    m_count = 0;
    m_capacity = 0;
    m_planes = 0;
}

// FUNCTION: SPEL 0x0045db40
CPlanes::~CPlanes()
{
    if (m_planes)
        Destroy();
}

// FUNCTION: SPEL 0x0045db60
void CPlanes::Create(int capacity)
{
    if (!m_planes)
    {
        m_count = 0;
        m_capacity = capacity;
        m_planes = new CPlane[capacity];
    }
}

// FUNCTION: SPEL 0x0045dbe0
void CPlanes::Destroy()
{
    m_count = 0;
    m_capacity = 0;
    if (m_planes)
    {
        delete[] m_planes;
        m_planes = 0;
    }
}

// The plane that the point lies outside of by the smallest distance, or -1. Nothing calls it.
// FUNCTION: SPEL 0x0045dd00
int CPlanes::FindNearest(const Vector3& point)
{
    int count = m_count;
    if (count < 1)
        return -1;
    int nearest = -1;
    float nearestDistance;
    for (int i = 0; i < count; i++)
    {
        float distance = DotProduct(point, m_planes[i].GetNormal()) - m_planes[i].GetDistance();
        if (distance > 0.0f && (nearest == -1 || distance < nearestDistance))
        {
            nearestDistance = distance;
            nearest = i;
        }
    }
    return nearest;
}
