// The joysticks and the game pads. Original file: InputLib\prog\CJoystickDevice.cpp. The names of
// the functions are ours. The functions before 0x004b63d0 lie between CMouseDevice.cpp and it, so for
// these the file is a guess.
#include <iostream>

// GLOBAL: SPEL 0x0059b431
// _Ios_init

// GLOBAL: SPEL 0x0059b430
// _Wios_init

#include "cjoystickdevice.h"

// The messages have the path and the line of the original source, so they are written out here.
#define SOURCE "D:\\Work\\InputLib\\prog\\CJoystickDevice.cpp"

enum JoystickAxis
{
    AXIS_X,
    AXIS_Y,
    AXIS_Z,
    AXIS_LEFT,
    AXIS_RIGHT,
    AXIS_UP,
    AXIS_DOWN
};

// GLOBAL: SPEL 0x0050fe78
const char* g_joystickAxes[] = {
    "CM_JOY_X_AXIS", "CM_JOY_Y_AXIS", "CM_JOY_Z_AXIS", "CM_JOY_LEFT",
    "CM_JOY_RIGHT",  "CM_JOY_UP",     "CM_JOY_DOWN",
};

// GLOBAL: SPEL 0x0050fe94
const char* g_joystickButtons[] = {
    "CM_JOY_BUTTON1",  "CM_JOY_BUTTON2",  "CM_JOY_BUTTON3",  "CM_JOY_BUTTON4",
    "CM_JOY_BUTTON5",  "CM_JOY_BUTTON6",  "CM_JOY_BUTTON7",  "CM_JOY_BUTTON8",
    "CM_JOY_BUTTON9",  "CM_JOY_BUTTON10", "CM_JOY_BUTTON11", "CM_JOY_BUTTON12",
    "CM_JOY_BUTTON13", "CM_JOY_BUTTON14", "CM_JOY_BUTTON15", "CM_JOY_BUTTON16",
    "CM_JOY_BUTTON17", "CM_JOY_BUTTON18", "CM_JOY_BUTTON19", "CM_JOY_BUTTON20",
    "CM_JOY_BUTTON21", "CM_JOY_BUTTON22", "CM_JOY_BUTTON23", "CM_JOY_BUTTON24",
    "CM_JOY_BUTTON25", "CM_JOY_BUTTON26", "CM_JOY_BUTTON27", "CM_JOY_BUTTON28",
    "CM_JOY_BUTTON29", "CM_JOY_BUTTON30", "CM_JOY_BUTTON31", "CM_JOY_BUTTON32",
};

// SYNTHETIC: SPEL 0x004b78f0
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x004b6170
CJoystickDevice::CJoystickDevice()
{
    m_deviceButtonCount = 0;
    AddCommands();
}

// SYNTHETIC: SPEL 0x004b61c0
// CJoystickDevice::`scalar deleting destructor'

// FUNCTION: SPEL 0x004b61e0
CJoystickDevice::~CJoystickDevice()
{
    Release();
}

// The compiler removes the check of the number of buttons, because it is never true. What is left of it in the
// original are the marks for two temporary strings between the loops. Its text is a guess, its line is not known.
// FUNCTION: SPEL 0x004b6230
void CJoystickDevice::AddCommands()
{
    int i;
    m_axisCount = sizeof(g_joystickAxes) / sizeof(g_joystickAxes[0]);
    for (i = 0; i < m_axisCount; i++)
        AddCommand(g_joystickAxes[i]);
    m_buttonCount = sizeof(g_joystickButtons) / sizeof(g_joystickButtons[0]);
    if (m_buttonCount > sizeof(m_state.rgbButtons))
        THROW_INPUT(SOURCE, __LINE__, "Too many joystick buttons!");
    for (i = 0; i < m_buttonCount; i++)
        AddCommand(g_joystickButtons[i]);
}

// FUNCTION: SPEL 0x004b63d0
void CJoystickDevice::ReadState()
{
    GetDevice2()->Poll();
    HRESULT result = GetDevice()->GetDeviceState(sizeof(m_state), &m_state);
    if (result == DIERR_INPUTLOST)
    {
        if (!GetDevice()->Acquire())
        {
            if (GetDevice()->GetDeviceState(sizeof(m_state), &m_state))
                THROW_INPUT(SOURCE, 149, "DIError : Failed to get joystick data");
        }
    }
    else if (result)
    {
        THROW_INPUT(SOURCE, 157, "DIError : Failed to get joystick data");
    }
}

// FUNCTION: SPEL 0x004b6510
void CJoystickDevice::UpdatePosition()
{
    float halfX = (m_maxX - m_minX) / 2;
    float halfY = (m_maxY - m_minY) / 2;
    float halfZ = (m_maxZ - m_minZ) / 2;
    m_x = (float)m_state.lX / halfX - 1.0f;
    m_y = 1.0f - (float)m_state.lY / halfY;
    m_z = (float)m_state.lZ / halfZ - 1.0f;
}

// The function only matches when the test of m_x is kept in a variable first; that of m_y is written the same way.
// FUNCTION: SPEL 0x004b65a0
void CJoystickDevice::SetAxes()
{
    bool isLeft = m_x < 0.0f;
    if (isLeft)
    {
        SetValue(g_joystickAxes[AXIS_LEFT], -m_x);
        SetValue(g_joystickAxes[AXIS_RIGHT], 0.0f);
    }
    else
    {
        SetValue(g_joystickAxes[AXIS_LEFT], 0.0f);
        SetValue(g_joystickAxes[AXIS_RIGHT], m_x);
    }
    bool isDown = m_y < 0.0f;
    if (isDown)
    {
        SetValue(g_joystickAxes[AXIS_DOWN], -m_y);
        SetValue(g_joystickAxes[AXIS_UP], 0.0f);
    }
    else
    {
        SetValue(g_joystickAxes[AXIS_DOWN], 0.0f);
        SetValue(g_joystickAxes[AXIS_UP], m_y);
    }
    SetValue(g_joystickAxes[AXIS_X], m_x);
    SetValue(g_joystickAxes[AXIS_Y], m_y);
    SetValue(g_joystickAxes[AXIS_Z], m_z);
}

// FUNCTION: SPEL 0x004b6ab0
void CJoystickDevice::SetPadY()
{
    float value;
    if (m_y < -0.5f)
    {
        value = SetPressed(g_joystickAxes[AXIS_DOWN], true);
        SetValue(g_joystickAxes[AXIS_UP], 0.0f);
        value = -value;
    }
    else if (m_y > 0.5f)
    {
        value = SetPressed(g_joystickAxes[AXIS_UP], true);
        SetValue(g_joystickAxes[AXIS_DOWN], 0.0f);
    }
    else
    {
        float up = SetPressed(g_joystickAxes[AXIS_UP], false);
        float down = SetPressed(g_joystickAxes[AXIS_DOWN], false);
        if (up > 0.0f)
            value = up;
        else if (down > 0.0f)
            value = -down;
        else
            value = 0.0f;
    }
    SetValue(g_joystickAxes[AXIS_Y], value);
}

// A bug of the original: as long as a released direction goes back to 0 in steps, the X axis has the wrong sign.
// FUNCTION: SPEL 0x004b6ee0
void CJoystickDevice::SetPadX()
{
    float value;
    if (m_x < -0.5f)
    {
        value = SetPressed(g_joystickAxes[AXIS_LEFT], true);
        value = -value;
        SetValue(g_joystickAxes[AXIS_RIGHT], 0.0f);
    }
    else if (m_x > 0.5f)
    {
        SetValue(g_joystickAxes[AXIS_LEFT], 0.0f);
        value = SetPressed(g_joystickAxes[AXIS_RIGHT], true);
    }
    else
    {
        float left = SetPressed(g_joystickAxes[AXIS_LEFT], false);
        float right = SetPressed(g_joystickAxes[AXIS_RIGHT], false);
        if (left > 0.0f)
            value = left;
        else if (right > 0.0f)
            value = -right;
        else
            value = 0.0f;
    }
    SetValue(g_joystickAxes[AXIS_X], value);
}

// FUNCTION: SPEL 0x004b7310
void CJoystickDevice::SetPadAxes()
{
    SetPadX();
    SetPadY();
    SetValue(g_joystickAxes[AXIS_Z], m_z);
}

// FUNCTION: SPEL 0x004b7400
void CJoystickDevice::UpdateAxes()
{
    if (m_type == (DIDEVTYPE_JOYSTICK | (DIDEVTYPEJOYSTICK_GAMEPAD << 8)))
        SetPadAxes();
    else
        SetAxes();
}

// FUNCTION: SPEL 0x004b7420
void CJoystickDevice::Update()
{
    CInputDevice::Update();
    m_activeCount = 0;
    ReadState();
    for (int i = 0; i < m_buttonCount; i++)
    {
        bool isPressed = (m_state.rgbButtons[i] & 0x80) != 0;
        SetPressed(g_joystickButtons[i], isPressed);
    }
    UpdatePosition();
    UpdateAxes();
}

// The code is that of CMouseDevice::GetValue, and the linker kept only one of them.
float CJoystickDevice::GetValue(int command)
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

// FUNCTION: SPEL 0x004b7580
void CJoystickDevice::GetRange(DWORD axis, int* low, int* high)
{
    DIPROPRANGE range;
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwObj = axis;
    range.diph.dwHow = DIPH_BYOFFSET;
    if (GetDevice()->GetProperty(DIPROP_RANGE, &range.diph))
        THROW_INPUT(SOURCE, 485, "DIError : Failed to get joystick properties[%d]");
    *low = range.lMin;
    *high = range.lMax;
}

// FUNCTION: SPEL 0x004b7650
void CJoystickDevice::ReadCaps()
{
    DIDEVCAPS caps;
    caps = GetCaps();
    if (caps.dwAxes > 0)
        GetRange(DIJOFS_X, &m_minX, &m_maxX);
    if (caps.dwAxes > 1)
        GetRange(DIJOFS_Y, &m_minY, &m_maxY);
    m_deviceButtonCount = caps.dwButtons;
    m_type = caps.dwDevType;
}

// The messages of the original are about the mouse here too.
// FUNCTION: SPEL 0x004b76e0
bool CJoystickDevice::Init(HINSTANCE instance, HWND window, int number)
{
    bool isFound = CDirectInputDevice::Init(instance, window, number);
    if (!isFound)
        return isFound;
    isFound = FindDevice(DIDEVTYPE_JOYSTICK, DIEDFL_ATTACHEDONLY, number);
    if (!isFound)
        return isFound;
    if (GetDevice()->SetDataFormat(&c_dfDIJoystick))
        THROW_INPUT(SOURCE, 561, "DIError : Failed to set mouse data format");
    if (GetDevice()->SetCooperativeLevel(window, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND))
        THROW_INPUT(SOURCE, 567, "DIError : Failed to set mouse cooperative level");
    ReadCaps();
    GetDevice()->Acquire();
    return true;
}

// FUNCTION: SPEL 0x004b7840
void CJoystickDevice::Release()
{
    CInputDevice::Release();
    if (m_device)
        GetDevice()->Unacquire();
    CDirectInputDevice::Release();
}
