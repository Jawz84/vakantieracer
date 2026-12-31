// A space between planes, which cuts polygons to the part that lies inside. Defined in planes.cpp;
// the names are ours.
#ifndef PLANES_H
#define PLANES_H

#include "plane.h"

// VTABLE: SPEL 0x004e08c8
class CPlanes
{
public:
    CPlanes();
    virtual ~CPlanes();

    void Create(int capacity);
    void Destroy();
    int Set(const Vector3& top, const CPolygon& polygon);
    int FindNearest(const Vector3& point);
    int Set(const CPolygon& polygon, float height);
    int Clip(const CPolygon& source, CPolygon& result);

private:
    CPlane* m_planes;
    int m_count;
    int m_capacity;
};

// SYNTHETIC: SPEL 0x0045e090
// ??_ECPlanes@@UAEPAXI@Z

#endif
