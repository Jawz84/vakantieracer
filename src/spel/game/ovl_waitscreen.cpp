// The screen that is shown while a race loads. Original file: RED\Game\prog\Ovl_WaitScreen.cpp. The names
// are ours.
#include "../engine/mesh_list.h"
#include "../engine/object3d.h"
#include "hud_object.h"

extern int g_progress; // 0x0051f3a4, in percent

// What is before 0x18 is not known yet.
class WaitScreenOverlay
{
public:
    void UpdateProgress(int isHidden);

private:
    char m_unk0x00[0x18];
    CHudElement* m_bar;
};

// The bar shows a frame of its mesh list for how far the loading is.
// FUNCTION: SPEL 0x00470940
void WaitScreenOverlay::UpdateProgress(int isHidden)
{
    if (isHidden)
        m_bar->SetVisible(false);
    else
        m_bar->SetVisible(true);
    ObjectType& type = g_objectTypeArray[m_bar->m_object];
    type.m_index = g_meshListArray[type.m_list].m_count * (g_progress * 0.01f);
}
