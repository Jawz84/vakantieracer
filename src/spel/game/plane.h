// A plane that cuts polygons. Defined in plane.cpp; the names are ours.
#ifndef PLANE_H
#define PLANE_H

#include "../engine/vector.h"
#include "polygon.h"

#pragma pack(push, 1)
// VTABLE: SPEL 0x004e08c0
class CPlane
{
public:
    CPlane();
    CPlane(const CPolygon& polygon);
    CPlane(const Vector3& a, const Vector3& b, const Vector3& c);
    virtual ~CPlane();

    void Set(const CPolygon& polygon);
    void Set(const Vector3& a, const Vector3& b, const Vector3& c);
    Vector3 GetNormal() const;
    float GetDistance() const;
    int Clip(const CPolygon& source, CPolygon& result, int side);

private:
    Vector3 m_normal;
    float m_distance; // from the origin, along the normal
    bool m_isSet;
};
#pragma pack(pop)

// SYNTHETIC: SPEL 0x0045e0b0
// ??_ECPlane@@UAEPAXI@Z

#endif
