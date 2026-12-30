// A flat shape with any number of corners. The file is a guess: it lies between script.cpp and
// Hud_Composite.cpp, and only gfx_shdw.cpp and the functions before it use it. The names are ours.
#include "polygon.h"

// FUNCTION: SPEL 0x0045d4a0
CPolygon::CPolygon()
{
    m_count = 0;
    m_capacity = 0;
    m_corners = 0;
    m_textures = 0;
}

// FUNCTION: SPEL 0x0045d4c0
CPolygon::~CPolygon()
{
    if (m_corners)
        Destroy();
}

// FUNCTION: SPEL 0x0045d4e0
void CPolygon::Create(int capacity)
{
    if (!m_corners)
    {
        m_count = 0;
        m_capacity = capacity;
        m_corners = new Vector3[capacity];
        m_textures = new Vector3[capacity];
    }
}

// FUNCTION: SPEL 0x0045d550
void CPolygon::Destroy()
{
    m_count = 0;
    m_capacity = 0;
    if (m_corners)
    {
        delete[] m_corners;
        delete[] m_textures;
        m_corners = 0;
        m_textures = 0;
    }
}

// FUNCTION: SPEL 0x0045d580
CPolygon::CPolygon(const CPolygon& other)
{
    m_count = other.m_count;
    m_capacity = other.m_capacity;
    m_corners = new Vector3[m_capacity];
    m_textures = new Vector3[m_capacity];
    for (int i = 0; i < m_count; i++)
    {
        m_corners[i] = other.GetCorner(i);
        m_textures[i] = other.GetTexture(i);
    }
}

// Returns -1 when the corners do not fit.
// FUNCTION: SPEL 0x0045d700
int CPolygon::CopyCorners(const CPolygon& other)
{
    if (this == &other)
        return 0;
    if (other.m_count >= m_capacity)
        return -1;
    m_count = other.m_count;
    for (int i = 0; i < other.m_count; i++)
    {
        m_corners[i] = other.GetCorner(i);
        m_textures[i] = other.GetTexture(i);
    }
    return 0;
}

// The same as the assignment.
// FUNCTION: SPEL 0x0045d7a0
CPolygon& CPolygon::Copy(const CPolygon& other)
{
    Destroy();
    Create(other.m_capacity);
    m_count = other.m_count;
    for (int i = 0; i < m_count; i++)
    {
        m_corners[i] = other.GetCorner(i);
        m_textures[i] = other.GetTexture(i);
    }
    return *this;
}

// FUNCTION: SPEL 0x0045d840
Vector3 CPolygon::GetCorner(int index) const
{
    return m_corners[index];
}

// FUNCTION: SPEL 0x0045d870
Vector3 CPolygon::GetTexture(int index) const
{
    return m_textures[index];
}

// FUNCTION: SPEL 0x0045d8a0
void CPolygon::Clear()
{
    m_count = 0;
}

// FUNCTION: SPEL 0x0045d8b0
void CPolygon::Add(Vector3 corner)
{
    if (m_count < m_capacity)
    {
        m_corners[m_count] = corner;
        m_count++;
    }
}

// FUNCTION: SPEL 0x0045d8f0
void CPolygon::Add(Vector3 corner, Vector3 texture)
{
    if (m_count < m_capacity)
    {
        m_corners[m_count] = corner;
        m_textures[m_count] = texture;
        m_count++;
    }
}

// FUNCTION: SPEL 0x0045d950
int CPolygon::GetCount() const
{
    return m_count;
}
