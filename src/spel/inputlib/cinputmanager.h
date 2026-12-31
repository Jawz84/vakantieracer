// The keys, the mouse and the joysticks, by the names of the actions. Original files:
// CInputManager.cpp and .h. The names of the functions and members are ours.
#ifndef CINPUTMANAGER_H
#define CINPUTMANAGER_H

#include <string>
#include <windows.h>

#include "../davisupportlib/commoncreator.h"
#include "../davisupportlib/container.h"
#include "../davisupportlib/factorymanager.h"
#include "cbindedaction.h"
#include "cinputcommand.h"
#include "cinputdevice.h"
#include "cinputexception.h"
#include "cjoystickdevice.h"
#include "ckeyboarddevice.h"
#include "cmousedevice.h"

// VTABLE: SPEL 0x004e140c
class CInputManager
{
public:
    CInputManager();          // 0x004b0640
    virtual ~CInputManager(); // 0x004b08e0

    void Destroy();                                                                  // 0x004b0b00
    void ReleaseDevices();                                                           // 0x004b0b20
    void Shutdown();                                                                 // 0x004b0b50
    void Init(HINSTANCE instance, HWND window);                                      // 0x004b0b70
    void AddCommandsOf(CInputDevice* device);                                        // 0x004b0bc0
    int CreateDevice(const std::string& creator);                                    // 0x004b0c40
    void RemoveDevice(int device);                                                   // 0x004b0de0
    bool AddDevice(const std::string& creator, int number, const std::string& name); // 0x004b0f30
    void Update();                                                                   // 0x004b1150
    int FindAction(const std::string& name);                                         // 0x004b1190
    InputCommandRef* FindCommand(int device, const std::string& name);               // 0x004b1200
    InputCommandRef* FindCommand(int command);                                       // 0x004b1280
    int BindCommand(const std::string& action, InputCommandRef* command);            // 0x004b12e0
    void BindCommand(const std::string& action, const std::string& command,
                     const std::string& device); // 0x004b1420
    float GetCombinationValue(Container<InputCommandRef*>& combination,
                              float* previousValue);                 // 0x004b1600
    float GetValue(const std::string& action, float* previousValue); // 0x004b1750
    bool IsIncreasing(const std::string& action);                    // 0x004b18d0
    bool IsDecreasing(const std::string& action);                    // 0x004b1900
    void SetActionRates(const std::string& action, float attackRate, float releaseRate,
                        bool isGradual);                                     // 0x004b1930
    void AddDevices(const std::string& creator);                             // 0x004b1af0
    void AddAllDevices();                                                    // 0x004b1ba0
    int FindDevice(const std::string& name);                                 // 0x004b1d70
    bool HasDevice(const std::string& name);                                 // 0x004b1de0
    int GetCommandId(const std::string& command, const std::string& device); // 0x004b1e00
    float GetCommandValue(const std::string& command, const std::string& device,
                          float* previousValue);                                     // 0x004b1e50
    float GetCommandValue(int command, float* previousValue);                        // 0x004b20c0
    bool IsCommandIncreasing(const std::string& command, const std::string& device); // 0x004b2120
    CInputDevice* GetDevice(const std::string& name);                                // 0x004b2150
    void RegisterCreator(Creator<CInputDevice>* creator);                            // 0x004b2210

    HINSTANCE GetInstance() { return m_instance; }
    HWND GetWindow() { return m_window; }
    // FUNCTION: SPEL 0x004b3250
    void CheckInit()
    {
        if (!m_isInitted)
            THROW_INPUT(".\\CInputManager.h", 163,
                        "InputManager not initted yet! Call CInputManager::Init first!");
    }

    FactoryManager<CInputDevice> m_devices;
    CommonCreator<CKeyboardDevice, CInputDevice> m_keyboardCreator;
    CommonCreator<CMouseDevice, CInputDevice> m_mouseCreator;
    CommonCreator<CJoystickDevice, CInputDevice> m_joystickCreator;
    Container<CBindedAction> m_actions;
    Container<InputCommandRef> m_commands;
    bool m_isInitted;
    HWND m_window;
    HINSTANCE m_instance;
};

CInputManager* GetInputManager(); // 0x004b0a40

#endif
