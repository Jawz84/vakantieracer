// Help for the particle systems. The functions lie between par_spark.cpp and
// RED\Game\prog\Par_Trash.cpp, so the file is a guess. The names are ours.
#include <math.h>
#include <stdlib.h>

#include "par_main.h"
#include "par_trash.h"

// FUNCTION: SPEL 0x004494c0
float GetRandom(float low, float high)
{
    float part = rand() * (1.0f / RAND_MAX);
    return part * (high - low) + low;
}

// FUNCTION: SPEL 0x004494f0
bool CanAddEmitter(CEmitter* emitters)
{
    int count = 0;
    while (emitters)
    {
        count++;
        emitters = emitters->GetNext();
    }
    return count < 100;
}

// FUNCTION: SPEL 0x00449520
float GetLength(Vector3* vector)
{
    return Magnitude(*vector);
}

// FUNCTION: SPEL 0x00449550
void NormalizeVector(Vector3* vector)
{
    float length = GetLength(vector);
    if (length == 0.0f)
        length = 1.0f;
    vector->x /= length;
    vector->y /= length;
    vector->z /= length;
}

// FUNCTION: SPEL 0x00449590
void CopyVector(Vector3* source, Vector3* destination)
{
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
}

// FUNCTION: SPEL 0x004495b0
void SetIdentity(D3DMATRIX* matrix)
{
    matrix->_12 = matrix->_13 = matrix->_14 = matrix->_21 = matrix->_23 = matrix->_24 = 0.0f;
    matrix->_31 = matrix->_32 = matrix->_34 = matrix->_41 = matrix->_42 = matrix->_43 = 0.0f;
    matrix->_11 = matrix->_22 = matrix->_33 = matrix->_44 = 1.0f;
}

// FUNCTION: SPEL 0x00449750
void SetRotationX(D3DMATRIX* matrix, float angle)
{
    SetIdentity(matrix);
    float cosine = (float)cos(angle);
    matrix->_22 = cosine;
    float sine = (float)sin(angle);
    matrix->_23 = sine;
    matrix->_32 = -sine;
    matrix->_33 = cosine;
}

// FUNCTION: SPEL 0x00449780
void SetRotationY(D3DMATRIX* matrix, float angle)
{
    SetIdentity(matrix);
    float cosine = (float)cos(angle);
    matrix->_11 = cosine;
    float sine = (float)sin(angle);
    matrix->_13 = -sine;
    matrix->_31 = sine;
    matrix->_33 = cosine;
}

// FUNCTION: SPEL 0x004497b0
void SetRotationZ(D3DMATRIX* matrix, float angle)
{
    SetIdentity(matrix);
    float cosine = (float)cos(angle);
    matrix->_11 = cosine;
    float sine = (float)sin(angle);
    matrix->_12 = sine;
    matrix->_21 = -sine;
    matrix->_22 = cosine;
}
