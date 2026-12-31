// The animations of the menus. Defined in Menuanim.cpp; the names are ours.
#ifndef MENUANIM_H
#define MENUANIM_H

int LoadMenuAnims(int flags);   // 0x00441d80
int StartPaletteMenuAnims();    // 0x00441e60: for 256 colors
int FreePaletteMenuAnims();     // 0x00441ef0
int StartMenuAnims();           // 0x00441f40
int FreeMenuAnims();            // 0x00441fd0

#endif
