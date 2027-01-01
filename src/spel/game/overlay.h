// What is drawn over the race, as overlay.ini describes it. Original file: RED\Game\prog\Overlay.cpp.
// CRaceOverlay, Init, Exit and m_manager (m_Manager) are original names, from its messages; the others are ours.
#ifndef OVERLAY_H
#define OVERLAY_H

#include "hud_manager.h"
#include "ovl_element.h"

// What the overlay shows.
enum OverlayState
{
    OVERLAY_WAIT_SCREEN,
    OVERLAY_RACE,
    OVERLAY_PAUSE,
    OVERLAY_QUIT,
    OVERLAY_FINISH = 5,
    OVERLAY_TOTAL_LOSS,
    OVERLAY_ARRESTED
};

class CRaceOverlay
{
public:
    CRaceOverlay() : m_state(0) {}

    void Init(int state);   // 0x0046a650
    void Exit();            // 0x0046a780
    void Render();          // 0x0046a800
    void AddWaitScreen();   // 0x0046a880
    void AddRaceElements(); // 0x0046aa40

private:
    void DeleteElements(); // 0x0046aad0
    void AddPortraits();   // 0x0046ac60
    void AddStatistics();  // 0x0046ade0
    void AddDashboard();   // 0x0046af60
    void AddRequestors();  // 0x0046b0d0
    void UpdateElements(); // 0x0046b240

    CHudManager m_manager;
    Container<COverlayElement*> m_elements; // 0x8c

public:
    int m_state; // 0x94: an OverlayState. Public: with a function that sets it check_game_keys does not match
};

extern CRaceOverlay g_overlay; // 0x00563998

#endif
