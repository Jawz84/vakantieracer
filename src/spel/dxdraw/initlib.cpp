// Messages, errors and the screen modes. Original file: Initlib.cpp of Davilex's dxdraw library. The
// functions before 0x4916b0 lie between Light.cpp and it. The names are ours.
#include "initlib.h"

#include <stdio.h>
#include <windows.h>

#include <ddraw.h>

#include "pformat.h"
#include "surface.h"

#define SOURCE "C:\\libraries\\dxdraw\\Initlib.cpp"

enum Variable
{
    VARIABLE_DISPLAY_MODE,
    VARIABLE_FLAGS,
    VARIABLE_DRIVER
};

int FreeAllImages();                   // 0x00499d70
int StopTimers();                      // 0x0049bc80
void ReleaseInput();                   // 0x0049bd40
void ReleaseUnk0x0059acb4();           // 0x0049bdc0
int HandleMessageOrMouse();            // 0x0049ae80

// GLOBAL: SPEL 0x0050a9c4
int g_displayMode = 3;

// GLOBAL: SPEL 0x0050a9c8
int g_screenWidth = 640;

// GLOBAL: SPEL 0x0050a9cc
int g_screenHeight = 480;

// GLOBAL: SPEL 0x0050a9d0
int g_screenBits = 8;

// GLOBAL: SPEL 0x0050a9d4
int g_cooperativeLevel = DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN;

// GLOBAL: SPEL 0x0050a9d8
int g_canFlip = 1;

// Which driver the program asks ChooseDriver (hwinfo.cpp) for.
// GLOBAL: SPEL 0x0050a9dc
int g_driverChoice = 1;

// The modes the program knows. m_isAvailable is set when the driver has the mode.
// GLOBAL: SPEL 0x0050a9e0
DisplayMode g_displayModes[DISPLAY_MODE_COUNT] = {
    {320, 200, 8, 1, 0},
    {320, 240, 8, 1, 0},
    {640, 400, 8, 0, 0},
    {640, 480, 8, 0, 0},
    {800, 600, 8, 0, 0},
    {1024, 768, 8, 0, 0},
    {320, 200, 16, 1, 0},
    {320, 240, 16, 1, 0},
    {640, 400, 16, 0, 0},
    {640, 480, 16, 0, 0},
    {800, 600, 16, 0, 0},
    {1024, 768, 16, 0, 0},
    {1280, 1024, 16, 0, 0},
    {1600, 1200, 16, 0, 0},
    {320, 200, 24, 1, 0},
    {320, 240, 24, 1, 0},
    {640, 400, 24, 0, 0},
    {640, 480, 24, 0, 0},
    {800, 600, 24, 0, 0},
    {1024, 768, 24, 0, 0}};

// The number of the color that is not drawn.
// GLOBAL: SPEL 0x0050ab70
int g_transparentIndex = 255;

// The number of bytes from one line of the front screen to the next, and those of the others.
// GLOBAL: SPEL 0x0058b3f4
int g_frontPitch = 0;

// GLOBAL: SPEL 0x0058b454
IDirectDraw* g_directDraw = 0;

// GLOBAL: SPEL 0x0058b458
IDirectDrawSurface* g_bufferScreen = 0;

// GLOBAL: SPEL 0x0058b460
int g_backPitch = 0;

// GLOBAL: SPEL 0x0058b46c
HWND g_window = 0;

// GLOBAL: SPEL 0x0058b470
int g_bufferPitch = 0;

// GLOBAL: SPEL 0x0058b474
IDirectDrawSurface* g_frontSurface = 0;

// GLOBAL: SPEL 0x0058b478
IDirectDrawSurface* g_backSurface = 0;

// GLOBAL: SPEL 0x0058b484
int g_canLockFront = 0;

// GLOBAL: SPEL 0x0058b488
int g_canLockBack = 0;

// GLOBAL: SPEL 0x0058b48c
int g_canLockBuffer = 0;

// GLOBAL: SPEL 0x0058b494
int g_directDrawIsMade = 0;

// GLOBAL: SPEL 0x0058b498
int g_hasFront = 0;

// GLOBAL: SPEL 0x0058b49c
int g_hasBack = 0;

// GLOBAL: SPEL 0x0058b4a0
int g_hasBuffer = 0;

// GLOBAL: SPEL 0x0058b4a8
int g_unk0x0058b4a8 = 0;

// GLOBAL: SPEL 0x0058b4ac
bool g_isWindowed = false;

// GLOBAL: SPEL 0x0058b4b0
int g_logEnabled = 0;

// 0 for debug.txt, 1 for the debugger.
// GLOBAL: SPEL 0x0058b4b4
int g_logTarget = 0;

// GLOBAL: SPEL 0x0058b4b8
int g_transparentColor = 0;

// GLOBAL: SPEL 0x0058b4bc
int g_convertColors = 0;

// FUNCTION: SPEL 0x00491430
void SetWindowed(bool isWindowed)
{
    g_isWindowed = isWindowed;
}

// FUNCTION: SPEL 0x00491440
bool IsWindowed()
{
    return g_isWindowed;
}

int HandleMessages(); // 0x0049ae00

// FUNCTION: SPEL 0x00491450
void SetLog(int target, int enabled)
{
    g_logEnabled = enabled;
    g_logTarget = target;
}

// Writes a line to the log. For the debugger it sends the buffer without filling it.
// FUNCTION: SPEL 0x00491470
void Log(const char* format, ...)
{
    char text[1024];
    if (g_logEnabled == 1)
    {
        switch (g_logTarget)
        {
        case 0:
        {
            FILE* file = fopen("debug.txt", "at+");
            if (file)
            {
                va_list args;
                va_start(args, format);
                text[1023] = 0;
                _vsnprintf(text, 1023, format, args);
                fprintf(file, text);
                fclose(file);
            }
            break;
        }
        case 1:
            OutputDebugString(text);
            break;
        }
    }
}

// FUNCTION: SPEL 0x00491500
void SetTransparentColor(int color)
{
    g_transparentColor = color;
}

// Releases everything and closes the window.
// FUNCTION: SPEL 0x00491510
void CloseDirectDraw()
{
    ReleaseUnk0x0059acb4();
    FreeAllImages();
    if (g_directDrawIsMade)
    {
        ReleaseInput();
        if (g_hasFront)
        {
            Log("Releasing screen\n");
            g_frontSurface->Release();
            g_frontSurface = 0;
            g_hasFront = 0;
        }
        if (g_hasBack && !g_canFlip)
        {
            Log("Releasing buffer screen\n");
            g_backSurface->Release();
            g_backSurface = 0;
            g_hasBack = 0;
        }
        if (g_hasBuffer)
        {
            Log("Releasing buffer screen\n");
            g_bufferScreen->Release();
            g_bufferScreen = 0;
            g_hasBuffer = 0;
        }
        Log("Releasing dd object\n");
        g_directDraw->Release();
        g_directDraw = 0;
        g_directDrawIsMade = 0;
    }
    StopTimers();
    Log("post quit\n");
    PostMessage(g_window, WM_CLOSE, 0, 0);
    while (HandleMessageOrMouse())
        ;
}

// Shows the message and stops the program.
// FUNCTION: SPEL 0x00491620
void FatalError(const char* format, ...)
{
    char text[400];
    va_list args;
    va_start(args, format);
    vsprintf(text, format, args);
    SetLog(0, 1);
    Log("[%d] %s\n", 0, text);
    ShowWindow(g_window, SW_MINIMIZE);
    while (HandleMessages())
        ;
    MessageBoxEx(0, text, "Fout", MB_ICONERROR | MB_SETFOREGROUND, 0);
    ExitProcess(1);
    CloseDirectDraw();
    exit(0);
}

// Shows the back screen: with a flip, or with a copy in a window.
// FUNCTION: SPEL 0x004916b0
void ShowBackScreen()
{
    POINT origin;
    RECT window;
    RECT source;
    HRESULT result;
    if (IsWindowed())
    {
        GetClientRect(g_window, &window);
        origin.x = window.left;
        origin.y = window.top;
        ClientToScreen(g_window, &origin);
    }
    else
    {
        origin.x = 0;
        origin.y = 0;
    }
    window.left = origin.x;
    window.top = origin.y;
    window.right += origin.x;
    window.bottom += origin.y;
    source.left = 0;
    source.top = 0;
    source.right = g_screenWidth;
    source.bottom = g_screenHeight;
    if (g_canFlip)
    {
        RestoreSurface(g_frontSurface);
        RestoreSurface(g_backSurface);
        result = g_frontSurface->Flip(0, DDFLIP_WAIT);
        if (result != DD_OK)
            FatalError(" %s(%d) : error flipping surfaces\n", SOURCE, 1332, GetDirectDrawError(result));
    }
    else
    {
        RestoreSurface(g_frontSurface);
        RestoreSurface(g_backSurface);
        result = g_frontSurface->Blt(&window, g_backSurface, &source, DDBLT_WAIT, 0);
        if (result != DD_OK)
            FatalError(" %s(%d) : blitting error (%s).", SOURCE, 1343, GetDirectDrawError(result));
    }
}

// With add = 1 the flags are added to those that are there.
// FUNCTION: SPEL 0x00491800
int SetVariable(int variable, int value, int add)
{
    switch (variable)
    {
    case VARIABLE_DISPLAY_MODE:
        // One too far: the last mode has number DISPLAY_MODE_COUNT - 1.
        if (value < 0 || value > DISPLAY_MODE_COUNT)
            FatalError(" %s(%d) : error predefined screen mode variable is out of bounds", SOURCE, 1398);
        g_displayMode = value;
        g_screenWidth = g_displayModes[value].m_width;
        g_screenHeight = g_displayModes[value].m_height;
        g_screenBits = g_displayModes[value].m_bits;
        g_unk0x0058b4a8 = g_displayModes[value].m_unk0x0c;
        break;
    case VARIABLE_FLAGS:
        if (add == 1)
            g_cooperativeLevel |= value;
        else
            g_cooperativeLevel = value;
        break;
    case VARIABLE_DRIVER:
        g_driverChoice = value;
        break;
    default:
        FatalError(" %s(%d) : unknown variable (%d) requested", SOURCE, 1417, variable);
        break;
    }
    return 0;
}

// FUNCTION: SPEL 0x004918d0
const char* GetDirectDrawError(int error)
{
    switch (error)
    {
    case DDERR_GENERIC:
        return "undefined error condition";
    case DDERR_UNSUPPORTED:
        return "operation is not supported";
    case DDERR_OUTOFMEMORY:
        return "application out of free memory";
    case DDERR_INVALIDPARAMS:
        return "one or more invalid parameters";
    case DDERR_INCOMPATIBLEPRIMARY:
        return "primary surface creation request is incompatible with existing primary surface";
    case DDERR_INVALIDCAPS:
        return "one or more of the capability bits are incorrect";
    case DDERR_INVALIDMODE:
        return "screen mode not supported";
    case DDERR_INVALIDOBJECT:
        return "pointer is not a dd object";
    case DDERR_INVALIDPIXELFORMAT:
        return "pixel format is invalid";
    case DDERR_LOCKEDSURFACES:
        return "one or more surfaces of the dd object are locked";
    case DDERR_NOT8BITCOLOR:
        return "surface does not use an 8 bit palette, while the requested operation does";
    case DDERR_NOALPHAHW:
        return "hardware does not support alpha acceleration";
    case DDERR_NOCOOPERATIVELEVELSET:
        return "the setcooperativelevel must be called before attempting to create anything";
    case DDERR_NOEXCLUSIVEMODE:
        return "exclusive mode necessary for this operation";
    case DDERR_NOFLIPHW:
        return "(hardware) flipping of visible surfaces is not supported";
    case DDERR_NOZBUFFERHW:
        return "(hardware) no hardware support for zbuffering is present";
    case DDERR_OUTOFCAPS:
        return "hardware needed for this operation has already been allocated";
    case DDERR_OUTOFVIDEOMEMORY:
        return "application out of video memory";
    case DDERR_SURFACEBUSY:
        return "access to surface denied by other thread";
    case DDERR_DIRECTDRAWALREADYCREATED:
        return "direct draw object already created";
    case DDERR_EXCLUSIVEMODEALREADYSET:
        return "exclusive mode was already set";
    case DDERR_HWNDALREADYSET:
        return "cooperative level for HWND already set. It cannot be reset while the process has surfaces or palettes created";
    case DDERR_HWNDSUBCLASSED:
        return "dd is prevented from restoring state because of subclassing the HWND dd cooperative level";
    case DDERR_IMPLICITLYCREATED:
        return "this surface was implicitly created, therefore restore is impossible";
    case DDERR_INVALIDDIRECTDRAWGUID:
        return "direct draw invalid gui id";
    case DDERR_INVALIDSURFACETYPE:
        return "surface type incompatible with operation";
    case DDERR_NODIRECTDRAWHW:
        return "hardware only dd objects not allowed; driver does not support any hardware";
    case DDERR_NOEMULATION:
        return "there is no software emulation for the requested function";
    case DDERR_NOMIPMAPHW:
        return "(hardware) no mipmap texture mapping hardware is present";
    case DDERR_NOPALETTEATTACHED:
        return "there was no palette attached to the surface";
    case DDERR_NOPALETTEHW:
        return "there is no hardware support for 16- or 256 color palettes";
    case DDERR_NOTPALETTIZED:
        return "the surface being used is not a palette based surface";
    case DDERR_PRIMARYSURFACEALREADYEXISTS:
        return "application already created a primary surface";
    case DDERR_SURFACELOST:
        return "access to surface denied because memory is gone";
    case DDERR_UNSUPPORTEDMODE:
        return "display is currently in an unsuppported mode";
    case DDERR_WASSTILLDRAWING:
        return "previous blit is still in progress";
    case DDERR_WRONGMODE:
        return "surface was created in different mode";
    default:
        return "unidentified error";
    }
}

// FUNCTION: SPEL 0x00492220
void FillRectangle(int screen, int left, int top, int right, int bottom, int color)
{
    DDBLTFX effects;
    RECT area;
    HRESULT result;
    area.left = left;
    area.right = right;
    area.top = top;
    area.bottom = bottom;
    effects.dwSize = sizeof(effects);
    if (g_screenBits == 16 || g_screenBits == 24)
    {
        if (g_convertColors)
            effects.dwFillColor = ConvertColor(color, 24);
        else
            effects.dwFillColor = color;
    }
    else
        effects.dwFillColor = color;
    switch (screen)
    {
    case SCREEN_FRONT:
        RestoreSurface(g_frontSurface);
        result = g_frontSurface->Blt(&area, 0, 0, DDBLT_COLORFILL | DDBLT_WAIT, &effects);
        if (result != DD_OK)
            FatalError(" %s(%d) : blitting error (%s).", SOURCE, 1696, GetDirectDrawError(result));
        break;
    case SCREEN_BUFFER:
        RestoreSurface(g_bufferScreen);
        result = g_bufferScreen->Blt(&area, 0, 0, DDBLT_COLORFILL | DDBLT_WAIT, &effects);
        if (result != DD_OK)
            FatalError(" %s(%d) : blitting error (%s).", SOURCE, 1705, GetDirectDrawError(result));
        break;
    case SCREEN_BACK:
        RestoreSurface(g_backSurface);
        result = g_backSurface->Blt(&area, 0, 0, DDBLT_COLORFILL | DDBLT_WAIT, &effects);
        if (result != DD_OK)
            FatalError(" %s(%d) : blitting error (%s).", SOURCE, 1714, GetDirectDrawError(result));
        break;
    }
}

// FUNCTION: SPEL 0x00492390
void ClearScreen(int screen, int color)
{
    FillRectangle(screen, 0, 0, g_screenWidth, g_screenHeight, color);
}
