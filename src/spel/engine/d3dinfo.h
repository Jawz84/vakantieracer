// The drivers that Direct3D finds. Defined in d3dinfo.cpp. The names are ours, except T_ARRAY.
#ifndef D3DINFO_H
#define D3DINFO_H

#include "../t_array.h"
#include "d3dev.h"
#include "str.h"

class DeviceDriver : public DeviceDescription
{
public:
    DeviceDriver();  // 0x00490790
    ~DeviceDriver(); // 0x00490800

    GUID m_guid;
    String m_name;
    String m_description;
    int m_next;
    int m_previous;
    int m_unk0x1d4;
};

#pragma pack(push, 2)
class DeviceInfo : public T_ARRAY<DeviceDriver>
{
public:
    DeviceInfo(int count); // 0x00490c10
    ~DeviceInfo();         // 0x00490e10

    int m_last;
    int m_first;
};
#pragma pack(pop)

#endif
