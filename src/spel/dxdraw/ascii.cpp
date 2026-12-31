// The fonts that are made of pictures. Original file: C:\libraries\dxdraw\ascii.cpp. GetFont and SetFont lie between
// Clipblit.cpp and it, GetTextWidth lies between it and Sprite.cpp, so for these the file is a guess. The names are
// ours.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include <ddraw.h>

#include "ascii.h"
#include "clipblit.h"
#include "initlib.h"
#include "pformat.h"
#include "sprite.h"
#include "surface.h"

#define SOURCE "C:\\libraries\\dxdraw\\ascii.cpp"

const int ERROR_FILE_READ = 1001;
const int ERROR_MEMORY = 2000;
const int FILE_GLYPH_COUNT = 256;

// A character in the file of a font.
struct FileGlyph
{
    short m_width;
    short m_height;
    int m_offset; // of its picture in the file
};

int SeekFile(FILE* file, int offset, int origin); // 0x00493470
FILE* OpenFileForReading(const char* name);        // 0x004935d0

// Where the next character comes.
// GLOBAL: SPEL 0x00590824
int g_textX = 0;

// GLOBAL: SPEL 0x00590828
int g_textY = 0;

// GLOBAL: SPEL 0x00590834
int g_fontLineSpacing = 0;

// GLOBAL: SPEL 0x00590838
int g_fontSpacing = 0;

// GLOBAL: SPEL 0x0059083c
int g_hasFont = 0;

// GLOBAL: SPEL 0x00590840
Font* g_font = 0;

// FUNCTION: SPEL 0x00498a40
Font* GetFont()
{
    return g_font;
}

// FUNCTION: SPEL 0x00498a50
void SetFont(Font* font)
{
    if (g_font != font)
    {
        g_font = font;
        if (font)
        {
            g_hasFont = 1;
            g_fontLineSpacing = font->m_lineSpacing;
            g_fontSpacing = font->m_spacing;
        }
        else
        {
            g_hasFont = 0;
            g_fontLineSpacing = 0;
            g_fontSpacing = 0;
        }
    }
}

// For an unknown type of character it gives back its own argument; the original does that too.
// FUNCTION: SPEL 0x00498aa0
void* LockCharacter(int character, int* pitch)
{
    if (!g_hasFont)
        FatalError(" %s(%d) : current ascii set not defined\n", SOURCE, 210);
    if (character < 0 || character >= g_font->m_glyphCount)
        FatalError(" %s(%d) : index out of mem_image array failure %d\n", SOURCE, 214, character);
    switch (g_font->m_glyphs[character].m_type)
    {
    case GLYPH_NONE:
        FatalError(" %s(%d) : locking ascii char that is unavailable %d\n", SOURCE, 219, character);
        break;
    case GLYPH_OWN:
        return LockSurface(g_font->m_glyphs[character].m_image->m_surface, pitch);
    case GLYPH_IMAGE:
        return LockSurface(g_images[g_font->m_glyphs[character].m_imageIndex].m_surface, pitch);
    }
    return pitch;
}

// FUNCTION: SPEL 0x00498b60
int UnlockCharacter(int character, void* pixels)
{
    if (!g_hasFont)
        FatalError(" %s(%d) : current ascii set not defined\n", SOURCE, 244);
    if (character < 0 || character >= g_font->m_glyphCount)
        FatalError(" %s(%d) : index out of mem_image array failure %d\n", SOURCE, 247, character);
    switch (g_font->m_glyphs[character].m_type)
    {
    case GLYPH_NONE:
        FatalError(" %s(%d) : unlocking ascii char that is unavailable %d\n", SOURCE, 252, character);
        break;
    case GLYPH_OWN:
        UnlockSurface(g_font->m_glyphs[character].m_image->m_surface, pixels);
        break;
    case GLYPH_IMAGE:
        UnlockSurface(g_images[g_font->m_glyphs[character].m_imageIndex].m_surface, pixels);
        break;
    }
    return 0;
}

// Stops at the right side and at the bottom of the screen.
// FUNCTION: SPEL 0x00498c20
void DrawTextInFont(int screen, int x, int y, const unsigned char* text)
{
    g_textX = x;
    g_textY = y;
    while (*text)
    {
        int character = *text;
        if (character < g_font->m_glyphCount)
        {
            int height = g_font->m_glyphs[character].m_image->m_height;
            int width = g_font->m_glyphs[character].m_image->m_width;
            switch (character)
            {
            case '\t':
                g_textX += g_fontSpacing + width;
                text++;
                break;
            case '\n':
                text++;
                if (g_textY + g_fontLineSpacing + height >= g_screenHeight)
                    return;
                g_textX = 0;
                g_textY += g_fontLineSpacing + height;
                break;
            default:
                if (g_font->m_glyphs[character].m_type == GLYPH_OWN)
                    DrawCharacter(screen, *text++, g_textX, g_textY, 0);
                else
                    text++;
                g_textX += g_fontSpacing + width;
                break;
            }
            if (g_textX > g_screenWidth)
                return;
        }
        else
        {
            text++;
        }
    }
}

// Gives the number of characters.
// FUNCTION: SPEL 0x00498d10
int PrintInFont(int screen, int x, int y, const char* format, ...)
{
    char text[400];
    va_list arguments;
    va_start(arguments, format);
    int length = vsprintf(text, format, arguments);
    DrawTextInFont(screen, x, y, (const unsigned char*)text);
    return length;
}

// Reads a font with the 256 characters of its file. The file starts with a table of them, the pictures come later.
// The original does not close the file.
// FUNCTION: SPEL 0x00498d60
int LoadFont(Font* font)
{
    FileGlyph table[FILE_GLYPH_COUNT];
    short unknown1, unknown2, unknown3, unknown4;
    int i, pitch;
    Font* previous = GetFont();
    Log("Load_new_ascii_set(%s) \n", font->m_fileName);
    FILE* file = OpenFileForReading(font->m_fileName);
    if (!file)
        return FONT_NOT_FOUND;
    memset(table, 0, sizeof(table));
    fread(table, sizeof(FileGlyph), FILE_GLYPH_COUNT, file);
    int size = -1;
    int largest = -1;
    for (i = 0; i < FILE_GLYPH_COUNT; i++)
    {
        if (table[i].m_width > 0 && table[i].m_height > 0 && table[i].m_height * table[i].m_width > size)
        {
            size = table[i].m_height * table[i].m_width;
            largest = i;
        }
    }
    if (size < 0 || largest < 0)
        return FONT_NOT_FOUND;
    Log("\tLargest buffer size of character set found, %d of char %d.\n", size, largest);
    fread(&unknown1, 1, 2, file);
    fread(&unknown2, 1, 2, file);
    fread(&unknown3, 1, 2, file);
    fread(&unknown4, 1, 2, file);
    font->m_unk0x6c[0] = 3;
    font->m_glyphCount = FILE_GLYPH_COUNT;
    font->m_unk0x6c[1] = unknown1;
    font->m_unk0x6c[2] = unknown2;
    font->m_unk0x6c[3] = unknown3;
    font->m_unk0x6c[4] = unknown4;
    font->m_unk0x6c[5] = table[largest].m_width;
    font->m_unk0x6c[6] = table[largest].m_height;
    font->m_spacing = 0;
    font->m_lineSpacing = 0;
    font->m_glyphs = (Glyph*)LocalAlloc(LPTR, FILE_GLYPH_COUNT * sizeof(Glyph));
    if (!font->m_glyphs)
        return ERROR_MEMORY;
    for (i = 0; i < FILE_GLYPH_COUNT; i++)
    {
        font->m_glyphs[i].m_image = (GlyphImage*)LocalAlloc(LPTR, sizeof(GlyphImage));
        if (!font->m_glyphs[i].m_image)
            return ERROR_MEMORY;
    }
    SetFont(font);
    Log("\tImporting char data\n");
    for (i = 0; i < FILE_GLYPH_COUNT; i++)
    {
        if (table[i].m_width > 0 && table[i].m_height > 0)
        {
            g_font->m_glyphs[i].m_image->m_width = table[i].m_width;
            g_font->m_glyphs[i].m_image->m_height = table[i].m_height;
            g_font->m_glyphs[i].m_type = GLYPH_OWN;
            SeekFile(file, table[i].m_offset, SEEK_SET);
            g_font->m_glyphs[i].m_image->m_surface =
                CreateSurface(g_font->m_glyphs[i].m_image->m_width, g_font->m_glyphs[i].m_image->m_height);
            if (!g_font->m_glyphs[i].m_image->m_surface)
                return ERROR_MEMORY;
            DDCOLORKEY colorKey;
            switch (g_pixelFormat)
            {
            case PIXEL_FORMAT_NONE:
                colorKey.dwColorSpaceLowValue = colorKey.dwColorSpaceHighValue = g_transparentIndex;
                break;
            case PIXEL_FORMAT_24_TO_16:
                colorKey.dwColorSpaceLowValue = colorKey.dwColorSpaceHighValue = ConvertColor(g_transparentColor, 24);
                break;
            default:
                colorKey.dwColorSpaceLowValue = colorKey.dwColorSpaceHighValue = ConvertColor(g_transparentIndex, 8);
                break;
            }
            HRESULT result = g_font->m_glyphs[i].m_image->m_surface->SetColorKey(DDCKEY_SRCBLT, &colorKey);
            if (result != DD_OK)
                FatalError(" %s(%d) : failed to set color key(%s)\n", SOURCE, 1059, GetDirectDrawError(result));
            BYTE* row = (BYTE*)LockCharacter(i, &pitch);
            switch (g_pixelFormat)
            {
            case PIXEL_FORMAT_24_TO_16:
            {
                for (int y = 0; y < g_font->m_glyphs[i].m_image->m_height; y++)
                {
                    WORD* pixel = (WORD*)row;
                    for (int x = 0; x < g_font->m_glyphs[i].m_image->m_width; x++)
                    {
                        BYTE red, green, blue;
                        fread(&red, 1, 1, file);
                        fread(&green, 1, 1, file);
                        fread(&blue, 1, 1, file);
                        *pixel++ = ConvertColor((((blue << 8) | green) << 8) | red, 24);
                    }
                    row += pitch;
                }
                break;
            }
            case PIXEL_FORMAT_16:
            {
                for (int y = 0; y < g_font->m_glyphs[i].m_image->m_height; y++)
                {
                    WORD* pixel = (WORD*)row;
                    for (int x = 0; x < g_font->m_glyphs[i].m_image->m_width; x++)
                    {
                        BYTE color;
                        fread(&color, 1, 1, file);
                        *pixel++ = ConvertColor(color, 8);
                    }
                    row += pitch;
                }
                break;
            }
            case PIXEL_FORMAT_24:
            {
                for (int y = 0; y < g_font->m_glyphs[i].m_image->m_height; y++)
                {
                    BYTE* pixel = row;
                    for (int x = 0; x < g_font->m_glyphs[i].m_image->m_width; x++)
                    {
                        BYTE color;
                        fread(&color, 1, 1, file);
                        WriteColor(color, 8, pixel);
                        pixel += 3;
                    }
                    row += pitch;
                }
                break;
            }
            case PIXEL_FORMAT_NONE:
            {
                for (int y = 0; y < g_font->m_glyphs[i].m_image->m_height; y++)
                {
                    fread(row, 1, g_font->m_glyphs[i].m_image->m_width, file);
                    row += pitch;
                }
                break;
            }
            }
            UnlockCharacter(i, row);
            if (ferror(file))
                return ERROR_FILE_READ;
        }
        else
        {
            g_font->m_glyphs[i].m_type = GLYPH_NONE;
            g_font->m_glyphs[i].m_image->m_width = 0;
            g_font->m_glyphs[i].m_image->m_height = 0;
        }
    }
    g_font->m_unk0x90 = 1111;
    SetFont(previous);
    return 0;
}

// FUNCTION: SPEL 0x00499330
int GetTextWidth(const char* text)
{
    int length = strlen(text);
    int width = 0;
    int i = 0;
    while (i < length)
    {
        width += g_font->m_glyphs[(unsigned char)text[i]].m_image->m_width;
        i++;
    }
    if (length > 0)
        width += (length - 1) * g_font->m_spacing;
    return width;
}
