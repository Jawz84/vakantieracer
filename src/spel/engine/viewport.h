// The part of the screen that is drawn to. The names are ours.
#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "../t_array.h"
#include "d3dev.h"

class Viewport
{
public:
    Viewport();             // 0x0048e6e0
    void Clear(int planes); // 0x0048e820

    void Select()
    {
        int error = g_d3dDevice.m_device->SetCurrentViewport(m_viewport);
        if (error)
            FatalError(" %s(%d) :D3DError Setting viewport : %s\n", DX3D_DIRECTORY "viewport.inl", 70,
                       GetDirect3DError(error));
    }

    D3DVIEWPORT2 m_data;
    IDirect3DViewport2* m_viewport;
    int m_unk0x30;
    char m_unk0x34[0x08];
    float m_ratio;
};

extern T_ARRAY<Viewport*>* g_viewports; // 0x0058b2a0
extern int g_viewport;                  // 0x0058b2a8: the current one

void InitViewports(int count);    // 0x0048e280
void CloseViewports();            // 0x0048e3d0
int AddViewport();                // 0x0048e500
void SelectViewport(int viewport); // 0x0048e600

#endif
