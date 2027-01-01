// A space between planes. The file is a guess: it lies between script.cpp and Hud_Composite.cpp, and
// only the functions of the shadows, gfx_shdw.cpp and before it, use it. The names are ours.
#include <string> // the original has its start-up function here (0x0045e060)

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

// The space below the top, like a pyramid with the polygon as its base. Returns -1 when it does not
// fit.
// FUNCTION: SPEL 0x0045dc10
int CPlanes::Set(const Vector3& top, const CPolygon& polygon)
{
    int corners = polygon.GetCount();
    if (corners >= 3 && corners + 1 < m_capacity)
    {
        m_count = corners + 1;
        m_planes[0].Set(polygon.GetCorner(1), polygon.GetCorner(0), polygon.GetCorner(2));
        for (int i = 0; i < corners; i++)
        {
            int next = i + 1;
            if (next >= corners)
                next -= corners;
            m_planes[i + 1].Set(top, polygon.GetCorner(next), polygon.GetCorner(i));
        }
        return 0;
    }
    return -1;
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

// The space above the polygon, up to the height. Returns -1 when it does not fit.
// FUNCTION: SPEL 0x0045ddb0
int CPlanes::Set(const CPolygon& polygon, float height)
{
    int corners = polygon.GetCount();
    if (corners >= 3 && corners + 2 < m_capacity)
    {
        m_count = corners + 2;
        Vector3 a = polygon.GetCorner(0);
        Vector3 b = polygon.GetCorner(1);
        Vector3 c = polygon.GetCorner(2);
        m_planes[0].Set(a, b, c);
        a.y += height;
        b.y += height;
        c.y += height;
        m_planes[1].Set(b, a, c);
        for (int i = 0; i < corners; i++)
        {
            int next = i + 1;
            if (next >= corners)
                next -= corners;
            a = polygon.GetCorner(i);
            a.y += height;
            m_planes[i + 2].Set(a, polygon.GetCorner(next), polygon.GetCorner(i));
        }
        return 0;
    }
    return -1;
}

// Cuts the polygon at each plane in turn.
// FUNCTION: SPEL 0x0045df60
int CPlanes::Clip(const CPolygon& source, CPolygon& result)
{
    if (source.GetCount() < 3)
        return -3;
    CPolygon copy(source);
    CPolygon* from = &copy;
    CPolygon* to = &result;
    for (int i = 0; i < m_count; i++)
    {
        int error = m_planes[i].Clip(*from, *to, i);
        if (error < 0)
            return error;
        from->Clear();
        CPolygon* last = from;
        from = to;
        to = last;
        if (from->GetCount() < 3)
            return 0;
    }
    result.CopyCorners(*from);
    return 0;
}

// SYNTHETIC: SPEL 0x0045e060
// $CRT_CPP_Initializer
