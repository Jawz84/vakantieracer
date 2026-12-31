// The cameras. Defined in cam_main.cpp. The members in the messages of the program have its names,
// the others and the class have ours.
#ifndef CAMERA_H
#define CAMERA_H

#include "vector.h"

class Camera
{
public:
    void SetPosition(Vector3 position);
    void LockPosition(int objectType, Vector3 offset);
    Vector3 GetPositionLockOffset();
    void SetPositionLockOffset(Vector3 offset);
    void UnlockPosition();
    void LockTarget(int objectType, Vector3 offset);
    Vector3 GetTargetLockOffset();
    void Update(); // 0x0047f440

    char m_unk0x00[0x08];
    Vector3 m_position;
    D3DMATRIX m_matrix;
    char m_unk0x54[0x6c - 0x54];
    int m_dampening;
    int m_unk0x70;
    int m_position_lock; // 1 when the camera moves along with an object
    int m_target_lock;   // 1 when it looks at an object
    int m_follow;
    char m_unk0x80[0xb8 - 0x80];
    int m_positionLockType;
    Vector3 m_positionLockOffset;
    int m_targetLockType;
    Vector3 m_targetLockOffset;
    char m_unk0xd8[0x178 - 0xd8];
};

extern Camera* g_cameras; // 0x005696f8

#endif
