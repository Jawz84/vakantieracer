// Vectors and matrices. Defined in d3dutils.cpp; the names are ours.
#ifndef D3DUTILS_H
#define D3DUTILS_H

#include "vector.h"

extern Vector3 g_colorWhite; // 0x0058add8

D3DMATRIX GetProjectionMatrix(float nearPlane, float farPlane, float angle);
D3DMATRIX GetViewMatrix(const Vector3& from, const Vector3& at, const Vector3& worldUp, float roll);
D3DMATRIX GetScreenViewMatrix(const Vector3& from, const Vector3& at, const Vector3& worldUp);
D3DMATRIX RotateX(float angle);
D3DMATRIX RotateY(float angle);
D3DMATRIX RotateZ(float angle);
D3DMATRIX RotateX(int angle);
D3DMATRIX RotateY(int angle);
D3DMATRIX RotateZ(int angle);
Vector3 GetAxisX(const D3DMATRIX& matrix);
Vector3 GetAxisY(const D3DMATRIX& matrix);
Vector3 GetAxisZ(const D3DMATRIX& matrix);
void SetAxisX(D3DMATRIX& matrix, Vector3 axis);
void SetAxisY(D3DMATRIX& matrix, Vector3 axis);
void SetAxisZ(D3DMATRIX& matrix, Vector3 axis);
D3DMATRIX MultiplyMatrices(const D3DMATRIX& first, const D3DMATRIX& second); // 0x00486c80
Vector3 RotateVector(const Vector3& vector, const D3DMATRIX& matrix);
D3DMATRIX TransposeMatrix(const D3DMATRIX& matrix);
void ScaleMatrix(D3DMATRIX& matrix, Vector3 scale);

inline unsigned int MakeColor(float alpha, float red, float green, float blue)
{
    return ((((((int)alpha << 8) | (int)red) << 8) | (int)green) << 8) | (int)blue;
}

#endif
