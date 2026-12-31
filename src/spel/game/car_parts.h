// Objects that are connected to a car. Defined in car_parts.cpp; the names are ours.
#ifndef CAR_PARTS_H
#define CAR_PARTS_H

#include <string>

#include "../engine/vector.h"

const int CONNECTED_TYPE_COUNT = 100;

class ConnectedType
{
public:
    ConnectedType();
    ~ConnectedType();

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

    void AddParts(int object, std::string name, int (*handler)(int)); // 0x0041a990

    ConnectedType m_types[CONNECTED_TYPE_COUNT];
};

ConnectedTypes* GetConnectedTypes();
int HandlePart(int object);       // 0x0041ab70

#endif
