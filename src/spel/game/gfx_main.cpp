// Pictures and texts on the screen. Original file: RED\Game\prog\gfx_main.cpp. The ones from
// 0x0042db10 on lie between it and gfx_pbar.cpp, so for these the file is a guess. The names are
// ours, except draw_2d_display; the program itself calls three others draw_2d_text, draw_2d_item and
// draw_2d_translucent_item.
#include "gfx_main.h"
#include "settings.h"

// The picture of each stage that is shown while the race is loaded.
// GLOBAL: SPEL 0x0051d2b4
char g_waitScreens[MAX_STAGES][13] = {0};
