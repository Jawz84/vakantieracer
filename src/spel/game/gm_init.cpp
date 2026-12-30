// Setting up the race. Original file: RED\Game\prog\gm_init.cpp. The names are ours, except
// set_game_render_states and set_game_display, which are in messages.
#include "anm_type.h"

// It belongs to anm_type.cpp. The build links the files by name, and there it would come right
// behind the globals of ai_wmap.cpp, where the program has those of car_cops.cpp: the loops over
// g_wayRecords compare with the address behind that array.
// GLOBAL: SPEL 0x00563538
AnimTypes g_animTypes;
