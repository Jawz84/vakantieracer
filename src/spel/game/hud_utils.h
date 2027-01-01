// What the files of the HUD share: numbers and settings as text, and the checks that stop the
// HUD. Defined in hud_utils.cpp. CHudException is an original name (its run-time type information is in
// the program); the other names are ours.
#ifndef HUD_UTILS_H
#define HUD_UTILS_H

#include <exception>
#include <string>

// VTABLE: SPEL 0x004e0940
class CHudException : public std::exception
{
public:
    // FUNCTION: SPEL 0x00466010
    CHudException(const std::string& message) { m_message = message; }

    // CHudManager::Draw only matches when it reads the message through a function that returns the string.
    const std::string& GetText() { return m_message; }

private:
    std::string m_message;
};

// SYNTHETIC: SPEL 0x0045ee10
// ??1CHudException@@UAE@XZ

// SYNTHETIC: SPEL 0x0045ee60
// ??0CHudException@@QAE@ABV0@@Z

// SYNTHETIC: SPEL 0x004b2af0
// ??_GCHudException@@UAEPAXI@Z

// GLOBAL: SPEL 0x004e68c8
// _TI2?AVCHudException@@

std::string IntToString(int value);                                            // 0x00469a60
std::string FloatToString(float value);                                        // 0x00469b60
void GetIniArgumentFloat(int index, float* value);                             // 0x00469c60
float ReadIniFloat(const std::string& section, const std::string& key);        // 0x00469cf0
std::string GetIniArgument(int index);                                         // 0x00469da0
std::string ReadIniString(const std::string& section, const std::string& key); // 0x00469e90

// These throw a CHudException.
void CheckRange(int value, int low, int high, const std::string& file, int line); // 0x00469fa0
void CheckPointer(const void* pointer, const std::string& message, const std::string& file,
                  int line); // 0x0046a270

// What the HUD throws. The message can be a sum of texts.
#define HUD_THROW(line, message)                                                                         \
    throw CHudException(std::string("HeadUp Display exception in: ") + std::string(SOURCE) + " " +      \
                        IntToString(line) + std::string(" (") + message + ")")

#endif
