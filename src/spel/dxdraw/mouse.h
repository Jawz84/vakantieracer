// The mouse. Defined in Mouse.cpp of Davilex's dxdraw library; the original names are in mouse.cpp.
#ifndef MOUSE_H
#define MOUSE_H

const int MOUSE_WINDOWS = 1;
const int MOUSE_ANIMATION = 2;

extern int g_mouseIsReady; // 0x0059ae0c

int get_mouse_type(); // 0x0049bde0
int IsMouseVisible(); // 0x0049be10
int handle_mouse();   // 0x0049c4d0

#endif
