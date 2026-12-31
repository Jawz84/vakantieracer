// The fonts that are made of pictures. Defined in ascii.cpp of Davilex's dxdraw library, SetFontSpacing in
// Clipblit.cpp; the names are ours.
#ifndef ASCII_H
#define ASCII_H

const int FONT_NOT_FOUND = 1000;

struct IDirectDrawSurface;

struct GlyphImage
{
    IDirectDrawSurface* m_surface;
    int m_width;
    int m_height;
};

enum GlyphType
{
    GLYPH_NONE, // the font does not have the character
    GLYPH_OWN,
    GLYPH_IMAGE // one of g_images
};

struct Glyph
{
    GlyphImage* m_image;
    int m_imageIndex; // for GLYPH_IMAGE
    int m_type;
};

struct Font
{
    char m_fileName[0x64];
    int m_glyphCount;
    Glyph* m_glyphs; // for each character
    // From LoadFont: 3, four numbers from the file, the width and the height of the character with the largest picture.
    int m_unk0x6c[7];
    int m_spacing;     // pixels between two characters
    int m_lineSpacing; // pixels between two lines
    int m_unk0x90;
};

extern Font* g_font;          // 0x00590840: the one that is used now
extern int g_fontLineSpacing; // 0x00590834
extern int g_fontSpacing;     // 0x00590838

void SetFontSpacing(int spacing, int lineSpacing);                       // 0x00498a10
Font* GetFont();                                                         // 0x00498a40
void SetFont(Font* font);                                                // 0x00498a50
int PrintInFont(int screen, int x, int y, const char* format, ...);      // 0x00498d10
int LoadFont(Font* font);                                                // 0x00498d60
int GetTextWidth(const char* text);                                      // 0x00499330

#endif
