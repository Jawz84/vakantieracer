// The camera. Original file: RED\Engine\prog\cam_main.cpp. The class and the names that its
// messages do not have are ours. The functions before 0x0047f160 lie between Bbox.cpp and it, and the ones from
// 0x0047f410 on between it and obj_mstx.cpp; that they belong here is a guess.
//
// FatalError gets the path and the line of the original source, so they are written out here.
// Camera::Update uses the operators of D3DVECTOR.
#define D3D_OVERLOADS
#include <d3dtypes.h>

#include "../dxdraw/initlib.h"
#include "camera.h"
#include "d3dutils.h"
#include "math3d.h"
#include "object3d.h"

#define SOURCE "D:\\Work\\RED\\Engine\\prog\\cam_main.cpp"
#define MODE_FLAGS                                                                                 \
    "\n\tMode flags:\n\t\tm_dampening      %d\n\t\tm_position_lock  %d\n\t\tm_target_lock    %d"   \
    "\n\t\tm_follow         %d\n"

// GLOBAL: SPEL 0x005696f8
// g_cameraArray
T_ARRAY<Camera> g_cameraArray("cameras", "c_camera");

// No code of the program reads the first two.
// GLOBAL: SPEL 0x00569750
Vector3 g_unk0x569750(0.0f, 0.0f, 0.0f);

// GLOBAL: SPEL 0x00569790
Vector3 g_unk0x569790(0.0f, 0.0f, 0.0f);

// GLOBAL: SPEL 0x00569760
Vector3 g_noOffset(0.0f, 0.0f, 0.0f);

// FUNCTION: SPEL 0x0047eb30
void AllocateCameras(int count)
{
    Log("Initing T_ARRAY for cameras.\n");
    g_cameraArray.Allocate(count);
    Log("CAMERA: %d cameras inited.\n", count);
}

// FUNCTION: SPEL 0x0047eb60
int AddCamera()
{
    int camera = g_cameraArray.New();
    Log("Camera %d added. This-pointer = %08X.\n", camera, &g_cameras[camera]);
    return camera;
}

// FUNCTION: SPEL 0x0047ec20
Camera::Camera()
    : m_followPositions("Follow positions", "D3DVECTOR"), m_followMatrices("Follow orientations", "D3DMATRIX")
{
    m_unk0x00 = -1;
    m_unk0x04 = -1;
    m_position = g_noOffset;
    m_matrix = g_identityMatrix;
    m_target = g_noOffset;
    m_up = g_noOffset;
    m_dampening = 0;
    m_targetDampening = 0;
    m_position_lock = 0;
    m_target_lock = 0;
    m_follow = 0;
    m_isTilting = 1;
    m_unk0x84 = 0;
    m_dampeningFactor = Vector3(1.0f);
    m_targetDampeningFactor = Vector3(1.0f);
    m_lastPosition = g_noOffset;
    m_lastTarget = Vector3(0.0f, 0.0f, 1.0f);
    m_positionLockType = -1;
    m_positionLockOffset = g_noOffset;
    m_targetLockType = -1;
    m_targetLockOffset = g_noOffset;
    m_followType = -1;
    m_followOffset = g_noOffset;
    m_followIndex = 0;
    m_followPositions.Allocate(5);
    m_followMatrices.Allocate(5);
    for (int i = 0; i < 5; i++)
    {
        m_followPositions.New();
        m_followMatrices.New();
    }
}

// FUNCTION: SPEL 0x0047f160
void Camera::SetPosition(Vector3 position)
{
    if (m_position_lock == 1 || m_follow == 1)
        FatalError("%s(%d) : Cannot set position in current camera mode." MODE_FLAGS, SOURCE, 160, m_dampening,
                   m_position_lock, m_target_lock, m_follow);
    m_position = position;
}

// FUNCTION: SPEL 0x0047f1b0
void Camera::SetMatrix(D3DMATRIX matrix)
{
    if (m_position_lock == 1 || m_target_lock == 1 || m_follow == 1)
        FatalError("%s(%d) : Cannot set orientation in current camera mode." MODE_FLAGS, SOURCE, 189, m_dampening,
                   m_position_lock, m_target_lock, m_follow);
    m_matrix = matrix;
}

// FUNCTION: SPEL 0x0047f210
void Camera::SetDampening(Vector3 dampening)
{
    m_dampeningFactor = dampening;
    m_lastPosition = m_position;
    m_dampening = 1;
}

// FUNCTION: SPEL 0x0047f250
void Camera::StopDampening()
{
    m_dampening = 0;
    m_dampeningFactor = Vector3(1.0f, 1.0f, 1.0f);
}

// FUNCTION: SPEL 0x0047f290
void Camera::LockPosition(int objectType, Vector3 offset)
{
    m_positionLockType = objectType;
    m_positionLockOffset = offset;
    m_position_lock = 1;
}

// FUNCTION: SPEL 0x0047f2c0
Vector3 Camera::GetPositionLockOffset()
{
    if (!m_position_lock)
        FatalError("%s(%d) : Cannot get position lock offset in current camera mode." MODE_FLAGS, SOURCE, 329,
                   m_dampening, m_position_lock, m_target_lock, m_follow);
    return m_positionLockOffset;
}

// FUNCTION: SPEL 0x0047f310
void Camera::SetPositionLockOffset(Vector3 offset)
{
    if (!m_position_lock)
        FatalError("%s(%d) : Cannot set position lock offset in current camera mode." MODE_FLAGS, SOURCE, 350,
                   m_dampening, m_position_lock, m_target_lock, m_follow);
    m_positionLockOffset = offset;
}

// FUNCTION: SPEL 0x0047f360
void Camera::UnlockPosition()
{
    m_position_lock = 0;
    m_positionLockType = -1;
    m_positionLockOffset = g_noOffset;
}

// FUNCTION: SPEL 0x0047f390
void Camera::LockTarget(int objectType, Vector3 offset)
{
    m_targetLockType = objectType;
    m_targetLockOffset = offset;
    m_target_lock = 1;
}

// It prints m_targetDampening as m_dampening.
// FUNCTION: SPEL 0x0047f3c0
Vector3 Camera::GetTargetLockOffset()
{
    if (!m_target_lock)
        FatalError("%s(%d) : Cannot get target lock offset in current camera mode." MODE_FLAGS, SOURCE, 385,
                   m_targetDampening, m_position_lock, m_target_lock, m_follow);
    return m_targetLockOffset;
}

// FUNCTION: SPEL 0x0047f410
void Camera::UnlockTarget()
{
    m_target_lock = 0;
    m_targetLockType = -1;
    m_targetLockOffset = g_noOffset;
}

// FUNCTION: SPEL 0x0047f440
void Camera::Update()
{
    if (m_follow == 1)
    {
        Log("FOLLOW-MODE is ON.\n");
        m_position = m_followPositions[m_followIndex];
        m_matrix = m_followMatrices[m_followIndex];
        m_followPositions[m_followIndex] = g_objectTypes[m_followType].m_position;
        m_followMatrices[m_followIndex] = g_objectTypes[m_followType].m_matrix;
        m_followIndex++;
        if (m_followIndex >= 5)
            m_followIndex = 0;
        Vector3 offset;
        offset = RotateVector(m_followOffset, m_matrix);
        m_position += offset;
    }
    else
    {
        if (m_position_lock == 1)
        {
            Log("POSITION LOCK is ON.\n");
            if (m_positionLockType == -1)
            {
                m_position = m_positionLockOffset;
            }
            else
            {
                int type = m_positionLockType;
                m_position = g_objectTypes[type].m_position;
                m_matrix = g_objectTypes[type].m_matrix;
                Vector3 offset;
                offset = RotateVector(m_positionLockOffset, m_matrix);
                m_position += offset;
            }
        }
        m_target = GetAxisZ(m_matrix);
        m_target += m_position;
        if (m_target_lock == 1)
        {
            Log("TARGET LOCK is ON.\n");
            if (m_targetLockType == -1)
            {
                m_target = m_targetLockOffset;
            }
            else
            {
                Vector3 offset;
                offset = RotateVector(m_targetLockOffset, g_objectTypes[m_targetLockType].m_matrix);
                m_target = offset + g_objectTypes[m_targetLockType].m_position;
            }
        }

        // Nothing uses the second and the third.
        static Vector3 difference; // 0x00569770
        static Vector3 unused1;
        static Vector3 unused2;
        static Vector3 world; // 0x005697a0
        static Vector3 local; // 0x005697b0
        if (m_dampening == 1)
        {
            Log("DAMPENING is ON.\n");
            difference = m_position - m_lastPosition;
            Vector3 offset;
            offset = RotateVector(difference, TransposeMatrix(g_objectTypes[m_targetLockType].m_matrix));
            local = offset * m_dampeningFactor;
            world = RotateVector(local, g_objectTypes[m_targetLockType].m_matrix);
            m_position = world + m_lastPosition;
        }
        if (m_targetDampening == 1)
        {
            difference = m_target - m_lastTarget;
            local = difference * m_targetDampeningFactor;
            world = local;
            m_target = world + m_lastTarget;
            m_lastTarget = m_target;
        }
        if (m_isTilting == 1)
            m_up = GetAxisY(m_matrix);
        else
            m_up = Vector3(0.0f, 1.0f, 0.0f);

        Vector3 direction = Normalize(m_target - m_position);
        Vector3 up = m_up;
        up = Normalize(up);
        Vector3 right = Normalize(CrossProduct(up, direction));
        up = Normalize(CrossProduct(direction, right));
        SetAxisX(m_matrix, right);
        SetAxisY(m_matrix, up);
        SetAxisZ(m_matrix, direction);
    }
    m_lastPosition = m_position;
}

// TEMPLATE: SPEL 0x0047fd30
// T_ARRAY<_D3DVECTOR>::New

// TEMPLATE: SPEL 0x0047fdc0
// T_ARRAY<Camera>::Allocate

// TEMPLATE: SPEL 0x0047ff20
// T_ARRAY<_D3DMATRIX>::Init

// SYNTHETIC: SPEL 0x0047ef80
// Camera::~Camera
