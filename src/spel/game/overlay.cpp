// Overlay.cpp. Original file: RED\Game\prog\Overlay.cpp. The names are ours.
#include <stdio.h>
#include <string>

#include "../dxdraw/initlib.h"
#include "overlay.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Overlay.cpp"

// name guessed
// FUNCTION: SPEL 0x0046a741
int OverlayLoadErrorText(std::string* p_text)
{
    FatalError(p_text->c_str());
    return 0x46a72e;
}

// name guessed
// FUNCTION: SPEL 0x0046a75f
int OverlayInitUnknownError()
{
    FatalError("Unknown error in CRaceOverlay::Init %s (%d)", SOURCE, 63);
    return 0x46a72e;
}

// name guessed
// FUNCTION: SPEL 0x0046a7dc
int OverlayExitUnknownError()
{
    FatalError("Unknown error in CRaceOverlay::Exit %s (%d)", SOURCE, 79);
    return 0x46a7ad;
}

// name guessed
// FUNCTION: SPEL 0x0046a865
int OverlayRenderUnknownError()
{
    FatalError("Unknown error in m_Manager.Render %s (%d)", SOURCE, 103);
    return 0x46a836;
}

// name guessed
// FUNCTION: SPEL 0x0046a9fe
int OverlayInitErrorText(std::string* p_text)
{
    FatalError(p_text->c_str());
    return 0x46a9ed;
}

// name guessed
// FUNCTION: SPEL 0x0046aa1c
int OverlayUnknownError()
{
    FatalError("%s (%d) Unknown error!", SOURCE, 132);
    return 0x46a9ed;
}

// name guessed
// FUNCTION: SPEL 0x0046aab3
int OverlayUnknownError151()
{
    FatalError("%s (%d) Unknown error!", SOURCE, 151);
    return 0x46aa84;
}
