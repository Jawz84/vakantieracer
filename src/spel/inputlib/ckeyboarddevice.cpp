// The keyboard. Original file: InputLib\prog\CKeyboardDevice.cpp. The names of the functions are
// ours. The functions before 0x004b4390 lie between CInputManager.cpp and it, so for these the file
// is a guess.
#include <iostream>

// GLOBAL: SPEL 0x0059b41d
// _Ios_init

// GLOBAL: SPEL 0x0059b41c
// _Wios_init

#include <string.h>

#include "ckeyboarddevice.h"

// The messages have the path and the line of the original source, so they are written out here.
#define SOURCE "D:\\Work\\InputLib\\prog\\CKeyboardDevice.cpp"

struct Key
{
    unsigned char m_code; // DIK_...
    const char* m_name;
    char m_character; // what the key types, or 0
};

// GLOBAL: SPEL 0x0050eff8
Key g_keys[] = {
    {DIK_ESCAPE, "CM_KEYB_ESC", 0x1b},
    {DIK_1, "CM_KEYB_1", '1'},
    {DIK_2, "CM_KEYB_2", '2'},
    {DIK_3, "CM_KEYB_3", '3'},
    {DIK_4, "CM_KEYB_4", '4'},
    {DIK_5, "CM_KEYB_5", '5'},
    {DIK_6, "CM_KEYB_6", '6'},
    {DIK_7, "CM_KEYB_7", '7'},
    {DIK_8, "CM_KEYB_8", '8'},
    {DIK_9, "CM_KEYB_9", '9'},
    {DIK_0, "CM_KEYB_0", '0'},
    {DIK_MINUS, "CM_KEYB_MINUS", '-'},
    {DIK_EQUALS, "CM_KEYB_EQUALS", '='},
    {DIK_BACK, "CM_KEYB_BACK", '\b'},
    {DIK_TAB, "CM_KEYB_TAB", '\t'},
    {DIK_Q, "CM_KEYB_Q", 'q'},
    {DIK_W, "CM_KEYB_W", 'w'},
    {DIK_E, "CM_KEYB_E", 'e'},
    {DIK_R, "CM_KEYB_R", 'r'},
    {DIK_T, "CM_KEYB_T", 't'},
    {DIK_Y, "CM_KEYB_Y", 'y'},
    {DIK_U, "CM_KEYB_U", 'u'},
    {DIK_I, "CM_KEYB_I", 'i'},
    {DIK_O, "CM_KEYB_O", 'o'},
    {DIK_P, "CM_KEYB_P", 'p'},
    {DIK_LBRACKET, "CM_KEYB_LBRACKET", '['},
    {DIK_RBRACKET, "CM_KEYB_RBRACKET", ']'},
    {DIK_RETURN, "CM_KEYB_RETURN", '\f'},
    {DIK_LCONTROL, "CM_KEYB_LCONTROL", 0},
    {DIK_A, "CM_KEYB_A", 'a'},
    {DIK_S, "CM_KEYB_S", 's'},
    {DIK_D, "CM_KEYB_D", 'd'},
    {DIK_F, "CM_KEYB_F", 'f'},
    {DIK_G, "CM_KEYB_G", 'g'},
    {DIK_H, "CM_KEYB_H", 'h'},
    {DIK_J, "CM_KEYB_J", 'j'},
    {DIK_K, "CM_KEYB_K", 'k'},
    {DIK_L, "CM_KEYB_L", 'l'},
    {DIK_SEMICOLON, "CM_KEYB_SEMICOLON", ';'},
    {DIK_APOSTROPHE, "CM_KEYB_APOSTROPHE", '\''},
    {DIK_GRAVE, "CM_KEYB_TILDE", '`'},
    {DIK_LSHIFT, "CM_KEYB_LSHIFT", 0},
    {DIK_BACKSLASH, "CM_KEYB_BACKSLASH", '\\'},
    {DIK_Z, "CM_KEYB_Z", 'z'},
    {DIK_X, "CM_KEYB_X", 'x'},
    {DIK_C, "CM_KEYB_C", 'c'},
    {DIK_V, "CM_KEYB_V", 'v'},
    {DIK_B, "CM_KEYB_B", 'b'},
    {DIK_N, "CM_KEYB_N", 'n'},
    {DIK_M, "CM_KEYB_M", 'm'},
    {DIK_COMMA, "CM_KEYB_COMMA", ','},
    {DIK_PERIOD, "CM_KEYB_PERIOD", '.'},
    {DIK_SLASH, "CM_KEYB_SLASH", '/'},
    {DIK_RSHIFT, "CM_KEYB_RSHIFT", 0},
    {DIK_MULTIPLY, "CM_KEYB_MULTIPLY", '*'},
    {DIK_LMENU, "CM_KEYB_LALT", 0},
    {DIK_SPACE, "CM_KEYB_SPACE", ' '},
    {DIK_CAPITAL, "CM_KEYB_CAPITAL", 0},
    {DIK_F1, "CM_KEYB_F1", 0},
    {DIK_F2, "CM_KEYB_F2", 0},
    {DIK_F3, "CM_KEYB_F3", 0},
    {DIK_F4, "CM_KEYB_F4", 0},
    {DIK_F5, "CM_KEYB_F5", 0},
    {DIK_F6, "CM_KEYB_F6", 0},
    {DIK_F7, "CM_KEYB_F7", 0},
    {DIK_F8, "CM_KEYB_F8", 0},
    {DIK_F9, "CM_KEYB_F9", 0},
    {DIK_F10, "CM_KEYB_F10", 0},
    {DIK_NUMLOCK, "CM_KEYB_NUMLOCK", 0},
    {DIK_SCROLL, "CM_KEYB_SCROLL", 0},
    {DIK_NUMPAD7, "CM_KEYB_NUMPAD7", '7'},
    {DIK_NUMPAD8, "CM_KEYB_NUMPAD8", '8'},
    {DIK_NUMPAD9, "CM_KEYB_NUMPAD9", '9'},
    {DIK_SUBTRACT, "CM_KEYB_SUBTRACT", '-'},
    {DIK_NUMPAD4, "CM_KEYB_NUMPAD4", '4'},
    {DIK_NUMPAD5, "CM_KEYB_NUMPAD5", '5'},
    {DIK_NUMPAD6, "CM_KEYB_NUMPAD6", '6'},
    {DIK_ADD, "CM_KEYB_ADD", '+'},
    {DIK_NUMPAD1, "CM_KEYB_NUMPAD1", '1'},
    {DIK_NUMPAD2, "CM_KEYB_NUMPAD2", '2'},
    {DIK_NUMPAD3, "CM_KEYB_NUMPAD3", '3'},
    {DIK_NUMPAD0, "CM_KEYB_NUMPAD0", '0'},
    {DIK_DECIMAL, "CM_KEYB_DECIMAL", '.'},
    {DIK_F11, "CM_KEYB_F11", 0},
    {DIK_F12, "CM_KEYB_F12", 0},
    {DIK_F13, "CM_KEYB_F13", 0},
    {DIK_F14, "CM_KEYB_F14", 0},
    {DIK_F15, "CM_KEYB_F15", 0},
    {DIK_NUMPADENTER, "CM_KEYB_NUMPADENTER", 0},
    {DIK_RCONTROL, "CM_KEYB_RCONTROL", 0},
    {DIK_DIVIDE, "CM_KEYB_DIVIDE", '/'},
    {DIK_SYSRQ, "CM_KEYB_SYSRQ", 0},
    {DIK_RMENU, "CM_KEYB_RALT", 0},
    {DIK_HOME, "CM_KEYB_HOME", 0},
    {DIK_UP, "CM_KEYB_UP", 0},
    {DIK_PRIOR, "CM_KEYB_PRIOR", 0},
    {DIK_LEFT, "CM_KEYB_LEFT", 0},
    {DIK_RIGHT, "CM_KEYB_RIGHT", 0},
    {DIK_END, "CM_KEYB_END", 0},
    {DIK_DOWN, "CM_KEYB_DOWN", 0},
    {DIK_NEXT, "CM_KEYB_NEXT", 0},
    {DIK_INSERT, "CM_KEYB_INSERT", 0},
    {DIK_DELETE, "CM_KEYB_DELETE", 0},
    {DIK_LWIN, "CM_KEYB_LWIN", 0},
    {DIK_RWIN, "CM_KEYB_RWIN", 0},
    {DIK_APPS, "CM_KEYB_APPS", 0},
};

// FUNCTION: SPEL 0x004b41b0
CKeyboardDevice::CKeyboardDevice()
{
    CInputDevice::Release();
    AddCommands();
}

// SYNTHETIC: SPEL 0x004b4200
// CKeyboardDevice::`scalar deleting destructor'

// FUNCTION: SPEL 0x004b4220
CKeyboardDevice::~CKeyboardDevice()
{
    CInputDevice::Release();
}

// FUNCTION: SPEL 0x004b4270
void CKeyboardDevice::AddCommands()
{
    m_keyCount = sizeof(g_keys) / sizeof(g_keys[0]);
    for (int i = 0; i < m_keyCount; i++)
        AddCommand(g_keys[i].m_name);
}

// FUNCTION: SPEL 0x004b4390
void CKeyboardDevice::ReadState()
{
    HRESULT result = GetDevice()->GetDeviceState(sizeof(m_state), m_state);
    if (result == DIERR_INPUTLOST)
    {
        if (!GetDevice()->Acquire())
        {
            if (GetDevice()->GetDeviceState(sizeof(m_state), m_state))
                THROW_INPUT(SOURCE, 208, "DIError : Failed to get keyboard data");
        }
    }
    else if (result)
    {
        THROW_INPUT(SOURCE, 216, "DIError : Failed to get keyboard data");
    }
}

// FUNCTION: SPEL 0x004b44d0
void CKeyboardDevice::Update()
{
    CInputDevice::Update();
    m_activeCount = 0;
    ReadState();
    for (int i = 0; i < m_keyCount; i++)
    {
        bool isPressed = (m_state[g_keys[i].m_code] & 0x80) != 0;
        SetPressed(g_keys[i].m_name, isPressed);
    }
}

// The code is that of CMouseDevice::GetValue, and the linker kept only one of them.
float CKeyboardDevice::GetValue(int command)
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

// FUNCTION: SPEL 0x004b4620
bool CKeyboardDevice::Init(HINSTANCE instance, HWND window, int number)
{
    bool isFound = CDirectInputDevice::Init(instance, window, number);
    if (!isFound)
        return isFound;
    isFound = FindDevice(DIDEVTYPE_KEYBOARD, DIEDFL_ATTACHEDONLY, number);
    if (!isFound)
        return isFound;
    if (GetDevice()->SetDataFormat(&c_dfDIKeyboard))
        THROW_INPUT(SOURCE, 334, "DIError : Failed to set keyboard data format");
    if (GetDevice()->SetCooperativeLevel(window, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND))
        THROW_INPUT(SOURCE, 340, "DIError : Failed to set keyboard cooperative level");
    GetDevice()->Acquire();
    return true;
}

// The code is that of CMouseDevice::Release, and the linker kept only one of them.
void CKeyboardDevice::Release()
{
    if (m_device)
        GetDevice()->Unacquire();
    CDirectInputDevice::Release();
}

// FUNCTION: SPEL 0x004b4780
int CKeyboardDevice::FindKey(const std::string& name)
{
    for (int i = 0; i < m_keyCount; i++)
    {
        if (!strcmpi(name.c_str(), g_keys[i].m_name))
            return i;
    }
    return -1;
}

// What a key that is down types.
// FUNCTION: SPEL 0x004b47e0
char CKeyboardDevice::GetCharacter(int activeCommand, bool* wasPressed)
{
    int index = m_activeCommands[activeCommand];
    CInputCommand& command = m_commands[index];
    int key = FindKey(command.m_name);
    if (key == -1)
        THROW_INPUT(SOURCE, 420,
                    FormatString("Key named %s not found in keyboard map!",
                                 command.m_name.c_str()));
    if (wasPressed)
        *wasPressed = command.m_previousValue > 0.0f;
    return g_keys[key].m_character;
}

// SYNTHETIC: SPEL 0x004b48d0
// $CRT_CPP_Initializer
