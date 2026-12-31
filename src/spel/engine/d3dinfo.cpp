// The drivers that Direct3D finds. Original file: C:\libraries\dx3d\D3dinfo.cpp. The functions before
// 0x00490c10 lie between D3devdsc.cpp and it, and the destructor of DeviceInfo between it and Light.cpp; that
// they belong here is a guess. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "d3dinfo.h"

#include "d3dlib.h"

#define SOURCE "C:\\libraries\\dx3d\\D3dinfo.cpp"

// FUNCTION: SPEL 0x00490790
DeviceDriver::DeviceDriver()
{
    m_previous = 0;
    m_next = 0;
    m_unk0x1d4 = 0;
}

// FUNCTION: SPEL 0x00490800
DeviceDriver::~DeviceDriver()
{
}

// Direct3D calls it for each driver.
// FUNCTION: SPEL 0x00490860
HRESULT CALLBACK AddDriver(GUID* guid, char* description, char* name, D3DDEVICEDESC* hal, D3DDEVICEDESC* hel,
                           void* context)
{
    Log("D3DDevice Name : <%s>\n", name);
    Log("D3DDevice Desc : <%s>\n", description);
    Log("D3DDevice GUID : %d\n", *guid);
    DeviceInfo* info = (DeviceInfo*)context;
    int driver = info->New();
    if (driver == -1)
        return D3DENUMRET_CANCEL;
    int last = info->m_last;
    if (last)
    {
        (*info)(driver).m_previous = last;
        last = info->m_last; // without this step the code is not the same
        (*info)(last).m_next = driver;
    }
    (*info)(driver).m_name = name;
    (*info)(driver).m_description = description;
    (*info)(driver).m_guid = *guid;
    (*info)(driver).Set(*hal, *hel);
    (*info)(driver).Print();
    if (!info->m_first)
        info->m_first = driver;
    info->m_last = driver;
    return D3DENUMRET_OK;
}

// FUNCTION: SPEL 0x00490c10
DeviceInfo::DeviceInfo(int count) : T_ARRAY<DeviceDriver>("m_d3d_drv_info", "c_d3d_drv_info")
{
    Allocate(count);
    m_last = 0;
    m_first = 0;
    Log("***** Enumerating Devices START *****\n");
    int error = g_direct3d->EnumDevices(AddDriver, this);
    if (error)
        FatalError(" %s(%d) : D3DError EnumDevice : %s\n", SOURCE, 96, GetDirect3DError(error));
    Log("***** Enumerating Devices EINDE *****\n");
}

// The base class deletes the items once more, which finds nothing left.
// FUNCTION: SPEL 0x00490e10
DeviceInfo::~DeviceInfo()
{
    Delete();
}

// TEMPLATE: SPEL 0x00490f30
// T_ARRAY<DeviceDriver>::~T_ARRAY<DeviceDriver>

// TEMPLATE: SPEL 0x00490fb0
// T_ARRAY<DeviceDriver>::operator()
