// The keys, the mouse and the joysticks, by the names of the actions. Original file:
// CInputManager.cpp. The names of the functions are ours.
#ifndef CINPUTMANAGER_H
#define CINPUTMANAGER_H

#include <string>

class CInputManager
{
public:
    float GetValue(const std::string& action, int device); // 0x004b1750
};

CInputManager* GetInputManager(); // 0x004b0a40

#endif
