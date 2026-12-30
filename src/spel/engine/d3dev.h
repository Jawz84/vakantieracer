// The Direct3D device and the inline functions that set its states. Original file:
// Libs\Win3DLib\Include\d3dev.inl. The names are ours.
#ifndef D3DEV_H
#define D3DEV_H

#include "vector.h"

#include <d3d.h>

#include "../dxdraw/initlib.h"

const char* GetDirect3DError(int error); // 0x0048c370

extern IDirect3DDevice2* g_device; // 0x0058b1d4

#endif
