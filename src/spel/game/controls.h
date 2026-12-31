// The controls of the player and the mouse. Defined in input.cpp; the names are ours.
#ifndef CONTROLS_H
#define CONTROLS_H

#include "../engine/vector.h"

#include <string>

class Mouse
{
public:
    Vector3 GetMovement();

private:
    // The numbers of the commands.
    int m_moveX;
    int m_moveY;
    int m_x;
    int m_y;
};

class Controls
{
public:
    Controls();

    void UpdateDevices(); // 0x00456fa0
    void Update(int object);

    bool IsHornPressed();

    Mouse m_mouse;
    int m_kind;
    std::string m_device;
    int m_sensitivity;
};

extern const char* g_hornAction; // 0x00502318

Controls* GetControls(); // 0x004513a0

#endif
