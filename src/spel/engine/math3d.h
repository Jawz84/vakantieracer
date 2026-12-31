// What the 3D code calculates with. Defined in math3d.cpp, except PI and TWO_PI, which are in
// d3dutils.cpp; the names are ours.
#ifndef MATH3D_H
#define MATH3D_H

#include "vector.h"

extern const float PI;     // 0x004e0db8
extern const float TWO_PI; // 0x004e0dbc

extern int g_sineCount;   // 0x00508db0
extern float g_sineScale; // 0x00508db4: the number of sines in the table
extern int g_sineMask;    // 0x00508db8: one less
extern float* g_sines;    // 0x0058acd0
extern float* g_cosines;  // 0x0058ad18

extern D3DMATRIX g_identityMatrix; // 0x0058acd8
extern D3DMATRIX g_zeroMatrix;     // 0x0058ad20

void InitMath3d(int count);
void TransformPoint(Vector3* result, const Vector3* point, const D3DMATRIX* matrix); // 0x00485dd0

// The angle is a place in the table. The game makes it with 4096 steps for a full turn.
inline float Sine(float angle)
{
    return g_sines[(int)angle & g_sineMask];
}

inline float Cosine(float angle)
{
    return g_cosines[(int)angle & g_sineMask];
}

inline float Sine(int angle)
{
    return g_sines[angle & g_sineMask];
}

inline float Cosine(int angle)
{
    return g_cosines[angle & g_sineMask];
}

#endif
