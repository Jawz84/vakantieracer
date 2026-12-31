// Objects that are connected to a car, such as a trailer. Original file:
// RED\Game\prog\Car_Parts.cpp. The names are ours; the text of the message calls the class a
// connected object type manager. The functions before 0x0041a2b0 lie between Car_main.cpp and
// Car_Parts.cpp, so for these the file is a guess.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>
#include <string>

// GLOBAL: SPEL 0x00519699
// _Ios_init

// GLOBAL: SPEL 0x00519698
// _Wios_init

#include "../dxdraw/initlib.h"
#include "../engine/animsys.h"
#include "../engine/vector.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Car_Parts.cpp"
#define TOO_MANY "(%s):%d Maximum connected object types (%d) exceeded"

const int CONNECTED_TYPE_COUNT = 100;

class ConnectedType
{
public:
    ConnectedType();
    ~ConnectedType();

    void SetName(const std::string& name);
    bool SetType(int type);
    void SetOffset(const Vector3& offset);
    void SetUnk0x20(int value);
    std::string* GetName();
    int GetType();
    Vector3 GetOffset();
    int GetUnk0x20();

    int m_type; // -1 when the entry is free
    std::string m_name;
    Vector3 m_offset;
    int m_unk0x20;
};

class ConnectedTypes
{
public:
    ConnectedTypes();
    ~ConnectedTypes();

    void SetName(int index, const std::string& name);
    void SetOffset(int index, const Vector3& offset);
    void SetUnk0x20(int index, int value);
    std::string* GetName(int index);
    int GetType(int index);
    Vector3 GetOffset(int index);
    int GetUnk0x20(int index);
    bool IsUsed(int index);

    ConnectedType m_types[CONNECTED_TYPE_COUNT];
};

// GLOBAL: SPEL 0x004f38a8
const char* g_noName = "NOT USED";

// GLOBAL: SPEL 0x0051969c
ConnectedTypes* g_connectedTypes = 0;

// SYNTHETIC: SPEL 0x00419d30
// $CRT_CPP_Initializer

// FUNCTION: SPEL 0x00419ef0
ConnectedType::ConnectedType()
{
    m_type = -1;
    m_name = g_noName;
}

// FUNCTION: SPEL 0x0041a010
ConnectedType::~ConnectedType()
{
}

// FUNCTION: SPEL 0x0041a050
void ConnectedType::SetName(const std::string& name)
{
    m_name = name;
    m_type = g_animSystem.Find(name.c_str());
}

// FUNCTION: SPEL 0x0041a190
bool ConnectedType::SetType(int type)
{
    if (type < 0)
        return false;
    m_type = type;
    return true;
}

// FUNCTION: SPEL 0x0041a1b0
void ConnectedType::SetOffset(const Vector3& offset)
{
    m_offset = offset;
}

// FUNCTION: SPEL 0x0041a1d0
void ConnectedType::SetUnk0x20(int value)
{
    m_unk0x20 = value;
}

// FUNCTION: SPEL 0x0041a1e0
std::string* ConnectedType::GetName()
{
    if (m_type != -1)
        return &m_name;
    return 0;
}

// FUNCTION: SPEL 0x0041a1f0
int ConnectedType::GetType()
{
    return m_type;
}

// FUNCTION: SPEL 0x0041a200
Vector3 ConnectedType::GetOffset()
{
    Vector3 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    if (m_type != -1)
        return m_offset;
    return zero;
}

// FUNCTION: SPEL 0x0041a270
int ConnectedType::GetUnk0x20()
{
    return m_unk0x20;
}

// FUNCTION: SPEL 0x0041a280
ConnectedTypes::ConnectedTypes()
{
}

// FUNCTION: SPEL 0x0041a2a0
ConnectedTypes::~ConnectedTypes()
{
}

// FUNCTION: SPEL 0x0041a2b0
ConnectedTypes* GetConnectedTypes()
{
    if (!g_connectedTypes)
    {
        g_connectedTypes = new ConnectedTypes;
        if (!g_connectedTypes)
            FatalError("(%s):%d Could not create a connected object type manager", SOURCE, 374);
    }
    return g_connectedTypes;
}

// FUNCTION: SPEL 0x0041a340
void DeleteConnectedTypes()
{
    if (g_connectedTypes)
    {
        delete g_connectedTypes;
        g_connectedTypes = 0;
    }
}

// FUNCTION: SPEL 0x0041a370
void ConnectedTypes::SetName(int index, const std::string& name)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 422, CONNECTED_TYPE_COUNT);
    m_types[index].SetName(name);
}

// FUNCTION: SPEL 0x0041a3b0
void ConnectedTypes::SetOffset(int index, const Vector3& offset)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 449, CONNECTED_TYPE_COUNT);
    m_types[index].SetOffset(offset);
}

// FUNCTION: SPEL 0x0041a3f0
void ConnectedTypes::SetUnk0x20(int index, int value)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 475, CONNECTED_TYPE_COUNT);
    m_types[index].SetUnk0x20(value);
}

// FUNCTION: SPEL 0x0041a430
std::string* ConnectedTypes::GetName(int index)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 504, CONNECTED_TYPE_COUNT);
    return m_types[index].GetName();
}

// FUNCTION: SPEL 0x0041a470
int ConnectedTypes::GetType(int index)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 533, CONNECTED_TYPE_COUNT);
    return m_types[index].GetType();
}

// FUNCTION: SPEL 0x0041a4b0
Vector3 ConnectedTypes::GetOffset(int index)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 562, CONNECTED_TYPE_COUNT);
    return m_types[index].GetOffset();
}

// FUNCTION: SPEL 0x0041a510
int ConnectedTypes::GetUnk0x20(int index)
{
    if (index < 0 || index >= CONNECTED_TYPE_COUNT)
        FatalError(TOO_MANY, SOURCE, 591, CONNECTED_TYPE_COUNT);
    return m_types[index].GetUnk0x20();
}

// The check lets one index too many through.
// FUNCTION: SPEL 0x0041a550
bool ConnectedTypes::IsUsed(int index)
{
    if (index < 0 || index > CONNECTED_TYPE_COUNT)
        FatalError("(%s):%d Illegal type entry (%d) checked for its existence", SOURCE, 620, index);
    if (m_types[index].GetType() == -1)
        return false;
    return true;
}
