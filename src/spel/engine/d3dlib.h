// Direct3D itself. The names are ours.
#ifndef D3DLIB_H
#define D3DLIB_H

#include "vector.h" // before d3d.h, for the operators

#include <d3d.h>

extern IDirect3D2* g_direct3d; // 0x0058b294

int InitDirect3D(int screen, int lightCount, int materialCount, int sineCount); // 0x0048dd80
void RestoreZBuffer();                                                          // 0x0048e1f0
void CloseDirect3D();                                                           // 0x0048e220

#endif
