// The overlay strings of the head-up display and the manager that keeps them. Original file of the manager:
// RED\Game\prog\Hud_Manager.cpp. CHudException is an original name (its run-time type information is in the
// program); the other names are ours, after the source files Hud_String.cpp, Hud_FixedString.cpp,
// Hud_PropString.cpp and Hud_Manager.cpp.
#ifndef HUD_MANAGER_H
#define HUD_MANAGER_H

#include <exception>
#include <string>
#include <vector>

// VTABLE: SPEL 0x004e0940
class CHudException : public std::exception
{
public:
    // AddString inlines it twice and then calls it.
    // FUNCTION: SPEL 0x00466010
    CHudException(const std::string& message)
    {
        m_message = message;
    }

private:
    std::string m_message; // 0x0c
};

// GLOBAL: SPEL 0x004e68c8
// _TI2?AVCHudException@@

class CHudManager;

// The HUD classes have odd sizes and offsets: they were compiled with a packing of 1.
#pragma pack(push, 1)

class CHudString
{
public:
    CHudString(const std::string& name, int unk1, int unk2, int kind); // 0x00469400

    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40(CHudManager* manager);

private:
    char m_unk0x04[0xa9 - 4];
};

class CHudFixedString : public CHudString
{
public:
    CHudFixedString(const std::string& name, int unk1, int unk2, int kind); // 0x0045fc90
};

class CHudPropString : public CHudString
{
public:
    CHudPropString(const std::string& name, int unk1, int unk2, int kind); // 0x00468920
};

#pragma pack(pop)

class CHudComposite;

// A list with a virtual count, around a std::vector.
class CHudStringList
{
public:
    virtual int GetCount();
    CHudString*& Add(CHudString* const& item); // 0x004b3b50

private:
    std::vector<CHudString*>* m_items;
};

class CHudManager
{
public:
    void AddToComposite(CHudComposite* composite, CHudString* string); // 0x00466d00
    CHudString* AddString(CHudComposite* composite, const std::string& name, int unk1, int unk2,
                          int type);                                  // 0x00467ad0
    CHudString* FindString(const std::string& name);                  // 0x004681c0

private:
    char m_unk0x00[0x10];
    CHudStringList m_strings; // 0x10
};

std::string IntToString(int value); // 0x00469a60

#endif
