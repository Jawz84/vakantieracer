// The controls in a window. Defined in Forms.cpp of Davilex's dxdraw library; the original names are in Forms.cpp.
#ifndef FORMS_H
#define FORMS_H

#include <windows.h>

LRESULT dispatch_form_message(HWND window, UINT message, WPARAM wParam, LPARAM lParam); // 0x0049c630
int GetVisibleScreen();                                                                 // 0x0049c6b0

#endif
