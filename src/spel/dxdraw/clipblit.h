// Drawing on the screens, without what lies outside them. Defined in Clipblit.cpp of Davilex's dxdraw library; the
// names are ours.
#ifndef CLIPBLIT_H
#define CLIPBLIT_H

struct IDirectDrawSurface;

void SetOnEvenColumns(int onEvenColumns);                     // 0x00497570: where characters are drawn

// A character of the font that is used now, for ascii.cpp.
void DrawCharacter(int screen, int character, int x, int y, int flags); // 0x004982e0

#endif
