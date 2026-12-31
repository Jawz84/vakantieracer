// The camera. Original file: RED\Engine\prog\cam_main.cpp. The class and the names that its
// messages do not have are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include "../dxdraw/initlib.h"
#include "camera.h"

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

// FUNCTION: SPEL 0x0047f160
void Camera::SetPosition(Vector3 position)
{
    if (m_position_lock == 1 || m_follow == 1)
        FatalError("%s(%d) : Cannot set position in current camera mode." MODE_FLAGS, SOURCE, 160, m_dampening,
                   m_position_lock, m_target_lock, m_follow);
    m_position = position;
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

// The comparison needs this stub: the functions that place a camera call two that are not written
// yet.
// STUB: SPEL 0x0047f440
void Camera::Update()
{
}

// TEMPLATE: SPEL 0x0047fd30
// T_ARRAY<_D3DVECTOR>::New

// TEMPLATE: SPEL 0x0047fdc0
// T_ARRAY<Camera>::Allocate

// SYNTHETIC: SPEL 0x0047ef80
// Camera::~Camera
