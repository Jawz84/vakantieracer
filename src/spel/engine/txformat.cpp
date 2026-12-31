// The formats that the device has for textures. Original file: C:\libraries\dx3d\Txformat.cpp. The functions
// before 0x0048eff0 lie between Str.cpp and it, and those from 0x0048fc20 on between it and D3devdsc.cpp;
// that they belong here is a guess. The names are ours, except T_ARRAY.
#define ARRAY_CHECKS

#include "txformat.h"

#include "../dxdraw/pformat.h"
#include "../t_array.h"
#include "d3dev.h"

#define SOURCE "C:\\libraries\\dx3d\\Txformat.cpp"

class TextureFormat
{
public:
    TextureFormat(); // 0x0048ee40
    ~TextureFormat() {}

    DDSURFACEDESC m_description;
    int m_type;
    int m_bits;

    // What to do with a part of 8 bits to put it in a pixel: drop this many bits, then move it up by this many.
    int m_redLoss;
    int m_greenLoss;
    int m_blueLoss;
    int m_alphaLoss;
    int m_redShift;
    int m_greenShift;
    int m_blueShift;
    int m_alphaShift;
    int m_redBits;
    int m_greenBits;
    int m_blueBits;
    int m_alphaBits;
    int m_next;
    int m_previous;
    int m_unk0xac;
};

#pragma pack(push, 2)
class TextureFormats : public T_ARRAY<TextureFormat>
{
public:
    TextureFormats(); // 0x0048ee90
    void Find();      // 0x0048eff0

    int m_palette4;
    int m_palette8;
    int m_alpha;
    int m_rgb;
    int m_selected;
    int m_last;
    int m_first;
};
#pragma pack(pop)

// GLOBAL: SPEL 0x0058b340
TextureFormats g_textureFormats;

// FUNCTION: SPEL 0x0048ee40
TextureFormat::TextureFormat()
{
    m_previous = 0;
    m_next = 0;
    m_unk0xac = 0;
    m_type = 0;
    m_bits = 0;
    m_redLoss = 0;
    m_greenLoss = 0;
    m_blueLoss = 0;
    m_redShift = 0;
    m_greenShift = 0;
    m_blueShift = 0;
    m_redBits = 0;
    m_greenBits = 0;
    m_blueBits = 0;
}

// FUNCTION: SPEL 0x0048ee90
TextureFormats::TextureFormats() : T_ARRAY<TextureFormat>("m_txf_drv_info", "c_txf_drv_info", 100)
{
    m_palette4 = -1;
    m_palette8 = -1;
    m_alpha = -1;
    m_rgb = -1;
    m_last = 0;
    m_first = 0;
}

HRESULT CALLBACK AddTextureFormat(DDSURFACEDESC* description, void* context);

// FUNCTION: SPEL 0x0048eff0
void TextureFormats::Find()
{
    Log("TXFORMAT : STARTING ENUM TEXTURE FORMATS\n");
    int error = g_d3dDevice.m_device->EnumTextureFormats(AddTextureFormat, this);
    if (error)
        FatalError(" %s(%d) : D3DError EnumDevice : %s\n", SOURCE, 199, GetDirect3DError(error));
    Log("TXFORMAT : END ENUM TEXTURE FORMATS\n");
}

// Finds where a part of the color lies in a pixel, and how many bits it has. A function instead of the macro does
// not give the code of the original.
#define READ_MASK(MASK, SHIFT, BITS) \
    { \
        DWORD mask = MASK; \
        DWORD count; \
        for (count = 0; !(mask & 1); count++) \
            mask >>= 1; \
        SHIFT = count; \
        for (count = 0; mask & 1; count++) \
            mask >>= 1; \
        BITS = count; \
    }

// FUNCTION: SPEL 0x0048f040
HRESULT CALLBACK AddTextureFormat(DDSURFACEDESC* description, void* context)
{
    TextureFormats* formats = (TextureFormats*)context;
    int format = formats->New();
    if (format == -1)
        return D3DENUMRET_CANCEL;
    int previous = formats->m_last;
    if (previous)
    {
        (*formats)(format).m_previous = previous;
        (*formats)(formats->m_last).m_next = format;
    }
    (*formats)(format).m_description = *description;
    if (description->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8)
    {
        Log("  TXFORMAT : texture format %d, 8bit palettized\n", format);
        (*formats)(format).m_type = TEXTURE_FORMAT_PALETTE_8;
        (*formats)(format).m_bits = 8;
        formats->m_palette8 = format;
    }
    else if (description->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED4)
    {
        Log(" TXFORMAT : texture format %d, 4bit palettized\n", format);
        (*formats)(format).m_type = TEXTURE_FORMAT_PALETTE_4;
        (*formats)(format).m_bits = 4;
        formats->m_palette4 = format;
    }
    else
    {
        if (description->ddpfPixelFormat.dwRGBBitCount != 16)
            Log("THIS IS NOT A 16 bit RGB PIXELFORMAT = (%d) bits\n", description->ddpfPixelFormat.dwRGBBitCount);
        int redShift, redBits, greenShift, greenBits, blueShift, blueBits, alphaShift, alphaBits;
        READ_MASK(description->ddpfPixelFormat.dwRBitMask, redShift, redBits)
        READ_MASK(description->ddpfPixelFormat.dwGBitMask, greenShift, greenBits)
        READ_MASK(description->ddpfPixelFormat.dwBBitMask, blueShift, blueBits)
        (*formats)(format).m_redShift = redShift;
        (*formats)(format).m_greenShift = greenShift;
        (*formats)(format).m_blueShift = blueShift;
        (*formats)(format).m_redBits = redBits;
        (*formats)(format).m_greenBits = greenBits;
        (*formats)(format).m_blueBits = blueBits;
        (*formats)(format).m_redLoss = 8 - redBits;
        (*formats)(format).m_greenLoss = 8 - greenBits;
        (*formats)(format).m_blueLoss = 8 - blueBits;
        if (description->ddpfPixelFormat.dwFlags & DDPF_ALPHAPIXELS)
        {
            READ_MASK(description->ddpfPixelFormat.dwRGBAlphaBitMask, alphaShift, alphaBits)
            (*formats)(format).m_alphaShift = alphaShift;
            (*formats)(format).m_alphaBits = alphaBits;
            (*formats)(format).m_alphaLoss = 8 - alphaBits;
            Log(" TXFORMAT : ALPHA texture format %d, rgba %d:%d:%d:%d (%d,%d,%d,%d) screen = %d:%d:%d (%d,%d,%d)\n",
                format, redBits, greenBits, blueBits, alphaBits, redShift, greenShift, blueShift, alphaShift, g_redBits,
                g_greenBits, g_blueBits, g_redShift, g_greenShift, g_blueShift);
            (*formats)(format).m_type = TEXTURE_FORMAT_ALPHA;
            (*formats)(format).m_bits = 16;
            if (formats->m_alpha == -1 || alphaBits > (*formats)[formats->m_alpha].m_alphaBits)
            {
                formats->m_alpha = format;
                Log(" TXFORMAT : Selected ALPHA texture format %d, rgba %d:%d:%d:%d (%d,%d,%d,%d) screen = %d:%d:%d "
                    "(%d,%d,%d)\n",
                    format, redBits, greenBits, blueBits, alphaBits, redShift, greenShift, blueShift, alphaShift,
                    g_redBits, g_greenBits, g_blueBits, g_redShift, g_greenShift, g_blueShift);
            }
            return D3DENUMRET_OK;
        }
        Log(" TXFORMAT : texture format %d, rgb %d:%d:%d (%d,%d,%d) screen = %d:%d:%d (%d,%d,%d)\n", format, redBits,
            greenBits, blueBits, redShift, greenShift, blueShift, g_redBits, g_greenBits, g_blueBits, g_redShift,
            g_greenShift, g_blueShift);
        (*formats)(format).m_type = TEXTURE_FORMAT_RGB;
        (*formats)(format).m_bits = 16;
        int bits = redBits + greenBits + blueBits;
        int screenBits = g_redBits + g_greenBits + g_blueBits;
        int rgb = formats->m_rgb;
        if (rgb == -1)
        {
            if (bits <= screenBits)
            {
                Log("TXFORMAT : using this texture format for rgb\n");
                formats->m_rgb = format;
            }
        }
        else
        {
            // Green comes last, as in the original.
            int bestBits = (*formats)[rgb].m_redBits + (*formats)[rgb].m_blueBits;
            bestBits += (*formats)[rgb].m_greenBits;
            if (bits <= screenBits && g_redShift == redShift && g_greenShift == greenShift && g_blueShift == blueShift &&
                screenBits - bits <= screenBits - bestBits)
            {
                Log("TXFORMAT : using this texture format for rgb\n");
                formats->m_rgb = format;
            }
        }
    }
    if (!formats->m_first)
        formats->m_first = format;
    formats->m_last = format;
    return D3DENUMRET_OK;
}

// FUNCTION: SPEL 0x0048fc20
void FindTextureFormats()
{
    g_textureFormats.Find();
}

// FUNCTION: SPEL 0x0048fc30
DDPIXELFORMAT* GetTexturePixelFormat()
{
    return &g_textureFormats[g_textureFormats.m_selected].m_description.ddpfPixelFormat;
}

// FUNCTION: SPEL 0x0048fcd0
int GetTextureFormatType()
{
    return g_textureFormats[g_textureFormats.m_selected].m_type;
}

// FUNCTION: SPEL 0x0048fd70
void SelectTextureFormat(int type)
{
    switch (type)
    {
    case TEXTURE_FORMAT_PALETTE_4:
        g_textureFormats.m_selected = g_textureFormats.m_palette4;
        Log("TXF_4BPP_RAMP selected = %d\n", g_textureFormats.m_selected);
        break;
    case TEXTURE_FORMAT_PALETTE_8:
        g_textureFormats.m_selected = g_textureFormats.m_palette8;
        Log("TXF_8BPP_RAMP selected = %d\n", g_textureFormats.m_selected);
        break;
    case TEXTURE_FORMAT_RGB:
        g_textureFormats.m_selected = g_textureFormats.m_rgb;
        Log("TXF_16BPP_RGB selected = %d\n", g_textureFormats.m_selected);
        break;
    case TEXTURE_FORMAT_ALPHA:
        g_textureFormats.m_selected = g_textureFormats.m_alpha;
        Log("TXF_16BPP_ALPHA selected = %d\n", g_textureFormats.m_selected);
        break;
    default:
        // The file and the line are not given with the message.
        FatalError("%s[%d] : Illegal texture format type\n");
    }
}

// SYNTHETIC: SPEL 0x0048edc0
// TextureFormats::~TextureFormats

// TEMPLATE: SPEL 0x0048fe10
// T_ARRAY<TextureFormat>::operator()

// TEMPLATE: SPEL 0x0048feb0
// T_ARRAY<TextureFormat>::operator[]

// SYNTHETIC: SPEL 0x004a3bf0
// TextureFormat::~TextureFormat
