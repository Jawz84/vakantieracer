// Notices that a CD is inserted or removed. Original file: C:\libraries\dxdraw\cdrom.cpp.
// The names are ours.
#include <ctype.h>
#include <windows.h>

#include <dbt.h>

#include "initlib.h"

#define SOURCE "C:\\libraries\\dxdraw\\cdrom.cpp"

extern unsigned char g_cdromDrive; // 0x00590908

// Gets 0 when the game's CD is inserted, 1 when it is removed.
// GLOBAL: SPEL 0x0059ae34
void (*g_cdromChanged)(int) = 0;

// FUNCTION: SPEL 0x0049c570
void HandleDeviceChange(HWND, UINT, WPARAM wParam, LPARAM lParam)
{
    if (!g_cdromChanged)
        return;
    if (!g_cdromDrive)
    {
        Log("%s(%d) - cd-rom handlers require call of xvga_locate_cdrom() first\n", SOURCE, 54);
        return;
    }
    if (wParam == DBT_DEVICEARRIVAL || wParam == DBT_DEVICEREMOVECOMPLETE)
    {
        DEV_BROADCAST_VOLUME* volume = (DEV_BROADCAST_VOLUME*)lParam;
        if (volume->dbcv_devicetype == DBT_DEVTYP_VOLUME)
        {
            if (volume->dbcv_unitmask & (1 << (toupper(g_cdromDrive) - 'A')))
            {
                g_cdromChanged(wParam != DBT_DEVICEARRIVAL);
                Log("%s(%d) - Game CD-ROM was %s in drive %c\n", SOURCE, 75,
                    wParam == DBT_DEVICEARRIVAL ? "inserted" : "removed", g_cdromDrive);
            }
        }
    }
}
