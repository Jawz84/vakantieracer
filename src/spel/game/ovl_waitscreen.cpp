// The wait screen with its progress bar. Original file: RED\Game\prog\Ovl_WaitScreen.cpp. The names are ours.
#include "../davisupportlib/format.h"
#include "../engine/mesh_list.h"
#include "../engine/object3d.h"
#include "hud_utils.h"
#include "overlay.h"
#include "ovl_waitscreen.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Ovl_WaitScreen.cpp"

extern int g_progress; // 0x0051f3a4, in percent

// GLOBAL: SPEL 0x004e0d80
const char* const COverlayWaitScreen::BAR = "OVL_PROGRESS_BAR";
// GLOBAL: SPEL 0x004e0d84
const char* const COverlayWaitScreen::NAME = "OVL_WAIT_SCREEN";

// FUNCTION: SPEL 0x004706f0
COverlayWaitScreen::COverlayWaitScreen(CHudManager* manager) : COverlayElement(manager, NAME)
{
    m_isInitialized = false;
}

// FUNCTION: SPEL 0x004707d0
void COverlayWaitScreen::Init()
{
    m_bar = m_manager->FindElement(BAR);
    CheckPointer(m_bar, FormatString("Element %s not found", BAR), SOURCE, 57);
    m_isInitialized = true;
}

// The bar shows a frame of its mesh list for how far the loading is.
// FUNCTION: SPEL 0x00470940
void COverlayWaitScreen::Update(int state)
{
    if (state != OVERLAY_WAIT_SCREEN)
        m_bar->SetVisible(false);
    else
        m_bar->SetVisible(true);
    ObjectType& type = g_objectTypeArray[m_bar->m_object];
    type.m_index = g_meshListArray[type.m_list].m_count * (g_progress * 0.01f);
}

// SYNTHETIC: SPEL 0x004709a0
// $CRT_CPP_Initializer
