// The cameras. Defined in cam_main.cpp. The members in the messages of the program have its names,
// the others and the class have ours. The messages of the program call the array cameras and its type
// c_camera.
#ifndef CAMERA_H
#define CAMERA_H

#include "../t_array.h"
#include "vector.h"

class Camera
{
public:
    Camera();
    ~Camera()
    {
        m_followPositions.Delete();
        m_followMatrices.Delete();
    }

    void SetPosition(Vector3 position);
    void SetMatrix(D3DMATRIX matrix);
    void SetDampening(Vector3 dampening);
    void StopDampening();
    void LockPosition(int objectType, Vector3 offset);
    Vector3 GetPositionLockOffset();
    void SetPositionLockOffset(Vector3 offset);
    void UnlockPosition();
    void LockTarget(int objectType, Vector3 offset);
    Vector3 GetTargetLockOffset();
    void UnlockTarget();
    void Update();

    int m_unk0x00;
    int m_unk0x04;
    Vector3 m_position;
    D3DMATRIX m_matrix;
    Vector3 m_target;
    Vector3 m_up;
    int m_dampening;
    int m_targetDampening;
    int m_position_lock; // 1 when the camera moves along with an object
    int m_target_lock;   // 1 when it looks at an object
    int m_follow;        // 1 when it stands where an object was some steps ago
    int m_isTilting;     // 1 when it leans over with m_matrix
    int m_unk0x84;
    Vector3 m_dampeningFactor;
    Vector3 m_targetDampeningFactor;
    Vector3 m_lastPosition;
    Vector3 m_lastTarget;
    int m_positionLockType;
    Vector3 m_positionLockOffset;
    int m_targetLockType;
    Vector3 m_targetLockOffset;
    int m_followType;
    Vector3 m_followOffset;
    int m_followIndex;
    T_ARRAY<Vector3> m_followPositions;
    T_ARRAY<D3DMATRIX> m_followMatrices;
};

extern T_ARRAY<Camera> g_cameraArray; // 0x005696f8

// With the operator of the array instead of this, PlacePathCamera (pth_cam.cpp) does not match.
#define g_cameras g_cameraArray.m_items

void AllocateCameras(int count);
int AddCamera();

#endif
