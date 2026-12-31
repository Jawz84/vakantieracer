// Help for the particle systems. Defined in Par_Trash.cpp, which is a guess; the names are ours.
#ifndef PAR_TRASH_H
#define PAR_TRASH_H

#include "../engine/math3d.h"
#include "../engine/vector.h"

class CEmitter;

float GetRandom(float low, float high);                 // 0x004494c0
bool CanAddEmitter(CEmitter* emitters);                 // 0x004494f0
float GetLength(Vector3* vector);                       // 0x00449520
void NormalizeVector(Vector3* vector);                  // 0x00449550
void CopyVector(Vector3* source, Vector3* destination); // 0x00449590
void SetIdentity(D3DMATRIX* matrix);                    // 0x004495b0
void MultiplyMatrix(D3DMATRIX* result, D3DMATRIX* first, D3DMATRIX* second); // 0x004495f0
void SetRotationX(D3DMATRIX* matrix, float angle);      // 0x00449750
void SetRotationY(D3DMATRIX* matrix, float angle);      // 0x00449780
void SetRotationZ(D3DMATRIX* matrix, float angle);      // 0x004497b0
D3DMATRIX GetRotatedMatrix(D3DMATRIX matrix, Vector3* rotation); // 0x00449910

// A full turn is as many as there are sines in the table.
inline double GetSine(float angle)
{
    return g_sines[(int)angle & g_sineMask];
}

inline double GetCosine(float angle)
{
    return g_cosines[(int)angle & g_sineMask];
}

#endif
