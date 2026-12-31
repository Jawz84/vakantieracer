// Releases DirectInput. The functions lie between Bmp.cpp and Mouse.cpp; the name of the file is a guess and
// the other names are ours.
#include <windows.h>

#include <dinput.h>

// GLOBAL: SPEL 0x0059ab9c
IDirectInputDevice* g_inputDevice2 = 0;

// GLOBAL: SPEL 0x0059aca0
IDirectInputDevice* g_inputDevice1 = 0;

// GLOBAL: SPEL 0x0059aca4
IDirectInput* g_directInput = 0;

// GLOBAL: SPEL 0x0059aca8
int g_inputIsReady = 0;

// GLOBAL: SPEL 0x0059acac
int g_hasInputDevice1 = 0;

// GLOBAL: SPEL 0x0059acb0
int g_hasInputDevice2 = 0;

// GLOBAL: SPEL 0x0059acb4
IUnknown* g_unk0x0059acb4 = 0;

// FUNCTION: SPEL 0x0049bd40
void ReleaseInput()
{
    if (g_inputIsReady)
    {
        if (g_hasInputDevice1)
        {
            g_hasInputDevice1 = 0;
            g_inputDevice1->Unacquire();
            g_inputDevice1->Release();
        }
        if (g_hasInputDevice2)
        {
            g_hasInputDevice2 = 0;
            g_inputDevice2->Unacquire();
            g_inputDevice2->Release();
        }
        g_directInput->Release();
        g_inputIsReady = 0;
    }
}

// FUNCTION: SPEL 0x0049bdc0
void ReleaseUnk0x0059acb4()
{
    if (g_unk0x0059acb4)
    {
        g_unk0x0059acb4->Release();
        g_unk0x0059acb4 = 0;
    }
}
