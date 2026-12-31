// Starting and stopping Direct3D, and the depth buffer. Original file: C:\libraries\dx3d\D3dlib.cpp.
// ForceSoftware lies between Tga.cpp and it, and the functions from 0x0048e1d0 on between it and Viewport.cpp; that
// they belong here is a guess. The names are ours.
#include "d3dlib.h"

// GLOBAL: SPEL 0x0058b294
IDirect3D2* g_direct3d = 0;
