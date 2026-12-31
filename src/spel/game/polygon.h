// A flat shape with any number of corners, for the shadows. Defined in polygon.cpp; the names are
// ours.
#ifndef POLYGON_H
#define POLYGON_H

#include "../engine/vector.h"

// VTABLE: SPEL 0x004e08c4
class CPolygon
{
public:
    virtual ~CPolygon();

    CPolygon& operator=(const CPolygon& other);

    void Create(int capacity);
    void Destroy();

private:
    int m_count;
    int m_capacity;
    Vector3* m_corners;
    Vector3* m_textures; // where each corner lies in the texture
};

// SYNTHETIC: SPEL 0x0045db00
// ??_ECPolygon@@UAEPAXI@Z

#endif
