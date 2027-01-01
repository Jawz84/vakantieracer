// Information about the computer: drives, processor, DirectDraw drivers and screen modes.
// Original file: C:\libraries\dxdraw\Hwinfo.cpp. The names are ours.
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include <ddraw.h>

#include "hwinfo.h"
#include "initlib.h"

#define SOURCE "C:\\libraries\\dxdraw\\Hwinfo.cpp"

const int ERROR_MEMORY = 2000;

const int DRIVER_NONE = -1;

enum DriverChoice
{
    DRIVER_ANY = 1,
    DRIVER_SECONDARY,
    DRIVER_3DFX,
    DRIVER_USER
};

enum DriveType
{
    DRIVE_TYPE_NONE,
    DRIVE_TYPE_FLOPPY,
    DRIVE_TYPE_HARD_DISK,
    DRIVE_TYPE_CDROM,
    DRIVE_TYPE_NETWORK,
    DRIVE_TYPE_RAM
};

struct Drive
{
    int m_number;
    int m_type;
};

struct Driver
{
    GUID m_guid;
    char m_description[100];
    char m_name[100];
};

// GLOBAL: SPEL 0x0050d5a0
int g_secondaryDriver = DRIVER_NONE;

// GLOBAL: SPEL 0x0050d5a4
int g_3dfxDriver = DRIVER_NONE;

// GLOBAL: SPEL 0x0050d5a8
int g_userDriver = DRIVER_NONE;

// GLOBAL: SPEL 0x00590874
char g_computerName[40] = "";

// GLOBAL: SPEL 0x0059089c
Drive* g_drives = 0;

// GLOBAL: SPEL 0x005908a0
int g_driveCount = 0;

// GLOBAL: SPEL 0x005908a4
char g_userName[40] = "";

// GLOBAL: SPEL 0x005908cc
Driver* g_drivers = 0;

// GLOBAL: SPEL 0x005908d0
int g_hasMouse = 0;

// GLOBAL: SPEL 0x005908d4
int g_hasNetwork = 0;

// GLOBAL: SPEL 0x005908d8
int g_isSlowMachine = 0;

// GLOBAL: SPEL 0x005908dc
int g_isSafeMode = 0;

// GLOBAL: SPEL 0x005908e0
int g_processorType = 0;

// GLOBAL: SPEL 0x005908e4
int g_totalMemory = 0;

// GLOBAL: SPEL 0x005908e8
int g_availableMemory = 0;

// GLOBAL: SPEL 0x005908ec
int g_memoryLoad = 0;

// GLOBAL: SPEL 0x005908f0
int g_driveListIsMade = 0;

// GLOBAL: SPEL 0x005908f4
int g_maxDriverCount = 0;

// GLOBAL: SPEL 0x005908f8
int g_driverCount = 0;

// GLOBAL: SPEL 0x005908fc
int g_driverListIsMade = 0;

// GLOBAL: SPEL 0x00590900
int g_nextDrive = 0;

// FUNCTION: SPEL 0x0049a220
int FindNextCdromDrive(int isFromStart)
{
    if (isFromStart == 1)
    {
        g_nextDrive = 0;
        return 1;
    }
    if (!g_driveListIsMade)
        FatalError(" s(%d) : error attempting to find cdrom before drive list was made\n", SOURCE, 62);
    while (1)
    {
        if (g_nextDrive == g_driveCount)
        {
            g_nextDrive = 0;
            return -1;
        }
        if (g_drives[g_nextDrive].m_type == DRIVE_TYPE_CDROM)
        {
            g_nextDrive++;
            return g_nextDrive + 'A' - 1;
        }
        g_nextDrive++;
    }
    return -1;
}

// FUNCTION: SPEL 0x0049a2a0
int MakeDriveList(int count)
{
    char path[100];
    int i;
    if (g_driveListIsMade)
        return 0;
    g_drives = (Drive*)LocalAlloc(LPTR, count * sizeof(Drive));
    if (!g_drives)
        FatalError(" %s(%d) : error not enough memory to allocate a drive list\n", SOURCE, 93);
    g_driveCount = count;
    for (i = 0; i < count; i++)
    {
        sprintf(path, "%c:\\", i + 'A');
        g_drives[i].m_number = i;
        switch (GetDriveType(path))
        {
        case DRIVE_UNKNOWN:
            g_drives[i].m_type = DRIVE_TYPE_NONE;
            Log("%s = UNAVAILABLE\n", path);
            break;
        case DRIVE_NO_ROOT_DIR:
            g_drives[i].m_type = DRIVE_TYPE_NONE;
            Log("%s = UNAVAILABLE\n", path);
            break;
        case DRIVE_REMOTE:
            g_drives[i].m_type = DRIVE_TYPE_NETWORK;
            Log("%s = NETWORK\n", path);
            break;
        case DRIVE_CDROM:
            g_drives[i].m_type = DRIVE_TYPE_CDROM;
            Log("%s = CDROM\n", path);
            break;
        case DRIVE_FIXED:
            g_drives[i].m_type = DRIVE_TYPE_HARD_DISK;
            Log("%s = HDD\n", path);
            break;
        case DRIVE_RAMDISK:
            g_drives[i].m_type = DRIVE_TYPE_RAM;
            Log("%s = RAM\n", path);
            break;
        case DRIVE_REMOVABLE:
            g_drives[i].m_type = DRIVE_TYPE_FLOPPY;
            Log("%s = FLOPPY\n", path);
            break;
        }
    }
    g_driveListIsMade = 1;
    return 0;
}

// FUNCTION: SPEL 0x0049a430
int GetSystemInformation()
{
    DWORD size;
    MEMORYSTATUS memory;
    SYSTEM_INFO system;
    Log("Getting system information\n");
    size = 39;
    if (GetComputerName(g_computerName, &size))
        Log("Computername = %s\n", g_computerName);
    size = 39;
    if (GetUserName(g_userName, &size))
        Log("Username = %s\n", g_userName);
    MakeDriveList(27);
    GlobalMemoryStatus(&memory);
    g_totalMemory = memory.dwTotalPhys;
    g_availableMemory = memory.dwAvailPhys;
    g_memoryLoad = memory.dwMemoryLoad;
    Log("Total Physical Memory     : %d Kb\n", g_totalMemory / 1024);
    Log("Available Physical Memory : %d Kb\n", g_availableMemory / 1024);
    Log("Memory Load (of total)    : %d\n", g_memoryLoad);
    GetSystemInfo(&system);
    g_processorType = system.dwProcessorType;
    switch (g_processorType)
    {
    case PROCESSOR_INTEL_386:
        Log("386 processor installed\n");
        break;
    case PROCESSOR_INTEL_486:
        Log("486 processor installed\n");
        break;
    case PROCESSOR_INTEL_PENTIUM:
        Log("Pentium processor installed\n");
        break;
    default:
        Log("Unknown processor installed\n");
        break;
    }
    switch (GetSystemMetrics(SM_CLEANBOOT))
    {
    case 0:
        g_isSafeMode = 0;
        Log("Startup = Normal Boot\n");
        break;
    case 1:
        g_isSafeMode = 1;
        Log("Startup = Safe Mode Boot\n");
        break;
    case 2:
        g_isSafeMode = 1;
        Log("Startup = Safe Mode Boot With Network\n");
        break;
    }
    if (GetSystemMetrics(SM_MOUSEPRESENT))
    {
        Log("Mouse is present\n");
        g_hasMouse = 1;
    }
    if (GetSystemMetrics(SM_NETWORK))
    {
        Log("Network is present\n");
        g_hasNetwork = 1;
    }
    if (GetSystemMetrics(SM_SLOWMACHINE))
    {
        Log("Windows 95 thinks this is a slow machine\n");
        g_isSlowMachine = 1;
    }
    return 0;
}

// Returns -1 when the program does not have the mode.
// FUNCTION: SPEL 0x0049a600
int FindDisplayMode(int width, int height, int bits)
{
    for (int i = 0; i < DISPLAY_MODE_COUNT; i++)
    {
        if (g_displayModes[i].m_width == width && g_displayModes[i].m_height == height &&
            g_displayModes[i].m_bits == bits)
            return i;
    }
    return -1;
}

// The message has no values for its %s and %d.
// FUNCTION: SPEL 0x0049a640
int MakeDriverList(int count)
{
    if (!g_driverListIsMade)
    {
        g_drivers = (Driver*)LocalAlloc(LPTR, count * sizeof(Driver));
        if (!g_drivers)
        {
            FatalError(" %s(%d) : not enough memory to retrieve driver info\n");
            return ERROR_MEMORY;
        }
        g_maxDriverCount = count;
        g_driverCount = 0;
        g_driverListIsMade = 1;
    }
    return 0;
}

// Returns -1 when the list is full.
// FUNCTION: SPEL 0x0049a6a0
int NewDriver()
{
    if (g_driverCount < g_maxDriverCount)
        return g_driverCount++;
    return DRIVER_NONE;
}

// FUNCTION: SPEL 0x0049a6c0
void AddUserDriver(GUID* guid, const char* description, const char* name)
{
    int index = NewDriver();
    if (index == DRIVER_NONE)
        FatalError("%s[%d] : Unable to allocate new DD-driver info struct\n", SOURCE, 290);
    if (guid)
        g_drivers[index].m_guid = *guid;
    strcpy(g_drivers[index].m_description, description);
    strcpy(g_drivers[index].m_name, name);
    g_userDriver = index;
}

// DirectDraw calls this for each driver. The whole name is compared with ".VXD", not the end of it.
// FUNCTION: SPEL 0x0049a780
BOOL CALLBACK AddDriver(GUID* guid, char* description, char* name, void*)
{
    char upper[64];
    int index = NewDriver();
    if (index == DRIVER_NONE)
        return 0;
    strncpy(upper, name, 63);
    _strupr(upper);
    Log("%s, %s\n", description, name);
    strcpy(g_drivers[index].m_description, description);
    strcpy(g_drivers[index].m_name, name);
    if (strstr(upper, "3DFX"))
    {
        Log("3dfx driver found %d\n", index);
        g_3dfxDriver = index;
    }
    if (!_strnicmp(name, "DD3Dfx", 6))
    {
        Log("dd3ddfx driver found %d\n", index);
        g_3dfxDriver = index;
    }
    if (!_strnicmp(name, "R3D", 3))
    {
        Log("Righteous dd3ddfx driver found %d\n", index);
        g_3dfxDriver = index;
    }
    if (!_strnicmp(name, "mnstr2", 6))
    {
        Log("Monster 2 driver found %d\n", index);
        g_3dfxDriver = index;
    }
    if (_strnicmp(name, "display", 6) && !_strcmpi(name, ".VXD"))
    {
        Log("secondary driver found %d\n", index);
        g_secondaryDriver = index;
    }
    if (strrchr(name, '.') && !_strcmpi(name, ".VXD"))
    {
        Log("secondary driver found %d\n", index);
        g_secondaryDriver = index;
    }
    if (guid)
        g_drivers[index].m_guid = *guid;
    return 1;
}

// FUNCTION: SPEL 0x0049a970
int FindDrivers()
{
    int result = MakeDriverList(20);
    if (result)
        return result;
    DirectDrawEnumerate(AddDriver, 0);
    return 0;
}

// Returns 0 for the default driver.
// FUNCTION: SPEL 0x0049a990
Driver* ChooseDriver(int choice)
{
    switch (choice)
    {
    case DRIVER_3DFX:
        if (g_3dfxDriver != DRIVER_NONE)
        {
            Log("using 3dfx driver %d\n", g_3dfxDriver);
            return &g_drivers[g_3dfxDriver];
        }
        break;
    case DRIVER_SECONDARY:
        if (g_secondaryDriver != DRIVER_NONE)
        {
            Log("using unknown secondary driver %d\n", g_secondaryDriver);
            return &g_drivers[g_secondaryDriver];
        }
        break;
    case DRIVER_ANY:
        if (g_3dfxDriver != DRIVER_NONE)
        {
            Log("using 3dfx driver %d\n", g_3dfxDriver);
            return &g_drivers[g_3dfxDriver];
        }
        if (g_secondaryDriver != DRIVER_NONE)
        {
            Log("using unknown secondary driver %d\n", g_secondaryDriver);
            return &g_drivers[g_secondaryDriver];
        }
        break;
    case DRIVER_USER:
        if (g_userDriver != DRIVER_NONE)
        {
            Log("using user defined driver %d\n", g_userDriver);
            return &g_drivers[g_userDriver];
        }
        break;
    }
    return 0;
}

// DirectDraw calls this for each screen mode.
// FUNCTION: SPEL 0x0049aaa0
HRESULT CALLBACK AddDisplayMode(DDSURFACEDESC* mode, void*)
{
    int width = mode->dwWidth;
    int height = mode->dwHeight;
    int bits = mode->ddpfPixelFormat.dwRGBBitCount;
    Log("mode %d,%d,%d\n", width, height, bits);
    int index = FindDisplayMode(width, height, bits);
    if (index == -1)
        return DDENUMRET_OK;
    g_displayModes[index].m_isAvailable = 1;
    return DDENUMRET_OK;
}

// FUNCTION: SPEL 0x0049aaf0
int FindDisplayModes()
{
    Log("getting screen mode info\n");
    HRESULT result = g_directDraw->EnumDisplayModes(0, 0, 0, AddDisplayMode);
    if (result != DD_OK)
        FatalError(" %s(%d) : could not get mode information (%s)\n", SOURCE, 470, GetDirectDrawError(result));
    Log("done getting screen mode info\n");
    return 0;
}

// FUNCTION: SPEL 0x0049ab50
int IsDisplayModeAvailable(int index)
{
    if (index < 0 || index >= DISPLAY_MODE_COUNT)
        FatalError(" %s(%d) : illegal mode index, undefined internal mode\n", SOURCE, 481);
    return g_displayModes[index].m_isAvailable;
}
