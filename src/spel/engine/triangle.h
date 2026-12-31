// A triangle of the road. Defined in rd_triangle.cpp; the names are ours.
#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "vector.h"

struct Triangle
{
    Triangle();
    ~Triangle();

    void SetVertex(int index, D3DLVERTEX* vertex);
    void SetNormal(Vector3* normal);
    void SetDistance(float distance);

    D3DLVERTEX m_vertices[3];
    Vector3 m_normal;
    float m_distance; // of its plane from the origin, along the normal
};

#endif
