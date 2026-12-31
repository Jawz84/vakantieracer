// The fonts that are made of pictures. Defined in ascii.cpp and Clipblit.cpp of Davilex's dxdraw
// library; the names are ours.
#ifndef ASCII_H
#define ASCII_H

const int FONT_NOT_FOUND = 1000;

struct GlyphImage
{
    char m_unk0x00[0x08];
    int m_height;
};

struct Glyph
{
    GlyphImage* m_image;
    char m_unk0x04[0x0c - 0x04];
};

struct Font
{
    char m_fileName[0x68];
    Glyph* m_glyphs; // for each character
    char m_unk0x6c[0x94 - 0x6c];
};

void SetUnk0x0050ceac(int value);                                     // 0x00497570
void SetFontSpacing(int spacing, int unknown);                        // 0x00498a10
void SetFont(Font* font);                                             // 0x00498a50
int LoadFont(Font* font);                                             // 0x00498d60

#endif
