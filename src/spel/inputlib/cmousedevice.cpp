// The mouse. Original file: InputLib\prog\CMouseDevice.cpp. The names of the functions are ours.
// The functions before 0x004b5430 lie between CBindedAction.cpp and it, so for these the file is a
// guess.
#include <iostream>

// GLOBAL: SPEL 0x0059b42d
// _Ios_init

// GLOBAL: SPEL 0x0059b42c
// _Wios_init

#include "cmousedevice.h"

// The messages have the path and the line of the original source, so they are written out here.
#define SOURCE "D:\\Work\\InputLib\\prog\\CMouseDevice.cpp"

// GLOBAL: SPEL 0x004e14a0
const float MIN_SPEED = 1.0f;

// GLOBAL: SPEL 0x004e14a4
const float MAX_SPEED = 8.0f;

// GLOBAL: SPEL 0x0050fccc
const char* g_mouseAxes[] = {
    "CM_MOUSE_X_POS",  "CM_MOUSE_Y_POS",  "CM_MOUSE_Z_POS",
    "CM_MOUSE_X_MOVE", "CM_MOUSE_Y_MOVE", "CM_MOUSE_Z_MOVE",
};

// GLOBAL: SPEL 0x0050fce4
const char* g_mouseButtons[] = {
    "CM_MOUSE_BUTTON1",
    "CM_MOUSE_BUTTON2",
    "CM_MOUSE_BUTTON3",
    "CM_MOUSE_BUTTON4",
};

// FUNCTION: SPEL 0x004b5170
CMouseDevice::CMouseDevice()
{
    Reset();
    AddCommands();
}

// SYNTHETIC: SPEL 0x004b51c0
// CMouseDevice::`scalar deleting destructor'

// FUNCTION: SPEL 0x004b51e0
CMouseDevice::~CMouseDevice()
{
    CInputDevice::Release();
}

// The compiler removes the check of the number of buttons, because it is never true. What is left of it in the
// original are the marks for two temporary strings between the loops. Its text is a guess, its line is not known.
// FUNCTION: SPEL 0x004b5230
void CMouseDevice::AddCommands()
{
    int i;
    m_axisCount = sizeof(g_mouseAxes) / sizeof(g_mouseAxes[0]);
    for (i = 0; i < m_axisCount; i++)
        AddCommand(g_mouseAxes[i]);
    m_buttonCount = sizeof(g_mouseButtons) / sizeof(g_mouseButtons[0]);
    if (m_buttonCount > sizeof(m_state.rgbButtons))
        THROW_INPUT(SOURCE, __LINE__, "Too many mouse buttons!");
    for (i = 0; i < m_buttonCount; i++)
        AddCommand(g_mouseButtons[i]);
}

// FUNCTION: SPEL 0x004b53d0
void CMouseDevice::Reset()
{
    m_x = m_y = m_z = 0;
    m_relativeX = m_relativeY = m_relativeZ = 0.0f;
    m_minX = -500;
    m_maxX = 500;
    m_minY = -500;
    m_maxY = 500;
    m_minZ = -500;
    m_maxZ = 500;
    m_sensitivity = 0.5f;
}

// FUNCTION: SPEL 0x004b5430
void CMouseDevice::ReadState()
{
    HRESULT result = GetDevice()->GetDeviceState(sizeof(m_state), &m_state);
    if (result == DIERR_INPUTLOST)
    {
        if (!GetDevice()->Acquire())
        {
            if (GetDevice()->GetDeviceState(sizeof(m_state), &m_state))
                THROW_INPUT(SOURCE, 143, "DIError : Failed to get Mouse data");
        }
    }
    else if (result)
    {
        THROW_INPUT(SOURCE, 151, "DIError : Failed to get Mouse data");
    }
}

// FUNCTION: SPEL 0x004b5570
void CMouseDevice::Clamp(int* value, int low, int high)
{
    if (*value < low)
        *value = low;
    if (*value > high)
        *value = high;
}

// FUNCTION: SPEL 0x004b5590
void CMouseDevice::Clamp(float* value, float low, float high)
{
    if (*value < low)
        *value = low;
    if (*value > high)
        *value = high;
}

// FUNCTION: SPEL 0x004b55c0
float CMouseDevice::GetSpeed()
{
    return (MAX_SPEED - MIN_SPEED) * m_sensitivity + MIN_SPEED;
}

// FUNCTION: SPEL 0x004b55e0
void CMouseDevice::UpdateRelativePosition()
{
    int halfX = (m_maxX - m_minX) / 2;
    int halfY = (m_maxY - m_minY) / 2;
    int halfZ = (m_maxZ - m_minZ) / 2;
    m_relativeX = (float)m_x / halfX;
    Clamp(&m_relativeX, -1.0f, 1.0f);
    m_relativeY = (float)-m_y / halfY;
    Clamp(&m_relativeY, -1.0f, 1.0f);
    m_relativeZ = (float)m_z / halfZ;
    Clamp(&m_relativeZ, -1.0f, 1.0f);
}

// FUNCTION: SPEL 0x004b56b0
void CMouseDevice::UpdatePosition()
{
    float speed = GetSpeed();
    m_x += m_state.lX * speed;
    Clamp(&m_x, m_minX, m_maxX);
    m_y += m_state.lY * speed;
    Clamp(&m_y, m_minY, m_maxY);
    m_z += m_state.lZ * speed;
    Clamp(&m_z, m_minZ, m_maxZ);
    UpdateRelativePosition();
}

// FUNCTION: SPEL 0x004b5760
void CMouseDevice::SetMovement(float x, float y, float z)
{
    int halfX = (m_maxX - m_minX) / 2;
    int halfY = (m_maxY - m_minY) / 2;
    int halfZ = (m_maxZ - m_minZ) / 2;
    m_moveX = x / halfX;
    Clamp(&m_moveX, -1.0f, 1.0f);
    m_moveY = -(y / halfY);
    Clamp(&m_moveY, -1.0f, 1.0f);
    m_moveZ = z / halfZ;
    Clamp(&m_moveZ, -1.0f, 1.0f);
}

// FUNCTION: SPEL 0x004b5820
void CMouseDevice::UpdateMovement()
{
    float speed = GetSpeed();
    float x = m_state.lX * speed;
    Clamp(&x, m_minX, m_maxX);
    float y = m_state.lY * speed;
    Clamp(&y, m_minY, m_maxY);
    float z = m_state.lZ * speed;
    Clamp(&z, m_minZ, m_maxZ);
    SetMovement(x, y, z);
}

// FUNCTION: SPEL 0x004b58e0
void CMouseDevice::SetAxes()
{
    SetValue(g_mouseAxes[0], m_relativeX);
    SetValue(g_mouseAxes[1], m_relativeY);
    SetValue(g_mouseAxes[2], m_relativeZ);
    float speed = GetSpeed(); // the original does not use it either
    if (m_moveX != 0.0f)
        SetValue(g_mouseAxes[3], m_moveX);
    if (m_moveY != 0.0f)
        SetValue(g_mouseAxes[4], m_moveY);
    if (m_moveZ != 0.0f)
        SetValue(g_mouseAxes[5], m_moveZ);
}

// FUNCTION: SPEL 0x004b5ca0
void CMouseDevice::Update()
{
    CInputDevice::Update();
    m_activeCount = 0;
    ReadState();
    for (int i = 0; i < m_buttonCount; i++)
    {
        bool isPressed = (m_state.rgbButtons[i] & 0x80) != 0;
        SetPressed(g_mouseButtons[i], isPressed);
    }
    UpdatePosition();
    UpdateMovement();
    SetAxes();
}

// FUNCTION: SPEL 0x004b5e00
float CMouseDevice::GetValue(int command)
{
    if (m_isActive)
    {
        Container<CInputCommand>& commands = m_commands;
        int count = m_activeCount;
        for (int i = 0; i < count; i++)
        {
            CInputCommand& active = commands[m_activeCommands[i]];
            if (active.GetID() == command)
                return active.m_value;
        }
    }
    return 0.0f;
}

// FUNCTION: SPEL 0x004b5e70
void CMouseDevice::SetRelativeMode()
{
    DIPROPDWORD property;
    property.diph.dwSize = sizeof(DIPROPDWORD);
    property.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    property.diph.dwObj = 0;
    property.diph.dwHow = DIPH_DEVICE;
    property.dwData = DIPROPAXISMODE_REL;
    if (GetDevice()->SetProperty(DIPROP_AXISMODE, &property.diph))
        THROW_INPUT(SOURCE, 475, "DIError : Failed to set mouse properties");
}

// FUNCTION: SPEL 0x004b5f30
bool CMouseDevice::Init(HINSTANCE instance, HWND window, int number)
{
    if (!CDirectInputDevice::Init(instance, window, number))
        return false;
    if (!FindDevice(DIDEVTYPE_MOUSE, DIEDFL_ATTACHEDONLY, number))
        return false;
    if (GetDevice()->SetDataFormat(&c_dfDIMouse))
        THROW_INPUT(SOURCE, 515, "DIError : Failed to set mouse data format");
    if (GetDevice()->SetCooperativeLevel(window, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND))
        THROW_INPUT(SOURCE, 521, "DIError : Failed to set mouse cooperative level");
    SetRelativeMode();
    GetDevice()->Acquire();
    return true;
}

// FUNCTION: SPEL 0x004b6090
void CMouseDevice::Release()
{
    if (m_device)
        GetDevice()->Unacquire();
    CDirectInputDevice::Release();
}

// SYNTHETIC: SPEL 0x004b6140
// $CRT_CPP_Initializer
