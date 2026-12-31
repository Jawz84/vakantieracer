// Finding the game's files on the disk and on the CD. Original file: C:\libraries\dxdraw\Filepath.cpp.
// The names are ours. ResolvePath lies between Filepath.cpp and Msg.cpp, so for that one the file is a guess.
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "filepath.h"
#include "hwinfo.h"
#include "initlib.h"

#define SOURCE "C:\\libraries\\dxdraw\\Filepath.cpp"

// GLOBAL: SPEL 0x0050da5c
char g_noCdromText[256] = "program installation check failed ";

// The folder on the CD.
// GLOBAL: SPEL 0x00590904
const char* g_cdromFolder = 0;

// The letter of the drive.
// GLOBAL: SPEL 0x00590908
unsigned char g_cdromDrive = 0;

// FUNCTION: SPEL 0x0049ab90
void SetNoCdromText(const char* text)
{
    if (!text)
        FatalError("%s[%d]: Null string as error string not allowed\n", SOURCE, 32);
    strncpy(g_noCdromText, text, 255);
}

// Looks on all drives for the CD with this file, and stops the program when there is none. With NOCD in the
// environment the drive is the first letter of its value.
// FUNCTION: SPEL 0x0049abd0
void FindCdrom(const char* folder, const char* name)
{
    char path[260];
    int drive = 0;
    int isFound = 0;
    if (folder)
    {
        g_cdromFolder = folder;
        sprintf(path, "x:%s\\%s", folder, name);
    }
    else
    {
        g_cdromFolder = "\\";
        sprintf(path, "x:\\%s", name);
    }
    if (getenv("NOCD"))
    {
        g_cdromDrive = *getenv("NOCD");
        return;
    }
    while (!isFound)
    {
        if (drive == -1)
            break;
        drive = FindNextCdromDrive(0);
        g_cdromDrive = drive;
        path[0] = drive;
        if (_access(path, 0) != -1)
        {
            isFound = 1;
            drive = FindNextCdromDrive(1);
        }
    }
    if (drive == -1)
        FatalError(g_noCdromText);
    if (!isFound)
        FatalError(g_noCdromText);
}

// Uses the file in the current folder, otherwise the one on the CD.
// FUNCTION: SPEL 0x0049acc0
char* ResolvePath(char* result, const char* path)
{
    char drive[4];
    char folder[256];
    char name[256];
    char extension[256];
    _splitpath(path, drive, folder, name, extension);
    _makepath(result, "", "", name, extension);
    Log("path=%s\n", result);
    FILE* file = fopen(result, "r");
    if (!file)
    {
        // _makepath takes only the first character of a drive.
        _makepath(result, (const char*)&g_cdromDrive, g_cdromFolder, name, extension);
        Log("failed goto path=%s\n", result);
        return result;
    }
    fclose(file);
    return result;
}
