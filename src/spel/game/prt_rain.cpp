// The rain. The original file is not known: it lies between prt_main.cpp and pth_cop.cpp, so its name
// is a guess. The names are ours.
#include <string> // the original has its start-up function here (0x0044bf40)

#include "../engine/camera.h"
#include "../engine/math3d.h"
#include "cm_main.h"
#include "prt_main.h"
#include "settings.h"

void MoveRain(Emitter* emitter);

// FUNCTION: SPEL 0x0044bde0
void InitRain(Emitter* emitter)
{
    emitter->m_update = MoveRain;
    emitter->m_yaw = 0.0f;
    emitter->m_yawRange = 6.2831855f;
    emitter->m_pitch = 0.0f;
    emitter->m_pitchRange = 0.0f;
    emitter->m_speed = 2.0f;
    emitter->m_speedRange = 0.05f;
    emitter->m_maxParticles = 200;
    emitter->m_particleCount = 0;
    emitter->m_newParticles = 10;
    emitter->m_newParticlesRange = 5;
    emitter->m_life = 50;
    emitter->m_lifeRange = 15;
    emitter->m_startColor.m_red = 0.5f;
    emitter->m_startColor.m_green = 0.5f;
    emitter->m_startColor.m_blue = 0.5f;
    emitter->m_startColorRange.m_red = 0.1f;
    emitter->m_startColorRange.m_green = 0.1f;
    emitter->m_startColorRange.m_blue = 0.1f;
    emitter->m_endColor.m_red = 0.5f;
    emitter->m_endColor.m_green = 0.5f;
    emitter->m_endColor.m_blue = 0.5f;
    emitter->m_endColorRange.m_red = 0.1f;
    emitter->m_endColorRange.m_green = 0.1f;
    emitter->m_endColorRange.m_blue = 0.1f;
    emitter->m_acceleration.x = 0.0f;
    emitter->m_acceleration.y = -0.1f;
    emitter->m_acceleration.z = 0.0f;
    emitter->m_isOn = g_rainParticles;
}

// The rain starts above the camera.
// FUNCTION: SPEL 0x0044bec0
void MoveRain(Emitter* emitter)
{
    D3DMATRIX matrix = g_identityMatrix;
    Vector3 position = g_cameras[g_raceCameras.m_numbers[g_cameraKind]].m_position;
    matrix._41 = position.x;
    matrix._42 = position.y + 20.0f;
    matrix._43 = position.z;
    SetEmitterMatrix(emitter, &matrix);
}

// SYNTHETIC: SPEL 0x0044bf40
// $CRT_CPP_Initializer
