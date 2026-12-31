// The formats that the device has for textures. Defined in txformat.cpp; the names are ours, except T_ARRAY.
#ifndef TXFORMAT_H
#define TXFORMAT_H

#include <windows.h>

#include <ddraw.h>

enum TextureFormatType
{
    TEXTURE_FORMAT_PALETTE_4 = 1,
    TEXTURE_FORMAT_PALETTE_8,
    TEXTURE_FORMAT_RGB,
    TEXTURE_FORMAT_ALPHA
};

void FindTextureFormats();              // 0x0048fc20
DDPIXELFORMAT* GetTexturePixelFormat(); // 0x0048fc30
int GetTextureFormatType();             // 0x0048fcd0
void SelectTextureFormat(int type);     // 0x0048fd70

#endif
