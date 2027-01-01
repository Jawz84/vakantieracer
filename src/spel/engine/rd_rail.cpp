// The rails beside the road. Original file: RED\Engine\prog\rd_rail.cpp. The names are ours.
#include "rail.h"

#include <stdio.h>
#include <string> // the original has its start-up function here (0x00481820)

#include "../dxdraw/initlib.h"
#include "math3d.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\rd_rail.cpp"

FILE* OpenFileForReading(const char* name); // 0x004935d0
void CloseFile(FILE* file);                 // 0x00493740

// GLOBAL: SPEL 0x0058aba8
// g_railArray
T_ARRAY<Rail> g_railArray("g_rails", "c_rail");

// The angle is 0 for a rail along the z axis.
inline void AddRail(Vector3 position, Vector3 vector)
{
    int index = g_railArray.New();
    Rail* rail = &g_rails[index];
    rail->m_position = position;
    rail->m_vector = vector;
    rail->m_length = (float)sqrt(vector.x * vector.x + vector.z * vector.z);
    // The original works this out twice. The parentheses give the order of the second time.
    float length = (float)sqrt((vector.x * vector.x) + (vector.z * vector.z));
    Vector3 direction;
    direction.x = vector.x / length;
    direction.z = vector.z / length;
    rail->m_angle = (float)((atan2(direction.z, direction.x) - PI * 0.5f) * g_sineScale / TWO_PI);
}

// FUNCTION: SPEL 0x00481460
void LoadRails(const char* path)
{
    FILE* file = OpenFileForReading(path);
    if (!file)
        FatalError("%s(%d) - File open failed for file %s.\n", SOURCE, 66, path);
    int count;
    fread(&count, 4, 1, file);
    g_railArray.Allocate(count);
    for (int i = 0; i < count; i++)
    {
        Vector3 position;
        Vector3 vector;
        fread(&position.x, 4, 1, file);
        fread(&position.y, 4, 1, file);
        fread(&position.z, 4, 1, file);
        fread(&vector.x, 4, 1, file);
        fread(&vector.y, 4, 1, file);
        fread(&vector.z, 4, 1, file);
        AddRail(position, vector);
    }
    CloseFile(file);
}

// FUNCTION: SPEL 0x004816a0
Rail::Rail()
{
    m_matrix = g_identityMatrix;
}

// TEMPLATE: SPEL 0x004816c0
// T_ARRAY<Rail>::Allocate

// SYNTHETIC: SPEL 0x00481820
// $CRT_CPP_Initializer
