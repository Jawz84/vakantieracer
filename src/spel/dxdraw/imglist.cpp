// Lists of the images that animations need. The functions lie between Bmp.cpp and Mouse.cpp, so the
// file is a guess. From Davilex's dxdraw library; the names are ours.
#include <string.h>

#include "sprite.h"

const int MAX_LISTED_IMAGES = 10000;

// GLOBAL: SPEL 0x00590f48
int g_imageList[MAX_LISTED_IMAGES];

// GLOBAL: SPEL 0x0059ab88
int g_listedImageCount;

// GLOBAL: SPEL 0x0059ab8c
bool g_isImageListCleared;

// FUNCTION: SPEL 0x0049bb50
void ClearImageList()
{
    memset(g_imageList, -1, sizeof(g_imageList));
    g_listedImageCount = 0;
    g_isImageListCleared = true;
}

// Adds an image when it is not in the list yet.
inline void AddImage(int image)
{
    for (int i = 0; i < g_listedImageCount; i++)
    {
        if (g_imageList[i] == image)
            return;
    }
    g_imageList[g_listedImageCount++] = image;
}

// FUNCTION: SPEL 0x0049bb80
void AddImages(const Animation* animation)
{
    for (int i = 0; i < animation->m_frameCount; i++)
        AddImage(animation->m_frames[i].m_image);
}

// FUNCTION: SPEL 0x0049bbd0
void AddAnimationImages(const Animation* animations, const int* list)
{
    while (*list != -1)
    {
        AddImages(&animations[*list]);
        list++;
    }
}
