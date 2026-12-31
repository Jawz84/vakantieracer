// Vectors and matrices. Original file: C:\libraries\dx3d\D3dutils.cpp. The names are ours. Only
// GetViewMatrix and GetScreenViewMatrix have the name of the file in them; for the others, which lie
// around them, the file is a guess.
#include "../dxdraw/initlib.h"
#include "d3dutils.h"
#include "math3d.h"

#define SOURCE "C:\\libraries\\dx3d\\D3dutils.cpp"

// The whole game uses these two; that they are in this file is a guess. InitMath3d only matches when
// TWO_PI is not in its own file.
// GLOBAL: SPEL 0x004e0db8
extern const float PI = 3.1415927f;

// GLOBAL: SPEL 0x004e0dbc
extern const float TWO_PI = 6.2831855f;

// GLOBAL: SPEL 0x0058aeb8
Vector3 g_origin(0.0f, 0.0f, 0.0f);

// GLOBAL: SPEL 0x0058adf8
Vector3 g_unitVector(1.0f, 1.0f, 1.0f);

// That these are colors is a guess from their values.
// GLOBAL: SPEL 0x0058aea8
Vector3 g_colorBlack(0.0f, 0.0f, 0.0f);

// GLOBAL: SPEL 0x0058ad68
Vector3 g_colorDarkGrey(0.3f, 0.3f, 0.3f);

// GLOBAL: SPEL 0x0058ae98
Vector3 g_colorGrey(0.6f, 0.6f, 0.6f);

// GLOBAL: SPEL 0x0058adb8
Vector3 g_colorLightGrey(0.8f, 0.8f, 0.8f);

// GLOBAL: SPEL 0x0058add8
Vector3 g_colorWhite(1.0f, 1.0f, 1.0f);

// GLOBAL: SPEL 0x0058adc8
Vector3 g_colorLightRed(1.0f, 0.3f, 0.3f);

// GLOBAL: SPEL 0x0058ade8
Vector3 g_colorBrightRed(1.0f, 0.1f, 0.1f);

// GLOBAL: SPEL 0x0058ae78
Vector3 g_colorRed(0.8f, 0.0f, 0.0f);

// GLOBAL: SPEL 0x0058ae58
Vector3 g_colorLightGreen(0.3f, 1.0f, 0.3f);

// GLOBAL: SPEL 0x0058ae18
Vector3 g_colorBrightGreen(0.1f, 1.0f, 0.1f);

// GLOBAL: SPEL 0x0058ad88
Vector3 g_colorGreen(0.0f, 0.8f, 0.0f);

// GLOBAL: SPEL 0x0058ae38
Vector3 g_colorLightBlue(0.3f, 0.3f, 1.0f);

// GLOBAL: SPEL 0x0058ae08
Vector3 g_colorBrightBlue(0.1f, 0.1f, 1.0f);

// GLOBAL: SPEL 0x0058ad98
Vector3 g_colorBlue(0.0f, 0.0f, 0.8f);

// GLOBAL: SPEL 0x0058ae48
Vector3 g_colorYellow(1.0f, 1.0f, 0.0f);

// GLOBAL: SPEL 0x0058ae28
Vector3 g_colorBrown(0.8f, 0.5f, 0.2f);

// GLOBAL: SPEL 0x0058ae88
Vector3 g_colorPurple(0.7f, 0.0f, 1.0f);

// GLOBAL: SPEL 0x0058ae68
Vector3 g_axisX(1.0f, 0.0f, 0.0f);

// GLOBAL: SPEL 0x0058ada8
Vector3 g_axisY(0.0f, 1.0f, 0.0f);

// GLOBAL: SPEL 0x0058ad78
Vector3 g_axisZ(0.0f, 0.0f, 1.0f);

// The angle is in radians.
// FUNCTION: SPEL 0x00486250
D3DMATRIX GetProjectionMatrix(float nearPlane, float farPlane, float angle)
{
    double farDistance = farPlane;
    double cosine = cos(angle * 0.5);
    double sine = sin(angle * 0.5);
    double depth = (sine * farDistance) / (farDistance - nearPlane);
    D3DMATRIX result = g_zeroMatrix;
    result(0, 0) = (float)cosine;
    result(1, 1) = (float)cosine;
    result(2, 2) = (float)depth;
    result(3, 2) = (float)(-depth * nearPlane);
    result(2, 3) = (float)sine;
    result(3, 3) = 0.0f;
    return result;
}

// The matrix of a camera at a point that looks at another one. The roll is in radians.
// FUNCTION: SPEL 0x004862e0
D3DMATRIX GetViewMatrix(const Vector3& from, const Vector3& at, const Vector3& worldUp, float roll)
{
    D3DMATRIX view = g_identityMatrix;
    Vector3 up, right, direction;
    if (at.x == from.x && at.y == from.y && at.z == from.z)
        FatalError("%s[%d] : Divide by zero (at==from)\n", SOURCE, 78);
    direction = Normalize(at - from);
    right = CrossProduct(worldUp, direction);
    up = CrossProduct(direction, right);
    right = Normalize(right);
    up = Normalize(up);
    view(0, 0) = right.x;
    view(1, 0) = right.y;
    view(2, 0) = right.z;
    view(0, 1) = up.x;
    view(1, 1) = up.y;
    view(2, 1) = up.z;
    view(0, 2) = direction.x;
    view(1, 2) = direction.y;
    view(2, 2) = direction.z;
    view(3, 0) = -DotProduct(right, from);
    view(3, 1) = -DotProduct(up, from);
    view(3, 2) = -DotProduct(direction, from);
    if (roll != 0.0f)
        view = MultiplyMatrices(RotateZ(-roll), view);
    return view;
}

static inline void SetPosition(D3DMATRIX& matrix, float x, float y, float z)
{
    matrix(3, 0) = x;
    matrix(3, 1) = y;
    matrix(3, 2) = z;
}

// The same without a roll, for when the program calculates the corners on the screen itself. The up
// axis points down here, as on the screen.
// FUNCTION: SPEL 0x00486600
D3DMATRIX GetScreenViewMatrix(const Vector3& from, const Vector3& at, const Vector3& worldUp)
{
    D3DMATRIX move = g_identityMatrix;
    SetPosition(move, -from.x, -from.y, -from.z);
    Vector3 up, right, direction;
    if (at.x == from.x && at.y == from.y && at.z == from.z)
        FatalError("%s[%d] : Divide by zero (at==from)\n", SOURCE, 125);
    direction = Normalize(at - from);
    right = CrossProduct(worldUp, direction);
    up = CrossProduct(direction, right);
    right = Normalize(right);
    up = -Normalize(up);
    D3DMATRIX turn = g_identityMatrix;
    turn(0, 0) = right.x;
    turn(1, 0) = right.y;
    turn(2, 0) = right.z;
    turn(0, 1) = up.x;
    turn(1, 1) = up.y;
    turn(2, 1) = up.z;
    turn(0, 2) = direction.x;
    turn(1, 2) = direction.y;
    turn(2, 2) = direction.z;
    return MultiplyMatrices(turn, move);
}

// The next three turn about an axis, by an angle in radians.
// FUNCTION: SPEL 0x004868f0
D3DMATRIX RotateX(float angle)
{
    float cosine = (float)cos(angle);
    float sine = (float)sin(angle);
    D3DMATRIX result = g_identityMatrix;
    result(1, 1) = cosine;
    result(2, 2) = cosine;
    result(1, 2) = -sine;
    result(2, 1) = sine;
    return result;
}

// FUNCTION: SPEL 0x00486950
D3DMATRIX RotateY(float angle)
{
    float cosine = (float)cos(angle);
    float sine = (float)sin(angle);
    D3DMATRIX result = g_identityMatrix;
    result(0, 0) = cosine;
    result(2, 2) = cosine;
    result(2, 0) = -sine;
    result(0, 2) = sine;
    return result;
}

// FUNCTION: SPEL 0x004869b0
D3DMATRIX RotateZ(float angle)
{
    float cosine = (float)cos(angle);
    float sine = (float)sin(angle);
    D3DMATRIX result = g_identityMatrix;
    result(0, 0) = cosine;
    result(1, 1) = cosine;
    result(0, 1) = -sine;
    result(1, 0) = sine;
    return result;
}

// The same three, by an angle in steps of the table of sines.
// FUNCTION: SPEL 0x00486a10
D3DMATRIX RotateX(int angle)
{
    D3DMATRIX result = g_identityMatrix;
    if (angle != 0)
    {
        float cosine = g_cosines[angle & g_sineMask];
        float sine = g_sines[angle & g_sineMask];
        result(1, 1) = cosine;
        result(2, 2) = cosine;
        result(1, 2) = -sine;
        result(2, 1) = sine;
    }
    return result;
}

// FUNCTION: SPEL 0x00486a80
D3DMATRIX RotateY(int angle)
{
    D3DMATRIX result = g_identityMatrix;
    if (angle != 0)
    {
        float cosine = g_cosines[angle & g_sineMask];
        float sine = g_sines[angle & g_sineMask];
        result(0, 0) = cosine;
        result(2, 2) = cosine;
        result(2, 0) = -sine;
        result(0, 2) = sine;
    }
    return result;
}

// FUNCTION: SPEL 0x00486af0
D3DMATRIX RotateZ(int angle)
{
    D3DMATRIX result = g_identityMatrix;
    if (angle != 0)
    {
        float cosine = g_cosines[angle & g_sineMask];
        float sine = g_sines[angle & g_sineMask];
        result(0, 0) = cosine;
        result(1, 1) = cosine;
        result(0, 1) = -sine;
        result(1, 0) = sine;
    }
    return result;
}

// The axes of a matrix are its rows.
// FUNCTION: SPEL 0x00486b60
Vector3 GetAxisX(const D3DMATRIX& matrix)
{
    Vector3 axis;
    axis.x = matrix(0, 0);
    axis.y = matrix(0, 1);
    axis.z = matrix(0, 2);
    return axis;
}

// FUNCTION: SPEL 0x00486ba0
Vector3 GetAxisY(const D3DMATRIX& matrix)
{
    Vector3 axis;
    axis.x = matrix(1, 0);
    axis.y = matrix(1, 1);
    axis.z = matrix(1, 2);
    return axis;
}

// FUNCTION: SPEL 0x00486be0
Vector3 GetAxisZ(const D3DMATRIX& matrix)
{
    Vector3 axis;
    axis.x = matrix(2, 0);
    axis.y = matrix(2, 1);
    axis.z = matrix(2, 2);
    return axis;
}

// FUNCTION: SPEL 0x00486c20
void SetAxisX(D3DMATRIX& matrix, Vector3 axis)
{
    matrix(0, 0) = axis.x;
    matrix(0, 1) = axis.y;
    matrix(0, 2) = axis.z;
}

// FUNCTION: SPEL 0x00486c40
void SetAxisY(D3DMATRIX& matrix, Vector3 axis)
{
    matrix(1, 0) = axis.x;
    matrix(1, 1) = axis.y;
    matrix(1, 2) = axis.z;
}

// FUNCTION: SPEL 0x00486c60
void SetAxisZ(D3DMATRIX& matrix, Vector3 axis)
{
    matrix(2, 0) = axis.x;
    matrix(2, 1) = axis.y;
    matrix(2, 2) = axis.z;
}

// The product of two matrices whose last column is 0, 0, 0, 1. The result is the turn or move of the second
// followed by that of the first. The original's sums only come out this way through pointers to floats.
// FUNCTION: SPEL 0x00486c80
D3DMATRIX MultiplyMatrices(const D3DMATRIX& first, const D3DMATRIX& second)
{
    D3DMATRIX result = g_zeroMatrix;
    float* to = (float*)&result;
    const float* a = (const float*)&first;
    const float* b = (const float*)&second;
    to[0] = a[0] * b[0] + a[4] * b[1] + a[8] * b[2];
    to[1] = a[1] * b[0] + a[5] * b[1] + a[9] * b[2];
    to[2] = a[2] * b[0] + a[6] * b[1] + a[10] * b[2];
    to[3] = 0.0f;
    to[4] = a[0] * b[4] + a[4] * b[5] + a[8] * b[6];
    to[5] = a[1] * b[4] + a[5] * b[5] + a[9] * b[6];
    to[6] = a[2] * b[4] + a[6] * b[5] + a[10] * b[6];
    to[7] = 0.0f;
    to[8] = a[0] * b[8] + a[4] * b[9] + a[8] * b[10];
    to[9] = a[1] * b[8] + a[5] * b[9] + a[9] * b[10];
    to[10] = a[2] * b[8] + a[6] * b[9] + a[10] * b[10];
    to[11] = 0.0f;
    to[12] = a[0] * b[12] + a[4] * b[13] + a[8] * b[14] + a[12];
    to[13] = a[1] * b[12] + a[5] * b[13] + a[9] * b[14] + a[13];
    to[14] = a[2] * b[12] + a[6] * b[13] + a[10] * b[14] + a[14];
    to[15] = 1.0f;
    return result;
}

// Turns a vector by a matrix, without moving it.
// FUNCTION: SPEL 0x00486e10
Vector3 RotateVector(const Vector3& vector, const D3DMATRIX& matrix)
{
    Vector3 result;
    for (int i = 0; i < 3; i++)
    {
        result[i] = 0.0f;
        for (int j = 0; j < 3; j++)
            result[i] += vector[j] * matrix(j, i);
    }
    return result;
}

// Swaps the rows and columns. For a rotation that is the way back.
// FUNCTION: SPEL 0x00486e80
D3DMATRIX TransposeMatrix(const D3DMATRIX& matrix)
{
    D3DMATRIX result;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
            result(i, j) = matrix(j, i);
    }
    return result;
}

// Makes the axes of a matrix longer or shorter.
// FUNCTION: SPEL 0x00486ed0
void ScaleMatrix(D3DMATRIX& matrix, Vector3 scale)
{
    matrix(0, 0) *= scale.x;
    matrix(1, 0) *= scale.y;
    matrix(2, 0) *= scale.z;
    matrix(0, 1) *= scale.x;
    matrix(1, 1) *= scale.y;
    matrix(2, 1) *= scale.z;
    matrix(0, 2) *= scale.x;
    matrix(1, 2) *= scale.y;
    matrix(2, 2) *= scale.z;
}
